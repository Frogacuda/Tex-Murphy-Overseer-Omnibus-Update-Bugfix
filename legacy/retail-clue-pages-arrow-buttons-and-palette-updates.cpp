#pragma pack(1)
#if RETAIL_ROUTINE == 0x41aa93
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
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
struct TrioSheet
{
    int pad[2], w, h;
};
struct TrioArt
{
    TrioSheet *img;
    int id;
};
struct TrioPart
{
    TrioSheet *img;
    int x, y;
    Rect box;
    int pad, u, v, cols, rows;
    TrioSheet *alt;
    int frame, dx, dy, w, h;
    Rect second;
};
struct TrioDigit
{
    TrioSheet *img;
    int x, y, id;
    Rect box;
};
struct TrioSound
{
    void Start(int);
    void Stop();
};
struct TrioDesk
{
    int pad[53];
    TrioSound *sound;
};
extern "C"
{
    extern TrioDesk *trioDesk;
    extern int trioCoords[], trioNumbers[];
}
struct TrioPanel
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
    virtual void Display();
    char pad[253];
    void *port;
    char gap[52];
    TrioArt art[8];
    char rest[208];
    char flags;
    char fill[657];
    TrioPart parts[3];
    TrioDigit digits[3];
    int unused[2];
    Rect bounds;
    void Reset();
    void Draw(void *, TrioPart *);
    void Cue(int, int, int);
    void Init();
};
void TrioPanel::Init()
{
    TrioPart *a;
    int *b;
    TrioDigit *c;
    int d, e, f;
    Rect g, h, i;
    int j, k, l, m, n, o;
    Reset();
    a = parts;
    b = trioCoords;
    for (f = 0; f < 3; f++)
    {
        a->img = art[f].img;
        a->x = *b++;
        a->y = *b++;
        a->u = *b++;
        a->v = *b++;
        a->cols = *b++;
        a->rows = *b++;
        Field();
        e = a->img->h / a->rows;
        Field();
        d = a->img->w / a->cols;
        g.Set(0, 0, d - 1, e - 1);
        a->box = g;
        switch (f)
        {
        case 0:
            a->alt = art[6].img;
            break;
        case 2:
            a->alt = art[7].img;
            break;
        default:
            a->alt = 0;
            break;
        }
        a->frame = *b++;
        a->dx = *b++;
        a->dy = *b++;
        a->w = *b++;
        a->h = *b++;
        if (a->alt)
        {
            Field();
            e = a->alt->h / a->h;
            Field();
            d = a->alt->w / a->w;
            h.Set(0, 0, d - 1, e - 1);
            a->second = h;
        }
        a++;
    }
    j = parts[0].x;
    bounds.l = j;
    Field();
    k = parts[1].y;
    bounds.t = k;
    Field();
    Field();
    l = parts[2].box.r + parts[2].x;
    bounds.r = l;
    Field();
    Field();
    m = parts[2].box.b + parts[2].y;
    bounds.b = m;
    Field();
    Draw(port, &parts[0]);
    Draw(port, &parts[2]);
    Draw(port, &parts[1]);
    c = digits;
    b = trioNumbers;
    for (f = 0; f < 3; f++)
    {
        c->img = art[f + 3].img;
        c->x = *b++;
        c->y = *b++;
        Field();
        Field();
        n = c->img->h - 1;
        o = c->img->w / 7 - 1;
        i.Set(0, 0, o, n);
        c->box = i;
        c++;
    }
    if (!(flags & 1))
    {
        trioDesk->sound->Start(1);
        Display();
        Cue(96, 16, 1);
        flags |= 1;
        trioDesk->sound->Stop();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4d9d07
inline void Field()
{
    return;
}
struct Rect
{
    Rect Inset()
    {
        Rect a;
        int b = this->b - 1, c = r - 1, d = t + 1, e = l + 1;
        a.Set(e, d, c, b);
        return a;
    }
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
struct ArrowRGB
{
    char r, g, b;
};
struct ArrowXY
{
    int x, y;
};
struct ArrowPort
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
    struct ArrowColor
    {
        int v;
        ArrowColor();
    };
    virtual ArrowColor Color(ArrowRGB);
    int pad[18], x, y, unused, solid, more[13], ink;
    void Mode(int, int);
    void Fill(Rect);
    void Line(int, int);
    struct ColorRef
    {
        int v;
        ColorRef();
    };
    ColorRef Dot(int, int);
    void Ink(int i)
    {
        ink = i;
        return;
    }
    void Solid()
    {
        int old = solid;
        solid = 1;
        return;
    }
    ArrowXY Move(int u, int v)
    {
        ArrowXY a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
};
extern "C"
{
    int boxMagnitude(int);
    extern int arrowInk;
}
struct ArrowButton
{
    int pad[11], flags;
    char gap[32];
    ArrowRGB face;
    char extra[24];
    ArrowRGB dim;
    char more[22];
    Rect box;
    void Up(ArrowPort *, Rect);
    void Down(ArrowPort *, Rect);
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    void Paint(ArrowPort *, int);
};
void ArrowButton::Paint(ArrowPort *p, int raised)
{
    Rect a;
    int b, c;
    if (raised)
        Up(p, box);
    else
        Down(p, box);
    p->Mode(0, -1);
    p->Color(face);
    p->Solid();
    p->Fill(box.Inset());
    Field();
    Field();
    b = box.l + (boxMagnitude(box.r - box.l) + 1) / 2 + 1;
    Field();
    Field();
    c = box.t + (boxMagnitude(box.b - box.t) + 1) / 2 + 4;
    if (!raised)
    {
        b++;
        c++;
    }
    if (Visible())
        p->Ink(arrowInk);
    else
        p->Color(dim);
    p->Move(b - 4, c);
    p->Line(b + 2, c);
    b--;
    c--;
    p->Dot(b, c);
    b--;
    c--;
    p->Move(b, c);
    p->Line(b + 2, c);
    b--;
    c--;
    p->Move(b, c);
    p->Line(b + 4, c);
    b--;
    c--;
    p->Move(b, c);
    p->Line(b + 6, c);
    b += 2;
    c--;
    a.Set(b, c - 3, b + 2, c);
    p->Solid();
    p->Fill(a);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49e9ea
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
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
            if (vt + 0 < vb)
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
struct OriginPair
{
    int x, y;
};
extern "C"
{
    extern int allowExtract;
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct ExtractImage
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual void v3();
    virtual int *Next(int *, int, int);
    virtual void v5();
    virtual void v6();
    virtual ExtractImage *Make(int, int);
    char pad[20];
    OriginPair origin;
    Rect box;
    char pad2[28];
    int x, y, unused, solid;
    int *Plot(int *, int, int, int);
    void Line(int, int);
    void Setup(Rect &i, int l, int t, int r, int b)
    {
        struct
        {
            OriginPair o;
            int x, y, w, z;
        } o;
        o.o = origin;
        o.z = o.o.y + b;
        o.w = (r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + o.o.x;
        o.y = (t - 0 - 0 - 0 - 0 - 0 - 0 - 0) + o.o.y;
        o.x = (l - 0 - 0 - 0 - 0 - 0 - 0 - 0) + o.o.x;
        i.Set(o.x, o.y, o.w, o.z);
        return;
    }
    OriginPair Start(int h, int v)
    {
        int d = v, e = h;
        OriginPair a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = e;
        y = d;
        return a;
    }
    OriginPair Move(int h, int v)
    {
        OriginPair a;
        int b = y - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0,
            c = x - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        a.x = c;
        a.y = b;
        Field();
        x = h;
        y = v;
        return a;
    }
    void Draw(int, int, int, int);
};
void ExtractImage::Draw(int l, int t, int r, int b)
{
    int a, c, d, e, f, g;
    Rect h, i;
    int j, k, m;
    e = x;
    g = y;
    if (solid)
    {
        Setup(i, l, t, r, b);
        box.Intersect(&h, i);
        if (h.Valid())
        {
            Field();
            Field();
            a = *Pixel(&j, h.l, h.t);
            c = boxMagnitude(h.r - h.l) + 1;
            Field();
            d = boxMagnitude(h.b - h.t) + 1;
            Field();
            for (f = 0; f - 0 < d; f++, a = *Next(&k, a, c))
                a = *Plot(&m, a, a, c);
        }
    }
    else
    {
        Field();
        Field();
        Start(l, t);
        Field();
        Field();
        Line(r, t);
        Field();
        Field();
        Line(r, b);
        Field();
        Field();
        Line(l, b);
        Field();
        Field();
        Line(l, t);
        Move(e, g);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a1efe
struct BlitXY
{
    int x, y;
};
extern "C" int allowExtract;
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    void Shift(BlitXY a, int x, int y, int r, int b)
    {
        struct
        {
            BlitXY p;
            int x, y, r, b;
        } s;
        s.p = a;
        s.b = s.p.y + b;
        s.r = (r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        s.y = (y - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.y;
        s.x = (x - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        Set(s.x, s.y, s.r, s.b);
        return;
    }
    int Invalid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 1;
        return 0;
    }
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vt)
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
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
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
extern "C"
{
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct BlitPort
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual int *Skip(int *, int, int);
    virtual int *Next(int *, int, int);
    int unused, w, h, bits, pitch;
    BlitXY origin;
    Rect box;
    char pad[20];
    int pixels;
    char gap[80];
    BlitPort *source;
    int tmp[2], sx, unused1, dx, sy, unused2, dy;
    char more[32];
    int fraction, whole, pad3[2], read;
    void Source(BlitPort *);
    int *Plot(int *, int, int, int);
    void Scale(int u, int v)
    {
        sx = u;
        sy = v;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Restore(int u, int v)
    {
        int a = v, b = u;
        sx = b - 0 - 0 - 0 - 0;
        sy = a - 0 - 0 - 0 - 0;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Copy(int, int, BlitPort *, Rect);
};
void BlitPort::Copy(int u, int v, BlitPort *p, Rect area)
{
    int a, b;
    Rect c;
    int d, e, f;
    BlitPort *g;
    Rect h;
    struct
    {
        int j, i;
    } i;
    Rect j;
    BlitXY k;
    Rect l, m, n;
    struct
    {
        int x, y, out, next, step, skip, dy, src, dest;
        Rect clip;
    } o;
    if (!allowExtract)
        return;
    h.l = h.t = h.r = h.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    Field();
    g = source;
    o.y = sy;
    o.x = sx;
    b = o.x;
    a = o.y;
    Field();
    Field();
    if (!pixels)
        return;
    if (this - 0 == p)
        return;
    if (!p)
        return;
    u += origin.x;
    v += origin.y;
    k = p->origin;
    Field();
    j = p->box;
    Field();
    l.Shift(k, area.l, area.t, area.r, area.b);
    h = *j.Intersect(&m, l);
    if (!h.Valid())
        return;
    Field();
    Field();
    if (h.l - 0 - 0 - 0 > area.l)
    {
        Field();
        Field();
        u += h.l - area.l;
    }
    Field();
    Field();
    if (h.t - 0 - 0 - 0 > area.t)
    {
        Field();
        Field();
        v += h.t - area.t;
    }
    Field();
    Field();
    n.Size(u, v, u + boxMagnitude(h.r - h.l), v + boxMagnitude(h.b - h.t));
    c = *box.Intersect(&o.clip, n);
    if (c.Valid())
    {
        Source(p);
        Scale(65536, 65536);
        d = boxMagnitude(c.r - c.l) + 1;
        Field();
        e = boxMagnitude(c.b - c.t) + 1;
        Field();
        Field();
        Field();
        i.j = *Pixel(&o.dest, c.l, c.t);
        Field();
        Field();
        i.i = *p->Pixel(&o.src, h.l, h.t);
        Field();
        if (c.t > v)
        {
            Field();
            Field();
            Field();
            i.i = *p->Pixel(&o.dy, h.l, (c.t - 0 - 0 - 0) + h.t - v);
        }
        Field();
        if (c.l > u)
        {
            Field();
            i.i = *p->Skip(&o.skip, i.i, c.l - u);
        }
        for (f = 0; f - 0 < e; f++, i.i = *p->Next(&o.step, i.i, d), i.j = *Next(&o.next, i.j, d))
        {
            i.j = *Plot(&o.out, i.i, i.j, d);
            i.i = read;
        }
        Source(g);
        Restore(b, a);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40f5bb
inline void Field()
{
    return;
}
struct ClueXY
{
    int x, y;
};
struct CluePort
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
    virtual void RGB(int *, int, int, int);
    int pad[18], x, y;
    void Draw(int, int, void *);
    void Text(char *, int);
};
struct ClueWidget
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
    virtual void Show();
    virtual void Hide();
};
struct ClueManager
{
    CluePort *Begin(int);
    void End();
};
struct ClueStore
{
    char *Get(int);
};
extern "C"
{
    extern ClueManager *clueManager;
    extern ClueStore *clueStore;
    extern int *cluePages[];
    extern char clueFlags[];
    void clueStyle(CluePort *);
    char *clueWrap(char *, int, int, char *, int *, void *, int);
}
struct ClueScreen
{
    int pad[5], x, y;
    char gap[233];
    void *icon, *font;
    int unused, ids[51], page, rest[11], selected, shown, row, open, count, extra, *entries;
    void Reset(int);
    char Fits(int, int, int);
    void Clear(int);
    void Reveal(int *, int *);
    ClueWidget *Get(int);
    void Next(int);
    void Show(int);
};
void ClueScreen::Show(int start)
{
    CluePort *a;
    int b, c;
    char *d;
    int e;
    char f[152];
    int g;
    ClueWidget *h, *i, *j;
    ClueXY k;
    int l;
    ClueXY m;
    struct
    {
        int x, y, o, n;
    } n;
    b = 0;
    count = 0;
    Reset(1);
    entries = cluePages[ids[page]];
    while (entries[count] != -1)
        count++;
    c = start;
    while (c < count && b < 12)
    {
        if (!Fits(c, b, 515))
            b = 12;
        else
        {
            g = entries[c - 0];
            Field();
            if (clueFlags[g] & 1)
            {
                Clear(b);
                d = clueStore->Get(g + 13000);
                a = clueManager->Begin(0);
                clueStyle(a);
                Field();
                Field();
                Field();
                Field();
                a->Draw(x + 34, y + b * 24 + 144, icon);
                do
                {
                    d = clueWrap(d, 515, 0, f, &e, font, 1);
                    Field();
                    Field();
                    Field();
                    Field();
                    n.y = y + b * 24 + 144;
                    n.x = x + 78;
                    n.n = a->y;
                    n.o = a->x;
                    m.x = n.o;
                    m.y = n.n;
                    Field();
                    a->x = n.x;
                    a->y = n.y;
                    k = m;
                    Field();
                    a->RGB(&l, 0, 255, 0);
                    a->Text(f, 0);
                    b++;
                } while (*d);
                clueManager->End();
                c++;
            }
            else
            {
                Field();
                if (clueFlags[g] & 2)
                {
                    Clear(b);
                    Reveal(&c, &b);
                    open = 1;
                    shown = 1;
                }
                else if (!open || selected == c)
                {
                    open = 1;
                    shown = 0;
                    row = b;
                    selected = c;
                    h = Get(2201 + b);
                    h->Show();
                    d = clueStore->Get(g + 13000);
                    do
                    {
                        d = clueWrap(d, 515, 0, f, &e, font, 1);
                        b++;
                    } while (*d);
                    c++;
                }
                else
                {
                    Clear(b);
                    d = clueStore->Get(g + 13000);
                    do
                    {
                        d = clueWrap(d, 515, 0, f, &e, font, 1);
                        b++;
                    } while (*d);
                    c++;
                }
            }
        }
    }
    if (b >= 12 && c < count)
    {
        i = Get(2214);
        i->Show();
        Next(c);
    }
    else
    {
        j = Get(2214);
        j->Hide();
        Next(c);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e2ba9
inline void Field()
{
    return;
}
struct LabelRect
{
    int l, t, r, b;
};
struct LabelRGB
{
    char r, g, b;
};
struct LabelXY
{
    int x, y;
};
struct LabelFace
{
    char pad[9], height;
};
struct StaticLabelFace
{
    LabelFace *face;
    unsigned Width(char *);
};
struct LabelPort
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
    struct Ink
    {
        int v;
        Ink();
    };
    virtual Ink Color(LabelRGB);
    int pad[18], x, y, skip[2];
    short unused;
    unsigned short lo : 3, blend : 1, kind : 4, high : 8;
    int gap[2];
    StaticLabelFace *font;
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    LabelXY Move(int u, int v)
    {
        LabelXY a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    void Mode(int, int);
    void Draw(int, int, void *);
    void Text(char *, int);
};
struct LabelView;
struct LabelEvent
{
    LabelView *view;
    int reserved;
    LabelRect rect;
    int code, id, pad, flags, last;
};
struct LabelOps;
struct LabelOwner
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
    virtual void Dispatch(LabelEvent *);
};
struct LabelOps
{
    void *pad[32];
    void (LabelOwner::*Paint)(LabelEvent *);
};
struct LabelManager
{
    LabelPort *Begin(LabelView *);
    void End();
};
extern "C"
{
    int boxMagnitude(int);
    extern LabelManager *labelManager;
    void *memset(void *, int, unsigned);
}
struct LabelView
{
    int pad[2];
    void *image1, *image2, *image;
    LabelRect box;
    int id;
    char *text;
    int flags;
    LabelOwner *owner;
    char gap[31];
    LabelRGB light, unused, dark;
    char rest[40];
    int style;
    LabelOwner *Parent()
    {
        return owner;
    }
    int Ready();
    char *Wrap(char *, char *, int, LabelPort *);
    int Custom()
    {
        return flags & 512 ? 1 : 0;
    }
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    void Paint();
};
void LabelView::Paint()
{
    LabelRect a;
    char b[256];
    LabelPort *c;
    LabelEvent d;
    int e, f;
    char *g;
    d.rect.l = d.rect.t = d.rect.r = d.rect.b = 0;
    Field();
    Field();
    if (!Ready())
        return;
    if (flags & 2)
        return;
    if (Custom())
    {
        memset(&d, 0, sizeof(d));
        d.view = this;
        d.code = 130;
        d.id = id;
        d.rect = box;
        if (!Visible())
            d.flags |= 4;
        Parent()->Dispatch(&d);
        return;
    }
    a = box;
    Field();
    c = labelManager->Begin(this);
    if (image && image2 && image1)
    {
        Field();
        Field();
        Field();
        Field();
        c->Draw(box.l, box.t, image);
    }
    c->Blend();
    if (text)
    {
        f = a.t;
        Field();
        g = text;
        while (g)
        {
            Field();
            g = Wrap(g, b, boxMagnitude(a.r - a.l) + 1, c);
            if (!*b)
                break;
            Field();
            Field();
            Field();
            e = a.l + (boxMagnitude(a.r - a.l) + 1) / 2 - (c->font->Width(b) >> 1) + 1;
            if (flags & 16)
            {
                e = a.l;
                Field();
            }
            if (flags & 0x4000)
            {
                Field();
                Field();
                e = a.r - (c->font->Width(b) + 1);
            }
            if (!(flags & 8))
            {
                c->Color(light);
                c->Move(e, f);
            }
            c->Color(dark);
            c->Move(e, f);
            c->Text(b, style);
            Field();
            Field();
            f = (unsigned)f + c->font->face->height + 1;
            Field();
            if (f > a.b)
                break;
        }
    }
    labelManager->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4bec60
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    int R()
    {
        return r;
    }
    int B()
    {
        return b;
    }
    Rect *Intersect(Rect *, Rect);
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
struct DottedPort
{
    int pad[2], w, h, gap[4];
    Rect view, clip;
    int more[20], ink;
    void Mode(int, int);
    void Plot(int *, int, int);
};
struct DottedHost
{
    int pad[5];
    Rect area;
};
struct DottedWidget;
struct DottedManager
{
    int pad;
    DottedHost *root;
    DottedPort *Begin(DottedWidget *);
    void End();
};
extern "C"
{
    extern DottedManager *dotManager;
    extern int dotInk;
}
struct DottedWidget
{
    void Border(Rect);
};
void DottedWidget::Border(Rect box)
{
    DottedPort *a;
    Rect b;
    int c, d;
    Rect e, f, g;
    struct
    {
        int fourth, third, second, first;
    } h;
    Rect i;
    struct
    {
        int w, h;
        Rect whole;
        DottedHost *root;
        int ink;
    } j;
    struct
    {
        Rect area;
        Rect *use;
        Rect result;
        Rect *test;
        Rect saved;
    } k;
    struct
    {
        Rect area;
        int w, h;
        Rect result, clip;
    } n;
    Rect m, l;
    b.l = b.t = b.r = b.b = 0;
    Field();
    a = dotManager->Begin(this);
    e = a->clip;
    Field();
    b = e;
    j.h = a->h - 1;
    j.w = a->w - 1;
    if (1)
    {
        if (j.w > 0)
        {
            j.whole.l = 0;
            j.whole.r = j.w;
        }
        else
        {
            j.whole.l = j.w;
            j.whole.r = 0;
        }
        if (j.h > 0)
        {
            j.whole.t = 0;
            j.whole.b = j.h;
        }
        else
        {
            j.whole.t = j.h;
            j.whole.b = 0;
        }
    }
    else
    {
        j.whole.l = 0;
        j.whole.r = j.w;
        j.whole.t = 0;
        j.whole.b = j.h;
    }
    Field();
    a->clip = j.whole;
    a->view = a->clip;
    Field();
    Field();
    j.root = dotManager->root;
    f = j.root->area;
    Field();
    k.area = f;
    k.saved = a->view;
    if (1)
        k.test = k.area.Intersect(&k.result, a->clip);
    else
        k.test = &k.area;
    k.use = k.test;
    a->view = *k.use;
    g = k.saved;
    Field();
    d = box.t;
    Field();
    a->Mode(1, -1);
    j.ink = dotInk;
    a->ink = j.ink;
    Field();
    Field();
    for (c = box.l + 1; c < box.R(); c += 2)
    {
        a->Plot(&h.first, c, d);
    }
    c = box.r;
    Field();
    Field();
    for (d = box.t + 1; d < box.B(); d += 2)
    {
        a->Plot(&h.second, c, d);
    }
    d = box.b;
    Field();
    Field();
    for (c = box.l + 1; c < box.R(); c += 2)
    {
        a->Plot(&h.third, c, d);
    }
    c = box.l;
    Field();
    Field();
    for (d = box.t + 1; d < box.B(); d += 2)
    {
        a->Plot(&h.fourth, c, d);
    }
    a->Mode(0, -1);
    n.area = b;
    l = a->clip;
    n.h = a->h - 1;
    n.w = a->w - 1;
    if (1)
    {
        if (n.w > 0)
        {
            m.l = 0;
            m.r = n.w;
        }
        else
        {
            m.l = n.w;
            m.r = 0;
        }
        if (n.h > 0)
        {
            m.t = 0;
            m.b = n.h;
        }
        else
        {
            m.t = n.h;
            m.b = 0;
        }
    }
    else
    {
        m.l = 0;
        m.r = n.w;
        m.t = 0;
        m.b = n.h;
    }
    Field();
    a->clip = *n.area.Intersect(&n.clip, m);
    a->view = *a->view.Intersect(&n.result, a->clip);
    i = l;
    Field();
    dotManager->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e4d32
inline void Field()
{
    return;
}
struct Rect
{
    Rect Inset()
    {
        Rect a;
        int b = this->b - 1, c = r - 1, d = t + 1, e = l + 1;
        a.InsetBox(e, d, c, b);
        return a;
    }
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
    void InsetBox(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 > vt)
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
    void Outer(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 < vb)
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
struct ArrowRGB
{
    char r, g, b;
};
struct ArrowXY
{
    int x, y;
};
struct ArrowPort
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
    struct ArrowColor
    {
        int v;
        ArrowColor();
    };
    virtual ArrowColor Color(ArrowRGB);
    int pad[18], x, y, unused, solid, more[13], ink;
    void Mode(int, int);
    void Fill(Rect);
    void Line(int, int);
    struct ColorRef
    {
        int v;
        ColorRef();
    };
    ColorRef Dot(int, int);
    void Ink(int i)
    {
        ink = i;
        return;
    }
    void Solid()
    {
        int old = solid;
        solid = 1;
        return;
    }
    ArrowXY Move(int u, int v)
    {
        ArrowXY a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
};
extern "C"
{
    int boxMagnitude(int);
    extern int arrowInk;
}
struct ArrowButton
{
    int pad[5];
    Rect bounds;
    int u[2], flags;
    char gap[32];
    ArrowRGB face;
    char extra[3];
    ArrowRGB dim;
    char more[22];
    Rect box;
    void Up(ArrowPort *, Rect);
    void Down(ArrowPort *, Rect);
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    void Left(ArrowPort *, int, int, int);
};
void ArrowButton::Left(ArrowPort *p, int x, int y, int raised)
{
    Rect a, b;
    int c, d;
    Field();
    Field();
    Field();
    Field();
    b.Outer(x, y, x + boxMagnitude(bounds.b - bounds.t) - 2, y + boxMagnitude(bounds.b - bounds.t) - 2);
    if (raised)
        Up(p, b);
    else
        Down(p, b);
    p->Mode(0, -1);
    p->Color(face);
    p->Solid();
    p->Fill(b.Inset());
    Field();
    Field();
    c = x + (boxMagnitude(bounds.b - bounds.t) - 1) / 2 - 4;
    Field();
    Field();
    d = y + (boxMagnitude(bounds.b - bounds.t) - 1) / 2;
    if (!raised)
    {
        c++;
        d++;
    }
    if (!Visible())
        p->Color(dim);
    else
        p->Ink(arrowInk);
    p->Dot(c, d);
    c++;
    d--;
    p->Move(c, d);
    p->Line(c, d + 2);
    c++;
    d--;
    p->Move(c, d);
    p->Line(c, d + 4);
    c++;
    d--;
    p->Move(c, d);
    p->Line(c, d + 6);
    c++;
    d += 2;
    a.Set(c, d, c + 3, d + 2);
    p->Solid();
    p->Fill(a);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e5301
inline void Field()
{
    return;
}
struct Rect
{
    Rect Inset()
    {
        Rect a;
        int b = this->b - 1, c = r - 1, d = t + 1, e = l + 1;
        a.Outer(e, d, c, b);
        return a;
    }
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
    void InsetBox(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 > vt)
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
    void Outer(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 < vb)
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
struct ArrowRGB
{
    char r, g, b;
};
struct ArrowXY
{
    int x, y;
};
struct ArrowPort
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
    struct ArrowColor
    {
        int v;
        ArrowColor();
    };
    virtual ArrowColor Color(ArrowRGB);
    int pad[18], x, y, unused, solid, more[13], ink;
    void Mode(int, int);
    void Fill(Rect);
    void Line(int, int);
    struct ColorRef
    {
        int v;
        ColorRef();
    };
    ColorRef Dot(int, int);
    void Ink(int i)
    {
        ink = i;
        return;
    }
    void Solid()
    {
        int old = solid;
        solid = 1;
        return;
    }
    ArrowXY Move(int u, int v)
    {
        ArrowXY a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
};
extern "C"
{
    int boxMagnitude(int);
    extern int arrowInk;
}
struct ArrowButton
{
    int pad[5];
    Rect bounds;
    int u[2], flags;
    char gap[32];
    ArrowRGB face;
    char extra[3];
    ArrowRGB dim;
    char more[22];
    Rect box;
    void Up(ArrowPort *, Rect);
    void Down(ArrowPort *, Rect);
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    void Right(ArrowPort *, int, int, int);
};
void ArrowButton::Right(ArrowPort *p, int x, int y, int raised)
{
    Rect a, b;
    int c, d;
    Field();
    Field();
    Field();
    Field();
    b.InsetBox(x, y, x + boxMagnitude(bounds.b - bounds.t) - 2, y + boxMagnitude(bounds.b - bounds.t) - 2);
    if (raised)
        Up(p, b);
    else
        Down(p, b);
    p->Mode(0, -1);
    p->Color(face);
    p->Solid();
    p->Fill(b.Inset());
    Field();
    Field();
    c = x + (boxMagnitude(bounds.b - bounds.t) - 1) / 2 + 3;
    Field();
    Field();
    d = y + (boxMagnitude(bounds.b - bounds.t) - 1) / 2;
    if (!raised)
    {
        c++;
        d++;
    }
    if (!Visible())
        p->Color(dim);
    else
        p->Ink(arrowInk);
    p->Dot(c, d);
    c--;
    d--;
    p->Move(c, d);
    p->Line(c, d + 2);
    c--;
    d--;
    p->Move(c, d);
    p->Line(c, d + 4);
    c--;
    d--;
    p->Move(c, d);
    p->Line(c, d + 6);
    c--;
    d += 2;
    a.Set(c - 3, d, c, d + 2);
    p->Solid();
    p->Fill(a);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40d267
inline void Field()
{
    return;
}
struct PrefValues
{
    int GetB()
    {
        return b;
    }
    char pad[265];
    int mode, gap[8], a, b, c, d, e, f, g, volume, i, j;
    void Seta(int v)
    {
        if (v == 1 || v == 0)
            a = v;
        return;
    }
    void Setc(int v)
    {
        if (v == 1 || v == 0)
            c = v;
        return;
    }
    void Setd(int v)
    {
        if (v == 1 || v == 0)
            d = v;
        return;
    }
    void Sete(int v)
    {
        if (v == 1 || v == 0)
            e = v;
        return;
    }
    void Setf(int v)
    {
        if (v >= 0 && v <= 3)
            f = v;
        return;
    }
    void Setmode(int v)
    {
        if (v >= 0 && v <= 1)
            mode = v;
        return;
    }
    void Setb(int v)
    {
        if (v >= 0 && v <= 3)
            b = v;
        return;
    }
    void Setvolume(int v)
    {
        volume = v;
        return;
    }
    void Seti(int v)
    {
        if (v >= 0 && v <= 2)
            i = v;
        return;
    }
    void Setj(int v)
    {
        if (v >= 0 && v <= 1)
            j = v;
        return;
    }
};
struct PrefControl
{
    void Select(int);
    void Value(int);
    void Slide(int);
};
struct PrefPort
{
    int pad[24], a, b;
};
extern "C"
{
    extern PrefValues *prefLive, *prefSaved;
    extern int prefOne, prefTwo, prefMap[];
}
struct PrefPage
{
    char pad[257];
    PrefPort *port;
    PrefControl *slider;
    PrefControl *Get(int);
    void Reset();
};
void PrefPage::Reset()
{
    PrefControl *a;
    int b;
    PrefControl *c;
    int d;
    Field();
    prefLive->Seta(prefSaved->a);
    Field();
    prefLive->Setc(prefSaved->c);
    Field();
    prefLive->Setd(prefSaved->d);
    Field();
    prefLive->Sete(prefSaved->e);
    Field();
    prefLive->Setf(prefSaved->f);
    Field();
    prefLive->Setmode(prefSaved->mode);
    Field();
    prefLive->Setb(prefSaved->b);
    Field();
    prefLive->Setvolume(prefSaved->volume);
    Field();
    prefLive->Seti(prefSaved->i);
    Field();
    prefLive->Setj(prefSaved->j);
    port->a = prefOne;
    port->b = prefTwo;
    for (d = 0xacf; d <= 0xad2; d++)
    {
        c = Get(d);
        if (c)
            c->Select(0);
    }
    for (d = 0x960; d <= 0x962; d++)
    {
        c = Get(d);
        if (c)
            c->Select(0);
    }
    a = Get(0xacd);
    Field();
    a->Value(prefLive->a);
    a = Get(0xace);
    a->Value(port->a);
    Field();
    if (prefLive->b >= 0 && prefLive->GetB() < 5)
    {
        Field();
        b = prefMap[prefLive->b];
    }
    else
        b = prefMap[4];
    c = Get(b + 0xacf);
    c->Select(1);
    Field();
    a = Get(2771);
    Field();
    a->Value(prefLive->c);
    a = Get(2772);
    Field();
    a->Value(prefLive->d);
    a = Get(2773);
    Field();
    a->Value(prefLive->e);
    Field();
    c = Get(prefLive->i + 0x960);
    c->Select(1);
    Field();
    a = Get(0xad6);
    Field();
    a->Value(prefLive->f - 2);
    a = Get(0xadc);
    Field();
    a->Value(prefLive->g);
    a = Get(0x841);
    Field();
    a->Value(prefLive->j);
    a = Get(0xad7);
    a->Value(port->b);
    Field();
    slider->Slide(100 - prefLive->volume);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x445d8d
inline void Field()
{
    return;
}
struct StampTime
{
    int sec, min, hour, day, month, year;
};
struct StampDate
{
    short year;
    char month, day, hour, min, sec;
};
struct StampPane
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
    virtual void Draw();
    virtual void v42();
    virtual void Refresh();
    virtual void v44();
    virtual void Focus();
    virtual void v46();
    virtual void Move(int, int);
    virtual void v48();
    virtual void v49();
    virtual void Label(char *, int);
    int pad[4], l, t, r, b, gap[2], flags, more[22], limit;
    void Clear();
    void Edit(char *, int);
};
struct StampStore
{
    char *Get(int, char *, int);
};
struct StampScreen
{
    int pad[2], w, h;
};
struct StampManager
{
    int pad[7];
    StampScreen *screen;
    void Active(StampPane *, int);
};
struct StampList
{
    void Start();
    void Finish();
    int Slot();
};
extern "C"
{
    extern StampManager *stampManager;
    extern StampStore *stampStore;
    extern char stampName[], stampPoints[], stampSlot[], stampLabel[], stampMap[], stampAlt, stampMode;
    extern unsigned short stampRoom, stampPlace;
    extern short stampScore;
    int boxMagnitude(int);
    int sprintf(char *, const char *, ...);
    int time(int *);
    StampTime *localtime(int *);
    void stampTitle(StampPane *, char *);
    void stampDate(char *, StampDate *);
    void stampTime(char *, char *);
    char *strcat(char *, const char *);
}
struct StampDialog : StampPane
{
    char rest[117];
    StampDate date;
    StampList *list;
    StampPane *Get(int);
    void Init();
};
void StampDialog::Init()
{
    StampTime *a;
    int b;
    char c[100], d[100];
    int e;
    StampPane *f, *g, *h;
    int i;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Move((stampManager->screen->w - (boxMagnitude(r - l) + 1)) / 2,
         (stampManager->screen->h - (boxMagnitude(this->b - t) + 1)) / 2);
    stampTitle(this, stampLabel);
    h = Get(2008);
    Field();
    h->Label(stampName + 1, 0);
    h = Get(2015);
    Field();
    sprintf(c, stampPoints, stampScore);
    h->Label(c, 0);
    b = time(0);
    a = localtime(&b);
    date.year = a->year;
    date.month = a->month;
    date.day = a->day;
    date.hour = a->hour;
    date.min = a->min;
    date.sec = a->sec;
    h = Get(2012);
    stampDate(c, &date);
    h->Label(c, 0);
    h = Get(2013);
    stampTime(c, &date.hour);
    h->Label(c, 0);
    Field();
    if (stampAlt)
    {
        Field();
        e = stampPlace;
        if (e)
        {
            if (stampMap[e >> 3] & (1 << (e & 7)))
                stampStore->Get(18, c, 100);
            else
                *c = 0;
            stampStore->Get(e + 6000, d, 100);
            strcat(c, d);
        }
        else
            stampStore->Get(19, c, 100);
    }
    else
    {
        Field();
        stampStore->Get(stampRoom + 5000, c, 100);
    }
    h = Get(2011);
    h->Label(c, 0);
    h = Get(2014);
    Field();
    h->Label(stampStore->Get(stampMode + 7000, d, 100), 0);
    g = Get(2007);
    g->limit = 143;
    Field();
    list->Start();
    Refresh();
    Draw();
    stampManager->Active(this, 1);
    list->Finish();
    stampManager->Active(0, 0);
    f = Get(2002);
    f->Focus();
    g = Get(2023);
    g->Clear();
    Field();
    i = g->flags | 0x400000;
    g->flags = i;
    Field();
    g->limit = 3;
    Field();
    sprintf(c, stampSlot, list->Slot());
    g->Edit(c, 1);
    Refresh();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4bf2c6
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    int R()
    {
        return r;
    }
    int B()
    {
        return b;
    }
    Rect *Intersect(Rect *, Rect);
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
struct DottedPort
{
    int pad[2], w, h, gap[4];
    Rect view, clip;
    int more[20], ink;
    void Mode(int, int);
    void Plot(int *, int, int);
};
struct DottedHost
{
    int pad[5];
    Rect area;
};
struct DottedWidget;
struct DottedManager
{
    int pad;
    DottedHost *root;
    DottedPort *Begin(DottedWidget *);
    void End();
};
extern "C"
{
    extern DottedManager *dotManager;
    extern int dotInk;
}
struct DottedWidget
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
    virtual void Draw();
    char pad[152];
    Rect area;
    int Ready();
    void Paint();
};
void DottedWidget::Paint()
{
    DottedPort *a;
    Rect b, c, d, e, f, g;
    struct
    {
        Rect area;
        int w, h;
        Rect result, clip;
    } h;
    Rect l, m;
    struct
    {
        Rect area;
        int w, h;
        Rect result, clip;
    } n;
    b.l = b.t = b.r = b.b = 0;
    Field();
    if (!Ready())
        return;
    a = dotManager->Begin(this);
    c = a->clip;
    Field();
    b = c;
    h.area = area;
    f = a->clip;
    h.h = a->h - 1;
    h.w = a->w - 1;
    if (1)
    {
        if (h.w > 0)
        {
            g.l = 0;
            g.r = h.w;
        }
        else
        {
            g.l = h.w;
            g.r = 0;
        }
        if (h.h > 0)
        {
            g.t = 0;
            g.b = h.h;
        }
        else
        {
            g.t = h.h;
            g.b = 0;
        }
    }
    else
    {
        g.l = 0;
        g.r = h.w;
        g.t = 0;
        g.b = h.h;
    }
    Field();
    a->clip = *h.area.Intersect(&h.clip, g);
    a->view = *a->view.Intersect(&h.result, a->clip);
    d = f;
    Field();
    Draw();
    n.area = b;
    l = a->clip;
    n.h = a->h - 1;
    n.w = a->w - 1;
    if (1)
    {
        if (n.w > 0)
        {
            m.l = 0;
            m.r = n.w;
        }
        else
        {
            m.l = n.w;
            m.r = 0;
        }
        if (n.h > 0)
        {
            m.t = 0;
            m.b = n.h;
        }
        else
        {
            m.t = n.h;
            m.b = 0;
        }
    }
    else
    {
        m.l = 0;
        m.r = n.w;
        m.t = 0;
        m.b = n.h;
    }
    Field();
    a->clip = *n.area.Intersect(&n.clip, m);
    a->view = *a->view.Intersect(&n.result, a->clip);
    e = l;
    Field();
    dotManager->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x481de3
inline void Field()
{
    return;
}
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    void *memset(void *, int, unsigned);
}
struct PalRGB
{
    char r, g, b;
};
union PalOut {
    struct
    {
        unsigned short b : 5, g : 5, r : 5, unused : 1;
    } p15;
    struct
    {
        unsigned short b : 5, g : 6, r : 5;
    } p16;
    PalRGB rgb;
    char bytes[4];
};
struct VideoPalette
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
    virtual void Apply(PalOut *, int, int);
};
struct VideoScreen
{
    int pad[4], depth, rest[44], swap, shift;
};
struct VideoStream
{
    int pad[38];
    VideoPalette *pal;
    VideoScreen *screen;
    int gap[2];
    PalRGB colors[256];
    void Colors(PalRGB *, int, int);
};
void VideoStream::Colors(PalRGB *src, int start, int count)
{
    PalOut a[256];
    int b;
    Field();
    switch (screen->depth)
    {
    case 15:
        for (b = 0; b < count - 0; b++)
        {
            a[b].p15.r = src[b].b >> 3;
            a[b].p15.g = src[b].g >> 3;
            a[b].p15.b = src[b].r >> 3;
        }
        break;
    case 16:
        for (b = 0; b < count - 0; b++)
        {
            a[b].p16.r = src[b].b >> 3;
            a[b].p16.g = src[b].g >> 2;
            a[b].p16.b = src[b].r >> 3;
        }
        break;
    case 24:
    case 32:
        if (screen->swap)
        {
            if (screen->shift)
            {
                for (b = 0; b < count - 0; b++)
                {
                    a[b].bytes[3] = src[b].r;
                    a[b].bytes[2] = src[b].g;
                    a[b].bytes[1] = src[b].b;
                    a[b].bytes[0] = 0;
                }
            }
            else
            {
                for (b = 0; b < count - 0; b++)
                {
                    a[b].bytes[2] = src[b].r;
                    a[b].bytes[1] = src[b].g;
                    a[b].bytes[0] = src[b].b;
                }
            }
        }
        else
        {
            if (screen->shift)
            {
                for (b = 0; b < count - 0; b++)
                {
                    a[b].bytes[3] = src[b].b;
                    a[b].bytes[2] = src[b].g;
                    a[b].bytes[1] = src[b].r;
                    a[b].bytes[0] = 0;
                }
            }
            else
            {
                for (b = 0; b < count - 0; b++)
                {
                    a[b].bytes[2] = src[b].b;
                    a[b].bytes[1] = src[b].g;
                    a[b].bytes[0] = src[b].r;
                }
            }
        }
        break;
    }
    for (b = 0; b < count - 0; b++)
    {
        colors[start - 0 + b].b = src[b].b;
        colors[start - 0 + b].g = src[b].g;
        colors[start - 0 + b].r = src[b].r;
    }
    pal->Apply(a, start, count);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x482388
inline void Field()
{
    return;
}
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    void *memset(void *, int, unsigned);
}
struct PalRGB
{
    char r, g, b;
};
union PalOut {
    struct
    {
        unsigned short b : 5, g : 5, r : 5, unused : 1;
    } p15;
    struct
    {
        unsigned short b : 5, g : 6, r : 5;
    } p16;
    PalRGB rgb;
    char bytes[4];
};
struct VideoPalette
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
    virtual void Apply(PalOut *, int, int);
};
struct VideoScreen
{
    int pad[4], depth, rest[44], swap, shift;
};
struct VideoStream
{
    int pad[38];
    VideoPalette *pal;
    VideoScreen *screen;
    int gap[2];
    PalRGB colors[256];
    void Reverse(PalRGB *, int, int);
};
void VideoStream::Reverse(PalRGB *src, int start, int count)
{
    PalOut a[256];
    int b;
    Field();
    switch (screen->depth)
    {
    case 15:
        for (b = 0; b < count; b++)
        {
            a[b].p15.r = src[b].r >> 3;
            a[b].p15.g = src[b].g >> 3;
            a[b].p15.b = src[b].b >> 3;
        }
        break;
    case 16:
        for (b = 0; b < count; b++)
        {
            a[b].p16.r = src[b].r >> 3;
            a[b].p16.g = src[b].g >> 2;
            a[b].p16.b = src[b].b >> 3;
        }
        break;
    case 24:
    case 32:
        if (screen->swap)
        {
            if (screen->shift)
            {
                for (b = 0; b < count; b++)
                {
                    a[b].bytes[3] = src[b].b;
                    a[b].bytes[2] = src[b].g;
                    a[b].bytes[1] = src[b].r;
                    a[b].bytes[0] = 0;
                }
            }
            else
            {
                for (b = 0; b < count; b++)
                {
                    a[b].bytes[2] = src[b].b;
                    a[b].bytes[1] = src[b].g;
                    a[b].bytes[0] = src[b].r;
                }
            }
        }
        else
        {
            if (screen->shift)
            {
                for (b = 0; b < count; b++)
                {
                    a[b].bytes[3] = src[b].r;
                    a[b].bytes[2] = src[b].g;
                    a[b].bytes[1] = src[b].b;
                    a[b].bytes[0] = 0;
                }
            }
            else
            {
                for (b = 0; b < count; b++)
                {
                    a[b].bytes[2] = src[b].r;
                    a[b].bytes[1] = src[b].g;
                    a[b].bytes[0] = src[b].b;
                }
            }
        }
        break;
    }
    for (b = 0; b < count; b++)
    {
        colors[start + b].b = src[b].r;
        colors[start + b].g = src[b].g;
        colors[start + b].r = src[b].b;
    }
    pal->Apply(a, start, count);
    return;
}
#endif
