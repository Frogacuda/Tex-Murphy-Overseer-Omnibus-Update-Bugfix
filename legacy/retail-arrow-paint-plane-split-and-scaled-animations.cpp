#pragma pack(1)
#if RETAIL_ROUTINE == 0x402dc3
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void Place(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 < vr)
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
    TableRect Small()
    {
        TableRect a;
        a.Set(l - 0 - 0 - 0 - 0 - 0 - 0 + 2, t + 2, r - 2, b - 2, 1);
        return a;
    }
    void Sort(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 > vl)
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
    void SortUp(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 > vl)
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
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 < vb)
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
    TableRect Content()
    {
        TableRect a;
        a.Sort(l - 0 - 0 - 0 - 0 - 0 - 0 + 1, t + 1, r - 1, b - 1);
        return a;
    }
    TableRect Inner()
    {
        TableRect a;
        a.Set(l - 0 - 0 - 0 - 0 - 0 - 0 + 1, t + 1, r - 1, b - 1);
        return a;
    }
    void Set(int, int, int, int, int);
    TableRect *Intersect(TableRect *, TableRect);
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char r, g, b;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
    TableInk();
};
struct TableFont
{
    struct Face
    {
        char pad[9], height;
    } *face;
    unsigned Width(char *);
};
struct TablePort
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
    virtual void RGB(int *, int, int, int);
    virtual TableInk Color(TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
    char gap2[36];
    int ink;
    void Black(int v)
    {
        ink = v;
        return;
    }
    void White(int v)
    {
        ink = v - 0;
        return;
    }
    TableInk Dot(int, int);
    void Line(int, int);
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode - 0 - 0 - 0 - 0 - 0 - 0;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
    }
    TableRect Clip(TableRect e)
    {
        TableRect a = box;
        TableRect *b;
        TableRect c;
        TableRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        return a;
    }
};
struct ArrowChild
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
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual char *Title();
};
struct ArrowEvent
{
    ArrowChild *child;
    int pad;
    TableRect box;
    int other, id, extra[2], state;
};
struct ArrowDisplay
{
    TablePort *Lock(void *);
    void Unlock();
};
extern "C"
{
    extern ArrowDisplay *arrowDisplay;
    extern int arrowBlack, arrowWhite;
    int boxMagnitude(int);
}
struct ArrowPaint
{
    char pad[44];
    int flags;
    char gap[32];
    TableRGB normal;
    char more[178];
    TableFont *font;
    void Frame(TablePort *, TableRect);
    void Shade(TablePort *, TableRect);
    int Enabled()
    {
        return (flags & 8) - 0 - 0 - 0 - 0 - 0 - 0 - 0 ? 0 : 1;
    }
    void Paint(ArrowEvent *);
};
void ArrowPaint::Paint(ArrowEvent *p)
{
    TablePort *a;
    TableRect b;
    int c, d;
    char *e;
    TablePort *f;
    TableRect g;
    int h, i, j, k, l;
    TableRect m, n;
    if (Enabled())
    {
        if (p->id >= 2820 && p->id <= 2827)
        {
            a = arrowDisplay->Lock(p->child);
            e = p->child->Title();
            Field();
            c = p->box.l + 1;
            Field();
            d = p->box.t + 1;
            Field();
            Field();
            b.Place(c, d, c + boxMagnitude(p->box.r - p->box.l) - 2, d + boxMagnitude(p->box.b - p->box.t) - 2);
            a->Mode(0, -1);
            a->Color(normal);
            a->Solid();
            a->Fill(b.Inner());
            Shade(a, b);
            a->White(arrowWhite);
            Field();
            Field();
            Field();
            a->Move((boxMagnitude(p->box.r - p->box.l) + 1 - font->Width(e)) / 2 + c,
                    (boxMagnitude(p->box.b - p->box.t) + 1 - (unsigned)font->face->height) / 2 + d);
            a->Print(e, 0);
            arrowDisplay->Unlock();
            return;
        }
        if (p->state == 4)
            l = 0;
        else
            l = 1;
        f = arrowDisplay->Lock(p->child);
        Field();
        j = p->box.l + 1;
        Field();
        k = p->box.t + 1;
        Field();
        Field();
        g.Set(j, k, j + boxMagnitude(p->box.r - p->box.l) - 2, k + boxMagnitude(p->box.b - p->box.t) - 2);
        if (l)
            Frame(f, g);
        else
            Shade(f, g);
        f->Mode(0, -1);
        f->Color(normal);
        f->Solid();
        f->Fill(g.Inner());
        f->Black(arrowBlack);
        if (p->id >= 2810 && p->id <= 2817)
        {
            Field();
            h = j + (boxMagnitude(g.r - g.l) - 1) / 2;
            Field();
            i = k + (boxMagnitude(g.b - g.t) - 1) / 2 - 4;
            if (!l)
            {
                h++;
                i++;
            }
            f->Dot(h, i);
            h--;
            i++;
            f->Move(h, i);
            f->Line(h + 2, i);
            h--;
            i++;
            f->Move(h, i);
            f->Line(h + 4, i);
            h--;
            i++;
            f->Move(h, i);
            f->Line(h + 6, i);
            h += 2;
            i++;
            m.Sort(h, i, h + 2, i + 3);
            f->Solid();
            f->Fill(m);
        }
        else if (p->id >= 2800 && p->id <= 2807)
        {
            Field();
            h = j + (boxMagnitude(g.r - g.l) - 1) / 2;
            Field();
            i = k + (boxMagnitude(g.b - g.t) - 1) / 2 + 3;
            if (!l)
            {
                h++;
                i++;
            }
            f->Dot(h, i);
            h--;
            i--;
            f->Move(h, i);
            f->Line(h + 2, i);
            h--;
            i--;
            f->Move(h, i);
            f->Line(h + 4, i);
            h--;
            i--;
            f->Move(h, i);
            f->Line(h + 6, i);
            h += 2;
            i--;
            n.SortUp(h, i - 3, h + 2, i);
            f->Solid();
            f->Fill(n);
        }
        arrowDisplay->Unlock();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50af6f
inline void Field()
{
    return;
}
extern "C"
{
    extern float splitTolerance;
    extern int splitEdges[];
    void *memcpy(void *, const void *, unsigned);
}
struct SplitVec
{
    float x, y, z;
    SplitVec()
    {
    }
    SplitVec(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
        return;
    }
    SplitVec operator-(SplitVec &v)
    {
        return SplitVec(x - v.x, y - v.y, z - v.z);
    }
    SplitVec operator+(SplitVec &v)
    {
        return SplitVec(x + v.x, y + v.y, z + v.z);
    }
    SplitVec operator*(float t)
    {
        return SplitVec(x * t, y * t, z * t);
    }
};
struct SplitUV
{
    float u, v;
};
struct SplitFace
{
    short count;
    unsigned short start;
    int extra[2];
};
struct SplitSpace
{
    int pad[13], points;
    SplitVec *vertices;
    int gap, numIds;
    short *indices;
    int gap2, numUV;
    SplitUV *tex;
    void Split(SplitFace *, float *, SplitFace **, SplitFace **);
};
void SplitSpace::Split(SplitFace *poly, float *plane, SplitFace **front, SplitFace **back)
{ /* Plane classification for up to 100 vertices plus the closing edge. The original uses x87 status bits and the sign
     of the accumulated residual for coplanar faces. */
    int a[101]; /* side */
    short *b;   /* front indices */
    int c;      /* input count */
    SplitUV d;  /* interpolated UV */
    int i = 0;  /* crossings */
    SplitVec e; /* intersection */
    int f;      /* previous side */
    float g;    /* residual */
    SplitUV *h; /* input texture coordinates */
    {
        float A[101]; /* signed distance */
        SplitFace *B;
        float C;
        SplitVec *D;
        int E;
        SplitVec *F;
        int G;
        short *H;
        int I;
        int J[3]; /* front, back, on plane */
        short *K;
        SplitUV *L;
        SplitFace *M;
        int N;
        SplitUV *O;
        H = indices + poly->start;
        g = 0;
        H = indices + poly->start;
        c = poly->count; // clang-format off
__asm {
xor ebx,ebx
mov esi,H
mov J[0],ebx
mov ax,[esi]
mov J[4],ebx
shl eax,2
mov J[8],ebx
mov edx,eax
shl eax,1
add eax,edx
mov ecx,this
mov ebx,[ecx+38h]
lea edx,[ebx+eax]
mov ebx,plane
add esi,2
fld dword ptr [edx]
fmul dword ptr [ebx]
fld dword ptr [edx+4]
fmul dword ptr [ebx+4]
fld dword ptr [edx+8]
fmul dword ptr [ebx+8]
fxch st(1)
lea edi,A
faddp st(2),st
faddp st(1),st
fsub dword ptr [ebx+12]
fst dword ptr [edi]
fld st(0)
fabs
fcom splitTolerance
fnstsw ax
fxch st(1)
and eax,4500h
cmp eax,100h
je nearFirst
mov eax,[edi]
and eax,80000000h
shr eax,31
ffree st(0)
ffree st(1)
jmp storeFirst
nearFirst:
fadd g
mov eax,2
fstp g
ffree st(0)
storeFirst:
mov a,eax
inc dword ptr J[eax*4]
mov f,eax
xor ecx,ecx
advanceVertex:
inc ecx
xor eax,eax
cmp ecx,c
mov ax,[esi]
je closeLoop
shl eax,2
mov edx,eax
shl eax,1
add eax,edx
mov edx,this
mov ebx,[edx+38h]
lea edx,[ebx+eax]
mov ebx,plane
add esi,2
fld dword ptr [edx]
fmul dword ptr [ebx]
fld dword ptr [edx+4]
fmul dword ptr [ebx+4]
fld dword ptr [edx+8]
fmul dword ptr [ebx+8]
fxch st(1)
faddp st(2),st
faddp st(1),st
fsub dword ptr [ebx+12]
lea edi,A[ecx*4]
fst dword ptr [edi]
fld st(0)
fabs
fcom splitTolerance
fnstsw ax
fxch st(1)
and eax,4500h
cmp eax,100h
je nearNext
mov eax,[edi]
and eax,80000000h
shr eax,31
ffree st(0)
ffree st(1)
jmp storeNext
nearNext:
fadd g
mov eax,2
fstp g
ffree st(0)
storeNext:
mov a[ecx*4],eax
inc dword ptr J[eax*4]
mov ebx,eax
xor eax,f
mov edx,splitEdges[eax*4]
add i,edx
mov f,ebx
jmp advanceVertex
closeLoop:
mov eax,a
mov ebx,A
mov a[ecx*4],eax
mov A[ecx*4],ebx
xor eax,f
mov edx,splitEdges[eax*4]
add i,edx
mov eax,J[4]
mov ebx,J
mov ecx,eax
add ecx,ebx
jz coplanar
test ebx,ebx
jz negativeOnly
test eax,eax
jnz splitBoth
positiveOnly:
mov eax,poly
mov edi,front
mov [edi],eax
xor eax,eax
mov edi,back
mov [edi],eax
jmp complete
negativeOnly:
xor eax,eax
mov edi,front
mov [edi],eax
mov eax,poly
mov edi,back
mov [edi],eax
jmp complete
coplanar:
mov eax,g
and eax,80000000h
je positiveOnly
jmp negativeOnly
complete:
}
        // clang-format on

        return;
    splitBoth: /* M and B are the front and back output faces. Build both in scratch space, then move one back to the
                  original slot. */
        **back = *poly;
        **front = *poly;
        B = *back;
        M = *front;
        M->count = J[2] + J[0] + i;
        B->count = J[1] + J[2] + i;
        if (M->count <= B->count)
        {
            E = B->count;
            N = 0;
        }
        else
        {
            E = 0;
            N = M->count;
        }
        M->start = numIds + E;
        b = (indices + numIds - 0 - 0 - 0) + E;
        L = (SplitUV *)((char *)tex + (numUV * 8 + E * 8));
        B->start = numIds + N;
        K = (short *)((char *)indices + (numIds * 2 + N * 2));
        O = (SplitUV *)((char *)tex + (numUV * 8 + N * 8));
        if (E)
        {
            numIds += E;
            numUV += E;
        }
        else
        {
            numIds += N;
            numUV += N;
        }
        H = indices + poly->start;
        h = tex + poly->start;
        for (G = 0; G < poly->count; G++)
        {
            if (a[G] == 2)
            {
                *O++ = h[G];
                *L++ = h[G];
                *K++ = H[G];
                *b++ = H[G];
                continue;
            }
            if (a[G] == 0)
            {
                *L++ = h[G];
                *b++ = H[G];
            }
            else
            {
                *O++ = h[G];
                *K++ = H[G];
            }
            if (a[G + 1] == 2 || a[G + 1] == a[G])
                continue;
            D = vertices + H[G];
            I = (G + 1) % poly->count;
            F = vertices + H[I];
            C = A[G] / (A[G] - A[G + 1]);
            e = *D + (*F - *D) * C;
            d.u = (h[I].u - h[G].u) * C + h[G].u;
            d.v = (h[I].v - h[G].v) * C + h[G].v;
            *O++ = d;
            *L++ = d;
            vertices[points] = e;
            *K++ = points;
            *b++ = points;
            points++;
        }
        if (E)
        {
            memcpy(indices + poly->start, indices + M->start, M->count * 2);
            memcpy(tex + poly->start, tex + M->start, M->count * 8u);
            M->start = poly->start;
        }
        else
        {
            memcpy(indices + poly->start, indices + B->start, B->count * 2);
            memcpy(tex + poly->start, tex + B->start, B->count * 8u);
            B->start = poly->start;
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x48445e
struct DeltaPixel
{
    union {
        int bits;
        char *ptr;
    };
};
struct DeltaPort
{
    virtual void v0();
    virtual DeltaPixel At(int, int);
    virtual void v2();
    virtual DeltaPixel Next(DeltaPixel, int);
    virtual DeltaPixel Row(DeltaPixel, int);
    int pad[2], height, depth, stride;
    char space[120];
    int ink;
    int *map;
    DeltaPort *source;
    void Source(DeltaPort *);
    void Mode(int, int);
    void Ink(int c)
    {
        ink = c;
        return;
    }
    DeltaPixel Down(DeltaPixel p)
    {
        p.bits += stride;
        return p;
    }
    DeltaPixel Copy(char *, DeltaPixel, int);
    DeltaPixel Copy(DeltaPixel, DeltaPixel, int);
};
inline void Field()
{
    return;
}
extern "C" short deltaRuns[];
struct DeltaAnim
{
    char gap[12];
    unsigned short width, height;
    char more[128];
    int x, y;
    DeltaPort *image, *target, *extra, *back;
    char unused[812];
    int single, pad[2], threshold;
    void (*edge)(DeltaAnim *, char, DeltaPixel, char, DeltaPixel);
    void (*merge)(DeltaPixel, DeltaPixel);
    void Draw(char *);
};
void DeltaAnim::Draw(char *data)
{
    char *a;
    short b;
    char *c;
    int d;
    short e;
    DeltaPixel f;
    int g, h;
    DeltaPixel i;
    int j, k, l;
    DeltaPort *m;
    short n;
    int o;
    {
        int p, q, r;
        short *s, t;
        int u;
        k = width;
        e = 0;
        g = k - 1;
        p = 2;
        Field();
        m = target->source;
        target->Source(back);
        target->Mode(0, -1);
        c = data;
        i = target->At(x, y);
        b = *(short *)c;
        c += 2;
        l = 0;
        Field();
        if (height + y >= target->height)
        {
            Field();
            q = target->height - y - 1;
        }
        else
            q = height;
        for (; b && (l - 0) < q; b--)
        {
            n = *(short *)c;
            c += 2;
            switch (n & 0xc000)
            {
            case 0xc000:
                n = -n;
                for (; n; n--)
                {
                    i = target->Down(i);
                    l++;
                }
                l--;
                b++;
                break;
            case 0x8000:
                e = n;
                n = *(short *)c;
                c += 2;
            default:
                j = 0;
                for (; n; n--)
                {
                    i = target->Next(i, *c);
                    j += *c;
                    c++;
                    r = *(signed char *)c;
                    c++;
                    if ((r += r) >= 0)
                    {
                        if (single)
                            r >>= 1;
                        if (back)
                        {
                            o = r;
                            h = 0;
                            if (*c < threshold)
                            {
                                a = c;
                                d = 0;
                                if (p != 2)
                                {
                                    p = 2;
                                    target->Source(back);
                                }
                                f = back->At(j, l);
                                while (*a <= 1 && d < (o - 0))
                                {
                                    d++;
                                    if (*a)
                                    {
                                        merge(i, f);
                                        i = target->Next(i, 1);
                                    }
                                    else
                                        i = target->Copy(f, i, 1);
                                    a++;
                                    f = back->Next(f, 1);
                                    j++;
                                }
                                if (*a < threshold && d < (o - 0))
                                {
                                    d++;
                                    if (d < (o - 0))
                                    {
                                        edge(this, *a, i, a[1], back->At(j, l));
                                        i = target->Next(i, 1);
                                        a++;
                                        j++;
                                    }
                                    else
                                    {
                                        if (p != 2)
                                        {
                                            p = 2;
                                            target->Source(back);
                                        }
                                        f = back->At(j, l);
                                        i = target->Copy(f, i, 1);
                                        a++;
                                        j++;
                                    }
                                }
                                c = a;
                                o -= - -d;
                            }
                            a = (c - 0 - 0) + o - 1;
                            if (*a < threshold && o)
                            {
                                while (*a <= 1 && o)
                                {
                                    o--;
                                    h++;
                                    a--;
                                }
                                if (*a < threshold && o)
                                {
                                    o--;
                                    h++;
                                }
                            }
                            if (o)
                            {
                                if (p != 1)
                                {
                                    p = 1;
                                    target->Source(image);
                                }
                                i = target->Copy(c, i, o);
                                c += o;
                                j += o;
                            }
                            if (h && *c > 1 && *c < threshold)
                            {
                                if (o && *c > 1)
                                {
                                    edge(this, *c, i, c[-1], back->At(j, l));
                                    j++;
                                    i = target->Next(i, 1);
                                    h--;
                                    c++;
                                }
                                else
                                {
                                    if (p != 2)
                                    {
                                        p = 2;
                                        target->Source(back);
                                    }
                                    f = back->At(j, l);
                                    j++;
                                    i = target->Copy(f, i, 1);
                                    h--;
                                    c++;
                                }
                            }
                            if (p != 2 && h)
                            {
                                p = 2;
                                target->Source(back);
                            }
                            if (h)
                            {
                                f = back->At(j, l);
                            }
                            while (h)
                            {
                                f = back->Next(f, 1);
                                if (*c == 1)
                                {
                                    merge(i, f);
                                    i = target->Next(i, 1);
                                }
                                else
                                    i = target->Copy(f, i, 1);
                                j++;
                                c++;
                                h--;
                            }
                        }
                        else
                        {
                            if (p != 1)
                            {
                                p = 1;
                                target->Source(image);
                            }
                            i = target->Copy(c, i, r);
                            j += r;
                            c += r;
                        }
                    }
                    else
                    {
                        r = -r;
                        if (c[1] != c[0])
                        {
                            if (p != 1)
                            {
                                p = 1;
                                target->Source(image);
                            }
                            u = r >> 1;
                            s = deltaRuns;
                            t = *(short *)c;
                            while (u)
                            {
                                *s++ = t;
                                u--;
                            }
                            f.ptr = (char *)deltaRuns;
                            i = target->Copy(f, i, r);
                        }
                        else if (*c <= 1 && back)
                        {
                            if (*c == 1)
                            {
                                o = r;
                                f = back->At(j, l);
                                for (; o; o--)
                                {
                                    merge(i, f);
                                    i = target->Next(i, 1);
                                    f = back->Next(f, 1);
                                }
                            }
                            else
                            {
                                if (p != 2)
                                {
                                    p = 2;
                                    target->Source(back);
                                }
                                f = back->At(j, l);
                                i = target->Copy(f, i, r);
                            }
                        }
                        else
                        {
                            Field();
                            target->Ink(image->map[*c]);
                            if (p != 0)
                            {
                                p = 0;
                                target->Source(0);
                            }
                            i = target->Copy(i, i, r);
                        }
                        c += 2;
                        j += r;
                    }
                }
                if (e)
                {
                    if (g - j)
                    {
                        i = target->Next(i, g - j);
                        Field();
                        target->Ink(image->map[(char)e]);
                        if (p != 2)
                        {
                            p = 2;
                            target->Source(0);
                        }
                        i = target->Copy(i, i, 1);
                        j = g + 1;
                    }
                    e = 0;
                }
                i = target->Row(i, j);
                break;
            }
            l++;
        }
        target->Source(m);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x485234
inline void Scaled(unsigned &out, unsigned v)
{
    out = v - 0 - 0 - 0 - 0;
    return;
}
inline unsigned Count(unsigned v)
{
    unsigned a = v - 0 - 0 - 0 - 0;
    return a;
}
extern "C" int ratioFixed(int, int);
struct DeltaPixel
{
    union {
        int bits;
        char *ptr;
    };
};
struct DeltaPort
{
    virtual void v0();
    virtual DeltaPixel At(int, int);
    virtual void v2();
    virtual DeltaPixel Next(DeltaPixel, int);
    virtual DeltaPixel Row(DeltaPixel, int);
    int pad[2], height, depth, stride;
    char space[120];
    int ink;
    int *map;
    DeltaPort *source;
    int gap2[2], sx, acc, dx, sy, pad2, dy, gap3[8], frac, whole, phase;
    void Scale(int x, int y)
    {
        sx = x;
        sy = y;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        frac = dx << 16;
        return;
    }
    DeltaPixel Skip(DeltaPixel pos, int amount, unsigned step, int &offset)
    {
        int count = 0, span = acc, previous = amount;
        count = (step - acc + (amount << 16)) / step;
        acc = sx * count + (acc + 0u);
        acc &= 65535;
        offset = count + (offset + 0u);
        return Next(pos, count);
    }
    void Source(DeltaPort *);
    void Mode(int, int);
    void Ink(int c)
    {
        ink = c;
        return;
    }
    DeltaPixel Down(DeltaPixel p)
    {
        p.bits += stride;
        return p;
    }
    DeltaPixel Copy(char *, DeltaPixel, int);
    DeltaPixel Copy(DeltaPixel, DeltaPixel, int);
};
inline void Field()
{
    return;
}
extern "C" short deltaRuns[];
struct DeltaAnim
{
    char gap[12];
    unsigned short width, height;
    char more[128];
    int x, y;
    DeltaPort *image, *target, *extra, *back;
    char unused[796];
    int lines;
    unsigned step;
    unsigned vertical;
    int spare;
    int single, pad[2], threshold;
    void (*edge)(DeltaAnim *, char, DeltaPixel, char, DeltaPixel);
    void (*merge)(DeltaPixel, DeltaPixel);
    void DrawScaled(char *);
};
void DeltaAnim::DrawScaled(char *data)
{
    char *a;
    short b;
    char *c;
    int d;
    unsigned e;
    int f;
    short g;
    char *h;
    DeltaPixel i;
    int j, k;
    DeltaPixel l;
    int m, n, o;
    {
        DeltaPort *A;
        unsigned B;
        short C;
        int D, E, F, G, H;
        short *I, J;
        unsigned K;
        n = width;
        g = 0;
        j = n - 1;
        F = 2;
        B = 0;
        d = 0;
        Field();
        A = target->source;
        target->Source(back);
        target->Mode(0, -1);
        c = data;
        l = target->At(x, y);
        target->Scale(step, vertical);
        b = *(short *)c;
        c += 2;
        o = 0;
        Field();
        if (height + y >= target->height)
        {
            Field();
            G = lines - (y - target->height);
        }
        else
            G = lines;
        for (; b && o < G; b--)
        {
        start:
            h = c;
        row:
            C = *(short *)c;
            c += 2;
            switch (C & 0xc000)
            {
            case 0xc000:
                C = -C;
                for (; C; C--)
                {
                    while (B < 65536)
                    {
                        l = target->Down(l);
                        B += vertical;
                        o++;
                    }
                    B -= 65536;
                }
                goto start;
            case 0x8000:
                g = C;
                C = *(short *)c;
                c += 2;
            default:
                m = 0;
                target->acc = 32767;
                for (; C; C--)
                {
                    if (*c)
                        l = target->Skip(l, *c, step, m);
                    c++;
                    H = *(signed char *)c;
                    c++;
                    if ((H += H) >= 0)
                    {
                        if (single)
                            H >>= 1;
                        if (back)
                        {
                            E = H;
                            k = 0;
                            if (*c < threshold)
                            {
                                a = c;
                                f = 0;
                                D = 0;
                                if (F != 2)
                                {
                                    F = 2;
                                    target->Source(back);
                                }
                                i = back->At(m, o);
                                while (*a <= 1 && f < (E - 0))
                                {
                                    f++;
                                    if (*a)
                                    {
                                        Scaled(e, (step - target->acc + (1 << 16)) / step);
                                        target->acc = step * e + target->acc;
                                        do
                                        {
                                            merge(l, i);
                                            l = target->Next(l, 1);
                                            i = back->Next(i, 1);
                                            m++;
                                            D++;
                                            e--;
                                        } while (e);
                                        target->acc &= 65535;
                                    }
                                    else
                                    {
                                        Scaled(e, (step - target->acc + (1 << 16)) / step);
                                        target->phase = target->acc << 16;
                                        D = e + D;
                                        m = e + m;
                                        do
                                        {
                                            l = target->Copy(i, l, 1);
                                            i = back->Next(i, 1);
                                            e--;
                                        } while (e);
                                        target->acc &= 65535;
                                    }
                                    a++;
                                }
                                if (*a < threshold && f < (E - 0))
                                {
                                    f++;
                                    if (f < (E - 0))
                                    {
                                        do
                                        {
                                            edge(this, *a, l, a[1], back->At(m, o));
                                            l = target->Next(l, 1);
                                            m++;
                                            target->acc = target->acc + step;
                                            D++;
                                        } while (target->acc < 65536);
                                        target->acc -= 65536;
                                    }
                                    else
                                    {
                                        do
                                        {
                                            l = target->Next(l, 1);
                                            m++;
                                            target->acc = target->acc + step;
                                            D++;
                                        } while (target->acc < 65536);
                                        target->acc -= 65536;
                                    }
                                    a++;
                                }
                                c = a;
                                E -= - -f;
                            }
                            a = (c - 0 - 0) + E - 1;
                            if (*a < threshold && E)
                            {
                                while (*a <= 1 && E)
                                {
                                    E--;
                                    k++;
                                    a--;
                                }
                                if (*a < threshold && E)
                                {
                                    E--;
                                    k++;
                                }
                            }
                            if (E)
                            {
                                if (F != 1)
                                {
                                    F = 1;
                                    target->Source(image);
                                }
                                Scaled(e, (step - target->acc + (E << 16)) / step);
                                target->phase = target->acc << 16;
                                l = target->Copy(c, l, e);
                                target->acc &= 65535;
                                c += E;
                                m = e + m;
                            }
                            if (k && *c > 1 && *c < threshold)
                            {
                                do
                                {
                                    edge(this, *c, l, c[-1], back->At(m, o));
                                    m++;
                                    l = target->Next(l, 1);
                                    target->acc = target->acc + step;
                                } while (target->acc < 65536);
                                target->acc -= 65536;
                                k--;
                                c++;
                            }
                            if (k)
                            {
                                if (F != 2)
                                {
                                    F = 2;
                                    target->Source(back);
                                }
                                i = back->At(m, o);
                            }
                            while (k)
                            {
                                if (*c == 1)
                                {
                                    do
                                    {
                                        merge(l, i);
                                        l = target->Next(l, 1);
                                        i = back->Next(i, 1);
                                        target->acc = target->acc + step;
                                        m++;
                                    } while (target->acc < 65536);
                                    target->acc -= 65536;
                                }
                                else
                                {
                                    Scaled(e, (step - target->acc + (1 << 16)) / step);
                                    target->phase = target->acc << 16;
                                    m = e + m;
                                    while (e)
                                    {
                                        l = target->Copy(i, l, 1);
                                        i = back->Next(i, 1);
                                        e--;
                                    }
                                    target->acc &= 65535;
                                }
                                c++;
                                k--;
                            }
                        }
                        else
                        {
                            if (F != 1)
                            {
                                F = 1;
                                target->Source(image);
                            }
                            Scaled(e, (step - target->acc + (H << 16)) / step);
                            target->phase = target->acc << 16;
                            l = target->Copy(c, l, e);
                            target->acc &= 65535;
                            m = e + m;
                            c += H;
                        }
                    }
                    else
                    {
                        H = -H;
                        if (c[1] != c[0])
                        {
                            if (F != 1)
                            {
                                F = 1;
                                target->Source(image);
                            }
                            Scaled(e, (step - target->acc + (H << 16)) / step);
                            K = (e + 1) / 2;
                            I = deltaRuns;
                            J = *(short *)c;
                            while (K)
                            {
                                *I++ = J;
                                K--;
                            }
                            i.ptr = (char *)deltaRuns;
                            target->phase = target->acc << 16;
                            m = e + m;
                            l = target->Copy(i, l, e);
                            target->acc &= 65535;
                            c += 2;
                        }
                        else if (*c <= 1 && back)
                        {
                            if (*c == 1)
                            {
                                e = E = Count((step - target->acc + (H << 16)) / step);
                                i = back->At(m, o);
                                for (; E; E--)
                                {
                                    merge(l, i);
                                    l = target->Next(l, 1);
                                    i = back->Next(i, 1);
                                }
                                target->acc = step * e + target->acc;
                                target->acc &= 65535;
                                m = e + m;
                                c += 2;
                            }
                            else
                            {
                                if (F != 2)
                                {
                                    F = 2;
                                    target->Source(back);
                                }
                                Scaled(e, (step - target->acc + (H << 16)) / step);
                                i = back->At(m, o);
                                target->phase = target->acc << 16;
                                m = e + m;
                                while (e)
                                {
                                    l = target->Copy(i, l, 1);
                                    i = back->Next(i, 1);
                                    e--;
                                }
                                target->acc &= 65535;
                                c += 2;
                            }
                        }
                        else
                        {
                            Field();
                            target->Ink(image->map[*c]);
                            if (F != 0)
                            {
                                F = 0;
                                target->Source(0);
                            }
                            Scaled(e, (step - target->acc + (H << 16)) / step);
                            target->phase = target->acc << 16;
                            l = target->Copy(l, l, e);
                            target->acc = step * e + target->acc;
                            target->acc &= 65535;
                            c += 2;
                            m = e + m;
                        }
                    }
                }
                l = target->Row(l, m);
                break;
            }
            B += vertical;
            o++;
            if (B < 65536)
            {
                c = h;
                goto row;
            }
            B -= 65536;
        }
        target->Source(A);
        target->Scale(65536, 65536);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4832be
inline char Read(char x)
{
    return x;
}
inline void Scaled(unsigned &out, unsigned v)
{
    out = v - 0 - 0 - 0 - 0;
    return;
}
inline unsigned Count(unsigned v)
{
    unsigned a = v - 0 - 0 - 0 - 0;
    return a;
}
extern "C" int ratioFixed(int, int);
struct DeltaPixel
{
    union {
        int bits;
        char *ptr;
    };
};
struct DeltaPort
{
    virtual void v0();
    virtual DeltaPixel At(int, int);
    virtual void v2();
    virtual DeltaPixel Next(DeltaPixel, int);
    virtual DeltaPixel Row(DeltaPixel, int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Index(char);
    int pad[2], height, depth, stride;
    char space[120];
    int ink;
    int *map;
    DeltaPort *source;
    int gap2[2], sx, acc, dx, sy, pad2, dy, gap3[8], frac, whole, phase;
    void Scale(int x, int y)
    {
        sx = x;
        sy = y;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        frac = dx << 16;
        return;
    }
    DeltaPixel Skip(DeltaPixel pos, short amount, unsigned step, int &offset)
    {
        int count = 0, span = acc, previous = amount;
        count = (step - acc + (amount << 16)) / step;
        acc = sx * count + (acc + 0u);
        acc &= 65535;
        offset = count + (offset + 0u);
        return Next(pos, count);
    }
    void Source(DeltaPort *);
    void Mode(int, int);
    void Ink(int c)
    {
        ink = c;
        return;
    }
    DeltaPixel Down(DeltaPixel p)
    {
        p.bits += stride;
        return p;
    }
    DeltaPixel Copy(char *, DeltaPixel, int);
    DeltaPixel Copy(DeltaPixel, DeltaPixel, int);
};
inline void Field()
{
    return;
}
extern "C" short deltaRuns[];
struct DeltaAnim
{
    char gap[12];
    unsigned short width, height;
    char more[128];
    int x, y;
    DeltaPort *image, *target, *extra, *back;
    char unused[796];
    unsigned lines;
    unsigned step;
    unsigned vertical;
    int spare;
    int single, pad[2], threshold;
    void (*edge)(DeltaAnim *, char, DeltaPixel, char, DeltaPixel);
    void (*merge)(DeltaPixel, DeltaPixel);
    void Decode(char *);
};
void DeltaAnim::Decode(char *data)
{
    char *a, *b;
    unsigned c;
    int d, e, f;
    char *g;
    int h;
    short i;
    int j, k;
    DeltaPixel l;
    int m, n, o;
    {
        DeltaPort *A;
        unsigned B;
        short C;
        int D;
        unsigned E;
        short F;
        m = width;
        j = height;
        E = 3 * lines / 4;
        f = 1;
        Field();
        e = target->depth;
        B = 0;
        Field();
        A = target->source;
        target->Source(0);
        target->Mode(0, -1);
        Field();
        o = target->height;
        D = width;
        h = 0;
        target->Scale(step, vertical);
        b = data;
        l = target->At(x, y);
        n = 0;
        for (; j; j--)
        {
            g = b;
        row:
            if (y + n >= o)
                break;
            b++;
            k = 0;
            target->acc = 32767;
            for (; m; m -= - -F)
            {
                F = *(signed char *)b;
                b++;
                if (F >= 0)
                {
                    if (*b)
                    {
                        if (*b != 1 || !back)
                        {
                            if (f)
                            {
                                if (e == 8)
                                    target->Index(*b++);
                                else
                                    target->Ink(image->map[Read(*b++)]);
                                Scaled(c, (step - target->acc + (F << 16)) / step);
                                target->phase = target->acc << 16;
                                l = target->Copy(l, l, c);
                                target->acc = step * c + target->acc;
                                target->acc &= 65535;
                                k = (c - 0) + (k - 0);
                            }
                            else
                            {
                                f = 1;
                                target->Source(0);
                                if (e == 8)
                                    target->Index(*b++);
                                else
                                    target->Ink(image->map[Read(*b++)]);
                                Scaled(c, (step - target->acc + (F << 16)) / step);
                                target->phase = target->acc << 16;
                                l = target->Copy(l, l, c);
                                target->acc = step * c + target->acc;
                                target->acc &= 65535;
                                k = (c - 0) + (k - 0);
                            }
                        }
                        else if (back)
                        {
                            C = F;
                            Scaled(c, (step - target->acc + (F << 16)) / step);
                            while (C)
                            {
                                merge(l, back->At(k, n));
                                k++;
                                l = target->Next(l, 1);
                                target->acc = target->acc + step;
                                if (target->acc > 65536)
                                {
                                    C--;
                                    target->acc -= 65536;
                                }
                            }
                            b++;
                        }
                    }
                    else
                    {
                        b++;
                        l = target->Skip(l, F, step, k);
                    }
                }
                else
                {
                    if (f)
                    {
                        target->Source(image);
                        f = 0;
                    }
                    F = -F;
                    if (back)
                    {
                        C = F;
                        i = 0;
                        if (*b < threshold)
                        {
                            a = b;
                            d = 0;
                            while (*a <= 1 && C > d)
                            {
                                d++;
                                if (*a)
                                {
                                    do
                                    {
                                        merge(l, back->At(k, n));
                                        k++;
                                        l = target->Next(l, 1);
                                        target->acc = target->acc + step;
                                    } while (target->acc < 65536);
                                    target->acc -= 65536;
                                }
                                else
                                {
                                    do
                                    {
                                        k++;
                                        l = target->Next(l, 1);
                                        target->acc = target->acc + step;
                                    } while (target->acc < 65536);
                                    target->acc -= 65536;
                                }
                                a++;
                            }
                            if (*a < threshold && C > d)
                            {
                                d++;
                                do
                                {
                                    edge(this, *a, l, a[1], back->At(k, n));
                                    l = target->Next(l, 1);
                                    k++;
                                    target->acc = target->acc + step;
                                } while (target->acc < 65536);
                                target->acc -= 65536;
                                a++;
                            }
                            b = a;
                            C -= d;
                        }
                        a = C + b - 1;
                        if (*a < threshold && C)
                        {
                            while (*a <= 1 && C)
                            {
                                C--;
                                i++;
                                a--;
                            }
                            if (*a < threshold && C)
                            {
                                C--;
                                i++;
                            }
                        }
                        if (C)
                        {
                            Scaled(c, (step - target->acc + (C << 16)) / step);
                            target->phase = target->acc << 16;
                            l = target->Copy(b, l, c);
                            target->acc &= 65535;
                            k = (c - 0) + (k - 0);
                        }
                        b += C;
                        while (i)
                        {
                            if (*b == 1)
                            {
                                do
                                {
                                    merge(l, back->At(k, n));
                                    k++;
                                    l = target->Next(l, 1);
                                    target->acc = target->acc + step;
                                } while (target->acc < 65536);
                                target->acc -= 65536;
                            }
                            if (*b && *b < threshold)
                            {
                                do
                                {
                                    edge(this, *b, l, a[-1], back->At(k, n));
                                    k++;
                                    l = target->Next(l, 1);
                                    target->acc = target->acc + step;
                                } while (target->acc < 65536);
                                target->acc -= 65536;
                            }
                            b++;
                            i--;
                        }
                    }
                    else
                    {
                        target->phase = target->acc << 16;
                        Scaled(c, (step - target->acc + (F << 16)) / step);
                        l = target->Copy(b, l, c);
                        target->acc &= 65535;
                        b += F;
                    }
                }
            }
            m = width;
            l = target->Row(l, k);
            n++;
            B += vertical;
            if (B < 65536)
            {
                b = g;
                goto row;
            }
            B -= 65536;
        }
        target->Source(A);
        target->Scale(65536, 65536);
    }
    return;
}
#endif
