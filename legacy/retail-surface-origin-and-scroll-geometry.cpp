#pragma pack(1)
#if RETAIL_ROUTINE == 0x477f7c
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Bounds
{
    int l, t, r, b;
};
struct OriginCanvas
{
    char pad[8];
    int width;
};
struct OriginHost
{
    char pad[28];
    OriginCanvas *screen;
};
struct OriginState
{
    void Position(int, int);
};
extern "C"
{
    extern OriginHost *originHost;
    extern Bounds bigBounds, smallBounds;
    extern Point bigPoint, smallPoint, bigOffset, smallOffset;
}
struct OriginPanel
{
    char pad[20];
    int x, y;
    char gap[0x11c - 28];
    OriginState *state;
    int unused;
    Bounds box;
    Point point, offset;
    void Release();
    void Setup();
};
void OriginPanel::Setup()
{
    Point a;
    Bounds b;
    struct
    {
        int x, y;
    } c;
    Point d;
    Field();
    Field();
    Field();
    Field();
    c.y = y;
    c.x = x;
    a.x = c.x;
    a.y = c.y;
    Field();
    Field();
    Field();
    Field();
    Field();
    state->Position(x, y);
    Field();
    Field();
    if (originHost->screen->width == 800)
    {
        box = bigBounds;
        point = bigPoint;
        offset = bigOffset;
    }
    else
    {
        box = smallBounds;
        point = smallPoint;
        offset = smallOffset;
    }
    d = a;
    box.l += d.x;
    box.t += d.y;
    box.r += d.x;
    box.b += d.y;
    b = box;
    Field();
    point.x += a.x;
    point.y += a.y;
    Release();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x444cea
struct QuadVertex
{
    int x, y;
};
struct Quad
{
    QuadVertex v[4];
    float slope[4], offset[4];
    int constant[4];
    void Prepare();
};
void Quad::Prepare()
{
    struct
    {
        int j, i;
    } f;
    for (f.i = 0; f.i < 4; f.i++)
    {
        f.j = f.i + 1;
        if (f.j == 4)
            f.j = 0;
        constant[f.i] = 0;
        if (f.i & 1)
        {
            if (v[(f.j - 0)].y == v[f.i].y)
            {
                constant[f.i] = 1;
                slope[f.i] = (float)v[f.i].x;
            }
            else
            {
                slope[f.i] = (float)(v[f.j].x - v[f.i].x) / (v[f.j].y - v[f.i].y);
                offset[f.i] = v[f.i].x - v[f.i].y * slope[f.i];
            }
        }
        else
        {
            if (v[(f.i - 0)].x == v[f.j].x)
            {
                constant[f.i] = 1;
                slope[f.i] = (float)v[f.i].y;
            }
            else
            {
                slope[f.i] = (float)(v[f.j].y - v[f.i].y) / (v[f.j].x - v[f.i].x);
                offset[f.i] = v[f.i].y - v[f.i].x * slope[f.i];
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x452124
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl < vr)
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
struct Point
{
    int x, y;
};
struct StripSurface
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
    virtual void Ink(int *, int, int, int);
    char pad[84];
    int style;
    short extra;
    unsigned short flags : 3, on : 1, pen : 4;
    void Set(int, int);
    void Fill(Rect);
};
struct StripHost
{
    char data[28];
    StripSurface *screen;
};
extern "C"
{
    extern StripHost *stripHost;
    extern Rect stripBounds;
}
struct StripView
{
    char pad[20];
    int x, y;
    void Clear(StripSurface *);
};
void StripView::Clear(StripSurface *s)
{
    Point a;
    int b;
    Rect c;
    struct
    {
        int x, y, style;
    } d;
    Rect e;
    Point f;
    struct
    {
        int last, first;
    } g;
    Field();
    Field();
    Field();
    Field();
    d.y = y;
    d.x = x;
    a.x = d.x;
    a.y = d.y;
    Field();
    s->Ink(&b, 0, 0, 0);
    d.style = s->style;
    s->style = 1;
    Field();
    g.first = s->on;
    s->on = 0;
    s->Set(s->pen, -1);
    Field();
    Field();
    if (stripHost->screen == s)
    {
        f = a;
        e.b = stripBounds.b + f.y;
        e.r = stripBounds.r + f.x;
        e.t = stripBounds.t + f.y;
        e.l = stripBounds.l + f.x;
        if (1)
        {
            if ((e.l - 0) < e.r)
            {
                c.l = e.l;
                c.r = e.r;
            }
            else
            {
                c.l = e.r;
                c.r = e.l;
            }
            if ((e.t - 0) < e.b)
            {
                c.t = e.t;
                c.b = e.b;
            }
            else
            {
                c.t = e.b;
                c.b = e.t;
            }
        }
        else
        {
            c.l = e.l;
            c.r = e.r;
            c.t = e.t;
            c.b = e.b;
        }
        Field();
        Field();
        s->Fill(c);
    }
    else
        s->Fill(stripBounds);
    g.last = s->on;
    s->on = 1;
    s->Set(s->pen, -1);
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44a3c1
extern "C"
{
    int abs(int);
    extern unsigned char codeSolved;
}
#pragma intrinsic(abs)
inline void Field()
{
    return;
}
struct Tile
{
    char pre[8];
    int x, y;
    char gap[8];
    int goalX, goalY;
    unsigned char id;
    char tail[25];
};
struct MagicSquare
{
    char pad[0x115];
    int tolerance, count;
    char gap[0x548 - 0x11d];
    Tile tiles[9];
    int Check();
};
int MagicSquare::Check()
{
    struct
    {
        int grid[9], i;
        unsigned char *line, order[24];
        Tile *p;
    } f;
    f.order[0] = 0;
    f.order[1] = 1;
    f.order[2] = 2;
    f.order[3] = 3;
    f.order[4] = 4;
    f.order[5] = 5;
    f.order[6] = 6;
    f.order[7] = 7;
    f.order[8] = 8;
    f.order[9] = 0;
    f.order[10] = 3;
    f.order[11] = 6;
    f.order[12] = 1;
    f.order[13] = 4;
    f.order[14] = 7;
    f.order[15] = 2;
    f.order[16] = 5;
    f.order[17] = 8;
    f.order[18] = 0;
    f.order[19] = 4;
    f.order[20] = 8;
    f.order[21] = 2;
    f.order[22] = 4;
    f.order[23] = 6;
    for (f.i = 0; f.i < count; f.i++)
        f.grid[f.i] = 99;
    f.p = tiles;
    for (f.i = 0; f.i < count; f.i++)
    {
        Field();
        if (abs(f.p->x - f.p->goalX) > tolerance)
            break;
        Field();
        if (abs(f.p->y - f.p->goalY) > tolerance)
            break;
        f.grid[f.p->id] = f.i + 3;
        f.p++;
    }
    if (f.i != count)
        return 0;
    f.line = f.order;
    for (f.i = 8; f.i; --f.i)
    {
        if (f.grid[f.line[1]] + f.grid[f.line[2]] + f.grid[f.line[0]] != 21)
            break;
        f.line += 3;
    }
    if (!f.i)
    {
        codeSolved = 1;
        Field();
        Field();
        Field();
        return 1;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4e38d1
inline void Field()
{
    return;
}
extern "C" int boxMagnitude(int);
struct ScrollRect
{
    int l, t, r, b;
    int Left()
    {
        return l;
    }
    int Right()
    {
        return r;
    }
    int Top()
    {
        return t;
    }
    int Bottom()
    {
        return b;
    }
};
struct ScrollHit
{
    char pad[20];
    ScrollRect bounds;
    char gap[8];
    int flags;
    char gap2[96];
    int state;
    char gap3[16];
    int start, end;
    int Disabled()
    {
        return flags & 512 ? 1 : 0;
    }
    int Part(int, int);
};
int ScrollHit::Part(int x, int y)
{
    ScrollRect a;
    a = bounds;
    Field();
    if (a.Left() - 5 > x || a.Right() + 5 < x || a.Top() - 5 > y || a.Bottom() + 5 < y)
        return 0;
    if (state == 3)
        return 3;
    Field();
    Field();
    Field();
    if (a.l + boxMagnitude(bounds.b - bounds.t) - 1 >= x)
        return 1;
    if (x < start)
    {
        if (Disabled())
            return 0;
        else
            return 4;
    }
    if (x <= end)
    {
        if (Disabled())
            return 0;
        else
            return 3;
    }
    Field();
    Field();
    Field();
    if (x < a.r - (boxMagnitude(bounds.b - bounds.t) + 1) + 2)
    {
        if (Disabled())
            return 0;
        else
            return 5;
    }
    else
        return 2;
}
#endif
