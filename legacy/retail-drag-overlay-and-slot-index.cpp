#pragma pack(1)
#if RETAIL_ROUTINE == 0x41649b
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
struct PanelOverlay
{
    void Update();
};
struct Dialog
{
    char pad[20];
    int x, y;
    void Paint();
};
struct OverlayDialog : Dialog
{
    char gap[237];
    PanelOverlay *overlay;
    Canvas *image;
    void Paint();
};
void OverlayDialog::Paint()
{
    struct
    {
        int old, ink;
        Shade key;
        Canvas *c;
    } f;
    f.c = graphicsWinMan->BeginPaint(0);
    Dialog::Paint();
    f.ink = f.c->Color(&f.key, 252, 0, 252)->value;
    f.c->ink = f.ink;
    Field();
    f.old = f.c->blend;
    f.c->blend = 1;
    f.c->Mode(f.c->pen, -1);
    Field();
    Field();
    Field();
    Field();
    Field();
    f.c->Blit(x + 444, y + 199, image);
    overlay->Update();
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x478c25
struct Box
{
    int l, t, r, b;
    int Contains(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y;
    }
};
inline void Field()
{
    return;
}
struct Mouse
{
    void Activate(int);
    void Confine(int, int, int, int);
};
struct WinMan
{
    char pad[0xd4];
    Mouse *mouse;
};
extern "C" WinMan *graphicsWinMan;
struct PuzzleDragPanel
{
    char pad[0x90];
    int mode;
    char gap[0x8c];
    int dragging;
    Box box;
    char more[16];
    int lastX, lastY;
    void Action(int, int);
    void Capture(int);
    void Click(int, int);
};
void PuzzleDragPanel::Click(int x, int y)
{
    if (mode == 3)
    {
        Action(1, 1);
        return;
    }
    if (box.Contains(x, y))
    {
        Capture(0);
        graphicsWinMan->mouse->Activate(1);
        Field();
        Field();
        Field();
        Field();
        graphicsWinMan->mouse->Confine(box.l, box.t, box.r, box.b);
        lastX = x;
        lastY = y;
        dragging = 1;
    }
    else
    {
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x466d64
extern "C" unsigned usedSlots[32];
struct SlotIndex
{
    int Next();
};
int SlotIndex::Next()
{
    unsigned *bitmap;
    int n, slot;
    slot = -1;
    bitmap = usedSlots + 31;
    for (n = 31; n >= 0; n--)
    {
        if (*bitmap)
        {
            slot = n << 5;
            __asm mov eax, bitmap
            __asm mov eax, [eax]
            __asm bsr ecx, eax
            __asm add slot, ecx
            break;
        }
        bitmap--;
    }
    if (slot < 999)
        return slot + 1;
    slot = 999;
    bitmap = usedSlots;
    for (n = 0; n < 32; n++)
    {
        if (*bitmap != 0xffffffff)
        {
            slot = n << 5;
            __asm mov eax, bitmap
            __asm mov eax, [eax]
            __asm not eax
            __asm bsf ecx, eax
            __asm add slot, ecx
            break;
        }
        bitmap++;
    }
    if (slot <= 999)
        return slot;
    return 999;
}
#endif
