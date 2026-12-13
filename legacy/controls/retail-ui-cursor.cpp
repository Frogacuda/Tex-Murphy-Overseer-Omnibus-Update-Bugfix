#define RETAIL_CURSOR_BACKGROUND_RECT
// Small mouse-cursor presentation methods (the object WinMan keeps at
// offset 0xD4). Only the fields these bodies touch are named.
#include "window-layout.h"

struct tagPOINT {
    long x;
    long y;
};

struct tagRECT {
    long left;
    long top;
    long right;
    long bottom;
};

extern "C" {
    __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT* point);
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);
    __declspec(dllimport) int __stdcall ClipCursor(const tagRECT* area);
    __declspec(dllimport) int __stdcall GetSystemMetrics(int index);
}

class MouseCursor {
    int kind;
    unsigned char unknown04[0x0C];
    int hotX;
    int hotY;
    int width;
    int height;
    int unknown20;
    int image;
    unsigned char unknown28[0x114];
    friend struct CursorManagerView;
    friend class CursorPresentation;
public:
    int HotX() { return hotX; }
    int HotY() { return hotY; }
    int Width() { return width; }
    int Height() { return height; }
    void CopyTo(MouseCursor* target);
    int Kind() { return kind; }
};

struct CursorScreen {
    int unknown00;
    int unknown04;
    int width;
    int height;

    int Width() { return width; }
    int Height() { return height; }
};

class CursorSurface {
public:
    void Blit(int x, int y, CursorScreen* source, Rect area);
};

class CursorPresentation {
    friend struct CursorManagerView;
    unsigned char unknown00[0x20];
    CursorScreen* screen;
    Rect clip;
    int hideLevel;
    MouseCursor current;
    CursorSurface* background;
    unsigned char unknown178[8];
    int shown;
    int x;
    int y;
public:
    Rect CursorRect();
    void SaveBackground();
    void SaveUnder(CursorScreen* source, CursorSurface* target, int left, int top)
    {
        if (current.image) {
            target->Blit(0, 0, source, Rect(left - current.hotX, top - current.hotY,
                                            left - current.hotX + current.width - 1,
                                            top - current.hotY + current.height - 1, 1));
            return;
        }
    }
    void GetCursor(MouseCursor* cursor);
    void GetPosition(long* x, long* y);
    void SuspendDrawing(int update);
    void ResumeDrawing();
    void Hide(int level, int update);
    void Show(int level);
    int HideLevel();
    int LeftButtonDown();
    int LeftButtonUp();
    void ClipTo(int left, int top, int right, int bottom);
    void ClipToScreen();
    int IsHidden();
    int ButtonDown(int button, int clear);
    int ButtonToggled(int button);
    void SetClip(Rect* area);
    void ResetClip();
    Window* WindowAt(int x, int y);
    void Animate();
};

struct CursorManagerView {
    int quit;
    Window* root;
    unsigned char unknown08[0xCC];
    CursorPresentation* cursor;

    Window* HitTest(int x, int y) { return ((WinMan*)this)->InWindow(root, x, y); }
    CursorPresentation* Cursor() { return cursor; }
    int WaitCursorShown() { return Cursor()->current.kind == 0x82 ? 1 : 0; }
};

extern int cursorAnimationEnabled;

inline int ScreenHeightOf(CursorScreen* screen) { return screen->Height(); }
inline int ScreenWidthOf(CursorScreen* screen) { return screen->Width(); }

void CursorPresentation::GetCursor(MouseCursor* cursor)
{
    cursor->CopyTo(&current);
}

void CursorPresentation::GetPosition(long* x, long* y)
{
    tagPOINT point;

    GetCursorPos(&point);
    *x = point.x;
    *y = point.y;
}

void CursorPresentation::Hide(int level, int update)
{
    if (hideLevel >= 1) {
        hideLevel = 1;
        SuspendDrawing(update);
    }
    if (level <= 0)
        hideLevel = level;
}

void CursorPresentation::Show(int level)
{
    if (hideLevel < 1) {
        hideLevel = 0;
        ResumeDrawing();
    }
    if (level >= 1)
        hideLevel = level;
}

int CursorPresentation::HideLevel()
{
    return hideLevel;
}

int CursorPresentation::LeftButtonDown()
{
    return (GetAsyncKeyState(1) & 0x8000) ? 1 : 0;
}

int CursorPresentation::LeftButtonUp()
{
    return (GetAsyncKeyState(1) & 0x8000) ? 0 : 1;
}

void CursorPresentation::ClipTo(int left, int top, int right, int bottom)
{
    tagRECT area;

    area.left = left;
    area.top = top;
    area.bottom = bottom;
    area.right = right;
    ClipCursor(&area);
}

void CursorPresentation::ClipToScreen()
{
    ClipTo(0, 0, screen->Width() - 1, screen->Height() - 1);
}

int CursorPresentation::IsHidden()
{
    return hideLevel > 0 ? 1 : 0;
}

int CursorPresentation::ButtonDown(int button, int clear)
{
    int key;
    int down;

    if (GetSystemMetrics(0x17)) {
        if (button == 0)
            key = 2;
        else if (button == 1)
            key = 1;
    } else {
        if (button == 0)
            key = 1;
        else if (button == 1)
            key = 2;
    }
    if (GetAsyncKeyState(key) & 0x8000)
        down = 1;
    else
        down = 0;
    if (clear)
        windowManager->ClearMouseMessages(0);
    return down;
}

int CursorPresentation::ButtonToggled(int button)
{
    int key;

    if (GetSystemMetrics(0x17)) {
        if (button == 0)
            key = 2;
        else if (button == 1)
            key = 1;
    } else {
        if (button == 0)
            key = 1;
        else if (button == 1)
            key = 2;
    }
    return (GetAsyncKeyState(key) & 1) ? 1 : 0;
}

void CursorPresentation::SetClip(Rect* area)
{
    tagPOINT point;

    clip = *area;
    GetCursorPos(&point);
    if (clip.Left() > point.x)
        point.x = clip.Left();
    if (clip.Right() < point.x)
        point.x = clip.Right();
    if (clip.Top() > point.y)
        point.y = clip.Top();
    if (clip.Bottom() < point.y)
        point.y = clip.Bottom();
    ClipTo(clip.Left(), clip.Top(), clip.Right(), clip.Bottom());
}

void CursorPresentation::ResetClip()
{
    clip.Left(0);
    clip.Top(0);
    clip.Bottom(screen->Height() - 1);
    clip.Right(screen->Width() - 1);
    ClipTo(clip.Left(), clip.Top(), clip.Right(), clip.Bottom());
}

// The window under a point: the window holding the focus capture when there
// is one, else the topmost window from the root.
Window* CursorPresentation::WindowAt(int x, int y)
{
    Window* hit;

    if (windowManager->FocusCapture()) {
        hit = windowManager->InWindow(windowManager->FocusCapture(), x, y);
        if (!hit)
            hit = windowManager->FocusCapture();
    } else {
        hit = ((CursorManagerView*)windowManager)->HitTest(x, y);
    }
    return hit;
}

// Multimedia timer callback that steps the animated wait cursor.
void __stdcall CursorTimer(unsigned int id, unsigned int message, unsigned long user, unsigned long first, unsigned long second)
{
    if (windowManager && ((CursorManagerView*)windowManager)->WaitCursorShown() && cursorAnimationEnabled)
        ((CursorManagerView*)windowManager)->cursor->Animate();
}

// The screen rectangle the current cursor image covers.
Rect CursorPresentation::CursorRect()
{
    Rect area;

    area.Top(y - current.HotY());
    area.Left(x - current.HotX());
    area.Right(x - current.HotX() + current.Width());
    area.Bottom(y - current.HotY() + current.Height());
    return area;
}

// Copies the screen under the cursor image into the background canvas.
void CursorPresentation::SaveBackground()
{
    if (shown) {
        SaveUnder(screen, background, x, y);
    }
}
