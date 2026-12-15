// Deadlines are in monotonic nanoseconds. Count time already spent in the
// renderer, including vblank. Never accumulate a backlog after a stall.
struct GameplayPacer
{
    using Tick = int64_t;
    Tick period = 0, next = 0;
    static Tick now()
    {
        using namespace std::chrono;
        return duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    }
    void configure(unsigned hz)
    {
        if (hz < 20 || hz > 1000) hz = 60;
        period = (1000000000LL + hz/2)/hz;
        next = 0;
    }
    void ensure(HWND window)
    {
        if (period) return;
        MONITORINFOEXW info{};
        info.cbSize=sizeof info;
        DEVMODEW mode{};
        mode.dmSize=sizeof mode;
        if (window && GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&info))
            EnumDisplaySettingsW(info.szDevice,ENUM_CURRENT_SETTINGS,&mode);
        configure(mode.dmDisplayFrequency);
        report("Gameplay pacing %.2f Hz",1e9/double(period));
    }
    // Leave half a refresh for input jitter even on high-refresh displays.
    Tick paintInterval() const { return std::min<Tick>(7000000, period / 2); }
    Tick remaining(Tick t) const { return next > t ? next-t : 0; }
    void advance(Tick t)
    {
        // Absorb normal wake jitter without scheduling consecutive catch-up frames.
        next = (next && std::abs(t-next)<period/4 ? next : t) + period;
    }
    void pace(HWND window)
    {
        ensure(window);
        Tick t=now();
        Tick delay=remaining(t);
        if (delay>0)
        {
            struct Timer
            {
                HANDLE handle=CreateWaitableTimerExW(nullptr,nullptr,CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                                    TIMER_MODIFY_STATE | SYNCHRONIZE);
                bool coarse=!handle && timeBeginPeriod(1)==TIMERR_NOERROR;
                ~Timer() { if (handle) CloseHandle(handle); if (coarse) timeEndPeriod(1); }
            };
            static Timer timer;
            LARGE_INTEGER due{};
            due.QuadPart=-(delay+99)/100;
            DWORD timeout=DWORD((delay+999999)/1000000);
            if (timer.handle && SetWaitableTimer(timer.handle,&due,0,nullptr,nullptr,FALSE))
                WaitForSingleObject(timer.handle,timeout+2);
            else
                Sleep(timeout);
            t=now();
        }
        advance(t);
    }
};
