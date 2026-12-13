#pragma pack(1)
#if RETAIL_ROUTINE == 0x418533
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
struct Ink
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
    virtual void Set(Shade *, Ink);
    char prefix[4];
    int width, height;
    char pad[0x3c];
    int x, y, u;
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char more[8];
    int font;
    char tail[0x68];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(char *, int);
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
struct ScoreBox
{
    char pad[20];
    int x, y;
};
struct ScoreText
{
    char s[15];
};
struct ScorePanel
{
    char pad[0x123f];
    ScoreText text, old;
    char gap[0x1270 - 0x125d];
    int font;
    Canvas *image;
    int unused;
    ScoreBox *box;
    int left, offset, step, count;
    void Paint();
};
void ScorePanel::Paint()
{
    struct
    {
        char r, g, b, pad;
    } a;
    int b;
    char c[4];
    Canvas *d;
    int e, f;
    Rect g;
    int h;
    Shade i, j;
    Point k;
    struct
    {
        int font, color, save;
    } l;
    Point m;
    struct
    {
        int x, y, px, py;
    } n;
    int o;
    d = graphicsWinMan->BeginPaint(0);
    h = d->ink;
    Field();
    b = h;
    l.color = d->Color(&i, 0, 0, 0)->value;
    d->ink = l.color;
    Field();
    o = d->blend;
    d->blend = 1;
    d->Mode(d->pen, -1);
    Field();
    l.font = font;
    d->font = l.font;
    Field();
    a.b = 255;
    a.g = 255;
    a.r = 255;
    c[1] = 0;
    e = left;
    for (f = 0; count > f; f++)
    {
        if (old.s[f] != text.s[f])
        {
            g.Set(e, 0, e + 20, 30);
            Field();
            Field();
            Field();
            Field();
            d->Draw(box->x + e, box->y, image, g);
            if (text.s[f] != 32)
            {
                c[0] = text.s[f];
                d->Set(&j, *(Ink *)&a);
                Field();
                Field();
                Field();
                Field();
                n.y = box->y + offset;
                n.x = box->x + e;
                n.py = d->y;
                n.px = d->x;
                m.x = n.px;
                m.y = n.py;
                Field();
                d->x = n.x;
                d->y = n.y;
                k = m;
                Field();
                d->Text(c, 0);
            }
        }
        e += step;
    }
    old = text;
    l.save = b;
    d->ink = l.save;
    Field();
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x447ab4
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
            if (vl < vr - 0)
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
struct SidePanel
{
    char pad[20];
    int x, y, r, b;
    void Paint();
};
void SidePanel::Paint()
{
    Rect a;
    Canvas *c;
    Rect d, e;
    int f;
    Rect g;
    Shade h;
    int i;
    Field();
    Field();
    if (graphicsWinMan->screen->width == 640)
        return;
    Field();
    Field();
    f = graphicsWinMan->screen->width - 1;
    Field();
    Field();
    e.Set(0, 0, f, y - 1);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    d.Set(0, y, x - 1, b);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    g.Set(r + 1, y, f, b);
    Field();
    Field();
    Field();
    Field();
    a.Set(0, b + 1, f, graphicsWinMan->screen->height - 1);
    c = graphicsWinMan->BeginPaint(0);
    c->Color(&h, 0, 0, 0);
    i = c->fill;
    c->fill = 1;
    Field();
    c->Mode(0, -1);
    c->Clip(e);
    c->Clip(d);
    c->Clip(g);
    c->Clip(a);
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x491e05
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
    void *font;
    char tail[0x68];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(char *, int);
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
struct MeterFont
{
    int Width(char *);
};
struct MeterData
{
    char pad[16];
    int score, gap, level;
};
extern "C"
{
    extern char meterFmt[];
    int sprintf(char *, char *, ...);
}
struct MeterPanel
{
    char pad[20];
    int x, y;
    char gap[0x105 - 28];
    Canvas *back;
    char more[36];
    MeterFont *face;
    char tail[0x1d5 - 0x131];
    int lastScore, lastLevel, right, start, left;
    char mid[17], hidden;
    char extra[0x333 - 0x1fb];
    MeterData *data;
    void Score(int);
    void Level(int);
};
struct FontData
{
    char pad[9], line;
};
struct GridFace
{
    FontData *data;
};
extern "C" Rect letterBounds;
struct LetterGrid
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    Canvas *image;
    char more[0x19a - 0x105];
    GridFace *face;
    char tail[0x549 - 0x19e], text[105];
    void Paint(int);
};
void LetterGrid::Paint(int update)
{
    struct
    {
        int row, col, y, x;
        char str[4];
        char *src;
    } a;
    Point b;
    Canvas *c;
    Point d;
    Shade e, f;
    Rect g;
    struct
    {
        int ink;
        Canvas *r, *s;
        GridFace *font;
    } h;
    Point i, j;
    Canvas *k;
    Rect l;
    Point m;
    int n;
    b.x = 311;
    b.y = 162;
    Field();
    a.src = text;
    Field();
    a.y = 195 - face->data->line;
    for (a.col = 0; a.col < 5; a.col++)
    {
        a.x = 330;
        for (a.row = 0; a.row < 21; a.row++)
        {
            h.font = face;
            h.s = image;
            h.s->font = h.font;
            Field();
            k = image;
            j.y = k->y;
            j.x = k->x;
            i.x = j.x;
            i.y = j.y;
            Field();
            k->x = a.x;
            k->y = a.y;
            d = i;
            Field();
            a.str[0] = *a.src;
            a.src++;
            a.str[1] = 0;
            image->Color(&e, 8, 8, 8);
            image->Text(a.str, 0);
            h.r = image;
            h.r->font = 0;
            Field();
            a.x += 15;
        }
        a.y += 36;
    }
    if (update)
    {
        c = graphicsWinMan->BeginPaint(0);
        h.ink = c->Color(&f, 252, 0, 252)->value;
        c->ink = h.ink;
        Field();
        n = c->blend;
        c->blend = 1;
        c->Mode(c->pen, -1);
        Field();
        Field();
        Field();
        Field();
        Field();
        m = b;
        l.b = m.y - 0 - 0 + letterBounds.b;
        l.r = letterBounds.r - 0 - 0 + m.x;
        l.t = letterBounds.t - 0 - 0 + m.y;
        l.l = letterBounds.l - 0 - 0 + m.x;
        g.Set(l.l, l.t, l.r, l.b);
        Field();
        c->Draw(x + b.x, y + b.y, image, g);
        graphicsWinMan->EndPaint();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x454914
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
struct TabChild
{
    char pad[20];
    int x, y;
};
struct TabSlot
{
    Canvas *image;
    int count;
};
struct TabPanel
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    Canvas *back;
    char more[52];
    TabSlot tabs[12];
    TabChild *Child(int);
    void Draw(int, int);
};
void TabPanel::Draw(int index, int state)
{
    TabChild *a;
    Canvas *b;
    Canvas *c;
    int d;
    Rect e;
    Point f, g;
    Rect h, i;
    Point j;
    Rect k;
    Point l;
    Rect m;
    Point n;
    int o;
    if (index < 0)
        return;
    b = graphicsWinMan->BeginPaint(0);
    a = Child(index + 2700);
    c = tabs[index].image;
    Field();
    d = c->height / 2;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    j.y = a->y - y;
    j.x = a->x - x;
    g.x = j.x;
    g.y = j.y;
    Field();
    f.x = 0;
    f.y = (d - 0) * state;
    Field();
    Field();
    o = c->width - 1;
    if (1)
    {
        if (0 < o)
        {
            e.l = 0;
            e.r = o;
        }
        else
        {
            e.l = o;
            e.r = 0;
        }
        if (0 < d - 1)
        {
            e.t = 0;
            e.b = d - 1;
        }
        else
        {
            e.t = d - 1;
            e.b = 0;
        }
    }
    else
    {
        e.l = 0;
        e.r = o;
        e.t = 0;
        e.b = d - 1;
    }
    Field();
    l = f;
    k.b = e.b + l.y;
    k.r = e.r + l.x;
    k.t = e.t + l.y;
    k.l = e.l - 0 - 0 + l.x;
    h.Set(k.l, k.t, k.r, k.b);
    Field();
    back->Draw(g.x, g.y, c, h);
    Field();
    Field();
    Field();
    Field();
    n = g;
    m.b = n.y + e.b;
    m.r = e.r + n.x;
    m.t = e.t + n.y;
    m.l = e.l - 0 - 0 + n.x;
    i.Set(m.l, m.t, m.r, m.b);
    Field();
    b->Draw(x + g.x, y + g.y, back, i);
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41e7fb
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
    virtual void Release(int);
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[16];
    Rect box;
    char more[40];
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
extern "C" int bandTint;
struct SplashItem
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
    virtual void Show(int);
};
struct SplashScene
{
    char pad[180];
    SplashItem *a, *b, *c, *d;
};
extern "C"
{
    extern SplashScene *splashScene;
    extern char splashNames[][13], splashPath[];
    Canvas *LoadSplash(char *, char *);
    char *strcpy(char *, const char *);
}
struct SplashPanel
{
    char pad[132];
    Canvas *image;
    void Show(int);
};
void SplashPanel::Show(int index)
{
    char a[80];
    Rect b;
    int c;
    Canvas *d;
    int e;
    Rect f;
    Canvas *g, *h;
    int i;
    Canvas *j;
    int k;
    if (index >= 5)
        index = 0;
    strcpy(a, splashNames[index]);
    image = LoadSplash(splashPath, a);
    if (image)
    {
        b.Set(0, 0, 800, 600);
        Field();
        Field();
        if (graphicsWinMan->screen->width == 640)
        {
            b.r = 640;
            Field();
            b.b = 480;
            Field();
        }
        Field();
        Field();
        Field();
        c = (graphicsWinMan->screen->width - image->width) / 2;
        Field();
        Field();
        Field();
        e = (graphicsWinMan->screen->height - image->height) / 2;
        d = graphicsWinMan->BeginPaint(0);
        i = bandTint;
        d->tint = i;
        Field();
        k = d->fill;
        d->fill = 1;
        Field();
        d->Clip(b);
        j = image;
        f = j->box;
        Field();
        d->Draw(c, e, image, f);
        graphicsWinMan->EndPaint();
        splashScene->a->Show(0);
        splashScene->d->Show(0);
        splashScene->b->Show(0);
        splashScene->c->Show(0);
        h = image;
        g = h;
        if (g)
        {
            g->Release(1);
            Field();
        }
        image = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48d55b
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
            if (vl < vr + 0)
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
    void *font;
    char tail[0x68];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(char *, int);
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
struct MeterFont
{
    int Width(char *);
};
struct MeterData
{
    char pad[16];
    int score, gap, level;
};
extern "C"
{
    extern char meterFmt[];
    int sprintf(char *, char *, ...);
}
struct MeterPanel
{
    char pad[20];
    int x, y;
    char gap[0x105 - 28];
    Canvas *back;
    char more[36];
    MeterFont *face;
    char tail[0x1d5 - 0x131];
    int lastScore, lastLevel, right, start, left;
    char mid[17], hidden;
    char extra[0x333 - 0x1fb];
    MeterData *data;
    void Score(int);
    void Level(int);
};
void MeterPanel::Level(int update)
{
    int a;
    Canvas *b;
    int c, d;
    Rect e, f;
    Shade g, h;
    int i;
    Canvas *j;
    int k;
    Canvas *l;
    int m;
    Canvas *n;
    if (hidden)
        return;
    d = data->level > 0 ? data->level : 0;
    if (lastLevel == d)
        return;
    a = 640 - left;
    j = back;
    i = j->fill;
    j->fill = 1;
    Field();
    l = back;
    k = l->blend;
    l->blend = 0;
    l->Mode(l->pen, -1);
    Field();
    if (lastLevel == -1)
    {
        e.Set(left, 320, 639, 339);
        back->Color(&g, 160, 0, 0);
        back->Clip(e);
        right = 639;
    }
    c = left + (a + 0) * d / 50 - 1;
    if (right > c)
    {
        f.Set(c, 320, right, 339);
        back->Color(&h, 0, 0, 0);
        back->Clip(f);
        if (update)
        {
            b = graphicsWinMan->BeginPaint(0);
            Field();
            Field();
            Field();
            Field();
            b->Draw(x + c, y + 320, back, f);
            graphicsWinMan->EndPaint();
        }
    }
    n = back;
    m = n->blend;
    n->blend = 1;
    n->Mode(n->pen, -1);
    Field();
    lastLevel = d;
    right = c;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48d213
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
    void *font;
    char tail[0x68];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(char *, int);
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
struct MeterFont
{
    int Width(char *);
};
struct MeterData
{
    char pad[16];
    int score, gap, level;
};
extern "C"
{
    extern char meterFmt[];
    int sprintf(char *, char *, ...);
}
struct MeterPanel
{
    char pad[20];
    int x, y;
    char gap[0x105 - 28];
    Canvas *back;
    char more[36];
    MeterFont *face;
    char tail[0x1d5 - 0x131];
    int lastScore, lastLevel, right, start, left;
    char mid[17], hidden;
    char extra[0x333 - 0x1fb];
    MeterData *data;
    void Score(int);
    void Level(int);
};
void MeterPanel::Score(int update)
{
    Rect a;
    char b[12];
    int c;
    Canvas *d;
    Shade e;
    Point f;
    Shade g;
    struct
    {
        Canvas *k;
        int old;
        Canvas *j;
        MeterFont *face;
    } h;
    Point i, j;
    Canvas *k;
    struct
    {
        Canvas *b;
        int old2;
        Canvas *a;
        int old1;
    } l;
    a.Set(start, 350, start + 30, 370);
    if (hidden)
        return;
    if (data->score == lastScore)
        return;
    h.k = back;
    h.old = h.k->fill;
    h.k->fill = 1;
    Field();
    l.a = back;
    l.old1 = l.a->blend;
    l.a->blend = 0;
    l.a->Mode(l.a->pen, -1);
    Field();
    back->Color(&e, 0, 0, 0);
    back->Clip(a);
    l.b = back;
    l.old2 = l.b->blend;
    l.b->blend = 1;
    l.b->Mode(l.b->pen, -1);
    Field();
    sprintf(b, meterFmt, data->score);
    Field();
    c = a.r - face->Width(b) + 1;
    k = back;
    j.y = k->y;
    j.x = k->x;
    i.x = j.x;
    i.y = j.y;
    Field();
    k->x = c;
    k->y = 350;
    f = i;
    Field();
    h.face = face;
    h.j = back;
    h.j->font = h.face;
    Field();
    back->Color(&g, 160, 0, 0);
    back->Text(b, 0);
    if (update)
    {
        d = graphicsWinMan->BeginPaint(0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        d->Draw(x + a.l, y + a.t, back, a);
        graphicsWinMan->EndPaint();
    }
    lastScore = data->score;
    return;
}
#endif
