// Steam scene tracks. The scene owns an array with a fixed 44-byte stride.
// Reuse the unused word and old 32-bit start field for a monotonic epoch.
namespace scene_clock
{
using Tick = int64_t;
constexpr Tick ms = 1000000;
constexpr unsigned uniform = 0x80000000u; // script duration is at most 65535 * 100 ms
struct Key
{
    float seconds;
    float transform[7];
};
struct Data
{
    char prefix[0x90];
    int frame;
    char reserved[20];
    int count;
    Key *keys;
};
#pragma pack(push, 4)
struct Track
{
    int frame;
    Data *data;
    Tick epoch;
    unsigned period;
    int running, loop, chain, next, last, end;

    Tick duration() const
    {
        if (period & uniform)
            return Tick(period & ~uniform) * ms;
        return Tick(double(data->keys[end - 1].seconds) * 1e9 + 0.5);
    }
    Tick keyTime(int i) const
    {
        if (!(period & uniform))
            return Tick(double(data->keys[i].seconds) * 1e9 + 0.5);
        // Ceiling gives the first representable instant in the key's interval.
        const Tick span = duration();
        return (span / end) * i + ((span % end) * i + end - 1) / end;
    }
    int sample(Tick elapsed, Tick span) const
    {
        if (period & uniform)
        {
            // Estimate directly from absolute phase. Check the exact boundary
            // so a floating point tie cannot promote a key early or skip one.
            int i = int(double(elapsed) * end / double(span));
            if (i >= end) i = end - 1;
            if (i > 0 && elapsed < keyTime(i)) --i;
            else if (i + 1 < end && elapsed >= keyTime(i + 1)) ++i;
            return i;
        }
        // Authored tracks can have uneven spacing, including a key at zero.
        int lo = 0, hi = end;
        while (lo + 1 < hi)
        {
            int mid = lo + (hi - lo) / 2;
            if (keyTime(mid) <= elapsed) lo = mid;
            else hi = mid;
        }
        return lo;
    }
    void retime(unsigned millis, Tick now)
    {
        if (!millis || end <= 0) return;
        const Tick old = duration();
        const Tick elapsed = running && now > epoch ? now - epoch : 0;
        period = uniform | millis;
        if (running)
        {
            Tick phase = loop && old > 0 ? elapsed % old : elapsed;
            epoch = now - (old > 0 ? Tick(double(phase) / double(old) * duration() + 0.5)
                                   : keyTime(frame));
        }
    }
    void play(int target, Tick now)
    {
        if (end <= 0 || target < -1) return;
        loop = target == -1;
        chain = !loop && target < frame;
        next = chain ? target : 0;
        last = loop || chain || target >= end ? end - 1 : target;
        if (!loop && !chain && frame == last)
        {
            running = 0;
            return;
        }
        if (!running) epoch = now - keyTime(frame);
        running = 1;
    }
    void update(Tick now)
    {
        if (!running || end <= 0) return;
        const Tick span = duration();
        Tick elapsed = now > epoch ? now - epoch : 0;
        if (span <= 0)
        {
            frame = data->frame = loop ? 0 : (chain ? next : last);
            running = chain = 0;
            return;
        }
        if (elapsed >= span && (loop || chain))
        {
            if (chain)
            {
                elapsed -= span;
                last = next;
                chain = 0;
            }
            else elapsed %= span;
            epoch = now - elapsed;
        }
        frame = elapsed >= span ? end - 1 : sample(elapsed, span);
        if (!loop && !chain && frame >= last)
        {
            // Original one-shots ending at the final key return to rest.
            frame = last == end - 1 ? 0 : last;
            running = 0;
        }
        data->frame = frame;
    }
};
#pragma pack(pop)
static_assert(sizeof(Track) == 0x2c && offsetof(Track, running) == 0x14 &&
              offsetof(Data, keys) == 0xac && sizeof(Key) == 32);
inline Tick now()
{
    using namespace std::chrono;
    return duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
}
}
extern "C" void __fastcall TrackDuration(scene_clock::Track *t, void *, unsigned millis)
{
    t->retime(millis, scene_clock::now());
}
extern "C" void __fastcall TrackPlay(scene_clock::Track *t, void *, int target)
{
    t->play(target, scene_clock::now());
}
extern "C" void __fastcall TrackUpdate(scene_clock::Track *t)
{
    if (t->running) t->update(scene_clock::now());
}
