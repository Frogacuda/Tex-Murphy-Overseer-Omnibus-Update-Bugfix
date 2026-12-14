#include "contracts.h"
#include <atomic>
#include <new>

namespace overseer
{

template <class Impl, class Interface> struct Object : Interface
{
    const GUID iid;
    std::atomic<ULONG> refs{1};
    explicit Object(GUID id) : iid(id)
    {
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void **result) override
    {
        if (!result)
            return E_POINTER;
        *result = nullptr;
        if (id != IID_IUnknown && id != iid)
            return E_NOINTERFACE;
        *result = static_cast<Interface *>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override
    {
        return ++refs;
    }
    ULONG STDMETHODCALLTYPE Release() override
    {
        ULONG n = --refs;
        if (!n)
            delete static_cast<Impl *>(this);
        return n;
    }
};
struct Engine final : Object<Engine, Environment>
{
    Output out;
    Engine() : Object(engineApi)
    {
        trace("Overseer audio session");
    }
    HRESULT STDMETHODCALLTYPE configure(const DWORD *data) override
    {
        if (!data || data[0] != 20)
            return E_INVALIDARG;
        // The game's environment packet requests default spatial settings.
        trace("environment options %lu", data[1]);
        return S_OK;
    }
};
struct Client
{
    Engine *engine = nullptr;
    bool attach(IUnknown *parent)
    {
        if (!parent || engine)
            return false;
        Environment *e = nullptr;
        if (FAILED(parent->QueryInterface(engineApi, reinterpret_cast<void **>(&e))))
            return false;
        engine = static_cast<Engine *>(e);
        return true;
    }
    ~Client()
    {
        if (engine)
            engine->Release();
    }
};
using Guard = std::lock_guard<std::mutex>;
struct Ear final : Object<Ear, Receiver>, Client
{
    Ear() : Object(listenerApi)
    {
    }
    HRESULT STDMETHODCALLTYPE open(const DWORD *spec, IUnknown *parent) override
    {
        if (!spec || *spec != 16 || !attach(parent))
            return E_INVALIDARG;
        return engine->out.start() ? S_OK : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE orient(const Vec *forward, const Vec *up) override
    {
        if (!engine || !forward || !up)
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        auto &l = engine->out.mixer.listener;
        l.forward = *forward;
        l.up = *up;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE move(const Vec *p) override
    {
        if (!engine || !p)
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        engine->out.mixer.listener.position = *p;
        return S_OK;
    }
    HRESULT setConnected(bool value)
    {
        if (!engine)
            return E_UNEXPECTED;
        Guard g(engine->out.lock);
        engine->out.mixer.connected = value;
        if (!value)
            engine->out.mixer.clearRoom();
        trace("listener connected %d", value);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE connect() override
    {
        return setConnected(true);
    }
    HRESULT STDMETHODCALLTYPE disconnect() override
    {
        return setConnected(false);
    }
};

struct Channel final : Object<Channel, Emitter>, Client
{
    int id = -1;
    Voice *v = nullptr;
    unsigned submitted = 0;
    Channel() : Object(emitterApi)
    {
    }
    ~Channel()
    {
        if (!v)
            return;
        Guard g(engine->out.lock);
        // Overseer closes completion handles before releasing its emitters.
        v->flush(nullptr);
        *v = Voice{};
        engine->out.allocated[id] = false;
    }
    HRESULT STDMETHODCALLTYPE open(const Stream *info, IUnknown *parent) override
    {
        if (!info || info->size != sizeof(Stream) || !info->format)
            return E_INVALIDARG;
        auto &f = *info->format;
        if (f.wf.wFormatTag != WAVE_FORMAT_PCM || f.wf.nChannels != 1 || f.wf.nSamplesPerSec != sourceRate ||
            f.wBitsPerSample != 16 || f.wf.nBlockAlign != 2)
            return E_INVALIDARG;
        if (!attach(parent))
            return E_INVALIDARG;
        auto &o = engine->out;
        Guard g(o.lock);
        for (int i = 0; i < voiceCount * profiles; ++i)
            if (!o.allocated[i])
            {
                o.allocated[i] = true;
                id = i;
                v = &o.mixer.voices[i];
                // Client profiles observed at 004F2E28, not general SDK flag values.
                v->source.spatial = info->flags != 15;
                v->source.directional = info->flags == 1;
                trace("emitter %d profile %lu", id, info->flags);
                return S_OK;
            }
        return E_OUTOFMEMORY;
    }
    HRESULT STDMETHODCALLTYPE getLevel(Level *x) override
    {
        if (!v || !x || x->size != sizeof(Level))
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        x->model = v->source.model;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE setLevel(const Level *x) override
    {
        if (!v || !x || x->size != sizeof(Level))
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        v->source.model = x->model;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE mute(BOOL b) override
    {
        if (!v)
            return E_UNEXPECTED;
        Guard g(engine->out.lock);
        v->muted = b != FALSE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE move(const Vec *p) override
    {
        if (!v || !p)
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        v->source.position = *p;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE face(const Vec *p) override
    {
        if (!v || !p)
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        v->source.direction = *p;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE status(Position *x) override
    {
        if (!v || !x || x->size != sizeof(Position))
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        *x = {sizeof(Position), v->pending() ? 1u : 0u, float(v->seconds()), 0, 0, v->muted ? 0 : v->source.model.gain};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE flush() override
    {
        if (!v)
            return E_UNEXPECTED;
        Guard g(engine->out.lock);
        // A cancelled packet is not a request to refill its old slot.
        v->flush(nullptr);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE submit(const Clip *b) override
    {
        if (!v || !b || b->size != sizeof(Clip) || !b->pcm || (b->bytes & 1) || b->bytes > 8192)
            return E_INVALIDARG;
        Guard g(engine->out.lock);
        if (!b->bytes)
        {
            if (b->signal)
                notify(b->signal);
            return S_OK;
        }
        // Discard an unconsumed notification from the previous playback.
        if (b->signal)
            ResetEvent(b->signal);
        if (!v->submit({b->pcm, b->bytes / 2, b->signal}))
        {
            trace("queue full %d", id);
            return E_FAIL;
        }
        if (++submitted <= 2)
        {
            auto &s = v->source;
            auto &m = s.model;
            auto &l = engine->out.mixer.listener;
            trace("emitter %d bytes=%lu level=%.3f inner(B,F)=%g,%g outer(B,F)=%g,%g pos=%g,%g,%g dir=%g,%g,%g "
                  "listener=%g,%g,%g forward=%g,%g,%g",
                  id, b->bytes, m.gain, m.nearBack, m.nearFront, m.farBack, m.farFront, s.position.x, s.position.y,
                  s.position.z, s.direction.x, s.direction.y, s.direction.z, l.position.x, l.position.y, l.position.z,
                  l.forward.x, l.forward.y, l.forward.z);
        }
        return S_OK;
    }
};

template <class T> HRESULT createLocal(void **out)
{
    if (!out)
        return E_POINTER;
    *out = new (std::nothrow) T;
    return *out ? S_OK : E_OUTOFMEMORY;
}
} // namespace overseer

// The client owns two decode buffers per voice. Serialize starts, stops and
// refills with the same recursive critical section used by its SQSH decoder.
// Never hold the output mutex across a call back into the client.
namespace overseer
{
using Record = unsigned char *;
template<class T> static T &field(Record p, size_t offset)
{
    return *reinterpret_cast<T *>(p + offset);
}
template<class T> static T client(unsigned address)
{
    return reinterpret_cast<T>(reinterpret_cast<Record>(GetModuleHandleW(nullptr)) + address - 0x400000);
}
struct PlaybackLock
{
    CRITICAL_SECTION *lock;
    explicit PlaybackLock(Record mixer) :
        lock(field<int>(mixer, 0x100) ? client<CRITICAL_SECTION *>(0x5952e0) : nullptr)
    {
        if (lock)
            EnterCriticalSection(lock);
    }
    ~PlaybackLock()
    {
        if (lock)
            LeaveCriticalSection(lock);
    }
};
using Control = void(__thiscall *)(Record, int);
extern "C" void __fastcall StartCue(Record mixer, void *, int index)
{
    PlaybackLock guard(mixer);
    client<Control>(0x4f24af)(mixer, index);
}
extern "C" void __fastcall StopCue(Record mixer, void *, int index)
{
    PlaybackLock guard(mixer);
    client<Control>(0x4f258e)(mixer, index);
}
extern "C" void __fastcall PauseCue(Record mixer, void *, int index)
{
    PlaybackLock guard(mixer);
    client<Control>(0x4f26ed)(mixer, index);
}
extern "C" void __fastcall ResumeCue(Record mixer, void *, int index)
{
    PlaybackLock guard(mixer);
    client<Control>(0x4f27da)(mixer, index);
}

extern "C" DWORD WINAPI AudioRefill(void *context)
{
    auto mixer = static_cast<Record>(context);
    auto events = reinterpret_cast<HANDLE *>(mixer + 0x4c);
    for (;;)
    {
        DWORD event = WaitForMultipleObjects(34, events, FALSE, INFINITE);
        if (event >= 33)
            return 0;
        if (event >= 22)
            continue;
        PlaybackLock guard(mixer);
        int index = event / 2, slot = event & 1;
        Record cue = field<Record>(mixer, 0xc + index * 4);
        if (!cue || field<int>(cue, 0x40a4) != 1)
            continue;
        auto channel = static_cast<Channel *>(field<Emitter *>(cue, 0x40c8));
        bool pending;
        {
            Guard output(channel->engine->out.lock);
            // A stop and restart may have overtaken this wake-up.
            if (channel->v->owns(events[event]))
                continue;
            pending = channel->v->pending() != 0;
        }
        auto &offset = field<unsigned>(cue, 0x38);
        auto &remaining = field<int>(cue, 0x44);
        auto action = nextPacket(offset, field<unsigned>(cue, 0x34), index == 10,
                                 field<int>(cue, 0x40), remaining, pending);
        if (action == PacketAction::drain)
            continue;
        if (action == PacketAction::repeat)
        {
            offset = 0;
            trace("loop %d slot %d queued %d", index, slot, int(pending));
        }
        if (action != PacketAction::finish)
        {
            client<Control>(index == 10 ? 0x4f33d6 : 0x4f3214)(cue, slot);
            continue;
        }
        client<Control>(0x4f258e)(mixer, index);
        if (index != 10)
        {
            int next = field<int>(cue, 0x48);
            if (next != -1)
                client<Control>(0x4f24af)(mixer, next);
            if (field<unsigned>(cue, 0x30) & 1)
                field<int>(cue, 0x40a4) = 3;
        }
    }
}
extern "C" BOOL WINAPI JoinAudioRefill(HANDLE thread)
{
    // The client signalled shutdown. Finish before it closes the event array.
    WaitForSingleObject(thread, INFINITE);
    return CloseHandle(thread);
}
} // namespace overseer

extern "C" HRESULT WINAPI CreateMixer(void **out)
{
    return overseer::createLocal<overseer::Engine>(out);
}
extern "C" HRESULT WINAPI CreateListener(void **out)
{
    return overseer::createLocal<overseer::Ear>(out);
}
extern "C" HRESULT WINAPI CreateVoice(void **out)
{
    return overseer::createLocal<overseer::Channel>(out);
}
