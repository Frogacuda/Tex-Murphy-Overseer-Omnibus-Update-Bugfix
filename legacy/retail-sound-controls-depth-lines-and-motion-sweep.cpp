#pragma pack(1)
#if RETAIL_ROUTINE == 0x4a8e00
inline void Field()
{
    return;
}
struct DepthBox
{
    int l, t, r, b;
    int Left()
    {
        int spare;
        return l;
    }
    int Top()
    {
        return t;
    }
};
struct DepthPixel
{
    int p;
    DepthPixel Down(int stride)
    {
        p += stride;
        return *this;
    }
    DepthPixel Up(int stride)
    {
        p -= stride;
        return *this;
    }
};
extern "C"
{
    int depthAbs(int);
    int depthSign(int);
    char depthPattern(unsigned short *);
    int DivideWide(int *, int);
}
struct DepthPort
{
    virtual void v0();
    virtual DepthPixel At(int, int);
    virtual DepthPixel Back(DepthPixel, int);
    virtual DepthPixel Next(DepthPixel, int);
    int pad[4], stride, ox, oy;
    DepthBox box;
    int gap[5];
    void *bits;
    int other, x, y, z, mode;
    unsigned short pattern;
    char extra[22];
    unsigned short **depth;
    DepthBox Bounds()
    {
        return box;
    }
    int Clip(int *, int *, int *, int *, int *, int *);
    DepthPixel Plot(DepthPixel, DepthPixel, int);
    DepthPixel Lower(DepthPixel &src)
    {
        DepthPixel a = src;
        a.p += stride;
        return a;
    }
    DepthPixel Raise(DepthPixel &src)
    {
        DepthPixel a = src;
        a.p -= stride;
        return a;
    }
    void Line(int, int, int, int);
};
void DepthPort::Line(int u, int v, int w, int erase)
{
    int a, b, c;
    DepthPixel d;
    int e, f, g;
    unsigned short *h;
    unsigned short i;
    int j, k, l, m, n;
    struct
    {
        int dy, dx, y1, sy, y0, sx, div[2];
    } o;
    i = pattern;
    if (!bits)
        return;
    j = x;
    o.y0 = y;
    b = z;
    l = u >> 16;
    o.y1 = v >> 16;
    c = w;
    x = l;
    y = o.y1;
    z = c;
    j += ox;
    o.y0 += oy;
    l += ox;
    o.y1 += oy;
    o.div[0] = -1;
    o.div[1] = 32767;
    c = DivideWide(o.div, c);
    b = DivideWide(o.div, b);
    if (!Clip(&j, &l, &o.y0, &o.y1, &b, &c))
        return;
    o.dx = l - j;
    e = depthAbs(o.dx);
    o.sx = depthSign(o.dx);
    o.dy = o.y1 - o.y0;
    f = depthAbs(o.dy);
    o.sy = depthSign(o.dy);
    k = j;
    m = o.y0;
    n = b;
    if (f < e)
    {
        if (e)
            a = (c - b) / e;
        e <<= 1;
        f <<= 1;
        d = At(k, m);
        g = f - (e >> 1);
        for (;;)
        {
            h = depth[m - Bounds().Top()] + k - Bounds().Left();
            n += a;
            if (depthPattern(&i))
            {
                if (erase)
                {
                    *h = *h & 32767;
                    d = Next(d, 1);
                }
                else if (*h <= (n >> 15))
                {
                    *h = *h | 32768;
                    d = Plot(d, d, 1);
                }
                else
                    d = Next(d, 1);
            }
            else
                d = Next(d, 1);
            if (k - 0 == l)
                break;
            if (g >= 0)
            {
                if (o.sy > 0)
                    d = Lower(d);
                else
                    d = Raise(d);
                m += o.sy;
                g -= e;
            }
            if (o.sx < 0)
                d = Back(d, 2);
            k += o.sx;
            g += f;
        }
    }
    else
    {
        if (f)
            a = (c - b) / f;
        e <<= 1;
        f <<= 1;
        d = At(k, m);
        g = e - (f >> 1);
        for (;;)
        {
            h = depth[m - Bounds().Top()] + k - Bounds().Left();
            n += a;
            if (depthPattern(&i))
            {
                if (erase)
                {
                    *h = *h & 32767;
                    d = Next(d, 1);
                }
                else if (*h <= (n >> 15))
                {
                    *h = *h | 32768;
                    d = Plot(d, d, 1);
                }
                else
                    d = Next(d, 1);
            }
            else
                d = Next(d, 1);
            if (m - 0 - 0 == o.y1)
                break;
            if (g >= 0)
            {
                if (o.sx < 0)
                    d = Back(d, 2);
                k += o.sx;
                g -= f;
            }
            else
                d = Back(d, 1);
            if (o.sy > 0)
                d = Lower(d);
            else
                d = Raise(d);
            m += o.sy;
            g += e;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x493837
inline void Field()
{
    return;
}
struct SoundSlider
{
    char data[241];
    SoundSlider(int, int, int, int, void *, int, int);
    void Range(int, int, int);
    void Value(int);
    void Skin(int, int, int, int, int, int, int, int);
};
struct SoundCombo
{
    int pad[11], flags, rest[45];
    SoundCombo(int, int, int, int, void *, int, int);
    void Flags(int v)
    {
        flags = v;
        return;
    }
    void Add(char *, int);
    void Select(int);
};
struct SoundCheck
{
    void Check(int);
};
struct SoundScreen
{
    int pad[2], w, h;
};
struct SoundManager
{
    int pad[7];
    SoundScreen *screen;
};
struct SoundSettings
{
    char pad[29];
    int music, enabled, gap[2], effects;
    char extra[80];
    int speech, voice;
    char name[120];
    int master, on;
};
extern "C"
{
    extern SoundManager *soundManager;
    extern SoundSettings *soundPrefs;
    char *soundName(int);
    char *strcpy(char *, const char *);
    int strcmp(const char *, const char *);
    int boxMagnitude(int);
}
struct SoundMenu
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
    virtual void v45();
    virtual void v46();
    virtual void Move(int, int);
    int pad[4], l, t, r, b;
    char gap[241];
    int back, parts[12];
    SoundSlider *master, *music, *unused, *speech;
    SoundCombo *combo;
    SoundSlider *effects;
    SoundCheck *Get(int);
    void Init(SoundCombo *);
    void Setup();
};
void SoundMenu::Setup()
{
    SoundCheck *a;
    char b[80];
    int c;
    master = new SoundSlider(62, 183, 18, 194, this, 2600, 0);
    master->Range(0, 109, 10);
    Field();
    master->Value(100 - soundPrefs->master);
    master->Skin(parts[0], 2, parts[1], -13, parts[2], 2, back, 0);
    a = Get(2301);
    Field();
    a->Check(soundPrefs->on);
    music = new SoundSlider(193, 183, 18, 194, this, 2601, 0);
    music->Range(0, 109, 10);
    Field();
    music->Value(100 - soundPrefs->music);
    music->Skin(parts[3], 2, parts[4], -13, parts[5], 2, back, 0);
    a = Get(2303);
    Field();
    a->Check(soundPrefs->enabled);
    effects = new SoundSlider(286, 183, 18, 194, this, 2603, 0);
    effects->Range(0, 109, 10);
    Field();
    effects->Value(100 - soundPrefs->effects);
    effects->Skin(parts[6], 2, parts[7], -13, parts[8], 2, back, 0);
    speech = new SoundSlider(570, 183, 18, 194, this, 2602, 0);
    speech->Range(0, 109, 10);
    Field();
    speech->Value(100 - soundPrefs->speech);
    speech->Skin(parts[9], 2, parts[10], -13, parts[11], 2, back, 0);
    a = Get(2304);
    Field();
    a->Check(soundPrefs->voice);
    combo = new SoundCombo(394, 192, 150, 186, this, 2502, 0);
    Init(combo);
    Field();
    int d = combo->flags | 1;
    combo->Flags(d);
    strcpy(b, soundName(0));
    for (c = 1; c < 10 && b[0]; c++)
    {
        combo->Add(b, 0);
        Field();
        if (!strcmp(soundPrefs->name, b))
            combo->Select(c - 1);
        strcpy(b, soundName(c));
    }
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Move((soundManager->screen->w - (boxMagnitude(r - l) + 1)) / 2,
         (soundManager->screen->h - (boxMagnitude(this->b - t) + 1)) / 2);
}
#endif

#if RETAIL_ROUTINE == 0x50693f
inline void Field()
{
    return;
}
extern "C"
{
    double sqrt(double);
    extern float sweepMin, sweepMax, sweepZero, sweepEps;
}
struct SweepBase
{
    float x, y, z;
};
struct SweepVec : SweepBase
{
    SweepVec()
    {
    }
    SweepVec(float u, float v, float w)
    {
        x = u;
        y = v;
        z = w;
        return;
    }
    SweepVec Delta(int m, SweepVec &r);
    SweepVec Scale(float f)
    {
        return SweepVec(x * f, y * f, z * f);
    }
};
struct SweepEdge
{
    int a, b;
};
struct SweepCell
{
    int active, pad[2];
};
struct SweepTest
{
    int pad, count;
    SweepVec *src, *dst;
    SweepVec hit;
    int gap[2], size;
    SweepCell *cells;
    int index;
    int Prepare(SweepCell *);
    SweepEdge *Next(SweepEdge *, float);
    float Point(float, SweepVec *);
    float Wall(float, SweepEdge *);
    SweepVec Delta(int m, SweepVec &r)
    {
        return SweepVec(src[m].x - r.x, src[m].y - r.y, src[m].z - r.z);
    }
    SweepVec Move(SweepVec, SweepVec, SweepVec *);
};
SweepVec SweepTest::Move(SweepVec start, SweepVec dir, SweepVec *out)
{
    SweepBase a;
    float b;
    SweepBase c;
    int d, e;
    SweepEdge *f;
    int g;
    float h;
    SweepBase i, j, k;
    float l;
    int m, n;
    float o;
    k = *(SweepBase *)&dir;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    o = (float)sqrt(k.y * k.y + k.z * k.z + k.x * k.x);
    Field();
    if (((float *)&o)[0] >= sweepEps)
    {
        k.x /= o;
        k.y /= o;
        k.z /= o;
        Field();
    }
    else
        return SweepVec(0, 0, 0);
    j.x = k.z;
    j.z = -k.x;
    for (m = 0; count > m; m++)
    {
        i = Delta(m, start);
        dst[m].x = ((float *)&i.x)[0] * j.x + ((float *)&i.z)[0] * j.z;
        dst[m].z = ((float *)&i.x)[0] * k.x + ((float *)&i.z)[0] * k.z;
    }
    l = o;
    hit.x = 0;
    hit.y = 0;
    hit.z = 0;
    Field();
    out->x = 0;
    out->y = 0;
    out->z = 0;
    Field();
    h = ((float *)&o)[0] + sweepMax;
    for (index = 0; size > index; index++)
    {
        if (cells[index].active)
        {
            if (cells[index].active == -1)
            {
                if (!Prepare(&cells[index]))
                    continue;
                cells[index].active = 1;
            }
            f = 0;
            while (f = Next(f, l))
            {
                a = dst[f->a];
                c = dst[f->b];
                if (c.x < a.x)
                {
                    i = a;
                    a = c;
                    c = i;
                }
                e = 0;
                d = 0;
                if (a.x >= sweepZero)
                    g = 1;
                else
                    g = 0;
                if (c.x >= sweepZero)
                    n = 1;
                else
                    n = 0;
                if (a.x >= sweepMin && a.x <= sweepMax && a.z <= h && a.z >= sweepZero)
                    e = 1;
                if (c.x >= sweepMin && c.x <= sweepMax && c.z <= h && c.z >= sweepZero)
                    d = 1;
                if (e && d)
                {
                    if (c.z >= a.z)
                        d = 0;
                    else
                        e = 0;
                }
                if (e)
                {
                    if (g == n - 0)
                    {
                        b = Point(o, (SweepVec *)&a);
                        if ((c.z - a.z) * (b - a.z) + (-(c.x - a.x) * a.x) > sweepZero)
                            b = Wall(o, f);
                    }
                    else if (-(c.x - a.x) * a.x - (c.z - a.z) * a.z > sweepZero)
                        b = Wall(o, f);
                    else
                        b = Point(o, (SweepVec *)&a);
                }
                else if (d)
                {
                    if (g == n - 0)
                    {
                        b = Point(o, (SweepVec *)&c);
                        if ((a.z - c.z) * (b - c.z) + (-(a.x - c.x) * c.x) > sweepZero)
                            b = Wall(o, f);
                    }
                    else if (-(a.x - c.x) * c.x - (a.z - c.z) * c.z > sweepZero)
                        b = Wall(o, f);
                    else
                        b = Point(o, (SweepVec *)&c);
                }
                else
                    b = Wall(o, f);
                if (((float *)&b)[0] < l)
                {
                    l = b;
                    out->x = hit.x * j.x - hit.z * j.z;
                    out->z = -hit.x * k.x + hit.z * k.z;
                }
            }
        }
    }
    return ((SweepVec *)&k)->Scale(l);
}
#endif
