// The client owns ten WinMan slots. Keep removal, message clearing and
// callback identities compatible. Only the two timing words change units.
namespace window_clock
{
struct Slot
{
    P owner;
    DWORD period, deadline;
    int id, notified;
    unsigned paused;
    enum : unsigned { manual=1, inactive=2 };

    void start(P window, int key, DWORD ms, DWORD now, bool active)
    {
        owner=window;
        id=key;
        period=ms;
        notified=0;
        paused=active ? 0u : inactive;
        deadline=active ? now+ms : ms;
    }
    void pause(unsigned reason, bool stop, DWORD now)
    {
        unsigned before=paused;
        paused=stop ? paused|reason : paused&~reason;
        // Store remaining time while paused. Manual and focus pauses can overlap.
        if (!before && paused)
            deadline=LONG(deadline-now)>0 ? deadline-now : 0;
        else if (before && !paused)
            deadline+=now;
    }
    bool due(DWORD now)
    {
        if (!owner || paused || LONG(now-deadline)<0) return false;
        // Keep ordinary delivery jitter out of subsequent deadlines. After
        // missed periods, deliver once and resume without a catch-up burst.
        deadline=(now-deadline>=period ? now : deadline)+period;
        notified=1;
        return true;
    }
};
using Slots=std::array<Slot,10>;
static_assert(sizeof(Slot)==24 && offsetof(Slot,paused)==20);
Slots &slots() { return *game<Slots *>(0x594078); }
DWORD now()
{
    using namespace std::chrono;
    return DWORD(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}
void focus(bool active)
{
    DWORD t=now();
    for (auto &s:slots())
        if (s.owner) s.pause(Slot::inactive,!active,t);
}
void CALLBACK wake(HWND,UINT,UINT_PTR, DWORD)
{
    if (!*game<int *>(0x564efc) || !*game<P *>(0x53e83c)) return;
    // A callback can remove itself or run a nested dialog. Re-read each
    // slot and its time, and never touch the owner after invoking it.
    for (auto &s:slots())
    {
        if (!s.owner || !s.due(now())) continue;
        at<void(__thiscall *)(P,int)>(at<P>(s.owner,0),0x84)(s.owner,s.id);
    }
}
}
extern "C" int __fastcall SetWindowClock(P manager,void *,P owner,int id,int delay)
{
    using namespace window_clock;
    if (!owner) return 0;
    for (Slot &s:slots())
    {
        if (s.owner) continue;
        int &count=at<int>(manager,0);
        if (!count)
        {
            // Windows only wakes the dispatcher. Its resolution no longer
            // determines how many logical ticks make up an interval.
            UINT_PTR timer=SetTimer(nullptr,0,USER_TIMER_MINIMUM,wake);
            if (!timer) return 0;
            at<UINT_PTR>(manager,4)=timer;
        }
        ++count;
        s.start(owner,id,delay>0 ? DWORD(delay) : 55u,now(),!display || !display->inactive);
        return 1;
    }
    return 0;
}
extern "C" void __fastcall PauseWindowClock(P,void *,P owner,int id,int pause)
{
    using namespace window_clock;
    DWORD t=now();
    for (auto &s:slots())
        if (s.owner && (!owner || (owner==s.owner && (id==-1 || s.id==id))))
            s.pause(Slot::manual,pause!=0,t);
}

// The script VM uses deciseconds. Keep its shared fractional phase between
// opcodes, but never charge a loaded game for time spent in the previous one.
namespace script_clock
{
void advance(P state,DWORD t,DWORD &fraction)
{
    auto &last=at<DWORD>(state,0x2002);
    auto &reset=at<int>(state,0x2006);
    auto &active=at<int>(state,0x1c17);
    DWORD elapsed=t-last; // GetTickCount wraps every 49.7 days.
    last=t;
    if (reset || !active)
    {
        reset=0;
        fraction=0;
        return;
    }
    uint64_t total=uint64_t(fraction)+elapsed;
    fraction=DWORD(total%100);
    DWORD ticks=DWORD(total/100);
    if (!ticks) return;
    active=0;
    for (unsigned i=0;i<32;++i)
    {
        auto &running=state[0x18f+i];
        if (!running) continue;
        auto &left=at<unsigned short>(state,0x14f+2*i);
        if (ticks>=left)
        {
            left=0;
            running=0;
        }
        else
        {
            left=static_cast<unsigned short>(left-ticks);
            ++active;
        }
    }
    if (!active) fraction=0;
}
}
extern "C" void __fastcall ScriptClock(P state)
{
    if (!display || !display->inactive)
        script_clock::advance(state,GetTickCount(),*game<DWORD *>(0x5648b8));
}