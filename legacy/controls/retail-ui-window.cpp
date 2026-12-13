#define RETAIL_WINDOW_DRAWING_WRAPPERS
#include "window-layout.h"

extern "C" {
    char* __cdecl strcpy(char*, const char*);
    unsigned int __cdecl strlen(const char*);
}
#pragma intrinsic(strlen, strcpy)

struct MediaRect {
    long left, top, right, bottom;
};

class MovieOverlay {
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;

public:
    virtual ~MovieOverlay();
};

class OverlaySurface {
public:
    unsigned char unknown00[0x5e];
    unsigned short low : 3;
    unsigned short keyed : 1;
    unsigned short mode : 4;
    unsigned short other : 8;

    static int DisableKey(Canvas*& canvas)
    {
        int previous = ((OverlaySurface*)canvas)->keyed;
        ((OverlaySurface*)canvas)->keyed = 0;
        canvas->SetRasterMode(((OverlaySurface*)canvas)->mode, -1);
        return previous;
    }
    static int Unkey1(Canvas*& canvas) { return DisableKey(canvas); }
    static int Unkey2(Canvas*& canvas) { return Unkey1(canvas); }
    static int Unkey3(Canvas*& canvas) { return Unkey2(canvas); }
    static int Unkey4(Canvas*& canvas) { return Unkey3(canvas); }
};

extern WinMan* windowManager;
extern int windowHidingEnabled;
extern int windowHideChildren;

void Window::Show()
{
    Canvas* target;
    Window* child;

    if (style & 2)
        return;
    if (!rootWindow && !unknown10 && restore) {
        target = windowManager->BeginPaint(this);
        unknown10 = (int)target->CaptureOverlay(*(MediaRect*)&WindowRect());
        windowManager->EndPaint();
    }
    rootWindow = 1;
    Paint();
    unknown08 = 1;
    child = FirstChild();
    while (child) {
        child->Show();
        child = child->NextSibling();
    }
}

void Window::Hide(int restoreBackground)
{
    int visible;
    Rect area;

    if (!windowHidingEnabled)
        return;
    visible = IsVisible();
    if (rootWindow) {
        if (windowHideChildren) {
            Window* child;
            windowHideChildren = 0;
            child = FirstChild();
            while (child) {
                child->Hide(restoreBackground);
                child = child->NextSibling();
            }
            windowHideChildren = 1;
        } else {
            Window* child;
            child = FirstChild();
            while (child) {
                child->Hide(restoreBackground);
                child = child->NextSibling();
            }
        }
        if (restore && unknown10 && rootWindow && restoreBackground) {
            Canvas* target = windowManager->BeginPaint(this);
            target->SetRasterMode(0, -1);
            OverlaySurface::Unkey4(target);
            target->BlitOverlay(bounds.left, bounds.top, (MovieOverlay*)unknown10);
            delete (MovieOverlay*)unknown10;
            unknown10 = 0;
            windowManager->EndPaint();
        } else if (!restoreBackground && unknown10) {
            delete (MovieOverlay*)unknown10;
            unknown10 = 0;
        }
        rootWindow = 0;
        unknown08 = 0;
    }
}

inline int HeightOf(Rect& area) { return area.Height(); }
inline int WidthOf(Rect& area) { return area.Width(); }

inline int LeftOf(Rect& area) { return area.Left(); }
inline int TopOf(Rect& area) { return area.Top(); }

// The right edge is written through a long parameter; VC++ 4.2 orders the
// inline argument temporaries by type, which places it below the bottom edge.
struct WindowBounds : Rect {
    void SetRight(long x) { right = x; }
    void SetBottom(int y) { bottom = y; }
};

void Window::ChangePosition(int x, int y)
{
    int width;
    int height;

    height = HeightOf(bounds);
    width = WidthOf(bounds);
    bounds.Left(x);
    bounds.Top(y);
    ((WindowBounds&)bounds).SetRight(LeftOf(bounds) + width - 1);
    ((WindowBounds&)bounds).SetBottom(TopOf(bounds) + height - 1);
}

void Window::Move(int x, int y)
{
    int xOff = x - ListLeft();
    int yOff = y - ListTop();
    int shown;
    Window* child;

    if (!xOff && !yOff)
        return;
    shown = rootWindow;
    if (shown)
        Hide(1);
    ChangePosition(x, y);
    child = FirstChild();
    while (child) {
        child->Move(child->ListLeft() + xOff, child->ListTop() + yOff);
        child = child->NextSibling();
    }
    if (shown)
        Show();
}

void Window::Size(int x, int y, int fromRight)
{
    int xOff;
    int yOff;
    int shown;
    Window* child;

    if (fromRight)
        xOff = x - ListRight();
    else
        xOff = ListLeft() - x;
    yOff = y - ListBottom();
    if (!xOff && !yOff)
        return;
    shown = rootWindow;
    if (shown)
        Hide(1);
    if (fromRight)
        bounds.Right(x);
    else
        bounds.Left(x);
    bounds.Bottom(y);
    child = FirstChild();
    while (child) {
        child->ParentSized(xOff, yOff);
        child = child->NextSibling();
    }
    if (shown)
        Show();
}

#pragma pack(push, 1)
struct WindowColor { unsigned char red, green, blue; };
#pragma pack(pop)

class ClearSurface {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
public:
    virtual WindowColor SetColor(WindowColor color);
};

void Window::ClearWindow()
{
    WindowColor black;
    Canvas* target;

    black.blue = 0;
    black.green = 0;
    black.red = 0;
    target = windowManager->BeginPaint(0);
    Canvas::Fill(target, 1);
    ((ClearSurface*)target)->SetColor(black);
    target->DrawRectangle(*(MediaRect*)&bounds);
    windowManager->EndPaint();
}

char Window::GetHotKey()
{
    unsigned char* label = (unsigned char*)text;

    if (label) {
        while (*label) {
            if (*label == '&')
                return label[1] | 0x20;
            label++;
        }
    }
    return 0;
}

void Window::OnLoseAppFocus()
{
    Window* child;

    windowHidingEnabled = 0;
    child = FirstChild();
    while (child) {
        child->OnLoseAppFocus();
        child = child->NextSibling();
    }
}

void Window::OnAcquireAppFocus()
{
    Window* child;

    windowHidingEnabled = 0;
    child = FirstChild();
    while (child) {
        child->OnAcquireAppFocus();
        child = child->NextSibling();
    }
}

// One entry per bevel side: the raster mode, then the raised and lowered colors.
struct SHADE_STR {
    unsigned char mode;
    unsigned char raised[3];
    unsigned char lowered[3];
    unsigned char unused;
};

struct ShadeSides {
    SHADE_STR side[4];
};

extern SHADE_STR shadeRectColors[4];

void Window::SetShadeRectColors(SHADE_STR colors[])
{
    *(ShadeSides*)shadeRectColors = *(ShadeSides*)colors;
}

void SetDefaultShadeRectColors(SHADE_STR colors[])
{
    *(ShadeSides*)shadeRectColors = *(ShadeSides*)colors;
}

// Canvas drawing entry points that window code reaches through thin wrappers.
struct WindowKey { unsigned long value; };

class WindowSurface {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
public:
    virtual Canvas* CreateCompatible(int width, int height);
    virtual ~WindowSurface();
    virtual void Reserved9();
    virtual WindowKey MakeKey(int red, int green, int blue);
    virtual WindowColor SetColor(WindowColor color);

    void LineTo(int x, int y);
    WindowKey Plot();
    WindowKey Plot(int x, int y);
    void DrawRectangle(Rect area);
    void Blit(int x, int y, Canvas* source);
    void StretchBlit(Rect area, Canvas* source, Rect sourceArea);
};

void Window::SetColor(Canvas* canvas, unsigned long color)
{
    ((WindowSurface*)canvas)->MakeKey(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);
}

void Window::SetInk(Canvas* canvas, unsigned long mode, int parameter)
{
    canvas->SetRasterMode(mode, parameter);
}

void Window::MoveTo(Canvas* canvas, int x, int y)
{
    Canvas::MovePen(canvas, x, y);
}

void Window::LineTo(Canvas* canvas, int x, int y)
{
    ((WindowSurface*)canvas)->LineTo(x, y);
}

void Window::Fill(Canvas* canvas, int value)
{
    Canvas::Fill(canvas, value);
}

void Window::DrawRect(Canvas* canvas, Rect area)
{
    ((WindowSurface*)canvas)->DrawRectangle(area);
}

void Window::DrawTextA(Canvas* canvas, char* label)
{
    canvas->DrawText(label, 0);
}

void Window::Blit(Canvas* canvas, int x, int y, Canvas* source)
{
    ((WindowSurface*)canvas)->Blit(x, y, source);
}

void Window::StretchBlit(Canvas* canvas, Rect area, Canvas* source, Rect sourceArea)
{
    ((WindowSurface*)canvas)->StretchBlit(area, source, sourceArea);
}

Canvas* Window::CreateCanvas(int width, int height)
{
    return ((WindowSurface*)windowManager->Screen())->CreateCompatible(width, height);
}

void Window::DestroyCanvas(Canvas* canvas)
{
    delete (WindowSurface*)canvas;
}

void Window::SetText(char* label, int borrowed)
{
    if (text)
        delete text;
    text = 0;
    if (label && !borrowed) {
        text = new char[strlen(label) + 1];
        strcpy(text, label);
    } else {
        text = label;
    }
    OnSetText();
}

void Window::Center()
{
    Rect screen = windowManager->Root()->WindowRect();
    int cx = (screen.Width() - WidthOf(bounds)) / 2;
    int cy = (screen.Height() - HeightOf(bounds)) / 2;

    Move(cx, cy);
}

#define SURFACE ((WindowSurface*)canvas)

void Window::LowerRect(Canvas* canvas, Rect area)
{
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[6]);
    Canvas::MovePen(canvas, area.Right(), area.Top());
    SURFACE->LineTo(area.Left(), area.Top());
    SURFACE->LineTo(area.Left(), area.Bottom());
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[0]);
    SURFACE->Plot();
    Canvas::MovePen(canvas, area.Left() + 1, area.Bottom());
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[3]);
    SURFACE->LineTo(area.Right(), area.Bottom());
    SURFACE->LineTo(area.Right(), area.Top());
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[0]);
    SURFACE->Plot();
}

void Window::RaiseRect(Canvas* canvas, Rect area)
{
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[3]);
    Canvas::MovePen(canvas, area.Right(), area.Top());
    SURFACE->LineTo(area.Left(), area.Top());
    SURFACE->LineTo(area.Left(), area.Bottom());
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[0]);
    SURFACE->Plot();
    Canvas::MovePen(canvas, area.Left() + 1, area.Bottom());
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[6]);
    SURFACE->LineTo(area.Right(), area.Bottom());
    SURFACE->LineTo(area.Right(), area.Top());
    SURFACE->SetColor(*(WindowColor*)&controlColors.unknown[0]);
    SURFACE->Plot();
}

void Window::OnRefresh(int redraw)
{
    Canvas* target;
    Window* child;

    windowHidingEnabled = 1;
    if (rootWindow) {
        if (unknown10)
            delete (MovieOverlay*)unknown10;
        unknown10 = 0;
        if (restore) {
            target = windowManager->BeginPaint(this);
            unknown10 = (int)target->CaptureOverlay(*(MediaRect*)&WindowRect());
            windowManager->EndPaint();
        }
        unknown08 = 0;
        if (redraw)
            Paint();
        unknown08 = 1;
    }
    child = FirstChild();
    while (child) {
        child->OnRefresh(1);
        child = child->NextSibling();
    }
}

extern unsigned long focusRectColor;

void Window::FocusRect(Canvas* canvas, Rect area)
{
    int previous = canvas->SetRasterMode(1, -1);
    int pos;

    Canvas::SetColor(canvas, focusRectColor);
    for (pos = area.Left(); pos < area.Right(); pos += 2) {
        SURFACE->Plot(pos, area.Top());
        SURFACE->Plot(pos, area.Bottom());
    }
    for (pos = area.Top(); pos < area.Bottom(); pos += 2) {
        SURFACE->Plot(area.Left(), pos);
        SURFACE->Plot(area.Right(), pos);
    }
    canvas->SetRasterMode(previous, -1);
}

#define SHADE_COLOR(shade, raised)                                                             \
    if (raised)                                                                                \
        SURFACE->MakeKey(shade->raised[0], shade->raised[1], shade->raised[2]);              \
    else                                                                                       \
        SURFACE->MakeKey(shade->lowered[0], shade->lowered[1], shade->lowered[2])

void Window::ShadeRect(Canvas* canvas, Rect area, int width, int raised)
{
    SHADE_STR* edge = shadeRectColors;
    unsigned char bevel;
    int size;
    int cx;
    int cy;
    int step;

    SHADE_COLOR(edge, raised);
    bevel = width;
    cx = area.left;
    size = WidthOf(area);
    canvas->SetRasterMode(5, edge->mode);
    for (step = 0; step < bevel; step++) {
        Canvas::MovePen(canvas, cx, area.Top() + step);
        SURFACE->LineTo(cx + size, area.Top() + step);
        cx++;
        size -= 2;
    }
    edge++;
    SHADE_COLOR(edge, raised);
    cy = area.top;
    size = HeightOf(area);
    for (step = 0; step < bevel; step++) {
        Canvas::MovePen(canvas, area.Left() + step, cy);
        SURFACE->LineTo(area.Left() + step, cy + size);
        cy++;
        size -= 2;
    }
    cx = area.left;
    size = WidthOf(area);
    edge++;
    SHADE_COLOR(edge, raised);
    canvas->SetRasterMode(5, edge->mode);
    for (step = 0; step < bevel; step++) {
        Canvas::MovePen(canvas, cx, area.Bottom() - step);
        SURFACE->LineTo(cx + size - 1, area.Bottom() - step);
        cx++;
        size -= 2;
    }
    edge++;
    SHADE_COLOR(edge, raised);
    cy = area.top;
    size = HeightOf(area);
    for (step = 0; step < bevel; step++) {
        Canvas::MovePen(canvas, area.Right() - step, cy);
        SURFACE->LineTo(area.Right() - step, cy + size - 1);
        cy++;
        size -= 2;
    }
}

// Canvas clip state used while a window repaints part of the screen.
#define CLIP_STATE ((WindowClipState*)canvas)

struct WindowClipState {
    unsigned char unknown00[8];
    int width;
    int height;
    unsigned char unknown10[0x10];
    Rect clipRectangle;
    Rect drawableRectangle;

    static Rect LimitDrawing(Canvas*& canvas, Rect area)
    {
        Rect previous = CLIP_STATE->drawableRectangle;
        CLIP_STATE->drawableRectangle = area.Intersect(Rect(0, 0, CLIP_STATE->width - 1, CLIP_STATE->height - 1, 1));
        CLIP_STATE->clipRectangle = CLIP_STATE->clipRectangle.Intersect(CLIP_STATE->drawableRectangle);
        return previous;
    }
    static void ResetDrawing(Canvas*& canvas)
    {
        CLIP_STATE->drawableRectangle = Rect(0, 0, CLIP_STATE->width - 1, CLIP_STATE->height - 1, 1);
        CLIP_STATE->clipRectangle = CLIP_STATE->drawableRectangle;
    }
};

void Window::RepaintArea(Rect* area)
{
    Rect childBounds;
    Canvas* target;
    Window* child;

    if (!IsVisible())
        return;
    target = windowManager->BeginPaint(0);
    WindowClipState::LimitDrawing(target, *area);
    target->SetRasterMode(0, -1);
    Paint();
    child = FirstChild();
    while (child) {
        childBounds = child->WindowRect();
        if (childBounds.Top() > area->Bottom() || childBounds.Bottom() < area->Top() ||
            childBounds.Left() > area->Right() || childBounds.Right() < area->Left()) {
            // The child lies outside the repainted area; the retail build keeps
            // this empty branch, which places the paint call in the else arm.
        } else {
            child->Paint();
        }
        child = child->NextSibling();
    }
    WindowClipState::ResetDrawing(target);
    windowManager->EndPaint();
}

#pragma pack(push, 1)
// Dialog fields beyond the Window base, as the customization methods use them.
struct DialogLayout {
    unsigned char window[0x84];
    int closed;
    int result;
    unsigned char unknown8C[0xC];
    int ended;
    unsigned char unknown9C[0x35];
    Canvas* texture;
    int tiled;
    AAFont* font;
    unsigned char unknownDD[4];
    int customE1;
    int customE5;
    int customE9;
    int customED;
    int customF1;
    int customF5;
    int borderWidth;
};
#pragma pack(pop)

#define DIALOG ((DialogLayout*)this)

void Dialog::Customize(Canvas* texture, int tiled, AAFont* font, int a, int b, int c, int d, int e, int f)
{
    if (texture)
        DIALOG->texture = texture;
    DIALOG->tiled = tiled;
    if (DIALOG->tiled)
        DIALOG->borderWidth = 5;
    else
        DIALOG->borderWidth = 0;
    if (font)
        DIALOG->font = font;
    if (a > 0)
        DIALOG->customE1 = a;
    if (b > 0)
        DIALOG->customE5 = b;
    if (c >= 0)
        DIALOG->customE9 = c;
    if (d >= 0)
        DIALOG->customED = d;
    if (e > 0)
        DIALOG->customF1 = e;
    if (f > 0)
        DIALOG->customF5 = f;
}

void Dialog::BorderWidth(int width)
{
    if (width >= 0)
        DIALOG->borderWidth = width;
    else
        DIALOG->borderWidth = 0;
}

void Dialog::EndDialog(int value)
{
    DIALOG->result = value;
    DIALOG->ended = 1;
    DIALOG->closed = 1;
}

#pragma pack(push, 1)
struct DialogFlags {
    unsigned char window[0x90];
    int transparent;
    unsigned char unknown94[8];
    Rect titleArea;
    Rect dragArea;
    int dragging;
    int dragX;
    int dragY;
    unsigned char unknownC8[4];
    unsigned char nonMoveable;
    int modal;
};
#pragma pack(pop)

struct WinManState {
    unsigned char unknown00[0x98];
    int userExitKey;
    unsigned char unknown9C[0x14];
    int monkey;
};

inline int UserExitRequested() { return ((WinManState*)windowManager)->userExitKey; }
inline int MonkeyEnabled() { return ((WinManState*)windowManager)->monkey; }

Window* Dialog::GetDlgItem(int id)
{
    Window* child = FirstChild();
    while (child) {
        if (child->GetID() == id)
            return child;
        child = child->NextSibling();
    }
    return 0;
}

void Dialog::OnKeyDown(int key)
{
    Window* help;

    if (key == 0x70) {
        help = GetDlgItem(9);
        if (help)
            OnCommand(help, 100);
        return;
    }
}

void Dialog::SetOpaque()
{
    if (!IsVisible())
        ((DialogFlags*)this)->transparent = 0;
}

void Dialog::SetTransparent()
{
    if (!IsVisible())
        ((DialogFlags*)this)->transparent = 1;
}

void Dialog::MakeNonMoveable()
{
    ((DialogFlags*)this)->nonMoveable = 1;
}

void Dialog::Move(int x, int y)
{
    // Retail keeps a second jump to the epilogue here; a constant-true
    // branch around the forwarded call reproduces it.
    if (1) {
        Window::Move(x, y);
        return;
    }
}

void Dialog::MovePosition(Window* window, int dx, int dy)
{
    Window* child = window->FirstChild();

    window->ChangePosition(window->ListLeft() + dx, window->ListTop() + dy);
    while (child) {
        MovePosition(child, dx, dy);
        child = child->NextSibling();
    }
}

void Dialog::Show()
{
    if (!UserExitRequested() && !DIALOG->closed)
        Window::Show();
}

void Dialog::SetEnterKeyToDefault()
{
    Window* child = FirstChild();
    while (child) {
        if (ReadStyle(child) & 0x100) {
            child->SetDefault(1);
            return;
        }
        child = child->NextSibling();
    }
}

void Dialog::ClearEnterKeyDefault()
{
    Window* child = FirstChild();
    while (child) {
        if (ReadStyle(child) & 0x100) {
            child->SetDefault(0);
            return;
        }
        child = child->NextSibling();
    }
}

void Dialog::OnChar(int key)
{
    Window* child;

    if (key == 9 && windowManager->InFocus() == this)
        FirstChild()->SetFocus();
    if (key == 0x0D) {
        child = FirstChild();
        while (child) {
            if ((ReadStyle(child) & 0x100) && child->IsEnabled() && child->IsVisible()) {
                OnCommand(child, 100);
                return;
            }
            child = child->NextSibling();
        }
    } else {
        Window::OnChar(key);
    }
}

#define DIALOG_FLAGS ((DialogFlags*)this)

void Dialog::OnLBUp(int x, int y)
{
    if (!DIALOG_FLAGS->dragging)
        return;
    DIALOG_FLAGS->dragging = 0;
    ReleaseFocus();
    if (DIALOG_FLAGS->modal)
        CaptureFocus(0);
    OnMouseMove(x, y);
    DrawSelRect(DIALOG_FLAGS->dragArea);
    Move(DIALOG_FLAGS->dragArea.Left(), DIALOG_FLAGS->dragArea.Top());
}

void Dialog::OnLBDown(int x, int y)
{
    if (DIALOG_FLAGS->nonMoveable)
        return;
    if (DIALOG_FLAGS->titleArea.Left() < x && DIALOG_FLAGS->titleArea.Right() > x &&
        DIALOG_FLAGS->titleArea.Top() < y && DIALOG_FLAGS->titleArea.Bottom() > y) {
        DIALOG_FLAGS->dragging = 1;
        if (windowManager->FocusCapture() == this) {
            ReleaseFocus();
            DIALOG_FLAGS->modal = 1;
        } else {
            DIALOG_FLAGS->modal = 0;
        }
        CaptureFocus(1);
        DIALOG_FLAGS->dragX = x;
        DIALOG_FLAGS->dragY = y;
        DIALOG_FLAGS->dragArea = WindowRect();
        DrawSelRect(DIALOG_FLAGS->dragArea);
    }
    if ((y < ListTop() || y > ListBottom() || x < ListLeft() || x > ListRight()) && MonkeyEnabled())
        EndDialog(2);
}

void Dialog::OnMouseMove(int x, int y)
{
    int shiftX;
    int shiftY;

    if (!DIALOG_FLAGS->dragging)
        return;
    shiftX = x - DIALOG_FLAGS->dragX;
    shiftY = y - DIALOG_FLAGS->dragY;
    DrawSelRect(DIALOG_FLAGS->dragArea);
    DIALOG_FLAGS->dragArea = WindowRect();
    Rect screen = windowManager->Root()->WindowRect();
    if (DIALOG_FLAGS->dragArea.Left() + shiftX < 0)
        shiftX = -DIALOG_FLAGS->dragArea.Left();
    if (DIALOG_FLAGS->dragArea.Right() + shiftX > screen.Right())
        shiftX = screen.Right() - DIALOG_FLAGS->dragArea.Right();
    if (DIALOG_FLAGS->dragArea.Top() + shiftY < 0)
        shiftY = -DIALOG_FLAGS->dragArea.Top();
    if (DIALOG_FLAGS->dragArea.Bottom() + shiftY > screen.Bottom())
        shiftY = screen.Bottom() - DIALOG_FLAGS->dragArea.Bottom();
    DIALOG_FLAGS->dragArea.Left(DIALOG_FLAGS->dragArea.Left() + shiftX);
    DIALOG_FLAGS->dragArea.Right(DIALOG_FLAGS->dragArea.Right() + shiftX);
    DIALOG_FLAGS->dragArea.Top(DIALOG_FLAGS->dragArea.Top() + shiftY);
    DIALOG_FLAGS->dragArea.Bottom(DIALOG_FLAGS->dragArea.Bottom() + shiftY);
    DrawSelRect(DIALOG_FLAGS->dragArea);
}

class AAFont {
public:
    int DialogWidth();
    int DialogHeight();
};

class WindowTimers {
public:
    void PostPending();
};

class MouseCursor;

class CursorPresentation {
    unsigned char unknown00[0x24];
    Rect clip;
public:
    void GetPosition(long* x, long* y);
    void SetClip(Rect* area);
    void SetPosition(int x, int y);
    void GetClip(Rect& area) { area = clip; }
    void SetShape(int shape);
    void SetImage(void* image);
    void SetCursor(MouseCursor* cursor);
    void GetCursor(MouseCursor* cursor);
};

extern int captionWindowBorder;
extern int captionTitleHeight;
extern void (*registeredWindowFunction)(int);
int PumpWindowMessage();
void PumpFilteredMessage();

void WinMan::SetDlgFont(AAFont* font)
{
    Canvas* display = Screen();

    Canvas::SetMovieFont(display, font);
    dialogFont = font;
    captionWindowBorder = font->DialogWidth();
    captionTitleHeight = font->DialogHeight();
}

int WinMan::Dispatch()
{
    if (monkey)
        DoMonkey();
    if (quit || userExitKey)
        return 1;
    while (PumpWindowMessage())
        ;
    return 0;
}

int WinMan::FilteredDispatch()
{
    if (monkey)
        DoMonkey();
    if (quit || userExitKey)
        return 1;
    PumpFilteredMessage();
    timers->PostPending();
    return 0;
}

Window* WinMan::MouseWindow(int x, int y)
{
    Window* window;

    if (FocusCapture()) {
        window = InWindow(windowManager->FocusCapture(), x, y);
        if (!window)
            window = FocusCapture();
    } else {
        window = InWindow(Root(), x, y);
    }
    return window;
}

void WinMan::RegisterFunc(void (*function)(int))
{
    registeredWindowFunction = function;
}

void WinMan::UnRegisterFunc()
{
    registeredWindowFunction = 0;
}

void WinMan::SetCursor(int shape)
{
    cursor->SetShape(shape);
}

void WinMan::SetCursor(void* image)
{
    cursor->SetImage(image);
}

void WinMan::SetCursor(MouseCursor* value)
{
    cursor->SetCursor(value);
}

void WinMan::GetCursor(MouseCursor* value)
{
    cursor->GetCursor(value);
}

extern "C" __declspec(dllimport) int __stdcall ClipCursor(const struct tagRECT* area);
extern "C" int __cdecl rand();


struct ScreenState {
    int unknown00;
    int* paused;
    int width;
    int height;

    int Width() { return width; }
    int Height() { return height; }
    void Pause() { if (paused) *paused = 1; }
    void Resume() { if (paused) *paused = 0; }
};

#define SCREEN_STATE ((ScreenState*)screen)

inline int ScreenHeight(ScreenState* state) { return state->Height(); }
inline int ScreenWidth(ScreenState* state) { return state->Width(); }

struct WinManFocus {
    unsigned char unknown00[0x9C];
    int (__cdecl *taskSwitchFunc)();
    unsigned char unknownA0[0x18];
    long cursorX;
    long cursorY;
    Rect cursorClip;
};

#define FOCUS_STATE ((WinManFocus*)this)

void WinMan::DoMonkey()
{
    int x;
    int y;
    int event = rand() % 30;

    if (event > 3)
        return;
    switch (event) {
    case 1:
        if (!y)
            y = ScreenHeight(SCREEN_STATE) - 1;
        else
            y = 0;
        x = rand() % ScreenWidth(SCREEN_STATE);
        break;
    case 2:
        break;
    default:
        break;
    }
}

void WinMan::KillAppFocus()
{
    windowHidingEnabled = 0;
    if (FOCUS_STATE->taskSwitchFunc) {
        if (FOCUS_STATE->taskSwitchFunc())
            Root()->OnLoseAppFocus();
    } else {
        Root()->OnLoseAppFocus();
    }
    cursor->GetPosition(&FOCUS_STATE->cursorX, &FOCUS_STATE->cursorY);
    cursor->GetClip(FOCUS_STATE->cursorClip);
    ClipCursor(0);
    SCREEN_STATE->Pause();
}

void WinMan::SetAppFocus()
{
    long restored = ddVideo->RestorePrimarySurface();

    Root()->OnAcquireAppFocus();
    cursor->SetClip(&FOCUS_STATE->cursorClip);
    cursor->SetPosition(FOCUS_STATE->cursorX, FOCUS_STATE->cursorY);
    SCREEN_STATE->Resume();
    Root()->OnRefresh(1);
}
