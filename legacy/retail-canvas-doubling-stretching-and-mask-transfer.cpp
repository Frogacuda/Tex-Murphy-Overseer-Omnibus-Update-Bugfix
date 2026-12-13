#pragma pack(1)
#if RETAIL_ROUTINE == 0x4a2730
struct BlitXY
{
    int x, y;
};
extern "C" int allowExtract;
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    void Shift(BlitXY a, int x, int y, int r, int b)
    {
        struct
        {
            BlitXY p;
            int x, y, r, b;
        } s;
        s.p = a;
        s.b = s.p.y + b;
        s.r = (r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        s.y = (y - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.y;
        s.x = (x - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        Set(s.x, s.y, s.r, s.b);
        return;
    }
    int Invalid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 1;
        return 0;
    }
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vt)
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
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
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
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct BlitPort
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual int *Skip(int *, int, int);
    virtual int *Next(int *, int, int);
    int unused, w, h, bits, pitch;
    BlitXY origin;
    Rect box;
    char pad[20];
    int pixels;
    char gap[80];
    BlitPort *source;
    int tmp[2], sx, unused1, dx, sy, unused2, dy;
    char more[32];
    int fraction, whole, pad3[2], read;
    void Source(BlitPort *);
    int *Plot(int *, int, int, int);
    void Scale(int u, int v)
    {
        sx = u;
        sy = v;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Restore(int u, int v)
    {
        int a = v, b = u;
        sx = b - 0 - 0 - 0 - 0;
        sy = a - 0 - 0 - 0 - 0;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Step(int &d, int j)
    {
        int a = j;
        a += pitch;
        d = a;
        return;
    }
    void Double(int, int, BlitPort *, Rect);
};
void BlitPort::Double(int u, int v, BlitPort *p, Rect area)
{
    int a, b;
    Rect c;
    int d, e, f;
    BlitPort *g;
    Rect h;
    struct
    {
        int j, i;
    } i;
    Rect j;
    BlitXY k;
    Rect l, m, n;
    struct
    {
        int x, y, top, doubled, out, next, step, skip, dy, src, dest;
        Rect clip;
    } o;
    h.l = h.t = h.r = h.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    Field();
    g = source;
    o.y = sy;
    o.x = sx;
    b = o.x;
    a = o.y;
    Field();
    Field();
    if (!pixels)
        return;
    if (p - 0 - 0 - 0 - 0 - 0 == this)
        return;
    u += origin.x;
    v += origin.y;
    k = p->origin;
    Field();
    j = p->box;
    Field();
    l.Shift(k, area.l, area.t, area.r, area.b);
    h = *j.Intersect(&m, l);
    Field();
    Field();
    n.Set(u, v, u + (boxMagnitude(h.r - h.l) + 1) * 2 - 1, v + (boxMagnitude(h.b - h.t) + 1) * 2 - 1);
    c = *box.Intersect(&o.clip, n);
    if (c.Valid())
    {
        Field();
        if (c.t > v)
        {
            Field();
            if ((c.t - v) & 1)
            {
                Field();
                o.top = c.t + 1;
                c.t = o.top;
                Field();
            }
        }
    }
    if (c.Valid() && h.Valid())
    {
        Source(p);
        Scale(131072, 131072);
        d = boxMagnitude(c.r - c.l) + 1;
        Field();
        Field();
        e = (boxMagnitude(c.b - c.t) + 2) / 2;
        Field();
        Field();
        i.j = *Pixel(&o.dest, c.l, c.t);
        Field();
        Field();
        i.i = *p->Pixel(&o.src, h.l, h.t);
        Field();
        if (c.t > v)
        {
            Field();
            Field();
            Field();
            i.i = *p->Pixel(&o.dy, h.l, h.t + ((c.t - v) >> 1));
        }
        Field();
        if (c.l > u)
        {
            Field();
            i.i = *p->Skip(&o.skip, i.i, (c.l - u) >> 1);
        }
        for (f = 0; e - 0 > f; f++, i.i = *p->Next(&o.step, i.i, d / 2), i.j = *Next(&o.next, i.j, d))
        {
            i.j = *Plot(&o.out, i.i, i.j, d);
            i.i = read;
            Step(o.doubled, i.j);
            i.j = o.doubled;
        }
        Source(g);
        Restore(b, a);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a2fbd
struct BlitXY
{
    int x, y;
};
extern "C" int allowExtract;
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    void Flip()
    {
        int a = t - 0 - 0;
        t = b;
        b = a;
        return;
    }
    void Shift(BlitXY &a, Rect &z)
    {
        struct
        {
            BlitXY p;
            int x, y, r, b;
        } s;
        s.p = a;
        s.b = s.p.y + (z.b - 0 - 0 - 0);
        s.r = (z.r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        s.y = (z.t - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.y;
        s.x = (z.l - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        Set(s.x, s.y, s.r, s.b);
        return;
    }
    void Place(BlitXY &a, Rect &z)
    {
        struct
        {
            BlitXY p;
            int x, y, r, b;
        } s;
        s.p = a;
        s.b = (s.p.y - 0 - 0 - 0 - 0 - 0 - 0) + (z.b);
        s.r = (z.r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + (s.p.x - 0 - 0 - 0 - 0 - 0 - 0);
        s.y = (z.t) + (s.p.y - 0 - 0 - 0 - 0 - 0 - 0);
        s.x = (z.l) + (s.p.x - 0 - 0 - 0 - 0 - 0 - 0);
        Set(s.x, s.y, s.r, s.b);
        return;
    }
    int Invalid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 1;
        return 0;
    }
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vt)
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
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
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
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct BlitPort
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual int *Skip(int *, int, int);
    virtual int *Next(int *, int, int);
    int unused, w, h, bits, pitch;
    BlitXY origin;
    Rect box;
    char pad[20];
    int pixels;
    char gap[80];
    BlitPort *source;
    int tmp[2], sx, unused1, dx, sy, unused2, dy;
    char more[32];
    int fraction, whole, phase, pad3, read;
    void Source(BlitPort *);
    int *Plot(int *, int, int, int);
    void Scale(int &u, int &v, int &a, int &b)
    {
        sx = (u << 16) / a;
        sy = (v << 16) / b;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Save(int &h, int &v)
    {
        int a = sy, b = sx;
        h = b;
        v = a;
        return;
    }
    void RestoreRef(int &u, int &v)
    {
        int a = v, b = u;
        sx = b - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
             0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        sy = a;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Stretch(Rect, BlitPort *, Rect);
};
void BlitPort::Stretch(Rect dst, BlitPort *p, Rect area)
{
    int a, b;
    Rect c;
    int d, e, f, g, h, i, j;
    BlitPort *k;
    int l;
    Rect m;
    struct
    {
        int height, sign, width, dest, src, start, sh, offset, acc;
    } n;
    if (!allowExtract)
        return;
    l = boxMagnitude(area.r - area.l) + 1;
    Field();
    n.width = boxMagnitude(dst.r - dst.l) + 1;
    Field();
    n.sh = boxMagnitude(area.b - area.t) + 1;
    Field();
    n.height = boxMagnitude(dst.b - dst.t) + 1;
    Field();
    e = 0;
    n.start = area.t;
    Field();
    n.sign = 1;
    n.acc = 0;
    m.l = m.t = m.r = m.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    Field();
    k = source;
    Save(b, a);
    Field();
    if (!pixels)
        return;
    if (this == p)
        return;
    f = n.sh / n.height;
    Field();
    Field();
    if (area.t - 0 - 0 > area.b)
    {
        area.Flip();
        f = -f;
        n.sign = -1;
    }
    {
        Rect g1;
        {
            BlitXY f1 = p->origin;
            Field();
            g1 = p->box;
            Field();
            {
                Rect e1;
                {
                    Rect d1;
                    {
                        Rect c1;
                        {
                            Rect b1;
                            {
                                struct
                                {
                                    int again, plot, next, src, dest;
                                } a1;
                                e1.Shift(f1, area);
                                m = *g1.Intersect(&d1, e1);
                                c1.Place(origin, dst);
                                c = *box.Intersect(&b1, c1);
                                d = boxMagnitude((f - 0 - 0 - 0) * n.height);
                                n.acc = f / 2;
                                if (c.Valid() && m.Valid())
                                {
                                    Source(p);
                                    Scale(n.width, n.height, l, n.sh);
                                    g = boxMagnitude(c.r - c.l) + 1;
                                    Field();
                                    h = boxMagnitude(c.b - c.t) + 1;
                                    Field();
                                    Field();
                                    Field();
                                    n.dest = *Pixel(&a1.dest, c.l, c.t);
                                    Field();
                                    Field();
                                    if (dst.t - 0 - 0 < c.t)
                                    {
                                        Field();
                                        Field();
                                        n.offset = (c.t - dst.t) * n.sh / n.height;
                                        if (n.sign > 0)
                                            e -= -(-n.offset);
                                        else
                                            e += n.offset;
                                    }
                                    i = m.l;
                                    Field();
                                    Field();
                                    Field();
                                    if (dst.l - 0 - 0 < c.l)
                                    {
                                        Field();
                                        Field();
                                        i += (c.l - dst.l) * l / n.width;
                                    }
                                    n.src = *p->Pixel(&a1.src, i, n.start - e);
                                    for (j = 0; h - 0 > j; j++, n.dest = *Next(&a1.next, n.dest, g))
                                    {
                                        phase = 0;
                                        n.dest = *Plot(&a1.plot, n.src, n.dest, g);
                                        n.acc += n.sh;
                                        n.acc -= -(-d);
                                        e -= -(-f);
                                        if (n.acc > n.height)
                                        {
                                            e -= -(-n.sign);
                                            n.acc -= -(-n.height);
                                        }
                                        n.src = *p->Pixel(&a1.again, i, n.start - e);
                                    }
                                    Source(k);
                                    RestoreRef(b, a);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a393b
struct BlitXY
{
    int x, y;
};
extern "C" int allowExtract;
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    void Flip()
    {
        int a = t - 0 - 0;
        t = b;
        b = a;
        return;
    }
    void Shift(BlitXY &a, Rect &z)
    {
        struct
        {
            BlitXY p;
            int x, y, r, b;
        } s;
        s.p = a;
        s.b = s.p.y + (z.b);
        s.r = (z.r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        s.y = (z.t) + s.p.y;
        s.x = (z.l) + s.p.x;
        Map(s.x, s.y, s.r, s.b);
        return;
    }
    void Place(BlitXY &a, Rect &z)
    {
        struct
        {
            BlitXY p;
            int x, y, r, b;
        } s;
        s.p = a;
        s.b = (s.p.y - 0 - 0 - 0 - 0 - 0 - 0) + (z.b);
        s.r = (z.r - 0 - 0 - 0 - 0) + (s.p.x - 0 - 0 - 0 - 0 - 0 - 0);
        s.y = (z.t) + (s.p.y - 0 - 0 - 0 - 0 - 0 - 0);
        s.x = (z.l) + (s.p.x - 0 - 0 - 0 - 0 - 0 - 0);
        Set(s.x, s.y, s.r, s.b);
        return;
    }
    void Map(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 > vt)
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
    int Invalid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 1;
        return 0;
    }
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                    0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 >
                vt)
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
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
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
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct BlitPort
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual int *Skip(int *, int, int);
    virtual int *Next(int *, int, int);
    int unused, w, h, bits, pitch;
    BlitXY origin;
    Rect box;
    char pad[20];
    int pixels;
    char gap[44];
    unsigned short **maskRows;
    char spacer[32];
    BlitPort *source;
    int tmp[2], sx, unused1, dx, sy, unused2, dy;
    char more[24];
    int key, unused3;
    int fraction, whole, phase, pad3, read;
    void Source(BlitPort *);
    int *Plot(int *, int, int, int);
    void Scale(int &u, int &v, int &a, int &b)
    {
        sx = (u << 16) / a;
        sy = (v << 16) / b;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Save(int &h, int &v)
    {
        int a = sy, b = sx;
        h = b;
        v = a;
        return;
    }
    void RestoreRef(int &u, int &v)
    {
        int a = v, b = u;
        sx = b - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
             0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        sy = a;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Masked(Rect, BlitPort *, Rect);
};
void BlitPort::Masked(Rect dst, BlitPort *p, Rect area)
{
    int a, b;
    Rect c;
    struct
    {
        int d, rgb;
    } d;
    int e;
    unsigned short *f;
    int g, h, i, j, k;
    BlitPort *l;
    struct
    {
        int col, width;
    } m;
    Rect n;
    struct
    {
        int height, sign, width, dest, src, start, sh, offset, acc;
    } o;
    m.width = boxMagnitude(area.r - area.l) + 1;
    Field();
    o.width = boxMagnitude(dst.r - dst.l) + 1;
    Field();
    o.sh = boxMagnitude(area.b - area.t) + 1;
    Field();
    o.height = boxMagnitude(dst.b - dst.t) + 1;
    Field();
    e = 0;
    o.start = area.t;
    Field();
    o.sign = 1;
    o.acc = 0;
    n.l = n.t = n.r = n.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    Field();
    l = source;
    Save(b, a);
    Field();
    if (!pixels)
        return;
    if (this == p)
        return;
    g = o.sh / o.height;
    Field();
    Field();
    if (area.t - 0 - 0 > area.b)
    {
        area.Flip();
        g = -g;
        o.sign = -1;
    }
    {
        Rect g1;
        {
            BlitXY f1 = p->origin;
            Field();
            g1 = p->box;
            Field();
            {
                Rect e1;
                {
                    Rect d1;
                    {
                        Rect c1;
                        {
                            Rect b1;
                            {
                                struct
                                {
                                    int again, plot4, plot3, plot2, plot, next, src, dest;
                                } a1;
                                e1.Shift(f1, area);
                                n = *g1.Intersect(&d1, e1);
                                c1.Place(origin, dst);
                                c = *box.Intersect(&b1, c1);
                                d.d = boxMagnitude((g - 0 - 0 - 0) * o.height);
                                o.acc = g / 2;
                                if (c.Valid() && n.Valid())
                                {
                                    Source(p);
                                    Scale(o.width, o.height, m.width, o.sh);
                                    h = boxMagnitude(c.r - c.l) + 1;
                                    Field();
                                    i = boxMagnitude(c.b - c.t) + 1;
                                    Field();
                                    Field();
                                    Field();
                                    o.dest = *Pixel(&a1.dest, c.l, c.t);
                                    Field();
                                    Field();
                                    if (dst.t - 0 - 0 < c.t)
                                    {
                                        Field();
                                        Field();
                                        o.offset = (c.t - dst.t) * o.sh / o.height;
                                        if (o.sign > 0)
                                            e -= -(-o.offset);
                                        else
                                            e += o.offset;
                                    }
                                    j = n.l;
                                    Field();
                                    Field();
                                    Field();
                                    if (dst.l - 0 - 0 < c.l)
                                    {
                                        Field();
                                        Field();
                                        j += (c.l - dst.l) * m.width / o.width;
                                    }
                                    o.src = *p->Pixel(&a1.src, j, o.start - e);
                                    for (k = 0; i - 0 > k; k++, o.dest = *Next(&a1.next, o.dest, h))
                                    {
                                        Field();
                                        Field();
                                        Field();
                                        Field();
                                        f = maskRows[c.t - box.t + k] + c.l - box.l;
                                        phase = 0;
                                        Field();
                                        switch (p->bits)
                                        {
                                        case 15:
                                        case 16:
                                            for (m.col = 0; h - 0 > m.col; m.col++, f++)
                                            {
                                                if ((short)key != *(short *)o.src)
                                                    *f |= 0x8000;
                                                o.dest = *Plot(&a1.plot, o.src, o.dest, 1);
                                                o.src = read;
                                            }
                                            break;
                                        case 24:
                                            for (m.col = 0; h - 0 > m.col; m.col++, f++)
                                            {
                                                d.rgb = *(int *)o.src & 0xffffff;
                                                if (key != d.rgb)
                                                    *f |= 0x8000;
                                                o.dest = *Plot(&a1.plot2, o.src, o.dest, 1);
                                                o.src = read;
                                            }
                                            break;
                                        case 32:
                                            for (m.col = 0; h - 0 > m.col; m.col++, f++)
                                            {
                                                if (key != *(int *)o.src)
                                                    *f |= 0x8000;
                                                o.dest = *Plot(&a1.plot3, o.src, o.dest, 1);
                                                o.src = read;
                                            }
                                            break;
                                        default:
                                            for (m.col = 0; h - 0 > m.col; m.col++, f++)
                                            {
                                                if ((short)key != *(short *)o.src)
                                                    *f |= 0x8000;
                                                o.dest = *Plot(&a1.plot4, o.src, o.dest, 1);
                                                o.src = read;
                                            }
                                        }
                                        o.acc += o.sh;
                                        o.acc -= -(-d.d);
                                        e -= -(-g);
                                        if (o.acc > o.height)
                                        {
                                            e -= -(-o.sign);
                                            o.acc -= -(-o.height);
                                        }
                                        o.src = *p->Pixel(&a1.again, j, o.start - e);
                                    }
                                    Source(l);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a4446
struct BlitXY
{
    int x, y;
};
extern "C" int allowExtract;
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    void Shift(BlitXY a, int x, int y, int r, int b)
    {
        struct
        {
            BlitXY p;
            int x, y, r, b;
        } s;
        s.p = a;
        s.b = s.p.y + b;
        s.r = (r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        s.y = (y - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.y;
        s.x = (x - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.p.x;
        Set(s.x, s.y, s.r, s.b);
        return;
    }
    int Invalid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 1;
        return 0;
    }
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 > vt)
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
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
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
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct BlitPort
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual int *Skip(int *, int, int);
    virtual int *Next(int *, int, int);
    int unused, w, h, bits, pitch;
    BlitXY origin;
    Rect box;
    char pad[20];
    int pixels;
    char gap[22];
    unsigned short low : 4, kind : 4, active : 1, layer : 4, high : 3;
    char gap2[20];
    short **rows, *mask;
    char more2[28];
    BlitPort *source;
    int tmp[2], sx, unused1, dx, sy, unused2, dy;
    char more[28];
    int key;
    int fraction, whole, pad3[2], read;
    void Source(BlitPort *);
    int *Plot(int *, int, int, int);
    void Scale(int u, int v)
    {
        sx = u;
        sy = v;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Restore(int u, int v)
    {
        int a = v, b = u;
        sx = b - 0 - 0 - 0 - 0;
        sy = a - 0 - 0 - 0 - 0;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    int Mode(int, int);
    void Layer(int v)
    {
        int a = layer - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        if (!active)
            a = -1;
        if (0)
        {
            layer = 0;
            active = 0;
        }
        else
        {
            active = 1;
            layer = 2;
        }
        key = v;
        Mode(kind, -1);
        return;
    }
    void ClearLayer(int v)
    {
        int a = layer - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        if (!active)
            a = -1;
        if (1)
        {
            layer = 0;
            active = 0;
        }
        else
        {
            active = 1;
            layer = 15;
        }
        key = v;
        Mode(kind, -1);
        return;
    }
    void LayerCopy(int, int, int, BlitPort *, Rect);
};
void BlitPort::LayerCopy(int u, int v, int value, BlitPort *p, Rect area)
{
    struct
    {
        int y, old;
    } a;
    int b;
    Rect c;
    struct
    {
        int len, width;
    } d;
    int e, f;
    BlitPort *g;
    Rect h;
    struct
    {
        int j, i;
    } i;
    Rect j;
    BlitXY k;
    Rect l, m, n;
    struct
    {
        int x, y, out, next, step, skip, dy, src, dest;
        Rect clip;
    } o;
    h.l = h.t = h.r = h.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    Field();
    g = source;
    o.y = sy;
    o.x = sx;
    b = o.x;
    a.y = o.y;
    Field();
    Field();
    if (!pixels)
        return;
    if (this - 0 == p)
        return;
    if (!p)
        return;
    Layer(value);
    a.old = Mode(0, -1);
    u += origin.x;
    v += origin.y;
    k = p->origin;
    Field();
    j = p->box;
    Field();
    l.Shift(k, area.l, area.t, area.r, area.b);
    h = *j.Intersect(&m, l);
    Field();
    Field();
    n.Size(u, v, u + boxMagnitude(h.r - h.l), v + boxMagnitude(h.b - h.t));
    c = *box.Intersect(&o.clip, n);
    if (c.Valid() && h.Valid())
    {
        Source(p);
        Scale(65536, 65536);
        d.len = boxMagnitude(c.r - c.l) + 1;
        Field();
        e = boxMagnitude(c.b - c.t) + 1;
        Field();
        Field();
        Field();
        i.j = *Pixel(&o.dest, c.l, c.t);
        Field();
        Field();
        Field();
        Field();
        mask = rows[c.t - box.t] + (c.l - box.l);
        Field();
        Field();
        i.i = *p->Pixel(&o.src, h.l, h.t);
        Field();
        if (c.t > v)
        {
            Field();
            Field();
            Field();
            i.i = *p->Pixel(&o.dy, h.l, (c.t - 0 - 0 - 0) + h.t - v);
        }
        Field();
        if (c.l > u)
        {
            Field();
            i.i = *p->Skip(&o.skip, i.i, c.l - u);
        }
        d.width = boxMagnitude(box.r - box.l) + 1;
        Field();
        for (f = 0; e - 0 - 0 - 0 > f; f++, i.i = *p->Next(&o.step, i.i, d.len), i.j = *Next(&o.next, i.j, d.len))
        {
            i.j = *Plot(&o.out, i.i, i.j, d.len);
            i.i = read;
            mask += d.width;
        }
        Source(g);
        Restore(b, a.y);
    }
    Mode(a.old, -1);
    ClearLayer(0);
    return;
}
#endif
