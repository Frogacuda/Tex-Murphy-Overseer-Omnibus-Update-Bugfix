#pragma pack(1)
#if RETAIL_ROUTINE == 0x432498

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
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct Piece
{
    char gap[50];
    Piece *next;
};
struct Overlay
{
    char pad[204];
    int flags;
    void Update();
    void Show(Canvas *, int);
};
struct OverlayPanel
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
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void Put(Piece *, Canvas *, int);
    virtual void v59();
    virtual void Present();
    char pad[16];
    int x, y;
    char gap[0x101 - 28];
    Canvas *image, *back;
    char more[0x10a0 - 0x109];
    Piece *first;
    char tail[36];
    Overlay *top;
    char active;
    void Decorate(int);
    void Paint();
};
void OverlayPanel::Paint()
{
    struct
    {
        int old, ink;
        Shade key;
        int height;
        Canvas *c;
        Piece *p;
    } f;
    Field();
    f.height = graphicsWinMan->screen->height;
    Field();
    back->Blit(0, 0, image);
    if (active && f.height == 480)
        Decorate(1);
    for (f.p = first; f.p; f.p = f.p->next)
        Put(f.p, back, 0);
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
    f.c->Blit(x, y, back);
    Present();
    if (active && f.height >= 600)
        Decorate(1);
    if (top)
    {
        Field();
        if (!(top->flags & 128))
            top->Update();
        top->Show(f.c, 3);
    }
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50a612
inline void Field()
{
    return;
}
struct V
{
    float x, y, z;
};
struct Edge
{
    float x, y, z, d;
};
extern "C"
{
    extern double clipScale, clipDiv;
    extern float clipTwo;
}
struct Volume
{
    char pad[124];
    Edge *edges;
    int Classify(V, V);
};
int Volume::Classify(V p, V q)
{
    struct
    {
        float r;
        int mask;
        union {
            V span;
            struct
            {
                float first, second, third;
            };
        };
        char pad[12];
    } a;
    float b;
    V c;
    int d;
    float e, g;
    struct
    {
        V sub, add, delta, sum;
        int bit;
    } h;
    a.mask = 0;
    Field();
    Field();
    Field();
    h.add.z = q.z + p.z;
    h.add.y = q.y + p.y;
    h.add.x = q.x + p.x;
    h.sum.x = h.add.x;
    h.sum.y = h.add.y;
    h.sum.z = h.add.z;
    Field();
    Field();
    c = h.sum;
    h.sub.z = q.z - p.z;
    h.sub.y = q.y - p.y;
    h.sub.x = q.x - p.x;
    h.delta.x = h.sub.x;
    h.delta.y = h.sub.y;
    h.delta.z = h.sub.z;
    Field();
    Field();
    a.span = h.delta;
    c.x /= clipTwo;
    c.y /= clipTwo;
    c.z /= clipTwo;
    Field();
    a.r = a.second >= a.first ? a.second : a.first;
    if (a.r < a.span.z)
        a.r = a.span.z;
    g = a.r * clipScale / clipDiv;
    for (d = 0, h.bit = 1; d < 5; d++, h.bit <<= 1)
    {
        Field();
        b = edges[d].y * c.y + edges[d].z * c.z + edges[d].x * c.x - edges[d].d;
        if (-g > b)
            return 0;
        if (g < b)
            a.mask |= h.bit;
    }
    if (a.mask == 31)
        return 1;
    return -1;
}
#endif

#if RETAIL_ROUTINE == 0x50ba46
inline void Field()
{
    return;
}
struct Face
{
    short count;
    unsigned short base;
};
struct V
{
    float x, y, z;
};
struct Plane
{
    float x, y, z, d;
    int type;
};
extern "C"
{
    double sqrt(double);
    extern float normZero;
}
#pragma intrinsic(sqrt)
struct FaceMesh
{
    char pad[56];
    V *pts;
    int gap[2];
    short *indices;
    void Normal(Face *, Plane *);
};
void FaceMesh::Normal(Face *p, Plane *q)
{
    V a;
    short *b;
    int c;
    union {
        V value;
        struct
        {
            float x, y, z;
        };
    } d;
    struct
    {
        float r;
    } f;
    Field();
    Field();
    q->x = 0;
    q->y = 0;
    q->z = 0;
    b = indices + p->base;
    d.value = pts[b[p->count - 1]];
    for (c = 0; p->count > c; c++, b++, d.value = a)
    {
        a = pts[*b];
        q->x -= (a.y - d.y) * (a.z + d.z);
        q->y += (a.z + d.z) * (a.x - d.x);
        q->z -= (a.y + d.y) * (a.x - d.x);
    }
    Field();
    Field();
    f.r = sqrt(q->y * q->y + q->z * q->z + q->x * q->x);
    Field();
    if (f.r != normZero)
    {
        q->x /= f.r;
        q->y /= f.r;
        q->z /= f.r;
    }
    Field();
    q->d = q->y * d.y + q->z * d.z + q->x * d.x;
    Field();
    q->type = 6;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48e04e
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Dot
{
    short x;
    const short y;
    char pad;
    unsigned char flags;
    int color;
};
struct DotCanvas
{
    char pad[76];
    int x, y;
    char gap[60];
    int color;
    void Plot(int *);
};
struct DotHost
{
    DotCanvas *Begin(int);
    void End();
};
extern "C" DotHost *dotHost;
struct DotPanel
{
    char pad[20];
    int x;
    const volatile int y;
    char gap[0x105 - 28];
    DotCanvas *canvas;
    char more[0x329 - 0x109 - 290];
    Dot dots[30];
    void Paint();
};
void DotPanel::Paint()
{
    Dot *a;
    DotCanvas *b;
    int c;
    Point d;
    int e;
    Point f;
    struct
    {
        DotCanvas *s;
        int first, second, result;
    } g;
    Point h;
    struct
    {
        DotCanvas *s;
        int x, y, px, py;
    } i;
    Point j;
    struct
    {
        int x, y, px, py;
    } k;
    b = dotHost->Begin(0);
    a = &dots[29];
    for (c = 30; c; --c)
    {
        if ((a->flags & 1) && (a->flags & 8))
        {
            i.y = a->y;
            i.x = a->x;
            i.s = canvas;
            i.py = i.s->y;
            i.px = i.s->x;
            h.x = i.px;
            h.y = i.py;
            Field();
            i.s->x = i.x;
            i.s->y = i.y;
            d = h;
            Field();
            g.first = a->color;
            g.s = canvas;
            g.s->color = g.first;
            Field();
            canvas->Plot(&e);
            Field();
            Field();
            Field();
            Field();
            k.y = (y * 1) + a->y;
            k.x = (x - 0) + a->x;
            k.py = b->y;
            k.px = b->x;
            j.x = k.px;
            j.y = k.py;
            Field();
            b->x = k.x;
            b->y = k.y;
            f = j;
            Field();
            g.second = a->color;
            b->color = g.second;
            Field();
            b->Plot(&g.result);
        }
        a--;
    }
    dotHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x5079d1
struct FrameHeader
{
    char pad[12];
    unsigned count;
    char rest[48];
};
struct FrameDevice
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
    virtual void *Lock(int, int *);
    virtual void Unlock(int);
    virtual void Palette(int, void *, int);
};
struct FrameSystem
{
    char pad[0x110];
    FrameDevice *device;
};
struct FrameStream;
extern "C"
{
    extern FrameSystem *frameSystem;
    int DecodeFrame(char *, FrameStream *, int);
}
inline void Field()
{
    return;
}
struct FrameStream
{
    char pad[20];
    int flags, reserved;
    void *palette, *pixels;
    int unused;
    unsigned index;
    int handle;
    char gap[8];
    FrameHeader *header;
    int spare;
    char *cursor;
    int Advance(int, int);
};
int FrameStream::Advance(int mode, int n)
{
    FrameDevice *a;
    int b;
    const FrameHeader *c;
    int d, e;
    c = header;
    if (!n || c->count <= 1)
        return 0;
    Field();
    a = frameSystem->device;
    pixels = a->Lock(handle, &b);
    if (!pixels)
        return index - 1;
    for (d = 0; d - 0 < n; d++)
    {
        if (index >= c->count)
            index = 0;
        if (!index)
            cursor = (char *)(c + 1);
        e = DecodeFrame(cursor, this, mode);
        if (e < 0)
        {
            cursor -= e;
            if (!(flags & 8))
                a->Palette(handle, palette, 256);
        }
        else
            cursor += e;
        index++;
    }
    a->Unlock(handle);
    return index - 1;
}
#endif
