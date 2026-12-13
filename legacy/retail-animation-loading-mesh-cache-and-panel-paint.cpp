#pragma pack(1)
#if RETAIL_ROUTINE == 0x45da75
inline void Field()
{
    return;
}
struct TileArea
{
    int l, t, r, b;
};
struct ThemeOps;
struct ThemeImage
{
    ThemeOps *ops;
    int pad, w, h, format, other[3];
    TileArea area;
    int gap[14], font;
    void Font(int x)
    {
        font = x;
        return;
    }
    void Copy(TileArea, ThemeImage *, TileArea);
};
struct ThemeOps
{
    void *pad[7];
    ThemeImage *(ThemeImage::*Make)(int, int);
};
struct ThemeRoot
{
    int pad[7];
    ThemeImage *screen;
    int gap[32], font;
    void Font(int x)
    {
        font = x;
        return;
    }
    void Use(int);
    void Apply(ThemeImage *);
};
struct ThemeStore
{
    int Load(char *, char *);
};
struct ThemeFile
{
    char pad[48];
    ThemeFile(char *, int);
    ~ThemeFile();
    ThemeImage *Read(int, int);
};
extern "C"
{
    extern ThemeRoot *themeRoot;
    extern ThemeStore *themeStore;
    extern int smallThemeFont, bigThemeFont, themeState;
    extern char themeSmall[], themeBig[], themeList[], themeList2[], themeTile[], themeMessage[], themeColors[9],
        themeKey0[], themeKey1[], themeKey2[], themeKey3[], themeKey4[], themeKey5[], themeKey6[], themeKey7[],
        themeKey8[];
    void ThemeText(char *);
    void ThemeRead(char *, char *, int, int *, char *);
    void ThemeDone(char *);
    void ThemeInit()
    {
        int a;
        ThemeImage *b;
        int c, d, e;
        int g, h, i, j;
        int l;
        ThemeImage *m, *n;
        Field();
        b = themeRoot->screen;
        smallThemeFont = themeStore->Load(themeList, themeSmall);
        bigThemeFont = themeStore->Load(themeList2, themeBig);
        b->Font(smallThemeFont);
        themeRoot->Use(smallThemeFont);
        themeRoot->Font(bigThemeFont);
        m = 0;
        {
            ThemeFile o(themeTile, 0);
            Field();
            Field();
            n = o.Read(1, themeRoot->screen->format);
            if (n)
            {
                ThemeImage *a1 = themeRoot->screen;
                Field();
                ThemeOps *ops = a1->ops;
                Field();
                Field();
                m = (a1->*ops->Make)(n->w, n->h);
                TileArea dst = n->area;
                Field();
                TileArea src = m->area;
                Field();
                m->Copy(src, n, dst);
            }
        }
        if (m)
            themeRoot->Apply(m);
        ThemeText(themeMessage);
        char f[9] = "TILE.INI";
        char k[7] = "COLORS";
        ThemeRead(k, themeKey0, -1, &c, f);
        ThemeRead(k, themeKey1, -1, &d, f);
        ThemeRead(k, themeKey2, -1, &j, f);
        ThemeRead(k, themeKey3, -1, &a, f);
        ThemeRead(k, themeKey4, -1, &h, f);
        ThemeRead(k, themeKey5, -1, &e, f);
        ThemeRead(k, themeKey6, 106, &l, f);
        ThemeRead(k, themeKey7, 114, &g, f);
        ThemeRead(k, themeKey8, 107, &i, f);
        if (c >= 0 && d >= 0 && j >= 0 && c <= 255 && d <= 255 && j <= 255)
        {
            c = c * 100 / 165;
            d = d * 100 / 165;
            j = j * 100 / 165;
            themeColors[2] = c;
            themeColors[1] = d;
            themeColors[0] = j;
        }
        if (a >= 0 && h >= 0 && e >= 0 && a <= 255 && h <= 255 && e <= 255)
        {
            themeColors[5] = a;
            themeColors[4] = h;
            themeColors[3] = e;
        }
        if (l >= 0 && g >= 0 && i >= 0 && l <= 255 && g <= 255 && i <= 255)
        {
            themeColors[8] = l;
            themeColors[7] = g;
            themeColors[6] = i;
        }
        ThemeDone(f);
        themeState += 2;
    }
}
#endif

#if RETAIL_ROUTINE == 0x500960
inline void Field()
{
    return;
}
extern "C" double sqrt(double);
extern "C" float meshLimit;
struct SceneVertex
{
    float xyz[3];
    SceneVertex();
};
struct SceneFace
{
    int data[5];
    SceneFace();
};
struct SceneEdge
{
    char data[18];
};
struct SceneItem
{
    char data[44];
};
struct SceneRange
{
    int pad[3];
    float x, y, z, x2, y2, z2;
};
struct SceneMesh
{
    int a, b, c, d, e, f, g, h, i, j, k;
    SceneRange *bounds;
    int nv, v;
    SceneVertex *verts;
    int ni, index;
    short *indices;
    int nu, uv;
    double *coords;
    int nf, face;
    SceneFace *faces;
    int ne, edge;
    SceneEdge *edges;
    int gap[8];
    SceneMesh(char *);
};
struct SceneCache
{
    int pad[16], n1, n2, n3, n4, n5, gap[11];
    SceneItem *items;
    int rest[11];
    float limit;
    SceneMesh *mesh;
    int a1, a2, a3, a4, a5;
    char *cur;
    int count, unused[10];
    char *base;
    int start, end;
    SceneItem **first, **second;
    void Init(char *);
};
void SceneCache::Init(char *id)
{
    float a;
    int b;
    float c;
    SceneItem **d;
    mesh = new SceneMesh(id);
    if (mesh)
    {
        a1 = mesh->a;
        a2 = mesh->b;
        a3 = mesh->f;
        a4 = mesh->d;
        a5 = mesh->i;
        count = 0;
        base = new char[a5 * 12];
        cur = base;
        first = new SceneItem *[(n1 + n2) * 2];
        second = first + n1 + n2;
        start = 0;
        end = 0;
        mesh->v = 0;
        mesh->index = 0;
        mesh->face = 0;
        mesh->edge = 0;
        mesh->nv = n3 * 8;
        mesh->ni = n4 * 8 + n5 * 4;
        mesh->nu = n4 * 8 + n5 * 4;
        mesh->nf = n1 * 4 + n4;
        mesh->ne = n4 * 5;
        mesh->verts = new SceneVertex[mesh->nv];
        mesh->indices = new short[mesh->ni];
        mesh->coords = new double[mesh->nu];
        mesh->faces = new SceneFace[mesh->nf];
        mesh->edges = new SceneEdge[mesh->ne];
        SceneItem *g = items;
        d = first;
        for (b = 0; b < n2; b++)
        {
            *d = g;
            g++;
            d++;
        }
        a = mesh->bounds->x2 - mesh->bounds->x;
        c = mesh->bounds->z2 - mesh->bounds->z;
        Field();
        limit = (float)sqrt(c * c + a * a);
        Field();
        if (limit > meshLimit)
            limit = 2500.0f;
    }
}
#endif

#if RETAIL_ROUTINE == 0x46d4e4
inline void Field()
{
    return;
}
struct AnimArchive;
struct AnimRecord
{
    char pad[25];
    int packed, expanded;
    char rest[22];
};
struct AnimDisk
{
    AnimArchive *Open(char *, int);
    void Close(AnimArchive *);
    int Locate(AnimArchive *, int);
    int Read(AnimArchive *, void *, int);
    int Unpack(AnimArchive *, int, char **);
};
extern "C"
{
    extern AnimDisk *animDisk;
    int _stricmp(char *, char *);
    char *strcpy(char *, const char *);
}
struct AnimPlayer
{
    virtual ~AnimPlayer();
    char pad[8];
    unsigned short w, h;
    char gap[148];
    void *target;
    char more[836], ready, rest[3];
    AnimPlayer(AnimArchive *, int, int, int, unsigned);
    AnimPlayer(int, char *, int, int, unsigned);
    AnimPlayer(char *, int, int, int, unsigned);
    void Target(void *t)
    {
        target = t;
        return;
    }
};
struct AnimLoader
{
    char ok, playing, other;
    int x, y, w, h, gap[3];
    char *data;
    AnimPlayer *movie;
    int mode;
    void *target;
    AnimArchive *file;
    char path[256];
    int Load(char *, int, int, int, int, unsigned, int);
};
int AnimLoader::Load(char *name, int id, int flags, int left, int top, unsigned scale, int force)
{
    AnimArchive *a;
    AnimRecord b;
    if (data)
        delete[] data;
    ok = 0;
    data = 0;
    mode = flags;
    x = left;
    y = top;
    if (id)
    {
        if (!file || _stricmp(name, path))
        {
            if (file)
            {
                animDisk->Close(file);
                file = 0;
            }
            a = animDisk->Open(name, 0);
            if (!a)
                return 0;
            strcpy(path, name);
        }
        else
        {
            a = file;
            file = 0;
        }
        if (animDisk->Locate(a, id) < 0)
        {
            animDisk->Close(a);
            return 0;
        }
        if (animDisk->Read(a, &b, 55) < 0)
        {
            animDisk->Close(a);
            return 0;
        }
        if (b.packed == b.expanded && !force)
        {
            if (movie)
                delete movie;
            movie = new AnimPlayer(a, flags, left, top, scale);
            if (movie)
            {
                if (target)
                    movie->Target(target);
                file = a;
            }
        }
        else
        {
            if (animDisk->Unpack(a, id, &data) < 0)
            {
                animDisk->Close(a);
                return 0;
            }
            if (movie)
                delete movie;
            movie = new AnimPlayer(flags, data, left, top, scale);
            animDisk->Close(a);
        }
    }
    else
        movie = new AnimPlayer(name, flags, left, top, scale);
    if (movie)
    {
        Field();
        w = ((movie->w * scale) >> 8) + 1;
        Field();
        h = ((movie->h * scale) >> 8) + 1;
        ok = movie->ready;
        playing = 0;
    }
    return ok;
}
#endif

#if RETAIL_ROUTINE == 0x4d720d
inline void Field()
{
    return;
}
struct ScrollRGB
{
    char r, g, b;
};
struct ScrollBounds
{
    int l, t, r, b;
};
struct ScrollPort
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
    virtual void Color(int *, ScrollRGB);
    int pad[21], mode;
    short unused;
    unsigned short low : 3, blend : 1, kind : 4, extra : 8;
    void Solid()
    {
        int old = mode;
        mode = 1;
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
    void Fill(ScrollBounds);
    void Icon(int, int, void *);
};
struct ScrollBar;
struct ScrollDesk
{
    int pad[2];
    ScrollBar *focus;
    ScrollPort *Begin(ScrollBar *);
    void End();
};
extern "C"
{
    extern ScrollDesk *scrollDesk;
    int boxMagnitude(int);
}
struct ScrollBar
{
    int pad[5];
    ScrollBounds rect;
    int gap[2], flags;
    char u[32];
    ScrollRGB color;
    char v[61];
    void *image;
    int rest[8], ih, iw, unused, min, max, pos, skip, top, bottom, page, more[2];
    char alt;
    int Ready();
    void Other();
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    void Raised(ScrollPort *, ScrollBounds);
    void Down(ScrollPort *, ScrollBounds);
    void UpButton(ScrollPort *, int);
    void DownButton(ScrollPort *, int);
    void Paint();
};
void ScrollBar::Paint()
{
    ScrollBounds a;
    int b;
    ScrollPort *c;
    int d, e, f, g, h, i, j, k, l;
    if (!Ready())
        return;
    if (alt)
    {
        Other();
        return;
    }
    a = rect;
    Field();
    c = scrollDesk->Begin(this);
    Field();
    Field();
    Field();
    if (3 * (boxMagnitude(rect.r - rect.l) + 1) < boxMagnitude(a.b - a.t) + 1)
    {
        Field();
        Field();
        Field();
        d = boxMagnitude(a.b - a.t) + 1 - 3 * (boxMagnitude(rect.r - rect.l) + 1) + 2;
        e = max - page - min;
        if (e <= 0)
            b = 0;
        else
        {
            Field();
            Field();
            Field();
            Field();
            Field();
            b = (boxMagnitude(rect.r - rect.l) + 1) / 2 - 0 - 0 - 0 - 0 - 0 - 0 + (pos - min) * d / (max - page - min) +
                boxMagnitude(rect.r - rect.l) + a.t + 1;
        }
        Field();
        Field();
        top = b - (boxMagnitude(rect.r - rect.l) + 1) / 2 - 1;
        Field();
        Field();
        bottom = top + boxMagnitude(rect.r - rect.l);
    }
    else
    {
        d = 0;
        top = -1;
        bottom = -1;
    }
    Field();
    if (scrollDesk->focus == this && Visible())
        Raised(c, a);
    else
        Down(c, a);
    UpButton(c, 1);
    DownButton(c, 1);
    Field();
    Field();
    Field();
    l = a.t + boxMagnitude(rect.r - rect.l);
    a.t = l;
    Field();
    Field();
    Field();
    Field();
    k = a.b - (boxMagnitude(rect.r - rect.l) + 1) + 1;
    a.b = k;
    Field();
    Field();
    g = a.l + 1;
    a.l = g;
    Field();
    Field();
    h = a.r - 1;
    a.r = h;
    Field();
    c->Color(&f, color);
    c->Solid();
    c->Fill(a);
    i = top;
    a.t = i;
    Field();
    j = bottom;
    a.b = j;
    Field();
    Raised(c, a);
    c->Blend();
    if (image)
    {
        Field();
        Field();
        Field();
        Field();
        c->Icon(((boxMagnitude(a.r - a.l) + 1) >> 1) + a.l - (iw >> 1),
                ((boxMagnitude(a.b - a.t) + 1) >> 1) + a.t - (ih >> 1), image);
    }
    scrollDesk->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40ff90
inline void Field()
{
    return;
}
struct PanelArea
{
    int l, t, r, b;
    PanelArea()
    {
        l = t = r = b = 0;
        return;
    }
    PanelArea(int vl, int vt, int vr, int vb)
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
struct PanelPair
{
    int x, y;
    PanelPair()
    {
        x = y = 0;
        return;
    }
};
struct PanelFont
{
    int Width(char *);
};
struct PanelPort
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
    char pad[90];
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int gap;
    PanelFont *font;
    void Mode(int, int);
    void Blend()
    {
        int old = blend;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Text(int, int, char *);
    void *Capture(PanelArea);
};
struct PanelSlot
{
    char data[96];
    PanelSlot();
};
struct PanelBase
{
    virtual ~PanelBase();
    PanelBase(int);
    char pad[253];
    PanelPort *port;
    char gap[145];
    PanelFont *font;
    char rest[0x4db - 0x19a];
};
struct PanelStore
{
    void Get(int, char *, int);
};
extern "C"
{
    extern PanelStore *panelStore;
    extern char panelAlt;
    void *memset(void *, int, unsigned);
}
struct SlotPanel : PanelBase
{
    int selected;
    char ids[12], unused;
    int value, gap;
    char space[3];
    PanelArea first;
    int u;
    PanelArea second;
    int status;
    char *buffer;
    int step, index;
    char skip[8], flag, rest[48];
    int count, spare, time, size;
    PanelPair origin;
    void *large;
    PanelArea third;
    PanelPair point;
    int more[2];
    PanelArea fourth;
    int num, used;
    PanelSlot slots[15];
    int n;
    void *small;
    PanelArea last;
    int start, x, y;
    void Setup();
    void Load();
    SlotPanel();
};
SlotPanel::SlotPanel() : PanelBase(7)
{
    PanelArea a(0, 0, 48, 48);
    char b[30];
    PanelArea c(221, 178, 229, 186);
    int d, e;
    PanelFont *f;
    PanelPort *g;
    start = 0;
    small = port->Capture(c);
    status = 0;
    large = port->Capture(a);
    selected = -1;
    memset(ids, 0, 12);
    Setup();
    x = 0;
    y = 0;
    step = 0;
    size = 8;
    buffer = new char[16000];
    index = -1;
    value = 145;
    flag = 0;
    memset(slots, 0, sizeof(slots));
    used = 0;
    count = 3;
    Field();
    if (!panelAlt)
        time = 1710;
    else
        time = 1140;
    Load();
    f = font;
    g = port;
    g->font = f;
    Field();
    port->RGB(&e, 255, 255, 0);
    port->Blend();
    panelStore->Get(73, b, 30);
    d = 54 - font->Width(b) / 2;
    port->Text(d, 462, b);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46c78c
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
            if (vl - 0 < vr)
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
    int pad[18], x, y, unused, mode, gap[30], ink;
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
struct AnimList
{
    void Get(int, char *);
};
struct AnimItem
{
    AnimList *list;
    int pad;
    Rect box;
    int gap[2], id, flags;
};
struct AnimWindow
{
    int pad[5], x, y;
    char gap[229];
    AnimPort *port;
    void Draw(AnimItem *);
};
void AnimWindow::Draw(AnimItem *p)
{
    AnimXY a;
    Rect b;
    struct
    {
        AnimList *list;
        char name[52];
    } c;
    AnimPort *d;
    Rect e;
    struct
    {
        int black, c2, c1;
    } f;
    Rect g;
    int h;
    AnimXY i;
    struct
    {
        int ox, oy;
        AnimPort *p2;
        int old2;
        AnimPort *p1;
        int old1;
        int ink, rgb;
    } j;
    AnimXY k;
    struct
    {
        AnimPort *port;
        int x, y, oldx, oldy;
    } l;
    AnimXY m;
    Rect n;
    struct
    {
        int l, t, r, b;
    } o;
    Field();
    Field();
    Field();
    Field();
    j.oy = y;
    j.ox = x;
    a.x = j.ox;
    a.y = j.oy;
    Field();
    b = p->box;
    m = a;
    b.l -= -(-m.x);
    b.t -= -(-m.y);
    b.r -= -(-m.x);
    b.b -= -(-m.y);
    e = b;
    Field();
    c.list = p->list;
    c.list->Get(p->id, c.name);
    port->Mode(0, -1);
    j.p1 = port;
    j.old1 = j.p1->mode;
    j.p1->mode = 0;
    Field();
    if (p->flags & 1)
        port->RGB(&f.c1, 255, 255, 255);
    else
        port->RGB(&f.c2, 0, 0, 0);
    port->Fill(b);
    j.p2 = port;
    j.old2 = j.p2->mode;
    j.p2->mode = 1;
    Field();
    port->RGB(&f.black, 0, 0, 0);
    o.b = b.b - 1;
    o.r = b.r - 1;
    o.t = b.t + 1;
    o.l = b.l + 1;
    n.Set(o.l, o.t, o.r, o.b);
    g = n;
    Field();
    port->Fill(g);
    port->RGB(&h, 0, 192, 0);
    Field();
    Field();
    l.y = b.t + 2;
    l.x = b.l + 4;
    l.port = port;
    l.oldy = l.port->y;
    l.oldx = l.port->x;
    k.x = l.oldx;
    k.y = l.oldy;
    Field();
    l.port->x = l.x;
    l.port->y = l.y;
    i = k;
    Field();
    port->Text(c.name, 0);
    d = animHost->Begin(0);
    j.ink = *d->RGB(&j.rgb, 252, 0, 252);
    d->ink = j.ink;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    d->Draw(x + b.l, y + b.t, port, b);
    animHost->End();
    return;
}
#endif
