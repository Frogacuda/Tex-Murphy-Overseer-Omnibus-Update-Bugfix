#ifndef OVERSEER_WINDOW_LAYOUT_H
#define OVERSEER_WINDOW_LAYOUT_H

#include "retail-display.h"

extern "C" int __cdecl abs(int value);

class Rect {
public:
    int left;
    int top;
    int right;
    int bottom;

    Rect() { left = top = right = bottom = 0; }

    Rect(int x1, int y1, int x2, int y2, int normalize)
#ifdef RETAIL_OUT_OF_LINE_RECT
    ;
#else
#if defined(RETAIL_CURSOR_BACKGROUND_RECT)
#include "retail-cursor-background-rect.inl"
#elif defined(RETAIL_SCROLL_DRAG_RECT)
#include "retail-scroll-drag-rect.inl"
#else
#include "retail-rect-constructor.inl"
#endif
#endif

    Rect Intersect(Rect area);

    int Left() { return left; }
    int Top() { return top; }
    int Right() { return right; }
    int Bottom() { return bottom; }
    int Height() { return abs(bottom - top) + 1; }
    int HorizontalSpan() { return abs(right - left); }
    static int VerticalSpan(const Rect& area) { return abs(area.bottom - area.top); }
    int Width() { return abs(right - left) + 1; }
    void Left(int value) { left = value; }
    void Top(int value) { top = value; }
    void Right(int value) { right = value; }
    void Bottom(int value) { bottom = value; }
    int Contains(int x, int y)
    {
        return left <= x && right >= x && top <= y && bottom >= y ? 1 : 0;
    }
};

class Canvas;
struct odstruct;

struct ControlColor {
    unsigned char unknown[0x30];
};

class Window {
    int rootWindow;
    int unknown08;
    int restore;
    int unknown10;
    Rect bounds;
    int id;
    char* text;
protected:
    unsigned long style;
private:
    Window* parent;
    Window* firstChild;
    Window* lastChild;
    Window* nextSibling;
    Window* prevSibling;
    Window* previousFocusCapture;
    int unknown48;
    Window* previousNetFocus;
protected:
    ControlColor controlColors;
private:
    int altDown;

public:
    int PaintWidth() { return bounds.HorizontalSpan(); }
    static int PaintHeight(Window* window) { return Rect::VerticalSpan(window->bounds); }
    int Right();
    int Left();
    int Top();
    int Bottom();
    int Height();
    int Width();
    __declspec(dllexport) int GetID() { return id; }
    void SetID(int value);
    unsigned long GetStyle();
    static unsigned long ReadStyle(Window*& window) { return window->style; }
    static void WriteStyle(Window* window, unsigned long value) { window->style = value; }
    void SetStyle(unsigned long value);
    __declspec(dllexport) Window* Parent() { return parent; }
    __declspec(dllexport) Window* FirstChild() { return firstChild; }
    __declspec(dllexport) Window* LastChild() { return lastChild; }
    __declspec(dllexport) Window* NextSibling() { return nextSibling; }
    __declspec(dllexport) Window* PrevSibling() { return prevSibling; }
    __declspec(dllexport) Rect WindowRect() { return bounds; }
    int IsHidden();
    __declspec(dllexport) int IsEnabled() { return (style & 0x8) ? 0 : 1; }
    int IsOwnerDraw();
    int WantDblClick();
    int WantEnterKey();
    int GetRestore();
    ControlColor GetControlColors();
    void SetParent(Window* value);
    void AppendChild(Window* child);
    void RemoveChild(Window* child);
    void ReleaseFocus();
    void NextFocus();
    void PrevFocus();
    int IsDescendedFrom(Window* ancestor);
    int AltIsDown();
    void SetControlColors(ControlColor value);
    void SetRestore();
    int IsVisible();
    void SetOwnerDraw();
    void SetDblClick();
    void CaptureFocus(int excludeChildren);
    void CaptureNet();
    void ReleaseNet();
    void Enable();
    void Disable();

#ifdef RETAIL_INLINE_WINDOW_CONSTRUCTOR
    // Derived-control constructors in retail expand this constructor inline.
    Window(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style)
    {
        restore = 0;
        OpenWindow(label, x, y, width, height, parent, id, style);
    }
    int Message_Box(const char* text, const char* title, unsigned long flags);
#else
    Window(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style);
#endif
    Window(char* label, int width, int height, Window* parent, int id, unsigned long style);
#ifdef RETAIL_INLINE_WINDOW_CONSTRUCTOR
    Window(int x, int y, int width, int height, Window* parent, int id, unsigned long style)
    {
        restore = 0;
        OpenWindow(x, y, width, height, parent, id, style);
    }
#else
    Window(int x, int y, int width, int height, Window* parent, int id, unsigned long style);
#endif
    Window(int width, int height, Window* parent, int id, unsigned long style);
    Window(char* label, Window* parent, int id, unsigned long style);
    Window(Window* parent = 0, int id = -1, unsigned long style = 0);
    void Refresh();
#ifdef RETAIL_WINDOW_DRAWING_WRAPPERS
    // Declared only for the translation unit that defines them: the short
    // names would otherwise capture unqualified calls in derived controls.
    void ChangePosition(int x, int y);
    void SetShadeRectColors(struct SHADE_STR colors[]);
    void SetColor(Canvas* canvas, unsigned long color);
    void SetInk(Canvas* canvas, unsigned long mode, int parameter);
    void MoveTo(Canvas* canvas, int x, int y);
    void LineTo(Canvas* canvas, int x, int y);
    void Fill(Canvas* canvas, int value);
    void DrawRect(Canvas* canvas, Rect area);
    void DrawTextA(Canvas* canvas, char* label);
    void Blit(Canvas* canvas, int x, int y, Canvas* source);
    void StretchBlit(Canvas* canvas, Rect area, Canvas* source, Rect sourceArea);
    Canvas* CreateCanvas(int width, int height);
    void DestroyCanvas(Canvas* canvas);
    void RepaintArea(Rect* area);
    friend class Dialog;
    friend class ComboBox;
#endif

protected:
    void WindowRect(Rect value);
#ifdef RETAIL_WINDOW_DRAWING_WRAPPERS
    char GetHotKey();
    void FocusRect(Canvas* canvas, Rect area);
    void ShadeRect(Canvas* canvas, Rect area, int width, int raised);
#endif
    void RaiseRect(Canvas* canvas, Rect area);
    void LowerRect(Canvas* canvas, Rect area);
    int ListLeft() { return bounds.Left(); }
    int ListRight() { return bounds.Right(); }
    int ListTop() { return bounds.Top(); }
    int ListBottom() { return bounds.Bottom(); }
    void OpenWindow(int x, int y, int width, int height, Window* parent, int id, unsigned long style);
    void OpenWindow(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style);
    virtual void ParentSized(int width, int height);

public:
    // Declaration order follows the retail vtable beginning at RVA 0x11F000.
    virtual int WantFocus();
    virtual void OnSetText();
    virtual void OnOK();
    virtual void OnCancel();
    virtual void OnHelp();
    virtual void OnCommand(Window* control, int command);
    virtual void OnShiftChanged(int shift);
    virtual void OnSysKeyDown(int key);
    virtual void OnSysKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnKeyUp(int key);
    virtual void OnChar(int key);
    virtual void OnHotKey();
    virtual void OnLBDown(int, int);
    virtual void OnLBUp(int, int);
    virtual void OnLBDblClick(int, int);
    virtual void OnRBDown(int, int);
    virtual void OnRBUp(int, int);
    virtual void OnRBDblClick(int, int);
    virtual void OnMBDown(int, int);
    virtual void OnMBUp(int, int);
    virtual void OnMBDblClick(int, int);
    virtual void OnMouseMove(int, int);
    virtual int OnHitTest(int x, int y);
    virtual void OnSetFocus();
    virtual void OnLooseFocus(int);
    virtual void OnEnable();
    virtual void OnDisable();
    virtual void OnRefresh(int redraw);
    virtual void OnLoseAppFocus();
    virtual void OnAcquireAppFocus();
    virtual void OnOwnerDraw(odstruct*);
    virtual void OnTimer(int);
    virtual void OnNetworkReceive(void* data, unsigned long size);
    virtual void SetEnterKeyToDefault();
    virtual void ClearEnterKeyDefault();
    virtual void SetDefault(int);
    virtual int Type();
    virtual ~Window();
    virtual void CloseWindow();
    virtual void Show();
    virtual void Hide(int value);
    virtual int SetFocus();
    virtual void ResetFocus();
    virtual void Paint();
    virtual void ClearWindow();
    virtual void Move(int x, int y);
    virtual void Size(int width, int height, int redraw);
    virtual void Center();
    virtual void SetText(char* label, int redraw);
    virtual const char* GetText();
    virtual void ShowHidden();
    virtual void MakeHidden();
    virtual void MakeUnhidden();
};

class AAFont;
struct MediaRect;
class MovieOverlay;
struct PenPosition { int x, y; };

struct CanvasSurfaceState {
    int lockEnabled;
    int lockCount;
};
class Canvas {
    union RasterFlags {
        unsigned short value;
        struct {
            unsigned short low : 4;
            unsigned short mode : 4;
            unsigned short generated : 1;
            unsigned short other : 4;
            unsigned short pixelBytes : 3;
        } bits;
    };
    unsigned char unknown00[4];
    CanvasSurfaceState* surfaceState;
    int width;
    int height;
    int bitsPerPixel;
    unsigned char unknown14[0xC];
    Rect clipRectangle;
    Rect drawableRectangle;
    unsigned char unknown40[4];
public:
    void* surfacePixels;
private:
    unsigned char unknown48[4];
public:
    int penX, penY;
private:
    unsigned char unknown54[4];
    int fill;
    unsigned char unknown5C[2];
    RasterFlags rasterFlags;
    unsigned char unknown60[8];
    AAFont* font;
    unsigned char unknown6C[0x10];
    DirectDrawSurface* drawingSurface;
    unsigned char unknown80[8];
    void** rasterCache;
    unsigned char unknown8C[4];
public:
    unsigned long color;
private:
    unsigned char unknown94[0x38];
    void* rasterKernel;
    unsigned char unknownD0[0x18];
    int rasterParameter;
    unsigned char unknownEC[0xC];

public:
    int Width() { return width; }
    int Height() { return height; }
    static void SetColor(Canvas*& canvas, unsigned long value) { canvas->color = value; }
    static void SetColorFromReference(Canvas*& canvas, const unsigned long& value) { canvas->color = value; }
    static int Fill(Canvas*& canvas, int value)
    {
        int previous = canvas->fill;
        canvas->fill = value;
        return previous;
    }
    static void GetPenInto(Canvas*& canvas, PenPosition& previous)
    {
        PenPosition captured;
        captured.y = canvas->penY;
        captured.x = canvas->penX;
        previous.x = captured.x;
        previous.y = captured.y;
    }
    static PenPosition MovePen(Canvas*& canvas, int x, int y)
    {
        PenPosition previous;
        GetPenInto(canvas, previous);
        canvas->penX = x;
        canvas->penY = y;
        return previous;
    }
    void DrawRectangle(long left, long top, long right, long bottom);
    void DrawRectangle(MediaRect rectangle);
    void BlitOverlay(long left, long top, MovieOverlay* overlay);
    MovieOverlay* CaptureOverlay(MediaRect rectangle);
    AAFont* GetMovieFont() { return font; }
    static AAFont* GetMovieFont(Canvas*& canvas) { return canvas->font; }
    static void SetMovieFont(Canvas*& canvas, AAFont*& value) { canvas->font = value; }
    void DrawText(char* text, int style);
    static Rect SetClip(Canvas* canvas, Rect area, int clipToDrawable)
    {
        Rect previous = canvas->clipRectangle;
        canvas->clipRectangle = clipToDrawable ? area.Intersect(canvas->drawableRectangle) : area;
        return previous;
    }
    void PushState();
    void PopState();
    int LockSurface(SurfaceDescription* description);
    void UnlockSurface(SurfaceDescription* description);
    int SetRasterMode(int mode, int parameter);
};

template<int Width, int Offset, int Y>
struct MoveMoviePen {
    static void ApplyInto(Canvas*& canvas, int& textWidth, PenPosition& result)
    {
        PenPosition previous;
        Canvas::GetPenInto(canvas, previous);
        canvas->penX = (Width - textWidth) / 2 + Offset;
        canvas->penY = Y;
        result = previous;
    }
    static PenPosition Apply(Canvas*& canvas, int& textWidth)
    {
        PenPosition previous;
        Canvas::GetPenInto(canvas, previous);
        canvas->penX = (Width - textWidth) / 2 + Offset;
        canvas->penY = Y;
        return previous;
    }
};

class CursorPresentation;

class WindowMessages;
class WindowTimers;
struct tagMessage;

class WinMan {
    int quit;
    Window* root;
    Window* focus;
    Window* netFocus;
    Window* focusCapture;
    Window* keyboardFocus;
    int captureChildExclude;
    Canvas* screen;
    DDVideo* ddVideo;
    SurfaceDescription paintDescription;
    WindowMessages* messages;
    WindowTimers* timers;
    int userExitKey;
    int (__cdecl *taskSwitchFunc)();
    AAFont* captionFont;
    Canvas* dialogTexture;
    Canvas* checkboxAppearance;
    Canvas* radioAppearance;
    int monkey;
    AAFont* dialogFont;
    unsigned char unknownB8[0x18];
    unsigned long displayBits;
    CursorPresentation* cursor;

    void LockCanvasForPaint()
    {
        screen->LockSurface(&paintDescription);
    }

    void FinishCanvasPaint()
    {
        screen->PopState();
        screen->UnlockSurface(&paintDescription);
    }

public:
    Window* InWindow(Window* start, int x, int y);
    __declspec(dllexport) Window* InWindow(int x, int y);
    AAFont* GetDlgFont();
    void SetCaptionFont(AAFont* value);
    AAFont* GetCaptionFont();
    Canvas* GetDlgTexture();
    void SetDlgTexture(Canvas* value);
    Canvas* GetCheckboxAppearance();
    void SetCheckboxAppearance(Canvas* value);
    Canvas* GetRadioButtonAppearance();
    void SetRadioButtonAppearance(Canvas* value);
    unsigned long GetDisplayBits();
    int GetDisplay(int mask);
    void SetDisplay(int value);
    void Quit();
    Canvas* LoadMouseCursor(int);
    void ClearTimerMessages(Window* window, int id);
    void AddMessage(tagMessage* message);
    void ClearKeyboardMessages(Window* window);
    void ClearMouseMessages(Window* window);
    void KillTimer(Window* window, int id);
    void PauseTimer(Window* window, int id);
    void PauseTimers(Window* window, int id);
    void UnpauseTimer(Window* window, int id);
    void UnpauseTimers(Window* window, int id);
    int SetTimer(Window* window, int id, int delay);
    int LockSurface();
    void UnlockSurface();
    void DontQuit();
    __declspec(dllexport) Window* InFocus() { return focus; }
    __declspec(dllexport) Window* FocusCapture() { return focusCapture; }
    __declspec(dllexport) void SetFocus(Window* value) { focus = value; }
    __declspec(dllexport) Window* NetFocus() { return netFocus; }
    void SetCaptureChildExclude(int value);
    __declspec(dllexport) Window* Root() { return root; }
    __declspec(dllexport) Canvas* Screen() { return screen; }
    void UserExit();
    void CancelUserExit();
    int UserExitKey();
    __declspec(dllexport) void SetKeyboardFocus(Window* value) { keyboardFocus = value; }
    Window* KeyboardFocus();
    void ClearKeyboardFocus();
    void Monkey(int value);
    int Monkey();
    __declspec(dllexport) DDVideo* GetDDVideo() { return ddVideo; }
    void RegisterTaskSwitchFunc(int (__cdecl *value)());
    void ClearMessages(Window* value);
    int SetTimer(int delay, int id, Window* target);
    void KillTimer(int id, Window* target);
    Canvas* BeginPaint(Window* target);
    Canvas* StartPaint(Window* target);
    void StopPaint();
    void EndPaint();
    Window* SetFocusCapture(Window* value, int excludeChildren);
    Window* SetNetFocus(Window* value);
    void ReleaseFocusCapture(Window* value);
    void ReleaseNetFocus(Window* expected, Window* value);
#ifdef RETAIL_WINDOW_DRAWING_WRAPPERS
    void SetDlgFont(AAFont* font);
    int Dispatch();
    int FilteredDispatch();
    Window* MouseWindow(int x, int y);
    void DoMonkey();
    void RegisterFunc(void (*function)(int));
    void UnRegisterFunc();
    void SetCursor(int shape);
    void SetCursor(void* image);
    void SetCursor(class MouseCursor* cursor);
    void GetCursor(class MouseCursor* cursor);
    void KillAppFocus();
    void SetAppFocus();
    void DumpScreen();
#endif
#ifdef RETAIL_WINMAN_DESTRUCTOR
    ~WinMan();
#endif
};

extern WinMan* windowManager;

#pragma pack(push, 1)
class Resource32;

class Dialog : public Window {
    unsigned char unknown084[4];
    int result;
    unsigned char unknown08C[0x75];

public:
    Dialog(int resourceId, Resource32* resources, Window* parent);
    virtual ~Dialog();
#ifdef RETAIL_DIALOG_EVENT_LAYOUT
    virtual void OnCancel();
    virtual void Paint();
#endif
    virtual void OnSetText();
    virtual void OnHelp();
    virtual void OnKeyDown(int key);
    virtual void OnLBDown(int x, int y);
    virtual void OnLBUp(int x, int y);
    virtual void OnMouseMove(int x, int y);
    virtual void SetEnterKeyToDefault();
    virtual void ClearEnterKeyDefault();
    virtual int Type();
    virtual void Show();
    virtual void Move(int x, int y);
    int GetResult();
    int DoModal();
    void EndDialog(int result);
#ifdef RETAIL_WINDOW_DRAWING_WRAPPERS
    void Customize(Canvas* texture, int tiled, AAFont* font, int a, int b, int c, int d, int e, int f);
    void BorderWidth(int width);
    Window* GetDlgItem(int id);
    void SetOpaque();
    void SetTransparent();
    void MakeNonMoveable();
    virtual void OnChar(int key);
protected:
    void MovePosition(Window* window, int dx, int dy);
    void DrawSelRect(Rect area);
public:
#endif
#ifdef RETAIL_DIALOG_EVENT_LAYOUT
protected:
    virtual void Init();
#endif
};
#pragma pack(pop)

#endif
