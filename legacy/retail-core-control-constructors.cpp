#pragma pack(1)
#if RETAIL_ROUTINE == 0x4d5e50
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
    Window(char *title, int x, int y, int w, int h, Window *p, int id, unsigned long style)
    {
        flags = 0;
        OpenWindow(title, x, y, w, h, p, id, style);
        return;
    }
    void OpenWindow(char *, int, int, int, int, Window *, int, unsigned long);
    void Size(int, int, int);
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
class VScroll : public Window
{
    Canvas *up, *down, *thumb, *track;
    Rect upFrame, downFrame;
    char reservedb4[8];
    int base, minimum, limit, position, drag, top, bottom;
    char reservedd8[12];
    char graphics;
    int offset, repeat;

  public:
    VScroll(int x, int y, int w, int h, Window *p, int id, unsigned long style);
};
VScroll::VScroll(int x, int y, int w, int h, Window *p, int id, unsigned long style)
    : Window(0, x, y, 13, h, p, id, style)
{
    if (w)
        Size(w + x - 1, h + y - 1, 1);
    base = 0;
    minimum = 0;
    limit = 0;
    position = 0;
    drag = 0;
    top = -1;
    bottom = -1;
    repeat = 0;
    up = 0;
    down = 0;
    thumb = 0;
    track = 0;
    offset = 0;
    graphics = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4c23a0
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
    Window(char *title, int x, int y, int w, int h, Window *p, int id, unsigned long style)
    {
        flags = 0;
        OpenWindow(title, x, y, w, h, p, id, style);
        return;
    }
    void OpenWindow(char *, int, int, int, int, Window *, int, unsigned long);
    void Size(int, int, int);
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
class Button : public Window
{
    int up;
    int down;
    int graphic;
    char hover;
    char pressed;
    char selected;
    char toggled;
    char disabled;
    char reserved95[1];
    char tracking;
    int key;
    int caption;
    char drawFocus;
    char drawUp;
    char drawDown;
    char drawText;
    int timer;
    char captured;
    char reserveda8[8];
    Rect bounds;
    int state;
    char enabled;
    char repeating;
    char animated;
    char reservedc7[40];
    Rect frame;

  public:
    Button(char *title, int x, int y, int w, int h, Window *p, int id, unsigned long style, char *lib, char *file,
           int count, signed char *map, int cols, int rows, int width, int height);
    void LoadGraphic(char *, char *);
    void SetupGraphic(int, signed char *, int, int, int, int);
};
Button::Button(char *title, int x, int y, int w, int h, Window *p, int id, unsigned long style, char *lib, char *file,
               int count, signed char *map, int cols, int rows, int width, int height)
    : Window(title, x, y, w, h, p, id, style)
{
    drawText = 0;
    drawUp = 0;
    drawDown = 0;
    drawFocus = 0;
    animated = 0;
    captured = 0;
    selected = 0;
    state = 0;
    up = 0;
    down = 0;
    disabled = 0;
    toggled = 0;
    key = 0;
    tracking = 0;
    timer = 0;
    caption = 0;
    pressed = 0;
    hover = 0;
    enabled = 1;
    repeating = 0;
    graphic = 0;
    if (lib && file && *lib && *file)
        LoadGraphic(lib, file);
    SetupGraphic(count, map, cols, rows, width, height);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4dc2f0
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
struct RGB
{
    unsigned char red, green, blue;
};
class Window
{
  public:
    char pre[8];
    int flags, unused;
    Rect box;
    char rest[0x32];
    RGB textColor;
    char more[0x18];
    RGB selectedText, selectedBack;
    char tail[13];
    void SetDblClick();
    Window(char *title, int x, int y, int w, int h, Window *p, int id, unsigned long style)
    {
        flags = 0;
        OpenWindow(title, x, y, w, h, p, id, style);
        return;
    }
    void OpenWindow(char *, int, int, int, int, Window *, int, unsigned long);
    void Size(int, int, int);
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
class VScroll : public Window
{
    char pad[0x6d];

  public:
    VScroll(int x, int y, int w, int h, Window *p, int id, unsigned long style);
};
extern "C" int dlgUnitX;
class ListBox : public Window
{
    int count, selection, top, rows, height, items, indexSize, memory, memSize, next, position, capacity, used, bound,
        entry, step, b, c, d, e, f, g;
    VScroll *scroll;
    int last;

  public:
    ListBox(int x, int y, int w, int h, Window *p, int id, unsigned long style);
    void ResizeIndex();
    void ResizeMem();
};
ListBox::ListBox(int x, int y, int w, int h, Window *p, int id, unsigned long style) : Window(x, y, w, h, p, id, style)
{
    f = 0;
    e = 0;
    step = 1;
    count = 0;
    position = 0;
    selection = -1;
    top = 0;
    height = graphicsWinMan->Screen()->Font()->Height() + 2;
    rows = (h - 2) / height;
    h = rows * height + 2;
    Size(w + x - 1, (h * 1) + y - 1, 1);
    items = 0;
    memory = 0;
    next = 0;
    capacity = 0;
    g = 0;
    d = 0;
    b = 0;
    entry = 0;
    c = 0;
    used = 0;
    bound = 99999;
    scroll = new VScroll(w + x - 2 * dlgUnitX, y, 2 * dlgUnitX, h, this, 4321, style & 2);
    indexSize = 32;
    memSize = 500;
    ResizeIndex();
    ResizeMem();
    SetDblClick();
    last = 0;
    selectedText = textColor;
    selectedBack.blue = 240;
    selectedBack.green = 240;
    selectedBack.red = 240;
    return;
}
#endif
