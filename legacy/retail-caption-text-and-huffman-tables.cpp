#pragma pack(1)
#if RETAIL_ROUTINE == 0x4954a6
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
    char pad[0x3c];
    int x, y, u;
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char more[8];
    int font;
    char pad2[36];
    int color;
    char tail[64];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(char *, int);
};

struct WinMan
{
    char pad[28];
    Canvas *screen;
    void Lock();
    void Unlock();
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct Point
{
    int x, y;
};
struct AppConfig
{
    char pad[281];
    int text;
};
struct ParagraphPalette
{
    Shade *Find(Shade *, int);
};
extern "C"
{
    extern ParagraphPalette *paragraphPalette;
    extern AppConfig *paragraphConfig;
    extern int labelFont, bandTint;
    int boxMagnitude(int);
    char *Wrap(char *, int, int, char *, int *, int, int);
}
struct Paragraph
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
    virtual char *Get();
    char pad[12];
    Canvas *image;
    int x, y, r;
    char more[0x10b - 32];
    int tint;
    char tail[24];
    char flags;
    int Enabled()
    {
        return paragraphConfig->text;
    }
    void Border(Canvas *);
    void Surface(int, Canvas *);
};
struct Point2
{
    int x, y;
};
void Paragraph::Surface(int mode, Canvas *b)
{
    char *a;
    int c, d;
    char e[128];
    int f;
    Point2 g;
    Shade h;
    Point2 i;
    struct
    {
        int l, k, j;
    } j;
    Point2 k, l, m, n;
    a = Get();
    if (!a)
        return;
    if (*a && Enabled())
    {
        c = x;
        Field();
        d = y;
        Field();
        Field();
        if (graphicsWinMan->screen == b)
            graphicsWinMan->Lock();
        if (image && !(flags & 4))
        {
            Field();
            Field();
            b->Blit(x, y, image);
        }
        Border(b);
        j.j = labelFont;
        b->font = j.j;
        Field();
        while (*a)
        {
            Field();
            Field();
            a = Wrap(a, boxMagnitude(r - x) - 15, 3, e, &f, labelFont, 1);
            j.k = bandTint;
            b->color = j.k;
            Field();
            l.y = b->y;
            l.x = b->x;
            k.x = l.x;
            k.y = l.y;
            Field();
            b->x = c + 9;
            b->y = d + 7;
            g = k;
            Field();
            b->Text(e, 0);
            j.l = paragraphPalette->Find(&h, tint)->value;
            b->color = j.l;
            Field();
            n.y = b->y;
            n.x = b->x;
            m.x = n.x;
            m.y = n.y;
            Field();
            b->x = c + 8;
            b->y = d + 6;
            i = m;
            Field();
            b->Text(e, 0);
            d += 20;
        }
        Field();
        if (graphicsWinMan->screen == b)
            graphicsWinMan->Unlock();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e9412
extern "C" void *memset(void *, int, unsigned);
struct HuffTable
{
    char lengths[17], values[256];
    int min[17], max[18], offset[17], look[256];
    char fast[256];
};
struct HuffReader
{
    void Build(HuffTable *);
};
void HuffReader::Build(HuffTable *t)
{
    int a, b[257], c, d;
    char e[260];
    int f, g, h, i;
    a = 0;
    for (h = 1; h <= 16; h++)
        for (d = 1; t->lengths[h] >= d; d++)
        {
            e[a] = h;
            a++;
        }
    e[a] = 0;
    i = 0;
    g = e[0];
    a = 0;
    while (e[a])
    {
        while (e[a] == g)
        {
            b[a] = i;
            a++;
            i++;
        }
        i <<= 1;
        g++;
    }
    a = 0;
    for (h = 1; h <= 16; h++)
        if (t->lengths[h])
        {
            t->offset[h] = a;
            t->min[h] = b[a];
            a += t->lengths[h];
            t->max[h] = b[a - 1];
        }
        else
            t->max[h] = -1;
    t->max[17] = 0xfffff;
    memset(t->look, 0, 1024);
    a = 0;
    for (h = 1; h <= 8; h++)
        for (d = 1; t->lengths[h] >= d; d++, a++)
        {
            c = b[a] << (8 - h);
            for (f = 1 << (8 - h); f > 0; f--)
            {
                t->look[c] = h;
                t->fast[c] = t->values[a];
                c++;
            }
        }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4951c5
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
    char pad[0x3c];
    int x, y, u;
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char more[8];
    int font;
    char pad2[36];
    int color;
    char tail[64];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(char *, int);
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
struct AppConfig
{
    char pad[281];
    int text;
};
struct ParagraphPalette
{
    Shade *Find(Shade *, int);
};
extern "C"
{
    extern ParagraphPalette *paragraphPalette;
    extern AppConfig *paragraphConfig;
    extern int labelFont, bandTint;
    int boxMagnitude(int);
    char *Wrap(char *, int, int, char *, int *, int, int);
}
struct Paragraph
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
    virtual char *Get();
    char pad[12];
    Canvas *image;
    int x, y, r;
    char more[0x10b - 32];
    int tint;
    char tail[24];
    char flags;
    int Enabled()
    {
        return paragraphConfig->text;
    }
    void Border(Canvas *);
    void Paint(int);
};
struct Point2
{
    int x, y;
};
void Paragraph::Paint(int mode)
{
    char *a;
    Canvas *b;
    int c, d;
    char e[200];
    int f;
    Point2 g;
    Shade h;
    Point2 i;
    struct
    {
        int l, k, j;
    } j;
    Point2 k, l, m, n;
    a = Get();
    if (!a)
        return;
    if (*a && Enabled())
    {
        c = x;
        Field();
        d = y;
        Field();
        b = graphicsWinMan->BeginPaint(0);
        if (image && !(flags & 4))
        {
            Field();
            Field();
            b->Blit(x, y, image);
        }
        Border(b);
        j.j = labelFont;
        b->font = j.j;
        Field();
        while (*a)
        {
            Field();
            Field();
            a = Wrap(a, boxMagnitude(r - x) - 15, 3, e, &f, labelFont, 1);
            j.k = bandTint;
            b->color = j.k;
            Field();
            l.y = b->y;
            l.x = b->x;
            k.x = l.x;
            k.y = l.y;
            Field();
            b->x = c + 9;
            b->y = d + 7;
            g = k;
            Field();
            b->Text(e, 0);
            j.l = paragraphPalette->Find(&h, tint)->value;
            b->color = j.l;
            Field();
            n.y = b->y;
            n.x = b->x;
            m.x = n.x;
            m.y = n.y;
            Field();
            b->x = c + 8;
            b->y = d + 6;
            i = m;
            Field();
            b->Text(e, 0);
            d += 20;
        }
        graphicsWinMan->EndPaint();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4957ae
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
struct RGB
{
    char r, g, b;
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
    virtual void Set(Shade *, RGB);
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
struct BorderPanel
{
    char pad[20];
    Rect box;
    char gap[44];
    RGB face, edge;
    char more[0x127 - 86];
    char flags;
    void Border(Canvas *);
};
void BorderPanel::Border(Canvas *p)
{
    int a, b;
    Shade c;
    Rect d;
    Shade e;
    Rect f, g;
    int h, i, j;
    Rect k, l;
    int m, n, o;
    if (!flags)
        return;
    a = p->blend;
    Field();
    b = p->fill;
    Field();
    if (flags & 1)
    {
        m = p->blend;
        p->blend = 0;
        p->Mode(p->pen, -1);
        Field();
        p->Set(&c, face);
        h = p->fill;
        p->fill = 1;
        Field();
        d = box;
        Field();
        p->Clip(d);
    }
    if (flags & 2)
    {
        n = p->blend;
        p->blend = 0;
        p->Mode(p->pen, -1);
        Field();
        p->Set(&e, edge);
        i = p->fill;
        p->fill = 0;
        Field();
        f = box;
        Field();
        l.b = f.b - 1;
        l.r = f.r - 1;
        l.t = f.t + 1;
        l.l = f.l + 1;
        k.Set(l.l, l.t, l.r, l.b);
        g = k;
        Field();
        p->Clip(g);
    }
    o = p->blend;
    p->blend = a;
    p->Mode(p->pen, -1);
    Field();
    j = p->fill;
    p->fill = b;
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40999f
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
extern "C" int rowY[];
struct RowClear
{
    char pad[257];
    Canvas *one, *two;
    void Clear();
};
void RowClear::Clear()
{
    int *a;
    Rect b;
    int c;
    Point d;
    Shade e;
    Rect f;
    Shade g;
    Rect h;
    struct
    {
        Canvas *l;
        int k;
        Canvas *j;
        int i;
    } i;
    Rect j;
    Point l;
    Rect m;
    Point o;
    d.x = 433;
    d.y = 0;
    Field();
    b.Set(0, 0, 132, 17);
    a = rowY;
    for (c = 0; c < 8; c++)
    {
        d.y = *a;
        a++;
        i.j = one;
        i.i = i.j->fill;
        i.j->fill = 1;
        Field();
        one->Color(&e, 0, 0, 0);
        l = d;
        j.b = l.y + b.b;
        j.r = b.r - 0 + l.x;
        j.t = b.t - 0 + l.y;
        j.l = b.l - 0 + l.x;
        f.Set(j.l, j.t, j.r, j.b);
        Field();
        one->Clip(f);
        i.l = two;
        i.k = i.l->fill;
        i.l->fill = 1;
        Field();
        two->Color(&g, 0, 0, 0);
        o = d;
        m.b = o.y + b.b;
        m.r = b.r - 0 + o.x;
        m.t = b.t - 0 + o.y;
        m.l = b.l - 0 + o.x;
        h.Set(m.l, m.t, m.r, m.b);
        Field();
        two->Clip(h);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43707c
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
struct Point
{
    int x, y;
};
struct FlashImage
{
    int pad[2], width, height;
    void Draw(int, int, FlashImage *, Rect);
};
struct FlashCursor
{
    void Hide(int);
    void Show();
};
struct FlashHost
{
    char pad[212];
    FlashCursor *cursor;
    FlashImage *Begin(int);
    void End();
};
extern "C"
{
    extern FlashHost *flashHost;
    int boxMagnitude(int);
    void FlashWait(int, int);
}
struct FlashPanel
{
    char pad[20];
    int x, y;
    char gap[0x4f0 - 28];
    FlashImage *image;
    void Flash();
};
void FlashPanel::Flash()
{
    Rect a;
    Point b;
    FlashImage *c;
    int d;
    Point e;
    Rect f;
    int g, h;
    Rect i;
    Point j;
    e.x = 125;
    e.y = 196;
    Field();
    b.x = b.y = 0;
    Field();
    a.l = a.t = a.r = a.b = 0;
    Field();
    if (!image)
        return;
    a.l = 0;
    Field();
    a.t = 0;
    Field();
    Field();
    g = image->width - 1;
    a.r = g;
    Field();
    Field();
    h = image->height / 2 - 1;
    a.b = h;
    Field();
    b.x = 0;
    b.y = boxMagnitude(a.b - a.t) + 1;
    Field();
    flashHost->cursor->Hide(1);
    for (d = 0; d < 3; d++)
    {
        c = flashHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        j = b;
        i.b = j.y + a.b;
        i.r = a.r + j.x;
        i.t = a.t + j.y;
        i.l = a.l + j.x;
        f.Set(i.l, i.t, i.r, i.b);
        Field();
        c->Draw(x + e.x, y + e.y, image, f);
        flashHost->End();
        FlashWait(300, 2);
        c = flashHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        c->Draw(x + e.x, y + e.y, image, a);
        flashHost->End();
        if (d < 2)
            FlashWait(300, 2);
    }
    flashHost->cursor->Show();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x473ee5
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
struct Point
{
    int x, y;
};
extern "C" int barOffsets[];
struct BarGroup
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    Canvas *image;
    char more[0x4e5 - 0x105];
    int row;
    void Clear(int);
};
void BarGroup::Clear(int update)
{
    Rect a, b;
    Canvas *c;
    int d;
    Point e;
    Shade f;
    Rect g;
    int h, i, j;
    Canvas *k;
    int l;
    Rect m;
    Point n;
    l = row * 91 + 350;
    e.x = 0;
    e.y = l;
    Field();
    a.Set(0, 0, 44, 2);
    b.Set(0, row * 91 + 350, 0, row * 91 + 352);
    k = image;
    j = k->fill;
    k->fill = 1;
    Field();
    for (d = 0; d < 5; d++)
    {
        image->Color(&f, 220, 220, 220);
        e.x = barOffsets[d];
        n = e;
        m.b = n.y + a.b;
        m.r = a.r + n.x;
        m.t = n.y - 0 + a.t;
        m.l = a.l + n.x;
        g.Set(m.l, m.t, m.r, m.b);
        Field();
        image->Clip(g);
    }
    if (update)
    {
        h = barOffsets[0];
        b.l = h;
        Field();
        i = barOffsets[4] + 44;
        b.r = i;
        Field();
        c = graphicsWinMan->BeginPaint(0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c->Draw(x + b.l, y + b.t, image, b);
        graphicsWinMan->EndPaint();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x453e62
struct Rect
{
    int l, t, r, b;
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
    void Clip(Rect);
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
struct BlinkItem
{
    int State(int);
};
struct BlinkPanel
{
    char pad[20];
    int x, y;
    char gap[0x196 - 28];
    TextFace *face;
    char more[0xc9f - 0x19a];
    char flags;
    int left, top, r, b, lit, unused, offset;
    char tail[0xce2 - 0xcbc], suffix[3];
    BlinkItem *item;
    int timer;
    char done;
    void Base(int);
    void Update();
    void Tick(int);
};
void BlinkPanel::Tick(int id)
{
    Rect a;
    Canvas *c;
    Shade d, e;
    int f, g, h, i, j, k, l, m;
    a.l = a.t = a.r = a.b = 0;
    Field();
    Base(id);
    switch (id)
    {
    case 0:
        if (!(flags & 2))
            break;
        Field();
        Field();
        Field();
        j = x - 0 - 0 - 0 + r - 0 - 0 + offset - 0 + 5;
        a.l = j;
        Field();
        if (*suffix)
        {
            Field();
            h = a.l - face->Width(suffix);
            a.l = h;
            Field();
        }
        Field();
        Field();
        Field();
        i = y + b;
        a.t = i;
        Field();
        Field();
        f = a.l + 7;
        a.r = f;
        Field();
        Field();
        g = a.t;
        a.b = g;
        Field();
        lit ^= 1;
        c = graphicsWinMan->BeginPaint(0);
        k = c->fill;
        c->fill = 1;
        Field();
        l = c->blend;
        c->blend = 0;
        c->Mode(c->pen, -1);
        Field();
        if (lit)
            c->Color(&d, 255, 255, 255);
        else
            c->Color(&e, 0, 0, 0);
        c->Clip(a);
        graphicsWinMan->EndPaint();
        m = c->blend;
        c->blend = 1;
        c->Mode(c->pen, -1);
        Field();
        break;
    case 101:
        if (timer > 0)
        {
            timer--;
            if (!timer)
                Update();
        }
        break;
    case 1:
        if (item && !item->State(0))
            done = 1;
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47482c
struct GlyphFont
{
    unsigned Width(unsigned, int);
};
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
    char pad[0x3c];
    int x, y, u;
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char more[8];
    GlyphFont *font;
    char tail[0x68];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Draw(int, int, Canvas *, Rect);
    void Text(char *, int);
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
extern "C" int boxMagnitude(int);
struct GlyphItem
{
    int pad[2];
    Rect box;
    int unused, id;
};
struct GlyphPanel
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    Canvas *image;
    char more[0x4db - 0x105];
    char letters[6];
    GlyphFont *font;
    void Draw(GlyphItem *);
};
void GlyphPanel::Draw(GlyphItem *p)
{
    union {
        char s[4];
        unsigned value;
    } a;
    Canvas *b;
    int c;
    Point d;
    Shade e, f;
    Point g;
    Rect h;
    struct
    {
        Point k;
        GlyphFont *j;
        int i;
    } i;
    Point j, k, l;
    Rect m;
    Point n;
    int o;
    Field();
    Field();
    Field();
    Field();
    i.k.y = y;
    i.k.x = x;
    d.x = i.k.x;
    d.y = i.k.y;
    Field();
    c = p->id - 2200;
    a.s[0] = letters[c];
    a.s[1] = 0;
    b = graphicsWinMan->BeginPaint(0);
    o = b->blend;
    b->blend = 1;
    b->Mode(b->pen, -1);
    Field();
    i.i = b->Color(&e, 252, 0, 252)->value;
    b->ink = i.i;
    Field();
    b->Color(&f, 240, 240, 240);
    i.j = font;
    b->font = i.j;
    Field();
    Field();
    Field();
    Field();
    Field();
    l.y = p->box.t + 15;
    l.x = p->box.l + (boxMagnitude(p->box.r - p->box.l) + 1 - b->font->Width(a.value, 0)) / 2;
    k.y = b->y;
    k.x = b->x;
    j.x = k.x;
    j.y = k.y;
    Field();
    b->x = l.x;
    b->y = l.y;
    g = j;
    Field();
    Field();
    Field();
    n = d;
    m.b = p->box.b - n.y;
    m.r = p->box.r - n.x;
    m.t = p->box.t - n.y;
    m.l = p->box.l - n.x;
    h.Set(m.l, m.t, m.r, m.b);
    Field();
    b->Draw(p->box.l, p->box.t, image, h);
    b->Text(a.s, 0);
    graphicsWinMan->EndPaint();
    return;
}
#endif
