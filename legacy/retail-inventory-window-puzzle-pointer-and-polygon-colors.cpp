#pragma pack(1)
#if RETAIL_ROUTINE == 0x411a66
inline void Field()
{
    return;
}
struct PuzzleOffset
{
    char x, y;
};
extern "C"
{
    int boxMagnitude(int);
    extern char codeSolved;
    extern PuzzleOffset puzzleOffsets[];
}
struct TipPoint
{
    int x, y;
    TipPoint()
    {
        x = y = 0;
        return;
    }
    TipPoint(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
// clang-format off
struct TipRect{int l,t,r,b;TipRect(int,int,int,int,int);TipRect(TipRect&v,TipPoint p){Size(v.l+p.x,v.t+p.y,v.r+p.x,v.b+p.y);return;}void Size(int vl,int vt,int vr,int vb){if(1){if(vl-0-0<vr){l=vl;r=vr;}else{l=vr;r=vl;}if(vt-0-0<vb){t=vt;b=vb;}else{t=vb;b=vt;}}else{l=vl;r=vr;t=vt;b=vb;}return;}TipRect Shift(TipPoint p){return TipRect(l+p.x,t+p.y,r+p.x,b+p.y,1);}};
// clang-format on
struct PuzzleInk
{
    int value;
};
struct PuzzleRGB
{
    char r, g, b;
};
struct PuzzlePort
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
    virtual PuzzleInk RGB(int, int, int);
    char pad[90];
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int gap, font;
    char spare[108];
    int key;
    void Blit(int, int, PuzzlePort *, TipRect);
    void Mode(int, int);
    void Blend()
    {
        int a = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Key(int n)
    {
        key = n;
        return;
    }
    void Font(int n)
    {
        font = n;
        return;
    }
};
struct PuzzleTip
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
    virtual void Refresh(TipRect);
    char pad[253];
    PuzzlePort *port;
    char gap[982];
    int state;
    char space[20];
    PuzzlePort *icons;
    TipRect icon;
    PuzzlePort *hand;
    TipRect shape;
    int frame;
    char more[93];
    PuzzlePort *backup;
    TipRect saved;
    TipPoint origin;
    int Index(int, int);
    void Finish(int);
    void Update(int, int, int);
};
void PuzzleTip::Update(int x, int y, int flags)
{
    int a;
    TipPoint c(x, y);
    TipPoint b;
    if (flags & 1)
    {
        Field();
        if (boxMagnitude(saved.r - saved.l) + 1 > 1)
        {
            port->Blit(origin.x, origin.y, backup, saved);
            Refresh(saved.Shift(origin));
        }
    }
    if (!(flags & 2))
        return;
    port->Key(port->RGB(252, 0, 252).value);
    port->Blend();
    if (state < 0)
    {
        a = Index(x, y);
        c.x -= - -puzzleOffsets[a].x;
        c.y -= - -puzzleOffsets[a].y;
        backup->Blit(0, 0, port, icon.Shift(c));
        b.y = a * 49;
        port->Blit(c.x, c.y, icons, TipRect(icon, b));
        Refresh(icon.Shift(c));
        saved = icon;
    }
    else
    {
        Field();
        TipPoint d(0, (boxMagnitude(shape.b - shape.t) + 1) * frame);
        c.x -= 4;
        c.y -= 4;
        backup->Blit(0, 0, port, TipRect(shape, c));
        port->Blit(c.x, c.y, hand, shape.Shift(d));
        Refresh(TipRect(shape, c));
        saved = shape;
    }
    origin = c;
    if (x >= 216 && x <= 230 && y >= 176 && y <= 190)
    {
        codeSolved = 1;
        Field();
        Finish(0);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a9524
inline void Field()
{
    return;
}
struct AttrVertex
{
    int x, y, z, r, g, b;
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
    extern AttrVertex attrBuffer[];
    extern char clipParity[];
}
struct AttrCanvas
{
    int pad[8];
    ClipFrame frame;
    ClipFrame Bounds()
    {
        return frame;
    }
    int Cross(int, int, int, int, int);
    int Polygon(int, AttrVertex *, AttrVertex *, int);
};
int AttrCanvas::Polygon(int count, AttrVertex *in, AttrVertex *result, int colors)
{
    AttrVertex *a;
    int b, c, d;
    AttrVertex *e, *f;
    int h, j, g;
    int i, k, l;
    AttrVertex *m;
    int n, o;
    {
        int cA;
        AttrVertex *cB;
        int cC, cD, cE;
        const int cF = 1;
        int cG, cH;
        h = 2;
        j = 4;
        g = 8;
        cC = 0;
        cH = 15;
        l = 0;
        cD = Bounds().L() << 16;
        d = Bounds().R() << 16;
        i = Bounds().T() << 16;
        c = Bounds().B() << 16;
        for (m = in, cA = 0; cA - 0 - 0 < count; cA++, m++)
        {
            b = 0;
            if (m->x < cD)
                b |= cF;
            if (m->x > d)
                b |= 2;
            if (m->y < i)
                b |= 4;
            if (m->y > c)
                b |= 8;
            cC |= b;
            cH &= b;
        }
        if (cH)
            return 0;
        if (!cC)
            return -1;
        m = in;
        if (clipParity[cC] & 1)
        {
            cB = result;
            f = attrBuffer;
        }
        else
        {
            cB = attrBuffer;
            f = result;
        }
        if (cC & 1)
        {
            a = m + count - 1;
            e = m;
            m = cB;
            if (a->x < cD)
                k = 1;
            else
                k = 0;
            for (cA = 0; cA - 0 - 0 < count; cA++, a = e, e++, k >>= 1)
            {
                k |= (e->x < cD) << 1;
                if (!k || k == 2)
                {
                    *cB = *a;
                    cB++;
                }
                if (k == 1 || k == 2)
                {
                    n = a->x;
                    o = e->x;
                    cB->x = cD;
                    cB->y = Cross(cD, n, o, a->y, e->y);
                    cB->z = Cross(cD, n, o, a->z, e->z);
                    if (colors)
                    {
                        cB->r = Cross(cD, n, o, a->r, e->r);
                        cB->g = Cross(cD, n, o, a->g, e->g);
                        cB->b = Cross(cD, n, o, a->b, e->b);
                    }
                    cB++;
                }
            }
            count = cB - m;
            if (!count)
                return 0;
            cB = f;
            f = m;
        }
        cC >>= 1;
        if (!cC)
            return count;
        if (cC & 1)
        {
            a = m + count - 1;
            e = m;
            m = cB;
            if (a->x > d)
                k = 1;
            else
                k = 0;
            for (cA = 0; cA - 0 - 0 < count; cA++, a = e, e++, k >>= 1)
            {
                k |= (e->x > d) << 1;
                if (!k || k == 2)
                {
                    *cB = *a;
                    cB++;
                }
                if (k == 1 || k == 2)
                {
                    n = a->x;
                    o = e->x;
                    cB->x = d;
                    cB->y = Cross(d, n, o, a->y, e->y);
                    cB->z = Cross(d, n, o, a->z, e->z);
                    if (colors)
                    {
                        cB->r = Cross(d, n, o, a->r, e->r);
                        cB->g = Cross(d, n, o, a->g, e->g);
                        cB->b = Cross(d, n, o, a->b, e->b);
                    }
                    cB++;
                }
            }
            count = cB - m;
            if (!count)
                return 0;
            cB = f;
            f = m;
        }
        cC >>= 1;
        if (!cC)
            return count;
        if (cC & 1)
        {
            a = m + count - 1;
            e = m;
            m = cB;
            if (a->y < i)
                k = 1;
            else
                k = 0;
            for (cA = 0; cA - 0 - 0 < count; cA++, a = e, e++, k >>= 1)
            {
                k |= (e->y < i) << 1;
                if (!k || k == 2)
                {
                    *cB = *a;
                    cB++;
                }
                if (k == 1 || k == 2)
                {
                    cE = a->y;
                    cG = e->y;
                    cB->y = i;
                    cB->x = Cross(i, cE, cG, a->x, e->x);
                    cB->z = Cross(i, cE, cG, a->z, e->z);
                    if (colors)
                    {
                        cB->r = Cross(i, cE, cG, a->r, e->r);
                        cB->g = Cross(i, cE, cG, a->g, e->g);
                        cB->b = Cross(i, cE, cG, a->b, e->b);
                    }
                    cB++;
                }
            }
            count = cB - m;
            if (!count)
                return 0;
            cB = f;
            f = m;
        }
        cC >>= 1;
        if (!cC)
            return count;
        if (cC & 1)
        {
            a = m + count - 1;
            e = m;
            m = cB;
            if (a->y > c)
                k = 1;
            else
                k = 0;
            for (cA = 0; cA - 0 - 0 < count; cA++, a = e, e++, k >>= 1)
            {
                k |= (e->y > c) << 1;
                if (!k || k == 2)
                {
                    *cB = *a;
                    cB++;
                }
                if (k == 1 || k == 2)
                {
                    cE = a->y;
                    cG = e->y;
                    cB->y = c;
                    cB->x = Cross(c, cE, cG, a->x, e->x);
                    cB->z = Cross(c, cE, cG, a->z, e->z);
                    if (colors)
                    {
                        cB->r = Cross(c, cE, cG, a->r, e->r);
                        cB->g = Cross(c, cE, cG, a->g, e->g);
                        cB->b = Cross(c, cE, cG, a->b, e->b);
                    }
                    cB++;
                }
            }
            count = cB - m;
            if (!count)
                return 0;
            cB = f;
            f = m;
        }
        return count;
    }
}
#endif

#if RETAIL_ROUTINE == 0x43a550
inline void Field()
{
    return;
}
struct MenuPoint
{
    int x, y;
    MenuPoint();
    MenuPoint(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
    void Set(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct InvPort;
struct MenuWindow
{
    virtual void Run();
    char pad[16];
    int x, y;
    char gap[104];
    InvPort *port;
    int more[2], type, partial;
    char rest[80];
    MenuWindow(void *, int, char *, int, int, int);
    ~MenuWindow();
};
struct MenuSkin
{
    char pad[80];
    MenuSkin(MenuPoint *);
    void Place(int, int);
};
struct MenuPart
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
    char pad[156], flags, tail[4];
    MenuPart(void *, int, int, int, int, int, MenuPoint *);
    void Hide();
};
struct NavEntry
{
    char id;
    short x, y;
    int image;
    char count, points[8];
};
struct InvPort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual InvPort *Make(int, int);
    int pad, w, h;
    void Draw(int, int, InvPort *);
};
struct InvScreen
{
    int pad[7];
    InvPort *port;
};
struct InvGlass
{
    char bytes[316];
    InvGlass(InvPort *, int, int, int, int, int);
};
struct InvWindow;
struct InvControl
{
    void Attach(InvWindow *, InvPort *, InvPort *);
    void Enable(int);
};
struct InvBox
{
    int l, t, r, b;
    InvBox()
    {
        l = t = r = b = 0;
        return;
    }
};
extern "C"
{
    extern InvControl *invControl;
    extern InvScreen *invScreen;
    extern NavEntry invWide[], invSmall[];
    extern int invParams[], invActive;
    extern char invName[], invSlide[], invLens[], invList[];
    InvPort *invRead(char *, char *);
}
struct InvWindow : MenuWindow
{
    virtual void Run();
    MenuSkin *skin, *area;
    InvPort *back, *small, *slide;
    int vfc, v100, v104, v108, v10c, v110, v114, v118;
    InvBox box;
    int v12c, v130;
    InvGlass *glass;
    void Sound(int);
    void Finish();
    int Partial()
    {
        return partial;
    }
    int IsOpen()
    {
        return type == 5 || type == 6 ? 1 : 0;
    }
    InvWindow(void *);
};
InvWindow::InvWindow(void *p) : MenuWindow(p, 1, invName, -1, -1, 0)
{
    InvPort *a;
    MenuPart *b;
    MenuPoint i[4];
    MenuPoint l[4] = {MenuPoint(0, 0), MenuPoint(249, 0), MenuPoint(142, 107), MenuPoint(0, 107)};
    MenuPoint d[4] = {MenuPoint(0, 0), MenuPoint(320, 0), MenuPoint(320, 107), MenuPoint(0, 107)};
    MenuPoint h[4] = {MenuPoint(0, 0), MenuPoint(310, 0), MenuPoint(176, 134), MenuPoint(0, 134)};
    MenuPoint c[4] = {MenuPoint(0, 0), MenuPoint(400, 0), MenuPoint(400, 134), MenuPoint(0, 134)};
    InvPort *e;
    MenuPart *f;
    unsigned g;
    int j;
    NavEntry *k;
    Field();
    Field();
    if (invScreen->port->w == 800)
    {
        k = invWide;
        skin = new MenuSkin(h);
        area = new MenuSkin(c);
        invParams[0] = 197;
        invParams[4] = 480;
        invParams[1] = 11;
        invParams[2] = 25;
        invParams[3] = 38;
        invParams[5] = 283;
    }
    else
    {
        k = invSmall;
        skin = new MenuSkin(l);
        area = new MenuSkin(d);
        invParams[0] = 159;
        invParams[4] = 382;
        invParams[1] = 11;
        invParams[2] = 23;
        invParams[3] = 33;
        invParams[5] = 223;
    }
    for (g = 0; g < 4; g++)
    {
        for (j = 0; j < 4; j++)
        {
            i[j].x = k->points[j * 2];
            i[j].y = k->points[j * 2 + 1];
        }
        f = new MenuPart(this, k->id, k->x, k->y, k->image, k->count, i);
        if (k->id == 2)
            b = f;
        k++;
    }
    b->flags |= 1;
    Field();
    small = 0;
    Sound(109);
    slide = invRead(0, invSlide);
    vfc = 0;
    v100 = 0;
    v104 = 0;
    v12c = 0;
    v114 = 0;
    back = 0;
    v118 = 0;
    v130 = 0;
    v108 = v10c = 0;
    v110 = -1;
    a = invRead(invList, invLens);
    glass = new InvGlass(a, 1, 12, 12, 1, 1);
    Field();
    e = invScreen->port;
    Field();
    Field();
    back = e->Make(port->w, port->h);
    back->Draw(0, 0, port);
    small = e->Make(56, 56);
    invControl->Attach(this, back, port);
    invControl->Enable(IsOpen() || Partial() ? 1 : 0);
    invActive = 0;
    Finish();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x42e840
inline void Field()
{
    return;
}
struct PuzzleBox
{
    int l, t, r, b;
    PuzzleBox()
    {
        l = t = r = b = 0;
        return;
    }
    PuzzleBox(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 < vb)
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
struct PuzzleXY
{
    int x, y;
    PuzzleXY()
    {
        x = y = 0;
        return;
    }
};
struct PuzzleTile
{
    char pad[58];
    PuzzleTile();
};
struct PuzzleInk
{
    int value;
};
struct PuzzleRGB
{
    char r, g, b;
};
struct PuzzlePort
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
    virtual PuzzleInk RGB(int, int, int);
    char pad[90];
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int gap, font;
    char spare[108];
    int key;
    void Mode(int, int);
    void Blend()
    {
        int a = blend;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Key(int n)
    {
        key = n;
        return;
    }
    void Font(int n)
    {
        font = n;
        return;
    }
};
struct PuzzleDisplay
{
    int pad[7];
    PuzzlePort *port;
};
struct PuzzleDef
{
    int id;
    char *file, *image;
    int extra[3], total;
    char count, anim;
    int style;
    char kind;
    int tag;
    PuzzleRGB color;
    int delay;
    char options;
    int l, t, r, b, v[8], params[4];
    char red, green, blue;
    int tail;
};
struct PuzzleStore
{
    char *Get(int, int, int);
};
struct PuzzleFonts
{
    int Get(int);
};
struct PuzzleOverlay
{
    char pad[228];
    PuzzleOverlay(void *, int, int, int, int, int, int, int, int);
};
extern "C"
{
    extern PuzzleDisplay *puzzleDisplay;
    extern PuzzleDef puzzleDefs[];
    extern PuzzleStore puzzleStore;
    extern PuzzleFonts *puzzleFonts;
    extern char codeSolved, puzzleDetail;
    PuzzlePort *puzzleRead(char *, char *);
    void *memset(void *, int, unsigned);
}
struct PuzzleWindow
{
    virtual void Run();
    int gap[2], flag;
    char rest[241];
    PuzzleWindow(int, int, int);
    ~PuzzleWindow();
    void Set(PuzzlePort *, int, int, int, int, int, int, int, int);
};
struct PuzzlePanel : PuzzleWindow
{
    virtual void Run();
    PuzzlePort *base, *port, *work;
    PuzzleXY xy;
    int style, count, spare, type, rows, pixels;
    PuzzleRGB color;
    int delay, tick, extra;
    char space[1028];
    int font, stage;
    PuzzleTile tiles[50];
    int head, tail, saved;
    char *record;
    short *layout;
    char *start, *end;
    PuzzleBox box;
    PuzzleOverlay *overlay;
    char loaded;
    int unused, p1, p2, total;
    PuzzlePort *images[40];
    int table[30], status, more;
    char a, b;
    int c, d;
    char blue, green, red, failed;
    PuzzlePanel(int);
};
PuzzlePanel::PuzzlePanel(int index) : PuzzleWindow(puzzleDefs[index].id, 0, 0)
{
    PuzzleDef *f;
    PuzzlePort *g;
    char *h;
    codeSolved = 0;
    Field();
    Field();
    g = puzzleDisplay->port;
    g->Key(g->RGB(252, 0, 252).value);
    g->Blend();
    loaded = 0;
    failed = 0;
    c = 0;
    a = 0;
    b = 0;
    overlay = 0;
    work = 0;
    base = 0;
    port = 0;
    stage = 0;
    d = 0;
    status = 0;
    memset(table, 0, 120);
    type = index;
    f = &puzzleDefs[type];
    style = f->style;
    count = f->count;
    total = f->total;
    extra = f->tail;
    record = puzzleStore.Get(f->tag, 0, 0);
    layout = (short *)(record + 17);
    start = (char *)(layout + 1) + *layout * 6;
    end = start + 4;
    box = PuzzleBox(f->l, f->t, f->r, f->b);
    tick = 0;
    delay = f->delay;
    memset(tiles, 0, 2900);
    memset(images, 0, 160);
    flag = 0;
    h = f->image;
    base = puzzleRead(f->file, h);
    if (!base)
    {
        failed = 1;
        return;
    }
    port = puzzleRead(f->file, h);
    if (!port)
    {
        failed = 1;
        return;
    }
    base->Key(base->RGB(252, 0, 252).value);
    base->Blend();
    port->Key(port->RGB(252, 0, 252).value);
    port->Blend();
    font = puzzleFonts->Get(30008);
    base->Font(font);
    port->Font(font);
    color = f->color;
    red = f->red;
    green = f->green;
    blue = f->blue;
    Field();
    if (puzzleDetail == 1)
    {
        p1 = f->params[1];
        p2 = f->params[3];
    }
    else
    {
        p1 = f->params[0];
        p2 = f->params[2];
    }
    Field();
    if (puzzleDetail == 1 && f->v[0])
        overlay = new PuzzleOverlay(this, f->v[0], f->v[1], f->v[2], f->v[3], f->v[4], f->v[5], f->v[6], f->v[7]);
    else
        overlay = 0;
    Set(base, 0, 0, 8, 16, 0, 0, 640, 480);
    return;
}
#endif
