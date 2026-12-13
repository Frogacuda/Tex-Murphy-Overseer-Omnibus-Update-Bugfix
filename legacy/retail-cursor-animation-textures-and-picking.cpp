#pragma pack(1)
#if RETAIL_ROUTINE == 0x44ac70
inline void Field()
{
    return;
}
struct NoteList
{
    int Width();
    int Add(char *, int, int);
    void Touch(int);
};
struct NoteFont
{
    int Width(char *);
};
struct NoteScreen
{
    char pad[104];
    NoteFont *font;
};
struct NoteUI
{
    char pad[28];
    NoteScreen *screen;
};
extern "C"
{
    extern NoteUI *noteUI;
    extern char noteBreakLine[];
    int atoi(const char *);
    void *memset(void *, int, unsigned);
}
struct NoteBox
{
    NoteList *list;
    void Wrap(char *);
};
void NoteBox::Wrap(char *p)
{
    int a, b;
    NoteFont *c;
    char d[5], e;
    int f, g;
    char h[1024];
    int i, j;
    if (!list)
        return;
    f = list->Width() - 4;
    b = 0;
    j = 0;
    e = 0;
    i = 0;
    Field();
    Field();
    c = noteUI->screen->font;
    memset(h, 0, 1024);
    g = 0;
    j = 0;
    b = 4;
    while (*p)
    {
        a = -1;
        if (!j && *p == 92 && p[1] == 42)
            list->Touch(list->Add(noteBreakLine, 0, -1));
        while (b - 0 <= f && *p)
        {
            if (*p == 32)
                g = j;
            if (*p == 10)
            {
                p++;
                h[j] = 0;
                break;
            }
            else if (*p == 9)
            {
                p++;
                g = j + 4;
                h[j++] = 32;
                h[j++] = 32;
                h[j++] = 32;
                h[j] = 32;
                h[j + 1] = 0;
                b = c->Width(h);
            }
            else if (*p == 94)
            {
                p++;
                while (*p != 94 && *p)
                {
                    h[j++] = *p;
                    p++;
                }
                h[j++] = 32;
                h[j] = 0;
                p++;
                d[0] = *p++;
                d[1] = *p++;
                d[2] = *p++;
                d[3] = *p++;
                d[4] = 0;
                a = atoi(d);
                while (*p && *p != 10)
                    p++;
                if (*p)
                    p++;
                break;
            }
            else
            {
                h[j] = *p;
                h[j + 1] = 0;
                b = c->Width(h);
                p++;
            }
            if (b - 0 > f)
            {
                if (j == g)
                {
                    j = g + 1;
                    while (*p == 32)
                        p++;
                    break;
                }
                else if (g)
                {
                    while (j > g)
                    {
                        p--;
                        j--;
                    }
                    j++;
                    break;
                }
                else
                {
                    j--;
                    p--;
                    break;
                }
            }
            j++;
        }
        h[j] = 0;
        list->Touch(list->Add(h, 0, a));
        memset(h, 0, 1024);
        j = 0;
        b = 0;
        g = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ca396
inline void Field()
{
    return;
}
extern "C" __declspec(dllimport) int __stdcall LoadCursorA(int, int);
struct PointerArt
{
    char gap[36];
    int ok;
    char pad[276];
    PointerArt(int, char *);
    ~PointerArt();
};
struct PointerSet
{
    PointerArt *first, *second;
    char gap[20];
    int busy;
    char pad[364];
    int release;
    char path[1];
    void Use(PointerArt *);
    void Apply(int);
    void Select(int);
};
void PointerSet::Select(int mode)
{
    busy = 1;
    switch (mode)
    {
    case 0:
        Apply(LoadCursorA(0, 32512));
        break;
    case 1:
        Apply(LoadCursorA(0, 32514));
        break;
    case 2:
        Apply(LoadCursorA(0, 32645));
        break;
    case 3:
        Apply(LoadCursorA(0, 32642));
        break;
    case 4:
        Apply(LoadCursorA(0, 32644));
        break;
    case 5:
        if (!first)
        {
            if (*path)
                first = new PointerArt(5, path);
            else
                first = new PointerArt(5, 0);
            if (first)
            {
                Field();
                if (!first->ok)
                {
                    delete first;
                    first = 0;
                }
            }
        }
        if (first)
            Use(first);
        break;
    case 6:
        release = 0;
        if (!second)
        {
            if (*path)
                second = new PointerArt(6, path);
            else
                second = new PointerArt(6, 0);
            if (second)
            {
                Field();
                if (!second->ok)
                {
                    delete second;
                    second = 0;
                }
            }
        }
        if (second)
            Use(second);
        break;
    default:
        release = 0;
        break;
    }
    if (second && release)
    {
        delete second;
        second = 0;
        release = 1;
    }
    busy = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x480933
inline void Field()
{
    return;
}
struct FlicPort
{
    char pad[16];
    int depth;
    char more[180];
    int alpha;
    char tail[44];
    FlicPort(int, int);
};
struct FlicHead
{
    int size;
    unsigned short type, frames, w, h;
    char pad[68];
    int start;
    char gap[44];
};
struct FlicOps;
extern "C"
{
    extern FlicOps flicOps;
    void *memset(void *, int, unsigned);
    void draw480f18();
    void draw4813ed();
    void draw481075();
    void draw481424();
    void draw4811ce();
    void draw48147d();
    void draw4812e0();
    void draw4814e8();
    void draw4814bb();
    void draw480eeb();
    void draw481515();
}
struct Flic
{
    FlicOps *ops;
    FlicHead hdr;
    int unused, frame, tmp, x, y;
    FlicPort *scratch, *dest;
    int owns, pause;
    char palette[768];
    FlicHead *file;
    int active, offset, gap[2];
    unsigned zoom, w, h, dx, dy, flags, unused2, loop, unused3, ready;
    void (*draw)(), (*put)();
    int valid;
    void Init();
    void Reset();
    Flic(FlicPort *, FlicHead *, int, int, unsigned);
};
struct FlicOps
{
    int unused[3];
    void (Flic::*seek)(int);
};
Flic::Flic(FlicPort *port, FlicHead *data, int u, int v, unsigned z)
{
    ops = &flicOps;
    valid = 0;
    owns = 0;
    hdr = *data;
    Init();
    active = 1;
    pause = 0;
    flags = 0;
    zoom = z;
    ready = 1;
    loop = 0;
    memset(palette, 0, 768);
    if (!port)
    {
        dest = new FlicPort(hdr.w, hdr.h);
        owns = 1;
    }
    else
    {
        dest = port;
        owns = 0;
    }
    Field();
    switch (dest->depth)
    {
    case 15:
        draw = draw480f18;
        put = draw4813ed;
        break;
    case 16:
        draw = draw481075;
        put = draw481424;
        break;
    case 24:
        draw = draw4811ce;
        put = draw48147d;
    case 32:
        if (dest->alpha)
        {
            draw = draw4812e0;
            put = draw4814e8;
        }
        else
        {
            draw = draw4811ce;
            put = draw4814bb;
        }
        break;
    default:
        draw = draw480eeb;
        put = draw481515;
        break;
    }
    scratch = new FlicPort(1, 1);
    w = hdr.w * z >> 8;
    h = hdr.h * z >> 8;
    dx = (hdr.w << 16) / w;
    dy = dx;
    w = (hdr.w << 16) / dx;
    h = (hdr.h << 16) / dy;
    x = u;
    y = v;
    file = data;
    switch (hdr.type)
    {
    case 0xaf12:
        offset = hdr.start;
        break;
    default:
        break;
    }
    frame = 0;
    valid = 1;
    Reset();
    (this->*ops->seek)(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4770d4
inline void Field()
{
    return;
}
struct VideoPrefs
{
    char gap[249];
    int res, tmp[7], first, second, quality, detail;
    void Set0(int v)
    {
        if (v >= 0 && v <= 1)
            first = v;
        return;
    }
    void Set1(int v)
    {
        if (v >= 0 && v <= 1)
            second = v;
        return;
    }
    void Set2(int v)
    {
        if (v >= 0 && v <= 2)
            detail = v;
        return;
    }
    void Set3(int v)
    {
        if (v >= 0 && v <= 8)
            quality = v;
        return;
    }
    void Set4(int v)
    {
        if (v > 0 && v <= 8)
            res = v;
        return;
    }
};
struct VideoOwner
{
    void Apply(int);
};
struct VideoExtra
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
    virtual ~VideoExtra();
    char pad[277];
    VideoExtra(VideoOwner *, int);
    void Show();
};
struct VideoButton
{
    char pad[36];
    int id;
    char gap[92], checked;
    char State();
};
struct VideoPrompt
{
    void Ask(char *, char *, int);
};
struct VideoScreen
{
    int unused[2], width;
};
struct VideoUI
{
    int unused;
    VideoPrompt *prompt;
    char gap[20];
    VideoScreen *screen;
};
struct VideoText
{
    char *Get(int);
};
extern "C"
{
    extern VideoPrefs *videoPrefs;
    extern VideoUI *videoUI;
    extern VideoText *videoText;
}
struct VideoMenu
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Help();
    char pad[253];
    int parent, unused;
    VideoOwner *owner;
    VideoButton *Child(int);
    void End(int);
    void Defaults();
    void Click(VideoButton *, int);
};
void VideoMenu::Click(VideoButton *p, int msg)
{
    VideoButton *a;
    int b;
    VideoExtra *c;
    int d, e, f;
    b = p->id;
    Field();
    switch (b)
    {
    case 2:
        owner->Apply(1);
        End(0);
        break;
    case 1:
        owner->Apply(0);
        End(0);
        break;
    case 9:
        Help();
        break;
    case 2090:
        Field();
        videoPrefs->Set0(p->checked);
        break;
    case 2048:
        Defaults();
        break;
    case 2091:
        Field();
        videoPrefs->Set1(p->checked);
        break;
    case 2400:
    case 2401:
    case 2402:
        videoPrefs->Set2(b - 2400);
        break;
    case 2403:
    case 2404:
    case 2405:
    case 2406:
    case 2407:
    case 2408:
    case 2409:
    case 2410:
    case 2411:
        videoPrefs->Set3(b - 2403);
        break;
    case 2415:
    case 2416:
        switch (b - 2415)
        {
        case 0:
            e = 800;
            f = 8;
            break;
        default:
            e = 640;
            f = 6;
            break;
        }
        a = Child(b);
        Field();
        d = a->State();
        if (d == 1)
        {
            Field();
            Field();
            if (videoUI->screen->width != e)
            {
                Field();
                videoUI->prompt->Ask(videoText->Get(16014), videoText->Get(16013), 2);
            }
            videoPrefs->Set4(f);
        }
        break;
    case 2776:
        c = new VideoExtra(owner, parent);
        c->Show();
        delete c;
        End(0);
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4665f3
inline void Field()
{
    return;
}
struct SortCol
{
    int pad[5], l, t, r, b, unused[2];
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y;
    }
};
struct SortList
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
    int pad[44], offset, size, rest[3], desc;
    void Order(int v)
    {
        desc = v;
        return;
    }
    int Current();
    int Count();
    void Get(int, char *);
    void Set(int, char *);
    void Sort();
    int Find(char *);
    void Select(int);
};
struct SortOwner
{
    SortList *Child(int);
};
extern "C"
{
    extern int sortField;
    extern char sortFlip[];
    int abs(int);
    char *strcpy(char *, const char *);
    void *memcpy(void *, const void *, unsigned);
}
struct SortBar
{
    SortOwner *owner;
    SortCol cols[6];
    int Click(int, int);
};
int SortBar::Click(int x, int y)
{
    SortCol *a;
    char b[284];
    SortList *c;
    char d[4], e[284];
    int f, g, h;
    a = cols;
    for (g = 1; g <= 6; g++)
    {
        if (a->Hit(x, y))
            break;
        a++;
    }
    if (g > 6)
        return 0;
    if (g == 3)
        g = 2;
    c = owner->Child(2002);
    if (sortField == g)
        sortFlip[g] ^= 1;
    else
        sortField = g;
    c->Order(sortFlip[g]);
    switch (abs(sortField))
    {
    case 2:
    case 3:
        c->offset = &b[10] - b;
        Field();
        c->size = 6;
        Field();
        break;
    case 4:
        c->offset = &b[71] - b;
        Field();
        c->size = 13;
        Field();
        break;
    case 5:
        c->offset = &b[84] - b;
        Field();
        c->size = 51;
        Field();
        break;
    case 6:
        c->offset = &b[139] - b;
        Field();
        c->size = 144;
        Field();
        break;
    default:
        c->offset = &b[135] - b;
        Field();
        c->size = 4;
        Field();
    }
    f = c->Current();
    h = c->Count();
    for (g = 0; g < h; g++)
    {
        c->Get(g, b);
        memcpy(d, b + 135, 3);
        d[3] = 0;
        if (g == f)
            strcpy(e, b);
        c->Set(g, b);
    }
    c->Sort();
    if (f >= 0)
    {
        g = c->Find(e);
        if (g >= 0)
            c->Select(g);
    }
    c->Refresh();
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x4febad
extern "C"
{
    __declspec(dllimport) int __stdcall OpenFile(char *, char *, int);
    __declspec(dllimport) int __stdcall _lclose(int);
    __declspec(dllimport) int __stdcall _llseek(int, int, int);
    __declspec(dllimport) int __stdcall _lread(int, void *, int);
    extern float archiveRatio;
}
struct TexHead
{
    int magic, count, images, io, ro, po, fo;
};
struct TexImage
{
    int width, height, other[7];
    TexImage();
    ~TexImage();
};
struct TexRef
{
    int flags;
    int index;
    int other[3];
};
struct TexPair
{
    int x, y;
};
struct TexArchive
{
    int file;
    TexPair *pairs;
    int *flags;
    int gap[4];
    char *buffer;
    int unused[2], small;
    char pad[88];
    TexImage *images;
    int temp;
    TexRef *refs;
    void First(int);
    void Second(int);
    void Load(char *, int, int);
};
void TexArchive::Load(char *path, int n, int kind)
{
    int a;
    TexHead c;
    TexImage *d;
    int e, f, g;
    char h[136];
    e = OpenFile(path, h, 0);
    if (e == -1)
        return;
    if (!_lread(e, &c, 28))
    {
        _lclose(e);
        return;
    }
    images = new TexImage[c.images];
    if (_llseek(e, c.io, 0) == -1)
    {
        _lclose(e);
        return;
    }
    if (!_lread(e, images, c.images * 36))
    {
        _lclose(e);
        return;
    }
    refs = new TexRef[c.count];
    if (_llseek(e, c.ro, 0) == -1)
    {
        _lclose(e);
        return;
    }
    if (!_lread(e, refs, c.count * 20))
    {
        _lclose(e);
        return;
    }
    pairs = new TexPair[c.count];
    if (_llseek(e, c.po, 0) == -1)
    {
        _lclose(e);
        return;
    }
    if (!_lread(e, pairs, c.count * 8))
    {
        _lclose(e);
        return;
    }
    flags = new int[c.images];
    if (_llseek(e, c.fo, 0) == -1)
    {
        _lclose(e);
        return;
    }
    if (!_lread(e, flags, c.images * 4))
    {
        _lclose(e);
        return;
    }
    n = (int)(n * archiveRatio);
    if (kind)
        First(n >> (small != 0));
    else
        Second(n >> (small != 0));
    file = e;
    if (small)
    {
        a = 0;
        for (g = 0; g < c.count; g++)
        {
            d = &images[refs[g].other[refs[g].index]];
            f = d->height * d->width;
            if (f > a)
                a = f;
        }
        buffer = new char[a];
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4eed21
struct HitTexture
{
    int w, h, pad[3], flags;
};
struct HitFace
{
    short pad[3], id;
    int tag;
};
struct HitVertex
{
    float x, y, z, rhw;
    int color, spec;
    float u, v;
};
struct HitWorld
{
    char pad[948];
    HitVertex *vertices;
    int unused, *index, *kind, count;
    HitFace **faces;
};
struct HitDriver
{
    virtual void v0();
    virtual int Depth();
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual char *Map(int, int *);
    virtual void Release(int);
};
extern "C"
{
    extern short hit15, hit16;
    extern float hitOne, hitZero;
}
struct HitScene
{
    char pad[272];
    HitDriver *driver;
    HitWorld *world;
    char gap[2156];
    int mode;
    int Inside(int, int, int, int);
    HitTexture *Info(int);
    void Weights(int, int, int, float *);
    int Pick(int, int);
};
int HitScene::Pick(int x, int y)
{
    short a;
    int b, c, d, e;
    float f, g, h;
    int *i;
    float j;
    int k;
    signed char l;
    int m;
    struct
    {
        float t[4];
        HitVertex *p;
        int pitch;
        HitTexture *tex;
        char *data;
        int id, n;
    } o;
    b = 0;
    for (k = world->count; k; k--)
    {
        i = &world->index[k - 1];
        if (Inside(x, y, *i, world->kind[k - 1]))
        {
            o.tex = Info(world->faces[k - 1]->id);
            if (o.tex && !(o.tex->flags & 4) && (o.tex->flags & 1))
            {
                g = h = j = 0;
                o.p = &world->vertices[*i];
                Weights(x, y, *i, o.t);
                f = hitOne / o.t[3];
                for (o.n = 0; o.n < 3; o.n++, o.p++)
                {
                    j += o.t[o.n] * o.p->rhw;
                    g += o.t[o.n] * o.p->u * o.p->rhw;
                    h += o.t[o.n] * ((float *)&o.p->rhw)[0] * ((float *)o.p)[7];
                }
                o.p -= 3;
                j = ((float *)&f)[0] * j;
                j = hitOne / j * f;
                g *= j;
                h *= j;
                if (mode == 3 && o.p->color)
                {
                    g /= o.tex->w;
                    h /= o.tex->h;
                }
                if (g > hitZero && h > hitZero && g < hitOne && h < hitOne)
                {
                    c = (int)(g * o.tex->w);
                    d = (int)(h * o.tex->h);
                    o.id = world->faces[k - 1]->id;
                    if (o.id >= 0)
                    {
                        if (driver->Depth() > 8)
                        {
                            c <<= 1;
                            o.data = driver->Map(o.id, &o.pitch);
                            a = *(short *)(o.data + ((d - 0 - 0 - 0 - 0 - 0 - 0) * o.pitch + c));
                            driver->Release(o.id);
                            if (driver->Depth() == 15 && a - 0 == hit15)
                                continue;
                            if (driver->Depth() == 16 && a - 0 == hit16)
                                continue;
                        }
                        else
                        {
                            o.data = driver->Map(o.id, &o.pitch);
                            l = o.data[(d - 0 - 0 - 0 - 0 - 0 - 0) * o.pitch + c];
                            driver->Release(o.id);
                            if (!l)
                                continue;
                        }
                    }
                }
            }
            return world->faces[k - 1]->tag & 0x7fff;
        }
    }
    return -1;
}
#endif
