#pragma pack(1)
#if RETAIL_ROUTINE == 0x4bd394
struct CursorState
{
    char data[316];
    CursorState();
    ~CursorState();
};
struct Cursor
{
    void Save(CursorState *);
    void Restore(CursorState *);
};
struct Canvas
{
    char pre[104];
    void *font;
    void *Font()
    {
        return font;
    }
    void SetFont(void *v)
    {
        font = v;
        return;
    }
};
class Window
{
  public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
    virtual void method8();
    virtual void method9();
    virtual void method10();
    virtual void method11();
    virtual void method12();
    virtual void method13();
    virtual void method14();
    virtual void method15();
    virtual void method16();
    virtual void method17();
    virtual void method18();
    virtual void method19();
    virtual void method20();
    virtual void method21();
    virtual void method22();
    virtual void method23();
    virtual void method24();
    virtual void method25();
    virtual void method26();
    virtual void method27();
    virtual void method28();
    virtual void method29();
    virtual void method30();
    virtual void method31();
    virtual void method32();
    virtual void method33();
    virtual void method34();
    virtual void Show();
    virtual void method36();
    virtual void method37();
    virtual void method38();
    virtual void method39();
    virtual void method40();
    virtual void Paint();
    virtual void Close(int);
    virtual void Focus();
    virtual void method44();
    virtual void method45();
    virtual void method46();
    virtual void method47();
    virtual void method48();
    virtual void method49();
    virtual void method50();
    virtual void method51();
    virtual void method52();
    virtual void method53();
    virtual void method54();
    virtual void Init();
    char pre[40];
    unsigned long flags;
    int unused;
    Window *first;
    int unused2;
    Window *next;
    char tail[68];
    Window *First()
    {
        return first;
    }
    Window *Next()
    {
        return next;
    }
    unsigned long Flags()
    {
        return flags;
    }
    int IsVisible();
    void CaptureFocus(int);
    void ReleaseFocus();
};
struct WinMan
{
    char pre[8];
    Window *focus;
    char middle[16];
    Canvas *screen;
    char padding[120];
    int quit;
    char tail[56];
    Cursor *cursor;
    Window *FocusWindow()
    {
        return focus;
    }
    int Quit()
    {
        return quit;
    }
    Canvas *Screen()
    {
        return screen;
    }
    void SetCursor(int);
    void BeginPaint(Window *);
    void EndPaint();
    void Dispatch();
    void SetFocusCapture(Window *, int);
};
extern "C" WinMan *graphicsWinMan;
class Dialog : public Window
{
  public:
    int done, result;
    char gap[12];
    int hidden;
    char pad[61];
    void *font, *previous;
    int LoadTemplate();
    int DoModeless(int);
    int DoModal();
};
int Dialog::DoModeless(int wait)
{
    Window *window;
    Canvas *surface = graphicsWinMan->Screen();
    previous = surface->Font();
    surface->SetFont(font);
    CursorState state;
    graphicsWinMan->cursor->Save(&state);
    graphicsWinMan->SetCursor(5);
    if (!LoadTemplate())
        return 0;
    window = First();
    while (window)
    {
        if (window->Flags() & 0x400)
        {
            window->Focus();
            break;
        }
        window = window->Next();
    }
    Init();
    if (!hidden && !IsVisible())
    {
        graphicsWinMan->BeginPaint(0);
        if (!(Flags() & 2))
            Paint();
        graphicsWinMan->EndPaint();
    }
    if (wait)
    {
        graphicsWinMan->SetFocusCapture(0, 0);
        while (!done)
            graphicsWinMan->Dispatch();
        Close(1);
        graphicsWinMan->cursor->Restore(&state);
        return result;
    }
    else
    {
        graphicsWinMan->cursor->Restore(&state);
        return 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x4bd0c8
struct CursorState
{
    char data[316];
    CursorState();
    ~CursorState();
};
struct Cursor
{
    void Save(CursorState *);
    void Restore(CursorState *);
};
struct Canvas
{
    char pre[104];
    void *font;
    void *Font()
    {
        return font;
    }
    void SetFont(void *v)
    {
        font = v;
        return;
    }
};
class Window
{
  public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
    virtual void method8();
    virtual void method9();
    virtual void method10();
    virtual void method11();
    virtual void method12();
    virtual void method13();
    virtual void method14();
    virtual void method15();
    virtual void method16();
    virtual void method17();
    virtual void method18();
    virtual void method19();
    virtual void method20();
    virtual void method21();
    virtual void method22();
    virtual void method23();
    virtual void method24();
    virtual void method25();
    virtual void method26();
    virtual void method27();
    virtual void method28();
    virtual void method29();
    virtual void method30();
    virtual void method31();
    virtual void method32();
    virtual void method33();
    virtual void method34();
    virtual void Show();
    virtual void method36();
    virtual void method37();
    virtual void method38();
    virtual void method39();
    virtual void method40();
    virtual void Paint();
    virtual void Close(int);
    virtual void Focus();
    virtual void method44();
    virtual void method45();
    virtual void method46();
    virtual void method47();
    virtual void method48();
    virtual void method49();
    virtual void method50();
    virtual void method51();
    virtual void method52();
    virtual void method53();
    virtual void method54();
    virtual void Init();
    char pre[40];
    unsigned long flags;
    int unused;
    Window *first;
    int unused2;
    Window *next;
    char tail[68];
    Window *First()
    {
        return first;
    }
    Window *Next()
    {
        return next;
    }
    unsigned long Flags()
    {
        return flags;
    }
    int IsVisible();
    void CaptureFocus(int);
    void ReleaseFocus();
};
struct WinMan
{
    char pre[8];
    Window *focus;
    char middle[16];
    Canvas *screen;
    char padding[120];
    int quit;
    char tail[56];
    Cursor *cursor;
    Window *FocusWindow()
    {
        return focus;
    }
    int Quit()
    {
        return quit;
    }
    Canvas *Screen()
    {
        return screen;
    }
    void SetCursor(int);
    void BeginPaint(Window *);
    void EndPaint();
    void Dispatch();
    void SetFocusCapture(Window *, int);
};
extern "C" WinMan *graphicsWinMan;
class Dialog : public Window
{
  public:
    int done, result;
    char gap[12];
    int hidden;
    char pad[61];
    void *font, *previous;
    int LoadTemplate();
    int DoModeless(int);
    int DoModal();
};
int Dialog::DoModal()
{
    Window *window;
    Canvas *surface = graphicsWinMan->Screen();
    previous = surface->Font();
    surface->SetFont(font);
    CursorState state;
    graphicsWinMan->cursor->Save(&state);
    graphicsWinMan->SetCursor(5);
    if (!LoadTemplate())
        return 0;
    CaptureFocus(0);
    window = First();
    Window *old = graphicsWinMan->FocusWindow();
    Show();
    while (window)
    {
        if (window->Flags() & 0x400)
        {
            window->Focus();
            break;
        }
        window = window->Next();
    }
    Init();
    if (!hidden && !IsVisible())
    {
        graphicsWinMan->BeginPaint(0);
        Paint();
        graphicsWinMan->EndPaint();
    }
    while (!done && !graphicsWinMan->Quit())
        graphicsWinMan->Dispatch();
    ReleaseFocus();
    Close(1);
    if (old)
        old->Focus();
    surface->SetFont(previous);
    graphicsWinMan->cursor->Restore(&state);
    return result;
}
#endif
