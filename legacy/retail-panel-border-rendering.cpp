#pragma pack(1)
#if RETAIL_ROUTINE == 0x432697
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
    void Mode(int, int);
    void Draw(int, int, int, int);
};
struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
inline void Field()
{
    return;
}
struct BorderFrame
{
    int bottomTop, screenBottom, rightStart, rightTop, rightBottom, leftTop, leftEnd, leftBottom, topEnd;
    int expandL, expandT, expandR, expandB;
    Rect outline;
    int oldOff, oldOn;
    Rect stroke, view;
    Shade gray, black;
    Rect right;
    int screenRight;
    Rect top, left;
    Canvas *s;
    Rect bottom;
};
class BorderPanel
{
    char pad[20];
    Rect box;

  public:
    void DrawBorder();
};
void BorderPanel::DrawBorder()
{
    BorderFrame f;
    Field();
    Field();
    if (graphicsWinMan->screen->width == 640)
        return;
    Field();
    Field();
    f.screenRight = graphicsWinMan->screen->width - 1;
    Field();
    Field();
    f.topEnd = box.t - 1;
    BUILD_RECT(f.top, 0, 0, f.screenRight, f.topEnd, 1, (0) < (f.screenRight), (0) < (f.topEnd));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.leftBottom = box.b;
    f.leftEnd = box.l - 1;
    f.leftTop = box.t;
    BUILD_RECT(f.left, 0, f.leftTop, f.leftEnd, f.leftBottom, 1, (0) < (f.leftEnd), ((f.leftTop) * 1) < (f.leftBottom));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.rightBottom = box.b;
    f.rightTop = box.t;
    f.rightStart = box.r + 1;
    BUILD_RECT(f.right, f.rightStart, f.rightTop, f.screenRight, f.rightBottom, 1, (f.screenRight * 1) > (f.rightStart),
               ((f.rightTop) * 1) < (f.rightBottom));
    Field();
    Field();
    Field();
    Field();
    f.screenBottom = graphicsWinMan->screen->height - 1;
    f.bottomTop = box.b + 1;
    BUILD_RECT(f.bottom, 0, f.bottomTop, f.screenRight, f.screenBottom, 1, (0) < (f.screenRight),
               ((f.bottomTop) * 1) < (f.screenBottom));
    f.s = graphicsWinMan->BeginPaint(0);
    f.s->Color(&f.black, 0, 0, 0);
    f.oldOn = f.s->fill;
    f.s->fill = 1;
    Field();
    f.s->Mode(0, -1);
    f.s->Draw(f.top.l, f.top.t, f.top.r, f.top.b);
    f.s->Draw(f.left.l, f.left.t, f.left.r, f.left.b);
    f.s->Draw(f.right.l, f.right.t, f.right.r, f.right.b);
    f.s->Draw(f.bottom.l, f.bottom.t, f.bottom.r, f.bottom.b);
    f.oldOff = f.s->fill;
    f.s->fill = 0;
    Field();
    f.s->Color(&f.gray, 32, 32, 32);
    f.view = box;
    Field();
    f.expandB = f.view.b + 1;
    f.expandR = f.view.r + 1;
    f.expandT = f.view.t - 1;
    f.expandL = f.view.l - 1;
    BUILD_RECT(f.outline, f.expandL, f.expandT, f.expandR, f.expandB, 1, ((f.expandL) * 1) < (f.expandR),
               ((f.expandT) * 1) < (f.expandB));
    f.stroke = f.outline;
    Field();
    f.s->Draw(f.stroke.l, f.stroke.t, f.stroke.r, f.stroke.b);
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43fe0c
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
    void Mode(int, int);
    void Draw(int, int, int, int);
};
struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
inline void Field()
{
    return;
}
struct BorderFrame
{
    int bottomTop, screenBottom, rightStart, rightTop, rightBottom, leftTop, leftEnd, leftBottom, topEnd;
    int expandL, expandT, expandR, expandB;
    Rect outline;
    int oldOff, oldOn;
    Rect stroke, view;
    Shade gray, black;
    Rect right;
    int screenRight;
    Rect top, left;
    Canvas *s;
    Rect bottom;
};
class PuzzleBorderPanel
{
    char pad[20];
    Rect box;

  public:
    void DrawBorder();
};
void PuzzleBorderPanel::DrawBorder()
{
    BorderFrame f;
    Field();
    Field();
    if (graphicsWinMan->screen->width == 640)
        return;
    Field();
    Field();
    f.screenRight = graphicsWinMan->screen->width - 1;
    Field();
    Field();
    f.topEnd = box.t - 1;
    BUILD_RECT(f.top, 0, 0, f.screenRight, f.topEnd, 1, (0) < (f.screenRight), (0) < (f.topEnd));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.leftBottom = box.b;
    f.leftEnd = box.l - 1;
    f.leftTop = box.t;
    BUILD_RECT(f.left, 0, f.leftTop, f.leftEnd, f.leftBottom, 1, (0) < (f.leftEnd), ((f.leftTop) * 1) < (f.leftBottom));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.rightBottom = box.b;
    f.rightTop = box.t;
    f.rightStart = box.r + 1;
    BUILD_RECT(f.right, f.rightStart, f.rightTop, f.screenRight, f.rightBottom, 1, (f.screenRight * 1) > (f.rightStart),
               ((f.rightTop) * 1) < (f.rightBottom));
    Field();
    Field();
    Field();
    Field();
    f.screenBottom = graphicsWinMan->screen->height - 1;
    f.bottomTop = box.b + 1;
    BUILD_RECT(f.bottom, 0, f.bottomTop, f.screenRight, f.screenBottom, 1, (0) < (f.screenRight),
               ((f.bottomTop) * 1) < (f.screenBottom));
    f.s = graphicsWinMan->BeginPaint(0);
    f.s->Color(&f.black, 0, 0, 0);
    f.oldOn = f.s->fill;
    f.s->fill = 1;
    Field();
    f.s->Mode(0, -1);
    f.s->Draw(f.top.l, f.top.t, f.top.r, f.top.b);
    f.s->Draw(f.left.l, f.left.t, f.left.r, f.left.b);
    f.s->Draw(f.right.l, f.right.t, f.right.r, f.right.b);
    f.s->Draw(f.bottom.l, f.bottom.t, f.bottom.r, f.bottom.b);
    f.oldOff = f.s->fill;
    f.s->fill = 0;
    Field();
    f.s->Color(&f.gray, 32, 32, 32);
    f.view = box;
    Field();
    f.expandB = f.view.b + 1;
    f.expandR = f.view.r + 1;
    f.expandT = f.view.t - 1;
    f.expandL = f.view.l - 1;
    BUILD_RECT(f.outline, f.expandL, f.expandT, f.expandR, f.expandB, 1, ((f.expandL) * 1) < (f.expandR),
               ((f.expandT) * 1) < (f.expandB));
    f.stroke = f.outline;
    Field();
    f.s->Draw(f.stroke.l, f.stroke.t, f.stroke.r, f.stroke.b);
    graphicsWinMan->EndPaint();
    return;
}
#endif
