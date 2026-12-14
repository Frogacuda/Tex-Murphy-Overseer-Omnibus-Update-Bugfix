#pragma once
#include "output.h"
#include <objbase.h>

// x86 interface IDs and argument layouts used by the Steam client.
// No vendor headers or runtime required.
namespace overseer
{
static_assert(sizeof(void *) == 4, "Build the Steam adapter for x86");
constexpr GUID engineApi = {0xb5b40681, 0x1ac8, 0x11d0, {0x98, 0x5d, 0, 0xaa, 0, 0x3b, 0x43, 0xaf}};
constexpr GUID listenerApi = {0xe78f7634, 0x96cb, 0x11cf, {0xa0, 0x0b, 0x44, 0x45, 0x53, 0x54, 0, 0}};
constexpr GUID emitterApi = {0xe78f7630, 0x96cb, 0x11cf, {0xa0, 0x0b, 0x44, 0x45, 0x53, 0x54, 0, 0}};

// A submitted last packet can still be playing. Refill only the released
// slot across a loop boundary, or drain both slots before ending a cue.
enum class PacketAction { refill, repeat, drain, finish };
inline PacketAction nextPacket(unsigned offset, unsigned length, bool speech,
                               int loops, int &remaining, bool pending)
{
    if (offset < length)
        return PacketAction::refill;
    if (!speech && length && (loops == -1 || remaining > 1))
    {
        if (loops != -1)
            --remaining;
        return PacketAction::repeat;
    }
    if (pending)
        return PacketAction::drain;
    if (!speech)
        remaining = 0;
    return PacketAction::finish;
}
struct Clip
{
    DWORD size, tag, bytes;
    const int16_t *pcm;
    HANDLE signal;
    DWORD reserved[5];
};
struct Stream
{
    DWORD size, flags, type;
    const PCMWAVEFORMAT *format;
    DWORD user;
};
struct Level
{
    DWORD size;
    Model model;
};
struct Position
{
    DWORD size, state;
    float seconds, duration;
    DWORD loops;
    float audible;
};
static_assert(sizeof(Clip) == 40 && sizeof(Stream) == 20 && sizeof(Level) == 24 && sizeof(Position) == 24);

#define METHOD virtual HRESULT STDMETHODCALLTYPE
// Only the Steam caller's subset is supported. Gaps reserve unused vtable slots.
#define GAP(n)                                                                                                         \
    METHOD unused##n()                                                                                                 \
    {                                                                                                                  \
        return E_NOTIMPL;                                                                                              \
    }
struct Environment : IUnknown
{
    GAP(3) GAP(4) METHOD configure(const DWORD *) = 0;
};
struct Receiver : IUnknown
{
    GAP(3) GAP(4) GAP(5) METHOD orient(const Vec *, const Vec *) = 0;
    METHOD move(const Vec *) = 0;
    METHOD connect() = 0;
    METHOD disconnect() = 0;
    METHOD open(const DWORD *, IUnknown *) = 0;
};
struct Emitter : IUnknown
{
    GAP(3)
    METHOD getLevel(Level *) = 0;
    GAP(5) GAP(6) GAP(7) GAP(8) GAP(9) METHOD status(Position *) = 0;
    GAP(11)
    METHOD setLevel(const Level *) = 0;
    METHOD mute(BOOL) = 0;
    METHOD face(const Vec *) = 0;
    GAP(15)
    METHOD move(const Vec *) = 0;
    METHOD flush() = 0;
    METHOD submit(const Clip *) = 0;
    METHOD open(const Stream *, IUnknown *) = 0;
};
#undef METHOD
#undef GAP
} // namespace overseer
extern "C" HRESULT WINAPI CreateMixer(void **out);
extern "C" HRESULT WINAPI CreateListener(void **out);
extern "C" HRESULT WINAPI CreateVoice(void **out);
