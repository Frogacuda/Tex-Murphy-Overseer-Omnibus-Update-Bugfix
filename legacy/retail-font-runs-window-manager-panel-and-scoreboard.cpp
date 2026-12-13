#pragma pack(1)
#if RETAIL_ROUTINE == 0x48296c
inline void Field()
{
    return;
}
struct RunPixel
{
    int bits;
};
struct RunSurface
{
    virtual void v0();
    virtual RunPixel At(int, int);
    virtual void v2();
    virtual RunPixel Next(RunPixel, int);
    virtual RunPixel Row(RunPixel, int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Ink(char);
    int pad, w, h, depth;
    char more[124];
    int color;
    int *palette;
    RunSurface *source;
    void Set(RunSurface *);
    void Mode(int, int);
    int Lookup(char *t)
    {
        return palette[*t];
    }
    void Second(int c)
    {
        color = c - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        return;
    }
    void Color(int c)
    {
        color = c;
        return;
    }
    RunPixel Plot(RunPixel, RunPixel, int);
};
struct RunFont
{
    char pad[12];
    unsigned short width, height;
    char gap[128];
    int x, y;
    RunSurface *sheet, *p;
    int extra;
    RunSurface *mask;
    char rest[824];
    int limit;
    void (*edge)(RunFont *, char, RunPixel, char, RunPixel);
    void (*copy)(RunPixel, RunPixel);
    void Draw(char *);
};
void RunFont::Draw(char *data)
{
    char *a, *b;
    int c, d, e, f;
    short g;
    int h, i;
    RunPixel j;
    int k, l;
    RunSurface *m;
    short n;
    int o;
    {
        int q;
        short r;
        k = width;
        h = height;
        q = height * 3 / 4;
        e = 1;
        Field();
        c = p->depth;
        Field();
        m = p->source;
        p->Set(0);
        p->Mode(0, -1);
        Field();
        if (y + h >= p->h)
        {
            Field();
            h = p->h - y - 1;
        }
        b = data;
        j = p->At(x, y);
        i = 0;
        l = 0;
        o = width;
        f = 0;
        for (; h > 0; h--)
        {
            b++;
            i = 0;
            for (; k; k -= - -r)
            {
                r = *(signed char *)b;
                b++;
                if (r >= 0)
                {
                    if (*b)
                    {
                        if (*b != 1 || !mask)
                        {
                            if (e)
                            {
                                if (c == 8)
                                    p->Ink(*b++);
                                else
                                {
                                    p->Color(sheet->Lookup(b++));
                                }
                                j = p->Plot(j, j, r);
                                i += r;
                            }
                            else
                            {
                                e = 1;
                                p->Set(0);
                                if (c == 8)
                                    p->Ink(*b++);
                                else
                                {
                                    p->Second(sheet->Lookup(b++));
                                }
                                j = p->Plot(j, j, r);
                                i += r;
                            }
                        }
                        else
                        {
                            n = r;
                            while (n)
                            {
                                copy(j, mask->At(i, l));
                                i++;
                                j = p->Next(j, 1);
                                n--;
                            }
                            b++;
                        }
                    }
                    else
                    {
                        b++;
                        j = p->Next(j, r);
                        i += r;
                    }
                }
                else
                {
                    if (e)
                    {
                        p->Set(sheet);
                        e = 0;
                    }
                    r = -r;
                    if (mask)
                    {
                        n = r;
                        g = 0;
                        if (*b < limit)
                        {
                            a = b;
                            d = 0;
                            while (*a <= 1 && n > d)
                            {
                                d++;
                                if (*a)
                                    copy(j, mask->At(i, l));
                                a++;
                                j = p->Next(j, 1);
                                i++;
                            }
                            if (*a < limit && n > d)
                            {
                                d++;
                                if (n == 1)
                                    edge(this, *a, j, a[2], mask->At(i, l));
                                else
                                    edge(this, *a, j, a[1], mask->At(i, l));
                                j = p->Next(j, 1);
                                a++;
                                i++;
                            }
                            b = a;
                            n -= d;
                        }
                        a = b + n - 1;
                        if (*a < limit && n)
                        {
                            while (*a <= 1 && n)
                            {
                                n--;
                                g++;
                                a--;
                            }
                            if (*a < limit && n)
                            {
                                n--;
                                g++;
                            }
                        }
                        if (n)
                        {
                            j = p->Plot(*(RunPixel *)&b, j, n);
                        }
                        b += n;
                        i += n;
                        while (g)
                        {
                            if (*b == 1)
                                copy(j, mask->At(i, l));
                            if (*b && *b < limit)
                                edge(this, *b, j, b[-1], mask->At(i + n, l));
                            else
                                b++;
                            i++;
                            j = p->Next(j, 1);
                            g--;
                        }
                    }
                    else
                    {
                        j = p->Plot(*(RunPixel *)&b, j, r);
                        b += r;
                    }
                }
            }
            k = width;
            j = p->Row(j, k);
            l++;
        }
        p->Set(m);
    }
}
#endif

#if RETAIL_ROUTINE == 0x4bfe60
inline void Field()
{
    return;
}
struct ManagerRGB
{
    char b, g, r;
};
struct ManagerInk
{
    int value;
};
struct ManagerPort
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
    virtual ManagerInk Select(ManagerRGB);
    int pad, w, h, extra[32];
    ManagerInk ink;
    ManagerInk Current()
    {
        return ink;
    }
};
struct ManagerRect
{
    int l, t, r, b;
    ManagerRect()
    {
        l = t = r = b = 0;
        return;
    }
    ManagerRect(int vl, int vt, int vr, int vb)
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
struct ManagerPalette
{
    char data[780];
    ManagerPalette();
};
struct ManagerTimer
{
    int data[2];
    ManagerTimer();
};
struct ManagerCursor
{
    char data[660];
    ManagerCursor(ManagerPort *);
};
struct ManagerRoot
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
    virtual void Start();
    int a, b, c, d;
    ManagerRect box;
    char rest[96];
    void Setup(int, int, int, int, int, int, int);
    ManagerRoot()
    {
        c = 0;
        Setup(0, 0, -1, -1, 0, -1, 0);
    }
};
struct WindowService;
extern "C"
{
    extern ManagerRGB managerColors[];
    extern ManagerInk managerInk[];
    extern int managerFocus;
    extern WindowService *windowService;
    extern char managerActive;
    extern double managerLight, managerDark;
}
struct WindowService
{
    int a;
    ManagerRoot *root;
    int b, c, d, e, f;
    ManagerPort *front, *back;
    int size;
    char desc[104];
    ManagerPalette *palette;
    ManagerTimer *timer;
    int v98, v9c, va0, va4, va8, vac, vb0, vb4, x, y;
    ManagerRect bounds;
    int flags;
    ManagerCursor *cursor;
    void Enable(int);
    WindowService(ManagerPort *, ManagerPort *);
};
WindowService::WindowService(ManagerPort *p, ManagerPort *q)
{
    ManagerRGB k;
    v9c = 0;
    root = 0;
    front = 0;
    back = 0;
    flags = 0;
    flags |= 1;
    Field();
    Field();
    bounds = ManagerRect(0, 0, p->w - 1, p->h - 1);
    Field();
    x = p->w / 2;
    Field();
    y = p->h / 2;
    palette = new ManagerPalette;
    timer = new ManagerTimer;
    cursor = new ManagerCursor(p);
    size = 108;
    managerFocus = 0;
    windowService = this;
    managerActive = 1;
    front = p;
    back = q;
    va4 = 0;
    vac = 0;
    va8 = 0;
    v98 = 0;
    vb0 = 0;
    root = 0;
    b = 0;
    c = 0;
    d = 0;
    f = 0;
    root = new ManagerRoot;
    root->Start();
    a = 0;
    managerColors[0].r = 117;
    managerColors[0].g = 107;
    managerColors[0].b = 85;
    managerColors[1].r = 163;
    managerColors[1].g = 170;
    managerColors[1].b = 151;
    managerColors[2].r = 36;
    managerColors[2].g = 44;
    managerColors[2].b = 37;
    managerColors[6].r = 0;
    managerColors[6].g = 0;
    managerColors[6].b = 0;
    managerColors[3].r = 255;
    managerColors[3].g = 255;
    managerColors[3].b = 255;
    managerColors[5].r = 172;
    managerColors[5].g = 172;
    managerColors[5].b = 172;
    managerColors[7].r = 255;
    managerColors[7].g = 255;
    managerColors[7].b = 0;
    managerColors[8] = managerColors[0];
    managerColors[9].r = 56;
    managerColors[9].g = 56;
    managerColors[9].b = 56;
    managerColors[10] = managerColors[0];
    managerColors[11] = managerColors[7];
    managerColors[12].r = 1;
    managerColors[12].g = 1;
    managerColors[12].b = 1;
    managerColors[13].r = (char)(managerColors[0].r * managerLight);
    managerColors[13].g = (char)(managerColors[0].g * managerLight);
    managerColors[13].b = (char)(managerColors[0].b * managerLight);
    managerColors[14].r = (char)(managerColors[0].r * managerDark);
    managerColors[14].g = (char)(managerColors[0].g * managerDark);
    managerColors[14].b = (char)(managerColors[0].b * managerDark);
    managerColors[15] = managerColors[7];
    managerColors[4] = managerColors[6];
    k.r = 100;
    k.g = 200;
    k.b = 255;
    p->Select(k);
    managerInk[24] = p->Current();
    k.r = 0;
    k.g = 175;
    k.b = 255;
    p->Select(k);
    managerInk[3] = p->Current();
    k.r = 0;
    k.g = 100;
    k.b = 165;
    p->Select(k);
    managerInk[19] = p->Current();
    k.r = 0;
    k.g = 0;
    k.b = 0;
    p->Select(k);
    managerInk[21] = p->Current();
    k.r = 4;
    k.g = 4;
    k.b = 4;
    p->Select(k);
    managerInk[18] = p->Current();
    k.r = 255;
    k.g = 0;
    k.b = 0;
    p->Select(k);
    managerInk[22] = p->Current();
    k.r = 0;
    k.g = 255;
    k.b = 0;
    p->Select(k);
    managerInk[17] = p->Current();
    k.r = 0;
    k.g = 0;
    k.b = 255;
    p->Select(k);
    managerInk[20] = p->Current();
    k.r = 0;
    k.g = 255;
    k.b = 255;
    p->Select(k);
    managerInk[23] = p->Current();
    k.r = 255;
    k.g = 0;
    k.b = 255;
    p->Select(k);
    managerInk[0] = p->Current();
    k.r = 255;
    k.g = 255;
    k.b = 0;
    p->Select(k);
    managerInk[2] = p->Current();
    k.r = 255;
    k.g = 255;
    k.b = 255;
    p->Select(k);
    managerInk[1] = p->Current();
    Enable(1);
    va0 = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4bc0dd
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void T1(int x)
    {
        t = x - 0 - 0 - 0;
        return;
    }
    void B2(int x)
    {
        b = x - 0 - 0 - 0;
        return;
    }
    void L3(int x)
    {
        l = x - 0 - 0;
        return;
    }
    void R4(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void R5(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void B6(int x)
    {
        b = x - 0;
        return;
    }
    void T7(int x)
    {
        t = x;
        return;
    }
    void B8(int x)
    {
        b = x;
        return;
    }
    void L(int x)
    {
        l = x;
        return;
    }
    void R(int x)
    {
        r = x;
        return;
    }
    void T(int x)
    {
        t = x;
        return;
    }
    void B(int x)
    {
        b = x;
        return;
    }
    void Size(int vl, int vt, int vr, int vb)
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
    TableRect *Intersect(TableRect *, TableRect);
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char b, g, r;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
    TableInk();
};
struct TablePort;
struct TableFont
{
    struct Face
    {
        char pad[9], height;
    } *face;
    int Width(char *);
    void Text(TablePort *, char *, int);
};
struct TablePort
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
    virtual TableInk Color(TableRGB);
    int pad, w, h, depth, pad2[3];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    char extra[36];
    int ink;
    void Set(int v)
    {
        ink = v;
        return;
    }
    void Line(int, int);
    void Blit(int, int, TablePort *, TableRect);
    void Gradient(TableRect, TableRGB, TableRGB, int);
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    int Depth()
    {
        return depth;
    }
    void Solid()
    {
        int old = mode - 0 - 0;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
    }
    TableRect Clip(TableRect e)
    {
        TableRect a = box;
        TableRect *b;
        TableRect c;
        TableRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        return a;
    }
};
struct PanelDisplay
{
    int gap[40];
    TableFont *font;
    TablePort *Lock(void *);
    void Unlock();
    int Check(int);
};
extern "C"
{
    extern PanelDisplay *panelDisplay;
    extern int panelBlack;
    int boxMagnitude(int);
}
struct PaintPanel
{
    int pad[5];
    TableRect box;
    int unused;
    char *title;
    char gap[36];
    TableRGB normal, colors[2], text, other[2], shadow;
    char more[43];
    int blend, spare[2];
    TableRect caption;
    char extra[28];
    int label;
    char space[5];
    TablePort *pattern;
    int tiled;
    char rest[32];
    int border;
    int Visible();
    void Border(TablePort *, TableRect, int, int);
    void Shade(TablePort *, TableRect);
    void Paint();
};
void PaintPanel::Paint()
{
    if (!Visible())
        return;
    TableRect a, b;
    TableRGB c, d;
    TablePort *e, *f;
    int g, h;
    TableRect i;
    int j, k;
    TableRect l;
    b = box;
    Field();
    a.l = a.t = a.r = a.b = 0;
    Field();
    e = panelDisplay->Lock(this);
    if (label)
    {
        Field();
        caption.T1((b.t - 0 - 0 - 0 - 0) + border);
        Field();
        Field();
        Field();
        caption.B2(panelDisplay->font->face->height + caption.t + border);
        Field();
        caption.L3((b.l - 0 - 0) + border);
        Field();
        caption.R4(b.r - border);
        c.r = 0;
        c.g = 0;
        c.b = 255;
        d.r = 100;
        d.g = 100;
        d.b = 255;
        a.l = 0;
        Field();
        Field();
        a.R5(boxMagnitude(caption.r - caption.l) + 1);
        a.t = 0;
        Field();
        Field();
        a.B6(boxMagnitude(caption.b - caption.t) + 1);
    }
    e->Solid();
    e->Color(normal);
    if (blend && e->Depth() > 15)
        e->Mode(5, 128);
    else
        e->Mode(0, -1);
    c.r = normal.r + 10;
    c.g = normal.g + 10;
    c.b = normal.b + 10;
    d.r = normal.r - 30;
    d.g = normal.g - 30;
    d.b = normal.b - 30;
    if (!pattern)
        e->Gradient(b, c, d, 8);
    else
    {
        f = pattern;
        Field();
        Field();
        j = (boxMagnitude(b.r - b.l) + 1) / f->w + 1;
        Field();
        Field();
        k = (boxMagnitude(b.b - b.t) + 1) / f->h + 1;
        if (!tiled)
            j = k = 1;
        g = 0;
        h = 0;
        Field();
        Field();
        i.Size(0, 0, f->w - 1, f->h - 1);
        for (h = 0; (h - 0) < k; h++)
            for (g = 0; (g - 0) < j; g++)
            {
                Field();
                Field();
                Field();
                Field();
                e->Blit(f->w * g + b.l, f->h * h + b.t, f, i);
            }
    }
    if (border)
    {
        Border(e, b, border, 1);
        l = caption;
        Field();
        l.T7(*(int *)&l.b);
        Field();
        l.B8(l.b + 1);
        Shade(e, l);
    }
    e->Set(panelBlack);
    Field();
    Field();
    e->Move((volatile int &)b.l, (volatile int &)b.t);
    Field();
    Field();
    e->Line(b.r, b.t);
    Field();
    Field();
    e->Line(b.r, b.b);
    Field();
    Field();
    e->Line(b.l, b.b);
    Field();
    Field();
    e->Line(b.l, b.t);
    if (title)
    {
        if (panelDisplay->Check(1))
        {
            e->Color(shadow);
            Field();
            Field();
            Field();
            Field();
            e->Move(caption.l + (boxMagnitude(caption.r - caption.l) + 1) / 2 - panelDisplay->font->Width(title) / 2u -
                        (-1),
                    caption.t + ((volatile int &)border) / 2 + 4);
            Field();
            panelDisplay->font->Text(e, title, 0);
        }
        e->Color(text);
        Field();
        Field();
        Field();
        Field();
        e->Move(caption.l + (boxMagnitude(caption.r - caption.l) + 1) / 2 - panelDisplay->font->Width(title) / 2u,
                caption.t + ((volatile int &)border) / 2 + 3);
        Field();
        panelDisplay->font->Text(e, title, 0);
    }
    panelDisplay->Unlock();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41c063
inline void Field()
{
    return;
}
struct ScoreRect
{
    int l, t, r, b;
    ScoreRect Inset(int v)
    {
        l += v;
        t += v;
        r -= v;
        b -= v;
        return *this;
    }
};
struct ScoreFont
{
    char pad[19];
    short height;
};
struct ScoreInk
{
    int value;
};
struct ScoreRGB
{
    char r, g, b;
};
struct ScorePort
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
    virtual ScoreInk Color(int, int, int);
    char pad[84];
    int mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more;
    ScoreFont *font;
    char gap[108];
    ScoreInk background;
    void Mode(int, int);
    void Fill(ScoreRect);
    void Text(int, int, char *);
    void SetFont(ScoreFont *v)
    {
        font = v;
        return;
    }
    void Back(int v)
    {
        background.value = v;
        return;
    }
    void Background(ScoreInk v)
    {
        background = v;
        return;
    }
    void Blend(int v)
    {
        int old = blend;
        blend = v;
        Mode(kind, -1);
        return;
    }
    void Solid(int v)
    {
        int old = mode;
        mode = v;
        return;
    }
};
struct ScoreDisplay
{
    int pad[7];
    ScorePort *screen;
    void Lock(void *);
    void Unlock();
};
extern "C"
{
    extern char scoreEnabled;
    extern ScoreDisplay *scoreDisplay;
    extern char *scoreNames[6];
    extern ScoreRGB scoreColors[12];
    extern char scoreFormat0[], scoreFormat1[], scoreFormat2[], scoreFormat3[];
    int sprintf(char *, char *, ...);
}
struct ScoreBoard
{
    char pad[136];
    int points, unused[3], moves, left, change, more, time, limit, bonus;
    ScoreRect rect;
    int gap;
    ScoreFont *font;
    int flags, label, value, space, previous, now;
    void Refresh();
    void Clock(ScorePort *, int, int, int);
    void Draw(ScorePort *, int);
};
void ScoreBoard::Draw(ScorePort *p, int mask)
{
    ScoreRGB *a;
    int b;
    char c[32];
    ScoreInk d;
    ScorePort *e;
    int f;
    char g, h;
    int i, j, k, m;
    ScoreFont *n;
    ScoreInk o;
    if (!(flags & 128))
        return;
    Field();
    if (scoreEnabled != 1)
        return;
    Field();
    n = p->font;
    o = p->background;
    Field();
    d = o;
    b = p->blend;
    Field();
    g = 0;
    Field();
    e = scoreDisplay->screen;
    p->SetFont(font);
    p->Mode(0, -1);
    p->Background(p->Color(0, 0, 0));
    p->Blend(0);
    i = rect.l;
    Field();
    j = rect.t;
    Field();
    m = font->height;
    if (mask & 2)
    {
        if ((p - 0) == e)
        {
            scoreDisplay->Lock(0);
            g = 1;
        }
        p->Solid(1);
        p->Color(0, 0, 0);
        p->Fill(rect);
        p->Solid(0);
        p->Color(0, 148, 252);
        p->Fill(rect.Inset(1));
        p->Fill(rect.Inset(1));
        rect.Inset(-2);
        j += 5;
        i += label;
        for (a = scoreColors, k = 0; k < 6; k++, a += 2)
        {
            if ((k == 1 || k == 2) && !(flags & 1))
                continue;
            if (k == 3 || k == 4)
            {
                if (!(flags & 2))
                    continue;
                if (flags & 64)
                    continue;
            }
            p->Color(a->r, a->g, a->b);
            p->Text(i, j, scoreNames[k]);
            j += m;
        }
    }
    h = 0;
    if (mask & 3)
        h = 1;
    else if (flags & 2)
    {
        f = now;
        if (f -= - -previous)
        {
            time += f;
            previous += f;
            if (time > 35999)
                time = 35999;
            if (limit > f)
                limit -= - -f;
            else
                limit = 0;
            h = 1;
        }
    }
    if (change)
    {
        moves += change;
        if (moves > 9999)
            moves = 9999;
        if (left > change)
            left -= - -change;
        else
            left = 0;
        change = 0;
        h = 1;
    }
    if (!h)
    {
        p->font = n;
        Field();
        p->Back((volatile int &)d.value);
        p->Blend(b);
        if (g)
            scoreDisplay->Unlock();
        return;
    }
    if (!g && (p - 0) == e)
    {
        scoreDisplay->Lock(0);
        g = 1;
    }
    Refresh();
    Field();
    i = rect.l + value;
    Field();
    j = rect.t + 5;
    sprintf(c, scoreFormat0, points);
    a = scoreColors + 1;
    p->Color(a->r, a->g, a->b);
    p->Text(i, j, c);
    j += m;
    if (flags & 1)
    {
        sprintf(c, scoreFormat1, moves);
        a = scoreColors + 3;
        p->Color(a->r, a->g, a->b);
        p->Text(i, j, c);
        j += m;
        sprintf(c, scoreFormat2, left);
        a = scoreColors + 5;
        p->Color(a->r, a->g, a->b);
        p->Text(i, j, c);
        j += m;
    }
    if ((flags & 2) && !(flags & 64))
    {
        a = scoreColors + 7;
        p->Color(a->r, a->g, a->b);
        Clock(p, i, j, time);
        j += m;
        a = scoreColors + 9;
        p->Color(a->r, a->g, a->b);
        Clock(p, i, j, limit);
        j += m;
    }
    sprintf(c, scoreFormat3, bonus + points);
    a = scoreColors + 11;
    p->Color(a->r, a->g, a->b);
    p->Text(i, j, c);
    p->font = n;
    Field();
    p->Back((volatile int &)d.value);
    p->Blend(b);
    if (g)
        scoreDisplay->Unlock();
    return;
}
#endif
