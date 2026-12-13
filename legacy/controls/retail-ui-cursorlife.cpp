// Mouse-cursor presenter construction and teardown. Compiled with /GX: the
// current-cursor member's destructor needs an unwind entry. The class view
// here names every field these two bodies set.
#define RETAIL_WINDOW_DRAWING_WRAPPERS
#define RETAIL_WINMAN_DESTRUCTOR
#include "window-layout.h"

struct tagRECT;

struct tagTIMECAPS {
    unsigned int wPeriodMin;
    unsigned int wPeriodMax;
};

extern "C" {
    __declspec(dllimport) void* __stdcall GetCursor(void);
    __declspec(dllimport) int __stdcall ClipCursor(const tagRECT* area);
    __declspec(dllimport) unsigned int __stdcall timeGetDevCaps(tagTIMECAPS* caps, unsigned int size);
    __declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int period);
    __declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int period);
    __declspec(dllimport) unsigned int __stdcall timeSetEvent(unsigned int delay, unsigned int resolution,
        void (__stdcall* callback)(unsigned int, unsigned int, unsigned long, unsigned long, unsigned long),
        unsigned long user, unsigned int flags);
    __declspec(dllimport) unsigned int __stdcall timeKillEvent(unsigned int id);
}

void __stdcall CursorTimer(unsigned int id, unsigned int message, unsigned long user,
                           unsigned long reserved1, unsigned long reserved2);

extern unsigned int cursorTimerEvent;

class CursorCanvas {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
public:
    virtual ~CursorCanvas();
    CursorCanvas* Duplicate();
};

class MouseCursor {
    int kind;
    unsigned char unknown04[0x138];
public:
    MouseCursor(int resource);
    ~MouseCursor();
    void SetKind(int value) { kind = value; }
};

class CursorPresentation {
    MouseCursor* saved;
    MouseCursor* pending;
    int active;
    int unknown0C;
    int unknown10;
    int unknown14;
    int unknown18;
    int unknown1C;
    CursorCanvas* screen;
    Rect clip;
    int hideLevel;
    MouseCursor current;
    CursorCanvas* background;
    int unknown178;
    int unknown17C;
    int shown;
    int x;
    int y;
    int drawing;
    char suspended;
public:
    CursorPresentation(CursorCanvas* display);
    ~CursorPresentation();
    void ResetClip();
};

// The cursor is animated from a 50 ms multimedia timer when the system
// timer resolution allows it.
CursorPresentation::CursorPresentation(CursorCanvas* display)
    : current((int)GetCursor())
{
    tagTIMECAPS caps;

    active = 1;
    hideLevel = 1;
    screen = display->Duplicate();
    unknown0C = 0;
    unknown10 = 0;
    unknown14 = 0;
    unknown18 = 0;
    unknown1C = 0;
    ResetClip();
    current.SetKind(0x81);
    background = 0;
    unknown178 = 0;
    unknown17C = 0;
    shown = 0;
    saved = 0;
    pending = 0;
    drawing = 1;
    suspended = 0;
    timeGetDevCaps(&caps, 8);
    if (caps.wPeriodMin > 8)
        return;
    timeBeginPeriod(50);
    cursorTimerEvent = timeSetEvent(50, 10, CursorTimer, 0, 1);
}

CursorPresentation::~CursorPresentation()
{
    timeKillEvent(cursorTimerEvent);
    timeEndPeriod(50);
    if (screen)
        delete screen;
    if (background)
        delete background;
    if (saved)
        delete saved;
    if (pending)
        delete pending;
    ClipCursor(0);
}

class WindowMessages {
public:
    ~WindowMessages();
};

class WindowTimers {
    int unused;
};

extern char windowSystemActive;

WinMan::~WinMan()
{
    windowSystemActive = 0;
    if (timers)
        delete timers;
    if (cursor)
        delete cursor;
    if (root)
        delete root;
    if (messages)
        delete messages;
    if (screen)
        delete (CursorCanvas*)screen;
    windowManager = 0;
}
