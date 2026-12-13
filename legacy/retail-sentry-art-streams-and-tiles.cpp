#pragma pack(1)
#if RETAIL_ROUTINE == 0x44533e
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
struct CaptionPoint
{
    int x, y;
};
struct CaptionPort
{
    int pad[2], w, h;
    char gap[60];
    int x, y;
    char more[60];
    int color;
    void SetColor(int v)
    {
        color = v;
        return;
    }
    void Blit(int, int, CaptionPort *, Rect);
    void Write(char *, int);
    CaptionPoint Move(int h, int v)
    {
        int t = v, u = h;
        CaptionPoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = t;
        return a;
    }
};
struct CaptionTile;
struct CaptionManager
{
    CaptionPort *Begin(CaptionTile *);
    CaptionPort *Get();
    void End();
};
extern "C"
{
    extern CaptionManager *captionManager;
    extern int captionShadow, captionInk;
    int boxMagnitude(int);
}
struct CaptionTile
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
    virtual char *Text();
    char pad[16];
    Rect box;
    void Frame(CaptionPort *, Rect);
    void Render();
};
void CaptionTile::Render()
{
    CaptionPort *a;
    Rect b;
    CaptionPort *c;
    int d, e;
    Rect f;
    int g, h;
    c = captionManager->Begin(this);
    b = box;
    Field();
    a = captionManager->Get();
    Field();
    Field();
    g = (boxMagnitude(b.r - b.l) + 1) / a->w + 1;
    Field();
    Field();
    h = (boxMagnitude(b.b - b.t) + 1) / a->h + 1;
    d = 0;
    e = 0;
    Field();
    Field();
    f.Set(0, 0, a->w - 1, a->h - 1);
    for (e = 0; e - 0 < h; e++)
        for (d = 0; d - 0 < g; d++)
        {
            Field();
            Field();
            Field();
            Field();
            c->Blit(b.l + a->w * d, b.t + a->h * e, a, f);
        }
    Frame(c, b);
    Field();
    Field();
    c->Move((b.l + 0) + 5, (b.t + 0) + 5);
    c->SetColor(captionShadow);
    c->Write(Text(), 0);
    Field();
    Field();
    c->Move((b.l + 0) + 4, (b.t + 0) + 4);
    c->SetColor(captionInk);
    c->Write(Text(), 0);
    captionManager->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4707db
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    void Left(int x)
    {
        l = x;
        return;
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
struct TileSurface
{
    void Copy(int, int, TileSurface *, Rect);
    void Blit(int, int, TileSurface *);
};
struct PickTile
{
    int id;
    TileSurface *image;
    Rect box;
    char pad[26];
    PickTile *next;
};
struct PickPointer
{
    void Show(int);
};
struct PickManager
{
    char pad[212];
    PickPointer *pointer;
    TileSurface *Begin(int);
    void End();
};
extern "C" PickManager *pickManager;
struct PickBoard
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
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    char pad[16];
    int x, y;
    char gap[229];
    TileSurface *bg, *dst;
    int pad2, px, py;
    char more[1071];
    PickTile *selected;
    char mid[2904];
    PickTile *head;
    char last[2415];
    int ready, other;
    void Base(PickTile *, int, int);
    void Prepare(PickTile *);
    void Lift(PickTile *);
    void Redraw();
    void Paint(TileSurface *);
    void Set(Rect);
    void Notify(PickTile *);
    void Select(PickTile *, int, int);
};
void PickBoard::Select(PickTile *t, int mx, int my)
{
    PickTile *a;
    Rect b;
    TileSurface *c;
    b.Set(159, 86, 474, 401);
    if (!ready)
    {
        Base(t, mx, my);
        return;
    }
    Prepare(t);
    Lift(t);
    Field();
    Field();
    dst->Copy(t->box.l, t->box.t, bg, t->box);
    Field();
    Field();
    dst->Copy(b.l, b.t, bg, b);
    Field();
    t->box.Left(t->box.l + 1000);
    Redraw();
    v62();
    Field();
    t->box.Left(t->box.l - 1000);
    Paint(dst);
    ready = other;
    for (a = head; a; a = a->next)
        if (a != t)
        {
            Field();
            Field();
            dst->Blit(a->box.l, a->box.t, a->image);
        }
    Set(t->box);
    Field();
    Field();
    dst->Blit(t->box.l, t->box.t, t->image);
    pickManager->pointer->Show(1);
    c = pickManager->Begin(0);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    c->Copy(x + b.l, y + b.t, dst, b);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    c->Copy((x - 0 - 0 - 0) + t->box.l, (y - 0 - 0 - 0) + t->box.t, dst, t->box);
    pickManager->End();
    selected = t;
    px = mx;
    py = my;
    Notify(t);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ebe38
inline void Field()
{
    return;
}
struct WavePCM
{
    short type, channels;
    int rate, bytes;
    short align, bits, extra;
};
struct SoundDesc
{
    int size, flags, pad;
    WavePCM *wave;
    int unused;
};
struct AudioBlock
{
    int size, flags, bytes;
    char *data;
    char pad[24], samples[8192];
};
struct StreamDevice;
struct StreamOps
{
    void *p[13];
    int(__stdcall *Start)(StreamDevice *, int);
    void *q[5];
    int(__stdcall *Init)(StreamDevice *, SoundDesc *, int);
};
struct StreamDevice
{
    StreamOps *ops;
};
extern "C"
{
    void *memset(void *, int, unsigned);
    __declspec(dllimport) int __stdcall CoCreateInstance(void *, int, int, void *, StreamDevice **);
    extern char streamClass[], streamID[];
}
struct DualStream
{
    char pad[48];
    int first;
    char gap[12];
    int state;
    char more[12];
    float level;
    AudioBlock blocks[2];
    int count;
    char tail[32];
    StreamDevice *other, *left, *right, *last;
    int ok;
    DualStream(int, int);
};
DualStream::DualStream(int window, int mode)
{
    Field();
    Field();
    SoundDesc b = {0};
    WavePCM a = {0};
    int c;
    first = 1;
    count = 3;
    state = 0;
    other = left = right = last = 0;
    level = 1.0f;
    a.type = 1;
    a.channels = 1;
    a.rate = 22050;
    a.bytes = 44100;
    a.align = 2;
    a.bits = 16;
    a.extra = 0;
    c = CoCreateInstance(streamClass, 0, 1, streamID, &left);
    if (c >= 0)
        ok = 1;
    else
        ok = 0;
    if (!ok)
        return;
    b.size = 20;
    b.flags = 15;
    b.wave = &a;
    c = left->ops->Init(left, &b, window);
    if (c >= 0)
        ok &= 1;
    else
        ok = 0;
    c = CoCreateInstance(streamClass, 0, 1, streamID, &right);
    if (c >= 0)
        ok &= 1;
    else
        ok = 0;
    if (!ok)
        return;
    b.size = 20;
    switch (mode)
    {
    case 3:
        b.flags = 1;
        break;
    default:
        b.flags = 5;
        break;
    }
    b.wave = &a;
    c = right->ops->Init(right, &b, window);
    if (c >= 0)
        ok &= 1;
    else
        ok = 0;
    memset(blocks, 0, sizeof(blocks));
    blocks[0].size = blocks[1].size = 40;
    blocks[0].bytes = blocks[1].bytes = 8192;
    blocks[0].data = blocks[0].samples;
    blocks[1].data = blocks[1].samples;
    left->ops->Start(left, 1);
    right->ops->Start(right, 1);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4466d0
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Flip()
    {
        return Rect(*this, 0);
    }
    Rect()
    {
    }
    Rect(const Rect &v, int)
    {
        if (0)
        {
            if (v.r > v.l)
            {
                l = v.l;
                r = v.r;
            }
            else
            {
                l = v.r;
                r = v.l;
            }
            if (v.t > v.b)
            {
                t = v.b;
                b = v.t;
            }
            else
            {
                t = v.t;
                b = v.b;
            }
        }
        else
        {
            l = v.l;
            r = v.r;
            t = v.b;
            b = v.t;
        }
        return;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (0)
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
struct SheetOps;
struct ClipSheet
{
    Rect Bounds()
    {
        return box;
    }
    int Height()
    {
        return h;
    }
    SheetOps *ops;
    int unused, w, h, depth, more[3];
    Rect box, clip;
    void Stretch(Rect, ClipSheet *, Rect);
    void Mode(int, int);
    void Draw(int, int, ClipSheet *, Rect);
};
struct SheetOps
{
    void *pad[7];
    ClipSheet *(ClipSheet::*Make)(int, int);
    void (ClipSheet::*Release)(int);
};
struct ClipHost
{
    int pad[7];
    ClipSheet *screen;
    void Acquire(int);
    void Release();
};
extern "C"
{
    extern ClipHost *clipHost;
    int boxMagnitude(int);
}
inline ClipSheet *Create(ClipSheet *src)
{
    ClipSheet *d = clipHost->screen;
    SheetOps *e;
    Field();
    e = d->ops;
    Field();
    return (d->*e->Make)(src->w, src->h);
}
struct ClipPic
{
    char pad[48];
    ClipPic(char *, char *, int);
    ClipPic(char *, int);
    ~ClipPic();
    ClipSheet *Get(int, int);
};
extern "C" unsigned strlen(const char *);
extern "C" ClipSheet *LoadArt(char *p, char *q)
{
    ClipSheet *a;
    ClipPic *b;
    ClipSheet *c;
    if (p)
        b = new ClipPic(p, q, 2);
    else
        b = new ClipPic(q, 2);
    if (!b)
        return 0;
    Field();
    Field();
    a = b->Get(1, clipHost->screen->depth);
    if (!a)
    {
        delete b;
        return 0;
    }
    c = Create(a);
    if (q[strlen(q) - 1] == 97 || q[strlen(q) - 1] == 65)
        c->Stretch(c->Bounds(), a, a->Bounds().Flip());
    else
        c->Stretch(c->Bounds(), a, a->Bounds());
    delete b;
    return c;
}
#endif

#if RETAIL_ROUTINE == 0x47ebe0
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Flip()
    {
        return Rect(*this, 0);
    }
    Rect()
    {
    }
    Rect(const Rect &v, int)
    {
        if (0)
        {
            if (v.r > v.l)
            {
                l = v.l;
                r = v.r;
            }
            else
            {
                l = v.r;
                r = v.l;
            }
            if (v.b + 0 < v.t)
            {
                t = v.b;
                b = v.t;
            }
            else
            {
                t = v.t;
                b = v.b;
            }
        }
        else
        {
            l = v.l;
            r = v.r;
            t = v.b;
            b = v.t;
        }
        return;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (0)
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
struct SheetOps;
struct ClipSheet
{
    Rect Bounds()
    {
        return box;
    }
    int Height()
    {
        return h;
    }
    SheetOps *ops;
    int unused, w, h, depth, more[3];
    Rect box, clip;
    void Stretch(Rect, ClipSheet *, Rect);
    void Mode(int, int);
    void Draw(int, int, ClipSheet *, Rect);
};
struct SheetOps
{
    void *pad[7];
    ClipSheet *(ClipSheet::*Make)(int, int);
    void (ClipSheet::*Release)(int);
};
struct ClipHost
{
    int pad[7];
    ClipSheet *screen;
    void Acquire(int);
    void Release();
};
extern "C"
{
    extern ClipHost *clipHost;
    int boxMagnitude(int);
}
inline ClipSheet *Create(ClipSheet *src)
{
    ClipSheet *d = clipHost->screen;
    SheetOps *e;
    Field();
    e = d->ops;
    Field();
    return (d->*e->Make)(src->w, src->h);
}
struct ClipPic
{
    char pad[48];
    ClipPic(char *, char *, int);
    ClipPic(char *, int);
    ~ClipPic();
    ClipSheet *Get(int, int);
};
extern "C" unsigned strlen(const char *);
extern "C" ClipSheet *LoadPanelArt(char *p, char *q)
{
    ClipSheet *a;
    ClipPic *b;
    ClipSheet *c;
    if (p)
        b = new ClipPic(p, q, 0);
    else
        b = new ClipPic(q, 0);
    if (!b)
        return 0;
    Field();
    Field();
    a = b->Get(1, clipHost->screen->depth);
    if (!a)
    {
        delete b;
        return 0;
    }
    c = Create(a);
    if (q[strlen(q) - 1] == 97 || q[strlen(q) - 1] == 65)
        c->Stretch(c->Bounds(), a, a->Bounds().Flip());
    else
        c->Stretch(c->Bounds(), a, a->Bounds());
    delete b;
    return c;
}
#endif

#if RETAIL_ROUTINE == 0x4bb7be
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Flip()
    {
        return Rect(*this, 0);
    }
    Rect()
    {
    }
    Rect(const Rect &v, int)
    {
        if (0)
        {
            if (v.r > v.l)
            {
                l = v.l;
                r = v.r;
            }
            else
            {
                l = v.r;
                r = v.l;
            }
            if (v.t - 0 - 0 > v.b)
            {
                t = v.b;
                b = v.t;
            }
            else
            {
                t = v.t;
                b = v.b;
            }
        }
        else
        {
            l = v.l;
            r = v.r;
            t = v.b;
            b = v.t;
        }
        return;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (0)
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
struct SheetOps;
struct ClipSheet
{
    Rect Bounds()
    {
        return box;
    }
    int Height()
    {
        return h;
    }
    SheetOps *ops;
    int unused, w, h, depth, more[3];
    Rect box, clip;
    void Stretch(Rect, ClipSheet *, Rect);
    void Mode(int, int);
    void Draw(int, int, ClipSheet *, Rect);
};
struct SheetOps
{
    void *pad[7];
    ClipSheet *(ClipSheet::*Make)(int, int);
    void (ClipSheet::*Release)(int);
};
struct ClipHost
{
    int pad[7];
    ClipSheet *screen;
    void Acquire(int);
    void Release();
};
extern "C"
{
    extern ClipHost *clipHost;
    int boxMagnitude(int);
}
inline ClipSheet *Create(ClipSheet *src)
{
    ClipSheet *d = clipHost->screen;
    SheetOps *e;
    Field();
    e = d->ops;
    Field();
    return (d->*e->Make)(src->w, src->h);
}
struct ClipPic
{
    char pad[48];
    ClipPic(char *, char *, int);
    ClipPic(char *, int);
    ~ClipPic();
    ClipSheet *Get(int, int);
};
extern "C" unsigned strlen(const char *);
struct ArtPanel
{
    ClipSheet *Read(char *, char *);
};
ClipSheet *ArtPanel::Read(char *p, char *q)
{
    ClipSheet *a;
    ClipPic *b;
    ClipSheet *c;
    if (p)
        b = new ClipPic(p, q, 0);
    else
        b = new ClipPic(q, 0);
    if (!b)
        return 0;
    Field();
    Field();
    a = b->Get(1, clipHost->screen->depth);
    if (!a)
    {
        delete b;
        return 0;
    }
    c = Create(a);
    if (q[strlen(q) - 1] == 97 || q[strlen(q) - 1] == 65)
        c->Stretch(c->Bounds(), a, a->Bounds().Flip());
    else
        c->Stretch(c->Bounds(), a, a->Bounds());
    delete b;
    return c;
}
#endif

#if RETAIL_ROUTINE == 0x460140
extern "C"
{
    __declspec(dllimport) int __stdcall GetSysColor(int);
    __declspec(dllimport) int __stdcall CreateSolidBrush(int);
    __declspec(dllimport) int __stdcall GetDC(int);
    __declspec(dllimport) int __stdcall CreateCompatibleDC(int);
    __declspec(dllimport) int __stdcall ReleaseDC(int, int);
    __declspec(dllimport) int __stdcall LoadBitmapA(int, int);
    __declspec(dllimport) int __stdcall SelectObject(int, int);
    __declspec(dllimport) int __stdcall FindWindowA(int, int);
    __declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
    __declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
    __declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
    __declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
    __declspec(dllimport) int __stdcall DeleteObject(int);
    __declspec(dllimport) int __stdcall DeleteDC(int);
    __declspec(dllimport) int __stdcall WritePrivateProfileStringA(int, int, int, int);
    __declspec(dllimport) int wsprintfA(char *, char *, ...);
    extern int sentryWindow, sentryBrush, sentryDC1, sentryDC2, sentryDC3, sentryDC4, sentryDC5, sentryInstance,
        sentryLevel, sentrySaver;
    extern char sentryClass[], sentryTitle[], sentryCaption[], sentryLevelFmt[], saverFmt[], sentryIni[],
        sentrySection[], levelKey[], saverKey[];
    void sentryInit();
    void sentryProc();
    int sentryCheck(int);
    int sentryRun(int);
    int SetupSentry(int window)
    {
        int a, b, c;
        char d[12];
        int e, f, g, h, i, j, k;
        char l[256];
        sentryWindow = window;
        sentryBrush = CreateSolidBrush(GetSysColor(15));
        h = GetDC(window);
        sentryDC1 = CreateCompatibleDC(h);
        sentryDC2 = CreateCompatibleDC(h);
        sentryDC3 = CreateCompatibleDC(h);
        sentryDC4 = CreateCompatibleDC(h);
        sentryDC5 = CreateCompatibleDC(h);
        ReleaseDC(window, h);
        j = LoadBitmapA(sentryInstance, 1043);
        c = LoadBitmapA(sentryInstance, 1044);
        g = LoadBitmapA(sentryInstance, 1043);
        i = LoadBitmapA(sentryInstance, 1044);
        f = LoadBitmapA(sentryInstance, 1045);
        SelectObject(sentryDC1, j);
        SelectObject(sentryDC2, c);
        SelectObject(sentryDC4, i);
        SelectObject(sentryDC3, g);
        SelectObject(sentryDC5, f);
        b = FindWindowA((int)sentryClass, (int)sentryTitle);
        if (b)
            PostMessageA(b, 16, 0, 0);
        sentryInit();
        k = DialogBoxParamA(sentryInstance, 1040, window, (int)sentryProc, 0);
        if (k != 2)
        {
            a = sentryCheck(window);
            if (!a)
            {
                k = 2;
                goto cleanup;
            }
        }
        e = sentryRun(window);
        if (!e)
        {
            k = 2;
            goto cleanup;
        }
        if (e == -1)
        {
            LoadStringA(sentryInstance, 16003, (int)l, 256);
            e = MessageBoxA(window, (int)l, (int)sentryCaption, 68);
            if (e == 7)
            {
                k = 2;
                goto cleanup;
            }
        }
    cleanup:
        DeleteObject(sentryBrush);
        DeleteDC(sentryDC1);
        DeleteDC(sentryDC2);
        DeleteDC(sentryDC3);
        DeleteDC(sentryDC4);
        DeleteDC(sentryDC5);
        DeleteObject(j);
        DeleteObject(c);
        DeleteObject(g);
        DeleteObject(i);
        DeleteObject(f);
        wsprintfA(d, sentryLevelFmt, sentryLevel);
        WritePrivateProfileStringA((int)sentrySection, (int)levelKey, (int)d, (int)sentryIni);
        wsprintfA(d, saverFmt, sentrySaver);
        WritePrivateProfileStringA((int)sentrySection, (int)saverKey, (int)d, (int)sentryIni);
        return k;
    }
}
#endif
