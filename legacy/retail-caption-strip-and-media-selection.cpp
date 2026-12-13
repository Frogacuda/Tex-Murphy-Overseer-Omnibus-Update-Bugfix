#pragma pack(1)
#if RETAIL_ROUTINE == 0x48a9c9
#define BUILD_RECT(dst, x1, y1, x2, y2, normalize, xAscending, yAscending)                                             \
    {                                                                                                                  \
        if (normalize)                                                                                                 \
        {                                                                                                              \
            if (xAscending)                                                                                            \
            {                                                                                                          \
                dst.l = x1;                                                                                            \
                dst.r = x2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.l = x2;                                                                                            \
                dst.r = x1;                                                                                            \
            }                                                                                                          \
            if (yAscending)                                                                                            \
            {                                                                                                          \
                dst.t = y1;                                                                                            \
                dst.b = y2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.t = y2;                                                                                            \
                dst.b = y1;                                                                                            \
            }                                                                                                          \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            dst.l = x1;                                                                                                \
            dst.r = x2;                                                                                                \
            dst.t = y1;                                                                                                \
            dst.b = y2;                                                                                                \
        }                                                                                                              \
        Field();                                                                                                       \
    }
struct Rect
{
    int l, t, r, b;
};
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
    void Mode(int, int);
    void Draw(int, int, int, int);
};
inline void Field()
{
    return;
}
extern "C" void ClearCaptionStrip(Canvas *dest)
{
    struct
    {
        int oldOn, oldOff, oldFill;
        Shade black;
        Rect frame;
    } f;
    BUILD_RECT(f.frame, 0, 0, 310, 30, 1, 0 < 310, 0 < 30);
    dest->Color(&f.black, 0, 0, 0);
    f.oldFill = dest->fill;
    dest->fill = 1;
    Field();
    f.oldOff = dest->blend;
    dest->blend = 0;
    dest->Mode(dest->pen, -1);
    Field();
    dest->Draw(f.frame.l, f.frame.t, f.frame.r, f.frame.b);
    f.oldOn = dest->blend;
    dest->blend = 1;
    dest->Mode(dest->pen, -1);
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x442842
#define BUILD_RECT(dst, x1, y1, x2, y2, normalize, xAscending, yAscending)                                             \
    {                                                                                                                  \
        if (normalize)                                                                                                 \
        {                                                                                                              \
            if (xAscending)                                                                                            \
            {                                                                                                          \
                dst.l = x1;                                                                                            \
                dst.r = x2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.l = x2;                                                                                            \
                dst.r = x1;                                                                                            \
            }                                                                                                          \
            if (yAscending)                                                                                            \
            {                                                                                                          \
                dst.t = y1;                                                                                            \
                dst.b = y2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.t = y2;                                                                                            \
                dst.b = y1;                                                                                            \
            }                                                                                                          \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            dst.l = x1;                                                                                                \
            dst.r = x2;                                                                                                \
            dst.t = y1;                                                                                                \
            dst.b = y2;                                                                                                \
        }                                                                                                              \
        Field();                                                                                                       \
    }
struct Rect
{
    int l, t, r, b;
};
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
    virtual ~Canvas();
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    void Mode(int, int);
    void Draw(int, int, int, int);
    void Blit(int, int, Canvas *);
    void SetBlend()
    {
        int old = blend;
        blend = 0;
        Mode(pen, -1);
        return;
    }
};
inline void Field()
{
    return;
}
struct WinMan
{
    char pad[4];
    Window *root;
    Window *Root()
    {
        return root;
    }
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
class SavedArea
{
    char pad[52];
    int valid;
    Canvas *image;
    int x, y;

  public:
    void Restore();
};
void SavedArea::Restore()
{
    if (!image || !valid)
        return;
    Canvas *dest = graphicsWinMan->BeginPaint(graphicsWinMan->Root());
    dest->Mode(0, -1);
    dest->SetBlend();
    Field();
    Field();
    dest->Blit(x, y, image);
    graphicsWinMan->EndPaint();
    delete image;
    image = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x457952
typedef unsigned char Byte;
struct StreamSlot
{
    Byte value, pad[29];
};
extern "C"
{
    extern Byte activeMask, preferredMask, mediaState;
    extern StreamSlot slots[];
    int FirstBit(Byte);
    Byte MediaMask(int);
    Byte OpenStream(Byte, Byte);
    inline Byte State()
    {
        return mediaState;
    }
    Byte SelectStream(Byte requested, Byte mode)
    {
        struct
        {
            int mask, index;
        } local;
        local.mask = (requested * 1) & activeMask;
        if (local.mask)
        {
            if (local.mask & preferredMask)
                local.index = FirstBit(preferredMask);
            else
                local.index = FirstBit(local.mask);
            return slots[local.index - 1].value;
        }
        if (State() && (local.mask = MediaMask(State()) & requested))
            return OpenStream(local.mask, mode);
        local.index = FirstBit(requested);
        return OpenStream(1 << (local.index - 1), mode);
    }
}
#endif
