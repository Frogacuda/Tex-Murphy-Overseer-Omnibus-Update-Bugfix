#pragma pack(1)
#if RETAIL_ROUTINE == 0x47aea6
#define __max(x, y) ((x) > (y) ? (x) : (y))
inline void Field()
{
    return;
}
extern "C"
{
    double sqrt(double);
}
struct IconSize
{
    int w, h, pad[3];
};
struct ArcDisplay
{
    int pad[7];
    struct Surface
    {
        int pad[2], w, h;
    } *screen;
};
extern "C"
{
    extern ArcDisplay *arcDisplay;
    extern IconSize iconSizes[];
    extern double arcRadii[];
}
struct ArcRect
{
    int l, t, r, b;
    void L(int v)
    {
        l = v;
        return;
    }
    void T(int v)
    {
        t = v;
        return;
    }
    void R(int v)
    {
        r = v;
        return;
    }
    void B(int v)
    {
        b = v;
        return;
    }
};
struct IconMenu
{
    char pad[257];
    ArcRect box;
    char gap[24];
    int icons[8];
    ArcRect image[4], slot[4];
    int unused[3], x, y, z, w, count;
    void Arrange();
};
void IconMenu::Arrange()
{
    int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o;
    {
        int A, B, C, D, E;
        double F;
        int G, H, I, J;
        d = 0;
        f = 0;
        g = 0;
        l = 0;
        A = 0;
        o = 0;
        k = 0;
        Field();
        c = arcDisplay->screen->w;
        Field();
        Field();
        b = arcDisplay->screen->h;
        Field();
        for (h = 0; h < count; h++)
        {
            l = __max(iconSizes[icons[h]].w, l);
            A = __max(iconSizes[icons[h]].h, A);
        }
        for (h = 0; h < count; h++)
        {
            slot[h].L(0);
            slot[h].T(0);
        }
        e = l + 40;
        C = A + 10;
        n = e;
        m = count * C;
        j = -15 * (count - 1) + count * e;
        i = C;
        g = 0;
        if (y < m)
            g |= 1;
        else if (b - m < y)
            g |= 2;
        if (x < j)
            g |= 4;
        else if (c - n < x)
            g |= 8;
        switch (g)
        {
        default:
            if (g == 1)
            {
                d = -15;
                f = 10;
                o = x - j / 2;
                k = y + 25;
            }
            else
            {
                d = 15;
                f = 10;
                o = x - j / 2;
                k = y - (C + 25);
            }
            if (count == 3)
            {
                slot[0].L(f);
                slot[0].T(d);
                slot[2].L(0 - f);
                slot[2].T(d);
            }
            if (count == 4)
            {
                slot[0].L(f);
                slot[0].T(d);
                slot[3].L(0 - f);
                slot[3].T(d);
            }
            for (h = 0; h < count; h++)
            {
                Field();
                slot[h].L(slot[h].l + (e - 15) * h + o);
                Field();
                slot[h].T(slot[h].t + k);
                Field();
                slot[h].R(slot[h].l + e);
                Field();
                slot[h].B(slot[h].t + C);
            }
            a = 0;
            B = 0;
            Field();
            if (slot[0].l < 0)
            {
                Field();
                a = 0 - slot[0].l;
            }
            else
            {
                Field();
                if (slot[count - 1].r > c)
                {
                    Field();
                    a = c - slot[count - 1].r;
                }
            }
            Field();
            if (slot[0].t < 0)
            {
                Field();
                B = 0 - slot[0].t;
            }
            else
            {
                Field();
                if (slot[count - 1].b > b)
                {
                    Field();
                    B = b - slot[count - 1].b;
                }
            }
            if (a || B)
                for (h = 0; h < count; h++)
                {
                    Field();
                    slot[h].L(slot[h].l + a);
                    Field();
                    slot[h].T(slot[h].t + B);
                    Field();
                    slot[h].R(slot[h].l + e);
                    Field();
                    slot[h].B(slot[h].t + C);
                }
            break;
        case 4:
        case 8:
            if (g == 4)
            {
                d = 10;
                f = -15;
                o = x + 25;
                k = y - m / 2;
            }
            else
            {
                d = 10;
                f = 15;
                o = x - (e + 25);
                k = y - m / 2;
            }
            if (count == 3)
            {
                slot[0].L(f);
                slot[0].T(d);
                slot[2].L(f);
                slot[2].T(0 - d);
            }
            if (count == 4)
            {
                slot[0].L(f);
                slot[0].T(d);
                slot[3].L(f);
                slot[3].T(0 - d);
            }
            for (h = 0; h < count; h++)
            {
                Field();
                slot[h].L(slot[h].l + o);
                Field();
                slot[h].T(slot[h].t + C * h + k);
                Field();
                slot[h].R(slot[h].l + e);
                Field();
                slot[h].B(slot[h].t + C);
            }
            break;
        case 5:
        case 6:
        case 9:
        case 10:
            F = e * e;
            if (g == 9 || g == 10)
                E = c - x;
            else
                E = x;
            if (g == 6 || g == 10)
                D = b - y;
            else
                D = y;
            switch (count)
            {
            case 1:
                slot[0].L((int)sqrt(arcRadii[6] * F) - C / 2);
                slot[0].T((int)sqrt(arcRadii[7] * F) - e / 2);
                break;
            case 2:
                slot[0].L((int)sqrt(arcRadii[4] * F));
                slot[0].T((int)sqrt(arcRadii[5] * F) - e / 2);
                slot[1].L((int)sqrt(arcRadii[8] * F));
                slot[1].T((int)sqrt(arcRadii[9] * F) - e / 2);
                break;
            case 3:
                slot[0].L((int)sqrt(arcRadii[0] * F) + e / 2);
                slot[0].T((int)sqrt(arcRadii[1] * F));
                slot[1].L((int)sqrt(arcRadii[4] * F) + e / 2);
                slot[1].T((int)sqrt(arcRadii[5] * F));
                slot[2].L((int)sqrt(arcRadii[8] * F) + e / 2);
                slot[2].T((int)sqrt(arcRadii[9] * F));
                break;
            case 4:
                slot[0].L((int)sqrt(arcRadii[0] * F) + e / 2);
                slot[0].T((int)sqrt(arcRadii[1] * F));
                slot[1].L((int)sqrt(arcRadii[2] * F) + e / 2);
                slot[1].T((int)sqrt(arcRadii[3] * F));
                slot[2].L((int)sqrt(arcRadii[6] * F) + e / 4);
                slot[2].T((int)sqrt(arcRadii[7] * F));
                slot[3].L((int)sqrt(arcRadii[8] * F));
                slot[3].T((int)sqrt(arcRadii[9] * F));
                break;
            }
            for (h = 0; h < count; h++)
            {
                Field();
                slot[h].L(slot[h].l + E);
                Field();
                slot[h].T(slot[h].t + D);
                Field();
                slot[h].R(slot[h].l + e);
                Field();
                slot[h].B(slot[h].t + C);
            }
            if (count >= 3)
            {
                Field();
                H = slot[count - 1].l - 5;
                Field();
                G = slot[0].t - 5;
                for (h = 0; h < count; h++)
                {
                    Field();
                    slot[h].L(slot[h].l - H);
                    Field();
                    slot[h].T(slot[h].t - G);
                    Field();
                    slot[h].R(slot[h].l + e);
                    Field();
                    slot[h].B(slot[h].t + C);
                }
            }
            if (g == 6 || g == 10)
                for (h = 0; h < count; h++)
                {
                    I = slot[h].t;
                    Field();
                    Field();
                    slot[h].T(b - slot[h].b);
                    slot[h].B(b - I);
                }
            if (g == 9 || g == 10)
                for (h = 0; h < count; h++)
                {
                    J = slot[h].l;
                    Field();
                    Field();
                    slot[h].L(c - slot[h].r);
                    slot[h].R(c - J);
                }
            break;
        }
        for (h = 0; h < count; h++)
        {
            Field();
            image[h].L(slot[h].l + (e - iconSizes[icons[h]].w) / 2);
            Field();
            image[h].T(slot[h].t + (C - iconSizes[icons[h]].h) / 2);
            Field();
            image[h].R(iconSizes[icons[h]].w + image[h].l);
            Field();
            image[h].B(iconSizes[icons[h]].h + image[h].t);
        }
        box.L(o);
        box.T(k);
        box.R(j - 0 - 0 + o);
        box.B(i - 0 - 0 + k);
    }
}
#endif

#if RETAIL_ROUTINE == 0x478e20
enum
{
    direction0,
    direction1,
    direction2,
    direction3,
    direction4
};
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    void L(int v)
    {
        l = v;
        return;
    }
    void T(int v)
    {
        t = v;
        return;
    }
    void R(int v)
    {
        r = v;
        return;
    }
    void B(int v)
    {
        b = v;
        return;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt < vb)
            {
                t = vt;
                b = vb;
            }
            else
            {
                t = vb;
                b = vt;
            }
        }
        else
        {
            l = vl;
            r = vr;
            t = vt;
            b = vb;
        }
        return;
    }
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
    char tail[0x74];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    Canvas *Copy(Rect);
    void Draw(int, int, Canvas *, Rect);
};

struct WinMan
{
    int unused;
    struct Owner
    {
        int pad[5];
        Rect box;
        Rect Bounds()
        {
            return box;
        }
    } *owner;
    char pad[20];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct CursorArt
{
    int pad[3];
    Canvas *img;
    int x, y, w, h, unused, show, more[68], frame;
};
struct CursorGame
{
    int pad[39];
    CursorArt *art;
};
extern "C" CursorGame *cursorGame;
extern "C"
{
    unsigned(__stdcall *slideTime)();
    void slideSetup(Canvas *);
}
struct Window
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void Start(int, int);
    virtual void Finish(int, int, int);
    int unused[3];
    Canvas *saved;
    char pad[112];
    Canvas *base, *art;
    int flags, other, enabled, more, offset;
    char rest[48];
    Rect box;
    int steps;
    char extra[80];
    int mx, my;
    void Slide(int);
    void Paint(Canvas *a, int b, int c)
    {
        Rect e;
        int f, g, h, i;
        Shade j;
        int k, l, m, n;
        struct
        {
            CursorArt *art;
            int x, y, r, t;
        } o;
        Field();
        o.y = my;
        o.x = mx;
        o.art = cursorGame->art;
        if (o.art->show)
        {
            i = a->ink;
            Field();
            g = i;
            h = a->blend;
            Field();
            f = o.art->frame * o.art->w;
            if (f < 0)
                f = 0 - f;
            k = a->Color(&j, 255, 0, 255)->value;
            a->ink = k;
            Field();
            m = a->blend;
            a->blend = 1;
            a->Mode(a->pen, -1);
            Field();
            o.t = o.art->h - 1;
            o.r = o.art->w + f - 1;
            e.Set(f, 0, o.r, o.t);
            a->Draw(o.x - o.art->x, o.y - o.art->y, o.art->img, e);
            n = a->blend;
            a->blend = h;
            a->Mode(a->pen, -1);
            Field();
            l = g;
            a->ink = l;
            Field();
        }
        return;
    }
};
void Window::Slide(int animate)
{
    Canvas *a;
    Rect b, c;
    int d, e;
    Rect f;
    int g;
    unsigned h;
    int i;
    Rect j;
    int k, l;
    Canvas *m;
    b.l = b.t = b.r = b.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    if (animate)
    {
        g = 0;
        d = 0;
        k = 0;
        j.l = j.t = j.r = j.b = 0;
        Field();
        f.l = f.t = f.r = f.b = 0;
        Field();
        i = 0;
        f.L(0);
        f.T(0);
        Field();
        Field();
        f.R(box.r - box.l);
        Field();
        Field();
        f.B(box.b - box.t);
        if (!saved)
        {
            i = 1;
            m = graphicsWinMan->BeginPaint(0);
            saved = m->Copy(box);
            graphicsWinMan->EndPaint();
        }
        Field();
        if (enabled)
            k = offset;
        if (flags & 3)
        {
            Field();
            l = (base->width << 8) / steps;
        }
        else
        {
            Field();
            l = (base->height << 8) / steps;
        }
        Field();
        Field();
        Start(box.l, box.t);
        Field();
        Field();
        Finish(box.r, box.b, 1);
        Field();
        {
            {
                j = graphicsWinMan->owner->Bounds();
                for (e = 1; e <= steps; e++)
                {
                    h = slideTime() + 10;
                    g += l;
                    d = g >> 8;
                    if (k - 0 - 0 < d)
                    {
                        if (steps == e)
                        {
                            if (flags & 3)
                            {
                                d = art->width;
                                Field();
                            }
                            else
                            {
                                d = art->height;
                                Field();
                            }
                        }
                        if (flags & 1)
                        {
                            c.L(0);
                            c.R(d);
                            c.T(0);
                            Field();
                            c.B(art->height);
                            Field();
                            b.L(j.r + 1 - d);
                            Field();
                            b.R((volatile int &)j.r);
                            Field();
                            b.T((volatile int &)box.t);
                            Field();
                            b.B((volatile int &)box.b);
                        }
                        else if (flags & 2)
                        {
                            Field();
                            c.L(art->width - d);
                            Field();
                            c.R(art->width);
                            c.T(0);
                            Field();
                            c.B(art->height);
                            b.L(0);
                            b.R(d);
                            Field();
                            b.T((volatile int &)box.t);
                            Field();
                            b.B((volatile int &)box.b);
                        }
                        else if (flags & 4)
                        {
                            c.L(0);
                            Field();
                            c.R(art->width);
                            Field();
                            c.T(art->height - d);
                            Field();
                            c.B(art->width);
                            Field();
                            b.L((volatile int &)box.l);
                            Field();
                            b.R((volatile int &)box.r);
                            b.T(0);
                            b.B(d);
                        }
                        else
                        {
                            c.L(0);
                            Field();
                            c.R(art->width);
                            c.T(0);
                            c.B(d);
                            Field();
                            b.L((volatile int &)box.l);
                            Field();
                            b.R((volatile int &)box.r);
                            Field();
                            b.T(j.b + 1 - d);
                            Field();
                            b.B((volatile int &)j.b);
                        }
                        a = graphicsWinMan->BeginPaint(this);
                        slideSetup(a);
                        Field();
                        Field();
                        a->Draw(box.l, box.t, saved, f);
                        Field();
                        Field();
                        a->Draw(b.l, b.t, art, c);
                        graphicsWinMan->EndPaint();
                        while (slideTime() < h)
                        {
                        }
                    }
                }
                a = graphicsWinMan->BeginPaint(this);
                Paint(a, 0, 0);
                graphicsWinMan->EndPaint();
                if (i)
                {
                    delete saved;
                    saved = 0;
                }
            }
        }
    }
    else
    {
        c.L(0);
        Field();
        c.R((volatile int &)art->width);
        c.T(0);
        Field();
        c.B((volatile int &)art->height);
        a = graphicsWinMan->BeginPaint(this);
        slideSetup(a);
        Field();
        Field();
        a->Draw(box.l, box.t, art, c);
        Paint(a, 0, 0);
        graphicsWinMan->EndPaint();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ef454
inline void Field()
{
    return;
}
struct FrameVec
{
    float x, y, z;
};
struct FramePt
{
    int x, y;
};
struct FrameInk
{
    int color;
};
struct FrameRect
{
    int l, t, r, b;
    void Set(int x, int y, int u, int v)
    {
        if (1)
        {
            if (x < u)
            {
                l = x;
                r = u;
            }
            else
            {
                l = u;
                r = x;
            }
            if (y < v)
            {
                t = y;
                b = v;
            }
            else
            {
                t = v;
                b = y;
            }
        }
        else
        {
            l = x;
            r = u;
            t = y;
            b = v;
        }
        return;
    }
};
struct FramePort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual FrameInk Color(int, int, int);
    int pad[2], height, unused[13], target, space, x, y, z, fill, gap[8], state, tail[4], ink;
    FramePt Move(int u, int v)
    {
        FramePt a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    void Solid()
    {
        int old = fill;
        fill = 1;
        return;
    }
    void Ink(int v)
    {
        ink = v;
        return;
    }
};
struct FrameWindow
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void Paint(int);
};
struct FrameCursor
{
    void Hide(int);
    void Show();
    void Update();
};
struct FrameWinMan
{
    int pad;
    FrameWindow *window;
    int gap[5];
    FramePort *screen;
    int tail[45];
    FrameCursor *cursor;
    FrameWindow *Window()
    {
        return window;
    }
};
struct FrameDesc
{
    int size, fields[26];
};
struct FrameSurface
{
    struct Table
    {
        int pad[25];
        int(__stdcall *Lock)(FrameSurface *, int, FrameDesc *, int, int);
        int gap[6];
        void(__stdcall *Unlock)(FrameSurface *, int);
    } *ops;
};
struct FrameVideo
{
    char pad[0x1a7e];
    int front, back;
    void Front(FrameSurface **);
    void Back(FrameSurface **);
};
struct FrameFont
{
    void Print(FramePort *, char *, int);
};
struct FrameStrings
{
    char *Get(int);
};
struct FrameUI
{
    void Tick();
};
struct FrameGame
{
    int pad[46];
    FrameUI *ui;
    void Update(int);
    void Tick()
    {
        ui->Tick();
        return;
    }
};
struct FrameScene
{
    int pad[45], a, gap[4], polys, space[12], last;
    void Position(FrameVec *);
    void Begin();
    int Test(float, float, float, void *);
    int Gamma();
};
struct FrameCamera
{
    char pad[0x2e0];
    char data[0xd4];
    int a, b, c, d, e, f;
    void Update();
    void Pos(float *, float *, float *);
    void Eye(float *, float *, float *);
    void Up(FrameVec *);
    void Look(FrameVec *);
    void Hit(int, int, int);
    void Step(int, int, int);
};
struct FrameAudio
{
    void Set(FrameVec *, FrameVec *, FrameVec *);
    void Scene(FrameScene *);
};
struct FrameRenderer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Start();
    virtual void v8();
    virtual int Render(int, int, int, int, int);
    virtual void End();
};
extern "C"
{
    extern FrameWinMan *frameWindows;
    extern FrameGame *frameGame;
    extern FrameVideo *frameVideo;
    extern FrameAudio *frameAudio;
    extern FrameStrings *frameStrings;
    extern FrameFont *frameFont;
    extern FramePort *frameHud;
    extern int frameActive, frameStop, frameType, frameStats, frameDetails, frameLevel, frameInk, frameTotal, frameFree,
        frameRoom, framePage;
    extern short frameVoice;
    extern unsigned frameCount, frameMark, frameNow, frameTime, frameLast, frameDelta;
    extern float frameFPS, frameRate, frameScale, frameCoords;
    unsigned(__stdcall *frameClock)();
    int sprintf(char *, const char *, ...);
    extern char frameFmt1[], frameFmt2[], frameFmt3[], frameFmt4[], frameFmt5[], frameFmt6[], frameFmt7[], frameFmt8[];
    void frameBind(FrameSurface *, int);
    void frameTarget(int, int);
}
struct FrameWorld
{
    char pad[0x110];
    FrameRenderer *renderer;
    FrameCamera *camera;
    FrameScene *scene;
    char space[0x810];
    float heading;
    char gap[84];
    int mode, dirty;
    void Advance(unsigned);
    void Reset();
    void Animate(unsigned);
    int Draw(int (*)(int), int);
};
int FrameWorld::Draw(int (*callback)(int), int arg)
{
    short a;
    FrameSurface *b;
    FrameVec c;
    char d[128];
    FrameVec e, f, g;
    short h, i, j;
    int k, l;
    FrameVec m;
    unsigned n;
    FrameDesc o;
    {
        FrameRect A, B;
        Field();
        Field();
        Field();
        Field();
        if (!frameActive || !scene)
            return 0;
        frameGame->Update(0);
        frameStop = 0;
        renderer->Start();
        camera->Update();
        Advance(frameDelta);
        if (dirty)
        {
            Reset();
            dirty = 0;
        }
        camera->Pos(&m.x, &m.y, &m.z);
        scene->Position(&m);
        Animate(frameDelta);
        scene->Begin();
        if (mode == 3)
        {
            if (scene->Test(m.x, m.y, m.z, camera->data) > 0)
                camera->Hit(scene->a, scene->polys, scene->last);
        }
        else
        {
            camera->Eye(&m.x, &m.y, &m.z);
            if (scene->Test(m.x, m.y, m.z, camera->data) > 0)
                camera->Step(scene->a, scene->polys, scene->last);
        }
        camera->Eye(&f.z, &f.y, &f.x);
        e.x = f.z;
        e.y = f.y;
        e.z = f.x;
        camera->Up(&c);
        camera->Look(&g);
        frameAudio->Set(&e, &g, &c);
        frameAudio->Scene(scene);
        k = renderer->Render(camera->a, camera->c, camera->d, camera->f, camera->e);
        if (!frameActive || frameStop)
            return 0;
        frameCount++;
        if (frameCount > 10)
        {
            n = 0;
            frameNow = frameClock();
            n = frameNow - frameTime;
            frameDelta = frameNow - frameLast;
            if (frameDelta > 500)
                frameDelta = 500;
            frameLast = frameNow;
            if (n > 125)
            {
                frameFPS = (frameCount - frameMark) * frameScale / n;
                frameTime = frameNow;
                frameMark = frameCount;
            }
        }
        frameVideo->Back(&b);
        Field();
        Field();
        frameBind(b, frameWindows->screen->state);
        if (frameType == 1)
        {
            o.size = 108;
            frameVideo->Back(&b);
            k = b->ops->Lock(b, 0, &o, 1, 0);
            if (!k)
            {
                Field();
                Field();
                Field();
                frameTarget(frameVideo->back, frameWindows->screen->target);
                b->ops->Unlock(b, 0);
            }
        }
        else
        {
            Field();
            Field();
            Field();
            frameTarget(frameVideo->back, frameWindows->screen->target);
        }
        frameWindows->cursor->Hide(0);
        frameWindows->Window()->Paint(1);
        if (callback && callback(arg))
            frameWindows->Window()->Paint(1);
        frameGame->Tick();
        h = f.z * frameCoords;
        i = f.y * frameCoords;
        j = f.x * frameCoords;
        a = heading;
        if (frameStats)
        {
            A.Set(0, 0, 145, 31);
            frameHud->Solid();
            frameHud->Color(0, 0, 0);
            frameHud->Ink(frameInk);
            if (frameDetails)
            {
                sprintf(d, frameFmt1, frameFPS, camera->e, scene->polys);
                frameHud->Move(3, 3);
                frameFont->Print(frameHud, d, 0);
                if (frameLevel >= 2 && frameLevel != 5)
                {
                    sprintf(d, frameFmt2, frameTotal, frameTotal - frameFree);
                    frameHud->Move(3, 19);
                    frameFont->Print(frameHud, d, 0);
                }
            }
            else
            {
                sprintf(d, frameFmt3, frameStrings->Get(16000), frameFPS);
                Field();
                Field();
                frameHud->Move(3, frameWindows->screen->height - 20);
                frameFont->Print(frameHud, d, 0);
            }
        }
        if (frameDetails && frameLevel >= 3 && frameLevel != 5)
        {
            B.Set(0, 32, 145, 73);
            frameHud->Solid();
            frameHud->Color(0, 0, 0);
            frameHud->Ink(frameInk);
            sprintf(d, frameFmt4, frameRoom, framePage);
            frameHud->Move(3, 35);
            frameFont->Print(frameHud, d, 0);
            sprintf(d, frameFmt5, h, i, j);
            frameHud->Move(3, 51);
            frameFont->Print(frameHud, d, 0);
            sprintf(d, frameFmt6, a, scene->Gamma());
            frameHud->Move(3, 67);
            frameFont->Print(frameHud, d, 0);
        }
        if (frameDetails && frameLevel == 4)
        {
            sprintf(d, frameFmt7, frameRate);
            frameHud->Move(3, 89);
            frameFont->Print(frameHud, d, 0);
        }
        if (frameLevel == 5)
        {
            sprintf(d, frameFmt8, frameVoice);
            frameHud->Move(3, 83);
            frameFont->Print(frameHud, d, 0);
        }
        renderer->End();
        frameVideo->Front(&b);
        Field();
        Field();
        frameBind(b, frameWindows->screen->state);
        Field();
        Field();
        Field();
        frameTarget(frameVideo->front, frameWindows->screen->target);
        frameWindows->cursor->Show();
        frameWindows->cursor->Update();
        return k;
    }
}
#endif

#if RETAIL_ROUTINE == 0x45af11
inline void Field()
{
    return;
}
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    char *strchr(const char *, int);
    void *memset(void *, int, unsigned);
    int boxMagnitude(int);
    int bootDigit(int);
    int bootLetter(int);
    int bootUpper(int);
    void bootCwd(char *, int);
    int bootStat(char *, void *);
    void bootMkdir(char *);
    int(__stdcall *bootFind)(char *, char *);
    int(__stdcall *bootString)(int, int, char *, int);
    int(__stdcall *bootBox)(int, char *, char *, int);
    int(__stdcall *bootFile)(char *, void *, int);
    void(__stdcall *bootLog)(char *);
    int(__stdcall *bootModule)(int);
    unsigned(__stdcall *bootClock)();
    extern char bootTitle[], bootClass[], bootCaption[], bootDefaults[], bootIni[], bootIniName[], bootEight[],
        bootList[], bootError[], bootHelp[], bootRoot[], bootSave[], bootPath[];
    extern int bootStack, bootAuto, bootDebug, bootLevel, bootFPS, bootDriver, bootRequired, bootOptions, bootVideo,
        bootLibrary, bootAudio, bootValid, bootFeature, bootTexture, bootFilter, bootQuality, bootSound, bootKeep,
        bootActive;
    extern unsigned bootPeriod;
    extern float bootPercent;
    extern char bootSize;
    void bootSetup();
    void bootExit();
    void bootCursor();
    void bootInit();
    void bootNew();
    void bootSplash(void *);
    void bootSoundStart(int, int);
    void bootVolume(int);
    void bootSeed(int);
    void bootLoop();
    void bootSoundEnd();
    void bootDone();
}
struct BootRect
{
    int l, t, r, b;
    void Set(int x, int y, int u, int v)
    {
        if (1)
        {
            if (x < u)
            {
                l = x;
                r = u;
            }
            else
            {
                l = u;
                r = x;
            }
            if (y < v)
            {
                t = y;
                b = v;
            }
            else
            {
                t = v;
                b = y;
            }
        }
        else
        {
            l = x;
            r = u;
            t = y;
            b = v;
        }
        return;
    }
};
struct BootConfig
{
    char name[33];
    int enable, pad, volume;
    char gap[84];
    int music, mute;
    char space[80], player[32];
    int size, unused, master, extra, feature, level, required, flag;
    char more[20];
    int fps, driver, texture, filter, quality, audio, unk, options, detail;
    char tail[4], user[83];
    int check;
    char rest[20];
    BootConfig(char *);
    void Read(int);
    void Copy(BootConfig *);
    void Save();
    void Post();
    void Params(int *, int *, int *, int *);
    void User(char *s)
    {
        if (s)
            strcpy(user, s);
        else
            *user = 0;
        return;
    }
    void Name(char *s)
    {
        if (s)
            strcpy(name, s);
        else
            *name = 0;
        return;
    }
    void Player(char *s)
    {
        if (s)
            strcpy(player, s);
        else
            *player = 0;
        return;
    }
    void Driver(int n)
    {
        if (n >= 0 && n <= 3)
            driver = n - 0 - 0 - 0 - 0;
        return;
    }
    int Size()
    {
        return size;
    }
    void Limit(int n)
    {
        if (n > 0 && n <= 8)
            size = n - 0 - 0 - 0 - 0;
        return;
    }
};
struct BootResources
{
    char data[58];
    BootResources(int);
    int Open(char *, int);
};
struct BootString
{
    char data[208];
    BootString(int);
    char *Get(int);
    void Load(int, char *, int);
};
struct BootPort
{
    int pad;
    int *bits;
    void Enable()
    {
        if (bits - 0 - 0 - 0 - 0 - 0)
            *bits = 1;
        return;
    }
};
struct BootSurface
{
    struct Ops
    {
        int pad[22];
        int(__stdcall *Wait)(BootSurface *, int, int);
    } *ops;
};
struct BootDriver
{
    void Get(BootSurface **);
};
struct BootWindow
{
    char pad[20];
    BootRect area;
    int Message(char *, char *, int);
    int W()
    {
        Field();
        return boxMagnitude(area.r - area.l) + 1;
    }
    int H()
    {
        Field();
        return boxMagnitude(area.b - area.t) + 1;
    }
};
struct BootWindows
{
    int unused;
    BootWindow *window;
    int pad[6];
    BootDriver *driver;
    char rest[184];
    BootWindows(BootPort *, int);
    void State(int);
    BootWindow *Window()
    {
        return window;
    }
};
struct BootHelp
{
    char data[1019];
    BootHelp(char *);
};
struct BootProfile
{
    char pad[256];
    unsigned short room;
    char spare;
    unsigned short chapter;
    char mode;
    char gap[3];
    unsigned short entry;
    int Read(char *, BootProfile *, int);
    void Reset(int, int);
    int Exists();
    void Load();
    void Close();
};
struct BootAudio
{
    char data[244];
    int enabled;
    char more[12];
    BootAudio(int);
    void Set(int, float);
    void Volume(float);
    void Close();
};
struct BootState
{
    int a, b, c, d, e, f, g, h, i, j, k;
};
struct BootRender
{
    virtual int Init();
    virtual void v1();
    virtual void v2();
    virtual void State(BootState *);
    virtual void v4();
    virtual void v5();
    virtual void Quality(int, int, int);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void Detail(int);
};
struct BootSoft : BootRender
{
    char pad[624];
    BootSoft(int, int);
};
struct BootAccel : BootRender
{
    char pad[12404];
    BootAccel(int, int);
    ~BootAccel();
};
struct BootWorld
{
    char pad[2960];
    BootWorld();
    void Setup(int, int, int, int);
    void Set(BootRender *, int);
};
struct BootFont
{
    char data[28];
    BootFont();
};
struct BootHints
{
    char data[1357];
    BootHints();
};
struct BootFiles
{
    char data[800];
    BootFiles();
};
struct BootInput
{
    char data[267];
    BootInput();
};
struct BootMusic
{
    char data[2450];
    BootMusic();
};
struct BootChapters
{
    void Open(int, int, int);
    char data[304];
    BootChapters();
};
struct BootRooms
{
    void Open(int, int, int);
    char data[12];
    BootRooms();
};
struct BootGame
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void Start();
    void Init(int);
    void Begin();
    void Intro();
    char data[196];
    BootGame();
};
extern "C"
{
    BootPort *bootDisplay(int, int, int);
    extern BootResources *bootResources;
    extern BootConfig *bootDefault, *bootConfig;
    extern BootPort *bootPort;
    extern BootString *bootStrings;
    extern BootWindows *bootWindows;
    extern BootHelp *bootGuide;
    extern BootProfile bootProfile;
    extern BootWorld *bootWorld;
    extern BootAudio *bootMixer;
    extern BootSoft *bootSoft;
    extern BootAccel *bootAccel;
    extern BootFont *bootFont;
    extern BootHints *bootHints;
    extern BootFiles *bootFiles;
    extern BootInput *bootInput;
    extern BootMusic *bootMusic;
    extern BootChapters *bootChapters;
    extern BootRooms *bootRooms;
    extern BootGame *bootGame;
}
extern "C" int __stdcall WinMain(int instance, int prev, char *cmd, int show)
{
    int a;
    BootRect b;
    int c, d, e;
    char *f;
    int g;
    float h;
    int i;
    BootRender *j;
    int k;
    BootState l;
    int m;
    unsigned n;
    int o;
    {
        char A[27];
        float B;
        char C;
        int D;
        char E[256], F[128], G[136];
        unsigned H;
        BootSurface *I;
        int J;
        unsigned K;
        char L[36], M[36];
        int N, O;
        {
            int za, zb;
            float zc;
            int zd;
            char ze[150], zf[50];
            C = 0;
            c = 0;
            e = 1;
            k = 0;
            d = -1;
            o = -1;
            g = -1;
            m = -1;
            // clang-format off
__asm {
mov eax,ebp
mov bootStack,eax
}
            // clang-format on
            if (bootFind(bootClass, bootTitle))
            {
                bootString(instance, 16002, E, 256);
                bootBox(0, E, bootCaption, 48);
                return 0;
            }
            memset(A, 0, 27);
            f = cmd;
            while (*f)
            {
                f = strchr(f, 0x2f2f);
                if (!f)
                    break;
                f++;
                switch (bootUpper(*f++))
                {
                case 67:
                    d = 0;
                    for (; bootDigit(*f); f++)
                    {
                        d *= 10;
                        d += *f - 48;
                    }
                    if (d > 0)
                        m = 0;
                    break;
                case 69:
                    o = 0;
                    for (; bootDigit(*f); f++)
                    {
                        o *= 10;
                        o += *f - 48;
                    }
                    break;
                case 65:
                    bootAuto = 1;
                    break;
                case 68:
                    bootDebug = 1;
                    bootLevel = 3;
                    break;
                case 70:
                    bootFPS = 1;
                    break;
                case 73:
                    k = 1;
                    break;
                case 78:
                    for (n = 0; n < 26; n++)
                    {
                        if (bootLetter(*f))
                            A[n] = bootUpper(*f++);
                        else
                            break;
                    }
                    break;
                case 82:
                    g = 0;
                    for (; bootDigit(*f); f++)
                    {
                        g *= 10;
                        g += *f - 48;
                    }
                    if (g >= 0)
                        m = 1;
                    break;
                case 85:
                    C = 1;
                    for (; bootDigit(*f); f++)
                    {
                        c *= 10;
                        c += *f - 48;
                    }
                    break;
                case 87:
                    bootDriver = 0;
                    break;
                case 88:
                    bootDriver = 3;
                    break;
                case 89:
                    bootDriver = 1;
                    break;
                case 90:
                    bootDriver = 2;
                    break;
                case 0:
                    break;
                }
            }
            bootCwd(bootRoot, 256);
            bootResources = new BootResources(16);
            bootDefault = new BootConfig(bootDefaults);
            bootDefault->Read(1);
            bootConfig = new BootConfig(bootIni);
            strcpy(F, bootRoot);
            strcat(F, "\\Tex.ini");
            if (bootFile(F, G, 0x4000) != -1)
            {
                bootConfig->User(A);
                bootConfig->Read(0);
            }
            else
            {
                bootConfig->Copy(bootDefault);
                if (*A)
                    bootConfig->User(A);
                bootConfig->Name(bootIniName);
                bootConfig->Save();
            }
            bootSetup();
            if (!bootLevel)
            {
                bootLevel = bootConfig->level;
                Field();
                if (bootLevel >= 1)
                    bootDebug = 1;
            }
            bootRequired = bootConfig->required;
            Field();
            if (bootDriver == -1)
            {
                bootDriver = bootConfig->driver;
                Field();
            }
            Field();
            bootPort = bootDisplay(instance, show, bootConfig->size);
            if (!bootPort)
                return 0;
            Field();
            if (bootConfig->size == 7 || bootConfig->Size() == 8)
                bootLibrary = bootResources->Open(bootEight, 0);
            else
                bootLibrary = bootResources->Open(bootList, 0);
            if (!bootLibrary)
            {
                bootLog(bootError);
                bootExit();
                return -1;
            }
            D = bootConfig->fps;
            Field();
            if (D == 1)
                bootFPS = 1;
            bootOptions = bootConfig->options;
            Field();
            i = bootConfig->flag;
            Field();
            if (i)
                bootPort->Enable();
            bootStrings = new BootString(bootModule(0));
            bootWindows = new BootWindows(bootPort, bootVideo);
            Field();
            bootWindows->driver->Get(&I);
            I->ops->Wait(I, 1, 0);
            H = bootClock();
            for (J = 0; J < 60; J++)
                I->ops->Wait(I, 1, 0);
            K = bootClock();
            bootPeriod = (K - H) / 60;
            bootCursor();
            b.Set(0, 0, bootWindows->Window()->W(), bootWindows->Window()->H());
            bootGuide = new BootHelp(bootHelp);
            switch (bootWindows->Window()->W())
            {
            case 800:
                bootSize = 0;
                break;
            case 1024:
                bootSize = 1;
                break;
            case 1152:
                bootSize = 2;
                break;
            case 1280:
                bootSize = 3;
                break;
            default:
                bootSize = 4;
                break;
            }
            bootInit();
            if (bootStat(bootSave, M) == -1)
                bootMkdir(bootSave);
            if (bootStat(bootPath, M) == -1)
                bootMkdir(bootPath);
            Field();
            strcpy(L, bootConfig->player);
            strcat(L, ".plr");
            Field();
            if (bootProfile.Read(L, &bootProfile, 1) == -1)
            {
                bootProfile.Reset(0, 0);
                bootConfig->Player(0);
            }
            bootWorld = new BootWorld;
            bootConfig->Post();
            bootConfig->Params(&O, &za, &N, &zb);
            bootWorld->Setup(O, za, zb, N);
            bootAudio = bootConfig->audio;
            Field();
            bootMixer = new BootAudio(bootAudio);
            if (!bootMixer->enabled)
            {
                Field();
                bootWindows->window->Message(bootStrings->Get(16006), bootStrings->Get(16005), 2);
            }
            Field();
            zc = bootConfig->volume / bootPercent;
            bootMixer->Set(10, zc);
            Field();
            zc = bootConfig->master / bootPercent;
            Field();
            bootMixer->Volume(bootConfig->enable ? 0 : zc);
            a = 0;
            if (!bootDriver)
                a = 2;
            if (bootRequired == 1 && bootDriver == 3)
            {
                Field();
                bootWindows->window->Message(bootStrings->Get(16008), bootStrings->Get(16007), 2);
                bootExit();
                return -1;
            }
            if (bootDriver == 3)
            {
                bootSoft = new BootSoft(bootVideo, a);
                bootSoft->Init();
                Field();
                bootSoft->Detail(bootConfig->detail == 2);
                j = bootSoft;
                bootWorld->Set(bootSoft, bootDriver);
            }
            else
            {
                bootAccel = new BootAccel(bootVideo, a);
                zd = bootAccel->Init();
                bootWorld->Set(bootAccel, bootDriver);
                if (zd)
                {
                    delete bootAccel;
                    bootAccel = 0;
                    bootValid = 0;
                    if (bootRequired == 1)
                    {
                        Field();
                        bootWindows->window->Message(bootStrings->Get(16012), bootStrings->Get(16011), 2);
                        bootExit();
                        return -1;
                    }
                    bootDriver = 3;
                    bootSoft = new BootSoft(bootVideo, a);
                    bootSoft->Init();
                    j = bootSoft;
                    bootWorld->Set(bootSoft, bootDriver);
                    bootConfig->Driver(bootDriver);
                    Field();
                    if (bootConfig->size > 6)
                    {
                        bootConfig->Limit(6);
                        Field();
                        bootWindows->window->Message(bootStrings->Get(16012), bootStrings->Get(16011), 2);
                        bootExit();
                        return -1;
                    }
                }
                else
                    j = bootAccel;
            }
            bootWindows->State(5);
            bootFeature = bootConfig->feature;
            Field();
            bootFont = new BootFont;
            bootHints = new BootHints;
            bootFiles = new BootFiles;
            bootInput = new BootInput;
            bootMusic = new BootMusic;
            bootChapters = new BootChapters;
            bootRooms = new BootRooms;
            bootGame = new BootGame;
            Field();
            if (bootConfig->check == -2)
                bootNew();
            if (m == -1)
            {
                Field();
                bootSplash(bootWindows->window);
            }
            bootGame->Init(0);
            if (!k && bootProfile.Exists())
            {
                bootStrings->Load(46, zf, 50);
                bootStrings->Load(47, ze, 150);
                Field();
                if (bootWindows->window->Message(ze, zf, 4) == 6)
                {
                    bootProfile.Load();
                    Field();
                    d = bootProfile.chapter;
                    Field();
                    g = bootProfile.room;
                    Field();
                    if (bootProfile.mode)
                    {
                        m = 0;
                        Field();
                        o = bootProfile.entry;
                    }
                    else
                    {
                        m = 1;
                        o = 0;
                    }
                }
            }
            bootGame->Start();
            switch (bootDriver)
            {
            case 0:
                l.a = 1;
                l.b = 4;
                break;
            case 1:
                l.a = 1;
                l.b = 4;
                break;
            case 2:
                l.a = 1;
                l.b = 4;
                break;
            case 3:
                l.a = 1;
                l.b = 4;
                break;
            }
            l.c = 1;
            l.d = 1;
            l.g = 2;
            l.h = 3;
            l.i = 0;
            l.j = 0;
            l.k = 0;
            j->State(&l);
            bootTexture = bootConfig->texture;
            Field();
            bootFilter = bootConfig->filter;
            Field();
            bootQuality = bootConfig->quality;
            Field();
            j->Quality(bootFilter, bootTexture, bootQuality);
            Field();
            h = bootConfig->master / bootPercent;
            Field();
            if (bootConfig->mute)
            {
            }
            else
                bootSoundStart(bootSound, bootSound);
            Field();
            B = bootConfig->music * h;
            bootVolume((int)B);
            if (C)
                bootSeed(c);
            switch (m)
            {
            case 0:
                if (o < 0)
                    o = 0;
                bootGame->Begin();
                bootChapters->Open(d, o, 0);
                break;
            case 1:
                if (o < 0)
                    o = 1;
                bootGame->Begin();
                bootRooms->Open(g, o, 0);
                break;
            default:
                bootGame->Intro();
                break;
            }
            bootLoop();
            if (!bootKeep)
                bootProfile.Close();
            bootSoundEnd();
            if (bootMixer->enabled)
                bootMixer->Close();
            bootActive = 0;
            bootExit();
            bootDone();
            return 0;
        }
    }
}
#endif
