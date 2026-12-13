#pragma pack(1)
#if RETAIL_ROUTINE == 0x4f61ca
inline void Field()
{
    return;
}
inline void *operator new(unsigned, void *p)
{
    return p;
}
struct ChainVertex
{
    int data[5];
    unsigned y;
    float u, v;
};
struct ChainInfo
{
    short pad[3], texture;
};
struct ChainTexture
{
    int pad[2], w, h, flags, more, skip, last;
};
struct ChainFace;
struct ChainBuilder
{
    int data[12];
    ChainBuilder();
    int Setup(ChainFace *, ChainVertex *, int);
};
struct ChainEdge
{
    ChainEdge *next;
    float x, dx, pad;
    unsigned y;
    float u, du, v, dv, w, dw;
    ChainEdge(ChainFace *, ChainBuilder *, int, int);
};
struct ChainFace
{
    float pad, w, left, right, dr, pad2[2];
    unsigned y;
    float dl, v, u, dw, dv, du;
    unsigned endLeft, endRight;
    int texture, mask;
    ChainEdge *le, *re;
    int extra[4];
    ChainFace(ChainVertex *);
};
extern "C"
{
    extern float chainAdjust;
    void chainConvert(ChainVertex *, int);
}
struct ChainRaster
{
    char pad[0x164];
    ChainFace *faces;
    int faceCount, gap[3];
    ChainEdge *edges;
    int edgeCount, space[3];
    ChainTexture *textures;
    void Build(ChainVertex *, int *, int *, ChainInfo **, int);
};
void ChainRaster::Build(ChainVertex *points, int *starts, int *counts, ChainInfo **info, int total)
{
    int a;
    ChainBuilder b;
    unsigned c, d;
    int e;
    ChainBuilder *f;
    int g, h, i;
    ChainEdge *j;
    ChainVertex *k;
    int l;
    float m;
    int n;
    struct
    {
        int tex, num, len, high;
        float scale;
        ChainVertex *base;
        ChainFace *face;
        ChainEdge *list[100];
    } o;
    f = &b;
    if (total > 0)
    {
        a = counts[total - 1] + starts[total - 1];
        chainConvert(points, a);
        o.base = points;
        for (h = 0; h - 0 - 0 - 0 - 0 < total; h++)
        {
            o.tex = info[h]->texture;
            if ((textures - 0 - 0 - 0 - 0)[o.tex].skip)
                continue;
            g = (textures - 0 - 0 - 0 - 0)[o.tex].flags & 1;
            o.num = counts[h];
            m = (textures - 0 - 0 - 0 - 0)[o.tex].w - chainAdjust;
            o.scale = (textures - 0 - 0 - 0 - 0)[o.tex].h - chainAdjust;
            o.base = points + starts[h];
            k = o.base;
            for (l = 0; o.num > l; l++)
            {
                k->u *= m;
                k->v *= o.scale;
                k++;
            }
            c = o.base->y;
            d = o.base->y;
            k = o.base + 1;
            n = 0;
            o.high = 0;
            for (l = 1; o.num > l; l++)
            {
                if (k->y < c)
                {
                    c = k->y;
                    n = l;
                }
                if (k->y > d)
                {
                    d = k->y;
                    o.high = l;
                }
                k++;
            }
            if (d != c)
            {
                for (;;)
                {
                    e = n + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[n - 0].y)
                        break;
                    n = e;
                }
                for (;;)
                {
                    e = o.high + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[o.high - 0].y)
                        break;
                    o.high = e;
                }
                faceCount++;
                Field();
                o.face = faces + faceCount - 1;
                o.face->texture = o.tex;
                if (g)
                    o.face->mask = 1;
                else
                    o.face->mask = 0;
                o.face = new (o.face) ChainFace(o.base);
                if (b.Setup(o.face, o.base, o.num) == -1)
                {
                    faceCount--;
                    continue;
                }
                o.face->y = c;
                l = n;
                o.len = 0;
                for (;;)
                {
                    if (o.base[l - 0].y == d)
                        break;
                    e = l + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[l - 0].y)
                    {
                        edgeCount++;
                        Field();
                        j = edges + edgeCount - 1;
                        o.list[o.len] = new (j) ChainEdge(o.face, f, l, e);
                        o.len++;
                    }
                    l = e;
                }
                for (i = 0; o.len - 1 > i; i++)
                    o.list[i]->next = o.list[i + 1];
                o.list[o.len - 1]->next = 0;
                o.face->re = o.list[0];
                j = o.face->re;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->right = j->x;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->dl = j->dx;
                o.face->endRight = j->y;
                o.face->re = j->next;
                l = o.high;
                o.len = 0;
                for (;;)
                {
                    if (o.base[l - 0].y == c)
                        break;
                    e = l + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[l - 0].y)
                    {
                        edgeCount++;
                        Field();
                        j = edges + edgeCount - 1;
                        o.list[o.len] = new (j) ChainEdge(o.face, f, e, l);
                        o.len++;
                    }
                    l = e;
                }
                for (i = o.len - 1; i > 0; i--)
                    o.list[i]->next = o.list[i - 1];
                o.list[0]->next = 0;
                o.face->le = o.list[o.len - 1];
                j = o.face->le;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->left = j->x;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->w = j->u;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->v = j->v;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->u = j->w;
                o.face->endLeft = j->y;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->dr = j->dx;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->dw = j->du;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->dv = j->dv;
                (o.face - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->du = j->dw;
                o.face->le = j->next;
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f6997
inline void Field()
{
    return;
}
inline void *operator new(unsigned, void *p)
{
    return p;
}
struct ChainVertex
{
    int data[5];
    unsigned y;
    float u, v;
};
struct ChainInfo
{
    short pad[3], texture;
};
struct ChainTexture
{
    int pad[2], w, h, flags, more, skip, last;
};
struct ChainFace;
struct ChainBuilder
{
    int data[12];
    ChainBuilder();
    int Setup(ChainFace *, ChainVertex *, int);
};
struct ChainEdge
{
    ChainEdge *next;
    float x, dx, pad;
    unsigned y;
    float u, du, v, dv, w, dw;
    ChainEdge(ChainFace *, ChainBuilder *, int, int);
};
struct ChainFace
{
    float pad, w, left, right, dr, pad2[2];
    unsigned y;
    float dl, v, u, dw, dv, du;
    unsigned endLeft, endRight;
    int texture, mask;
    ChainEdge *le, *re;
    int extra[4];
    ChainFace(ChainVertex *);
};
extern "C"
{
    extern float chainAdjust, chainOffset;
    extern int chainQuit;
    void chainPump(int);
    void chainBegin();
    void chainEnd();
    void chainA(ChainFace *);
    void chainB(ChainFace *);
    void chainC(ChainFace *);
    void chainD(ChainFace *);
    void chainConvert(ChainVertex *, int);
}
struct ChainRaster
{
    int pad[3], mode;
    char gap0[0x154];
    ChainFace *faces;
    int faceCount, gap[3];
    ChainEdge *edges;
    int edgeCount, space[3];
    ChainTexture *textures;
    void Render(ChainVertex *, int *, int *, ChainInfo **, int);
};
void ChainRaster::Render(ChainVertex *points, int *starts, int *counts, ChainInfo **info, int total)
{
    int a;
    ChainBuilder b;
    unsigned c, d;
    int e;
    ChainBuilder *f;
    int g, h, i;
    ChainEdge *j;
    ChainVertex *k;
    int l;
    float m;
    int n;
    struct
    {
        int timer, tex, num, len, high;
        float scale;
        ChainVertex *base;
        ChainFace *face;
        ChainEdge *list[100];
    } o;
    f = &b;
    if (total > 0)
    {
        o.timer = 300;
        a = counts[total - 1] + starts[total - 1];
        chainConvert(points, a);
        o.base = points;
        for (h = 0; total - 0 - 0 - 0 > h; h++)
        {
            if (!--o.timer)
            {
                chainPump(-1);
                o.timer = 300;
                if (chainQuit)
                    return;
            }
            o.tex = info[h]->texture;
            if ((textures - 0 - 0 - 0 - 0)[o.tex].skip)
                continue;
            g = (textures - 0 - 0 - 0 - 0)[o.tex].flags & 1;
            o.num = counts[h];
            m = (textures - 0 - 0 - 0 - 0)[o.tex].w - chainOffset;
            o.scale = (textures - 0 - 0 - 0 - 0)[o.tex].h - chainOffset;
            o.base = points + starts[h];
            k = o.base;
            k->data[4] = 1;
            for (l = 0; o.num > l; l++)
            {
                k->u = k->u * m + chainAdjust;
                k->v = k->v * o.scale + chainAdjust;
                k++;
            }
            c = o.base->y;
            d = o.base->y;
            k = o.base + 1;
            n = 0;
            o.high = 0;
            for (l = 1; o.num > l; l++)
            {
                if (k->y < c)
                {
                    c = k->y;
                    n = l;
                }
                if (k->y > d)
                {
                    d = k->y;
                    o.high = l;
                }
                k++;
            }
            if (c - 0 - 0 - 0 != d)
            {
                for (;;)
                {
                    e = n + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[n - 0 - 0 - 0 - 0 - 0 - 0].y)
                        break;
                    n = e;
                }
                for (;;)
                {
                    e = o.high + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[o.high - 0 - 0 - 0 - 0 - 0 - 0].y)
                        break;
                    o.high = e;
                }
                faceCount++;
                Field();
                o.face = faces + faceCount - 1;
                o.face->texture = o.tex;
                if (g)
                    o.face->mask = 1;
                else
                    o.face->mask = 0;
                o.face = new (o.face) ChainFace(o.base);
                if (b.Setup(o.face, o.base, o.num) == -1)
                {
                    faceCount--;
                    continue;
                }
                o.face->y = c;
                l = n;
                o.len = 0;
                for (;;)
                {
                    if (o.base[l - 0].y == d)
                        break;
                    e = l + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[l - 0].y)
                    {
                        edgeCount++;
                        Field();
                        j = edges + edgeCount - 1;
                        o.list[o.len] = new (j) ChainEdge(o.face, f, l, e);
                        o.len++;
                    }
                    l = e;
                }
                for (i = 0; o.len - 1 > i; i++)
                    o.list[i]->next = o.list[i + 1];
                o.list[o.len - 1]->next = 0;
                o.face->re = o.list[0];
                j = o.face->re;
                (o.face)->right = j->x;
                (o.face)->dl = j->dx;
                o.face->endRight = j->y;
                o.face->re = j->next;
                l = o.high;
                o.len = 0;
                for (;;)
                {
                    if (o.base[l - 0].y == c)
                        break;
                    e = l + 1;
                    if (o.num <= e)
                        e = 0;
                    if (o.base[e - 0 - 0 - 0].y != o.base[l - 0].y)
                    {
                        edgeCount++;
                        Field();
                        j = edges + edgeCount - 1;
                        o.list[o.len] = new (j) ChainEdge(o.face, f, e, l);
                        o.len++;
                    }
                    l = e;
                }
                for (i = o.len - 1; i > 0; i--)
                    o.list[i]->next = o.list[i - 1];
                o.list[0]->next = 0;
                o.face->le = o.list[o.len - 1];
                j = o.face->le;
                (o.face)->left = j->x;
                (o.face)->w = j->u;
                (o.face)->v = j->v;
                (o.face)->u = j->w;
                o.face->endLeft = j->y;
                (o.face)->dr = j->dx;
                (o.face)->dw = j->du;
                (o.face)->dv = j->dv;
                (o.face)->du = j->dw;
                o.face->le = j->next;
                chainBegin();
                if (!mode)
                {
                    if (!(o.face->mask & 1))
                        chainA(o.face);
                    else
                        chainB(o.face);
                }
                else
                {
                    if (!(o.face->mask & 1))
                        chainC(o.face);
                    else
                        chainD(o.face);
                }
                chainEnd();
                edgeCount = 0;
                space[1] = 1;
                Field();
                faceCount = 0;
                gap[1] = 1;
                Field();
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f4b2d
inline void Field()
{
    return;
}
struct TrackBase
{
    int vt, pad[4], u, v;
    char rest[0x154 - 28];
    unsigned budget;
    int error;
    TrackBase();
    ~TrackBase();
};
struct TrackFace
{
    int pad[24];
    TrackFace();
    ~TrackFace();
};
struct TrackEdge
{
    int pad[11];
    TrackEdge();
};
struct TrackFrames
{
    TrackFace *raw, *aligned;
    int count, failed, ready;
    TrackFrames()
    {
        int a, b;
        b = 0;
        b++;
        failed = 0;
        ready = 1;
        count = 0;
        raw = new TrackFace[b + 2];
        a = 32 - (int)raw % 32;
        aligned = (TrackFace *)((char *)raw + a);
        if (!raw)
        {
            failed = 1;
            ready = 0;
        }
        return;
    }
    ~TrackFrames();
};
struct TrackTextures
{
    TrackEdge *raw, *aligned;
    int count, failed, ready;
    TrackTextures()
    {
        int a, b;
        b = 0;
        b++;
        failed = 0;
        ready = 1;
        count = 0;
        raw = new TrackEdge[b + 104];
        a = 32 - (int)raw % 32;
        aligned = (TrackEdge *)((char *)raw + a);
        if (!raw)
        {
            failed = 1;
            ready = 0;
        }
        return;
    }
    ~TrackTextures();
};
struct TrackMode
{
    int pad[3];
};
struct TrackDevice
{
    char pad[0x187a];
    int index;
    TrackMode modes[1];
    void Width(int *);
    void Height(int *);
    int Red();
    int Green();
    int Blue();
};
struct TrackTexture
{
    int a, b, c, d, e, f, g, h;
};
struct TrackChannel
{
    char bits[10];
};
struct TrackMemory
{
    unsigned size, load, total, data[5];
};
struct TrackSetup
{
    int v[11];
};
extern "C"
{
    extern int trackVtable;
    void trackMask(TrackChannel *, int);
    void trackColor(short *, TrackChannel *, int, int, int);
    void track565();
    void track555();
    void trackBuffers(TrackTexture *, short *);
    __declspec(dllimport) void __stdcall GlobalMemoryStatus(TrackMemory *);
    __declspec(dllimport) unsigned __stdcall timeGetTime();
}
struct TrackRenderer : TrackBase
{
    short *buffer;
    TrackFrames frames;
    TrackTextures edges;
    int spare;
    TrackTexture *textures;
    int used, ok;
    TrackDevice *device;
    int w, h;
    char gap[0x210 - 0x1a4];
    int dirty;
    TrackChannel channels[3];
    short black;
    int levels, top, bottom, left, right, width, height;
    TrackMode *mode;
    unsigned tick;
    int state[6];
    void (*draw)();
    void Setup(TrackSetup *);
    TrackRenderer(TrackDevice *, int);
};
TrackRenderer::TrackRenderer(TrackDevice *dev, int flags)
{
    int a[3];
    TrackMemory b;
    int c;
    TrackSetup d;
    int e;
    vt = (int)&trackVtable;
    device = dev;
    if (device)
    {
        device->Width(&w);
        device->Height(&h);
    }
    else
    {
        ok = 0;
        error = 0x89000001;
        return;
    }
    ok = 1;
    used = 0;
    dirty = 0;
    levels = 0x3f000000;
    Field();
    mode = device->modes + device->index;
    width = 640;
    height = 480;
    top = 0;
    bottom = height - 1;
    left = 0;
    right = width - 1;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0;
    state[3] = 0;
    state[4] = 0;
    state[5] = 0;
    buffer = 0;
    buffer = new short[640 * 480];
    if (!buffer)
    {
        ok = 0;
        error = 0x89000002;
        return;
    }
    dirty = 0;
    error = 0;
    b.size = 32;
    GlobalMemoryStatus(&b);
    budget = b.total >> 1;
    textures = new TrackTexture[256];
    if (!textures)
    {
        ok = 0;
        return;
    }
    used = 0;
    for (c = 0; c < 256; c++)
    {
        (textures - 0 - 0 - 0)[c].a = 0;
        (textures - 0 - 0 - 0)[c].b = 0;
        (textures - 0 - 0 - 0)[c].c = 0;
        (textures - 0 - 0 - 0)[c].d = 0;
        (textures - 0 - 0 - 0)[c].e = 0;
        (textures - 0 - 0 - 0)[c].f = -1;
        (textures - 0 - 0 - 0)[c].g = 0;
        (textures - 0 - 0 - 0)[c].h = 0;
    }
    a[0] = dev->Red();
    a[1] = dev->Green();
    a[2] = dev->Blue();
    for (e = 0; e < 3; e++)
        trackMask(channels + e, a[e]);
    trackColor(&black, channels, 0, 0, 0);
    if (a[1] == 0x7e0)
        draw = track565;
    else
        draw = track555;
    u = -1;
    v = -1;
    d.v[0] = 1;
    d.v[1] = 2;
    d.v[2] = 0;
    d.v[3] = 0;
    d.v[4] = 0;
    d.v[5] = 0;
    d.v[6] = 0;
    d.v[7] = 0;
    d.v[8] = 0;
    d.v[9] = 0;
    d.v[10] = 0;
    Setup(&d);
    trackBuffers(textures, buffer);
    tick = timeGetTime();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f7ee8
extern "C" void *memset(void *, int, unsigned);
struct TrackDigits
{
    char pad[0x15c];
    short *pixels;
    char gap[0xd8];
    int top, bottom, left;
    void Number(int, int, int, int, int);
};
void TrackDigits::Number(int places, int value, int x, int y, int color)
{
    int a, b, c[10], d;
    short e;
    int f, g;
    e = (short)color;
    f = 0;
    c[0] = 0;
    while (value)
    {
        c[f] = value % 10;
        value /= 10;
        f++;
    }
    a = x;
    b = 14 * places;
    g = (top + y) * 640 + left + a;
    for (d = 0; d < 7; d++)
    {
        memset(pixels + g, 0, b);
        g += 640;
    }
    if (!f)
        f++;
    for (d = f - 1; d >= 0; d--)
    {
        g = (top + y) * 640 + left + a;
        switch (c[d])
        {
        case 0:
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        case 1:
            (pixels - 0 - 0 - 0)[g + 2] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        case 2:
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            break;
        case 3:
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        case 4:
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        case 5:
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        case 6:
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        case 7:
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            break;
        case 8:
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        case 9:
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 4] = e;
            g += 640;
            (pixels - 0 - 0 - 0)[g + 0] = e;
            (pixels - 0 - 0 - 0)[g + 1] = e;
            (pixels - 0 - 0 - 0)[g + 2] = e;
            (pixels - 0 - 0 - 0)[g + 3] = e;
            break;
        }
        a += 7;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x504ae2
struct ClipVertex
{
    float x, y, z, w, u, v, distance[5];
    int flags;
};
struct ClipPlane
{
    float x, y, z, limit;
};
extern "C"
{
    extern ClipVertex clipA[], clipB[];
    float clipDot(ClipVertex *, ClipPlane *);
}
struct PolygonView
{
    char pad[0x330];
    ClipPlane plane[5];
    int Clip(ClipVertex **, ClipVertex *, short *, short *);
};
int PolygonView::Clip(ClipVertex **out, ClipVertex *src, short *count, short *idx)
{
    int a;
    ClipVertex *b, *c, *d, *e;
    float f, g;
    ClipVertex *h, *i;
    int j, k, l;
    a = 0;
    l = *count;
    for (k = 0; *count > k; k++)
    {
        clipA[k] = src[idx[k]];
        a |= clipA[k].flags;
    }
    c = clipA;
    b = clipB;
    if (a & 16)
    {
        j = 0;
        a = 0;
        d = b;
        h = c;
        for (k = 0; l - 0 - 0 - 0 - 0 > k; k++)
        {
            e = c + (k + 1) % l;
            if (!(h->flags & 16))
            {
                *d = *h;
                a |= d->flags;
                j++;
                d++;
            }
            if (((e - 0 - 0 - 0 - 0 - 0)->flags ^ h->flags) & 16)
            {
                f = h->distance[4];
                g = (plane[4].limit - f) / (e->distance[4] - f);
                d->x = (e->x - h->x) * g + h->x;
                d->y = (e->y - h->y) * g + h->y;
                d->z = (e->z - h->z) * g + h->z;
                d->u = (e->u - h->u) * g + h->u;
                d->v = (e->v - h->v) * g + h->v;
                d->distance[0] = clipDot(d, plane + 0);
                d->distance[1] = clipDot(d, plane + 1);
                d->distance[2] = clipDot(d, plane + 2);
                d->distance[3] = clipDot(d, plane + 3);
                d->flags = ((e - 0 - 0 - 0 - 0 - 0)->flags | h->flags) & ~16;
                if ((d->flags & 1) && plane[0].limit <= d->distance[0])
                    d->flags &= ~1;
                if ((d->flags & 2) && plane[1].limit <= d->distance[1])
                    d->flags &= ~2;
                if ((d->flags & 4) && plane[2].limit <= d->distance[2])
                    d->flags &= ~4;
                if ((d->flags & 8) && plane[3].limit <= d->distance[3])
                    d->flags &= ~8;
                a |= d->flags;
                j++;
                d++;
            }
            h++;
        }
        if (!a)
        {
            *out = b;
            return j;
        }
        i = c;
        c = b;
        b = i;
        l = j;
    }
    if (a & 1)
    {
        j = 0;
        a = 0;
        h = c;
        d = b;
        for (k = 0; l - 0 - 0 - 0 - 0 > k; k++)
        {
            e = c + (k + 1) % l;
            if (!(h->flags & 1))
            {
                *d = *h;
                a |= d->flags;
                j++;
                d++;
            }
            if (((e - 0 - 0 - 0 - 0 - 0)->flags ^ h->flags) & 1)
            {
                f = h->distance[0];
                g = (plane[0].limit - f) / (e->distance[0] - f);
                d->x = (e->x - h->x) * g + h->x;
                d->y = (e->y - h->y) * g + h->y;
                d->z = (e->z - h->z) * g + h->z;
                d->u = (e->u - h->u) * g + h->u;
                d->v = (e->v - h->v) * g + h->v;
                d->distance[1] = clipDot(d, plane + 1);
                d->distance[2] = clipDot(d, plane + 2);
                d->distance[3] = clipDot(d, plane + 3);
                d->flags = ((e - 0 - 0 - 0 - 0 - 0)->flags | h->flags) & ~3;
                if ((d->flags & 4) && plane[2].limit <= d->distance[2])
                    d->flags &= ~4;
                if ((d->flags & 8) && plane[3].limit <= d->distance[3])
                    d->flags &= ~8;
                a |= d->flags;
                j++;
                d++;
            }
            h++;
        }
        if (!a)
        {
            *out = b;
            return j;
        }
        i = c;
        c = b;
        b = i;
        l = j;
    }
    if (a & 2)
    {
        j = 0;
        a = 0;
        d = b;
        h = c;
        for (k = 0; l - 0 - 0 - 0 - 0 > k; k++)
        {
            e = c + (k + 1) % l;
            if (!(h->flags & 2))
            {
                *d = *h;
                a |= d->flags;
                j++;
                d++;
            }
            if (((e - 0 - 0 - 0 - 0 - 0)->flags ^ h->flags) & 2)
            {
                f = h->distance[1];
                g = (plane[1].limit - f) / (e->distance[1] - f);
                d->x = (e->x - h->x) * g + h->x;
                d->y = (e->y - h->y) * g + h->y;
                d->z = (e->z - h->z) * g + h->z;
                d->u = (e->u - h->u) * g + h->u;
                d->v = (e->v - h->v) * g + h->v;
                d->distance[2] = clipDot(d, plane + 2);
                d->distance[3] = clipDot(d, plane + 3);
                d->flags = ((e - 0 - 0 - 0 - 0 - 0)->flags | h->flags) & ~2;
                if ((d->flags & 4) && plane[2].limit <= d->distance[2])
                    d->flags &= ~4;
                if ((d->flags & 8) && plane[3].limit <= d->distance[3])
                    d->flags &= ~8;
                a |= d->flags;
                j++;
                d++;
            }
            h++;
        }
        if (!a)
        {
            *out = b;
            return j;
        }
        i = c;
        c = b;
        b = i;
        l = j;
    }
    if (a & 8)
    {
        j = 0;
        a = 0;
        d = b;
        h = c;
        for (k = 0; l - 0 - 0 - 0 - 0 > k; k++)
        {
            e = c + (k + 1) % l;
            if (!(h->flags & 8))
            {
                *d = *h;
                a |= d->flags;
                j++;
                d++;
            }
            if (((e - 0 - 0 - 0 - 0 - 0)->flags ^ h->flags) & 8)
            {
                f = h->distance[3];
                g = (plane[3].limit - f) / (e->distance[3] - f);
                d->x = (e->x - h->x) * g + h->x;
                d->y = (e->y - h->y) * g + h->y;
                d->z = (e->z - h->z) * g + h->z;
                d->u = (e->u - h->u) * g + h->u;
                d->v = (e->v - h->v) * g + h->v;
                d->distance[2] = clipDot(d, plane + 2);
                d->flags = 0;
                j++;
                d++;
            }
            h++;
        }
        if (!a)
        {
            *out = b;
            return j;
        }
        i = c;
        c = b;
        b = i;
        l = j;
    }
    if (a & 4)
    {
        j = 0;
        d = b;
        h = c;
        for (k = 0; l - 0 - 0 - 0 - 0 > k; k++)
        {
            e = c + (k + 1) % l;
            if (!(h->flags & 4))
            {
                *d = *h;
                j++;
                d++;
            }
            if (((e - 0 - 0 - 0 - 0 - 0)->flags ^ h->flags) & 4)
            {
                f = h->distance[2];
                g = (plane[2].limit - f) / (e->distance[2] - f);
                d->x = (e->x - h->x) * g + h->x;
                d->y = (e->y - h->y) * g + h->y;
                d->z = (e->z - h->z) * g + h->z;
                d->u = (e->u - h->u) * g + h->u;
                d->v = (e->v - h->v) * g + h->v;
                d->flags = 0;
                j++;
                d++;
            }
            h++;
        }
    }
    *out = b;
    return j;
}
#endif
