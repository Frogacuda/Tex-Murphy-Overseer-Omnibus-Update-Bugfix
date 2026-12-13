#pragma pack(1)
#if RETAIL_ROUTINE == 0x49ed83
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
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
            if (vt + 0 < vb)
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
struct OriginPair
{
    int x, y;
};
extern "C"
{
    extern int allowExtract;
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct ExtractImage
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual void v3();
    virtual int *Next(int *, int, int);
    virtual void v5();
    virtual void v6();
    virtual ExtractImage *Make(int, int);
    char pad[16];
    int pitch;
    OriginPair origin;
    Rect box;
    char pad2[28];
    int x, y, unused, solid;
    int *Plot(int *, int, int, int);
    void Line(int, int);
    void Setup(Rect &i, int l, int t, int r, int b)
    {
        struct
        {
            OriginPair o;
            int x, y, w, z;
        } o;
        o.o = origin;
        o.z = o.o.y + b;
        o.w = o.o.x - 0 - 0 - 0 - 0 + r;
        o.y = o.o.y - 0 - 0 - 0 - 0 + t;
        o.x = o.o.x - 0 - 0 - 0 - 0 + l;
        i.Set(o.x, o.y, o.w, o.z);
        return;
    }
    void Start(OriginPair &out, int h, int v)
    {
        int d = v, e = h;
        OriginPair a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = e;
        y = d;
        out = a;
        return;
    }
    void Move(OriginPair &out, int h, int v)
    {
        OriginPair a;
        int b = y - 0 - 0 - 0 - 0 - 0, c = x - 0 - 0 - 0 - 0 - 0;
        a.x = c;
        a.y = b;
        Field();
        x = h;
        y = v;
        out = a;
        return;
    }
    int Step(int v)
    {
        int temp = v;
        temp += pitch;
        return temp;
    }
    void Stripe(int, int, int, int);
};
void ExtractImage::Stripe(int l, int t, int r, int b)
{
    int a, c, d, e, f, g;
    Rect h, i;
    struct
    {
        int step, plot, next, pixel;
    } j;
    OriginPair k, m;
    int n;
    e = x;
    g = y;
    if (solid)
    {
        Setup(i, l, t, r, b);
        box.Intersect(&h, i);
        if (h.Valid())
        {
            Field();
            Field();
            if (t - 0 - 0 < h.t)
            {
                Field();
                Field();
                if ((h.t - t) & 1)
                {
                    Field();
                    n = t + 1;
                    t = n;
                    Field();
                }
            }
        }
        if (h.Valid())
        {
            Field();
            Field();
            a = *Pixel(&j.pixel, h.l, h.t + 1);
            c = boxMagnitude(h.r - h.l) + 1;
            Field();
            Field();
            d = (boxMagnitude(h.b - h.t) + 1) / 2;
            for (f = 0; f - 0 < d; f++, a = *Next(&j.next, a, c))
            {
                a = *Plot(&j.plot, a, a, c);
                j.step = Step(a);
                a = j.step;
            }
        }
    }
    else
    {
        Field();
        Field();
        Start(k, l, t);
        Field();
        Field();
        Line(r, t);
        Field();
        Field();
        Line(r, b);
        Field();
        Field();
        Line(l, b);
        Field();
        Field();
        Line(l, t);
        Move(m, e, g);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50a9dd
inline void Field()
{
    return;
}
struct WalkVec
{
    float x, y, z;
};
struct WalkNode
{
    short plane, left, right, count;
    int first;
    WalkVec low, high;
};
struct WalkFace
{
    int data;
    short flags, extra;
    unsigned bits;
};
struct WalkPlane
{
    float x, y, z, d, length;
};
struct WalkVis
{
    int pad[2];
    unsigned *mask;
};
extern "C"
{
    extern float walkZero, walkNear, walkFar;
}
struct WalkTree
{
    int pad[7];
    WalkPlane *planes;
    int gap;
    WalkFace *faces;
    int spare;
    WalkNode *nodes;
    int rest[16];
    WalkVec eye;
    int more[2];
    WalkFace *out;
    WalkVis *vis;
    int Check(WalkVec, WalkVec);
    void Leaf(int);
    void Walk(int, int);
};
void WalkTree::Walk(int id, int check)
{
    WalkNode *a;
    int b;
    float c;
    WalkPlane *d;
    int e, f;
    WalkFace *g;
    unsigned h, i, j, k;
    e = check;
    a = (nodes - 0) + id;
    if (check)
    {
        b = Check(a->low, a->high);
        if (!b)
            return;
        if (b == 1)
            e = 0;
    }
    d = planes + a->plane;
    Field();
    if ((c = (d - 0 - 0)->y * eye.y + eye.z * d->z + eye.x * d->x - d->d) < walkZero)
    {
        if (a->left > 0)
            Walk(a->left, e);
        else if (a->left)
            Leaf(a->left);
        if (c < walkNear)
        {
            for (f = 0, g = faces + a->first; f < a->count; f++, g++)
            {
                if (g->flags & 32768)
                {
                    h = (g->bits & 0x7fe0) >> 5;
                    i = g->bits & 31;
                    Field();
                    if ((vis->mask[h] >> i) & 1)
                    {
                        *out = *g;
                        out++;
                    }
                }
            }
        }
        if (a->right > 0)
            Walk(a->right, e);
        else if (a->right)
            Leaf(a->right);
    }
    else
    {
        if (a->right > 0)
            Walk(a->right, e);
        else if (a->right)
            Leaf(a->right);
        if (c > walkFar)
        {
            for (f = 0, g = faces + a->first; f < a->count; f++, g++)
            {
                if (!(g->flags & 32768))
                {
                    j = (g->bits & 0x7fe0) >> 5;
                    k = g->bits & 31;
                    Field();
                    if ((vis->mask[j] >> k) & 1)
                    {
                        *out = *g;
                        out++;
                    }
                }
            }
        }
        if (a->left > 0)
            Walk(a->left, e);
        else if (a->left)
            Leaf(a->left);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x5080de
// Zero offsets preserve the retail VC4.2 x87 evaluation order for each dot product.
#define MAT_OFFSET_1 -0
#define MAT_OFFSET_2 -0 - 0
#define MAT_OFFSET_3 -0 - 0 - 0
#define MAT_OFFSET_4 -0 - 0 - 0 - 0
#define MAT_OFFSET_5 -0 - 0 - 0 - 0 - 0
#define MAT_OFFSET_6 -0 - 0 - 0 - 0 - 0 - 0
#define MAT_OFFSET_7 -0 - 0 - 0 - 0 - 0 - 0 - 0
#define MAT_AT(obj, index, depth) (obj.m MAT_OFFSET_##depth)[index]
#define MAT_RAW(obj, index, depth) ((float *)&obj MAT_OFFSET_##depth)[index]
inline void Field()
{
    return;
}
struct Mat4
{
    float m[16];
    Mat4();
};
extern "C" Mat4 MatrixProduct(Mat4 &a, Mat4 &b)
{
    Mat4 c;
    Field();
    c.m[0] = MAT_AT(a, 0, 1) * MAT_AT(b, 0, 2) + MAT_AT(a, 1, 4) * MAT_AT(b, 4, 7) + MAT_RAW(a, 2, 1) * b.m[8] +
             MAT_AT(a, 3, 3) * MAT_RAW(b, 12, 1);
    c.m[1] = a.m[0] * b.m[1] + MAT_AT(a, 1, 2) * MAT_AT(b, 5, 7) + MAT_AT(a, 2, 7) * MAT_AT(b, 9, 7) +
             MAT_AT(a, 3, 5) * MAT_AT(b, 13, 4);
    c.m[2] = MAT_AT(a, 0, 1) * MAT_AT(b, 2, 3) + MAT_AT(a, 1, 4) * MAT_AT(b, 6, 4) +
             MAT_AT(a, 2, 3) * MAT_AT(b, 10, 5) + MAT_AT(a, 3, 3) * MAT_AT(b, 14, 4);
    c.m[3] = MAT_AT(a, 0, 2) * MAT_AT(b, 3, 6) + MAT_AT(a, 1, 5) * MAT_AT(b, 7, 2) +
             MAT_AT(a, 2, 6) * MAT_RAW(b, 11, 1) + MAT_RAW(a, 3, 1) * MAT_AT(b, 15, 2);
    c.m[4] = MAT_RAW(a, 4, 6) * MAT_AT(b, 0, 4) + MAT_AT(a, 5, 5) * MAT_AT(b, 4, 7) +
             MAT_AT(a, 6, 6) * MAT_RAW(b, 8, 1) + MAT_AT(a, 7, 7) * MAT_RAW(b, 12, 4);
    c.m[5] = MAT_AT(a, 4, 2) * MAT_AT(b, 1, 2) + MAT_AT(a, 5, 2) * MAT_AT(b, 5, 6) + a.m[6] * MAT_AT(b, 9, 7) +
             MAT_AT(a, 7, 4) * b.m[13];
    c.m[6] = MAT_RAW(a, 4, 1) * b.m[2] + MAT_AT(a, 5, 6) * MAT_AT(b, 6, 5) + MAT_AT(a, 6, 2) * MAT_AT(b, 10, 4) +
             a.m[7] * MAT_AT(b, 14, 1);
    c.m[7] = MAT_AT(a, 4, 6) * MAT_AT(b, 3, 6) + MAT_AT(a, 5, 3) * b.m[7] + MAT_AT(a, 6, 2) * b.m[11] +
             a.m[7] * MAT_RAW(b, 15, 1);
    c.m[8] = MAT_AT(a, 8, 4) * MAT_AT(b, 0, 2) + MAT_AT(a, 9, 3) * MAT_AT(b, 4, 4) +
             MAT_AT(a, 10, 4) * MAT_RAW(b, 8, 1) + MAT_AT(a, 11, 5) * MAT_RAW(b, 12, 1);
    c.m[9] = MAT_RAW(a, 8, 1) * MAT_AT(b, 1, 1) + MAT_AT(a, 9, 7) * MAT_AT(b, 5, 7) +
             MAT_AT(a, 10, 6) * MAT_AT(b, 9, 7) + MAT_AT(a, 11, 2) * b.m[13];
    c.m[10] = MAT_AT(a, 8, 1) * MAT_AT(b, 2, 3) + MAT_AT(a, 9, 2) * MAT_AT(b, 6, 2) +
              MAT_AT(a, 10, 4) * MAT_AT(b, 10, 6) + MAT_RAW(a, 11, 1) * MAT_AT(b, 14, 4);
    c.m[11] = MAT_AT(a, 8, 3) * MAT_AT(b, 3, 6) + MAT_AT(a, 9, 6) * MAT_AT(b, 7, 5) +
              MAT_AT(a, 10, 5) * MAT_AT(b, 11, 3) + a.m[11] * MAT_AT(b, 15, 2);
    c.m[12] = MAT_AT(a, 12, 2) * MAT_AT(b, 0, 3) + MAT_RAW(a, 13, 3) * MAT_AT(b, 4, 5) +
              MAT_AT(a, 14, 5) * MAT_AT(b, 8, 2) + MAT_RAW(a, 15, 4) * MAT_AT(b, 12, 3);
    c.m[13] = MAT_AT(a, 12, 2) * MAT_AT(b, 1, 5) + MAT_AT(a, 13, 5) * MAT_AT(b, 5, 7) +
              MAT_AT(a, 14, 7) * MAT_AT(b, 9, 7) + MAT_AT(a, 15, 7) * MAT_AT(b, 13, 6);
    c.m[14] = a.m[12] * MAT_AT(b, 2, 2) + MAT_AT(a, 13, 2) * MAT_AT(b, 6, 2) + MAT_RAW(a, 14, 6) * MAT_RAW(b, 10, 4) +
              MAT_RAW(a, 15, 1) * MAT_AT(b, 14, 6);
    c.m[15] = MAT_RAW(a, 12, 1) * MAT_AT(b, 3, 6) + MAT_AT(a, 13, 5) * MAT_AT(b, 7, 7) +
              MAT_AT(a, 14, 4) * MAT_AT(b, 11, 3) + a.m[15] * MAT_AT(b, 15, 7);
    return c;
}
#endif

#if RETAIL_ROUTINE == 0x507d21
// Zero offsets preserve the retail VC4.2 x87 evaluation order for each dot product.
#define MAT_OFFSET_1 -0
#define MAT_OFFSET_2 -0 - 0
#define MAT_OFFSET_3 -0 - 0 - 0
#define MAT_OFFSET_4 -0 - 0 - 0 - 0
#define MAT_OFFSET_5 -0 - 0 - 0 - 0 - 0
#define MAT_OFFSET_6 -0 - 0 - 0 - 0 - 0 - 0
#define MAT_OFFSET_7 -0 - 0 - 0 - 0 - 0 - 0 - 0
#define MAT_AT(obj, index, depth) (obj.m MAT_OFFSET_##depth)[index]
#define MAT_RAW(obj, index, depth) ((float *)&obj MAT_OFFSET_##depth)[index]
inline void Field()
{
    return;
}
struct Mat4
{
    float m[16];
    Mat4();
    Mat4 &Multiply(Mat4 &);
};
Mat4 &Mat4::Multiply(Mat4 &b)
{
    Mat4 c;
    Field();
    c.m[0] = MAT_AT((*this), 0, 6) * MAT_AT(b, 0, 1) + MAT_AT((*this), 1, 5) * MAT_AT(b, 4, 5) +
             MAT_AT((*this), 2, 6) * b.m[8] + MAT_AT((*this), 3, 3) * MAT_RAW(b, 12, 3);
    c.m[1] = MAT_RAW((*this), 0, 1) * MAT_RAW(b, 1, 5) + MAT_RAW((*this), 1, 4) * MAT_AT(b, 5, 1) +
             MAT_RAW((*this), 2, 1) * MAT_RAW(b, 9, 4) + MAT_RAW((*this), 3, 2) * MAT_RAW(b, 13, 1);
    c.m[2] = MAT_AT((*this), 0, 1) * MAT_AT(b, 2, 3) + MAT_AT((*this), 1, 5) * MAT_AT(b, 6, 4) +
             MAT_AT((*this), 2, 4) * MAT_AT(b, 10, 5) + MAT_AT((*this), 3, 7) * MAT_AT(b, 14, 6);
    c.m[3] = MAT_RAW((*this), 0, 1) * MAT_AT(b, 3, 1) + MAT_RAW((*this), 1, 3) * MAT_AT(b, 7, 3) +
             MAT_RAW((*this), 2, 3) * MAT_RAW(b, 11, 1) + MAT_AT((*this), 3, 4) * MAT_AT(b, 15, 3);
    c.m[4] = MAT_RAW((*this), 4, 5) * MAT_AT(b, 0, 1) + MAT_RAW((*this), 5, 5) * MAT_RAW(b, 4, 5) +
             MAT_RAW((*this), 6, 5) * MAT_AT(b, 8, 3) + MAT_RAW((*this), 7, 1) * MAT_AT(b, 12, 2);
    c.m[5] = MAT_AT((*this), 4, 6) * MAT_AT(b, 1, 6) + MAT_AT((*this), 5, 6) * MAT_AT(b, 5, 4) +
             MAT_RAW((*this), 6, 3) * MAT_AT(b, 9, 6) + (*this).m[7] * MAT_RAW(b, 13, 2);
    c.m[6] = MAT_RAW((*this), 4, 1) * MAT_RAW(b, 2, 1) + MAT_AT((*this), 5, 7) * b.m[6] +
             MAT_RAW((*this), 6, 3) * MAT_RAW(b, 10, 2) + (*this).m[7] * b.m[14];
    c.m[7] = MAT_AT((*this), 4, 1) * MAT_AT(b, 3, 3) + MAT_RAW((*this), 5, 1) * MAT_AT(b, 7, 7) +
             MAT_RAW((*this), 6, 4) * MAT_RAW(b, 11, 2) + MAT_RAW((*this), 7, 4) * MAT_RAW(b, 15, 4);
    c.m[8] = (*this).m[8] * b.m[0] + MAT_AT((*this), 9, 6) * MAT_AT(b, 4, 5) +
             MAT_AT((*this), 10, 6) * MAT_AT(b, 8, 4) + MAT_AT((*this), 11, 4) * MAT_AT(b, 12, 2);
    c.m[9] = MAT_AT((*this), 8, 1) * MAT_AT(b, 1, 3) + MAT_RAW((*this), 9, 4) * MAT_RAW(b, 5, 3) +
             (*this).m[10] * MAT_RAW(b, 9, 4) + (*this).m[11] * b.m[13];
    c.m[10] = MAT_AT((*this), 8, 1) * MAT_RAW(b, 2, 2) + MAT_AT((*this), 9, 5) * MAT_RAW(b, 6, 6) +
              MAT_RAW((*this), 10, 6) * MAT_RAW(b, 10, 5) + (*this).m[11] * MAT_AT(b, 14, 4);
    c.m[11] = MAT_AT((*this), 8, 1) * MAT_RAW(b, 3, 6) + MAT_AT((*this), 9, 5) * MAT_AT(b, 7, 6) +
              MAT_RAW((*this), 10, 4) * MAT_RAW(b, 11, 1) + MAT_RAW((*this), 11, 6) * MAT_RAW(b, 15, 4);
    c.m[12] = MAT_AT((*this), 12, 3) * MAT_AT(b, 0, 2) + (*this).m[13] * b.m[4] +
              MAT_AT((*this), 14, 6) * MAT_AT(b, 8, 3) + MAT_RAW((*this), 15, 6) * MAT_RAW(b, 12, 4);
    c.m[13] = MAT_RAW((*this), 12, 4) * MAT_RAW(b, 1, 6) + MAT_RAW((*this), 13, 2) * MAT_AT(b, 5, 1) +
              MAT_RAW((*this), 14, 1) * MAT_RAW(b, 9, 2) + (*this).m[15] * MAT_RAW(b, 13, 1);
    c.m[14] = MAT_AT((*this), 12, 1) * MAT_AT(b, 2, 3) + MAT_RAW((*this), 13, 1) * MAT_RAW(b, 6, 2) +
              MAT_AT((*this), 14, 7) * MAT_AT(b, 10, 1) + MAT_AT((*this), 15, 2) * MAT_RAW(b, 14, 3);
    c.m[15] = (*this).m[12] * MAT_RAW(b, 3, 6) + MAT_RAW((*this), 13, 1) * MAT_AT(b, 7, 7) +
              MAT_RAW((*this), 14, 2) * b.m[11] + MAT_AT((*this), 15, 7) * MAT_RAW(b, 15, 2);
    *this = c;
    return *this;
}
#endif

#if RETAIL_ROUTINE == 0x50c8bd
struct FrameDim
{
    unsigned id, w, h;
};
struct FrameBlock
{
    void *dest;
    int pad[4], flags, gap;
    void *palette;
    int pitch, other[3], state, value;
    FrameDim *dim;
    void *blocks;
    int temp;
    char stream[4];
};
extern "C"
{
    extern int frameState, frameValue;
    int frameHeader(char *, char *);
    void frameColor(char *, void *);
    void frameDecode(int, char *, void *);
    void frame16(void *, unsigned, unsigned, int, void *, int, void *);
    void frame8(void *, unsigned, unsigned, int, void *, int);
    void *memset(void *, int, unsigned);
    int frameRead(char *src, FrameBlock *p, char *map)
    {
        int a;
        char *b;
        int c, d, e, f;
        char g[1024];
        int h;
        FrameDim *i;
        char *j;
        short *k;
        int l, m;
        char *n;
        int o;
        n = src;
        e = 0;
        o = *(int *)n;
        a = o >> 24;
        o &= 0xffffff;
        e += 4;
        n = src + e;
        frameState = p->state;
        frameValue = p->value;
        if (a & 64)
        {
            e += frameHeader(n, p->stream);
            n = src + e;
            p->state = frameState;
            p->value = frameValue;
        }
        if (a & 1)
        {
            c = *(int *)n;
            e += 4;
            n = src + e;
            b = n;
            e += c;
            n = src + e;
            if (p->flags & 8)
            {
                memset(g, 0, 1024);
                frameColor(b, g);
                j = g;
                k = (short *)p->palette;
                for (l = 0; l < 256; l++)
                {
                    if (j[3])
                    {
                        j[3] = 0;
                        h = map[j[0]] >> 3;
                        d = map[j[1]] >> 3;
                        m = map[j[2]] >> 3;
                        *k = (d << 5) | (h << 10) | m;
                    }
                    j += 4;
                    k++;
                }
            }
            else
            {
                frameColor(b, p->palette);
                j = (char *)p->palette;
                for (l = 0; l < 256; l++)
                {
                    if (j[3])
                    {
                        j[0] = map[j[0]];
                        j[1] = map[j[1]];
                        j[2] = map[j[2]];
                        j[3] = 0;
                    }
                    j += 4;
                }
            }
        }
        if (a & 2)
        {
            f = *(int *)n;
            e += 4;
            n = src + e;
            frameDecode(f, n, p->blocks);
            e += f;
            n = src + e;
            i = p->dim;
            if (p->flags & 8)
                frame16(p->blocks, i->w >> 2, i->h >> 2, 0, p->dest, p->pitch, p->palette);
            else
                frame8(p->blocks, i->w >> 2, i->h >> 2, 0, p->dest, p->pitch);
        }
        if (a & 1)
            return -e;
        else
            return e;
    }
}
#endif

#if RETAIL_ROUTINE == 0x50beff
inline void Field()
{
    return;
}
extern "C" double sqrt(double);
struct EmitVec
{
    float x, y, z;
};
struct EmitUV
{
    float u, v;
};
struct EmitPlane
{
    float values[5];
};
struct EmitFace
{
    short count;
    unsigned short start, plane, attr;
    int flags;
};
struct EmitMatrix
{
    float m[16];
    EmitMatrix();
    void Translate(EmitVec *);
    void Rotate(float, float);
};
struct EmitShape
{
    int nv;
    EmitVec *vertices;
    EmitUV *uv;
    short *indices;
    int nf;
    EmitFace *faces;
    int flags;
    EmitVec center;
    int unused[27], v, i, t, extra, p;
    EmitMatrix *Transform();
};
extern "C" void emitTransform(EmitVec *, EmitVec *, EmitMatrix *);
struct EmitBuffer
{
    int pad[13], nv;
    EmitVec *vertices;
    int maxI, ni;
    short *indices;
    int maxT, nt;
    EmitUV *uv;
    int maxP, np;
    EmitPlane *planes;
    int maxF, nf;
    void Plane(EmitFace *, EmitPlane *);
    void Face(int, EmitFace *);
    void Add(EmitVec *, EmitShape *);
};
void EmitBuffer::Add(EmitVec *eye, EmitShape *s)
{
    EmitPlane *a;
    short *b;
    EmitUV *c;
    EmitVec *d;
    EmitFace e;
    EmitMatrix *f;
    short *g;
    int h, i, j;
    EmitVec *k;
    EmitShape *l;
    EmitFace *m;
    EmitMatrix n;
    struct
    {
        float nx, ny, nz;
        EmitVec offset;
        float sine, length, cosine, dz, dx;
        EmitUV *uv;
    } o;
    Field();
    j = nv;
    if ((s->flags & 6) == 4)
    {
        o.dx = s->center.x - eye->x;
        o.dz = s->center.z - eye->z;
        Field();
        o.length = (float)sqrt(((float *)&o.dx)[0] * ((float *)&o.dx)[0] + o.dz * o.dz);
        Field();
        o.cosine = o.dz / o.length;
        o.sine = o.dx / o.length;
        o.nz = -s->center.z;
        o.ny = -s->center.y;
        o.nx = -s->center.x;
        o.offset.x = o.nx;
        o.offset.y = o.ny;
        o.offset.z = o.nz;
        Field();
        Field();
        n.Translate(&o.offset);
        n.Rotate(o.sine, o.cosine);
        n.Translate(&s->center);
        f = &n;
    }
    else
    {
        l = s;
        l->v = nv;
        l->i = ni;
        l->t = nt;
        l->extra = nf;
        l->p = np;
        f = l->Transform();
    }
    d = s->vertices;
    k = vertices + nv;
    for (h = 0; h < s->nv; h++, k++, d++)
        emitTransform(k, d, f);
    nv += s->nv;
    m = s->faces + (s->nf - 1);
    for (m = s->faces, h = 0; h < s->nf; h++, m++)
    {
        e = *m;
        e.flags |= 0x8000;
        b = s->indices + m->start;
        g = indices + ni;
        e.start = ni;
        ni += m->count;
        c = s->uv + m->start;
        o.uv = uv + nt;
        nt += m->count;
        for (i = 0; i < m->count; i++)
        {
            *g = *b + j;
            b++;
            g++;
            *o.uv = *c;
            c++;
            o.uv++;
        }
        e.plane = np;
        a = planes + np;
        np++;
        Plane(&e, a);
        Face(0, &e);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4d95a0
extern "C" int scrollMagnitude(int);
inline void Field()
{
    return;
}
struct FontInfo
{
    char pad[9];
    unsigned char height;
};
struct EntryFont
{
    FontInfo *info;
    int Height()
    {
        return info->height;
    }
};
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
    virtual Canvas *Create(int, int);
    char pad[0x64];
    EntryFont *font;
    EntryFont *Font()
    {
        return font;
    }
};
class Window;
class WinMan
{
  public:
    char first[4];
    Window *root;
    char next[20];
    Window *Root()
    {
        return root;
    }
    Canvas *screen;
    Canvas *Screen()
    {
        return screen;
    }
};
extern "C" WinMan *graphicsWinMan;
struct Rect
{
    int l, t, r, b;
    void SetEnd(int v)
    {
        b = v - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        return;
    }
    int Left()
    {
        return l;
    }
    int Top()
    {
        return t;
    }
    int Right()
    {
        return r;
    }
    int Bottom()
    {
        return b;
    }
    void SetLeft(int v)
    {
        l = v - 0;
        return;
    }
    void SetTop(int v)
    {
        t = v - 0 - 0 - 0;
        return;
    }
    void SetRight(int v)
    {
        r = v;
        return;
    }
    void SetBottom(int v)
    {
        b = v - 0 - 0;
        return;
    }
    Rect()
    {
        l = t = r = b = 0;
        return;
    }
    int Width()
    {
        return scrollMagnitude(r - l) + 1;
    }
    int Height()
    {
        return scrollMagnitude(b - t) + 1;
    }
};
struct RGB
{
    unsigned char red, green, blue;
};
class Window
{
  public:
    char pre[8];
    int flags, unused;
    Rect box;
    char more24[8];
    unsigned long styleFlags;
    char more30[0x26];
    RGB textColor;
    char more[0x18];
    RGB selectedText, selectedBack;
    char tail[13];
    void SetDblClick();
    Window(char *title, int x, int y, int w, int h, Window *p, int id, unsigned long style)
    {
        flags = 0;
        OpenWindow(title, x, y, w, h, p, id, style);
        return;
    }
    void OpenWindow(char *, int, int, int, int, Window *, int, unsigned long);
    void Size(int, int, int);
    Window(int x, int y, int w, int h, Window *p, int id, unsigned long style)
    {
        flags = 0;
        OpenWindow(x, y, w, h, p, id, style);
        return;
    }
    virtual ~Window();
    virtual void meth0();
    virtual void meth1();
    virtual void meth2();
    virtual void meth3();
    virtual void meth4();
    virtual void meth5();
    virtual void meth6();
    virtual void meth7();
    virtual void meth8();
    virtual void meth9();
    virtual void meth10();
    virtual void meth11();
    virtual void meth12();
    virtual void meth13();
    virtual void meth14();
    virtual void meth15();
    virtual void meth16();
    virtual void meth17();
    virtual void meth18();
    virtual void meth19();
    virtual void meth20();
    virtual void meth21();
    virtual void meth22();
    virtual void meth23();
    virtual void meth24();
    virtual void meth25();
    virtual void meth26();
    virtual void meth27();
    virtual void meth28();
    virtual void meth29();
    virtual void meth30();
    virtual void meth31();
    virtual void meth32();
    virtual void meth33();
    virtual void meth34();
    virtual void meth35();
    virtual void meth36();
    virtual void meth37();
    virtual void meth38();
    virtual void meth39();
    virtual void meth40();
    virtual void meth41();
    virtual void meth42();
    virtual void meth43();
    virtual void meth44();
    virtual void meth45();
    virtual void Move(int, int);
    void Disable();
    void SetRestore();
    void OpenWindow(int, int, int, int, Window *, int, unsigned long);
    void SetText(char *, int);
    int Left()
    {
        return box.Left();
    }
    int Top()
    {
        return box.Top();
    }
    int Bottom()
    {
        return box.Bottom();
    }
    int Right()
    {
        return box.Right();
    }
    int Width()
    {
        return box.Width();
    }
    int Height()
    {
        return box.Height() - 0 - 0 - 0 - 0;
    }
};
class VScroll : public Window
{
    char pad[0x6d];

  public:
    VScroll(int x, int y, int w, int h, Window *p, int id, unsigned long style);
};
extern "C" int dlgUnitX;
class ListBox : public Window
{
    int count, selection, top, rows, height, items, indexSize, memory, memSize, next, position, capacity, used, bound,
        entry, step, b, c, d, e, f, g;
    VScroll *scroll;
    int last;

  public:
    ListBox(int x, int y, int w, int h, Window *p, int id, unsigned long style);
    void ResizeIndex();
    void ResizeMem();
};
class ComboBox : public Window
{
    Rect arrow, text;
    int selection, pressed;
    ListBox *list;

  public:
    ComboBox(int, int, int, int, Window *, int, unsigned long);
};
ComboBox::ComboBox(int x, int y, int w, int h, Window *p, int id, unsigned long style)
    : Window(x, y, w, h, p, id, style)
{
    selection = 0;
    pressed = 0;
    struct
    {
        int unit, listY, listX, drop, screenHeight;
    } local;
    local.unit = graphicsWinMan->Screen()->Font()->Height() + 4;
    local.drop = h - local.unit;
    text.SetLeft(x);
    text.SetRight((w - 0) + x - local.unit - 2);
    text.SetTop(y);
    text.SetEnd(graphicsWinMan->Screen()->Font()->Height() + y + 2);
    Size((w - 0) + x - 1, (y - 0) + local.unit - 1, 1);
    if (3 * local.unit > local.drop)
        local.drop = 3 * local.unit;
    local.screenHeight = graphicsWinMan->Root()->Height();
    local.listX = x;
    if (Bottom() + local.drop > local.screenHeight)
        local.listY = Top() - local.drop - 1;
    else
        local.listY = Bottom() + 1;
    list = new ListBox(local.listX, local.listY, w, local.drop, this, 0x198f,
                       (styleFlags & 512) | (style & 4) | 0x80000003);
    list->Disable();
    if (Top() > local.listY)
    {
        local.listY = Top() - list->Height();
        list->Move(local.listX, local.listY);
    }
    list->SetRestore();
    arrow.SetTop(Top());
    arrow.SetBottom(Bottom() - 1);
    arrow.SetLeft(Right() - local.unit + 1);
    arrow.SetRight(Right());
    selectedText = textColor;
    selectedBack.blue = 240;
    selectedBack.green = 240;
    selectedBack.red = 240;
    return;
}
#endif
