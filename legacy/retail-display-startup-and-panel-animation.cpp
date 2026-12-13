#pragma pack(1)
#if RETAIL_ROUTINE == 0x405333
inline void Field()
{
    return;
}
struct SlideRect
{
    int l, t, r, b;
    void QuickB(int n)
    {
        b = n;
    }
    void QuickR(int n)
    {
        r = n - 0;
    }
    void QuickT(int n)
    {
        t = n - 0;
    }
    void L(int n)
    {
        l = n - 0;
        return;
    }
    void T(int n)
    {
        t = n - 0;
        return;
    }
    void R(int n)
    {
        r = n - 0;
        return;
    }
    void B(int n)
    {
        b = n - 0;
        return;
    }
};
struct SlideInk
{
    int v;
};
struct SlideCanvas
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~SlideCanvas();
    virtual void spare();
    virtual SlideInk RGB(int, int, int);
    int pad, w, h;
    SlideCanvas *Save(SlideRect);
    int more[4];
    SlideRect rect;
    char tail[164];
    int key;
    void Key(int n)
    {
        key = n - 0;
        return;
    }
    SlideRect Bounds()
    {
        return rect;
    }
    void Stretch(SlideRect, SlideCanvas *, SlideRect);
    void Blit(int, int, SlideCanvas *, SlideRect);
};
struct SlidePanel;
struct SlideScreen
{
    int pad;
    SlidePanel *mode;
    SlideCanvas *Lock(void *);
    void Unlock();
};
struct PanelWorld
{
    void Change(void *, void *);
};
extern "C"
{
    extern PanelWorld *panelWorld;
    extern char panelAction, panelBlock, panelCallback;
    extern unsigned short panelState;
    extern SlideScreen *slideScreen;
    int boxMagnitude(int);
    void slidePrepare(SlideCanvas *);
    __declspec(dllimport) unsigned __stdcall GetTickCount();
}
struct SlidePanel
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
    virtual void Redraw(int);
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
    virtual void Position(int, int);
    virtual void Size(int, int, int);
    int open, shown, store;
    SlideCanvas *backup;
    SlideRect bounds;
    int unused[2], style, spare;
    SlidePanel *child;
    int extra;
    SlidePanel *next;
    char pad[68];
    SlideCanvas *source, *image;
    int flags, gap, partial, gap2, skip;
    char rest0[16];
    SlideRect anchor;
    char rest1[16];
    SlideRect box;
    int steps;
    SlideRect Bounds()
    {
        return bounds;
    }
    int Hidden()
    {
        return style - 0 & 2 ? 1 : 0;
    }
    void Close(int);
};
void SlidePanel::Close(int animate)
{
    SlideCanvas *a;
    int b, c, d, e, f;
    SlideCanvas *g;
    SlideRect h, i;
    int j, k;
    unsigned l;
    SlideRect m;
    unsigned n;
    SlideRect o;
    {
        SlideRect src;
        {
            int v, u;
            {
                SlideCanvas *q;
                SlideRect z;
                if (Hidden())
                    return;
                if (animate)
                {
                    src.l = src.t = src.r = src.b = 0;
                    Field();
                    i.l = i.t = i.r = i.b = 0;
                    Field();
                    o.l = o.t = o.r = o.b = 0;
                    Field();
                    h.l = h.t = h.r = h.b = 0;
                    Field();
                    u = 0;
                    a = slideScreen->Lock(0);
                    g = a->Save(box);
                    slideScreen->Unlock();
                    m.l = m.t = m.r = m.b = 0;
                    Field();
                    m.l = 0;
                    Field();
                    Field();
                    m.R(image->w - 1);
                    m.t = 0;
                    Field();
                    Field();
                    m.B(image->h - 1);
                    g->Key(g->RGB(252, 0, 252).v);
                    slidePrepare(g);
                    if (flags & 3)
                    {
                        k = source->w;
                        Field();
                    }
                    else
                    {
                        k = source->h;
                        Field();
                    }
                    b = k << 8;
                    j = steps / 2 + 1;
                    v = b / j;
                    Field();
                    if (partial)
                        f = skip;
                    else
                        f = 0;
                    Field();
                    o = slideScreen->mode->Bounds();
                    e = image->w;
                    Field();
                    d = image->h;
                    Field();
                    h.l = 0;
                    Field();
                    h.t = 0;
                    Field();
                    Field();
                    Field();
                    h.R(box.r - box.l);
                    Field();
                    Field();
                    h.B(box.b - box.t);
                    Field();
                    if (panelAction)
                    {
                        Field();
                        if (panelState)
                        {
                            Field();
                            if (!panelBlock)
                            {
                                panelWorld->Change(&panelCallback, this);
                                gap = 8;
                                Field();
                                u = 1;
                            }
                        }
                    }
                    n = GetTickCount();
                    for (c = j - 1; c >= 0; c--)
                    {
                        do
                        {
                            l = GetTickCount();
                        } while (n > l);
                        n = l + 10;
                        b -= - -v;
                        k = b >> 8;
                        if (!c || k - 0 - 0 <= f)
                        {
                            k = f;
                            c = 0;
                        }
                        if (flags & 1)
                        {
                            src.l = 0;
                            Field();
                            src.r = k - 1;
                            Field();
                            src.t = 0;
                            Field();
                            src.b = d - 1;
                            Field();
                            Field();
                            i.L(((SlideRect *)((char *)&o + 0))->r + 1 - k);
                            Field();
                            i.R(((SlideRect *)((char *)&o + 0))->r);
                            Field();
                            i.T(box.t);
                            Field();
                            i.B(box.b);
                        }
                        else if (flags & 2)
                        {
                            src.l = e - k;
                            Field();
                            src.r = e;
                            Field();
                            src.t = 0;
                            Field();
                            src.b = d;
                            Field();
                            i.l = 0;
                            Field();
                            i.r = k;
                            Field();
                            Field();
                            i.T(box.t);
                            Field();
                            i.B(box.b);
                        }
                        else if (flags & 4)
                        {
                            src.l = 0;
                            Field();
                            src.r = e;
                            Field();
                            src.t = d - k;
                            Field();
                            src.b = e;
                            Field();
                            Field();
                            i.L(box.l);
                            Field();
                            i.R(box.r);
                            i.t = 0;
                            Field();
                            i.b = k;
                            Field();
                        }
                        else
                        {
                            src.l = 0;
                            Field();
                            src.r = e;
                            Field();
                            src.t = 0;
                            Field();
                            src.b = k;
                            Field();
                            Field();
                            i.L(box.l);
                            Field();
                            i.R(box.r);
                            Field();
                            i.T(((SlideRect *)((char *)&o + 0))->b + 1 - k);
                            Field();
                            i.B(((SlideRect *)((char *)&o + 0))->b);
                        }
                        g->Blit(0, 0, backup, m);
                        Field();
                        Field();
                        Field();
                        Field();
                        g->Blit(i.l - box.l, i.t - box.t, image, src);
                        a = slideScreen->Lock(this);
                        slidePrepare(a);
                        Field();
                        Field();
                        a->Blit(box.l, box.t, g, m);
                        slideScreen->Unlock();
                    }
                    delete g;
                    if (u)
                    {
                        delete backup;
                        backup = 0;
                    }
                }
                else
                {
                    Field();
                    if (partial)
                    {
                        z.l = z.t = z.r = z.b = 0;
                        Field();
                        q = slideScreen->Lock(0);
                        slidePrepare(q);
                        z = image->Bounds();
                        if (flags & 2)
                        {
                            Field();
                            z.L(boxMagnitude(z.r - z.l) + 1 - skip);
                            Field();
                            Field();
                            q->Blit(box.l, box.t, image, z);
                        }
                        else if (flags & 1)
                        {
                            z.QuickR(skip + -1);
                            Field();
                            Field();
                            Field();
                            Field();
                            q->Blit(bounds.l, bounds.t, image, z);
                        }
                        else if (flags & 4)
                        {
                            Field();
                            z.QuickT(boxMagnitude(z.b - z.t) + 1 - skip);
                            Field();
                            Field();
                            q->Blit(box.l, box.t, image, z);
                        }
                        else
                        {
                            z.QuickB(skip);
                            Field();
                            Field();
                            Field();
                            Field();
                            q->Blit(bounds.l, bounds.t, image, z);
                        }
                        slideScreen->Unlock();
                    }
                }
                Field();
                if (!partial)
                {
                    open = 0;
                    shown = 0;
                    if (backup)
                    {
                        delete backup;
                        backup = 0;
                    }
                }
            }
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x406656
inline void Field()
{
    return;
}
struct SlidePanel;
struct SlideCanvas;
struct SlideRect
{
    void Screen(SlidePanel *);
    void Image(SlideCanvas *);
    int l, t, r, b;
    void L(int n)
    {
        l = n;
        return;
    }
    void T(int n)
    {
        t = n;
        return;
    }
    void R(int n)
    {
        r = n;
        return;
    }
    void B(int n)
    {
        b = n;
        return;
    }
};
struct SlideCanvas
{
    int pad[2], w, h;
    SlideCanvas *Save(SlideRect);
    int more[4];
    SlideRect rect;
    SlideRect Bounds()
    {
        return rect;
    }
    void Stretch(SlideRect, SlideCanvas *, SlideRect);
    void Blit(int, int, SlideCanvas *, SlideRect);
};
struct SlidePanel;
struct SlideScreen
{
    int pad;
    SlidePanel *mode;
    SlideCanvas *Lock(void *);
    void Unlock();
};
extern "C"
{
    extern SlideScreen *slideScreen;
    int boxMagnitude(int);
    void slidePrepare(SlideCanvas *);
    __declspec(dllimport) unsigned __stdcall GetTickCount();
}
struct SlidePanel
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
    virtual void Redraw(int);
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
    virtual void Position(int, int);
    virtual void Size(int, int, int);
    int open, shown, store;
    SlideCanvas *backup;
    SlideRect bounds;
    int unused[2], style, spare;
    SlidePanel *child;
    int extra;
    SlidePanel *next;
    char pad[68];
    SlideCanvas *source, *image;
    int flags, gap, partial, gap2, skip;
    char rest0[16];
    SlideRect anchor;
    char rest1[16];
    SlideRect box;
    int steps;
    SlideRect Bounds()
    {
        return bounds;
    }
    int Hidden()
    {
        return style & 2 ? 1 : 0;
    }
    void Repaint(int);
};
inline void SlideRect::Screen(SlidePanel *s)
{
    *this = (s - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->bounds;
    return;
}
inline void SlideRect::Image(SlideCanvas *s)
{
    *this = (s - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)->rect;
    return;
}
void SlidePanel::Repaint(int paint)
{
    SlidePanel *a;
    SlideCanvas *b;
    SlideRect c, d, e;
    SlideCanvas *f;
    SlideRect g;
    int h, i;
    SlideCanvas *j;
    SlideRect k;
    {
        struct
        {
            int left[18];
            SlideCanvas *thumb;
            int extent[4];
        } l;
        if (Hidden())
            return;
        if (paint)
        {
            switch (gap)
            {
            case 5:
            case 6:
            case 7:
                e.l = e.t = e.r = e.b = 0;
                Field();
                c.l = c.t = c.r = c.b = 0;
                Field();
                Field();
                {
                    d.Screen(slideScreen->mode);
                }
                e.l = 0;
                Field();
                Field();
                l.left[16] = image->w;
                e.r = l.left[16];
                Field();
                e.t = 0;
                Field();
                Field();
                l.left[15] = image->h;
                e.b = l.left[15];
                Field();
                if (flags & 1)
                {
                    Field();
                    Field();
                    l.left[14] = d.r + 1 - image->w;
                    c.l = l.left[14];
                    Field();
                    Field();
                    l.left[13] = d.r;
                    c.r = l.left[13];
                    Field();
                    Field();
                    l.left[12] = box.t;
                    c.t = l.left[12];
                    Field();
                    Field();
                    l.left[11] = box.b;
                    c.b = l.left[11];
                    Field();
                }
                else if (flags & 2)
                {
                    c.l = 0;
                    Field();
                    Field();
                    l.left[10] = image->w;
                    c.r = l.left[10];
                    Field();
                    Field();
                    l.left[9] = box.t;
                    c.t = l.left[9];
                    Field();
                    Field();
                    l.left[8] = box.b;
                    c.b = l.left[8];
                    Field();
                }
                else if (flags & 4)
                {
                    Field();
                    l.left[7] = box.l;
                    c.l = l.left[7];
                    Field();
                    Field();
                    l.left[6] = box.r;
                    c.r = l.left[6];
                    Field();
                    c.t = 0;
                    Field();
                    Field();
                    l.left[5] = image->h;
                    c.b = l.left[5];
                    Field();
                }
                else
                {
                    Field();
                    l.left[4] = box.l;
                    c.l = l.left[4];
                    Field();
                    Field();
                    l.left[3] = box.r;
                    c.r = l.left[3];
                    Field();
                    Field();
                    Field();
                    l.left[2] = d.b - image->h + 1;
                    c.t = l.left[2];
                    Field();
                    Field();
                    l.left[1] = d.b;
                    c.b = l.left[1];
                    Field();
                }
                b = slideScreen->Lock(this);
                slidePrepare(b);
                b->Stretch(c, image, e);
                slideScreen->Unlock();
                open = 1;
                shown = 1;
                break;
            case 3:
                Field();
                if (!partial)
                {
                    f = slideScreen->Lock(this);
                    slidePrepare(f);
                    {
                        g.Image(image);
                    }
                    if (flags & 2)
                    {
                        Field();
                        l.left[0] = boxMagnitude(g.r - g.l) - 5;
                        g.l = l.left[0];
                        Field();
                        i = anchor.l;
                        Field();
                        h = anchor.t;
                        Field();
                    }
                    else if (flags & 1)
                    {
                        g.r = 6;
                        Field();
                        Field();
                        i = bounds.l;
                        Field();
                        Field();
                        h = bounds.t;
                        Field();
                    }
                    else if (flags & 4)
                    {
                        Field();
                        l.left[17] = boxMagnitude(g.b - g.t) - 5;
                        g.t = l.left[17];
                        Field();
                        i = anchor.l;
                        Field();
                        h = anchor.t;
                        Field();
                    }
                    else
                    {
                        g.b = 6;
                        Field();
                        Field();
                        i = bounds.l;
                        Field();
                        Field();
                        h = bounds.t;
                        Field();
                    }
                    f->Blit(i, h, image, g);
                    slideScreen->Unlock();
                    open = 1;
                    shown = 1;
                    return;
                }
            case 9:
                j = slideScreen->Lock(this);
                slidePrepare(j);
                {
                    l.thumb = image;
                    k = l.thumb->rect;
                    Field();
                }
                if (flags & 2)
                {
                    Field();
                    l.extent[0] = boxMagnitude(k.r - k.l) + 1 - skip;
                    k.l = l.extent[0];
                    Field();
                    Field();
                    Field();
                    j->Blit(box.l, box.t, image, k);
                }
                else if (flags & 1)
                {
                    l.extent[2] = skip;
                    k.r = l.extent[2];
                    Field();
                    Field();
                    Field();
                    Field();
                    Field();
                    j->Blit(bounds.l, bounds.t, image, k);
                }
                else if (flags & 4)
                {
                    Field();
                    l.extent[1] = boxMagnitude(k.b - k.t) + 1 - skip;
                    k.t = l.extent[1];
                    Field();
                    Field();
                    Field();
                    j->Blit(box.l, box.t, image, k);
                }
                else
                {
                    l.extent[3] = skip;
                    k.b = l.extent[3];
                    Field();
                    Field();
                    Field();
                    Field();
                    Field();
                    j->Blit(bounds.l, bounds.t, image, k);
                }
                slideScreen->Unlock();
                open = 1;
                shown = 1;
                break;
            default:
                return;
            }
            Field();
            a = child;
            while (a)
            {
                a->Redraw(paint);
                Field();
                a = a->next;
            }
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x45caf8
inline void Field()
{
    return;
}
struct DisplayDriver
{
    char pad[0x1a5e];
    int depth;
    char rest[44];
    DisplayDriver();
    int Init(int, int, int, int);
    int Version(unsigned *, unsigned *, unsigned *);
    int Test(int, int, int, int, int);
    int Open(int *, int);
};
struct DisplayIni
{
    char pad[49], sound[200];
    int size;
    char gap[52];
    int mode;
    void SetSize(char n)
    {
        if (n > 0 && n <= 8)
            size = n;
        return;
    }
    void SetMode(int n)
    {
        if (n >= 0 && n <= 3)
            mode = n - 0 - 0 - 0 - 0;
        return;
    }
};
extern "C"
{
    __declspec(dllimport) int __stdcall LoadIconA(int, int);
    __declspec(dllimport) int __stdcall LoadCursorA(int, int);
    __declspec(dllimport) int __stdcall GetStockObject(int);
    __declspec(dllimport) int __stdcall RegisterClassA(int);
    __declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
    __declspec(dllimport) int __stdcall GetSystemMetrics(int);
    __declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);
    __declspec(dllimport) int __stdcall ShowWindow(int, int);
    __declspec(dllimport) int __stdcall UpdateWindow(int);
    __declspec(dllimport) int __stdcall RegOpenKeyExA(int, int, int, int, int);
    __declspec(dllimport) int __stdcall RegSetValueExA(int, int, int, int, int, int);
    __declspec(dllimport) int __stdcall RegCloseKey(int);
    __declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
    __declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
    extern int displayWndProc;
    extern int displayMenu;
    extern int displayClass;
    extern int displayTitle;
    extern int displayName;
    extern int rsxPath;
    extern int rsxDevice;
    extern int displayWindow;
    extern int displayInstance;
    extern DisplayIni *displayIni;
    extern DisplayDriver *displayDriver;
    extern int displayMode;
    extern int displayValid;
    extern int displayRequired;
    extern int displayCheck(int);
    extern int displayStop(int);
    extern int displayFail();
    extern int displayFinish(int, char);
    int StartDisplay(int instance, int show, char size)
    {
        int a;
        unsigned b;
        int c;
        char d;
        int e;
        int f[10];
        int g, h;
        unsigned i;
        int j;
        unsigned k;
        int l, m, n;
        char *o;
        {
            int x, y;
            {
                char aTitle[256];
                {
                    char msg[256];
                    h = 0;
                    d = 0;
                    f[0] = 11;
                    f[1] = (int)&displayWndProc;
                    f[2] = 0;
                    f[3] = 0;
                    f[4] = instance;
                    f[5] = LoadIconA(instance, 20000);
                    f[6] = LoadCursorA(0, 0x7f00);
                    f[7] = GetStockObject(4);
                    f[8] = (int)&displayMenu;
                    f[9] = (int)&displayClass;
                    RegisterClassA((int)f);
                    a = CreateWindowExA(0, (int)&displayName, (int)&displayTitle, 0x800b0000, 0, 0, 1, 1, 0, 0,
                                        instance, 0);
                    if (!a)
                        return h;
                    displayWindow = a;
                    displayInstance = instance;
                    n = displayCheck(a);
                    if (n != 1)
                        return 0;
                    e = GetSystemMetrics(16);
                    g = GetSystemMetrics(17);
                    SetWindowPos(displayWindow, 0, 0, 0, e, g, 4);
                    ShowWindow(a, show);
                    UpdateWindow(a);
                    Field();
                    o = displayIni->sound;
                    if (*o)
                    {
                        x = RegOpenKeyExA(0x80000002, (int)&rsxPath, 0, 0xf003f, (int)&y);
                        if (!x)
                        {
                            x = RegSetValueExA(y, (int)&rsxDevice, 0, 1, (int)o, 4);
                            RegCloseKey((int)&y);
                        }
                    }
                    displayDriver = new DisplayDriver;
                    switch (displayMode)
                    {
                    case 1:
                        j = 16;
                        l = 1;
                        break;
                    case 2:;
                    default:
                        j = 1;
                        l = 1;
                        break;
                    }
                    m = displayDriver->Init(a, j, l, 17);
                    if (m)
                    {
                        displayStop(a);
                        return h;
                    }
                    k = 0;
                    b = 0;
                    i = 0x20000000;
                    m = displayDriver->Version(&i, &k, &b);
                    if (!m && k >= 0x200000)
                        displayValid = 1;
                    if (m || (displayMode == 1 && k < 0x200000))
                    {
                        if (displayRequired == 1)
                        {
                            LoadStringA(displayInstance, 0x3e8a, (int)msg, 256);
                            LoadStringA(displayInstance, 0x3e89, (int)aTitle, 256);
                            MessageBoxA(a, (int)msg, (int)aTitle, 48);
                            displayFail();
                            return 0;
                        }
                        displayMode = 3;
                        displayValid = 0;
                        if (size > 6)
                        {
                            size = 6;
                            displayIni->SetSize(size);
                        }
                        displayIni->SetMode(displayMode);
                    }
                    switch (size)
                    {
                    case 25:
                        m = displayDriver->Test(1600, 1200, 32, 0, 0);
                        if (!m)
                            break;
                        size = 24;
                    case 24:
                        m = displayDriver->Test(1600, 1200, 24, 0, 0);
                        if (!m)
                            break;
                        size = 23;
                    case 23:
                        m = displayDriver->Test(1600, 1200, 16, 0, 0);
                        if (!m)
                            break;
                        size = 22;
                    case 22:
                        m = displayDriver->Test(1600, 1200, 15, 0, 0);
                        if (!m)
                            break;
                        size = 20;
                    case 20:
                        m = displayDriver->Test(1280, 1024, 32, 0, 0);
                        if (!m)
                            break;
                        size = 19;
                    case 19:
                        m = displayDriver->Test(1280, 1024, 24, 0, 0);
                        if (!m)
                            break;
                        size = 18;
                    case 18:
                        m = displayDriver->Test(1280, 1024, 16, 0, 0);
                        if (!m)
                            break;
                        size = 17;
                    case 17:
                        m = displayDriver->Test(1280, 1024, 15, 0, 0);
                        if (!m)
                            break;
                        size = 15;
                    case 15:
                        m = displayDriver->Test(1024, 768, 32, 0, 0);
                        if (!m)
                            break;
                        size = 14;
                    case 14:
                        m = displayDriver->Test(1024, 768, 24, 0, 0);
                        if (!m)
                            break;
                        size = 13;
                    case 13:
                        m = displayDriver->Test(1024, 768, 16, 0, 0);
                        if (!m)
                            break;
                        size = 12;
                    case 12:
                        m = displayDriver->Test(1024, 768, 15, 0, 0);
                        if (!m)
                            break;
                        size = 10;
                    case 10:
                        m = displayDriver->Test(800, 600, 32, 0, 0);
                        if (!m)
                            break;
                        size = 9;
                    case 9:
                        m = displayDriver->Test(800, 600, 24, 0, 0);
                        if (!m)
                            break;
                        size = 8;
                    case 8:
                        m = displayDriver->Test(800, 600, 16, 0, 0);
                        if (!m)
                            break;
                        size = 7;
                    case 7:
                        m = displayDriver->Test(800, 600, 15, 0, 0);
                        if (!m)
                            break;
                        size = 6;
                    default:
                        m = displayDriver->Test(640, 480, 16, 0, 0);
                        size = 6;
                        break;
                    }
                    if (m)
                    {
                        displayStop(a);
                        return h;
                    }
                    c = 0;
                    m = displayDriver->Open(&c, 17);
                    if (m)
                    {
                        displayStop(a);
                        return h;
                    }
                    Field();
                    if (displayDriver->depth == 15)
                        d = 1;
                    h = displayFinish(c, d);
                    return h;
                }
            }
        }
    }
}
#endif
