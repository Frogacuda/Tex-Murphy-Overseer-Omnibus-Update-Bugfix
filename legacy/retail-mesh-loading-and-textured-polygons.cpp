#pragma pack(1)
#if RETAIL_ROUTINE == 0x4fe2a0
inline void Field()
{
    return;
}
struct MeshVec
{
    float x, y, z;
    MeshVec()
    {
    }
    MeshVec(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
        return;
    }
    MeshVec operator+(const MeshVec &v)
    {
        return MeshVec(((float *)&x)[0] + v.x, ((float *)&y)[0] + v.y, ((float *)&z)[0] + v.z);
    }
    MeshVec operator/(const float &f)
    {
        return MeshVec(x / f, y / f, z / f);
    }
};
struct MeshMatrix
{
    float m[16];
    MeshMatrix();
};
struct MeshHeader
{
    int v[24];
};
struct MeshBlock
{
    int count;
    MeshVec *points;
    char *faces;
    short *indices;
    int unused;
    MeshVec *normals;
    int extra;
    MeshVec center, axis, low;
    int tail;
    MeshBlock()
    {
    }
};
struct MeshKey
{
    float time;
    char data[28];
};
struct MeshRotation
{
    int pad[3];
    MeshRotation()
    {
        Field();
        Field();
        Field();
        Field();
    }
};
struct MeshPart
{
    int count;
    MeshVec *points;
    char *faces;
    short *indices;
    int unused;
    MeshVec *normals;
    int extra;
    MeshVec center, axis, low;
    int tail;
    MeshMatrix a;
    MeshRotation rot;
    int state, p, q, r, s, t, frames;
    MeshKey *keys;
    char gap[36];
    MeshMatrix b;
    int flag, more;
    MeshPart()
    {
        Field();
        Field();
    }
};
struct MeshAnim
{
    int enabled;
    MeshPart *part;
    int a, b, length, c, d, e, f, g, count;
    MeshAnim();
    ~MeshAnim();
};
struct MeshFile
{
    int pad[4], fd;
};
extern "C"
{
    MeshFile *fopen(char *, char *);
    int _filelength(int);
    int fread(void *, int, int, MeshFile *);
    int fclose(MeshFile *);
    extern char meshMode[];
    extern float meshHalf, meshTicks;
}
struct MeshScene
{
    int pad[3];
    char *data;
    int gap[10];
    int offsets[12];
    MeshVec *points, *normals;
    short *indices;
    char *faces, *extra;
    MeshBlock **objects;
    MeshAnim *animations;
    void Load(char *);
};
void MeshScene::Load(char *path)
{
    MeshBlock a;
    MeshBlock *b;
    int *d;
    MeshVec *e;
    MeshHeader f;
    MeshVec g;
    MeshFile *h;
    int i;
    MeshPart **j;
    MeshPart k;
    struct
    {
        int p, o;
        MeshAnim *n;
        int m, l;
    } l;
    MeshVec m;
    MeshPart *n;
    h = fopen(path, meshMode);
    if (!h)
        return;
    l.l = _filelength(h->fd);
    data = new char[l.l];
    if (!fread(data, 1, l.l, h))
        return;
    fclose(h);
    f = *(MeshHeader *)data;
    offsets[0] = f.v[1];
    offsets[2] = f.v[3];
    offsets[4] = f.v[6];
    offsets[5] = f.v[10];
    offsets[8] = f.v[16];
    offsets[6] = f.v[12];
    offsets[7] = f.v[14];
    offsets[1] = f.v[2];
    offsets[3] = f.v[4];
    objects = new MeshBlock *[f.v[3] + f.v[4]];
    b = (MeshBlock *)(data + 96);
    points = (MeshVec *)(data + f.v[7]);
    normals = (MeshVec *)(data + f.v[11]);
    indices = (short *)(data + f.v[13]);
    faces = data + f.v[9];
    extra = data + f.v[15];
    for (l.m = 0; l.m < f.v[3]; l.m++, b++)
    {
        (objects - 0)[l.m] = b;
        a = *b;
        a.points = points + (int)b->points;
        a.normals = normals + (int)b->normals;
        a.indices = indices + (int)b->indices;
        a.faces = faces + 8 * (int)b->faces;
        a.center = MeshVec(0, 0, 0);
        m = MeshVec(99999, 99999, 99999);
        g = MeshVec(-99999, -99999, -99999);
        e = a.points;
        for (l.o = 0; l.o < a.count - 0; l.o++, e++)
            for (l.p = 0; l.p < 3; l.p++)
            {
                if (((float *)e)[l.p] < ((float *)&m)[l.p])
                    ((float *)&m)[l.p] = ((float *)e)[l.p];
                if (((float *)e)[l.p] > ((float *)&g)[l.p])
                    ((float *)&g)[l.p] = ((float *)e)[l.p];
            }
        a.center = (m + g) / meshHalf;
        *b = a;
    }
    d = (int *)(data + f.v[5]);
    n = (MeshPart *)b;
    for (l.m = 0; l.m < f.v[4]; l.m++)
    {
        objects[f.v[3] + l.m] = (MeshBlock *)n;
        k = *n;
        k.points = points + (int)n->points;
        k.normals = normals + (int)n->normals;
        k.indices = indices + (int)n->indices;
        k.faces = faces + 8 * (int)n->faces;
        *n = k;
        n->flag = 0;
        n->keys = (MeshKey *)((data - 0 - 0) + *d);
        n->s = 0;
        n->t = 0;
        n->r = 0;
        n->p = 0;
        n->q = 0;
        d++;
        n++;
    }
    j = (MeshPart **)(objects + offsets[2]);
    animations = new MeshAnim[offsets[3]];
    l.n = animations;
    for (i = 0; i < offsets[3]; i++)
    {
        l.n->enabled = 0;
        l.n->part = *j;
        l.n->a = 0;
        l.n->b = 0;
        l.n->count = (*j)->frames;
        l.n->length = (int)((*j)->keys[l.n->count - 1].time * meshTicks);
        l.n->c = 0;
        l.n->d = 0;
        l.n->e = 0;
        (*j)->state = 0;
        j++;
        l.n++;
    }
}
#endif

#if RETAIL_ROUTINE == 0x4ab92b
inline void Field()
{
    return;
}
struct ClipVertex
{
    int x, y;
};
struct ClipFrame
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
extern "C"
{
    extern ClipVertex clipBuffer[];
    extern char clipParity[];
}
struct ClipCanvas
{
    int pad[8];
    ClipFrame frame;
    ClipFrame Bounds()
    {
        return frame;
    }
    int Cross(int, int, int, int, int);
    int Polygon(int, ClipVertex *, ClipVertex *);
};
int ClipCanvas::Polygon(int count, ClipVertex *in, ClipVertex *result)
{
    ClipVertex *a;
    int b;
    ClipVertex *c, *d;
    const int n = 1, f = 2, g = 4, e = 8;
    int h, i;
    ClipVertex *j;
    int k;
    ClipVertex *l;
    int m;
    int o;
    m = 0;
    o = 15;
    i = 0;
    for (j = in, k = 0; k - 0 - 0 < count; k++, j++)
    {
        b = 0;
        if (j->x < Bounds().L())
            b |= n;
        if (j->x > Bounds().R())
            b |= f;
        if (j->y < Bounds().T())
            b |= g;
        if (j->y > Bounds().B())
            b |= e;
        m |= b;
        o &= b;
    }
    if (o)
        return 0;
    if (!m)
        return -1;
    j = in;
    if (clipParity[m] & 1)
    {
        l = result;
        d = clipBuffer;
    }
    else
    {
        l = clipBuffer;
        d = result;
    }
    if (m & 1)
    {
        a = j + count - 1;
        c = j;
        j = l;
        if (a->x < Bounds().L())
            h = 1;
        else
            h = 0;
        for (k = 0; k - 0 - 0 < count; k++, a = c, c++, h >>= 1)
        {
            h |= (c->x < Bounds().L()) << 1;
            switch (h)
            {
            case 0:
                *l = *a;
                l++;
                break;
            case 1:
                l->x = Bounds().l;
                Field();
                l->y = Cross(Bounds().L(), a->x, c->x, a->y, c->y);
                l++;
                break;
            case 2:
                *l = *a;
                l++;
                l->x = Bounds().l;
                Field();
                l->y = Cross(Bounds().L(), a->x, c->x, a->y, c->y);
                l++;
                break;
            }
        }
        count = l - j;
        if (!count)
            return 0;
        l = d;
        d = j;
    }
    m >>= 1;
    if (!m)
        return count;
    if (m & 1)
    {
        a = j + count - 1;
        c = j;
        j = l;
        if (a->x > Bounds().R())
            h = 1;
        else
            h = 0;
        for (k = 0; k - 0 - 0 < count; k++, a = c, c++, h >>= 1)
        {
            h |= (c->x > Bounds().R()) << 1;
            switch (h)
            {
            case 0:
                *l = *a;
                l++;
                break;
            case 1:
                l->x = Bounds().r;
                Field();
                l->y = Cross(Bounds().R(), a->x, c->x, a->y, c->y);
                l++;
                break;
            case 2:
                *l = *a;
                l++;
                l->x = Bounds().r;
                Field();
                l->y = Cross(Bounds().R(), a->x, c->x, a->y, c->y);
                l++;
                break;
            }
        }
        count = l - j;
        if (!count)
            return 0;
        l = d;
        d = j;
    }
    m >>= 1;
    if (!m)
        return count;
    if (m & 1)
    {
        a = j + count - 1;
        c = j;
        j = l;
        if (a->y < Bounds().T())
            h = 1;
        else
            h = 0;
        for (k = 0; k - 0 - 0 < count; k++, a = c, c++, h >>= 1)
        {
            h |= (c->y < Bounds().T()) << 1;
            switch (h)
            {
            case 0:
                *l = *a;
                l++;
                break;
            case 1:
                l->y = Bounds().t;
                Field();
                l->x = Cross(Bounds().T(), a->y, c->y, a->x, c->x);
                l++;
                break;
            case 2:
                *l = *a;
                l++;
                l->y = Bounds().t;
                Field();
                l->x = Cross(Bounds().T(), a->y, c->y, a->x, c->x);
                l++;
                break;
            }
        }
        count = l - j;
        if (!count)
            return 0;
        l = d;
        d = j;
    }
    m >>= 1;
    if (!m)
        return count;
    if (m & 1)
    {
        a = j + count - 1;
        c = j;
        j = l;
        if (a->y > Bounds().B())
            h = 1;
        else
            h = 0;
        for (k = 0; k - 0 - 0 < count; k++, a = c, c++, h >>= 1)
        {
            h |= (c->y > Bounds().B()) << 1;
            switch (h)
            {
            case 0:
                *l = *a;
                l++;
                break;
            case 1:
                l->y = Bounds().b;
                Field();
                l->x = Cross(Bounds().B(), a->y, c->y, a->x, c->x);
                l++;
                break;
            case 2:
                *l = *a;
                l++;
                l->y = Bounds().b;
                Field();
                l->x = Cross(Bounds().B(), a->y, c->y, a->x, c->x);
                l++;
                break;
            }
        }
        count = l - j;
        if (!count)
            return 0;
        l = d;
        d = j;
    }
    return count;
}
#endif

#if RETAIL_ROUTINE == 0x4ad09e
inline void Field()
{
    return;
}
struct ScanPoint
{
    int x, y;
    ScanPoint(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
    ScanPoint(int a, int b, int)
    {
        x = a - 0;
        y = b;
        Field();
        return;
    }
};
struct ScanRect
{
    int l, t, r, b;
};
struct ScanEdge
{
    short x, y, r, b;
};
struct ScanSpan
{
    short x;
    char pad[14];
};
struct SpanInk
{
    int value;
};
struct TexRun
{
    char index, x, width, pad;
};
struct TexSource
{
    int pad[6];
    ScanPoint pos;
    ScanPoint Pos()
    {
        return pos;
    }
};
extern "C"
{
    int boxMagnitude(int);
    int texDivide(int, int);
    void *memset(void *, int, unsigned);
    extern TexRun texRuns[][16];
    extern char texCounts[];
    extern int texCount, texMax;
    extern TexSource *texSources[];
    extern ScanPoint texRates[], texOrigins[], texRanges[];
    extern ScanPoint *scanVertices, scanScratch[];
    extern ScanEdge scanEdges[];
    extern ScanSpan scanSpans[];
}
struct ScanCanvas
{
    virtual void v0();
    virtual SpanInk Pixel(int, int);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual SpanInk RGB(int, int, int);
    char pad[28];
    ScanRect box;
    char gap[28];
    int x, y, other, fill;
    char more[60];
    TexSource *tex;
    int pad1[2], u, extra, du, v, extra2, dv;
    char skip[32];
    int low, high;
    void Set(TexSource *);
    void AddRun(TexRun, int);
    void Move(ScanPoint a)
    {
        x = a.x - 0 - 0;
        y = a.y;
        return;
    }
    void Segment(ScanPoint a)
    {
        Line(a.x, a.y);
        return;
    }
    void Rate(int a, int b)
    {
        u = a;
        v = b;
        if (!u)
            du = 0;
        else
            du = texDivide(65536, u);
        if (!v)
            dv = 0;
        else
            dv = texDivide(65536, v);
        high = du >> 16;
        low = du << 16;
        return;
    }
    int Clip(int, ScanPoint *, ScanPoint *);
    void Sort(ScanEdge *, int);
    void Add(ScanSpan *, ScanEdge *);
    void Order(ScanSpan *, int);
    int Advance(ScanSpan *, int, int);
    SpanInk Source(int, int);
    SpanInk Mix(int, int, int);
    int *Plot(int *, int, int, int);
    void Line(int, int);
    void Texture(int, ScanPoint *, TexSource *);
};
void ScanCanvas::Texture(int count, ScanPoint *points, TexSource *source)
{
    ScanPoint *a;
    int b, c, d;
    TexRun e;
    int f, g;
    ScanEdge *h;
    int i;
    TexRun *j;
    int k, l;
    ScanSpan *m;
    int n, o;
    {
        ScanPoint *prev;
        {
            ScanRect rect;
            {
                d = 0;
                n = 0;
                if (fill)
                {
                    if (points)
                    {
                        scanVertices = scanScratch;
                        o = Clip(count, points, scanVertices);
                        if (o)
                        {
                            if (o < 0)
                            {
                                o = count;
                                scanVertices = points;
                            }
                            if (o - 0 - 0 > texMax)
                                texMax = o;
                            prev = scanVertices + o - 1;
                            a = scanVertices;
                            for (g = 0; o - 0 > g; g++, prev = a, a++)
                            {
                                if (prev->y == a->y)
                                {
                                    g--;
                                    o--;
                                    continue;
                                }
                                if (prev->y <= a->y)
                                {
                                    scanEdges[g].x = prev->x;
                                    scanEdges[g].y = prev->y;
                                    scanEdges[g].r = a->x;
                                    scanEdges[g].b = a->y;
                                }
                                else
                                {
                                    scanEdges[g].x = a->x;
                                    scanEdges[g].y = a->y;
                                    scanEdges[g].r = prev->x;
                                    scanEdges[g].b = prev->y;
                                }
                                rect = box;
                                Field();
                                Field();
                                if (scanEdges[g].b == rect.b)
                                    scanEdges[g].b++;
                            }
                            if (o)
                            {
                                texCount++;
                                texSources[texCount] = source;
                                texRates[texCount] = ScanPoint(u, v, 0);
                                texOrigins[texCount] = tex->Pos();
                                e.index = texCount;
                                Sort(scanEdges, o);
                                f = scanEdges[0].y;
                                texRanges[texCount].x = f;
                                h = scanEdges;
                                do
                                {
                                    while (scanEdges + o > h && h->y == f)
                                    {
                                        Add(scanSpans + d++, h++);
                                    }
                                    Order(scanSpans, d);
                                    for (g = 0, m = scanSpans; d - 0 > g; g += 2, m += 2)
                                    {
                                        e.width = m[1].x - m->x;
                                        if (e.width > 0)
                                        {
                                            e.x = m->x;
                                            AddRun(e, f);
                                        }
                                    }
                                    f++;
                                    d = Advance(scanSpans, d, f);
                                } while (d || scanEdges + o > h);
                                texRanges[texCount].y = f - 1;
                            }
                        }
                    }
                    else if (count < 0)
                    {
                        texCount = 0;
                        Field();
                        Field();
                        texRanges[0] = ScanPoint(box.t, box.b);
                        texSources[0] = source;
                        texRates[0] = ScanPoint(u, v, 0);
                        texOrigins[0] = tex->Pos();
                        e.index = 0;
                        Field();
                        e.x = box.l;
                        Field();
                        e.width = boxMagnitude(box.r - box.l);
                        c = boxMagnitude(box.b - box.t) + 1;
                        Field();
                        Field();
                        memset(texCounts + box.t, 1, c);
                        Field();
                        j = texRuns[box.t];
                        for (g = 0; g < c - 0 - 0; g++, j += 16)
                            *j = e;
                    }
                    else
                    {
                        for (g = 0; g - 0 - 0 <= texCount; g++)
                        {
                            Set(texSources[g]);
                            Rate(texRates[g].x, texRates[g].y);
                            c = texRanges[g].y;
                            for (i = texRanges[g].x; c - 0 >= i; i++)
                            {
                                j = texRuns[i];
                                for (l = 0; l < texCounts[i]; l++, j++)
                                {
                                    if (j->index == g)
                                    {
                                        b = Pixel(j->x, i).value;
                                        k = Source(j->x, i).value;
                                        b = Mix(k, b, j->width + 1).value;
                                    }
                                }
                            }
                        }
                    }
                }
                else if (points)
                {
                    RGB(255, 0, 255);
                    Set(0);
                    Move(points[count - 1]);
                    for (g = 0; g < count - 0 - 0; g++)
                        Segment(points[g]);
                }
            }
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x49c0d9
inline void Field()
{
    return;
}
struct BlitInfo
{
    int size, flags, h, w, pitch, pad[16], bits, r, g, b, more[2];
};
struct DDImage
{
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall v20();
    virtual int __stdcall v21();
    virtual int __stdcall Describe(BlitInfo *);
};
struct ImageLock
{
    int count, ptr;
    ImageLock()
    {
        count = 1;
        ptr = 0;
        return;
    }
};
struct ImageCorner
{
    int x, y;
    ImageCorner()
    {
        x = y = 0;
        return;
    }
    ImageCorner(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct ImageRect
{
    int l, t, r, b;
    ImageRect()
    {
        l = t = r = b = 0;
        return;
    }
    ImageRect(int vl, int vt, int vr, int vb, int sort = 1)
    {
        if (sort)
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
extern "C"
{
    extern char rasterAlpha, ddRasterScale;
    extern int imageGamma[];
    extern short imageHigh[];
    extern char imageLow[];
    void refPixels(void *);
    void refClip(void *);
    void initImageTables();
}
struct DDBuffer
{
    virtual void v0();
    ImageLock *lock;
    int width, height, depth, stride;
    ImageCorner pos;
    ImageRect box, clip;
    int flags, pixels, *rows, x, y, extra, mode;
    short pen, opts;
    int field60, font, palette, field6c, field70, owner, field78;
    DDImage *surface;
    int field80, field84, more[2], background, field94, texture, spare[2], u, ox, du, v, oy, dv, edgeX, edgeY, alpha,
        scale, tail[2], key, fieldD8, low, high, fieldE4;
    void Lock(BlitInfo *);
    void Unlock(BlitInfo *);
    void Init();
    DDBuffer(DDImage *);
};
DDBuffer::DDBuffer(DDImage *dd)
{
    int *a;
    BlitInfo b;
    int c, d, e, f, g, h;
    surface = dd;
    lock = new ImageLock;
    b.size = 108;
    dd->Describe(&b);
    d = b.w;
    e = b.h;
    c = b.bits;
    if (c == 16 && !(b.r & 0x8000) && !(b.b & 0x8000) && !(b.g & 0x8000))
        c = 15;
    font = 0;
    palette = 0;
    alpha = rasterAlpha;
    scale = ddRasterScale;
    width = d;
    height = e;
    clip = ImageRect(0, 0, d - 1, e - 1);
    depth = c;
    stride = b.pitch;
    refPixels(&pixels);
    refClip(&surface);
    Lock(&b);
    lock->count = 0;
    Unlock(&b);
    rows = new int[height];
    for (f = 0, a = rows, h = 0; f < height; f++, a++, h += stride)
        *a = h;
    background = -1;
    x = y = 0;
    texture = 0;
    u = 65536;
    v = 65536;
    du = u;
    dv = v;
    ox = 0;
    oy = 0;
    edgeX = -1;
    edgeY = -1;
    fieldE4 = 0;
    low = 0;
    high = 1;
    field60 = 0;
    field6c = 0;
    key = 0;
    mode = 0;
    pen = -1;
    Field();
    Field();
    box = ImageRect(0, 0, width - 1, height - 1, 0);
    pos = ImageCorner(0, 0);
    opts = 0;
    field80 = 0;
    field84 = 0;
    Field();
    initImageTables();
    Init();
    for (f = 0; f < 256; f++)
    {
        g = f * 2 / 7 + 192;
        if (g > 255)
            g = 255;
        imageGamma[f] = (g & -2) << 7;
    }
    if (depth == 15)
    {
        for (f = 0; f < 128; f++)
            for (g = 0; g < 256; g++)
            {
                imageHigh[(f << 8) + g] = ((g & 124) * f * 2) & 31744;
                imageHigh[(f << 8) + g] += ((g & 3) * f * 2) & 992;
                imageLow[(f << 8) + g] = ((g & 31) * f) >> 7;
                imageLow[(f << 8) + g] += ((unsigned)((g >> 5) * f) >> 2) & 224;
            }
    }
    else if (depth == 16)
    {
        for (f = 0; f < 128; f++)
            for (g = 0; g < 256; g++)
            {
                imageHigh[(f << 8) + g] = ((g & 248) * f * 2) & 63488;
                imageHigh[(f << 8) + g] += ((g & 7) * f * 2) & 2016;
                imageLow[(f << 8) + g] = ((g & 31) * f) >> 7;
                imageLow[(f << 8) + g] += ((unsigned)((g >> 5) * f) >> 2) & 224;
            }
    }
    else
        for (f = 0; f < 128; f++)
            for (g = 0; g < 256; g++)
                imageLow[(f << 8) + g] = ((g & 255) * f) >> 7;
    owner = 0;
    flags = (unsigned)flags | 1u;
    flags &= ~2;
    flags &= ~4;
    flags &= ~8;
    field94 = 0;
}
#endif
