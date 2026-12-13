#pragma pack(1)
#if RETAIL_ROUTINE == 0x463673
inline void Field()
{
    return;
}
struct TileXY
{
    int x, y;
};
struct TileArea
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
    TileArea Move(TileXY &arg)
    {
        TileXY pt = arg;
        l += pt.x;
        t += pt.y;
        r += pt.x;
        b += pt.y;
        return *this;
    }
    TileArea Grow(int a)
    {
        l -= a;
        t -= a;
        r += a;
        b += a;
        return *this;
    }
};
struct TileColor
{
    int val;
};
struct TilePort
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
    virtual TileColor RGB(int, int, int);
    int pad[16];
    void *bits;
    int gap[4], mode;
    short extra;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[12], ink;
    void *palette;
    int unused[15], key;
    void Ink(int x)
    {
        ink = x;
        return;
    }
    void Key(int x)
    {
        key = x;
        return;
    }
    void Solid(int x)
    {
        int old = mode;
        mode = x;
        return;
    }
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Bits(void *p)
    {
        bits = p;
        return;
    }
    void Palette(void *p)
    {
        palette = p;
        return;
    }
    void Mode(int, int);
    void Blit(int, int, TilePort *, TileArea);
    void Draw(int, int, TilePort *);
    void Stretch(TileArea, TilePort *, TileArea);
    void Fill(TileArea);
};
struct TileHost
{
    TilePort *Begin(int);
    void End();
};
extern "C"
{
    extern TileHost *tileHost;
    extern int tileInk;
    void playDelay(int, int);
}
struct TileOwner
{
    int pad[5], x, y;
};
struct TileData
{
    short id;
    void *bits, *palette;
    char state;
};
struct TileBoard
{
    int unused;
    TilePort *src;
    int pad[2];
    TilePort *port;
    TileOwner *owner;
    char rest[98];
    short positions[32][4];
    TileData *Find(int);
    int Animate(int, int, int, int);
};
int TileBoard::Animate(int slot, int from, int to, int grow)
{
    short *a;
    TileArea b;
    TilePort *c;
    TileArea d;
    TileXY e;
    TileArea f;
    int g;
    TileData *h;
    int i;
    TileData *j;
    e.x = e.y = 0;
    Field();
    d.Set(0, 0, 55, 55);
    b.Set(0, 0, 55, 55);
    f.Set(0, 0, 55, 55);
    if (from >= 0)
        h = Find(from);
    j = Find(to);
    a = positions[slot];
    e.x = *a;
    a++;
    e.y = *a;
    d.Move(e);
    f.Move(e);
    if (grow == 1)
        f.Grow(-27);
    port->Key(port->RGB(252, 0, 252).val);
    port->Blend();
    c = tileHost->Begin(0);
    i = 28;
    for (g = 0; g < i - 0; g++)
    {
        port->Solid(1);
        port->RGB(0, 0, 0);
        port->Fill(d);
        if (from >= 0)
        {
            src->Bits(h->bits);
            src->Palette(h->palette);
            Field();
            Field();
            port->Draw(d.l, d.t, src);
        }
        src->Bits(j->bits);
        src->Palette(j->palette);
        port->Stretch(f, src, b);
        if (grow == 1 && i - 1 == g)
        {
            port->Solid(0);
            port->Ink(tileInk);
            port->Fill(d);
        }
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c->Blit(owner->x + d.l, owner->y + d.t, port, d);
        if (i - 1 > g)
        {
            playDelay(50, 0);
            if (grow == 1)
                f.Grow(1);
            else
                f.Grow(-1);
        }
    }
    tileHost->End();
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4f7285
extern "C"
{
    double ceil(double);
    double fabs(double);
    extern float lineZero, lineOne, lineMaxX, lineMaxY;
}
inline void Field()
{
    return;
}
struct LinePoint
{
    float x, y;
};
extern "C" void rasterLine(unsigned short *buffer, LinePoint *start, LinePoint *end, unsigned short color)
{
    float a;
    int b, c;
    float d, e;
    int f;
    float g, h, i, j, k;
    int l;
    float m;
    struct
    {
        float v[8];
    } n;
    struct
    {
        float v[16];
    } o;
    o.v[15] = start->x;
    Field();
    Field();
    if (ceil(o.v[15]) > lineZero)
    {
        o.v[14] = start->x;
        Field();
        Field();
        n.v[7] = (float)ceil(o.v[14]);
    }
    else
        n.v[7] = 0;
    if (n.v[7] >= lineMaxX)
        h = 639.99f;
    else
    {
        o.v[13] = start->x;
        Field();
        Field();
        if (ceil(o.v[13]) > lineZero)
        {
            o.v[12] = start->x;
            Field();
            Field();
            n.v[6] = (float)ceil(o.v[12]);
        }
        else
            n.v[6] = 0;
        h = n.v[6];
    }
    o.v[11] = end->x;
    Field();
    Field();
    if (ceil(o.v[11]) > lineZero)
    {
        o.v[10] = end->x;
        Field();
        Field();
        n.v[5] = (float)ceil(o.v[10]);
    }
    else
        n.v[5] = 0;
    if (n.v[5] >= lineMaxX)
        i = 639.99f;
    else
    {
        o.v[9] = end->x;
        Field();
        Field();
        if (ceil(o.v[9]) > lineZero)
        {
            o.v[8] = end->x;
            Field();
            Field();
            n.v[4] = (float)ceil(o.v[8]);
        }
        else
            n.v[4] = 0;
        i = n.v[4];
    }
    o.v[7] = start->y;
    Field();
    Field();
    if (ceil(o.v[7]) > lineZero)
    {
        o.v[6] = start->y;
        Field();
        Field();
        n.v[3] = (float)ceil(o.v[6]);
    }
    else
        n.v[3] = 0;
    if (n.v[3] >= lineMaxY)
        k = 479.0f;
    else
    {
        o.v[5] = start->y;
        Field();
        Field();
        if (ceil(o.v[5]) > lineZero)
        {
            o.v[4] = start->y;
            Field();
            Field();
            n.v[2] = (float)ceil(o.v[4]);
        }
        else
            n.v[2] = 0;
        k = n.v[2];
    }
    o.v[3] = end->y;
    Field();
    Field();
    if (ceil(o.v[3]) > lineZero)
    {
        o.v[2] = end->y;
        Field();
        Field();
        n.v[1] = (float)ceil(o.v[2]);
    }
    else
        n.v[1] = 0;
    if (n.v[1] >= lineMaxY)
        m = 479.0f;
    else
    {
        o.v[1] = end->y;
        Field();
        Field();
        if (ceil(o.v[1]) > lineZero)
        {
            o.v[0] = end->y;
            Field();
            Field();
            n.v[0] = (float)ceil(o.v[0]);
        }
        else
            n.v[0] = 0;
        m = n.v[0];
    }
    j = i - h;
    d = m - k;
    if (fabs(j) < fabs(d))
    {
        if (m < k)
        {
            g = k;
            k = m;
            m = g;
            g = h;
            h = i;
            i = g;
        }
        j = i - h;
        d = m - k;
        a = j / d;
        l = a > lineZero ? 1 : -1;
        a = (float)fabs(a);
        e = 0;
        b = (int)h;
        for (c = (int)k; (int)m >= c; c++)
        {
            *(unsigned short *)((char *)buffer + (((c - 0 - 0 - 0 - 0 - 0 - 0) * 1280 - 0) + b * 2)) = color;
            e += a;
            if (e >= lineOne)
            {
                e -= lineOne;
                b += l;
            }
        }
    }
    else
    {
        if (((float *)&i)[0] < h)
        {
            g = k;
            k = m;
            m = g;
            g = h;
            h = i;
            i = g;
        }
        j = i - h;
        d = m - k;
        a = d / j;
        f = a > lineZero ? 1 : -1;
        a = (float)fabs(a);
        e = 0;
        c = (int)k;
        for (b = (int)h; (int)i >= b; b++)
        {
            *(unsigned short *)((char *)buffer + (((c - 0 - 0 - 0 - 0 - 0 - 0) * 1280 - 0) + b * 2)) = color;
            e += a;
            if (e >= lineOne)
            {
                e -= lineOne;
                c += f;
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49271f
inline void Field()
{
    return;
}
struct LetterXY
{
    int x, y;
};
struct LetterRect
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
    void Translate(LetterRect &q, LetterXY &pt)
    {
        int a, b, c, d;
        LetterXY e = pt;
        a = (e.y - 0 - 0) + this->b;
        b = r + e.x;
        c = t + e.y;
        d = l + e.x;
        q.Set(d, c, b, a);
        return;
    }
    void Shift(LetterRect &q, LetterXY &pt)
    {
        int a, b, c, d;
        LetterXY e = pt;
        a = this->b - 0 - 0 - 0 - 0 - 0 - 0 + e.y;
        b = r + e.x;
        c = t + e.y;
        d = l + e.x;
        q.Set(d, c, b, a);
        return;
    }
};
struct LetterFace
{
    char pad[9], height;
};
struct LetterFont
{
    LetterFace *face;
};
struct LetterPort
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
    int pad[18], x, y, gap[5];
    LetterFont *font;
    void Set(LetterFont *f)
    {
        font = f;
        return;
    }
    void Blit(int, int, LetterPort *, LetterRect);
    void Print(char *, int);
    void Move(int u, int v, LetterXY &out)
    {
        LetterXY a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        out = a;
        return;
    }
};
struct LetterHost
{
    LetterPort *Begin(int);
    void End();
};
extern "C"
{
    extern LetterHost *letterHost;
    extern LetterRect letterBox;
    extern char codeSolved;
    int isalnum(int);
    int toupper(int);
}
struct LetterPanel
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
    int pad[4], x, y;
    char rest[104];
    int aa, gap[4], bb;
    char more[101];
    LetterPort *port;
    char space[149];
    LetterFont *font;
    char extra[829];
    LetterPort *back;
    char solution[106], entry[106];
    int unused, row, col, spare[6], advance;
    char done;
    int Check();
    void Close(int);
    void Next();
    void Row();
    void Base(int);
    void Reveal();
    void Finish(int);
    void Key(int);
};
void LetterPanel::Key(int key)
{
    char *a, *b;
    LetterRect c;
    char d[2];
    LetterPort *e;
    int f, g;
    unsigned h;
    LetterXY i;
    LetterRect j;
    LetterXY k;
    int l;
    LetterRect m;
    char *n;
    f = col * 15 + 330;
    Field();
    g = row * 36 + 195 - font->face->height;
    Field();
    c.Set(0, 0, 14, font->face->height - 1);
    i.x = i.y = 0;
    Field();
    if (isalnum(key) || key == 32)
    {
        key = toupper(key);
        entry[row * 21 + col] = key;
        i.x = f - 311;
        i.y = g - 162;
        letterBox.Translate(j, i);
        port->Blit(f, g, back, j);
        port->Set(font);
        port->Move(f, g, k);
        d[0] = key;
        d[1] = 0;
        port->RGB(&l, 8, 8, 8);
        port->Print(d, 0);
        port->Set(0);
        e = letterHost->Begin(0);
        i.x = f;
        i.y = g;
        Field();
        Field();
        Field();
        Field();
        c.Shift(m, i);
        e->Blit(x + f, y + g, port, m);
        letterHost->End();
        if (Check())
        {
            Field();
            if (codeSolved != 3)
            {
                codeSolved = 1;
                Field();
            }
            Close(0);
        }
        else if (advance)
        {
            Next();
            if (!col)
                Row();
        }
    }
    Base(key);
    if (!done)
    {
        Field();
        if (codeSolved == 3)
        {
            bb = 0;
            aa = 0;
            done = 1;
            Reveal();
            a = entry;
            b = solution;
            for (h = 0; h < 106; h++)
            {
                n = b;
                b++;
                *a = toupper(*n);
                a++;
            }
            Finish(1);
        }
    }
    if (key == 9)
        v43();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4bca7a
inline void Field()
{
    return;
}
struct WindowError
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
    virtual ~WindowError();
    char pad[273];
    WindowError(char *, char *, int);
    void Run();
};
struct FormTemplate
{
    int style, extra;
    unsigned short count;
    short x, y, w, h;
};
struct FormItem
{
    int style, extra;
    short x, y, w, h, id;
};
struct FormRes
{
    FormTemplate *Load(int, int *);
};
struct FormFace
{
    char pad[9], height;
};
struct FormFont
{
    FormFace *face;
};
struct FormPort
{
    int pad[2], w, h;
};
struct FormHost
{
    int pad[7];
    FormPort *screen;
    int rest[32];
    FormFont *font;
};
extern "C"
{
    extern FormHost *formHost;
    extern char formError[], formTitle[];
    __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, int, unsigned short *, int, char *, int, char *,
                                                            int *);
}
struct FormWindow
{
    int pad[9], parent, gap[2], flags;
    char rest[84];
    int status, id, unused;
    FormRes *res;
    int space[12], title;
    char more[21];
    int sx, sy, x, y, w, h, edge;
    void Make(char *, int, int, int, int, int, int, int);
    void Add(unsigned short *, FormItem *);
    int Create();
};
int FormWindow::Create()
{
    FormItem a;
    unsigned short b;
    int c;
    FormTemplate *d;
    FormItem *e;
    unsigned short *f;
    int g;
    FormPort *h;
    int i;
    char j[256];
    unsigned k;
    WindowError *l;
    d = res->Load(id, &c);
    if (!d)
    {
        status = -1;
        l = new WindowError(formTitle, formError, 2);
        l->Run();
        delete l;
        return 0;
    }
    if (d->style & 0xc00000)
    {
        Field();
        Field();
        title = formHost->font->face->height + edge;
    }
    else
        title = 0;
    if (!w)
    {
        g = d->w * sx / 4;
        w = edge * 2 + g;
    }
    else
        g = w;
    if (!this->h)
    {
        i = d->h * sy / 8;
        this->h = edge * 2 + title + i;
    }
    else
        i = this->h;
    Field();
    h = formHost->screen;
    if (x == -1)
    {
        Field();
        x = h->w / 2 - w / 2;
    }
    if (y == -1)
    {
        Field();
        y = h->h / 2 - this->h / 2;
    }
    f = (unsigned short *)(d + 1);
    if (*f == 65535)
        f += 2;
    else
    {
        while (*f)
            f++;
        f++;
    }
    if (*f == 65535)
        f += 2;
    else
    {
        while (*f)
            f++;
        f++;
    }
    if (!WideCharToMultiByte(0, 0, f, -1, j, 256, 0, 0))
        j[0] = 0;
    Make(j, x, y, w, this->h, flags, parent, 0);
    while (*f)
        f++;
    f++;
    if (d->style & 64)
    {
        f++;
        while (*f)
            f++;
        f++;
    }
    k = (unsigned)f;
    if (k & 2)
        f++;
    e = (FormItem *)f;
    for (b = 0; d->count > b; b++)
    {
        a = *e;
        a.x = edge + e->x * sx / 4 + x;
        a.y = edge + e->y * sy / 8 + title + y;
        a.w = e->w * sx / 4;
        a.h = e->h * sy / 8;
        f = (unsigned short *)(e + 1);
        Add(f, &a);
        if (*f == 65535)
            f += 2;
        else
        {
            while (*f)
                f++;
            f++;
        }
        if (*f == 65535)
            f += 2;
        else
        {
            while (*f)
                f++;
            f++;
        }
        f++;
        k = (unsigned)f;
        if (k & 2)
            f++;
        e = (FormItem *)f;
    }
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x430b48
inline void Field()
{
    return;
}
struct StatusXY
{
    int x, y;
    void Set(int u, int v)
    {
        x = u;
        y = v;
        return;
    }
};
struct StatusRect
{
    int l, t, r, b;
    void Right(int x)
    {
        r = x;
        return;
    }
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
            if (vt < vb - 0)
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
    void Move(StatusRect &q, StatusXY &pt)
    {
        StatusXY a = pt;
        l += a.x;
        t += a.y;
        r += a.x;
        b += a.y;
        q = *this;
        return;
    }
    void Shift(StatusRect &q, StatusXY &pt)
    {
        int a, b, c, d;
        StatusXY e = pt;
        a = e.y - 0 - 0 - 0 + this->b;
        b = r + e.x;
        c = e.y - 0 - 0 - 0 + t;
        d = e.x - 0 - 0 - 0 + l;
        q.Set(d, c, b, a);
        return;
    }
};
struct StatusFont
{
    int Width(char *);
};
struct StatusPort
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
    virtual int *RGB(int *, int, int, int);
    int unused, w, h, pad[18], mode;
    short extra;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int space;
    StatusFont *font;
    int gap[27], key;
    void Set(StatusFont *f)
    {
        font = f;
        return;
    }
    void Key(int x)
    {
        key = x;
        return;
    }
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Mode(int, int);
    void Text(int, int, char *);
    void Blit(int, int, StatusPort *, StatusRect);
    void Fill(StatusRect);
};
struct StatusRes
{
    StatusFont *Get(int);
    void String(int, char *, int);
    void Release(StatusFont *);
};
struct StatusHost
{
    int pad[7];
    StatusPort *screen;
    StatusPort *Begin(int);
    void End();
};
extern "C"
{
    extern StatusHost *statusHost;
    extern StatusRes *statusRes;
}
struct StatusWindow
{
    int pad[5], x, y;
    char gap[229];
    StatusPort *back, *port;
    char more[4035], visible;
    int width;
    void Show(int);
};
void StatusWindow::Show(int show)
{
    StatusXY a;
    StatusRect b;
    char c[50];
    StatusPort *d;
    StatusXY e;
    StatusFont *f, *g;
    int h, i, j;
    StatusRect k;
    int l, m;
    StatusRect n;
    Field();
    Field();
    Field();
    Field();
    e.Set(x, y);
    a.Set(0, 120);
    b.Set(0, 460, 0, 479);
    if (show)
    {
        f = statusRes->Get(30008);
        statusRes->String(77, c, 50);
        width = f->Width(c);
        Field();
        b.Right(b.l - 0 + width + 9);
        Field();
        Field();
        if (statusHost->screen->h <= 480)
        {
            Field();
            g = port->font;
            port->Set(f);
            port->RGB(&h, 0, 0, 0);
            port->Solid();
            port->Fill(b);
            port->RGB(&i, 0, 148, 252);
            Field();
            Field();
            port->Text(b.l + 5, b.t, c);
            port->Set(g);
        }
        else
        {
            d = statusHost->Begin(0);
            Field();
            g = d->font;
            d->Set(f);
            d->RGB(&j, 0, 148, 252);
            b.Move(k, a);
            Field();
            Field();
            d->Text(b.l + 5, b.t, c);
            d->Set(g);
            statusHost->End();
        }
        statusRes->Release(f);
        visible = 1;
    }
    else
    {
        Field();
        b.Right(b.l - 0 + width + 9);
        d = statusHost->Begin(0);
        Field();
        Field();
        if (statusHost->screen->h <= 480)
        {
            Field();
            Field();
            port->Blit(b.l, b.t, back, b);
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            d->Blit(x + b.l, y + b.t, port, b);
        }
        else
        {
            d->Key(*d->RGB(&l, 252, 0, 252));
            d->Blend();
            d->Solid();
            d->RGB(&m, 0, 0, 0);
            b.Shift(n, a);
            d->Fill(n);
        }
        statusHost->End();
        visible = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x502143
extern "C" __declspec(dllimport) int __stdcall _lclose(int);
struct VisLeaf
{
    int data[9];
    ~VisLeaf();
};
struct VisTree
{
    int data[11];
    ~VisTree();
};
struct VisAux
{
    ~VisAux();
};
struct VisCache
{
    int pad[4];
    char *a, *b;
    int gap[2];
    char *c;
    ~VisCache()
    {
        if (a)
            delete[] a;
        if (b)
            delete[] b;
        if (c)
            delete[] c;
        return;
    }
};
struct VisMask
{
    int count, words, *mask;
    ~VisMask();
};
struct VisGroup
{
    int count, *active, selected;
    char *nodes;
    VisMask first, second, current, *list;
    ~VisGroup()
    {
        if (nodes)
            delete[] nodes;
        if (active)
            delete[] active;
        if (list)
            delete[] list;
        return;
    }
};
struct VisTail
{
    int gap[2];
    char *data;
    ~VisTail()
    {
        if (data)
            delete[] data;
        return;
    }
};
struct VisWorld
{
    int file;
    char *a, *b, *c, *d, *e, *f;
    int pad[6];
    char *g;
    int gap[11];
    VisGroup *group;
    int rest[5];
    char *h;
    VisTree *trees;
    VisLeaf *leaves;
    int spare;
    char *i;
    int more[2];
    char *j;
    VisCache *cache;
    int extra[2];
    char *k, *l;
    int misc;
    VisAux *aux;
    int other[17];
    char *m;
    int left[2];
    char *n;
    int right;
    VisTail *x, *y;
    void Close();
};
void VisWorld::Close()
{
    if (a)
        delete[] a;
    if (b)
        delete[] b;
    if (i)
        delete[] i;
    if (leaves)
        delete[] leaves;
    if (d)
        delete[] d;
    if (f)
        delete[] f;
    if (h)
        delete[] h;
    if (aux)
        delete aux;
    if (m)
        delete[] m;
    if (g)
        delete[] g;
    if (c)
        delete[] c;
    if (e)
        delete[] e;
    if (j)
    {
        delete cache;
        delete[] j;
    }
    if (l)
    {
        delete[] k;
        delete[] l;
    }
    if (file)
        _lclose(file);
    if (n)
        delete[] n;
    if (trees)
        delete[] trees;
    if (group)
        delete group;
    if (y)
        delete y;
    if (x)
        delete x;
}
#endif
