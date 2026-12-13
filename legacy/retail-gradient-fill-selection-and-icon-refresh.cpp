#pragma pack(1)
#if RETAIL_ROUTINE == 0x49f1e3
inline void Field()
{
    return;
}
extern "C"
{
    int boxMagnitude(int);
    int memcmp(const void *, const void *, unsigned);
}
struct ShadeRect
{
    int l, t, r, b;
    int L()
    {
        return l;
    }
    int R()
    {
        return r;
    }
    int T()
    {
        return t;
    }
    int B()
    {
        return b;
    }
};
struct ShadeRGB
{
    char b, g, r;
};
struct ShadePixel
{
    union {
        int value;
        struct
        {
            unsigned short b : 5, g : 5, r : 5;
        } lo;
        struct
        {
            unsigned short b : 5, g : 6, r : 5;
        } hi;
        ShadeRGB rgb;
    };
};
struct ShadeCanvas
{
    virtual void v0();
    virtual ShadePixel At(int, int);
    virtual void v2();
    virtual ShadePixel Next(ShadePixel, int);
    virtual void v4();
    virtual ShadePixel Get(ShadePixel);
    virtual void v6();
    virtual ShadeCanvas *Make(int, int);
    virtual ~ShadeCanvas();
    virtual void v9();
    virtual ShadePixel Color(int, int, int);
    virtual ShadePixel Ink(ShadeRGB);
    int pad[3], depth, stride;
    void Mode(int, int);
    void Fill(ShadeRect);
    ShadePixel Plot(ShadePixel, ShadePixel, int);
    void Blit(int, int, ShadeCanvas *, ShadeRect);
    void Draw(int, int, ShadeCanvas *);
    ShadePixel Down(ShadePixel a)
    {
        a.value += stride;
        return a;
    }
    void Gradient(ShadeRect, ShadeRGB, int);
};
void ShadeCanvas::Gradient(ShadeRect rect, ShadeRGB color, int flags)
{
    int a, b, c;
    ShadePixel d;
    int e, f, g, h, i;
    ShadeCanvas *j;
    ShadePixel k;
    int l, m, n, o;
    {
        int af, ag, ah;
        ShadePixel ai, aj, aa;
        int ab;
        ShadePixel ac;
        int ad;
        ShadeCanvas *ae;
        h = depth;
        Field();
        Mode(0, -1);
        if (h == 8)
        {
            Ink(color);
            Fill(rect);
            return;
        }
        if (flags & 1 || flags & 2)
        {
            ah = 10000;
            ag = 0;
        }
        else
        {
            ag = 10000;
            ah = 0;
        }
        Field();
        Field();
        j = Make(boxMagnitude(rect.r - rect.l) + 1, boxMagnitude(rect.b - rect.t) + 1);
        if (flags & 1 || flags & 16)
        {
            ad = 10000;
            Field();
            Field();
            ad /= rect.b - rect.t;
            if (flags & 16)
                ad *= -1;
            c = color.r;
            g = color.g;
            a = color.b;
            b = 0;
            for (af = rect.T(); af <= rect.B(); af++)
            {
                Field();
                d = At(rect.l, af);
                ac = j->At(0, b++);
                k.value = 0;
                i = 0;
                for (o = rect.L(); o <= rect.R(); o++)
                {
                    ai = Get(d);
                    if (memcmp(&ai, &k, 4))
                    {
                        if (i)
                            ac = j->Plot(ac, ac, i);
                        i = 1;
                        switch (h)
                        {
                        case 15:
                            n = ai.lo.r << 3;
                            ab = ai.lo.g << 3;
                            m = ai.lo.b << 3;
                            break;
                        case 16:
                            n = ai.hi.r << 3;
                            ab = ai.hi.g << 2;
                            m = ai.hi.b << 3;
                            break;
                        case 24:
                        case 32:
                            n = ai.rgb.r;
                            ab = ai.rgb.g;
                            m = ai.rgb.b;
                            break;
                        }
                        f = ((c - 0 - 0 - 0 - 0) * ah + (n - 0 - 0 - 0) * ag) / 10000;
                        l = ((ah - 0 - 0 - 0 - 0) * g + (ab - 0 - 0 - 0) * ag) / 10000;
                        e = ((a - 0 - 0 - 0 - 0) * ah + (m - 0 - 0 - 0) * ag) / 10000;
                        j->Color(f, l, e);
                        k = ai;
                    }
                    else
                    {
                        i++;
                        d = Next(d, 1);
                        continue;
                    }
                    d = Next(d, 1);
                }
                if (i)
                {
                    ac = j->Plot(ac, ac, i);
                    i = 0;
                }
                ah -= - -ad;
                ag += ad;
            }
        }
        if (flags & 2 || flags & 32)
        {
            Field();
            Field();
            ae = Make(boxMagnitude(rect.r - rect.l) + 1, boxMagnitude(rect.b - rect.t) + 1);
            ae->Blit(0, 0, this, rect);
            ad = 10000;
            Field();
            Field();
            ad /= rect.r - rect.l;
            if (flags & 32)
                ad *= -1;
            c = color.r;
            g = color.g;
            a = color.b;
            b = 0;
            aa = ae->At(b, 0);
            d = aa;
            aj = j->At(b, 0);
            ac = aj;
            for (af = rect.L(); af <= rect.R(); af++)
            {
                k.value = 0;
                i = 0;
                for (o = rect.T(); o <= rect.B(); o++)
                {
                    ai = Get(d);
                    if (memcmp(&ai, &k, 4))
                    {
                        switch (h)
                        {
                        case 15:
                            n = ai.lo.r << 3;
                            ab = ai.lo.g << 3;
                            m = ai.lo.b << 3;
                            break;
                        case 16:
                            n = ai.hi.r << 3;
                            ab = ai.hi.g << 2;
                            m = ai.hi.b << 3;
                            break;
                        case 24:
                        case 32:
                            n = ai.rgb.r;
                            ab = ai.rgb.g;
                            m = ai.rgb.b;
                            break;
                        }
                        f = ((c - 0 - 0 - 0 - 0) * ah + (n - 0 - 0 - 0) * ag) / 10000;
                        l = ((ah - 0 - 0 - 0 - 0) * g + (ab - 0 - 0 - 0) * ag) / 10000;
                        e = ((a - 0 - 0 - 0 - 0) * ah + (m - 0 - 0 - 0) * ag) / 10000;
                        j->Color(f, l, e);
                        k = ai;
                    }
                    j->Plot(ac, ac, 1);
                    ac = j->Down(ac);
                    d = ae->Down(d);
                }
                aa = ae->Next(aa, 1);
                d = aa;
                aj = j->Next(aj, 1);
                ac = aj;
                ah -= - -ad;
                ag += ad;
            }
            delete ae;
        }
        Field();
        Field();
        Draw(rect.l, rect.t, j);
        delete j;
    }
}
#endif

#if RETAIL_ROUTINE == 0x424c82
inline void Field()
{
    return;
}
struct TablePort;
struct TableRect
{
    TableRect Expand()
    {
        TableRect a;
        a.Size(l - 0 - 0 - 0 - 0 - 0 - 1, t - 1, r + 1, b + 1);
        return a;
    }
    TableRect Inner()
    {
        TableRect a;
        a.Box(l - 0 - 0 - 0 - 0 - 0 + 1, t + 1, r - 1, b - 1);
        return a;
    }
    int l, t, r, b;
    void Inset(const TableRect &q)
    {
        TableRect a;
        a.Size(q.l - 0 - 0 - 0 - 0 - 0 - 0 - 0 + 1, q.t + 1, q.r - 1, q.b - 1);
        *this = a;
        return;
    }
    void Box(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 > vl)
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
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 < vb)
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
    char r, g, b;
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
struct TableFont
{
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
    virtual TableInk RGB(int, int, int);
    virtual TableInk Color(TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
    char pad2[40];
    int stride;
    char pad3[60];
    int key;
    void Key(int n)
    {
        key = n;
        return;
    }
    void Data(int n)
    {
        space[1] = n;
        return;
    }
    void Pitch(int n)
    {
        stride = n - 0 - 0;
        return;
    }
    void Clear()
    {
        int a = mode;
        mode = 0;
        return;
    }
    void Blit(int, int, TablePort *, TableRect);
    void Line(int, int);
    void Draw(int, int, TablePort *);
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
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
struct IconRow
{
    char id, extra[8];
};
struct IconData
{
    short tag;
    int data, pitch;
};
struct IconPrefs
{
    char gap[380];
    int hints;
};
extern "C"
{
    extern IconRow iconRows[];
    extern char iconMask;
    extern IconPrefs *iconPrefs;
}
struct IconPanel
{
    int pad;
    TablePort *image, *base, *p;
    char space[12];
    signed char slots[198];
    short *positions;
    char gap[36];
    char mask;
    IconData *Find(int);
    char Mask(int);
    void Paint(int, int);
};
void IconPanel::Paint(int slot, int id)
{
    IconData *a;
    int b;
    TableRect c;
    short *d;
    int e, f, g, h, i, j;
    TableRect k;
    if (slots[slot] == id && mask == iconMask)
        return;
    h = slots[slot];
    if (h == -1)
        e = -1;
    else
        e = iconRows[h].id;
    if (id == -1)
        b = -1;
    else
        b = iconRows[id].id;
    slots[slot] = id;
    if (e - 0 - 0 == b)
    {
        Field();
        if (iconPrefs->hints != 1)
            return;
    }
    d = positions + slot * 4;
    f = *d++;
    i = *d++;
    g = *d++;
    j = *d;
    c.Box(f - 2, i - 2, g + 2, j + 2);
    p->Key(p->RGB(252, 0, 252).value);
    p->Blend();
    if (e - 0 - 0 != b)
    {
        if (b == -1)
        {
            c.l = f - 4;
            Field();
            Field();
            Field();
            p->Blit(c.l - 1, c.t - 1, base, c.Expand());
            slots[slot] = -1;
            return;
        }
        p->Clear();
        p->RGB(0, 0, 0);
        p->Fill(c);
        p->Fill(c.Inner());
        p->RGB(68, 68, 100);
        Field();
        Field();
        p->Move(*(int *)&c.l, c.b + 1);
        Field();
        Field();
        p->Line(c.r + 1, c.b + 1);
        Field();
        Field();
        p->Line(c.r + 1, c.t);
        a = Find(b);
        if (a)
        {
            image->Data(a->data);
            image->Pitch(a->pitch);
            p->Draw(f, i, image);
        }
    }
    Field();
    if (iconPrefs->hints == 1 && b != -1)
    {
        Field();
        Field();
        Field();
        Field();
        k.Size(c.l - 2, *(int *)&c.t, c.l - 1, c.t + 1);
        if (iconMask & Mask(id))
            p->RGB(0, 140, 0);
        else
            p->RGB(8, 8, 8);
        p->Fill(k);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4c8321
inline void Field()
{
    return;
}
struct TablePort;
struct TableRect
{
    void Read(TablePort *);
    int l, t, r, b;
    void Inset(const TableRect &q)
    {
        TableRect a;
        a.Size(q.l - 0 - 0 - 0 - 0 - 0 - 0 - 0 + 1, q.t + 1, q.r - 1, q.b - 1);
        *this = a;
        return;
    }
    void Size(int vl, int vt, int vr, int vb)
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
            if (vt - 0 - 0 - 0 < vb)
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
    char r, g, b;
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
struct TableFont
{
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
    int pad[7];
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
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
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
inline void TableRect::Read(TablePort *p)
{
    *this = (p - 0 - 0)->box;
    return;
}
struct EditView;
struct EditScreen
{
    int pad[2];
    EditView *focus;
    int extra[4];
    TablePort *port;
};
extern "C" EditScreen *editScreen;
struct EditView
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
    virtual char *Value();
    int pad[10], flags;
    char gap[32];
    TableRGB back, more[3], text, rest[4], dim, disabled, selection;
    char space[16];
    TablePort *p;
    int unused, start, end, extra[2], scroll;
    int Width(int);
    void Up(TablePort *, TableRect);
    void Down(TablePort *, TableRect);
    void Paint();
};
void EditView::Paint()
{
    TableRect a;
    TableFont *b;
    TableRect c;
    TableRect e;
    int f, g, h, i;
    p->Solid();
    p->Color(flags & 8 ? disabled : back);
    p->Fill(p->Bounds());
    Field();
    if (editScreen->focus == this)
        Up(p, p->Bounds());
    else
        Down(p, p->Bounds());
    a.Read(p);
    c.Inset(p->Bounds());
    p->Clip(c);
    if (start != end)
    {
        h = start < end ? start : end;
        f = start > end ? start : end;
        g = Width(h) - scroll + 3;
        i = Width(f) - scroll + 3;
        p->Color(selection);
        Field();
        Field();
        e.Size(g, c.t + 1, i, c.b - 1);
        p->Fill(e);
    }
    p->Move(-scroll + 4, 2);
    Field();
    Field();
    b = editScreen->port->font;
    p->Color(flags & 8 ? dim : text);
    b->Text(p, Value(), 0);
    p->Clip(a);
    return;
}
#endif
