#include "window-layout.h"

struct tagMessage {
    int type, parameter, data;
    Window* window;
    int next, previous;
};

class WindowMessages {
    int first, last;
    tagMessage entries[32];
    int count;
public:
    WindowMessages();
    ~WindowMessages();
    int NextIndex();
    int Take(tagMessage* message);
    void ClearLinks();
    void Add(tagMessage* message);
    void Clear(Window* window);
    void ClearTimer(Window* window, int id);
};

struct WindowTimerEntry {
    Window* window;
    int period, remaining, id, fired, paused;
};

extern "C" WindowTimerEntry windowTimerEntries[10];
extern "C" int pendingWindowTimers;

class WindowTimers {
    int active;
    unsigned int systemTimer;
public:
    WindowTimers();
    void PostPending();
    int Set(Window* window, int id, int delay);
    void Kill(Window* window, int id);
    void Pause(Window* window, int id);
    void Unpause(Window* window, int id);
    void SetPaused(Window* window, int id, int paused);
};

extern "C" void __cdecl ClearPendingKeyboard(Window* window);
extern "C" void __cdecl ClearPendingMouse(Window* window);


Canvas* WinMan::GetDlgTexture()
{
    return dialogTexture;
}

void WinMan::SetDlgTexture(Canvas* value)
{
    dialogTexture = value;
}

Canvas* WinMan::GetCheckboxAppearance()
{
    return checkboxAppearance;
}

void WinMan::SetCheckboxAppearance(Canvas* value)
{
    checkboxAppearance = value;
}

Canvas* WinMan::GetRadioButtonAppearance()
{
    return radioAppearance;
}

void WinMan::SetRadioButtonAppearance(Canvas* value)
{
    radioAppearance = value;
}

unsigned long WinMan::GetDisplayBits()
{
    return displayBits;
}

int WinMan::GetDisplay(int mask)
{
    return displayBits & mask;
}

void WinMan::SetDisplay(int value)
{
    displayBits = value;
}

void WinMan::Quit()
{
    quit = 1;
}

Canvas* WinMan::LoadMouseCursor(int)
{
    return 0;
}

int Dialog::GetResult()
{
    return result;
}

void WinMan::ClearMessages(Window* value)
{
    messages->Clear(value);
}

void WinMan::ClearTimerMessages(Window* window, int id)
{
    messages->ClearTimer(window, id);
}

void WinMan::AddMessage(tagMessage* message)
{
    messages->Add(message);
}

void WinMan::ClearKeyboardMessages(Window* window)
{
    ClearPendingKeyboard(window);
}

void WinMan::ClearMouseMessages(Window* window)
{
    ClearPendingMouse(window);
}

void WinMan::KillTimer(Window* window, int id)
{
    timers->Kill(window, id);
}

void WinMan::PauseTimer(Window* window, int id)
{
    timers->Pause(window, id);
}

void WinMan::PauseTimers(Window* window, int id)
{
    timers->Pause(window, id);
}

void WinMan::UnpauseTimer(Window* window, int id)
{
    timers->Unpause(window, id);
}

void WinMan::UnpauseTimers(Window* window, int id)
{
    timers->Unpause(window, id);
}

void WinMan::KillTimer(int id, Window* target)
{
    timers->Kill(target, id);
}

int WinMan::SetTimer(int delay, int id, Window* target)
{
    return timers->Set(target, id, delay);
}

int WinMan::SetTimer(Window* window, int id, int delay)
{
    return timers->Set(window, id, delay);
}

int WinMan::LockSurface()
{
    return screen->LockSurface(&paintDescription);
}

void WinMan::UnlockSurface()
{
    screen->UnlockSurface(&paintDescription);
}

void WindowTimers::Pause(Window* window, int id)
{
    SetPaused(window, id, 1);
}

void WindowTimers::Unpause(Window* window, int id)
{
    SetPaused(window, id, 0);
}

WindowMessages::WindowMessages()
{
    count = 0;
    first = -1;
    last = -1;
}

WindowMessages::~WindowMessages()
{
}

int WindowMessages::NextIndex()
{
    int index = last;
    if (++index > 32)
        index = 0;
    return index;
}

void WindowMessages::ClearLinks()
{
    first = -1;
    last = -1;
}

int WindowMessages::Take(tagMessage* message)
{
    if (first < 0)
        return 0;
    *message = entries[first];
    first = entries[first].next;
    if (first >= 0)
        entries[first].previous = -1;
    else
        last = -1;
    --count;
    return 1;
}

void WindowMessages::Clear(Window* window)
{
    int index = first;
    while (index > 0) {
        if (entries[index].window == window) {
            entries[index].window = 0;
            entries[index].type = 0;
        }
        index = entries[index].next;
    }
}

void WindowMessages::ClearTimer(Window* window, int id)
{
    int index = first;
    while (index > 0) {
        if (!window || (entries[index].window == window && (entries[index].parameter == id || id == -1))) {
            entries[index].window = 0;
            entries[index].type = 0;
        }
        index = entries[index].next;
    }
}

WindowTimers::WindowTimers()
{
    for (int i = 0; i < 10; ++i)
        windowTimerEntries[i].window = 0;
    pendingWindowTimers = 0;
    active = 0;
}

void WindowTimers::SetPaused(Window* window, int id, int paused)
{
    struct { int index; WindowTimerEntry* cursor; } scan;
    scan.cursor = windowTimerEntries;
    if (!window) {
        for (scan.index = 0; scan.index < 10; ++scan.index) {
            if (scan.cursor->window)
                scan.cursor->paused = paused;
            ++scan.cursor;
        }
    } else {
        for (scan.index = 0; scan.index < 10; ++scan.index) {
            if (scan.cursor->window == window && (scan.cursor->id == id || id == -1))
                scan.cursor->paused = paused;
            ++scan.cursor;
        }
    }
}

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
extern "C" void __stdcall WindowTimerTick(void*, unsigned int, unsigned int, unsigned long);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTimer(void*, unsigned int, unsigned int,
    void (__stdcall *)(void*, unsigned int, unsigned int, unsigned long));
extern "C" __declspec(dllimport) int __stdcall KillTimer(void*, unsigned int);

void WindowMessages::Add(tagMessage* message)
{
    if (last >= 0) {
        if (message->type >= 0x200 && message->type <= 0x209) {
            if (entries[last].type == 0x200) {
                memcpy(&entries[last], message, 20);
                return;
            } else if (entries[last].previous >= 0 && entries[entries[last].previous].type == 0x200) {
                memcpy(&entries[entries[last].previous], message, 20);
                return;
            }
        }
        if (message->type == 0x113) {
            if (entries[last].type == 0x113) {
                memcpy(&entries[last], message, 20);
                return;
            } else if (entries[last].previous >= 0 && entries[entries[last].previous].type == 0x113) {
                memcpy(&entries[entries[last].previous], message, 20);
                return;
            }
        }
    }
    if (count < 32) {
        int oldLast = last;
        last = NextIndex();
        ++count;
        entries[last] = *message;
        if (oldLast >= 0)
            entries[oldLast].next = last;
        entries[last].previous = oldLast;
        entries[last].next = -1;
        if (first < 0)
            first = last;
    } else {
        // A full queue drops the incoming message.
    }
}

int WindowTimers::Set(Window* window, int id, int delay)
{
    if (!active)
        systemTimer = ::SetTimer(0, 0, 54, WindowTimerTick);
    ++active;
    for (int index = 0; index < 10; ++index) {
        if (!windowTimerEntries[index].window) {
            windowTimerEntries[index].window = window;
            windowTimerEntries[index].period = delay / 55;
            if (!windowTimerEntries[index].period)
                windowTimerEntries[index].period = 1;
            windowTimerEntries[index].remaining = windowTimerEntries[index].period;
            windowTimerEntries[index].id = id;
            windowTimerEntries[index].fired = 0;
            return 1;
        }
    }
    return 0;
}

void WindowTimers::Kill(Window* window, int id)
{
    struct { int index; WindowTimerEntry* cursor; } scan;
    scan.cursor = windowTimerEntries;
    for (scan.index = 0; scan.index < 10; ++scan.index) {
        if (!window || (scan.cursor->window == window && (scan.cursor->id == id || id == -1))) {
            windowManager->ClearTimerMessages(scan.cursor->window, scan.cursor->id);
            scan.cursor->window = 0;
            scan.cursor->fired = 0;
            scan.cursor->paused = 0;
            if (--active <= 0) {
                ::KillTimer(0, systemTimer);
                break;
            }
            if (window && id != -1)
                break;
        }
        ++scan.cursor;
    }
}

void WindowTimers::PostPending()
{
    if (!pendingWindowTimers)
        return;
    tagMessage message;
    for (int index = 0; index < 10; ++index) {
        if (windowTimerEntries[index].fired) {
            windowTimerEntries[index].fired = 0;
            message.type = 0x113;
            message.parameter = windowTimerEntries[index].id;
            message.window = windowTimerEntries[index].window;
            windowManager->AddMessage(&message);
        }
    }
    pendingWindowTimers = 0;
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" unsigned long timerTicks, timerStart, timerElapsed, timerMeanInterval;
extern "C" int timerPulses, timerCountdown, timerResetInterval, timerIntervalExpired;

extern "C" void __stdcall WindowTimerTick(void*, unsigned int, unsigned int, unsigned long)
{
    ++timerTicks;
    if (!timerStart)
        timerStart = GetTickCount();
    timerElapsed = GetTickCount() - timerStart;
    timerMeanInterval = timerElapsed / timerTicks;
    ++timerPulses;
    if (timerCountdown)
        --timerCountdown;
    if (!timerCountdown) {
        timerCountdown = timerResetInterval;
        timerIntervalExpired = 1;
    }
    if (!windowManager)
        return;
    WindowTimerEntry* cursor = windowTimerEntries;
    for (int index = 0; index < 10; ++index) {
        if (cursor->window && !cursor->paused) {
            if (!--cursor->remaining) {
                cursor->remaining = cursor->period;
                cursor->fired = 1;
                cursor->window->OnTimer(cursor->id);
            }
        }
        ++cursor;
    }
}
