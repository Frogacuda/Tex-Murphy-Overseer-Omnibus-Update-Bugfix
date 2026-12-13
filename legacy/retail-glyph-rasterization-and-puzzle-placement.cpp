#pragma pack(1)
#if RETAIL_ROUTINE == 0x4b2c64
inline void Field()
{
    return;
}
struct GlyphRect
{
    int l, t, r, b;
};
struct GlyphPtr
{
    char *p;
};
struct GlyphMap
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
};
struct GlyphFont
{
    char pad[19];
    short height;
    char gap[3];
    unsigned short pos[256];
    char width[256], extra;
    GlyphMap *map;
    int Width(char *);
};
extern "C" unsigned strlen(char *);
struct GlyphCanvas
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
    virtual void v2();
    virtual GlyphPtr *Next(GlyphPtr *, char *, int);
    char pad[28];
    GlyphRect clip;
    char gap[28];
    int x, y, more[4];
    GlyphFont *font;
    char tail[40];
    int ink;
    void Line(int, int);
    void Text(char *, int);
};
void GlyphCanvas::Text(char *s, int accel)
{
    struct
    {
        GlyphPtr next, src, dst;
        int old, sy, sx, top, skip;
        char *mask;
        int rest;
        char *str;
        GlyphRect box;
        int n, under, height, ul, row, width, len, color, left, pen, rem;
        char *out;
        int unused;
    } f;
    f.old = ink;
    Field();
    f.pen = f.old;
    f.len = strlen(s);
    f.width = font->Width(s);
    f.height = font->height;
    f.top = 0;
    f.unused = 0;
    f.skip = 0;
    f.left = 0;
    f.under = -1;
    f.color = f.pen;
    f.box = clip;
    Field();
    Field();
    if (f.box.t > y)
    {
        Field();
        f.top = f.box.t - y;
    }
    Field();
    if (y + f.height - 1 > f.box.b)
    {
        Field();
        f.height = f.box.b - y + 1;
    }
    Field();
    if (f.box.l > x)
    {
        Field();
        f.left = f.box.l - x;
    }
    Field();
    if (x + f.width - 1 > f.box.r)
    {
        Field();
        f.width = f.box.r - x + 1;
    }
    for (f.row = f.top; f.row - 0 < f.height; f.row++)
    {
        f.out = At(&f.dst, x, y + f.row)->p;
        f.n = f.width;
        f.rest = f.width - f.n;
        f.rem = 0;
        f.str = s - 1;
        f.skip = f.left;
        while (f.n)
        {
            while (f.n)
            {
                if (!f.rem)
                {
                    f.str++;
                    if (accel && *f.str == 38)
                    {
                        f.str++;
                        if (f.under < 0)
                        {
                            f.under = f.width - f.n - f.rest + x;
                            f.ul = font->width[*f.str];
                        }
                    }
                    f.rem = font->width[*f.str];
                    f.mask = font->map->At(&f.src, font->pos[*f.str], f.row)->p;
                }
                if (*f.mask && !f.skip)
                    *(int *)f.out = f.color;
                else if (f.skip)
                    f.skip--;
                f.out += 4;
                f.mask++;
                f.n--;
                f.rem--;
            }
            f.n = f.rest;
            f.rest = 0;
            if (f.n)
                f.out = Next(&f.next, f.out, 0)->p;
        }
    }
    if (f.under > 0)
    {
        f.sx = x;
        f.sy = y;
        x = f.under;
        y += font->height - 1;
        Line(x + f.ul - 1, y);
        x = f.width - 0 + f.sx;
        y = f.sy;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4b54e7
inline void Field()
{
    return;
}
struct GlyphRect
{
    int l, t, r, b;
};
struct GlyphPtr
{
    char *p;
};
struct GlyphMap
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
};
struct GlyphFont
{
    char pad[19];
    short height;
    char gap[3];
    unsigned short pos[256];
    char width[256], extra;
    GlyphMap *map;
    int Width(char *);
};
extern "C" unsigned strlen(char *);
struct GlyphCanvas
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
    virtual void v2();
    virtual GlyphPtr *Next(GlyphPtr *, char *, int);
    char pad[28];
    GlyphRect clip;
    char gap[28];
    int x, y, more[4];
    GlyphFont *font;
    char tail[40];
    int ink;
    void Line(int, int);
    void Text16A(char *, int);
};
void GlyphCanvas::Text16A(char *s, int accel)
{
    struct
    {
        GlyphPtr next, src, dst;
        int old, sy, sx, top, skip;
        char *mask;
        int rest;
        char *str;
        GlyphRect box;
        int n, under, height, ul;
        short color, padding;
        int row, width, len, left, pen, rem;
        char *out;
        int unused;
    } f;
    f.old = ink;
    Field();
    f.pen = f.old;
    f.len = strlen(s);
    f.width = font->Width(s);
    f.height = font->height;
    f.top = 0;
    f.unused = 0;
    f.skip = 0;
    f.left = 0;
    f.under = -1;
    f.color = f.pen;
    f.box = clip;
    Field();
    Field();
    if (f.box.t > y)
    {
        Field();
        f.top = f.box.t - y;
    }
    Field();
    if (y + f.height - 1 > f.box.b)
    {
        Field();
        f.height = f.box.b - y + 1;
    }
    Field();
    if (f.box.l > x)
    {
        Field();
        f.left = f.box.l - x;
    }
    Field();
    if (x + f.width - 1 > f.box.r)
    {
        Field();
        f.width = f.box.r - x + 1;
    }
    for (f.row = f.top; f.height > f.row - 0; f.row++)
    {
        f.out = At(&f.dst, x, y + f.row)->p;
        f.n = f.width;
        f.rest = f.width - f.n;
        f.rem = 0;
        f.str = s - 1;
        f.skip = f.left;
        while (f.n)
        {
            while (f.n)
            {
                if (!f.rem)
                {
                    f.str++;
                    if (accel && *f.str == 38)
                    {
                        f.str++;
                        if (f.under < 0)
                        {
                            f.under = f.width - f.n - f.rest + x;
                            f.ul = font->width[*f.str];
                        }
                    }
                    f.rem = font->width[*f.str];
                    f.mask = font->map->At(&f.src, font->pos[*f.str], f.row)->p;
                }
                if (*f.mask && !f.skip)
                    *(short *)f.out = f.color;
                else if (f.skip)
                    f.skip--;
                f.out += 2;
                f.mask++;
                f.n--;
                f.rem--;
            }
            f.n = f.rest;
            f.rest = 0;
            if (f.n)
                f.out = Next(&f.next, f.out, 0)->p;
        }
    }
    if (f.under > 0)
    {
        f.sx = x;
        f.sy = y;
        x = f.under;
        y += font->height - 1;
        Line(x + f.ul - 1, y);
        x = f.width - 0 + f.sx;
        y = f.sy;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4b4725
inline void Field()
{
    return;
}
struct GlyphRect
{
    int l, t, r, b;
};
struct GlyphPtr
{
    char *p;
};
struct GlyphMap
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
};
struct GlyphFont
{
    char pad[19];
    short height;
    char gap[3];
    unsigned short pos[256];
    char width[256], extra;
    GlyphMap *map;
    int Width(char *);
};
extern "C" unsigned strlen(char *);
struct GlyphCanvas
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
    virtual void v2();
    virtual GlyphPtr *Next(GlyphPtr *, char *, int);
    char pad[28];
    GlyphRect clip;
    char gap[28];
    int x, y, more[4];
    GlyphFont *font;
    char tail[40];
    int ink;
    void Line(int, int);
    void Text16B(char *, int);
};
void GlyphCanvas::Text16B(char *s, int accel)
{
    struct
    {
        GlyphPtr next, src, dst;
        int old, sy, sx, top, skip;
        char *mask;
        int rest;
        char *str;
        GlyphRect box;
        int n, under, height, ul;
        short color, padding;
        int row, width, len, left, pen, rem;
        char *out;
        int unused;
    } f;
    if (!font)
        return;
    f.old = ink;
    Field();
    f.pen = f.old;
    f.len = strlen(s);
    f.width = font->Width(s);
    f.height = font->height;
    f.top = 0;
    f.unused = 0;
    f.skip = 0;
    f.left = 0;
    f.under = -1;
    f.color = f.pen;
    f.box = clip;
    Field();
    Field();
    if (f.box.t > y)
    {
        Field();
        f.top = f.box.t - y;
    }
    Field();
    if (y + f.height - 1 > f.box.b)
    {
        Field();
        f.height = f.box.b - y + 1;
    }
    Field();
    if (f.box.l > x)
    {
        Field();
        f.left = f.box.l - x;
    }
    Field();
    if (x + f.width - 1 > f.box.r)
    {
        Field();
        f.width = f.box.r - x + 1;
    }
    for (f.row = f.top; f.height > f.row - 0; f.row++)
    {
        f.out = At(&f.dst, x, y + f.row)->p;
        f.n = f.width;
        f.rest = f.width - f.n;
        f.rem = 0;
        f.str = s - 1;
        f.skip = f.left;
        while (f.n)
        {
            while (f.n)
            {
                if (!f.rem)
                {
                    f.str++;
                    if (accel && *f.str == 38)
                    {
                        f.str++;
                        if (f.under < 0)
                        {
                            f.under = f.width - f.n - f.rest + x;
                            f.ul = font->width[*f.str];
                        }
                    }
                    f.rem = font->width[*f.str];
                    f.mask = font->map->At(&f.src, font->pos[*f.str], f.row)->p;
                }
                if (*f.mask && !f.skip)
                    *(short *)f.out = f.color;
                else if (f.skip)
                    f.skip--;
                f.out += 2;
                f.mask++;
                f.n--;
                f.rem--;
            }
            f.n = f.rest;
            f.rest = 0;
            if (f.n)
                f.out = Next(&f.next, f.out, 0)->p;
        }
    }
    if (f.under > 0)
    {
        f.sx = x;
        f.sy = y;
        x = f.under;
        y += font->height - 1;
        Line(x + f.ul - 1, y);
        x = f.width - 0 + f.sx;
        y = f.sy;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4b38c3
inline void Field()
{
    return;
}
struct GlyphRect
{
    int l, t, r, b;
};
struct GlyphPtr
{
    char *p;
};
struct GlyphMap
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
};
struct GlyphFont
{
    char pad[19];
    short height;
    char gap[3];
    unsigned short pos[256];
    char width[256], extra;
    GlyphMap *map;
    int Width(char *);
};
extern "C" unsigned strlen(char *);
struct GlyphCanvas
{
    virtual void v0();
    virtual GlyphPtr *At(GlyphPtr *, int, int);
    virtual void v2();
    virtual GlyphPtr *Next(GlyphPtr *, char *, int);
    char pad[28];
    GlyphRect clip;
    char gap[28];
    int x, y, more[4];
    GlyphFont *font;
    char tail[40];
    int ink;
    void Line(int, int);
    void Text24(char *, int);
};
void GlyphCanvas::Text24(char *s, int accel)
{
    struct
    {
        GlyphPtr next, src, dst;
        int old, sy, sx, top, skip;
        char *mask;
        int rest;
        char *str;
        GlyphRect box;
        int n, under, height, ul, row;
        char green, pad[3];
        int width, len, left;
        union {
            int pen;
            char rgb[4];
        };
        char red, pad2[3], blue, pad3[3];
        int rem;
        char *out;
        int unused;
    } f;
    f.old = ink;
    Field();
    f.pen = f.old;
    f.len = strlen(s);
    f.width = font->Width(s);
    f.height = font->height;
    f.top = 0;
    f.unused = 0;
    f.skip = 0;
    f.left = 0;
    f.under = -1;
    f.red = f.rgb[2];
    f.green = f.rgb[1];
    f.blue = f.rgb[0];
    f.box = clip;
    Field();
    Field();
    if (f.box.t > y)
    {
        Field();
        f.top = f.box.t - y;
    }
    Field();
    if (y + f.height - 1 > f.box.b)
    {
        Field();
        f.height = f.box.b - y + 1;
    }
    Field();
    if (f.box.l > x)
    {
        Field();
        f.left = f.box.l - x;
    }
    Field();
    if (x + f.width - 1 > f.box.r)
    {
        Field();
        f.width = f.box.r - x + 1;
    }
    for (f.row = f.top; f.height > f.row - 0; f.row++)
    {
        f.out = At(&f.dst, x, y + f.row)->p;
        f.n = f.width;
        f.rest = f.width - f.n;
        f.rem = 0;
        f.str = s - 1;
        f.skip = f.left;
        while (f.n)
        {
            while (f.n)
            {
                if (!f.rem)
                {
                    f.str++;
                    if (accel && *f.str == 38)
                    {
                        f.str++;
                        if (f.under < 0)
                        {
                            f.under = f.width - f.n - f.rest + x;
                            f.ul = font->width[*f.str];
                        }
                    }
                    f.rem = font->width[*f.str];
                    f.mask = font->map->At(&f.src, font->pos[*f.str], f.row)->p;
                }
                if (*f.mask && !f.skip)
                {
                    f.out[0] = f.blue;
                    f.out[1] = f.green;
                    f.out[2] = f.red;
                }
                else if (f.skip)
                    f.skip--;
                f.out += 3;
                f.mask++;
                f.n--;
                f.rem--;
            }
            f.n = f.rest;
            f.rest = 0;
            if (f.n)
                f.out = Next(&f.next, f.out, 0)->p;
        }
    }
    if (f.under > 0)
    {
        f.sx = x;
        f.sy = y;
        x = f.under;
        y += font->height - 1;
        Line(x + f.ul - 1, y);
        x = f.width - 0 + f.sx;
        y = f.sy;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4899a2
inline void Field()
{
    return;
}
struct PassInk
{
    char b, g, r;
};
struct PassButton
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
    virtual void Refresh();
    char pad[32];
    int id;
};
extern "C"
{
    extern char codeSolved;
    void LeverDelay(int, int);
    int padCompare(char *, char *);
    void *memset(void *, int, unsigned);
}
struct PassPanel
{
    char pad[273], answer[172];
    PassButton *field;
    char gap[0x4df - 449];
    int font, extra, pos;
    char text[21];
    int index, more[4], yes, no;
    void End(int);
    void Draw(PassButton *, int, int, PassInk *, int);
    void Erase(PassButton *);
    void Message(PassButton *, int);
};
void PassPanel::Message(PassButton *p, int msg)
{
    int a;
    PassInk b;
    int c, d;
    b.r = 255;
    b.g = 0;
    b.b = 0;
    d = p->id;
    Field();
    switch (d)
    {
    case 1:
    case 2:
        if (msg == 100)
            End(0);
        break;
    case 2227:
        pos = 0;
        if (!padCompare(answer, text))
        {
            if (yes >= 0)
            {
                Draw(field, yes, font, &b, 0);
                LeverDelay(2000, 2);
            }
            codeSolved = 1;
            Field();
            End(0);
            break;
        }
        else if (no >= 0)
        {
            Draw(field, no, font, &b, 0);
            LeverDelay(170, 2);
            for (c = 0; c < 6; c++)
            {
                Erase(field);
                LeverDelay(170, 2);
                Draw(field, no, font, &b, 0);
                LeverDelay(170, 2);
            }
        }
    case 2226:
        pos = 0;
        memset(text, 0, 21);
        Erase(field);
        index = 0;
        break;
    default:
        a = d - 2200;
        if (a < 0 || a > 25)
            break;
        if (pos < 19)
        {
            text[pos] = a + 65;
            pos++;
            field->Refresh();
        }
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x487992
inline void Field()
{
    return;
}
extern "C"
{
    int boxMagnitude(int);
    int abs(int);
    void *memcpy(void *, const void *, unsigned);
}
struct SnapRect
{
    int l, t, r, b;
};
struct SnapPiece
{
    int pad[2];
    SnapRect box;
    int x, y;
    char id, tail[25];
};
struct SnapBoard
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
    virtual void Snap(SnapPiece *);
    char pad[273];
    int dist, n;
    char gap[31];
    short coords[512];
    int spare[2];
    SnapPiece *active;
    SnapPiece pieces[1];
    void Apply();
    void Settle();
};
void SnapBoard::Settle()
{
    SnapPiece *a;
    int b;
    short *c, d[512];
    int e, f, g, h;
    SnapRect *i;
    if (!active)
        return;
    Snap(active);
    Field();
    i = &active->box;
    Field();
    g = active->x - active->box.l - (boxMagnitude(i->r - i->l) + 1) / 2;
    Field();
    h = active->y - active->box.b;
    if (dist < abs(g) || dist < abs(h))
        return;
    memcpy(d, coords, 1024);
    b = dist;
    while (1)
    {
        f = 1;
        a = pieces;
        for (e = 0; n > e; e++, a++)
        {
            if (active == a)
                continue;
            Field();
            Field();
            g = active->x - a->box.l - (boxMagnitude(a->box.r - a->box.l) + 1) / 2;
            Field();
            h = active->y - a->box.b;
            if (!g && !h)
            {
                f = 0;
                break;
            }
        }
        if (f)
        {
            Apply();
            memcpy(coords, d, 1024);
            dist = b;
            break;
        }
        c = coords + active->id * 2;
        *c++ = -1000;
        *c++ = -1000;
        dist = 1000;
        Snap(active);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46d9d6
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
struct SheetOps;
struct ClipSheet
{
    int Height()
    {
        return h;
    }
    SheetOps *ops;
    int unused, w, h, more[4];
    Rect box, clip;
    void Mode(int, int);
    void Draw(int, int, ClipSheet *, Rect);
};
struct SheetOps
{
    void *pad[7];
    ClipSheet *(ClipSheet::*Make)(int, int);
    void (ClipSheet::*Release)(int);
};
struct ClipHost
{
    int pad[7];
    ClipSheet *screen;
};
struct ClipSprite
{
    int pad[41];
    ClipSheet *img;
};
extern "C" ClipHost *clipHost;
struct SavedClip
{
    char ok, ready, active;
    int x, y, w, h, gap[4];
    ClipSprite *item;
    ClipSheet *src, *back;
    int Save(int);
};
int SavedClip::Save(int reuse)
{
    Rect a;
    ClipSheet *b, *c, *d;
    SheetOps *e;
    int f, g, h, i;
    ClipSheet *j;
    ClipSprite *k;
    Rect l;
    int m, n;
    ClipSheet *o;
    if (!ok)
        return 0;
    ready = 0;
    active = 0;
    if (!reuse)
    {
        if (back)
        {
            Field();
            if (back->w != w || back->Height() != this->h)
            {
                c = back;
                b = c;
                if (b)
                {
                    (b->*b->ops->Release)(1);
                    Field();
                }
                back = 0;
            }
        }
        if (!back)
        {
            d = clipHost->screen;
            Field();
            e = d->ops;
            back = (d->*e->Make)(w, this->h);
        }
        if (!back)
            return 0;
        a.l = a.t = a.r = a.b = 0;
        Field();
        back->Mode(0, -1);
        f = y;
        a.t = f;
        Field();
        g = x;
        a.l = g;
        Field();
        h = x + w;
        a.r = h;
        Field();
        i = y + this->h;
        a.b = i;
        Field();
        Field();
        o = clipHost->screen;
        m = o->h - 1;
        n = o->w - 1;
        l.Set(0, 0, n, m);
        o->clip = l;
        o->box = o->clip;
        Field();
        back->Draw(0, 0, src, a);
    }
    if (back)
    {
        j = back;
        k = item;
        k->img = j;
        Field();
    }
    ready = 1;
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x416aac
extern "C" void *memset(void *, int, unsigned);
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
extern "C" int boxMagnitude(int);
struct Block
{
    int pad[2];
    Rect box;
    char tail[34];
};
struct BlockBoard
{
    char gap[0x548];
    Block blocks[56];
    char pad[19];
    signed char cells[4][8];
    void Start(int);
    void Mark(Block *, Rect *);
    int Wide(Block *, int, int);
    int Small(Block *, int, int);
    int Scan(int);
};
int BlockBoard::Wide(Block *p, int y, int x)
{
    int a, b;
    signed char *c;
    int d, e;
    char f;
    signed char g, h[5];
    int i, j;
    signed char k, l[5];
    Field();
    d = (boxMagnitude(p->box.r - p->box.l) + 1) / 60;
    if (y == 0)
        memset(h, 99, 5);
    else
        for (i = 0; i < d * 1; i++)
            h[i] = cells[y - 1][x + i];
    for (i = 0; i < d * 1; i++)
        l[i] = cells[y + 1][x + i];
    f = 0;
    c = l;
    for (j = 0; j < d * 1; j++)
    {
        if (*c++ != -1)
        {
            if (d & 1)
            {
                e = (d - 1) / 2;
                if (j < e * 1)
                    f |= 1;
                else if (j > e * 1)
                    f |= 4;
                else
                    f |= 2;
            }
            else
            {
                if ((d - 1) / 2 > j)
                    f |= 1;
                if ((d - 1) / 2 >= j)
                    f |= 3;
                if ((d + 1) / 2 < j)
                    f |= 4;
                if ((d + 1) / 2 <= j)
                    f |= 6;
            }
        }
    }
    if (!f)
        return 0;
    if (f & 2)
        return 1;
    if ((f & 5) == 5)
        return 1;
    if (!x)
        k = 99;
    else
        k = cells[y][x - 1];
    if (x + d >= 8)
        g = 99;
    else
        g = cells[y][x + d];
    if (k != -1 && g != -1)
        return 1;
    if (f & 1)
        b = 1;
    else
        b = -1;
    a = 0;
    c = l;
    for (j = 0; j < d * 1; j++)
    {
        if (*c++ >= 0 && (h[j] >= 0 || h[j - 0 + b] >= 0))
        {
            a = 1;
            break;
        }
    }
    return a;
}
#endif

#if RETAIL_ROUTINE == 0x4336c1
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
extern "C" int abs(int);
struct FlipImage
{
    int pad[2], w, h;
    void Resize(int, int);
    void Turn(FlipImage *, int);
};
struct FlipPoint
{
    int x, y;
};
struct FlipPiece
{
    int id;
    FlipImage *img;
    Rect box;
    char gap[9], dir, pad[4];
    FlipImage *images[2];
    char count, idx, dirs[2];
};
struct FlipBoard
{
    char pad[265];
    FlipImage *temp;
    char gap[0x10c0 - 269];
    int w, h, notify;
    void Update(FlipPiece *);
    void Flip(FlipPiece *, int, int);
};
void FlipBoard::Flip(FlipPiece *p, int angle, int adjust)
{
    FlipPoint a;
    int b, c, d, e, f, g, i, j, k;
    Rect l;
    FlipPoint m;
    a.x = a.y = 0;
    Field();
    p->idx = angle % p->count;
    p->img = p->images[p->idx];
    p->dir = p->dirs[p->idx];
    i = angle - p->dir;
    c = i;
    if (c < 0)
        c += 8;
    else if (i > 0)
        i -= 8;
    if (abs(i) < c)
        k = -1;
    else
        k = 1;
    f = (abs(i) < c ? abs(i) : c) / 2;
    if (f)
    {
        b = p->img->w;
        Field();
        g = p->img->h;
        Field();
        Field();
        Field();
        if (temp->w * temp->h < g * b)
            temp->Resize(b, g);
    }
    for (e = 0; f - 0 > e; e++)
        p->img->Turn(temp, k);
    e = p->dirs[p->idx];
    p->dirs[p->idx] = (k * (f - 0) * 2 + e) & 7;
    p->dir = angle;
    Field();
    Field();
    d = p->img->w + p->box.l - 1;
    Field();
    Field();
    j = p->box.t - 0 - 0 - 0 + p->img->h - 1;
    p->box.r = d;
    Field();
    p->box.b = j;
    Field();
    if (!adjust)
        return;
    Field();
    a.x = d - w;
    if (a.x < 0)
        a.x = 0;
    Field();
    a.y = j - h;
    if (a.y < 0)
        a.y = 0;
    m = a;
    p->box.l -= -(-m.x);
    p->box.t -= -(-m.y);
    p->box.r -= -(-m.x);
    p->box.b -= -(-m.y);
    l = p->box;
    Field();
    if (notify)
        Update(p);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x478495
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
struct CursorView
{
    char pad[144];
    int mode, gap[35], active, extra[4], left, top, w, h, lastX, lastY;
    void Base(int);
    int CanShow()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    void Show(int);
    void Paint(Canvas *a, int b, int c)
    {
        Rect e;
        int f, g, h, i;
        Shade j;
        int k, l, m, n;
        struct
        {
            CursorArt *art;
            int r, t;
        } o;
        Field();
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
            a->Draw(b - o.art->x, c - o.art->y, o.art->img, e);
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
void CursorView::Show(int flag)
{
    Canvas *a;
    int b, c;
    if (flag)
    {
        Base(1);
        if (CanShow())
        {
            if (active)
            {
                b = lastX;
                c = lastY;
            }
            else
            {
                b = left;
                c = top;
            }
            a = graphicsWinMan->BeginPaint(0);
            Paint(a, b, c);
            graphicsWinMan->EndPaint();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44cb4b
inline void Field()
{
    return;
}
struct PointResources
{
    char *Get(int, char *, int);
};
struct PointWindow
{
    int Ask(char *, char *, int);
};
struct PointHost
{
    int pad;
    PointWindow *window;
};
extern "C"
{
    extern PointHost *pointHost;
    extern PointResources *pointResources;
    extern short earnedPoints, availablePoints;
    extern char doubleCost, pointsDirty, *costText, *pointsText, pointsTitle[];
    char *strchr(char *, int);
    char *_itoa(int, char *, int);
    void *memset(void *, int, unsigned);
}
struct PointScript
{
    int pad[4];
    char *base;
    unsigned short *cursor;
    short Read();
    void Buy();
};
void PointScript::Buy()
{
    char *a;
    short b;
    char *c, d[12], e[100];
    short f;
    char *g;
    int h;
    short i, j;
    f = earnedPoints;
    Field();
    i = Read();
    if (f - 0 >= i)
    {
        cursor = (unsigned short *)(base + *cursor);
        Field();
    }
    else
    {
        b = i - f;
        h = b % 500;
        if (h)
            b = 500 - h + b;
        Field();
        if (doubleCost == 1)
            j = b * 2;
        else
            j = b;
        g = pointResources->Get(8, e, 100);
        if (!costText)
        {
            costText = strchr(g, 42);
            if (costText)
            {
                pointsText = strchr(costText + 1, 42);
                if (!pointsText)
                    pointsText = g + 10;
            }
            else
                costText = g;
        }
        memset(costText, 32, 4);
        memset(pointsText, 32, 4);
        _itoa(j, d, 10);
        c = costText;
        for (a = d; *a; a++)
            *c++ = *a;
        _itoa(b, d, 10);
        c = pointsText;
        for (a = d; *a; a++)
            *c++ = *a;
        Field();
        if (pointHost->window->Ask(g, pointsTitle, 4) == 6)
        {
            availablePoints = availablePoints - 0 - 0 + (short)(0 - j);
            pointsDirty = 1;
            Field();
            earnedPoints = (unsigned short)earnedPoints - 0 - 0 + b;
            pointsDirty = 1;
            Field();
        }
        Field();
        if (earnedPoints - 0 >= i)
        {
            cursor = (unsigned short *)(base + *cursor);
            Field();
        }
        else
        {
            cursor++;
            Field();
        }
    }
    return;
}
#endif
