#pragma pack(1)
#if RETAIL_ROUTINE == 0x450f1d
inline void Field()
{
    return;
}
struct CuePoint
{
    short x, y;
};
struct CueSpace
{
    void Get(int, CuePoint *);
};
extern "C"
{
    extern CueSpace *cueSpace;
    extern CuePoint cueEar;
    extern short cueHeading;
    extern double cueTenths, cueDegrees, cueMin, cueHalf, cueFull;
    extern char cueFormat[];
    double sin(double);
    double cos(double);
    double sqrt(double);
    int abs(int);
    int sprintf(char *, const char *, ...);
}
struct CueDistance
{
    int pad[5];
    char *pc;
    short Range();
    void Position();
};
void CueDistance::Position()
{
    int a;
    double b, c;
    int d, e, f, g;
    short h;
    double i;
    int j;
    struct
    {
        char *q, *p;
        int o;
        CuePoint n;
        int pad;
        short m;
        short align;
        double l;
        char k[80];
    } o;
    o.p = pc++;
    *(char *)&o.o = *o.p;
    Field();
    o.q = pc++;
    Field();
    j = *o.q;
    h = Range();
    cueSpace->Get(j, &o.n);
    Field();
    a = o.n.x - cueEar.x;
    Field();
    g = o.n.y - cueEar.y;
    Field();
    Field();
    o.l = cueHeading % 10 * cueTenths + cueHeading / 10;
    o.l /= cueDegrees;
    c = sin(o.l);
    b = cos(o.l);
    d = (int)(a * b - g * c);
    f = abs((int)(g * b + a * c));
    i = sqrt((double)(f * f + d * d));
    sprintf(o.k, cueFormat, i);
    o.m = 100 - (short)(i / h);
    if (o.m < 0)
        o.m = 0;
    if ((b = f / i) < cueMin)
        b = 0.175;
    if (d < 0)
        e = (int)(((double *)&b)[0] * cueHalf);
    else
        e = (int)(cueFull - ((double *)&b)[0] * cueHalf);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a6653
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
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
struct ClipData
{
    int flags;
    char *first;
};
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    void refPixels(char **);
    void refClip(int *);
}
struct CloneSurface
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual CloneSurface *Make(int, int);
    int unused, w, h, pad[4];
    Rect limit, clip;
    ClipData data;
    char *second;
    char gap[48];
    int share;
    char tail[120];
    CloneSurface *Clone();
};
CloneSurface *CloneSurface::Clone()
{
    ClipData a;
    CloneSurface *b;
    char *c, *d;
    Rect e;
    char *f, *g;
    Rect h, i, j, k;
    int l, m;
    Rect n;
    b = Make(0, 0);
    c = b->data.first;
    Field();
    f = c;
    ::operator delete(f);
    d = b->second;
    Field();
    g = d;
    ::operator delete(g);
    memcpy(&a, &data, 8);
    data.flags = (unsigned)data.flags | 1;
    data.flags = (unsigned)data.flags | 2;
    data.flags = (unsigned)data.flags | 4;
    data.flags = (unsigned)data.flags | 8;
    memcpy(b, this, 248);
    memcpy(&data, &a, 8);
    n = clip;
    h = b->clip;
    l = b->h - 1;
    m = b->w - 1;
    i.Set(0, 0, m, l);
    b->clip = *n.Intersect(&j, i);
    b->limit = *b->limit.Intersect(&k, b->clip);
    e = h;
    Field();
    if (share)
    {
        refPixels(&b->data.first);
        refClip(&b->share);
    }
    return b;
}
#endif

#if RETAIL_ROUTINE == 0x4eaf64
struct SoundVector
{
    float x, y, z;
};
struct VoiceParams
{
    int size, a, b, c, d;
    float gain;
};
struct SoundInfo
{
    int flags;
    char *data;
    SoundVector position, velocity;
    float gain;
    int a, c, b, d;
};
struct VoiceDevice;
struct DeviceOps
{
    void *pad[4];
    int(__stdcall *Get)(VoiceDevice *, VoiceParams *);
    void *gap[7];
    int(__stdcall *Set)(VoiceDevice *, VoiceParams *);
    int(__stdcall *Reset)(VoiceDevice *, int);
    int(__stdcall *Velocity)(VoiceDevice *, SoundVector *);
    void *unused;
    int(__stdcall *Position)(VoiceDevice *, SoundVector *);
};
struct VoiceDevice
{
    DeviceOps *ops;
};
struct LiveVoice
{
    int pad, size, gap[9];
    char *data;
    int active, length, cursor, played, loops, repeat, priority, misc;
    float gain;
    char more[0x40a4 - 0x54];
    int state;
    SoundInfo *source, *current;
    int unused[6];
    VoiceDevice *device, *flat, *spatial;
};
extern "C" int readVoiceHeader(char *, LiveVoice *);
struct SoundPool
{
    int pad[3];
    LiveVoice *slots[52];
    float volume;
    int gap[5], ready;
    int FreeSlot();
    int Prepare(SoundInfo *, int, int);
};
int SoundPool::Prepare(SoundInfo *p, int repeat, int priority)
{
    int a;
    SoundInfo *b;
    VoiceParams c;
    SoundVector d;
    int e;
    LiveVoice *f;
    if (!ready)
        return -1;
    e = FreeSlot();
    if (e == -1)
        return e;
    f = slots[e];
    f->gain = 1;
    f->source = p;
    b = p;
    f->current = b;
    f->active = 1;
    f->state = 0;
    f->loops = repeat;
    f->repeat = repeat;
    f->priority = priority;
    a = readVoiceHeader(p->data, f);
    f->length = f->size - 36;
    f->data = p->data + a;
    f->cursor = 0;
    f->played = 0;
    if (p->flags & 2)
    {
        f->device = f->spatial;
        f->device->ops->Reset(f->device, 0);
        c.size = 24;
        c.a = b->a;
        c.b = b->b;
        c.c = b->c;
        c.d = b->d;
        c.gain = f->gain * b->gain * volume;
        f->device->ops->Set(f->device, &c);
        d.x = b->position.x;
        d.y = b->position.y;
        d.z = -b->position.z;
        f->device->ops->Position(f->device, &d);
        d.x = b->velocity.x;
        d.y = b->velocity.y;
        d.z = b->velocity.z;
        f->device->ops->Velocity(f->device, &d);
    }
    else
    {
        f->device = f->flat;
        f->device->ops->Reset(f->device, 0);
        c.size = 24;
        f->device->ops->Get(f->device, &c);
        c.gain = f->gain * volume;
        f->device->ops->Set(f->device, &c);
    }
    return e;
}
#endif

#if RETAIL_ROUTINE == 0x417a70
inline void Field()
{
    return;
}
extern "C"
{
    int abs(int);
    int boxMagnitude(int);
    void *memcpy(void *, const void *, unsigned);
}
struct GridBlock
{
    char id, pad[7];
    int x, y, r, b, u, v;
    char gap[5], flags;
};
struct BlockMask
{
    char value[5];
};
struct BlockGrid
{
    char pad[0x115];
    int tolerance;
    char after[0x120b - 0x119];
    signed char cells[5][8];
    BlockMask mask;
    void Place(GridBlock *);
};
void BlockGrid::Place(GridBlock *p)
{
    BlockMask a;
    int b, c, d, e, f, g, h;
    signed char i[5][8];
    if (p->flags & 64)
        return;
    Field();
    if (abs(p->x - p->u) > tolerance)
        return;
    Field();
    if (abs(p->y - p->v) > tolerance)
        return;
    Field();
    if (p->u + boxMagnitude(p->r - p->x) > 589)
        return;
    Field();
    if (p->v + boxMagnitude(p->b - p->y) > 409)
        return;
    memcpy(i, cells, 40);
    a = mask;
    Field();
    c = (boxMagnitude(p->r - p->x) + 1) / 60;
    Field();
    e = (boxMagnitude(p->b - p->y) + 1) / 60;
    d = (p->u - 110) / 60;
    f = (p->v - 110) / 60;
    b = 0;
    for (g = 0; g < e; g++)
    {
        for (h = 0; (c - 0) > h; h++)
        {
            if (cells[(f - 0 - 0 - 0 - 0 - 0 - 0 - 0) + g][(d - 0 - 0 - 0 - 0 - 0) + h] != -1)
            {
                b = 1;
                break;
            }
            cells[(f - 0 - 0 - 0 - 0 - 0 - 0 - 0) + g][(d - 0 - 0 - 0 - 0 - 0) + h] = p->id;
            mask.value[(f - 0 - 0 - 0 - 0 - 0 - 0 - 0) + g] |= 1 << ((d - 0 - 0 - 0 - 0 - 0) + h);
        }
        if (b)
            break;
    }
    if (b)
    {
        memcpy(cells, i, 40);
        mask = a;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50d0e0
inline void Field()
{
    return;
}
struct CullPoint
{
    float x, y, z;
};
struct CullPlane
{
    float x, y, z, d;
};
extern "C" CullPoint *mapCullPoint(CullPoint *, CullPoint *, void *);
struct CullSphere
{
    float radius, x, y, z;
    int Test(int *, void *, CullPlane *);
};
int CullSphere::Test(int *mask, void *matrix, CullPlane *p)
{
    CullPoint a;
    float b;
    CullPoint c;
    float d, e, f;
    d = z;
    e = y;
    f = x;
    a.x = f;
    a.y = e;
    a.z = d;
    Field();
    if (matrix)
    {
        a = *mapCullPoint(&c, &a, matrix);
        Field();
    }
    *mask = 31;
    b = p[1].z * a.z + p[1].y * a.y + p[1].x * a.x;
    Field();
    if (p[1].d - radius > b)
        return 0;
    if (p[1].d + radius < b)
        *mask &= ~2;
    b = ((float *)&p[4].z)[0] * a.z + p[4].y * a.y + p[4].x * a.x;
    Field();
    if (p[4].d - radius > b)
        return 0;
    if (p[4].d + radius < b)
        *mask &= ~16;
    b = p[2].z * a.z + p[2].y * a.y + p[2].x * a.x;
    Field();
    if (p[2].d - radius > b)
        return 0;
    if (p[2].d + radius < b)
        *mask &= ~4;
    b = ((float *)&p[3].z)[0] * a.z + p[3].y * a.y + p[3].x * a.x;
    Field();
    if (p[3].d - radius > b)
        return 0;
    if (p[3].d + radius < b)
        *mask &= ~8;
    b = p[0].z * a.z + p[0].y * a.y + p[0].x * a.x;
    Field();
    if (p[0].d - radius > b)
        return 0;
    if (p[0].d + radius < b)
        *mask &= ~1;
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x466114
inline void Field()
{
    return;
}
struct ChapterView
{
    int pad[3], active;
    void Stop(int);
    void Clear(int);
};
struct ChapterHost
{
    int pad[43];
    ChapterView *views[6];
};
struct ChapterState
{
    char started, gap[36], busy;
    void Start(int, int);
    void Reset(int);
    void Value(int);
};
extern "C"
{
    extern ChapterHost *chapterApp;
    extern ChapterState *chapterState;
    extern ChapterView *chapterView;
    extern char chapterPattern[], chapterList[], chapterReady, chapterFlagA, chapterFlagB;
    extern short chapterScene;
    char *strcpy(char *, const char *);
}
struct ChapterLoader
{
    int current;
    int Read(char *, char *);
    void Select(int, int);
    int Load(int, int, int);
};
int ChapterLoader::Load(int id, int scene, int flags)
{
    char a[16];
    int b;
    ChapterView *c, *d, *e, *f, *g, *h, *i, *j, *k, *l;
    ChapterState *m, *n;
    strcpy(a, chapterPattern);
    a[1] = id / 10 + 48;
    a[2] = id % 10 + 48;
    b = Read(chapterList, a);
    if (!b)
        return 0;
    chapterView->Stop(0);
    c = chapterApp->views[2];
    c->active = 0;
    Field();
    d = chapterApp->views[3];
    d->active = 0;
    Field();
    e = chapterApp->views[5];
    e->active = 0;
    Field();
    f = chapterApp->views[4];
    f->active = 0;
    Field();
    g = chapterApp->views[0];
    g->active = 0;
    Field();
    chapterApp->views[5]->Clear(0);
    chapterApp->views[3]->Clear(0);
    chapterApp->views[4]->Clear(0);
    Select(id, current);
    chapterState->Start(scene, 1);
    m = chapterState;
    m->started = 1;
    Field();
    chapterScene = (short)scene;
    Field();
    chapterReady = 1;
    Field();
    chapterFlagA = 1;
    Field();
    chapterFlagB = 1;
    Field();
    n = chapterState;
    n->busy = 0;
    Field();
    chapterState->Reset(0);
    if (!scene)
        chapterState->Value(100);
    h = chapterApp->views[2];
    h->active = 1;
    Field();
    i = chapterApp->views[3];
    i->active = 1;
    Field();
    j = chapterApp->views[5];
    j->active = 1;
    Field();
    k = chapterApp->views[4];
    k->active = 1;
    Field();
    l = chapterApp->views[0];
    l->active = 1;
    Field();
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x4a6e8a
inline void Field()
{
    return;
}
extern "C" char opacityTable[];
struct PaletteEffect
{
    char pad[94];
    unsigned short low : 3, blend : 1, mode : 4, enabled : 1, level : 4, high : 3;
    char gap[52];
    int *palette;
    char extra[64];
    int amount;
    char tail[12];
    int saved;
    int Mode(int, int);
    void Bind(int);
    void Plot(int *, int *, int *, int);
    void Step(int);
    void Apply(PaletteEffect *, char);
};
void PaletteEffect::Apply(PaletteEffect *p, char step)
{
    int *a;
    int b, c, d, e, f, g, h, i, j, k, l, m;
    b = amount;
    d = b;
    if (step > 0)
    {
        Step(step);
        g = p->saved;
        if (b > 4095)
            b = 4095;
        f = p->Mode(10, opacityTable[b]);
        l = p->level;
        if (!p->enabled)
            l = -1;
        if (1)
        {
            p->level = 0;
            p->enabled = 0;
        }
        else
        {
            p->enabled = 1;
            p->level = 15;
        }
        p->amount = 0;
        p->Mode(p->mode, -1);
        e = l;
        Field();
        j = p->blend;
        p->blend = 0;
        p->Mode(p->mode, -1);
        h = j;
        Field();
        p->Bind(0);
        a = palette;
        for (c = 1; c < 256; c++)
        {
            a++;
            p->Plot(&i, a, a, 1);
        }
        m = p->level;
        if (!p->enabled)
            m = -1;
        if (e == -1)
        {
            p->level = 0;
            p->enabled = 0;
        }
        else
        {
            p->enabled = 1;
            p->level = e;
        }
        p->amount = d;
        p->Mode(p->mode, -1);
        Field();
        k = p->blend;
        p->blend = h;
        p->Mode(p->mode, -1);
        Field();
        p->Mode(f, -1);
        p->saved = g;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a9f32
struct ClipVert
{
    int x, y, z, u, v, w;
};
extern "C" ClipVert nearScratch[];
struct ClipVolume
{
    int Interpolate(int, int, int, int, int);
    int Near(int, ClipVert *, ClipVert *, int);
};
int ClipVolume::Near(int count, ClipVert *in, ClipVert *out, int attrs)
{
    int a;
    ClipVert *b;
    int c, d;
    ClipVert *e, *f;
    int g, h, i;
    ClipVert *j;
    int k, l;
    ClipVert *m;
    int n;
    n = 1;
    g = 0;
    i = 0;
    k = 65536;
    j = in;
    for (l = 0; l < count; l++, j++)
    {
        c = 0;
        g <<= 1;
        if (j->z < k)
            c |= 1;
        g |= c;
    }
    if (!g)
        return -1;
    if ((1 << count) - 1 == g)
        return 0;
    j = in;
    m = out;
    f = nearScratch;
    b = j + count - 1;
    e = j;
    j = m;
    if (b->z < k)
        h = 1;
    else
        h = 0;
    for (l = 0; l < count; l++, b = e, e++, h >>= 1)
    {
        h |= (e->z < k) << 1;
        if (h == 0 || h == 2)
        {
            *m = *b;
            m++;
        }
        if (h == 1 || h == 2)
        {
            a = b->z;
            d = e->z;
            m->x = Interpolate(k, a, d, b->x, e->x);
            m->y = Interpolate(k, a, d, b->y, e->y);
            m->z = k;
            if (attrs)
            {
                m->u = Interpolate(k, a, d, b->u, e->u);
                m->v = Interpolate(k, a, d, b->v, e->v);
                m->w = Interpolate(k, a, d, b->w, e->w);
            }
            m++;
        }
    }
    count = m - j;
    if (!count)
        return 0;
    m = f;
    f = j;
    return count;
}
#endif

#if RETAIL_ROUTINE == 0x462340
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
struct Recipe
{
    short low, high, result;
};
struct InventoryBag
{
    short pad, base;
    char other[6];
    short items[1];
};
struct ItemCanvas
{
    int pad[2], width, height, gap, x, y;
    void Mode(int, int);
    void Blit(int, int, ItemCanvas *, Rect);
};
struct BagUI
{
    ItemCanvas *Acquire(int);
    void Release();
};
struct BagState
{
    char pad[1895];
    InventoryBag bag;
    void Refresh();
};
extern "C"
{
    extern BagUI *bagUI;
    extern BagState bagState;
    extern Recipe itemRecipes[];
    extern char itemState[], bagDirty;
    void bagEvent(int);
}
struct BagMixer
{
    int pad[4];
    ItemCanvas *surface, *window;
    char unused[98];
    short x, y;
    void Prepare(int);
    void Update(int);
    void Remove(int);
    void Paint(int, int);
    int Animate(int, int, int, int);
    int Left(int, int);
    int Combine(int, int, int, int);
};
int BagMixer::Combine(int first, int slot, int second, int target)
{
    Recipe *a;
    int b, c;
    short *d;
    InventoryBag *e;
    unsigned f;
    int g;
    Rect h;
    ItemCanvas *i;
    int j, k, l, m;
    if ((first - 0) > second)
    {
        b = second;
        c = first;
    }
    else
    {
        b = first;
        c = second;
    }
    g = -1;
    a = itemRecipes;
    for (f = 0; f < 35; f++)
    {
        if (a->low == b)
        {
            if (a->high == c)
            {
                g = a->result;
                break;
            }
        }
        else if (a->low > b)
            break;
        a++;
    }
    if (g != -1)
    {
        Prepare(g);
        Field();
        e = &bagState.bag;
        d = e->items;
        itemState[first] = 2;
        bagDirty = 1;
        Field();
        d[slot] = -1;
        itemState[second] = 2;
        bagDirty = 1;
        Field();
        itemState[g] = 1;
        bagDirty = 1;
        Field();
        d[target] = (short)g;
        Update(g);
        Update(first);
        f = Animate(target - e->base, second, first, -1);
        if (!f)
        {
            f = Animate(target - e->base, -1, second, -1);
            if (!f)
            {
                f = Animate(target - e->base, -1, g, 1);
                if (!f)
                {
                    if (0)
                    {
                        Field();
                        Field();
                        j = surface->height - 1;
                        k = surface->width - 1;
                        l = y - 2;
                        m = x - 2;
                        h.Set(m, l, k, j);
                        Paint(target - e->base, g);
                        i = bagUI->Acquire(0);
                        surface->Mode(0, -1);
                        Field();
                        Field();
                        Field();
                        Field();
                        i->Blit(window->x + x - 2, window->y + y - 2, surface, h);
                        bagUI->Release();
                    }
                }
            }
        }
        f = Left(first, second);
        if ((int)f < 0)
        {
            Remove(first);
            Remove(second);
        }
        else
        {
            itemState[f] = 1;
            bagDirty = 1;
            Field();
            d[slot] = (short)b;
            if ((first - 0) != f)
                Remove(first);
            if (f != second)
                Remove(second);
        }
        if (g == 109)
            bagEvent(15);
        else if (g == 247)
            bagEvent(17);
        bagState.Refresh();
    }
    return g;
}
#endif
