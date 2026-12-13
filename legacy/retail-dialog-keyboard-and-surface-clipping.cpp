#pragma pack(1)
#if RETAIL_ROUTINE == 0x443e43
extern "C"
{
    extern char defaultBlock[];
    void *memset(void *, int, unsigned);
}
struct Block
{
    char *data;
    int size;
};
struct BlockStore
{
    char data[0x1ba5];
    char *Get(unsigned, int, int *);
};
char *BlockStore::Get(unsigned id, int clear, int *size)
{
    Block *a;
    unsigned *b;
    Block c[22];
    unsigned d;
    c[0].data = defaultBlock;
    c[0].size = 400;
    c[1].data = data + 5146;
    c[1].size = 161;
    c[2].data = data + 5307;
    c[2].size = 95;
    c[3].data = data + 5402;
    c[3].size = 75;
    c[4].data = data + 5477;
    c[4].size = 83;
    c[5].data = data + 5560;
    c[5].size = 51;
    c[6].data = data + 5611;
    c[6].size = 101;
    c[7].data = data + 5712;
    c[7].size = 89;
    c[8].data = data + 5801;
    c[8].size = 103;
    c[9].data = data + 5904;
    c[9].size = 47;
    c[10].data = data + 5951;
    c[10].size = 119;
    c[11].data = data + 6070;
    c[11].size = 59;
    c[12].data = data + 6129;
    c[12].size = 77;
    c[13].data = data + 6206;
    c[13].size = 317;
    c[14].data = data + 6523;
    c[14].size = 147;
    c[15].data = data + 6670;
    c[15].size = 175;
    c[16].data = data + 6845;
    c[16].size = 57;
    c[17].data = data + 6902;
    c[17].size = 37;
    c[18].data = data + 6939;
    c[18].size = 35;
    c[19].data = data + 6974;
    c[19].size = 41;
    c[20].data = data + 7015;
    c[20].size = 31;
    c[21].data = data + 7046;
    c[21].size = 31;
    if (id < 22)
        a = &c[id];
    else
        a = c;
    b = (unsigned *)a->data;
    d = ((id ^ 255) << 8) + id + 0x20200000;
    if ((*b != d && *b != 0x202000ff) || clear)
        memset(a->data, 0, a->size);
    *b = d;
    if (size)
        *size = a->size - 4;
    return (char *)(b + 1);
}
#endif

#if RETAIL_ROUTINE == 0x490ce2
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
    char extra[0x30];
    int tint;
    char tail[0x40];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Clip(Rect);
};

struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
extern "C" int bandTint;
struct Bands
{
    void Paint(int);
};
void Bands::Paint(int sides)
{
    Canvas *a;
    Rect b;
    int c, d;
    b.l = b.t = b.r = b.b = 0;
    Field();
    a = graphicsWinMan->BeginPaint(0);
    c = bandTint;
    a->tint = c;
    Field();
    d = a->fill;
    a->fill = 1;
    Field();
    Field();
    Field();
    if (graphicsWinMan->screen->width == 800)
    {
        b.Set(0, 0, 800, 140);
        a->Clip(b);
        b.Set(0, 490, 800, 600);
        a->Clip(b);
        if (sides)
        {
            b.Set(0, 0, 40, 480);
            a->Clip(b);
            b.Set(760, 0, 800, 600);
            a->Clip(b);
        }
    }
    else
    {
        b.Set(0, 0, 640, 60);
        a->Clip(b);
        b.Set(0, 405, 640, 480);
        a->Clip(b);
    }
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x473c3f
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
            if (vl + 0 < vr)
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
    void Clip(Rect);
};

struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct Point
{
    int x, y;
};
extern "C" int barOffsets[];
struct BarPanel
{
    char pad[20];
    int x, y;
    char gap[0x4e5 - 28];
    int row, col, on;
    void Show(int);
};
void BarPanel::Show(int state)
{
    Rect a;
    Canvas *b;
    Point c;
    Shade d, e;
    Rect f;
    int g;
    Point h;
    struct
    {
        int l, t, r, b;
    } i;
    Point j;
    int k, l;
    Field();
    Field();
    Field();
    Field();
    h.y = ((y - 0) - 0) + (0 + (row * 91)) + 350;
    h.x = barOffsets[col] + x;
    c.x = h.x;
    c.y = h.y;
    Field();
    a.Set(0, 0, 44, 2);
    b = graphicsWinMan->BeginPaint(0);
    if (!state || (state == -1 && !on))
        b->Color(&d, 100, 100, 100);
    else
        b->Color(&e, 255, 255, 0);
    k = b->blend;
    b->blend = 0;
    b->Mode(b->pen, -1);
    Field();
    g = b->fill;
    b->fill = 1;
    Field();
    j = c;
    i.b = j.y + a.b;
    i.r = a.r + j.x;
    i.t = a.t + j.y;
    i.l = a.l + j.x;
    f.Set(i.l, i.t, i.r, i.b);
    Field();
    b->Clip(f);
    l = b->blend;
    b->blend = 1;
    b->Mode(b->pen, -1);
    Field();
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46f7d7
struct Area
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
    char extra[0x30];
    int tint;
    char tail[0x40];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Clip(Area);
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
struct PathCell
{
    char data[3];
};
struct PathPanel
{
    char pad[20];
    int x, y;
    char gap[0x120b - 28];
    PathCell cells[256];
    void Draw(Canvas *, PathCell **, int);
};
void PathPanel::Draw(Canvas *dst, PathCell **p, int n)
{
    Area a;
    int b, c, d, e, f, g, h, i;
    Shade j;
    int k;
    a.l = a.t = a.r = a.b = 0;
    Field();
    if (n < 2 || n == 100)
        return;
    k = dst->fill;
    dst->fill = 1;
    Field();
    dst->Color(&j, 0, 252, 0);
    Field();
    if (graphicsWinMan->screen == dst)
    {
        Field();
        b = x;
        Field();
        Field();
        c = y;
        Field();
    }
    else
    {
        b = 0;
        c = 0;
    }
    h = ((unsigned)*p - (unsigned)cells) / 3;
    p++;
    d = b + 160 + h % 16 * 21;
    g = c + 87 + h / 16 * 21;
    d++;
    g++;
    for (f = 1; n > f; f++)
    {
        h = ((unsigned)*p - (unsigned)cells) / 3;
        p++;
        e = b + 160 + h % 16 * 21;
        i = c + 87 + h / 16 * 21;
        e++;
        i++;
        if (e == d)
        {
            a.l = d - 1;
            Field();
            a.r = d + 1;
            Field();
            a.t = i < g ? i : g;
            Field();
            a.b = i > g ? i : g;
            Field();
        }
        else
        {
            a.t = g - 1;
            Field();
            a.b = g + 1;
            Field();
            a.l = e < d ? e : d;
            Field();
            a.r = e > d ? e : d;
            Field();
        }
        dst->Clip(a);
        d = e;
        g = i;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x42cc62
inline void Field()
{
    return;
}
struct HitConfig
{
    char pad[388];
    int flags;
};
extern "C"
{
    extern HitConfig *hitConfig;
    extern int hitInset;
    int boxMagnitude(int);
}
struct HitZone
{
    int l, t, r, b;
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
};
struct HitPanel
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
    virtual void Reset();
    char pad[16];
    int x, y, right;
    char gap[0x22e - 32];
    HitZone zones[6];
    int count, gap2, height;
    int Special()
    {
        return hitConfig->flags & 128;
    }
    void Select(int);
    void Test(int, int);
};
void HitPanel::Test(int u, int v)
{
    int a, b;
    HitZone c;
    int d, e, f, g;
    if (count)
    {
        Field();
        if ((hitConfig->flags & 1) && !Special())
        {
            for (a = 0; count > a; a++)
            {
                if (zones[a].Hit(u, v))
                {
                    Reset();
                    Field();
                    Select(a);
                    break;
                }
            }
        }
        else
        {
            c.l = c.t = c.r = c.b = 0;
            Field();
            for (b = 0; count > b; b++)
            {
                Field();
                Field();
                g = x + hitInset + 3;
                c.l = g;
                Field();
                Field();
                Field();
                Field();
                f = c.l + boxMagnitude(right - x) + 1 - (hitInset + 3);
                c.r = f;
                Field();
                Field();
                Field();
                e = y - 0 - 0 - 0 - 0 + height * b + 3;
                c.t = e;
                Field();
                Field();
                d = c.t - 0 - 0 - 0 - 0 + height - 6;
                c.b = d;
                Field();
                if (c.Hit(u, v))
                {
                    Reset();
                    Field();
                    Select(b);
                    break;
                }
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49213a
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
            if (vl + 0 < vr)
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
    void Clip(Rect);
};

struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct Point
{
    int x, y;
};
extern "C" int barOffsets[];
struct SliderPanel
{
    char pad[20];
    int x, y;
    char gap[0x5b7 - 28];
    int row, col, on;
    void Show(int);
};
void SliderPanel::Show(int state)
{
    Rect a;
    Canvas *b;
    Point c;
    Shade d, e;
    Rect f;
    int g;
    Point h;
    struct
    {
        int l, t, r, b;
    } i;
    Point j;
    int k, l;
    Field();
    Field();
    Field();
    Field();
    h.y = ((y - 0) - 0) + (row * 36) + 192;
    h.x = x - 0 - 0 + col * 15 + 330;
    c.x = h.x;
    c.y = h.y;
    Field();
    a.Set(0, 0, 11, 1);
    b = graphicsWinMan->BeginPaint(0);
    if (!state || (state == -1 && !on))
        b->Color(&d, 8, 8, 8);
    else
        b->Color(&e, 255, 255, 0);
    k = b->blend;
    b->blend = 0;
    b->Mode(b->pen, -1);
    Field();
    g = b->fill;
    b->fill = 1;
    Field();
    j = c;
    i.b = j.y + a.b;
    i.r = a.r + j.x;
    i.t = j.y - 0 + a.t;
    i.l = j.x - 0 + a.l;
    f.Set(i.l, i.t, i.r, i.b);
    Field();
    b->Clip(f);
    l = b->blend;
    b->blend = 1;
    b->Mode(b->pen, -1);
    Field();
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ffb91
struct Level
{
    int w, h, pad[7];
};
struct Texture
{
    int count, selected, items[3];
};
struct Order
{
    int id, key;
};
struct TextureBank
{
    int pad;
    Order *order;
    char gap[36];
    int square;
    char more[40];
    int count;
    char rest[40];
    Level *levels;
    int unused;
    Texture *tex;
    void Budget(int);
};
void TextureBank::Budget(int bytes)
{
    int a, b;
    Level *c;
    int d, e;
    Level *f;
    int g, h, i;
    for (d = 0; count > d; d++)
    {
        tex[d].selected = tex[d].count - 1;
        a = tex[d].selected;
        c = &levels[tex[d].items[a + 0]];
        b = a * 2;
        h = c->h * c->w >> b;
        bytes -= h - 0;
        bytes -= 1024;
    }
    for (d = 1; d < 3; d++)
        for (e = 0; count > e; e++)
        {
            g = order[e].id;
            a = tex[g].selected;
            f = &levels[tex[g].items[a]];
            if (a)
            {
                a--;
                c = &levels[tex[g].items[a]];
                if (square)
                {
                    i = c->h > c->w ? c->h : c->w;
                    h = i * i;
                    i = f->h > f->w ? f->h : f->w;
                    h -= i * i - 0;
                }
                else
                {
                    h = c->h * c->w;
                    h -= f->h * f->w - 0;
                }
                if (h < bytes)
                {
                    tex[g].selected = a;
                    bytes -= h - 0;
                }
            }
        }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x442510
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
struct TextFace
{
    char pad[19];
    short height;
    int Width(char *);
};
struct Names
{
    void Get(int, char *, int);
};
extern "C" Names *labelNames;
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
    int unused2;
    TextFace *face;
    char tail[0x6c];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Draw(int, int, Canvas *, Rect);
};

struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
extern "C"
{
    extern short digitPos[];
    int boxMagnitude(int);
}
struct DigitPanel
{
    int pad;
    Canvas *image;
    char gap[24];
    int choice, unused, x, y;
    void Draw();
};
void DigitPanel::Draw()
{
    int a;
    Rect b;
    short *c;
    Canvas *d;
    int e, f;
    Shade g;
    int h, i, j, k, l, m;
    Field();
    Field();
    b.Set(0, 0, image->width - 1, image->height / 10 - 1);
    a = boxMagnitude(b.b - b.t) + 1;
    Field();
    d = graphicsWinMan->BeginPaint(0);
    h = d->Color(&g, 252, 0, 252)->value;
    d->ink = h;
    Field();
    m = d->blend;
    d->blend = 1;
    d->Mode(d->pen, -1);
    Field();
    c = digitPos;
    for (f = 0; f < 5; f++)
    {
        e = *c;
        c++;
        if (choice != f)
            d->Draw(x + e, y + *c, image, b);
        Field();
        i = b.t + a;
        b.t = i;
        Field();
        Field();
        j = b.b + a;
        b.b = j;
        Field();
        if (choice == f)
            d->Draw(x + e, y + *c, image, b);
        Field();
        k = b.t + a;
        b.t = k;
        Field();
        Field();
        l = b.b + a;
        b.b = l;
        Field();
        c++;
    }
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x474f2a
inline void Field()
{
    return;
}
struct Area
{
    int l, t, r, b;
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
};
struct KeyDialog;
struct KeyCursor
{
    void Position(int *, int *);
    void Move(int, int);
};
struct KeyHost
{
    int pad[2];
    KeyDialog *focus;
    char gap[200];
    KeyCursor *cursor;
    void Capture(KeyDialog *, int);
};
extern "C"
{
    extern KeyHost *keyHost;
    int boxMagnitude(int);
    int KeyTest(int);
}
struct KeyDialog
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Activate(KeyDialog *, int);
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
    virtual void Refresh();
    char pad[16];
    Area box;
    char gap[12];
    KeyDialog *parent;
    char more[0x51c - 52];
    KeyDialog *child;
    KeyDialog *Control(int);
    void Base(int);
    void Finish(int);
    void Done(int);
    void Press(int);
};
void KeyDialog::Press(int key)
{
    int a, b;
    Area c;
    KeyDialog *d, *e, *f;
    keyHost->Capture(0, 0);
    switch (key)
    {
    case 32:
        keyHost->cursor->Position(&a, &b);
        f = child;
        c = f->box;
        Field();
        if (c.Hit(a, b))
            Activate(child, 100);
        break;
    case 13:
        Activate(Control(2211), 100);
        break;
    case 9:
        child->Refresh();
        Base(key);
        Field();
        child = keyHost->focus;
        Field();
        if (child->parent == this)
        {
            Field();
            Field();
            d = child;
            Field();
            Field();
            Field();
            Field();
            e = child;
            Field();
            Field();
            keyHost->cursor->Move(child->box.l + (boxMagnitude(e->box.r - e->box.l) + 1) / 2,
                                  child->box.t + (boxMagnitude(d->box.b - d->box.t) + 1) / 2);
        }
        break;
    case 27:
        Done(0);
        break;
    default:
        if (KeyTest(key))
            Base(key);
        break;
    }
    Finish(key);
    keyHost->Capture(this, 1);
    Refresh();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4896f4
inline void Field()
{
    return;
}
struct Area
{
    int l, t, r, b;
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
};
struct LetterDialog;
struct KeyCursor
{
    void Position(int *, int *);
    void Move(int, int);
};
struct KeyHost
{
    int pad[2];
    LetterDialog *focus;
    char gap[200];
    KeyCursor *cursor;
    void Capture(LetterDialog *, int);
};
extern "C"
{
    extern KeyHost *keyHost;
    int boxMagnitude(int);
    int LetterTest(int);
}
struct LetterDialog
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Activate(LetterDialog *, int);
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
    virtual void Refresh();
    char pad[16];
    Area box;
    char gap[12];
    LetterDialog *parent;
    char more[0x4e3 - 52];
    LetterDialog *child;
    LetterDialog *Control(int);
    void Base(int);
    void Finish(int);
    void Done(int);
    void Press(int);
};
void LetterDialog::Press(int key)
{
    int a, b;
    Area c;
    LetterDialog *d, *e, *f;
    keyHost->Capture(0, 0);
    switch (key)
    {
    case 32:
        keyHost->cursor->Position(&a, &b);
        f = child;
        c = f->box;
        Field();
        if (c.Hit(a, b))
            Activate(child, 100);
        break;
    case 13:
        Activate(Control(2227), 100);
        break;
    case 9:
        child->Refresh();
        Base(key);
        Field();
        child = keyHost->focus;
        Field();
        if (child->parent == this)
        {
            Field();
            Field();
            d = child;
            Field();
            Field();
            Field();
            Field();
            e = child;
            Field();
            Field();
            keyHost->cursor->Move(child->box.l + (boxMagnitude(e->box.r - e->box.l) + 1) / 2,
                                  child->box.t + (boxMagnitude(d->box.b - d->box.t) + 1) / 2);
        }
        break;
    case 27:
        Done(0);
        break;
    default:
        if (LetterTest(key))
            Base(key);
        break;
    }
    Finish(key);
    keyHost->Capture(this, 1);
    Refresh();
    return;
}
#endif
