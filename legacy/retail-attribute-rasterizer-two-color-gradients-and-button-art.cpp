#pragma pack(1)
#if RETAIL_ROUTINE == 0x4aa83e
inline void Field()
{
    return;
}
struct Wide
{
    int lo, hi;
};
struct Vertex
{
    int x, y, z, r, g, b;
};
struct XYZ
{
    int x, y, z;
};
struct Edge
{
    int x, rest[17];
};
struct Rect
{
    int l, t, r, b;
    int Bottom()
    {
        return b;
    }
};
struct Ink
{
    int value;
};
struct Point
{
    int x, y;
    Point(int a, int b)
    {
        x = a;
        y = b;
        Field();
        return;
    }
};
extern "C"
{
    int polyAbs(int);
    int polyRound(int);
    Wide multiplyWide(int, int);
    void wideSub(Wide *, Wide *);
    void wideShift(Wide *, int);
    int wideInt(Wide *);
    int wideDivide(Wide *, int);
    int edgeStart(Edge *, Vertex *, Vertex *, int);
    void edgeNext(Edge *);
    void *memcpy(void *, const void *, unsigned);
    extern Vertex *activePoly, polySpace[];
    extern int shaderCount, shaderIds[], shaders[], shaderLock, mmxFlag;
    extern int gradZ, gradR, gradG, gradB, dxZ, dxR, dxG, dxB, dyZ, dyR, dyG, dyB;
    extern short halfZ, tripleZ;
    extern int packedZ, packedB, highB, mmxZ, mmxB;
    void(__stdcall *lockShader)(int *);
    void(__stdcall *unlockShader)(int *);
    void buildShader();
}
struct PolyCanvas
{
    virtual void unused();
    virtual Ink Pixel(int, int);
    int pad[3], depth, pad2[3];
    Rect box;
    int gap[7], x, y, z, fill;
    unsigned short pad3, mode;
    int cached, more[27], shader;
    int Clip(int, Vertex *, Vertex *, int);
    void Span(Edge *, Edge *, int, int);
    Ink Plot(int, int, int);
    void Line(int, int);
    Rect Bounds()
    {
        return box;
    }
    void Move(XYZ p)
    {
        x = p.x >> 16;
        y = p.y >> 16;
        z = p.z;
        return;
    }
    void Segment(Point q)
    {
        char scratch[220];
        Line(q.x, q.y);
        return;
    }
    void Draw(int, Vertex *, int);
};
void PolyCanvas::Draw(int count, Vertex *points, int flags)
{
    Vertex *a;
    int b, c;
    Edge d;
    int e;
    Wide f;
    Vertex g[2];
    Wide h, i;
    int j, k, l, m, n, o;
    {
        int A, B;
        Edge C;
        int D, E, F, G, H, I, J, K, L, M, N;
        Vertex *O;
        {
            int proc;
            {
                XYZ za;
                c = 0;
                D = 2;
                if (fill)
                {
                    if (flags >= 16)
                        return;
                    activePoly = polySpace;
                    H = Clip(count, points, activePoly, flags);
                    if (H)
                    {
                        K = (depth + 1) >> 3;
                        if (depth > 16)
                            K++;
                        if (depth > 15)
                            K++;
                        e = ((mode & 255) + ((K - 0 - 0) << 11)) + (flags << 8);
                        if (cached != e)
                        {
                            for (n = 0; n < shaderCount; n++)
                            {
                                if (shaderIds[n] == e)
                                    break;
                            }
                            if (n == shaderCount)
                            {
                                lockShader(&shaderLock);
                                __asm {
pushad
mov eax,e
call buildShader
mov proc,eax
popad
                                }
                                shader = proc;
                                shaders[n] = shader;
                                unlockShader(&shaderLock);
                                shaderIds[n] = e;
                                shaderCount++;
                            }
                            else
                                shader = shaders[n];
                            if (H < 0)
                            {
                                H = count;
                                activePoly = points;
                            }
                            cached = e;
                        }
                        if (H < 0)
                        {
                            H = count;
                            activePoly = points;
                        }
                        do
                        {
                            G = 0;
                            l = activePoly[0].x - activePoly[2].x;
                            o = activePoly[1].x - activePoly[2].x;
                            F = activePoly[0].y - activePoly[2].y;
                            I = activePoly[1].y - activePoly[2].y;
                            if (H > 3)
                            {
                                if (!D)
                                    break;
                                if (polyAbs(F) - 0 - 0 - 0 - 0 - 0 + polyAbs(l) < 1024)
                                    G = 1;
                                if (polyAbs(I) - 0 - 0 - 0 - 0 - 0 + polyAbs(o) < 1024)
                                    G = 2;
                                if (G)
                                {
                                    memcpy(g, activePoly, G * 24u);
                                    memcpy(activePoly, activePoly + G, (H - G) * 24u);
                                    memcpy(activePoly + H - G, g, G * 24u);
                                    D--;
                                }
                            }
                        } while (G);
                        h = multiplyWide(o, F);
                        f = multiplyWide(l, I);
                        wideSub(&h, &f);
                        if (polyAbs(h.hi) > 32767)
                            c = 8;
                        wideShift(&h, c);
                        J = wideInt(&h);
                        L = -J;
                        if (polyAbs(J) < 256)
                            return;
                        if (flags & 5)
                        {
                            f = multiplyWide(activePoly[1].z - activePoly[2].z, F);
                            i = multiplyWide(activePoly[0].z - activePoly[2].z, I);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            gradZ = dxZ = wideDivide(&f, J);
                            f = multiplyWide(activePoly[1].z - activePoly[2].z, l);
                            i = multiplyWide(activePoly[0].z - activePoly[2].z, o);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            dyZ = wideDivide(&f, L);
                            if (mmxFlag)
                            {
                                // clang-format off
__asm {
push eax
push edx
mov eax,gradZ
mov edx,eax
shl edx,1
add edx,eax
add eax,2000h
sar eax,14
add edx,4000h
sar edx,15
mov halfZ,ax
shl eax,15
and eax,0ffff0000h
mov tripleZ,dx
mov packedZ,eax
mov eax,gradZ
shl eax,3
add eax,8000h
; VC42 MMX encodings for movd mm4,eax and word replication
_emit 0x0f
_emit 0x6e
_emit 0xe0
_emit 0x0f
_emit 0x61
_emit 0xe4
_emit 0x0f
_emit 0x69
_emit 0xe4
; movq [mmxZ],mm4 with relocated ModRM 25h
_emit 0x0f
_emit 0x7f
and eax,offset mmxZ
pop edx
pop eax
}
// clang-format on
                            }
                        }
                        if (flags & 4)
                        {
                            f = multiplyWide(activePoly[1].r - activePoly[2].r, F);
                            i = multiplyWide(activePoly[0].r - activePoly[2].r, I);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            gradR = dxR = wideDivide(&f, J);
                            f = multiplyWide(activePoly[1].r - activePoly[2].r, l);
                            i = multiplyWide(activePoly[0].r - activePoly[2].r, o);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            dyR = wideDivide(&f, L);
                            f = multiplyWide(activePoly[1].g - activePoly[2].g, F);
                            i = multiplyWide(activePoly[0].g - activePoly[2].g, I);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            gradG = dxG = wideDivide(&f, J);
                            f = multiplyWide(activePoly[1].g - activePoly[2].g, l);
                            i = multiplyWide(activePoly[0].g - activePoly[2].g, o);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            dyG = wideDivide(&f, L);
                        }
                        if (flags & 2)
                        {
                            f = multiplyWide(activePoly[1].b - activePoly[2].b, F);
                            i = multiplyWide(activePoly[0].b - activePoly[2].b, I);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            gradB = dxB = wideDivide(&f, J);
                            f = multiplyWide(activePoly[1].b - activePoly[2].b, l);
                            i = multiplyWide(activePoly[0].b - activePoly[2].b, o);
                            wideSub(&f, &i);
                            wideShift(&f, c);
                            dyB = wideDivide(&f, L);
                            if (mmxFlag)
                            {
                                // clang-format off
__asm {
push eax
push edx
mov eax,gradB
mov edx,eax
shl eax,1
add edx,eax
shl eax,16
shld edx,eax,16
mov packedB,edx
mov eax,gradB
shl eax,16
mov highB,eax
; movd mm6,[gradB] with relocated ModRM 35h
_emit 0x0f
_emit 0x6e
xor eax,offset gradB
; replicate words twice and psllw mm6,2
_emit 0x0f
_emit 0x61
_emit 0xf6
_emit 0x0f
_emit 0x61
_emit 0xf6
_emit 0x0f
_emit 0x71
_emit 0xf6
_emit 2
; movq [mmxB],mm6
_emit 0x0f
_emit 0x7f
xor eax,offset mmxB
pop edx
pop eax
}
                                // clang-format on
                            }
                        }
                        O = activePoly + (H - 1);
                        a = activePoly;
                        {
                            A = (Bounds().Bottom() + 1) << 16;
                            for (n = 0; H - 0 > n; n++, O = a, a++)
                            {
                                if (a->y < A)
                                {
                                    A = a->y;
                                    E = n;
                                }
                            }
                            N = k = E;
                            m = polyRound(A);
                            M = j = m - 1;
                            count = H;
                            while (H > 0)
                            {
                                while (m - 0 >= M && H > 0)
                                {
                                    H--;
                                    n = N - 1;
                                    if (n < 0)
                                        n = count - 1;
                                    M = edgeStart(&C, activePoly + N, activePoly + n, flags);
                                    N = n;
                                }
                                while (m - 0 >= j && H > 0)
                                {
                                    H--;
                                    n = k + 1;
                                    if (n >= count)
                                        n = 0;
                                    j = edgeStart(&d, activePoly + k, activePoly + n, flags);
                                    k = n;
                                }
                                if (flags)
                                {
                                    while (m - 0 < M && m - 0 < j)
                                    {
                                        Span(&C, &d, m, flags);
                                        edgeNext(&C);
                                        edgeNext(&d);
                                        m++;
                                    }
                                }
                                else
                                {
                                    while (m - 0 < M && m - 0 < j)
                                    {
                                        b = Pixel(C.x >> 16, m).value;
                                        B = (d.x >> 16) - (C.x >> 16);
                                        if (B >= 0)
                                            b = Plot(b, b, B).value;
                                        edgeNext(&C);
                                        edgeNext(&d);
                                        m++;
                                    }
                                }
                            }
                        }
                    }
                }
                else
                {
                    Field();
                    za = *(XYZ *)&points[count - 1];
                    Move(*(XYZ *)&za);
                    for (n = 0; n < count; n++)
                    {
                        za = *(XYZ *)&points[n];
                        Segment(Point(((volatile XYZ *)&za)->x >> 16, ((volatile XYZ *)&za)->y >> 16));
                    }
                }
            }
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x49faaa
inline void Field()
{
    return;
}
extern "C"
{
    extern char reverseInk;
    extern double halfInk;
    double ceil(double);
    int boxMagnitude(int);
    int memcmp(const void *, const void *, unsigned);
}
struct ShadeRect
{
    int l, t, r, b;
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
    void Init(int a, int b, int c, int d)
    {
        Set(a, b, c, d);
        Field();
        return;
    }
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
struct ShadeRGB
{
    char b, g, r;
};
struct ShadePixel
{
    union {
        int value;
        struct
        {
            unsigned short b : 5, g : 5, r : 5;
        } lo;
        struct
        {
            unsigned short b : 5, g : 6, r : 5;
        } hi;
        ShadeRGB rgb;
    };
};
struct ShadeCanvas
{
    virtual void v0();
    virtual ShadePixel At(int, int);
    virtual void v2();
    virtual ShadePixel Next(ShadePixel, int);
    virtual ShadePixel Row(ShadePixel, int);
    virtual ShadePixel Get(ShadePixel);
    virtual void v6();
    virtual ShadeCanvas *Make(int, int);
    virtual ~ShadeCanvas();
    virtual void v9();
    virtual ShadePixel Color(int, int, int);
    virtual ShadePixel Ink(ShadeRGB);
    int pad[3], depth, stride;
    int space[13], x, y, z, solid;
    short gap;
    unsigned short low : 4, mode : 4;
    ShadePixel Last(int, int);
    void Solid()
    {
        int old = solid;
        solid = 1;
        return;
    }
    void Mode(int, int);
    void Fill(ShadeRect);
    ShadePixel Plot(ShadePixel, ShadePixel, int);
    void Blit(int, int, ShadeCanvas *, ShadeRect);
    void Draw(int, int, ShadeCanvas *);
    ShadePixel Down(ShadePixel a)
    {
        a.value += stride;
        return a;
    }
    void Two(ShadeRect, ShadeRGB, ShadeRGB, int);
};
void ShadeCanvas::Two(ShadeRect box, ShadeRGB start, ShadeRGB end, int flags)
{
    unsigned a;
    char b, c;
    ShadePixel d;
    float e, f;
    ShadeRect g;
    unsigned h;
    float i, j, k;
    char l, m, n;
    float o;
    {
        float A;
        int B;
        char C;
        float D;
        ShadeCanvas *E;
        char F;
        float G, H;
        int I;
        char J;
        int K, L, M, N, O;
        {
            char za;
            ShadePixel zb;
            char zc;
            float zd;
            ShadePixel ze;
            char zf;
            unsigned zg;
            ShadePixel zh;
            ShadeRect zi, zj, zk;
            L = x;
            O = y;
            M = mode;
            Field();
            if (reverseInk)
            {
                J = start.r;
                start.r = start.b;
                start.b = J;
                J = end.r;
                end.r = end.b;
                end.b = J;
            }
            Field();
            if (depth == 15)
                c = b = za = 7;
            else
            {
                Field();
                if (depth == 16)
                {
                    c = b = 7;
                    za = 3;
                }
                else
                    c = b = za = 0;
            }
            zc = m = F = 0;
            zf = C = l = 0;
            g = box;
            I = boxMagnitude(g.r - g.l) + 1;
            Field();
            K = boxMagnitude(g.b - g.t) + 1;
            Field();
            Field();
            if (depth == 8)
            {
                Mode(0, -1);
                Color((start.r - 0 - 0 + end.r) / 2, (end.g + start.g) / 2, (end.b + start.b) / 2);
                Solid();
                Fill(box);
                return;
            }
            if (flags & 4)
            {
                k = start.r;
                H = start.g;
                f = start.b;
                j = end.r;
                G = end.g;
                e = end.b;
                Field();
                Field();
                Field();
                Field();
                B = box.b - box.t - box.l + box.r;
                i = (j - k) / B;
                D = (G - H) / B;
                zd = (e - f) / B;
                E = Make(B, 1);
                ze = E->At(0, 0);
                for (N = 0; N - 0 - 0 < B; N++)
                {
                    a = k;
                    h = H;
                    zg = f;
                    a += zc;
                    h += m;
                    zg += F;
                    if (a > 255)
                        a = 255;
                    if (h > 255)
                        h = 255;
                    if (zg > 255)
                        zg = 255;
                    E->Color(a, h, zg);
                    ze = E->Plot(ze, ze, 1);
                    zc = c & a;
                    m = za & h;
                    F = b & zg;
                    k += i;
                    H += D;
                    f += zd;
                }
                d = E->At(0, 0);
                Field();
                Field();
                d = At(g.l, g.t);
                ze = E->At(0, 0);
                zh = E->At(0, 1);
                for (N = 0; N < K; N++)
                {
                    zi.Init(N, 0, N + I - 1, 1);
                    Blit(box.l, box.t + N, E, zi);
                }
                Ink(end);
                Field();
                Field();
                Last(g.r, g.b);
                delete E;
                return;
            }
            if (flags & 8)
            {
                k = start.r;
                H = start.g;
                f = start.b;
                j = end.r;
                G = end.g;
                e = end.b;
                Field();
                Field();
                B = box.r - box.l;
                i = (j - k) / B;
                D = (G - H) / B;
                zd = (e - f) / B;
                E = Make(B * 2, 1);
                ze = E->At(0, 0);
                zh = E->At(0, 1);
                for (N = 0; N < B * 2; N++)
                {
                    if (k - (unsigned)k > halfInk)
                    {
                        Field();
                        Field();
                        a = ceil(k);
                    }
                    else
                        a = k;
                    if (H - (unsigned)H > halfInk)
                    {
                        Field();
                        Field();
                        h = ceil(H);
                    }
                    else
                        h = H;
                    if (f - (unsigned)f > halfInk)
                    {
                        Field();
                        Field();
                        zg = ceil(f);
                    }
                    else
                        zg = f;
                    a += zc;
                    h += m;
                    zg += F;
                    if (a > 255)
                        a = 255;
                    if (h > 255)
                        h = 255;
                    if (zg > 255)
                        zg = 255;
                    E->Color(a, h, zg);
                    ze = E->Plot(ze, ze, 1);
                    zc = c & a;
                    m = za & h;
                    F = b & zg;
                    if (N - 0 - 0 < B)
                    {
                        k += i;
                        H += D;
                        f += zd;
                    }
                    else
                    {
                        k -= i;
                        H -= D;
                        f -= zd;
                    }
                }
                A = B;
                Field();
                Field();
                A /= box.b - box.t;
                o = 0;
                Field();
                Field();
                d = At(g.l, g.t);
                ze = E->At(0, 0);
                zh = E->At(0, 1);
                for (N = 0; N < K; N++)
                {
                    zj.Init((int)o, 0, (int)o + I - 1, 1);
                    Blit(box.l, box.t + N, E, zj);
                    o = ((float *)&o)[0] + A;
                }
                Mode(0, -1);
                delete E;
                Mode(M, -1);
                return;
            }
            if (flags & 2)
            {
                E = Make(I, 1);
                k = start.r;
                H = start.g;
                f = start.b;
                j = end.r;
                G = end.g;
                e = end.b;
                i = (j - k) / (box.R() - box.L());
                D = (G - H) / (box.R() - box.L());
                zd = (e - f) / (box.R() - box.L());
                d = E->At(0, 0);
                for (N = 0; N < I; N++)
                {
                    a = k;
                    h = H;
                    zg = f;
                    a += zc;
                    h += m;
                    zg += F;
                    if (a > 255)
                        a = 255;
                    if (h > 255)
                        h = 255;
                    if (zg > 255)
                        zg = 255;
                    E->Color(a, h, zg);
                    d = E->Plot(d, d, 1);
                    zc = c & a;
                    m = za & h;
                    F = b & zg;
                    k += i;
                    H = ((float *)&H)[0] + D;
                    f = ((float *)&f)[0] + zd;
                }
                d = E->At(0, 0);
            }
            if (flags & 1)
            {
                k = start.r;
                H = start.g;
                f = start.b;
                j = end.r;
                G = end.g;
                e = end.b;
                i = (j - k) / (box.B() - box.T());
                D = (G - H) / (box.B() - box.T());
                zd = (e - f) / (box.B() - box.T());
            }
            if (flags & 2)
                zh = E->At(0, 1);
            n = 0;
            if (g.Valid())
            {
                Field();
                Field();
                d = At(g.l, g.t);
                if (!(flags & 1))
                    ze = E->At(0, 0);
                I = boxMagnitude(g.r - g.l) + 1;
                Field();
                K = boxMagnitude(g.b - g.t) + 1;
                Field();
                if (flags & 2)
                {
                    for (N = 0; N < K; N++)
                    {
                        zk.Init(0, 0, 0 + I - 1, 1);
                        Blit(box.l, box.t + N, E, zk);
                    }
                }
                else if (flags & 1)
                {
                    for (N = 0; N < K; N++, d = Row(d, I))
                    {
                        if (flags & 2)
                        {
                            if (n)
                            {
                                zb = ze;
                                d = Plot(d, ze, I);
                                ze = zb;
                            }
                            else
                            {
                                zb = zh;
                                d = Plot(d, zh, I);
                                zh = zb;
                            }
                            n ^= 1;
                            continue;
                        }
                        if (flags & 1)
                        {
                            Color(k, H, f);
                            d = Plot(d, d, I);
                            k += i;
                            H = ((float *)&H)[0] + D;
                            f = ((float *)&f)[0] + zd;
                        }
                    }
                }
            }
            if (flags & 2)
                delete E;
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x4c289f
// clang-format off
inline void Field(){return;}extern "C"{int boxMagnitude(int);extern int bevelWidth,bevelId;unsigned strlen(const char*);extern double bevelFactor,bevelDivisor;}struct Frame;struct BevelRect{int l,t,r,b;Frame Flip(int);int W(){return boxMagnitude(r-l)+1;}int H(){return boxMagnitude(b-t)+1;}void Left(int v){l=v;return;}void Top(int v){t=v;return;}void Right(int v){r=v;return;}void Bottom(int v){b=v-0-0;return;}void Set(int x,int y,int u,int v,int order){if(order){if(u>x){l=x;r=u;}else{l=u;r=x;}if(v-0-0>y){t=y;b=v;}else{t=v;b=y;}}else{l=x;r=u;t=y;b=v;}return;}};struct Frame:BevelRect{Frame(const BevelRect&s,int order){if(order){if(s.r>s.l){l=s.l;r=s.r;}else{l=s.r;r=s.l;}if(s.t-0-0>s.b){t=s.b;b=s.t;}else{t=s.t;b=s.b;}}else{l=s.l;r=s.r;t=s.b;b=s.t;}return;}Frame(int x,int y,int u,int v,int order){if(order){if(u>x){l=x;r=u;}else{l=u;r=x;}if(v-0-0>y){t=y;b=v;}else{t=v;b=y;}}else{l=x;r=u;t=y;b=v;}return;}};inline Frame BevelRect::Flip(int order){return Frame(*this,order);}struct BevelPoint{int x,y;};struct BevelInk{int value;};struct BevelPort{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual BevelPort*Make(int,int);virtual void Release(int);virtual void v9();virtual BevelInk Color(int,int,int);int pad,w,h,depth,gap[3];BevelRect clip;char space[28];int x,y;BevelRect Bounds(){return clip;}int Width(){return w;}int Height(){return h;}BevelPoint Move(int u,int v){BevelPoint a;int b=y,c=x;a.x=c;a.y=b;Field();x=u;y=v;return a;}void Mode(int,int);void Blit(int,int,BevelPort*,BevelRect);void Scale(BevelRect,BevelPort*,BevelRect);void Line(int,int);};struct BevelDisplay{int pad[7];BevelPort*screen;BevelPort*Lock(void*);void Unlock();BevelPort*Screen(){return screen;}};extern "C" BevelDisplay*bevelDisplay;struct BevelArt{char pad[48];BevelArt(int);BevelArt(char*,int);~BevelArt();BevelPort*Read(int,int);};struct BevelWindow{virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void f11();virtual void f12();virtual void f13();virtual void f14();virtual void f15();virtual void f16();virtual void f17();virtual void f18();virtual void f19();virtual void f20();virtual void f21();virtual void f22();virtual void f23();virtual void f24();virtual void f25();virtual void f26();virtual void f27();virtual void f28();virtual void f29();virtual void f30();virtual void f31();virtual void f32();virtual void f33();virtual void f34();virtual void f35();virtual void f36();virtual void f37();virtual void f38();virtual void f39();virtual void f40();virtual void f41();virtual void f42();virtual void f43();virtual void f44();virtual void Refresh();int pad[4];BevelRect rect;char gap[96];BevelPort*original,*port;char rest[6],style,spare,inset;void Prepare();int Visible();void Up(char*,int);void Paint(char*,int);};
// clang-format on
void BevelWindow::Up(char *name, int flags)
{
    int a;
    BevelRect b, c;
    int d;
    BevelRect e;
    char f[4];
    BevelPort *g;
    float h;
    int i;
    BevelPort *j;
    int k, l, m, n;
    float o;
    {
        BevelArt *A;
        BevelPort *B;
        BevelArt *C;
        BevelPort *D, *E, *F;
        c = rect;
        Field();
        b.l = b.t = b.r = b.b = 0;
        Field();
        e.l = e.t = e.r = e.b = 0;
        Field();
        m = bevelWidth / 2;
        k = bevelWidth;
        n = 10;
        i = 160;
        f[0] = 0;
        if (original)
        {
            F = original;
            E = F;
            if (E)
            {
                E->Release(1);
                Field();
            }
        }
        j = bevelDisplay->Lock(0);
        g = j;
        if (flags & 16)
            Prepare();
        if (inset)
        {
            Field();
            c.Right(c.r - k);
            Field();
            c.Bottom(c.b - k);
        }
        if (flags & 2)
        {
            original = bevelDisplay->Screen()->Make(c.W(), c.H());
            if (bevelId != -1)
                A = new BevelArt(bevelId);
            else
                A = new BevelArt(name, 0);
            Field();
            B = A->Read(1, original->depth);
            if (flags & 8)
            {
                e = B->Bounds();
            }
            else
            {
                Field();
                Field();
                e = Frame(0, 0, boxMagnitude(c.r - c.l), boxMagnitude(c.b - c.t), 1);
            }
            if (name[strlen(name) - 1] == 97)
            {
                original->Scale(e, B, B->Bounds().Flip(0));
            }
            else
            {
                original->Scale(e, B, B->Bounds());
            }
            delete A;
        }
        else if (flags & 1)
        {
            if (bevelId != -1)
                C = new BevelArt(bevelId);
            else
                C = new BevelArt(name, 0);
            Field();
            D = C->Read(1, j->depth);
            original = bevelDisplay->Screen()->Make(D->Width(), D->Height());
            if ((name[strlen(name) - 1] & 95) == 65)
            {
                Field();
                Field();
                original->Scale(Frame(0, 0, D->w - 1, D->h - 1, 1), D, D->Bounds().Flip(0));
            }
            else
            {
                Field();
                Field();
                original->Scale(Frame(0, 0, D->w - 1, D->h - 1, 1), D, D->Bounds());
            }
            delete C;
        }
        style = flags;
        bevelId = -1;
        if (!(flags & 2))
        {
            bevelDisplay->Unlock();
            if (Visible())
                Refresh();
            return;
        }
        original->Color(200, 200, 200);
        Field();
        m = (int)((boxMagnitude(c.r - c.l) + 1) * bevelFactor / bevelDivisor);
        o = i - n;
        o /= m;
        h = i;
        d = 0;
        a = c.W();
        for (l = 0; l - 0 - 0 < m; l++)
        {
            original->Mode(5, (int)h);
            original->Move(d, l);
            original->Line(d + a - 1, l);
            d++;
            a -= 2;
            h -= o;
        }
        h = i;
        d = 0;
        a = c.H();
        for (l = 0; l - 0 - 0 < m; l++)
        {
            original->Mode(5, (int)h);
            original->Move(l, d);
            original->Line(l, d + a - 1);
            d++;
            a -= 2;
            h -= o;
        }
        original->Color(0, 0, 0);
        h = i;
        d = 0;
        a = c.W();
        for (l = 0; l - 0 - 0 < m; l++)
        {
            original->Mode(5, (int)h);
            Field();
            original->Move(d, boxMagnitude(c.b - c.t) - l);
            Field();
            original->Line(d + a - 1, boxMagnitude(c.b - c.t) - l);
            d++;
            a -= 2;
            h -= o;
        }
        h = i;
        d = 0;
        a = c.H();
        for (l = 0; l - 0 - 0 < m; l++)
        {
            original->Mode(5, (int)h);
            Field();
            original->Move(boxMagnitude(c.r - c.l) - l, d);
            Field();
            original->Line(boxMagnitude(c.r - c.l) - l, d + a - 1);
            d++;
            a -= 2;
            h -= o;
        }
        if (inset)
        {
            n = 10;
            i = 70;
            d = k;
            original->Color(0, 0, 0);
            o = i - n;
            o /= k;
            h = i;
            Field();
            a = boxMagnitude(c.r - c.l) + 1 - k;
            for (l = c.H(); l < c.H() + k; l++)
            {
                original->Mode(5, (int)h);
                original->Move(d, l);
                original->Line(d + a - 1, l);
                a++;
                h -= o;
            }
            d = k;
            h = i;
            Field();
            a = boxMagnitude(c.b - c.t) + 1 - k;
            for (l = c.W(); l < c.W() + k; l++)
            {
                original->Mode(5, (int)h);
                original->Move(l, d);
                original->Line(l, d + a);
                a++;
                h -= o;
            }
        }
        bevelDisplay->Unlock();
        if (inset)
            Paint(f, flags);
        else
            Paint(name, flags);
    }
}
#endif
