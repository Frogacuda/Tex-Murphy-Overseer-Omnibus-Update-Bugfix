#pragma pack(1)
#if RETAIL_ROUTINE == 0x4609bc
extern "C"
{
    extern volatile int ignoreWindow;
    extern int windowRank, windowMode;
    extern char excluded[], preferred[];
    int CheckTitle(char *, char *);
    __declspec(dllimport) int __stdcall GetDlgItem(int, int);
    __declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
    __declspec(dllimport) int __stdcall IsWindow(int);
    __declspec(dllimport) int __stdcall IsWindowVisible(int);
    __declspec(dllimport) int __stdcall GetWindowTextA(int, char *, int);
}
extern "C" int __stdcall ListWindow(int w, int parent)
{
    struct
    {
        int n, slot, handle;
        char prefix, title[127];
        int list, dlg;
    } f;
    f.dlg = parent;
    if (ignoreWindow * 1 != w && f.dlg != w)
    {
        f.list = GetDlgItem(f.dlg, 0xabe);
        f.n = SendMessageA(f.list, 0x18b, 0, 0);
        while (f.n > 0)
        {
            f.handle = SendMessageA(f.list, 0x199, f.n - 1, 0);
            if (f.handle == -1 || !IsWindow(f.handle))
            {
                SendMessageA(f.list, 0x182, f.n - 1, 0);
                f.n--;
                continue;
            }
            if (f.handle == w)
                return 1;
            f.n--;
        }
        GetWindowTextA(w, f.title, 127);
        if (*f.title)
        {
            if (CheckTitle(f.title, excluded))
            {
                return 1;
            }
            else
            {
                if (CheckTitle(f.title, preferred))
                {
                    f.prefix = 98;
                    if (windowRank < 1)
                        windowRank = 1;
                }
                else
                {
                    if (windowMode < 3 && !IsWindowVisible(w))
                        return 1;
                    if (windowRank < 0)
                        windowRank = 0;
                    f.prefix = 111;
                }
                f.slot = SendMessageA(f.list, 0x180, 0, (int)&f.prefix);
                SendMessageA(f.list, 0x19a, f.slot, w);
            }
        }
    }
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x4890e6
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
};
struct Palette
{
    char rgb[48];
};
struct Shade
{
    int value;
};
struct Ink
{
    char rgb[3];
};
struct LabelSource
{
    char gap[80];
    Palette palette;
};
struct LabelCanvas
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
    virtual void Color(Shade *, Ink);
    char pad[72];
    int x, y, unused, fill;
    char gap[12];
    int font;
    char more[36];
    int color;
    void Mode(int, int);
    void Clip(Rect);
    void Text(char *, int);
};
struct LabelData
{
    LabelSource *source;
    LabelCanvas *c;
    Rect box;
    int gap[2], id, unused, color;
};
struct LabelPalette
{
    Shade *Find(Shade *, int);
};
struct LabelStore
{
    void Get(int, char *);
};
extern "C"
{
    extern LabelPalette *labelPalette;
    extern int labelFont;
}
struct XY
{
    int x, y;
};
struct LabelPanel
{
    int visible;
    char gap[156];
    LabelStore *store;
    void Draw(LabelData *);
};
void LabelPanel::Draw(LabelData *p)
{
    LabelCanvas *a;
    int b;
    char c[512];
    Palette d;
    int e;
    Palette f;
    Shade g, h;
    XY i;
    int j;
    LabelSource *k;
    int l;
    XY m;
    struct
    {
        int x, y, px, py;
    } n;
    Field();
    if (visible)
    {
        a = p->c;
        e = labelFont;
        k = p->source;
        f = k->palette;
        Field();
        d = f;
        a->Color(&g, *(Ink *)&d);
        a->Mode(0, -1);
        l = a->fill;
        a->fill = 1;
        Field();
        a->Clip(p->box);
        j = labelPalette->Find(&h, p->color)->value;
        a->color = j;
        Field();
        Field();
        Field();
        n.y = p->box.t;
        n.x = p->box.l + 2;
        n.py = a->y;
        n.px = a->x;
        m.x = n.px;
        m.y = n.py;
        Field();
        a->x = n.x;
        a->y = n.y;
        i = m;
        Field();
        store->Get(p->id, c);
        Field();
        b = a->font;
        a->font = e;
        Field();
        a->Text(c, 0);
        a->font = b;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x425561
inline void Field()
{
    return;
}
struct Link
{
    char pad[2], id, key, gap, group, rest[3];
};
struct Catalog
{
    short count, start;
};
extern "C"
{
    extern char flagState[], indexMap[], *groupMap[], flagMode, slotA, slotB, emptyGroup[], availability[], flagCurrent;
    extern Link linkMap[];
    void RefreshFlags();
}
struct FillPanel
{
    char pad[210];
    int choice, limit;
    char gap[48];
    char old;
    void Set(int, int);
    void Select(int);
    void Fill();
};
void FillPanel::Fill()
{
    struct
    {
        int temp, id;
        char *list;
        int i, j;
        Catalog *cat;
        int n;
        short *entry;
    } f;
    RefreshFlags();
    Field();
    if ((flagMode & 3) == 1)
    {
        slotA = 34;
        slotB = 34;
    }
    else
    {
        slotA = 10;
        slotB = 10;
    }
    Field();
    f.cat = (Catalog *)(flagState + 0x10fb);
    f.n = f.cat->count;
    f.id = f.cat->start;
    f.n -= f.id - 0;
    f.entry = &((short *)((char *)f.cat + 10))[f.id];
    if (limit < f.n)
        f.n = limit;
    for (f.i = 0; f.n + 0 > f.i; f.i++, f.entry++)
        Set(f.i, indexMap[*f.entry]);
    for (; limit > f.i; f.i++)
        Set(f.i, -1);
    Select(choice);
    if (choice >= 0)
        f.list = groupMap[linkMap[choice].group];
    else
        f.list = emptyGroup;
    f.i = 6;
    for (f.j = 0; f.j < 6; f.j++)
    {
        f.id = *f.list++;
        if (f.id != 255)
        {
            Field();
            if (availability[linkMap[f.id].key] == 1)
            {
                f.temp = f.i;
                f.i++;
                Set(f.temp, f.id);
            }
        }
        else
            break;
    }
    for (; f.i < 12; f.i++)
        Set(f.i, -1);
    old = flagCurrent;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ef247
inline void Field()
{
    return;
}
struct ViewConfig
{
    char pad[333];
    int mode;
};
extern "C"
{
    extern ViewConfig *viewConfig;
    extern float viewLimit, viewCenter, viewSize, viewUnit;
}
struct ViewPort
{
    void Setup(float, float, float, float, float);
    void Update();
    void Get(int *, int *, int *, int *);
};
struct DisplayPort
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
    virtual void Wide(int);
    virtual void Narrow(int);
    virtual void Set(int, int, int, int);
};
struct ViewControl
{
    char pad[272];
    DisplayPort *display;
    ViewPort *view;
    char more[0x970 - 0x118];
    int x, y, w, h;
    int Resize(int, int, int, int);
};
int ViewControl::Resize(int l, int t, int width, int height)
{
    struct
    {
        float ratio, b;
        int q, r, s;
        float a, angle;
        int u;
    } f;
    f.a = width;
    f.b = height;
    f.ratio = f.b / f.a;
    f.angle = 1.0472f;
    if (f.ratio > viewLimit)
        f.angle = 1.309f;
    x = l;
    y = t;
    w = width;
    h = height;
    Field();
    if (viewConfig->mode == 2)
        view->Setup(f.b / viewSize - viewUnit, f.a / viewSize - viewUnit, f.b / viewCenter + l, f.a / viewCenter + t,
                    f.angle);
    else
        view->Setup(f.b, f.a, l, t, f.angle);
    if (display)
    {
        view->Update();
        view->Get(&f.s, &f.r, &f.u, &f.q);
        display->Set(f.s, f.r, f.u, f.q);
        Field();
        display->Wide(viewConfig->mode == 2);
        Field();
        display->Narrow(viewConfig->mode == 1);
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x43c8a4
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
extern "C" int hintDx, hintDy, hintW, hintH;
struct HintPanel
{
    char pad[20];
    volatile int x, y;
    char gap[116];
    int mode;
    char more[44];
    int anchor;
    char rest[64];
    volatile int offset;
    char tail[20];
    Rect box;
    void Setup();
};
void HintPanel::Setup()
{
    int a;
    Rect b, c;
    Field();
    if (mode == 8)
    {
        Field();
        a = anchor + hintDx;
        Field();
        Field();
        Field();
        Field();
        b.Set(a, (y - 0) + offset + hintDy, hintW + a, (y - 0) + offset + (hintDy * 1) + (hintH + 0));
        box = b;
    }
    else
    {
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c.Set(x + hintDx, (y - 0) + offset + hintDy, x + hintW + hintDx, (y - 0) + offset + (hintDy * 1) + (hintH + 0));
        box = c;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48de37
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Dot
{
    short x;
    const short y;
    char pad;
    unsigned char flags;
    int color;
};
struct DotCanvas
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
    virtual void Color(int *, int, int, int);
    char pad[72];
    int x, y;
    char gap[60];
    int color;
    void Plot(int *);
    int *Read(int *);
};
struct DotHost
{
    DotCanvas *Begin(int);
    void End();
};
extern "C" DotHost *dotHost;
struct DotPanel
{
    char pad[20];
    int x;
    const int y;
    char gap[0x105 - 28];
    DotCanvas *canvas;
    char more[0x329 - 0x109 - 290];
    Dot dots[30];
    void Highlight();
};
void DotPanel::Highlight()
{
    Dot *a;
    DotCanvas *b;
    int c, d, e;
    Point f;
    int g, h;
    Point i;
    int j;
    Point k;
    struct
    {
        DotCanvas *s;
        int x, y, px, py;
    } l;
    Point m;
    struct
    {
        int x, y, px, py;
    } n;
    b = dotHost->Begin(0);
    a = dots;
    canvas->Color(&d, 255, 255, 255);
    b->Color(&e, 255, 255, 255);
    for (c = 0; c < 30; c++)
    {
        if ((a->flags & 1) && a->x >= 0 && a->x <= 639)
        {
            l.y = a->y;
            l.x = a->x;
            l.s = canvas;
            l.py = l.s->y;
            l.px = l.s->x;
            k.x = l.px;
            k.y = l.py;
            Field();
            l.s->x = l.x;
            l.s->y = l.y;
            f = k;
            Field();
            a->color = *canvas->Read(&g);
            a->flags |= 8;
            canvas->Plot(&h);
            Field();
            Field();
            Field();
            Field();
            n.y = (y - 0) + a->y;
            n.x = (x - 0) + a->x;
            n.py = b->y;
            n.px = b->x;
            m.x = n.px;
            m.y = n.py;
            Field();
            b->x = n.x;
            b->y = n.y;
            i = m;
            Field();
            b->Plot(&j);
        }
        else
            a->flags &= ~8;
        a++;
    }
    dotHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47e732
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
struct XY
{
    int x, y;
};
struct ButtonImage
{
    int pad[3], height;
    void Draw(int, int, ButtonImage *, Rect);
};
extern "C"
{
    int boxMagnitude(int);
    void ButtonSetup(ButtonImage *);
}
struct ImageButton
{
    char pad[20];
    Rect box;
    char extra[104];
    ButtonImage *normal, *down;
    int more[2], frames;
    void Render(char, ButtonImage *, int, int);
};
void ImageButton::Render(char state, ButtonImage *dst, int x, int y)
{
    XY a;
    Rect b, c;
    XY d;
    Field();
    Field();
    Field();
    Field();
    b.Set(0, 0, boxMagnitude(box.r - box.l), boxMagnitude(box.b - box.t));
    a.x = a.y = 0;
    Field();
    ButtonSetup(dst);
    if (state == 4)
        dst->Draw(x, y, normal, b);
    else if (state == 2)
    {
        if (down)
            dst->Draw(x, y, down, b);
        else if (frames > 1)
        {
            a.x = 0;
            Field();
            Field();
            Field();
            a.y = normal->height - (boxMagnitude(box.b - box.t) + 1);
            d = a;
            b.l += d.x;
            b.t += d.y;
            b.r += d.x;
            b.b += d.y;
            c = b;
            Field();
            dst->Draw(x, y, normal, b);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x45440b
struct TextFace
{
    char pad[19];
    short height;
    int Width(char *);
};
struct Names
{
    void Get(int, char *, int);
};
extern "C" Names *labelNames;
struct Shade
{
    unsigned value;
};
struct Window;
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
    virtual void v7();
    virtual void v8();
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    int unused2;
    TextFace *face;
    char tail[0x6c];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(int, int, char *);
};
inline void Field()
{
    return;
}
struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct NamePanel
{
    char pad[20];
    int x, y;
    char gap[0x196 - 28];
    TextFace *face;
    char more[0xc9f - 0x19a];
    char flags;
    int l, t, r, b;
    char tail[32], name[64];
    void Paint();
};
void NamePanel::Paint()
{
    char a[40];
    Canvas *c;
    Shade d, e;
    int f, g, h;
    TextFace *i;
    int j;
    labelNames->Get(70, a, 40);
    l = 110;
    Field();
    t = 97;
    Field();
    Field();
    f = l + face->Width(a);
    r = f;
    Field();
    Field();
    g = face->height + t;
    b = g;
    Field();
    c = graphicsWinMan->BeginPaint(0);
    h = c->Color(&d, 252, 0, 252)->value;
    c->ink = h;
    Field();
    j = c->blend;
    c->blend = 1;
    c->Mode(c->pen, -1);
    Field();
    i = face;
    c->face = i;
    Field();
    c->Color(&e, 208, 208, 208);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    c->Text(x + l, y + t, a);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    c->Text(x + r + 5, y + t, name);
    graphicsWinMan->EndPaint();
    flags |= 2;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x438609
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
            if (vl < vr + 0)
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
    void SetOther(int vl, int vt, int vr, int vb)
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
extern "C" int hoverDx, hoverDy, hoverW, hoverH;
struct HoverPanel
{
    char pad[20];
    volatile int x, y;
    char gap[116];
    int mode;
    char more[68];
    int anchor;
    char rest[64];
    volatile int offset;
    char tail[20];
    Rect box;
    void Setup();
};
void HoverPanel::Setup()
{
    int a;
    Rect b, c;
    Field();
    if (mode == 8)
    {
        Field();
        Field();
        Field();
        a = x + hoverDx - (anchor - 110);
        Field();
        Field();
        Field();
        Field();
        b.Set(a, (y - 0) + offset + hoverDy, hoverW + a, (y - 0) + offset + hoverDy + hoverH);
        box = b;
    }
    else
    {
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c.SetOther(x + hoverDx, (y - 0) + offset + hoverDy, x + hoverW + hoverDx, (y - 0) + offset + hoverDy + hoverH);
        box = c;
    }
    return;
}
#endif
