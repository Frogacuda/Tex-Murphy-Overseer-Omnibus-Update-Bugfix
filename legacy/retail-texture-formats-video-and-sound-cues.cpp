#pragma pack(1)
#if RETAIL_ROUTINE == 0x4f58de
extern "C" void tileFill(void *, int, int, int, int, int, short);
struct TileLayout
{
    char pad[0x15c];
    void *buffer;
    char gap[0x232 - 0x160];
    short color;
    int unused, top, bottom, left, right, width, height, more[2], t, b, below, l, r, beyond;
    void Set(int, int, int, int);
};
void TileLayout::Set(int x, int y, int w, int h)
{
    top = y;
    bottom = (y - 0) + h - 1;
    left = x;
    right = (x - 0) + w - 1;
    width = right - left + 1;
    height = bottom - top + 1;
    t = top / 32;
    if (top % 32 == 0)
    {
    }
    else
        t++;
    b = (bottom + 1) / 32;
    below = (480 - bottom - 1) / 32;
    if ((480 - bottom - 1) % 32 == 0)
    {
    }
    else
        below++;
    l = left / 32;
    if (left % 32 == 0)
    {
    }
    else
        l++;
    r = (right + 1) / 32;
    beyond = (640 - right - 1) / 32;
    if ((640 - right - 1) % 32 == 0)
    {
    }
    else
        beyond++;
    tileFill(buffer, left, top, width, height, 1280, color);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44fbd9
inline void Field()
{
    return;
}
struct CueAudio
{
    void Stop(int);
    int Create(int);
    void SetVolume(int, float);
    void Play(int);
};
struct CueApp
{
    int pad[49];
    CueAudio *queue;
};
struct CueSettings
{
    char pad[33];
    int muted, gap[2], volume;
    char tail[0x105 - 0x31];
    int paused;
};
extern "C"
{
    extern CueAudio *cueAudio;
    extern CueApp *cueApp;
    extern CueSettings *cueSettings;
    extern short cueNumber;
    extern double cueScale;
    int cuePath(int, int, char *);
    int cueOpen(int, int);
    void cueRetry();
}
inline int CueMuted()
{
    return cueSettings->muted;
}
struct CueQueue
{
    int pad[49];
    CueQueue *queue;
    void Request(char *, int);
    void Track(int);
};
struct CueScript
{
    char pad[20];
    char *pc;
    char more[0x66a - 24];
    short bank[200], sample[200];
    char extra[0x98d - 0x98a];
    int playing;
    int Volume();
    void Sound();
};
void CueScript::Sound()
{
    int a, b, c, d, e;
    char f[128];
    char *g;
    CueQueue *h, *i;
    Field();
    cueAudio->Stop(playing);
    g = pc++;
    Field();
    a = *g;
    cueNumber = (short)a;
    b = 0;
    do
    {
        Field();
        Field();
        if (cuePath(bank[a], sample[a], f))
        {
            i = (CueQueue *)cueApp;
            i->queue->Request(f, 0);
            Field();
        }
        Field();
        Field();
        d = cueOpen(bank[a], sample[a]);
        if (!d)
            cueRetry();
        b++;
    } while (!d && b <= 3);
    if (d)
    {
        e = cueAudio->Create(d);
        Field();
        if (cueSettings->paused || CueMuted())
            c = 0;
        else
        {
            c = cueSettings->volume;
            Field();
        }
        cueAudio->SetVolume(e, ((Volume() - 0) * c) / cueScale);
        cueAudio->Play(e);
        h = (CueQueue *)cueApp;
        h->queue->Track(e);
        Field();
        playing = e;
        Field();
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x486a79
inline void Field()
{
    return;
}
struct FrameInfo
{
    short pad[3], count;
    char extra[8];
};
struct FramePart
{
    int size;
    unsigned short type;
    char data[1];
};
struct FramePort
{
    char pad[68];
    int target;
};
struct FramePlayer
{
    char pad[136];
    int palette;
    char gap[16];
    FramePort *port;
    char more[0x3bc - 0xa0];
    unsigned colors;
    int extra[5], mode, unused, ignore;
    void Palette(char *, int);
    void Delta8(char *);
    void Delta16(char *);
    void Clear();
    void Run8(char *);
    void Run16(char *);
    void Copy(char *);
    void Draw(char *, FramePort *);
};
void FramePlayer::Draw(char *frame, FramePort *p)
{
    FramePart *a;
    int b, c;
    FrameInfo *d;
    d = (FrameInfo *)frame;
    a = (FramePart *)(frame + 16);
    if (p)
    {
        Field();
        c = port->target;
        Field();
        port->target = p->target;
    }
    for (b = 0; d->count > b; b++)
    {
        switch (a->type)
        {
        case 4:
            if (!ignore && palette)
                Palette(a->data, 2);
            break;
        case 11:
            if (!ignore && palette)
                Palette(a->data, 0);
            break;
        case 7:
            mode = 0;
            if (colors == 256)
                Delta8(a->data);
            else
                Delta16(a->data);
            break;
        case 19:
            mode = 1;
            if (colors == 256)
                Delta8(a->data);
            else
                Delta16(a->data);
            break;
        case 13:
            Clear();
            break;
        case 15:
            if (colors == 256)
                Run8(a->data);
            else if (colors > 256)
                Run16(a->data);
            break;
        case 16:
            Copy(a->data);
            break;
        default:
            break;
        }
        a = (FramePart *)((char *)a + a->size);
    }
    if (p)
    {
        port->target = c;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f7a8d
extern "C" void *memcpy(void *, const void *, unsigned);
struct ViewCopy
{
    int pad[2], zoom;
    char gap[0x158 - 12];
    int error;
    char *buffer;
    char more[0x1b4 - 0x160];
    int pitch;
    int unused[4];
    char *display;
    char tail[0x238 - 0x1cc];
    int top, bottom, left, right, width, height;
    int Lock();
    void Unlock();
    void Edges(char *, int);
    int Copy();
};
int ViewCopy::Copy()
{
    char *a, *b;
    int c, d, e, f, g;
    if (!Lock())
    {
        a = display;
        Edges(a, pitch);
        if (zoom)
        {
            e = 1280;
            f = height < 240 ? height : 240;
            g = width < 320 ? width : 320;
            d = pitch - g * 4;
            b = buffer + top * e + left * 2;
            a = display;
            a += ((480 - f * 2) / 2) * pitch;
            a += ((640 - g * 2) / 2) * 2;
            for (c = 0; (c - 0) < f; c++)
            {
                __asm {
push esi
push edi
mov ecx,g
mov esi,b
mov edi,a
first:
xor eax,eax
lodsw
mov ebx,eax
shl eax,16
or eax,ebx
stosd
loop first
mov esi,b
add edi,d
mov ecx,g
second:
xor eax,eax
lodsw
mov ebx,eax
shl eax,16
or eax,ebx
stosd
loop second
add edi,d
mov a,edi
pop edi
pop esi
                }
                b += e;
            }
        }
        else
        {
            b = buffer + (((int)(top * 640u) * 2) + (left * 2 - 0));
            a = display + (pitch - 0 - 0) * top + left * 2;
            for (c = top; bottom >= c; c++)
            {
                memcpy(a, b, width * 2);
                b += 1280;
                a += pitch;
            }
        }
    }
    else
    {
        error = 0x89000007;
        return error;
    }
    Unlock();
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4b4422
struct PaletteColor
{
    char r, g, b;
};
extern "C"
{
    int palConvert(int);
    int pal555(int);
    int pal565(int);
    void *memset(void *, int, unsigned);
}
struct PaletteTable
{
    char pad[64];
    unsigned flags;
    char gap[44];
    int depth;
    char extra[32];
    int *table;
    char tail[44];
    int convert, shift;
    void Build(PaletteColor *, int, int);
};
void PaletteTable::Build(PaletteColor *src, int first, int count)
{
    int a;
    PaletteColor *b;
    int *c, *d, e, f, g;
    int *h;
    if (table && !((flags >> 2) & 1))
    {
        d = table;
        h = d;
        ::operator delete(h);
    }
    table = (int *)new char[(first + count) << 2];
    memset(table, 0, (unsigned)(first + count) * 4);
    c = table + first;
    b = src;
    flags &= ~4;
    if (convert)
        for (a = 0; (a - 0) < count; a++, b++)
        {
            e = palConvert(*(int *)b);
            src[a] = *(PaletteColor *)&e;
        }
    b = src;
    switch (depth)
    {
    case 15:
        for (a = first; first + count > a; a++, b++, c++)
        {
            f = pal555(*(int *)b);
            *c = f;
        }
        break;
    case 16:
        for (a = first; first + count > a; a++, b++, c++)
        {
            g = pal565(*(int *)b);
            *c = g;
        }
        break;
    case 18:
        for (a = first; first + count > a; a++, b++, c++)
            *c = *(int *)b;
        break;
    default:
        if (shift)
            c = (int *)((char *)c + 1);
        for (a = first; first + count > a; a++, b++, c++)
            *(PaletteColor *)c = *b;
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fa3a5
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    void *memset(void *, int, unsigned);
}
struct SurfaceInfo
{
    int pad[19], flags, gap[2];
    unsigned red, green, blue, alpha;
    int last;
};
struct SurfaceFormat
{
    SurfaceInfo info;
    int indexed, r, b, g, a, indexBits, bits;
};
struct FormatList
{
    int pad[113], count, unused;
    SurfaceFormat formats[1];
};
extern "C" int __stdcall AddSurfaceFormat(SurfaceInfo *p, void *ctx)
{
    int a, b, c;
    SurfaceFormat *d;
    int e;
    unsigned f;
    FormatList *g;
    g = (FormatList *)ctx;
    d = &g->formats[g->count];
    memset(d, 0, 136);
    memcpy(d, p, 108);
    if (p->flags & 32)
    {
        if (p->flags & 3)
            return 1;
        else
        {
            d->indexed = 1;
            d->indexBits = 8;
            d->bits = 8;
        }
    }
    else if (p->flags & 8)
    {
        d->indexed = 1;
        d->indexBits = 4;
        d->bits = 4;
    }
    else
    {
        d->indexed = 0;
        d->indexBits = 0;
        for (c = 0, f = p->red; !(f & 1); c++, f >>= 1)
            ;
        for (c = 0; f & 1; c++, f >>= 1)
            ;
        for (e = 0, f = p->green; !(f & 1); e++, f >>= 1)
            ;
        for (e = 0; f & 1; e++, f >>= 1)
            ;
        for (b = 0, f = p->blue; !(f & 1); b++, f >>= 1)
            ;
        for (b = 0; f & 1; b++, f >>= 1)
            ;
        f = p->alpha;
        if (f)
        {
            for (a = 0; !(f & 1); a++, f >>= 1)
                ;
            for (a = 0; f & 1; a++, f >>= 1)
                ;
        }
        else
            a = 0;
        d->r = c;
        d->g = e;
        d->b = b;
        d->a = a;
        d->bits = (b - 0) + e + c;
    }
    g->count++;
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x4f5c08
struct ImageGroup
{
    int pad, current, frames[3];
};
struct ImageInfo
{
    int w, h, pad[3], flags, key, extra[2];
};
struct TextureSource
{
    int pad[33];
    ImageInfo *images;
    int gap;
    ImageGroup *groups;
    void Read(int, int, int *, char *, int);
};
struct TextureData
{
    char *data;
    short *map;
    int w, h, flags, key, masked, alpha;
};
struct TextureBank
{
    int pad[99];
    TextureData *entries;
    int count;
    short Color(int *);
    int Load(TextureSource *, int, int *);
};
int TextureBank::Load(TextureSource *p, int id, int *out)
{
    short *a;
    TextureData *b;
    int c[256];
    ImageGroup *d;
    ImageInfo *e;
    int f, g, h;
    char *i, *j;
    g = count;
    if (!p || !out || id < 0 || id >= 256)
        return 0x89000001;
    d = p->groups + id;
    e = p->images + d->frames[d->current];
    b = entries + g;
    b->h = e->h;
    b->w = e->w;
    b->flags = e->flags;
    b->key = e->key;
    if (e->flags & 4)
        b->masked = 1;
    else
        b->masked = 0;
    if (e->flags & 1)
        b->alpha = 1;
    else
        b->alpha = 0;
    h = e->h * e->w;
    b->data = new char[h];
    if (!b->data)
        return 0x89000002;
    b->map = new short[256];
    if (!b->map)
    {
        i = b->data;
        j = i;
        ::operator delete(j);
        return 0x89000002;
    }
    p->Read(id, d->current, c, b->data, e->w);
    a = b->map;
    for (f = 0; f < 256; f++)
    {
        *a = Color(&c[f]);
        a++;
    }
    *out = g;
    count++;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4a51ad
inline void Field()
{
    return;
}
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    void *memmove(void *, const void *, unsigned);
}
struct ShiftSurface
{
    virtual void v0();
    virtual char **Pixel(char **, int, int);
    int pad[3], depth, pitch;
    void Shift(int, int, int, int, int, int);
};
void ShiftSurface::Shift(int x, int y, int u, int v, int w, int h)
{
    int a, b;
    char *c, *d;
    struct
    {
        char *t6, *t5, *t4, *t3, *t2, *t1, *r, *q, *o, *n, *m, *l, *k, *j, *i, *g, *f, *e;
    } e0;
    Field();
    a = ((depth + 1) >> 3) * w;
    if (v > y)
    {
        c = *Pixel(&e0.e, x, h + y - 1);
        d = *Pixel(&e0.f, u, h + v - 1);
        for (b = h - 1; b >= 0; b--)
        {
            memcpy(d, c, a);
            e0.t1 = c;
            e0.t1 -= -(-pitch);
            e0.g = e0.t1;
            Field();
            c = e0.g;
            e0.t2 = d;
            e0.t2 -= -(-pitch);
            e0.i = e0.t2;
            Field();
            d = e0.i;
        }
    }
    else if (v < y || (u - 0) < x)
    {
        c = *Pixel(&e0.j, x, y);
        d = *Pixel(&e0.k, u, v);
        for (b = 0; (h - 0) > b; b++)
        {
            memcpy(d, c, a);
            e0.t3 = c;
            e0.t3 += pitch;
            e0.l = e0.t3;
            Field();
            c = e0.l;
            e0.t4 = d;
            e0.t4 += pitch;
            e0.m = e0.t4;
            Field();
            d = e0.m;
        }
    }
    else if ((u - 0) > x)
    {
        c = *Pixel(&e0.n, x, y);
        d = *Pixel(&e0.o, u, v);
        for (b = 0; (h - 0) > b; b++)
        {
            memmove(d, c, a);
            e0.t5 = c;
            e0.t5 += pitch;
            e0.q = e0.t5;
            Field();
            c = e0.q;
            e0.t6 = d;
            e0.t6 += pitch;
            e0.r = e0.t6;
            Field();
            d = e0.r;
        }
    }
    return;
}
#endif
