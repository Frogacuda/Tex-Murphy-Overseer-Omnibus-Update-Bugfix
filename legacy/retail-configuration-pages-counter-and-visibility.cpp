#pragma pack(1)
#if RETAIL_ROUTINE == 0x49cba6
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (0)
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
extern "C" void *memcpy(void *, const void *, unsigned);
struct PortPair
{
    int x, y;
};
extern "C"
{
    extern char surfaceSwap, surfaceShift;
}
struct PortStart
{
    PortStart()
    {
        origin.x = origin.y = 0;
        Field();
        bounds.l = bounds.t = bounds.r = bounds.b = 0;
        Field();
        clip.l = clip.t = clip.r = clip.b = 0;
        return;
    }
    int owner, w, h, bits, stride;
    PortPair origin;
    Rect bounds, clip;
};
struct PortImage : PortStart
{
    virtual void InitMode();
    int flags;
    char *pixels;
    int *rows;
    int x, y, unused, mode;
    short mask;
    unsigned short low : 4, kind : 4, high : 8;
    int t60, first, second, t6c, more[4], t80, t84, other[2], ink, *palette, t98, extra[2], sx, dx, cx, sy, dy, cy, lx,
        ly, swap, shift, data[2], tD4, tD8, tDC, tE0, tE4;
    void Mode(int, int);
    PortImage(PortImage *);
    void Finish();
};
PortImage::PortImage(PortImage *src)
{
    int *a, b, c, d, e;
    Rect g, h;
    int i;
    int j;
    Rect k;
    PortPair l;
    int m, n;
    owner = 0;
    first = 0;
    second = 0;
    swap = surfaceSwap;
    shift = surfaceShift;
    Field();
    if (src->pixels)
    {
        w = src->w;
        Field();
        this->h = src->h;
        Field();
        bits = src->bits;
        Field();
        d = ((bits + 1) >> 3) * w * this->h;
        pixels = new char[d];
        Field();
        memcpy(pixels, src->pixels, d);
        rows = new int[w > this->h ? w : this->h];
        if (bits == 1)
            b = w;
        else
            b = ((bits + 1) >> 3) * w;
        stride = b;
        for (c = 0, a = rows, e = 0; c < this->h; c++, a++, e += b)
            *a = e;
        flags &= ~1;
        flags &= ~2;
        flags &= ~4;
        flags &= ~8;
        g = src->bounds;
        Field();
        bounds = g;
        h = src->clip;
        Field();
        clip = h;
        i = src->ink;
        Field();
        j = i;
        ink = j;
        Field();
        x = src->x;
        y = src->y;
        mode = src->mode;
        Field();
        mask = src->mask;
        Field();
        Field();
        Mode(src->kind, -1);
        Field();
        if (src->palette)
        {
            palette = new int[256];
            Field();
            memcpy(palette, src->palette, 1024);
        }
        else
            palette = 0;
    }
    else
    {
        w = this->h = bits = d = 0;
        pixels = 0;
        rows = 0;
        palette = 0;
        ink = -1;
        x = y = 0;
        t98 = 0;
        sx = 65536;
        sy = 65536;
        cx = sx;
        cy = sy;
        dx = 0;
        dy = 0;
        lx = -1;
        ly = -1;
        tE4 = 0;
        tDC = 0;
        tE0 = 1;
        t60 = 0;
        t6c = 0;
        tD4 = 0;
        mode = 0;
        mask = -1;
        Field();
        Field();
        m = this->h - 1;
        n = w - 1;
        k.Set(0, 0, n, m);
        bounds = k;
        l.x = 0;
        l.y = 0;
        Field();
        origin = l;
        *(unsigned short *)((char *)this + 94) = 0;
        t80 = 0;
        t84 = 0;
        Field();
    }
    Finish();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x454d00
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
            if (vt - 0 < vb)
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
struct AnimXY
{
    int x, y;
};
struct AnimPort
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
    int pad[18], x, y, unused, mode;
    short unused2;
    unsigned short low : 3, blend : 1, kind : 4, other : 8;
    int gap[2];
    void *font;
    void Mode(int, int);
    void Fill(Rect);
    void Text(char *, int);
    void Draw(int, int, AnimPort *, Rect);
};
struct AnimHost
{
    AnimPort *Begin(int);
    void End();
};
extern "C" AnimHost *animHost;
struct MenuFace
{
    char pad[9], height;
};
struct MenuFont
{
    MenuFace *face;
};
extern "C"
{
    int boxMagnitude(int);
    void menuString(int, int, char *, int, int *);
    char *menuWrap(char *, int, int, char *, int *, MenuFont *, int);
}
struct MenuEntry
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
    virtual void Redraw();
    int pad[4];
    Rect area;
};
struct MenuNotes : MenuEntry
{
    char gap[221];
    AnimPort *port;
    char rest[1272];
    int selected, unused;
    MenuFont *font;
    MenuEntry *Get(int);
    void Show(int);
};
void MenuNotes::Show(int id)
{
    struct
    {
        char *text;
        MenuEntry *label;
    } a;
    Rect b;
    MenuEntry *c;
    char d[120];
    struct
    {
        int y, x;
        AnimPort *screen;
        char text[300];
    } e;
    AnimXY f;
    struct
    {
        int flags, width, length;
    } g;
    Rect h, i;
    struct
    {
        int dark, light;
    } j;
    AnimXY k;
    struct
    {
        int ox, oy;
        AnimPort *target;
        int prev;
        AnimPort *dst;
        MenuFont *font;
    } l;
    AnimXY m;
    struct
    {
        int l, t, r, b;
        AnimPort *dst;
        int x, y;
    } n;
    AnimXY o;
    Field();
    Field();
    Field();
    Field();
    l.oy = area.t;
    l.ox = area.l;
    f.x = l.ox;
    f.y = l.oy;
    Field();
    b.l = b.t = b.r = b.b = 0;
    Field();
    if (selected == id)
        return;
    if (id >= 0)
    {
        c = Get(id + 2350);
        c->Redraw();
    }
    else
        Redraw();
    a.label = Get(2044);
    if (!a.label)
    {
        selected = id;
        return;
    }
    h = a.label->area;
    Field();
    o = f;
    n.b = h.b - o.y;
    n.r = h.r - o.x;
    n.t = h.t - o.y;
    n.l = h.l - o.x;
    i.Set(n.l, n.t, n.r, n.b);
    Field();
    b = i;
    port->RGB(&j.light, 252, 228, 188);
    l.target = port;
    l.prev = l.target->mode;
    l.target->mode = 1;
    Field();
    port->Fill(b);
    selected = id;
    if (selected >= 0)
    {
        menuString(300 + selected * 10, -1, e.text, 300, &g.length);
        Field();
        e.x = b.l + 4;
        Field();
        e.y = b.t + 3;
        l.font = font;
        l.dst = port;
        l.dst->font = l.font;
        Field();
        port->RGB(&j.dark, 8, 8, 8);
        *(char *)&g.flags = 1;
        a.text = e.text;
        while (*a.text)
        {
            Field();
            a.text = menuWrap(a.text, boxMagnitude(b.r - b.l) - 3, 0, d, &g.width, font, 1);
            n.dst = port;
            n.y = n.dst->y;
            n.x = n.dst->x;
            m.x = n.x;
            m.y = n.y;
            Field();
            n.dst->x = e.x;
            n.dst->y = e.y;
            k = m;
            Field();
            port->Text(d, 0);
            Field();
            e.y = font->face->height + (unsigned)e.y;
            if (*(char *)&g.flags)
            {
                e.y += 6;
                *(char *)&g.flags = 0;
            }
        }
    }
    e.screen = animHost->Begin(0);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    e.screen->Draw(area.l + b.l, area.t + b.t, port, b);
    animHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e72e0
struct PhotoDisk
{
    void *Open(char *, int);
    int Size(void *);
    void Read(void *, void *, int);
    void Close(void *);
    void Unpack(void *, char *, char **);
};
extern "C"
{
    extern PhotoDisk *photoDisk;
    extern void *photoArchive;
    char *photoName(char *);
    void *memset(void *, int, unsigned);
    void *memcpy(void *, const void *, unsigned);
}
struct PhotoComponent
{
    char id, sample, extra[6];
};
struct PhotoDecoder
{
    char *data, *current;
    struct
    {
        char prefix[6];
        int magic;
        char rest[10];
    } header;
    char precision;
    unsigned short height, width;
    char channels;
    int sx, sy, blocks, cols, rows, total;
    short *coeff;
    int map[10];
    PhotoComponent comp[4];
    char table[4][1761];
    char pad[0x1e1e - 0x1c0a];
    int bitMask, found, error;
    char *image;
    char Marker();
    void Prepare(char *);
    void Tables();
    void Decode();
    void Inverse();
    void Store(int, int);
    void Convert();
    PhotoDecoder(char *, char *);
};
PhotoDecoder::PhotoDecoder(char *name, char *archive)
{
    int a, b, c, d;
    void *e, *f;
    int g;
    memset(this, 0, sizeof(*this));
    d = 0;
    data = 0;
    if (archive)
    {
        e = photoDisk->Open(archive, 0);
        if (e)
        {
            photoDisk->Unpack(e, name, &data);
            photoDisk->Close(e);
        }
    }
    else
    {
        f = photoDisk->Open(name, 0);
        if (f)
        {
            g = photoDisk->Size(f);
            data = new char[g];
            photoDisk->Read(f, data, g);
            photoDisk->Close(f);
        }
        else
        {
            name = photoName(name);
            if (photoArchive)
                photoDisk->Unpack(photoArchive, name, &data);
        }
    }
    if (!data)
    {
        error = 13;
        return;
    }
    current = data;
    bitMask = 0x100000;
    memcpy(&header, current, 20);
    current += 20;
    if (header.magic != 0x4649464A)
    {
        error = 1;
        delete[] data;
        return;
    }
    while (Marker() != 218)
    {
        if (error)
        {
            delete[] data;
            return;
        }
    }
    if (!found)
    {
        error = 2;
        delete[] data;
        return;
    }
    sx = 1;
    sy = 1;
    for (b = 0; b < channels; b++)
    {
        if ((comp[b].sample & 15) > sy)
            sy = (comp[b].sample & 15);
        if (((comp[b].sample >> 4) & 15) > sx)
            sx = ((comp[b].sample >> 4) & 15);
        a = ((comp[b].sample >> 4) & 15) * (comp[b].sample & 15);
        while (a--)
            map[(a - 0) + d] = b;
        d += ((comp[b].sample >> 4) & 15) * (comp[b].sample & 15);
    }
    blocks = d;
    coeff = (short *)new char[blocks * 128];
    if (!coeff)
    {
        error = 14;
        delete[] data;
        return;
    }
    cols = (((width + sx - 1) / sx) + 7) >> 3;
    rows = (((height + sy - 1) / sy) + 7) >> 3;
    total = cols * rows;
    Prepare(table[0]);
    Prepare(table[1]);
    Prepare(table[2]);
    Prepare(table[3]);
    Tables();
    image = new char[channels * sy * cols * rows * sx * 64];
    if (!image)
    {
        error = 15;
        delete[] data;
        return;
    }
    for (c = 0; c < rows; c++)
    {
        for (b = 0; b < cols; b++)
        {
            Decode();
            Inverse();
            Store(sx * b * 8, sy * c * 8);
        }
    }
    if (channels > 1)
        Convert();
    delete[] coeff;
    coeff = 0;
    delete[] data;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x502916
struct VisibilityBits
{
    int count, words, *mask;
    VisibilityBits()
    {
        count = -1;
        words = -1;
        mask = 0;
        return;
    }
    ~VisibilityBits();
    void Allocate(int n)
    {
        int a;
        if (mask)
            delete[] mask;
        count = n;
        words = (n + 31) / 32;
        mask = new int[words];
        for (a = 0; a < words; a++)
            mask[a] = 0;
        return;
    }
};
struct VisibilitySet
{
    int count, *active, selected;
    char *nodes;
    VisibilityBits first, second, current, *list;
    VisibilitySet()
    {
        active = 0;
        nodes = 0;
        list = 0;
        selected = 0;
        return;
    }
};
extern "C"
{
    extern char visMode[];
    void *fopen(char *, char *);
    int fread(void *, int, int, void *);
    int fclose(void *);
}
struct VisScene
{
    int pad[25];
    VisibilitySet *set;
    int Load(char *);
};
int VisScene::Load(char *name)
{
    int a, b;
    void *h = fopen(name, visMode);
    if (!h)
        return -1;
    set = new VisibilitySet;
    a = fread(set, 56, 1, h);
    if (a != 1)
    {
        fclose(h);
        return -1;
    }
    int e = set->count;
    int f = set->first.words;
    b = set->first.count;
    set->nodes = new char[e * 16];
    if (!set->nodes)
    {
        fclose(h);
        return -1;
    }
    a = fread(set->nodes, 16, e, h);
    if (a != e - 0)
    {
        fclose(h);
        return -1;
    }
    set->list = new VisibilityBits[e];
    if (!set->list)
    {
        fclose(h);
        return -1;
    }
    a = fread(set->list, 12, e, h);
    if (a != e - 0)
    {
        fclose(h);
        return -1;
    }
    int *g;
    g = new int[f];
    if (!g)
    {
        fclose(h);
        return -1;
    }
    a = fread(g, 4, f, h);
    if (a != f - 0)
    {
        fclose(h);
        return -1;
    }
    set->first.mask = g;
    g = new int[f];
    if (!g)
    {
        fclose(h);
        return -1;
    }
    a = fread(g, 4, f, h);
    if (a != f - 0)
    {
        fclose(h);
        return -1;
    }
    set->second.mask = g;
    int d;
    for (d = 0; d < e - 0; d++)
    {
        g = new int[f];
        if (!g)
        {
            fclose(h);
            return -1;
        }
        a = fread(g, 4, f, h);
        if (a != f - 0)
        {
            fclose(h);
            return -1;
        }
        set->list[d].mask = g;
    }
    fclose(h);
    set->active = new int[e];
    for (d = 0; d < e - 0; d++)
        set->active[d] = 1;
    set->current.Allocate(b);
    set->selected = 0;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x46bad6
enum
{
    CounterWidth = 9,
    CounterHeight = 8,
    CounterLeft = 2202,
    CounterRight = 2201,
    CounterList = 2501
};
inline void Field()
{
    return;
}
struct CountXY
{
    int x, y;
};
struct CountRGB
{
    char r, g, b;
};
struct CountRect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb) { if (1) { if (vl < vr) { l = vl; r = vr; } else { l = vr; r = vl; } if (vt < vb) { t = vt; b = vb; } else { t = vb; b = vt; } } else { l = vl; r = vr; t = vt; b = vb; } return; } 
    void Shift(CountRect &q, CountXY &pt)
    {
        CountXY e;
        int a, b, c, d;
        e = pt;
        a = (this->b - 0 - 0) + e.y;
        b = r + e.x;
        c = t + e.y;
        d = l + e.x;
        q.Set(d, c, b, a);
        return;
    }
    void Offset(CountRect &q, CountXY &pt)
    {
        CountXY e;
        int a, b, c, d;
        e = pt;
        a = (e.y - 0 - 0) + this->b;
        b = r + e.x;
        c = t + e.y;
        d = l + e.x;
        q.Set(d, c, b, a);
        return;
    }
};
struct CountPort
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
    virtual void Set(int *, CountRGB);
    int pad[21], mode;
    short unused;
    unsigned short lo : 3, blend : 1, kind : 4, high : 8;
    int gap, font, rest[27], key;
    void Ink(int x)
    {
        key = x;
        return;
    }
    void Font(int x)
    {
        font = x;
        return;
    }
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Mode(int, int);
    void Fill(CountRect);
    void Text(int, int, char *);
};
struct CountHost
{
    CountPort *Begin(int);
    void End();
};
extern "C" CountHost *countHost;
struct CountWidget
{
    int pad[5], x, y;
    int Index();
};
struct CountPanel
{
    char pad[265];
    int font;
    char red;
    int enabled, num;
    CountWidget *Get(int);
    void Paint();
};
void CountPanel::Paint()
{
    CountRGB a;
    CountRect b;
    char c[4];
    CountWidget *d;
    CountPort *e;
    CountWidget *f;
    int g, h;
    CountXY i;
    int j, k;
    CountRect l, m;
    int n;
    CountRect o;
    i.x = i.y = 0;
    Field();
    b.Set(0, 0, CounterWidth, CounterHeight);
    g = 0;
    d = Get(CounterList);
    if (d->Index() >= 0)
        g = 1;
    if (enabled)
        g |= 2;
    e = countHost->Begin(0);
    if (!red)
    {
        a.b = 0;
        a.g = 0;
        a.r = 0;
    }
    else
    {
        a.b = 255;
        a.g = 0;
        a.r = 0;
    }
    e->Ink(*e->RGB(&j, 252, 0, 252));
    e->Blend();
    e->Set(&k, a);
    e->Solid();
    e->Font(font);
    if (g & 1)
    {
        f = Get(CounterLeft);
        Field();
        Field();
        i.x = f->x + 34;
        Field();
        Field();
        i.y = f->y + 10;
        b.Offset(l, i);
        e->Fill(l);
    }
    if (g & 2)
    {
        f = Get(CounterRight);
        Field();
        Field();
        i.x = f->x + 36;
        Field();
        Field();
        i.y = f->y + 10;
        if (!num)
        {
            b.Offset(m, i);
            e->Fill(m);
        }
        else
        {
            e->RGB(&n, 0, 0, 0);
            b.Shift(o, i);
            e->Fill(o);
            int finalInk;
            e->Set(&finalInk, a);
            h = num < 9 ? num : 9;
            c[0] = h + 48;
            c[1] = 0;
            e->Text(i.x + 2, i.y - 2, c);
        }
    }
    countHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4415f0
inline void Field()
{
    return;
}
struct ConfigRect
{
    int l, t, r, b;
    ConfigRect()
    {
        l = t = r = b = 0;
        return;
    }
    void Top(int v)
    {
        t = v;
        return;
    }
    void Bottom(int v)
    {
        b = v;
        return;
    }
    void Left(int v)
    {
        l = v;
        return;
    }
    void Right(int v)
    {
        r = v;
        return;
    }
};
struct ConfigPage
{
    char data[80];
    ConfigPage(void *);
    void Place(int, int);
};
struct ConfigColor
{
    int pixel;
};
struct ConfigImage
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
    virtual ConfigColor RGB(int, int, int);
    int pad[21], mode;
    short unused;
    unsigned short lo : 3, blend : 1, kind : 4, high : 8;
    int rest[29], key;
    void Ink(int x)
    {
        key = x;
        return;
    }
    void Blend()
    {
        int old = blend;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Mode(int, int);
};
struct ConfigArt
{
    int pad[12];
    ConfigArt(char *, char *, int);
    ~ConfigArt();
    ConfigImage *Read(int, int);
};
struct ConfigScreen
{
    int pad[2], width, height, depth;
};
struct ConfigHost
{
    int pad[7];
    ConfigScreen *screen;
};
struct ConfigAudio
{
    char pad[133];
    int volume;
    void Pause();
};
struct ConfigPrefs
{
    void Get(void *);
};
extern "C"
{
    extern ConfigAudio *cfgAudio;
    extern ConfigPrefs cfgPrefs;
    extern ConfigHost *cfgHost;
    extern int cfgA, cfgB;
    extern char cfgArchive[], cfgName[], tabArchive[], tabName[], page1[], page2[], page3[], page4[], page5[];
    ConfigImage *cfgRead(char *, char *);
}
struct ConfigMenu
{
    ConfigImage *bg, *tab;
    int unused;
    ConfigPage *pages[5];
    int selected, state, x, y, extra, owner, active;
    ConfigRect bounds;
    int settings[5], a, b, volume, c, d;
    char failed;
    void Init();
    ConfigMenu(int);
};
ConfigMenu::ConfigMenu(int parent)
{
    int a;
    Field();
    Field();
    x = (cfgHost->screen->width - 640) / 2;
    Field();
    Field();
    y = (cfgHost->screen->height - 480) / 2;
    owner = parent;
    active = 0;
    bounds.Top(y);
    bounds.Bottom(y + 480);
    bounds.Left(x);
    bounds.Right(x + 640);
    Init();
    failed = 0;
    bg = cfgRead(cfgArchive, cfgName);
    if (!bg)
    {
        failed = 1;
        return;
    }
    bg->Ink(bg->RGB(252, 0, 252).pixel);
    bg->Blend();
    {
        ConfigArt b(tabArchive, tabName, 0);
        Field();
        Field();
        tab = b.Read(2, cfgHost->screen->depth);
    }
    tab->Ink(tab->RGB(252, 0, 252).pixel);
    tab->Blend();
    selected = 0;
    state = 0;
    this->d = 0;
    Field();
    pages[0] = new ConfigPage(page1);
    pages[1] = new ConfigPage(page2);
    pages[2] = new ConfigPage(page3);
    pages[3] = new ConfigPage(page4);
    pages[4] = new ConfigPage(page5);
    for (a = 0; a < 5; a++)
        pages[a]->Place(x, y);
    cfgPrefs.Get(settings);
    this->a = cfgA;
    this->b = cfgB;
    volume = cfgAudio->volume;
    Field();
    this->c = 0;
    cfgAudio->Pause();
    return;
}
#endif
