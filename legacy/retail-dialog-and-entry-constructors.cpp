#pragma pack(1)
#if RETAIL_ROUTINE == 0x4bbca0
class Canvas;
class Resource32;
class AAFont;
class Window
{
  public:
    char header[8];
    int flags;
    char fields[0x74];
    Window(Window *, int, int);
    virtual ~Window();
};
class WinMan
{
  public:
    Canvas *GetDlgTexture();
    AAFont *GetDlgFont();
    void ClearKeyboardMessages(Window *);
};
extern "C"
{
    extern WinMan *graphicsWinMan;
    extern Resource32 *puzzleResources;
    extern int dlgUnitX, dlgUnitY;
}
struct DialogRect
{
    int l, t, r, b;
    DialogRect()
    {
        l = t = r = b = 0;
        return;
    }
};
class Dialog : public Window
{
    int result, selection, resourceId, controlCount;
    Resource32 *resources;
    int visible;
    DialogRect content, work;
    int state;
    char reservedc0[12];
    char dragging;
    char reservedcd[4];
    Canvas *texture;
    int tiled;
    AAFont *font;
    char reserveddd[4];
    int xUnits, yUnits, x, y, width, height, border;

  public:
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
};
Dialog::Dialog(int id, Resource32 *res, Window *owner) : Window(owner, id, 0)
{
    texture = graphicsWinMan->GetDlgTexture();
    tiled = 1;
    font = graphicsWinMan->GetDlgFont();
    xUnits = dlgUnitX;
    yUnits = dlgUnitY;
    x = -1;
    y = -1;
    width = 0;
    height = 0;
    border = 5;
    flags = 1;
    result = 0;
    visible = 0;
    controlCount = 0;
    resources = res;
    if (!resources)
        resources = puzzleResources;
    resourceId = id;
    selection = -1;
    state = 0;
    dragging = 0;
    graphicsWinMan->ClearKeyboardMessages(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4c7fc0
extern "C" int scrollMagnitude(int);
inline void Field()
{
    return;
}
struct FontInfo
{
    char pad[9];
    unsigned char height;
};
struct EntryFont
{
    FontInfo *info;
    int Height()
    {
        return info->height;
    }
};
class Canvas
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual Canvas *Create(int, int);
    char pad[0x64];
    EntryFont *font;
    EntryFont *Font()
    {
        return font;
    }
};
class WinMan
{
  public:
    char pad[28];
    Canvas *screen;
    Canvas *Screen()
    {
        return screen;
    }
};
extern "C" WinMan *graphicsWinMan;
struct Rect
{
    int l, t, r, b;
    Rect()
    {
        l = t = r = b = 0;
        return;
    }
    int Width()
    {
        return scrollMagnitude(r - l) + 1;
    }
    int Height()
    {
        return scrollMagnitude(b - t) + 1;
    }
};
class Window
{
  public:
    char pre[8];
    int flags, unused;
    Rect box;
    char rest[0x60];
    Window(int x, int y, int w, int h, Window *p, int id, unsigned long style)
    {
        flags = 0;
        OpenWindow(x, y, w, h, p, id, style);
        return;
    }
    virtual ~Window();
    void OpenWindow(int, int, int, int, Window *, int, unsigned long);
    void SetText(char *, int);
    int Width()
    {
        return box.Width();
    }
    int Height()
    {
        return box.Height();
    }
};
class Entry : public Window
{
    Canvas *surface;
    int max, start, end, a, b, c, d, e;

  public:
    Entry(int, int, int, int, Window *, int, unsigned long);
    void UpdateWorkCanvas();
};
Entry::Entry(int x, int y, int w, int h, Window *p, int id, unsigned long style)
    : Window(x, y, w, graphicsWinMan->Screen()->Font()->Height() + 4, p, id, style)
{
    max = 256;
    start = end = 0;
    surface = graphicsWinMan->Screen()->Create(Width(), Height());
    b = 0;
    c = 0;
    e = 0;
    a = 0;
    d = 0;
    char *text = new char[257];
    *text = 0;
    SetText(text, 1);
    UpdateWorkCanvas();
    return;
}
#endif
