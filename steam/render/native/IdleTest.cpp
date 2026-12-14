// Drive real playback and message routing in a hidden test window. Simulate
// foreground ownership and record power requests without touching desktop settings.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static HWND foreground;
static unsigned resets, requests, escaped;
static EXECUTION_STATE monitorPower(EXECUTION_STATE state)
{
    if (state == (ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED))
        ++resets;
    return ES_CONTINUOUS;
}
static LRESULT CALLBACK fallback(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_SYSCOMMAND)
    {
        ++escaped;
        return 1;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}
#define GetForegroundWindow() foreground
#define SetThreadExecutionState monitorPower
#include "game.cpp"
#undef GetForegroundWindow
#undef SetThreadExecutionState
int main(int argc, char **argv)
try
{
    require(argc == 2, "movie path");
    display = std::make_unique<Display>();
    auto &d = *display;
    d.w = 800;
    d.h = 600;
    d.primary.resize(d.w * d.h);
    d.layer.resize(d.w * d.h);
    d.gpu.init(nullptr, 960, 540, false);
    auto hwnd =
        CreateWindowExA(0, "STATIC", "", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, GetModuleHandle(nullptr), nullptr);
    require(hwnd != nullptr, "window");
    d.window = hwnd;
    auto prev = (WNDPROC)SetWindowLongPtrA(hwnd, GWLP_WNDPROC, LONG_PTR(route));
    d.original = fallback;
    foreground = hwnd;
    require(!MovieOpen(argv[1]), "open");
    MovieVolume(0);
    require(!MovieRun() && d.pulse.timer, "run");
    auto start = GetTickCount64(), last = start, worst = 0ull, reportAt = start;
    unsigned paints = 0;
    // No keyboard, mouse, MoviePoll or extra timers. Only the normal playback wake drives the window.
    while (d.player && d.movie.active)
    {
        if (MsgWaitForMultipleObjects(0, nullptr, FALSE, 3000, QS_ALLINPUT) == WAIT_TIMEOUT)
            throw std::runtime_error("no messages");
        MSG msg{};
        if (PeekMessageA(&msg, hwnd, 0, 0, PM_REMOVE))
        {
            auto prior = d.last;
            DispatchMessageA(&msg);
            auto now = GetTickCount64();
            if (prior != d.last)
            {
                worst = std::max(worst, now - last);
                last = now;
                paints++;
            }
            require(now - last < 3000 && now - start < 540000, "playback stalled");
            if (now - start >= (requests + 1) * 60000ull && d.movie.active)
            {
                require(!SendMessageA(hwnd, WM_SYSCOMMAND, SC_SCREENSAVE, 0) && escaped == 0,
                        "screen saver passed to legacy handler");
                ++requests;
                printf("screen saver request %u suppressed at %llu ms, %u idle resets\n", requests, now - start,
                       resets);
            }
            if (now >= reportAt)
            {
                printf("%llu ms, %u paints, max gap %llu ms, media %.2f s\n", now - start, paints, worst,
                       double(d.player->now()) / dvd::wallRate);
                fflush(stdout);
                reportAt = now + 30000;
            }
        }
    }
    require(d.player && d.player->mode() == 0x20d && !d.pulse.timer && !d.held.empty(), "final hold");
    printf("End at %llu ms, %u paints, longest gap %llu ms, held %zu pixels\n", GetTickCount64() - start, paints, worst,
           d.held.size());
    require(requests == 7 && resets >= 44 && resets <= 46, "long movie idle handling");
    require(SendMessageA(hwnd, WM_SYSCOMMAND, SC_SCREENSAVE, 0) == 1 && escaped == 1, "dialogue idle command");
    d.original = prev;
    MovieClose();
    detach();
    DestroyWindow(hwnd);
    return 0;
}
catch (const std::exception &e)
{
    puts(e.what());
    return 1;
}
