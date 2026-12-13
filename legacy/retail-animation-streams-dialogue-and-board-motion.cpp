#pragma pack(1)
#if RETAIL_ROUTINE == 0x448f4e
inline void Field()
{
    return;
}
struct TalkInfo
{
    char pad[9], height;
};
struct TalkFont
{
    TalkInfo *info;
};
struct TalkScreen
{
    int unused[2], width;
};
struct TalkUI
{
    int pad[7];
    TalkScreen *screen;
};
struct TalkLine
{
    int size, unused[4];
    char text[1];
};
extern "C"
{
    extern TalkUI *talkUI;
    int loadTalk(int, char **, int *, int);
    char *splitTalk(char *, int, int, char *, int *, TalkFont *, int);
    unsigned strlen(const char *);
    void *memmove(void *, const void *, unsigned);
}
struct TalkBox
{
    char pad[257];
    TalkFont *font;
    char more[365];
    int x;
    char skip[9];
    int left, top, right, bottom;
    void SetRight(int v)
    {
        right = v;
        return;
    }
    void SetLeft(int v)
    {
        left = v;
        return;
    }
    void Measure(int);
};
void TalkBox::Measure(int id)
{
    int a;
    char b[256];
    int c, d;
    char *e;
    int f, g, h, i;
    char *j;
    int k;
    TalkLine *l;
    int m, n;
    h = 0;
    n = 0;
    d = 0;
    m = 0;
    a = 0;
    Field();
    g = font->info->height;
    if (!loadTalk(id, &e, &k, 0))
        return;
    l = (TalkLine *)e;
    for (f = 0; f < k; f++)
    {
        j = l->text;
        i = strlen(j);
        for (c = 0; i - 0 > c; c++)
        {
            if (*j == 10 || *j == 9)
                *j = 32;
            if (*j == 13)
            {
                i--;
                memmove(j, j + 1, i - c);
                l->text[i] = 0;
                c--;
                j--;
            }
            j++;
        }
        l = (TalkLine *)((char *)l + l->size);
    }
    l = (TalkLine *)e;
    for (f = 0; f < k; f++)
    {
        j = l->text;
        n = 0;
        while (*j)
        {
            j = splitTalk(j, 580, 1, b, &m, font, 1);
            if (a - 0 < m)
                a = m;
            n++;
        }
        if (d - 0 < n)
            d = n;
        l = (TalkLine *)((char *)l + l->size);
    }
    if (e)
    {
        delete e;
        e = 0;
    }
    Field();
    Field();
    if (talkUI->screen->width == 800)
    {
        left = (800 - (a + 20)) / 2;
        Field();
        top = 480;
        Field();
        Field();
        SetRight(left + a + 20);
        bottom = 480 - ((g - 0 - 0 - 0 - 0) * d + 20);
        Field();
    }
    else
    {
        SetLeft(x + (640 - (a + 20)) / 2);
        top = 480 - ((g - 0 - 0 - 0 - 0) * d + 30);
        Field();
        Field();
        SetRight(left + x + a + 20);
        bottom = 470;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f2669
inline void Field()
{
    return;
}
extern "C"
{
    double fabs(double);
    extern float planeOne, planeSign, planeHalf;
}
struct PlaneVertex
{
    float x, y, z, rhw;
    int color, spec;
    float u, v;
};
struct PlaneSpan
{
    float x, pad[4], u, v;
};
struct PlaneFit
{
    float z[3], u[3], v[3], dy[3];
    int Fit(PlaneSpan *, PlaneVertex *, int);
};
int PlaneFit::Fit(PlaneSpan *out, PlaneVertex *verts, int count)
{
    float a, b, c, d;
    PlaneVertex *e;
    int f;
    PlaneVertex *g;
    int h, i;
    PlaneVertex *j;
    float k;
    int l, m;
    float n;
    struct
    {
        float cross;
        int skip, index;
    } o;
    *(unsigned *)&c = 0xff7fffff;
    m = 0;
    if (count > 3)
    {
        for (i = 0; count - 0 > i; i++)
        {
            h = i + 1;
            if (h >= count)
                h -= (count - 0);
            f = i + 2;
            if (f >= count)
                f -= (count - 0);
            e = &verts[i];
            g = &verts[h];
            j = &verts[f];
            o.cross = (e->y - j->y) * (g->x - j->x) - (g->y - j->y) * (e->x - j->x);
            Field();
            n = (float)fabs(o.cross);
            Field();
            if (c < n)
            {
                a = o.cross;
                c = n;
                m = i;
            }
        }
        if (c - 0 < planeHalf)
            return -1;
        h = m + 1;
        if (h >= count)
            h -= (count - 0);
        f = m + 2;
        if (f >= count)
            f -= (count - 0);
        e = &verts[m];
        g = &verts[h];
        j = &verts[f];
        b = planeOne / a;
    }
    else
    {
        e = verts;
        g = verts + 1;
        j = verts + 2;
        o.cross = (e->y - j->y) * (g->x - j->x) - (g->y - j->y) * (e->x - j->x);
        Field();
        Field();
        if (fabs(o.cross) < planeHalf)
            return -1;
        b = planeOne / o.cross;
    }
    d = -b;
    o.index = 0;
    k = e->rhw * planeSign;
    z[o.index] = k;
    u[o.index] = k * e->u;
    v[o.index] = k * e->v;
    o.index++;
    k = g->rhw * planeSign;
    z[o.index] = k;
    u[o.index] = k * g->u;
    v[o.index] = k * g->v;
    o.index++;
    k = j->rhw * planeSign;
    z[o.index] = k;
    u[o.index] = k * j->u;
    v[o.index] = k * j->v;
    out->x = ((z[1] - z[2]) * (e->y - j->y) - (z[0] - z[2]) * (g->y - j->y)) * b;
    dy[0] = ((z[1] - z[2]) * (e->x - j->x) - (z[0] - z[2]) * (g->x - j->x)) * d;
    out->u = ((u[1] - u[2]) * (e->y - j->y) - (u[0] - u[2]) * (g->y - j->y)) * b;
    dy[1] = ((u[1] - u[2]) * (e->x - j->x) - (u[0] - u[2]) * (g->x - j->x)) * d;
    out->v = ((v[1] - v[2]) * (e->y - j->y) - (v[0] - v[2]) * (g->y - j->y)) * b;
    dy[2] = ((v[1] - v[2]) * (e->x - j->x) - (v[0] - v[2]) * (g->x - j->x)) * d;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x417270
struct FlashRGB
{
    char r, g, b;
};
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Grow()
    {
        l -= 2;
        t -= 2;
        r += 2;
        b += 2;
        return *this;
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
struct SlotPort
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
    virtual int *Color(int *, FlashRGB);
    char pad[64];
    int pixels;
    char gap[16];
    int mode;
    short unused;
    unsigned short low : 3, key : 1, blend : 4;
    char rest[48];
    int ink, palette;
    char more[60];
    int mask;
    void Mode(int, int);
    void Copy(int, int, SlotPort *, Rect);
    void Blit(int, int, SlotPort *);
    void Box(Rect);
};
struct FlashXY
{
    int x, y;
};
struct FlashItem
{
    int pad[2];
    Rect box;
};
struct FlashMouse
{
    void Get(int *, int *);
    void Limit(int, int, int, int);
    void Free();
};
struct FlashUI
{
    int pad[53];
    FlashMouse *mouse;
    SlotPort *Begin(int);
    void End();
};
struct FlashPopup
{
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void Dispose(int);
    virtual void r();
    virtual void s();
    virtual void Stop(int);
};
extern "C"
{
    extern FlashUI *flashUI;
    void panelDelay(int, int);
}
struct FlashBoard
{
    char pad[20];
    int x, y;
    char gap[233];
    SlotPort *front;
    char more[0x11fd - 0x109];
    char flags, wait, skip[4];
    FlashPopup *popup;
    char tail[49];
    FlashRGB color;
    void Start(int, int, int);
    void Show(FlashItem *);
    void Flash(FlashItem *, Rect *);
};
void FlashBoard::Flash(FlashItem *p, Rect *q)
{
    int a, b;
    SlotPort *c;
    FlashXY d;
    int e, f;
    Rect g, h;
    FlashPopup *i, *j;
    struct
    {
        Rect s;
        int x, y, mode, mask;
    } k;
    FlashXY l;
    Rect m;
    FlashXY n;
    int o;
    Field();
    Field();
    Field();
    Field();
    k.y = y;
    k.x = x;
    d.x = k.x;
    d.y = k.y;
    Field();
    c = flashUI->Begin(0);
    k.mask = *c->RGB(&e, 252, 0, 252);
    c->mask = k.mask;
    Field();
    o = c->key;
    c->key = 1;
    c->Mode(c->blend, -1);
    Field();
    c->Color(&f, color);
    k.mode = c->mode;
    c->mode = 0;
    Field();
    if (p)
    {
        l = d;
        k.s.b = p->box.b + l.y;
        k.s.r = p->box.r + l.x;
        k.s.t = p->box.t + l.y;
        k.s.l = p->box.l + l.x;
        g.Set(k.s.l - 0, k.s.t - 0, k.s.r, k.s.b);
        Field();
        c->Box(g);
    }
    else
    {
        n = d;
        m.b = q->b + n.y;
        m.r = q->r + n.x;
        m.t = q->t + n.y;
        m.l = q->l + n.x;
        h.Set(m.l - 0, m.t - 0, m.r, m.b);
        Field();
        c->Box(h);
    }
    flashUI->End();
    if (!(flags & 2))
    {
        flashUI->mouse->Get(&a, &b);
        flashUI->mouse->Limit(a, b, a, b);
        Start(96, 26, 2);
        wait = 2;
        while (wait)
            panelDelay(200, 2);
        popup->Stop(1);
        j = popup;
        i = j;
        if (i)
        {
            i->Dispose(1);
            Field();
        }
        popup = 0;
        flashUI->mouse->Free();
    }
    else
        panelDelay(500, 2);
    c = flashUI->Begin(0);
    if (p)
        Show(p);
    else
    {
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c->Copy((x - 0 - 0) + q->l, (y - 0 - 0) + q->t, front, *q);
    }
    flashUI->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4bf916
extern "C"
{
    extern char fieldOutput[];
    int fieldLower(int);
    int isdigit(int);
    int atoi(const char *);
    void *_memccpy(void *, const void *, int, unsigned);
    void *memset(void *, int, unsigned);
}
struct FieldParser
{
    char *Parse(char *, short *, short *, short *, short *, char *, char *, int *, char *, int *, int *, int *, int *);
};
char *FieldParser::Parse(char *p, short *x, short *y, short *w, short *h, char *file, char *sound, int *number,
                         char *actions, int *delay, int *option, int *first, int *second)
{
    char *a;
    int b;
    char *c;
    int d;
    char *e;
    char f, g;
    char *i, *j;
    char k;
    if (!p)
        return 0;
    if (!*p)
        return p;
    e = fieldOutput;
    c = fieldOutput + 255;
    for (;;)
    {
        for (b = 0; *p && *p == 32; p++)
            b++;
        if (!*p)
            break;
        k = 0;
        j = p;
        g = *p++;
        if (g == 94)
        {
            for (j++; *j && *j != 94; j++)
                if (c - 0 > e)
                    *e++ = *j;
            p = j;
            if (*p)
                p++;
            continue;
        }
        f = *p++;
        if (f == 58 && *p)
        {
            g = fieldLower(g);
            d = atoi(p);
            k = 1;
            switch (g)
            {
            case 120:
                *x = d;
                break;
            case 121:
                *y = d;
                break;
            case 119:
                *w = d;
                break;
            case 104:
                *h = d;
                break;
            case 100:
                *delay = d;
                break;
            case 105:
                *first = d;
                break;
            case 106:
                *second = d;
                break;
            case 110:
                *number = d;
                break;
            case 111:
                *option = d;
                break;
            case 102:
                a = (char *)_memccpy(file, p, 32, 270);
                if (!a)
                    file[269] = 0;
                else
                    a[-1] = 0;
                break;
            case 115:
                a = (char *)_memccpy(sound, p, 32, 13);
                if (!a)
                    sound[12] = 0;
                else
                    a[-1] = 0;
                break;
            case 97:
                i = actions;
                for (d = 0; d < 19; d++)
                    if (isdigit(*p))
                    {
                        *i = *p - 48;
                        p++;
                        i++;
                    }
                *i = 255;
                break;
            default:
                k = 0;
                break;
            }
        }
        if (k)
        {
            for (; *p && *p != 32; p++)
                ;
            for (; *p && *p == 32; p++)
                ;
        }
        else
        {
            d = c - e;
            if (b - 0 > d)
                b = d;
            memset(e, 32, b);
            e += b;
            for (; *j && *j != 32; j++)
                if (c - 0 > e)
                    *e++ = *j;
            p = j;
        }
    }
    d = c - e;
    if (b - 0 > d)
        b = d;
    if (b)
        memset(e, 32, b);
    e[b] = 0;
    if (!*fieldOutput)
        return 0;
    return fieldOutput;
}
#endif

#if RETAIL_ROUTINE == 0x47fe50
struct FlicDisk
{
    int Open(char *, int);
    int Read(int, void *, int);
    void Seek(int, int, int);
};
extern "C" FlicDisk *flicDisk;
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
    int handle, frame;
    char *name;
    int x, y;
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
    Flic(char *, FlicPort *, int, int, unsigned);
};
struct FlicOps
{
    int unused[3];
    void (Flic::*seek)(int);
};
Flic::Flic(char *path, FlicPort *port, int u, int v, unsigned z)
{
    ops = &flicOps;
    Init();
    valid = 0;
    owns = 0;
    active = 0;
    flags = 0;
    pause = 0;
    ready = 1;
    loop = 0;
    zoom = z;
    memset(palette, 0, 768);
    handle = flicDisk->Open(path, 0);
    if (!handle)
        return;
    if (flicDisk->Read(handle, &hdr, 128) != 128)
        return;
    name = path;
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
    file = (FlicHead *)new char[hdr.w * hdr.h + 0x1bbe];
    switch (hdr.type)
    {
    case 0xaf12:
        flicDisk->Seek(handle, hdr.start, 0);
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

#if RETAIL_ROUTINE == 0x480329
extern "C"
{
    int sprintf(char *, const char *, ...);
    extern char flicDebug[];
}
struct FlicDisk
{
    int Tell(int);
    int Read(int, void *, int);
    void Seek(int, int, int);
};
extern "C" FlicDisk *flicDisk;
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
    int handle, frame;
    char *name;
    int x, y;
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
    Flic(int, FlicPort *, int, int, unsigned);
};
struct FlicOps
{
    int unused[3];
    void (Flic::*seek)(int);
};
Flic::Flic(int fd, FlicPort *port, int u, int v, unsigned z)
{
    char msg[256];
    ops = &flicOps;
    Init();
    valid = 0;
    active = 0;
    owns = 0;
    flags = 1;
    pause = 0;
    ready = 1;
    loop = 0;
    zoom = z;
    memset(palette, 0, 768);
    handle = fd;
    gap[0] = flicDisk->Tell(fd);
    if (flicDisk->Read(fd, &hdr, 128) != 128)
        return;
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
    sprintf(msg, flicDebug, hdr.w, hdr.h);
    file = (FlicHead *)new char[hdr.w * hdr.h + 0x1bbe];
    switch (hdr.type)
    {
    case 0xaf12:
        flicDisk->Seek(fd, hdr.start + gap[0], 0);
        gap[1] = flicDisk->Tell(fd);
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

#if RETAIL_ROUTINE == 0x40b1b2
inline void Field()
{
    return;
}
struct BoardPawn
{
    int pad[2], l, t, r, b;
    char gap[34];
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
struct BoardCoord
{
    short x, y;
};
struct BoardAction
{
    int from, to;
};
struct BoardHistory
{
    int action;
    char pad[9];
};
struct BoardUI
{
    void Begin(int);
    void End();
};
extern "C"
{
    int abs(int);
    int boxMagnitude(int);
    void panelDelay(int, int);
    extern BoardUI *boardUI;
    extern BoardAction boardA[], boardB[];
}
struct MoveBoard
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
    virtual void Move(int, int);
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
    virtual void v56();
    virtual void Erase(BoardPawn *);
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void Start(BoardPawn *, int, int);
    char pad[16];
    int x, y;
    char gap[288];
    BoardCoord points[259];
    BoardPawn pieces[46];
    char more[0x137f - 0x548 - 46 * 58];
    BoardHistory history[8];
    char extra[4];
    BoardPawn *item;
    int px, py;
    BoardPawn *taken;
    int tx, ty;
    void Drop(int, int);
    void Find(BoardPawn *, int *, int *);
    void Update(int);
    void Show(BoardPawn *);
    void Play(int, int, int);
};
void MoveBoard::Play(int side, int mode, int at)
{
    BoardPawn *a;
    int b, c;
    BoardAction *d;
    int e, f, g;
    BoardPawn *h;
    int i, j, k, l, m, n;
    struct
    {
        int dy, y, other;
    } o;
    c = history[at].action;
    if (!mode)
        d = &boardA[c];
    else
        d = &boardB[c];
    l = d->from;
    if (side == 1)
        l += 23;
    a = &pieces[l];
    l = d->to;
    if (side == 1)
        l += 64;
    e = points[l].x;
    g = points[l].y;
    boardUI->Begin(0);
    Field();
    Field();
    Field();
    py = (y - 0 - 0) + a->t;
    Field();
    Field();
    Field();
    px = (x - 0 - 0) + a->l;
    item = a;
    Start(item, px, py);
    Field();
    Field();
    n = e - a->l - (boxMagnitude(a->r - a->l) + 1) / 2;
    Field();
    o.dy = g - a->b;
    i = (abs(o.dy) > abs(n) ? abs(o.dy) : abs(n)) / 3;
    if (i)
    {
        n = (n << 8) / i;
        o.dy = (o.dy << 8) / i;
    }
    Field();
    Field();
    Field();
    m = ((x - 0 - 0) + a->l) << 8;
    Field();
    Field();
    Field();
    o.y = ((y - 0 - 0) + a->t) << 8;
    for (l = 0; l - 0 < i; l++)
    {
        m += n;
        o.y += o.dy;
        Move(m >> 8, o.y >> 8);
        panelDelay(20, 0);
    }
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Drop(x + e - (boxMagnitude(a->r - a->l) + 1) / 2, y + g - (boxMagnitude(a->b - a->t) + 1) + 1);
    taken = 0;
    Find(a, &j, &k);
    if (side == 1)
        f = 23;
    else
        f = 0;
    h = &pieces[f];
    for (l = f; l < f + 23; l++, h++)
    {
        if (h - 0 == a)
            continue;
        Find(h, &o.other, &b);
        if (j - 0 - 0 - 0 - 0 == o.other && k - 0 == b)
        {
            taken = h;
            Field();
            Field();
            Field();
            tx = (x - 0 - 0) + h->l;
            Field();
            Field();
            Field();
            ty = (y - 0 - 0) + h->t;
            Erase(h);
            Field();
            h->Left(h->l + 1000);
            Field();
            h->Right(h->r + 1000);
            break;
        }
    }
    Update(1);
    Show(a);
    boardUI->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43c273
inline void Field()
{
    return;
}
struct DragUI
{
    void Cursor(int);
    void Release(int);
    int Begin(void *);
    void End();
};
struct DragScene
{
    void Remove(int);
};
struct DragData
{
    char pad[2445];
    int id;
    void Clear()
    {
        id = -1;
        return;
    }
};
struct DragHost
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
    virtual void Click(int, int);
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
    virtual void Refresh(int);
};
struct DragSlots
{
    int Locate(int, int, int *);
    void Set(int);
    void Change(int, int, int, int);
    void Update(int);
};
extern "C"
{
    extern DragUI *dragUI;
    extern DragData *dragData;
    extern DragScene *dragScene;
    extern DragHost *dragController;
    extern DragSlots *dragSlots;
    extern int dragMax, dragOn, dragFrom, dragIndex;
    void dragBegin();
    void dragEnd();
    void dragStop();
}
struct DragWindow
{
    char pad[20];
    int x, y;
    char gap[116];
    int mode, active;
    char extra[100];
    int count, pos, scroll;
    char tail[36];
    int scrolling, selecting;
    int Active()
    {
        return active;
    }
    int Inventory()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    void Cleanup();
    void Reset(int);
    void Done();
    void Clear(int);
    void Arrange();
    void Paint(int);
    void Close(int);
    int Inside(int, int);
    void Release(int, int);
};
void DragWindow::Release(int u, int v)
{
    int a, b, c, d;
    Cleanup();
    if (selecting)
    {
        selecting = 0;
        Field();
        Field();
        Field();
        Field();
        b = dragSlots->Locate(u - x, v - y, &a);
        if (b != -1)
        {
            Field();
            dragScene->Remove(dragData->id);
            dragData->Clear();
            Field();
            dragUI->Cursor(5);
            dragSlots->Set(b);
            Reset(0);
            dragController->Refresh(1);
            dragSlots->Update(Inventory() || Active() ? 1 : 0);
        }
        else
            dragUI->Cursor(5);
        Done();
    }
    else if (scrolling)
    {
        dragUI->Release(0);
        c = dragUI->Begin(this);
        dragBegin();
        Clear(c);
        if (count == 1)
            scroll = 0;
        else
            scroll = pos * dragMax / (count - 1);
        Arrange();
        Paint(c);
        dragSlots->Update(Inventory() || Active() ? 1 : 0);
        dragEnd();
        dragUI->End();
        scrolling = 0;
    }
    else if (dragOn)
    {
        Field();
        if (mode == 7)
        {
            Close(0);
            dragController->Click(u, v);
        }
        else
        {
            Field();
            Field();
            Field();
            Field();
            d = dragSlots->Locate(u - x, v - y, &a);
            if (dragFrom - 0 == d)
                return;
            dragStop();
            if (d != -1)
            {
                Field();
                dragSlots->Change(dragFrom, dragIndex, d, a);
            }
            else if (Inventory() && Inside(u, v))
            {
                Field();
                dragScene->Remove(dragData->id);
                dragData->Clear();
                Field();
                dragSlots->Set(dragFrom);
                Reset(0);
                dragController->Refresh(1);
            }
            dragSlots->Update(Inventory() || Active() ? 1 : 0);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x472156
inline void Field()
{
    return;
}
struct SlideBox
{
    int l, t, r, b;
};
struct SlidePort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual SlidePort *Make(int, int);
    virtual void Dispose(int);
    int pad, w, h, unused[4];
    SlideBox box;
    char gap[46];
    unsigned short low : 3, key : 1, blend : 4;
    void Mode(int, int);
    SlidePort *Save(SlideBox);
    void Blit(int, int, SlidePort *);
    void Copy(int, int, SlidePort *, SlideBox);
};
struct SlideRoot
{
    char pad[20];
    SlideBox box;
};
struct SlideUI
{
    int pad;
    SlideRoot *root;
    SlidePort *Begin(void *);
    void End();
};
extern "C"
{
    extern SlideUI *slideUI;
    void layerPrepare(SlidePort *);
    __declspec(dllimport) unsigned __stdcall GetTickCount();
}
struct SlideWindow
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
    virtual void Enable(int);
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void Position(int, int);
    virtual void Resize(int, int, int);
    int done, unused, save;
    SlidePort *back;
    char pad[112];
    SlidePort *image, *strip;
    char gap[68];
    SlideBox area;
    int frames;
    void Open(int);
};
void SlideWindow::Open(int msg)
{
    SlidePort *a, *b;
    int c;
    SlideBox d;
    int e, f, g, h;
    unsigned i;
    int j;
    SlideBox k, l, m, n;
    struct
    {
        int old;
        SlideRoot *root;
        int w;
        SlidePort *src, *temp;
    } o;
    l.l = l.t = l.r = l.b = 0;
    Field();
    d.l = d.t = d.r = d.b = 0;
    Field();
    k.l = k.t = k.r = k.b = 0;
    Field();
    Field();
    c = (image->h << 8) / frames;
    Enable(1);
    Field();
    Field();
    Position(area.l, area.t);
    Field();
    Field();
    Resize(area.r, area.b, 1);
    if (!back && save)
    {
        b = slideUI->Begin(0);
        back = b->Save(area);
        slideUI->End();
    }
    Field();
    Field();
    a = image->Make(image->w, image->h);
    Field();
    o.root = slideUI->root;
    m = o.root->box;
    Field();
    k = m;
    i = GetTickCount();
    e = 0;
    for (h = frames; h; h--)
    {
        if (h > 1)
        {
            e += c;
            j = e >> 8;
        }
        else
        {
            j = strip->h;
            Field();
        }
        a->Blit(0, 0, back);
        l.l = 0;
        Field();
        Field();
        o.w = strip->w;
        l.r = o.w;
        Field();
        l.t = 0;
        Field();
        l.b = j;
        Field();
        Field();
        f = 33 - j * 33 / strip->h;
        Field();
        g = strip->h - j;
        layerPrepare(a);
        a->Copy(f, g, strip, l);
        b = slideUI->Begin(this);
        o.old = b->key;
        b->key = 0;
        b->Mode(b->blend, -1);
        Field();
        Field();
        Field();
        n = a->box;
        Field();
        b->Copy(area.l, area.t, a, n);
        slideUI->End();
        while (GetTickCount() - i < 10)
            ;
        i = GetTickCount();
    }
    done = 1;
    o.src = a;
    o.temp = o.src;
    if (o.temp)
    {
        o.temp->Dispose(1);
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4945b2
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Inset()
    {
        l++;
        t++;
        r--;
        b--;
        return *this;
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
struct GridXY
{
    int x, y;
};
struct GridPort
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
    char pad[72];
    int x, y, unused, mode;
    short k;
    unsigned short low : 3, key : 1, blend : 4;
    char gap[116];
    int mask;
    void Mode(int, int);
    void Box(Rect);
    void Line(int, int);
    GridXY Move(int u, int v)
    {
        GridXY a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
};
struct GridUI
{
    GridPort *Begin(int);
    void End();
};
struct GridList
{
    void Update();
};
extern "C" GridUI *gridUI;
struct GridPanel
{
    char pad[20];
    int x, y;
    char more[241];
    GridList *list;
    void Base();
    void Draw();
};
void GridPanel::Draw()
{
    Rect a;
    GridPort *b;
    int c, d, e, f;
    Rect g, h;
    GridXY i, j;
    struct
    {
        int m, l, k;
    } k;
    GridXY l;
    struct
    {
        int u, v, x, y;
    } m;
    GridXY n;
    struct
    {
        int key, u2, v2, x2, y2;
    } o;
    b = gridUI->Begin(0);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    a.Set(x + 19, y + 129, x + 622, y + 419);
    k.k = *b->RGB(&e, 252, 0, 252);
    b->mask = k.k;
    Field();
    {
        o.key = b->key;
        b->key = 1;
        b->Mode(b->blend, -1);
        Field();
    }
    Base();
    b->RGB(&f, 16, 16, 16);
    k.l = b->mode;
    b->mode = 0;
    d = k.l;
    Field();
    b->Box(a);
    a.l++;
    a.t++;
    a.r--;
    a.b--;
    g = a;
    Field();
    b->Box(g);
    a.l++;
    a.t++;
    a.r--;
    a.b--;
    h = a;
    Field();
    b->Box(h);
    k.m = b->mode;
    b->mode = d;
    Field();
    for (c = 0; c < 3; c++)
    {
        Field();
        Field();
        Field();
        Field();
        m.v = y + 129;
        m.u = x + c + 123;
        m.y = b->y;
        m.x = b->x;
        l.x = m.x;
        l.y = m.y;
        Field();
        b->x = m.u;
        b->y = m.v;
        i = l;
        Field();
        Field();
        Field();
        Field();
        Field();
        b->Line(x + c + 123, y + 419);
    }
    for (c = 0; c < 3; c++)
    {
        Field();
        Field();
        Field();
        Field();
        o.v2 = y + 129;
        o.u2 = x + c + 372;
        o.y2 = b->y;
        o.x2 = b->x;
        n.x = o.x2;
        n.y = o.y2;
        Field();
        b->x = o.u2;
        b->y = o.v2;
        j = n;
        Field();
        Field();
        Field();
        Field();
        Field();
        b->Line(x + c + 372, y + 419);
    }
    list->Update();
    gridUI->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41b480
inline void Field()
{
    return;
}
struct ReadBox
{
    int l, t, r, b;
    ReadBox()
    {
        l = t = r = b = 0;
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
struct ViewWindow
{
    virtual ~ViewWindow();
    int pad[2], style, unused;
    ReadBox rect;
    char gap[96];
    void Build(int, int, int, int, void *, int, int);
    ViewWindow(void *p)
    {
        style = 0;
        Build(0, 0, 0, 0, p, -1, 0);
        return;
    }
    void Area(ReadBox r)
    {
        rect = r;
        return;
    }
};
struct ReadFont
{
    char gap[19];
    short height;
    int Width(char *);
};
struct ReadFiles
{
    ReadFont *Font(int);
    void Get(int, char *, int);
};
struct ReadDisplay
{
    int pad[2], w;
};
struct ReadUI
{
    int pad[7];
    ReadDisplay *screen;
};
extern "C"
{
    extern ReadUI *readUI;
    extern ReadFiles *readFiles;
    extern char readInit, readTag[], readAlt[], *readNames[];
    extern int readWidth, readExtra;
    extern char readLabel0[];
    extern char readLabel1[];
    extern char readLabel2[];
    extern char readLabel3[];
    extern char readLabel4[];
    extern char readLabel5[];
}
struct Readout : ViewWindow
{
    int image, unused1, first, second, third, pad2[3], last, extra[3];
    ReadBox box;
    int id;
    ReadFont *font;
    int flags, count, width, index;
    Readout(void *, int, int, int, int, int, int, int, int);
};
Readout::Readout(void *p, int v, int img, int x, int y, int z, int n, int res, int bits) : ViewWindow(p)
{
    int a, b, c, d, e;
    id = res;
    font = readFiles->Font(id);
    if (!readInit)
    {
        readFiles->Get(53, readLabel0, 30);
        readFiles->Get(54, readLabel1, 30);
        readFiles->Get(55, readLabel2, 30);
        readFiles->Get(56, readLabel3, 30);
        readFiles->Get(57, readLabel4, 30);
        readFiles->Get(58, readLabel5, 30);
        readInit = 1;
    }
    index = v;
    image = img;
    first = x;
    second = y;
    third = z;
    last = n;
    flags = bits & ~128;
    c = font->height;
    width = 0;
    for (b = 0; b < 6; b++)
    {
        if ((b == 1 || b == 2) && !(flags & 1))
            continue;
        if (b == 3 || b == 4)
        {
            if (!(flags & 2))
                continue;
            if (flags & 64)
                continue;
        }
        d = font->Width(readNames[b]);
        if (width < d)
            width = d;
    }
    count = 6;
    width += 14;
    readWidth = font->Width(readTag);
    if (!(flags & 64))
        readExtra = font->Width(readAlt);
    else
        readExtra = 0;
    b = readWidth + 10;
    e = c * 2 + 10;
    if (bits & 1)
        e += c * 2;
    if ((bits & 2) && !(bits & 64))
    {
        e += c * 2;
        if (readExtra - 0 > b)
            b = readExtra;
    }
    a = width + b + 6;
    Field();
    Field();
    box.Left(readUI->screen->w - a);
    Field();
    Field();
    box.Right(readUI->screen->w - 1);
    box.t = 0;
    Field();
    box.b = e - 1;
    Field();
    Area(box);
    return;
}
#endif
