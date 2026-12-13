#pragma pack(1)
#if RETAIL_ROUTINE == 0x4559bd
struct Box
{
    int l, t, r, b;
    int Contains(int x, int y)
    {
        return l <= x && x <= r && t <= y && y <= b;
    }
};
class Window
{
  public:
    char pad[20];
    Box box;
    Box Frame()
    {
        return box;
    }
};
class Dialog
{
  public:
    Window *GetDlgItem(int);
};
class ChoicePanel : public Dialog
{
    char pad[0x5f9];
    int last, selected;
    void Select(int);
    void Highlight(int);

  public:
    void Hover(int, int);
};
void ChoicePanel::Hover(int x, int y)
{
    int i;
    Window *item;
    if (selected >= 0)
        return;
    for (i = 0; i < 5; i++)
    {
        item = GetDlgItem(0xa8c + i);
        if (item->Frame().Contains(x, y))
        {
            Select(i);
            break;
        }
    }
    if (last >= 0 && i == 5)
        Select(-1);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48fbfc
struct Shade
{
    unsigned value;
};
struct Window;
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
    virtual void v7();
    virtual void v8();
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char tail[0x74];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Draw(int, int, int, int);
};
inline void Field()
{
    return;
}
struct WinMan
{
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct PuzzleCanvas
{
    char pad[20];
    int x, y;
    char gap[233];
    Canvas *image;
    char more[40];
    int step;
    void Paint();
    void Update();
};
void PuzzleCanvas::Paint()
{
    struct
    {
        int old, ink;
        Shade key;
        Canvas *c;
    } f;
    f.c = graphicsWinMan->BeginPaint(0);
    f.old = f.c->blend;
    f.c->blend = 1;
    f.c->Mode(f.c->pen, -1);
    Field();
    f.ink = f.c->Color(&f.key, 252, 0, 252)->value;
    f.c->ink = f.ink;
    Field();
    Field();
    Field();
    Field();
    Field();
    f.c->Blit(x, y, image);
    step = 0;
    Update();
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41bcf5
struct RateState
{
    char pad[0x84];
    int base, current, mode, rate, low, high, busy, reserved, altLow, altHigh, altBusy;
    char gap[28];
    int flags;
    void Refresh();
};
void RateState::Refresh()
{
    struct
    {
        int span, offset;
    } f;
    if (!(flags & 128))
        return;
    if ((flags & 1) && busy)
        return;
    if ((flags & 2) && altBusy)
        return;
    switch (mode)
    {
    case 0:
        break;
    case 1:
        if (flags & 2)
            f.span = altHigh - altLow;
        else
            f.span = high - low;
        f.offset = ((rate & 65535) * f.span) >> 16;
        f.offset += (rate >> 16) * f.span;
        f.offset = base - f.offset;
        if (f.offset >= 0)
            current = f.offset;
        break;
    }
    return;
}
#endif
