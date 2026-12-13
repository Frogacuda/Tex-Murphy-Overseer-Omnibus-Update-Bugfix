#pragma pack(1)
#if RETAIL_ROUTINE == 0x43b6f1
inline void Field()
{
    return;
}
struct ZoneRect
{
    int l, t, r, b;
    int Has(int x, int y)
    {
        if (l <= x && r >= x && t <= y && b >= y)
            return 1;
        return 0;
    }
    int Inside(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
};
struct ZoneMask
{
    int Check(int, int);
};
struct ZonePane;
struct ZoneManager
{
    void Cancel(int, ZonePane *);
    void Cursor(int);
};
struct ZoneInput
{
    int pad[41], state;
};
extern "C"
{
    extern ZoneManager *zoneManager;
    extern ZoneInput *zoneInput;
}
struct ZonePane
{
    int pad[11], flags, gap[24], mode, unused, hover, temp;
    ZoneRect box, spare, outer, inner;
    int other[2];
    ZoneMask *mask, *border;
    int more[9], active, entered, end[4], locked;
    int Visible()
    {
        return (flags & 8) != 0 ? 0 : 1;
    }
    int Fixed()
    {
        return !(mode == 6 ? 0 : 1);
    }
    void Exit();
    void Enter();
    void Leave();
    void Hide(int);
    void Show();
    void Slide(int);
    int Move(int, int);
};
int ZonePane::Move(int x, int y)
{
    int a = 0;
    ZoneInput *b;
    if (Visible())
    {
        if (locked)
            return 1;
        Field();
        switch (mode)
        {
        case 5:
        case 6:
            a = inner.Inside(x, y);
            if (mask->Check(x, y) || !a)
            {
                a = 0;
                if (!Fixed())
                {
                    Exit();
                    if (active)
                    {
                        zoneManager->Cancel(20, this);
                        active = 0;
                    }
                }
            }
            break;
        case 9:
            if (outer.Inside(x, y) && !border->Check(x, y))
                a = 1;
            else
                a = 0;
            if (a)
            {
                if (box.Inside(x, y))
                    Enter();
            }
            else if (entered)
                Leave();
            break;
        case 3:
            a = box.Inside(x, y);
            if (!a)
                Hide(1);
            break;
        case 7:
            if (inner.Inside(x, y) && !mask->Check(x, y))
                a = 1;
            else
                a = 0;
            if (a)
                Show();
            else
            {
                Field();
                if (inner.l - 60 > x)
                    Slide(1);
            }
            break;
        case 2:
            a = box.Inside(x, y);
            if (a)
                Enter();
            break;
        default:
            a = box.Inside(x, y);
            break;
        }
        if (a && !hover)
        {
            hover = 1;
            zoneManager->Cursor(5);
            b = zoneInput;
            b->state = 0xabcd;
            Field();
        }
        hover = a;
    }
    return a;
}
#endif

#if RETAIL_ROUTINE == 0x439198
inline void Field()
{
    return;
}
struct ZoneRect
{
    int l, t, r, b;
    int Has(int x, int y)
    {
        if (l <= x && r >= x && t <= y && b >= y)
            return 1;
        return 0;
    }
    int Inside(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
};
struct ZoneMask
{
    int Check(int, int);
};
struct SideZone;
struct SideDisplay
{
    void Reset();
};
extern "C"
{
    extern SideDisplay *sideDisplay;
    extern char sideFlag;
}
struct ZoneManager
{
    void Cancel(int, SideZone *);
    void Cursor(int);
};
struct ZoneInput
{
    int pad[41], state;
};
extern "C"
{
    extern ZoneManager *zoneManager;
    extern ZoneInput *zoneInput;
}
struct SideZone
{
    int pad[11], flags, gap[24], mode, unused, hover, temp;
    ZoneRect box, spare, outer, inner;
    int other[7];
    ZoneMask *mask, *border;
    int more[2], toggle, rest[8], entered, end[4], locked;
    int Visible()
    {
        return (flags & 8) != 0 ? 0 : 1;
    }
    int Fixed()
    {
        return !(mode == 6 ? 0 : 1);
    }
    void Exit();
    void Enter();
    void Leave();
    void Hide(int);
    void Show();
    void Slide(int);
    int Move(int, int);
};
int SideZone::Move(int x, int y)
{
    int a = 0;
    ZoneInput *b;
    if (Visible())
    {
        Field();
        if (sideFlag == toggle)
        {
            Field();
            if (sideFlag)
                toggle = 0;
            else
                toggle = 1;
            sideDisplay->Reset();
        }
        if (locked)
            return 1;
        Field();
        switch (mode)
        {
        case 5:
        case 6:
            a = inner.Inside(x, y);
            if (mask->Check(x, y) || !a)
            {
                a = 0;
                if (!Fixed())
                {
                    Exit();
                }
            }
            break;
        case 9:
            if (outer.Inside(x, y) && !border->Check(x, y))
                a = 1;
            else
                a = 0;
            if (a)
            {
                if (box.Inside(x, y))
                    Enter();
            }
            else if (entered)
                Leave();
            break;
        case 3:
            a = box.Inside(x, y);
            if (!a)
                Hide(1);
            break;
        case 7:
            if (inner.Inside(x, y) && !mask->Check(x, y))
                a = 1;
            else
                a = 0;
            if (a)
                Show();
            else
            {
                Field();
                if (inner.r + 60 < x)
                    Slide(1);
            }
            break;
        case 2:
            a = box.Inside(x, y);
            if (a)
                Enter();
            break;
        default:
            a = box.Inside(x, y);
            break;
        }
        if (a && !hover)
        {
            hover = 1;
            zoneManager->Cursor(5);
            b = zoneInput;
            b->state = 0xabcd;
            Field();
        }
        hover = a;
    }
    return a;
}
#endif

#if RETAIL_ROUTINE == 0x4a6915
inline void Field()
{
    return;
}
extern "C"
{
    extern float fogScale, fogOne, fogNear, fogDepth, fogLow[], fogHigh[], fogEnd[];
    extern double fogByte;
    extern int fogSet, fogLevel, fogKind, fogLookup[], fogPixels[];
    extern char fogValues[];
}
struct FogPort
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
    char pad[90];
    unsigned short low : 3, blend : 1, kind : 4, enable : 1, level : 4, extra : 3;
    int gap[9], type, more[20], ink, unused[3], color;
    void Mode(int, int);
    void Convert(int *, int *, int *, int);
    int Type()
    {
        if (1)
            return type;
        type = -1;
        return type;
    }
    int Blend(int x)
    {
        int old = blend;
        blend = x;
        Mode(kind, -1);
        return old;
    }
    int Level(int x, int v)
    {
        int old = level;
        if (!enable)
            old = -1;
        if (x == -1)
        {
            level = 0;
            enable = 0;
        }
        else
        {
            enable = 1;
            level = x;
        }
        ink = v;
        Mode(kind, -1);
        return old;
    }
    void Fog(int);
};
void FogPort::Fog(int value)
{
    int a, b, c = 0, d, *e, f, g, h, i, j, k, l;
    struct
    {
        float other, slope, z;
        int idx;
        float high;
        int slot;
        float frac, end, low;
    } m;
    int n, o;
    if (fogLevel != value || Type() - 0 != fogKind)
    {
        fogLevel = value;
        fogKind = -(-Type());
        m.slot = value >> 5;
        m.other = fogOne - (m.frac = value * fogScale - m.slot);
        m.low = fogLow[m.slot + 1] * m.frac + fogLow[m.slot] * m.other;
        m.high = fogHigh[m.slot + 1] * m.frac + fogHigh[m.slot] * m.other;
        m.end = fogEnd[m.slot + 1] * m.frac + fogEnd[m.slot] * m.other;
        m.slope = (m.high - m.low) / (m.end - fogNear);
        if (fogKind == 1)
        {
            c = fogLevel * 3;
            if (c > 255)
                c = 255;
            c = (c ^ 255) / 8;
            if (c < 0)
                c = 0;
        }
        for (m.idx = 1; m.idx < 4096; m.idx++)
        {
            if ((m.z = fogDepth / m.idx) > m.end)
                m.z = m.end;
            d = (int)(((m.z - fogNear) * m.slope + m.low) * fogByte);
            if (d > 255)
                d = 255;
            if (fogKind == 1 && (d -= -(-c)) < 0)
                d = 0;
            fogValues[m.idx] = d;
        }
        fogValues[0] = fogValues[1];
    }
    if (fogSet)
        return;
    f = ink;
    l = Blend(0);
    k = Level(-1, 0);
    h = color;
    j = kind;
    Field();
    Mode(0, -1);
    e = fogPixels;
    for (i = 0; i < 256; i++)
    {
        fogLookup[i] = ((i ^ 254) & ~1) << 7;
        b = i * 220 / 255;
        g = i * 220 / 255;
        a = i * 240 / 255;
        RGB(&n, b, g, a);
        fogPixels[i] = 0;
        Convert(&o, e, e, 1);
        e++;
    }
    Blend(l);
    Level(k, f);
    Mode(j, -1);
    color = h;
    fogSet = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x5002c8
extern "C" void *memcpy(void *, const void *, unsigned);
struct SceneStream
{
    int pad[4], fd;
};
extern "C"
{
    extern char sceneReadMode[];
    SceneStream *fopen(char *, char *);
    int fclose(SceneStream *);
    int _filelength(int);
    unsigned fread(void *, unsigned, unsigned, SceneStream *);
}
struct SceneVec
{
    float xyz[3];
    SceneVec();
};
struct SceneGroup
{
    int active, count;
    SceneVec *data;
};
struct ScenePart
{
    int id, nv;
    SceneVec *verts, *copy;
    int pad[3], nc;
    SceneVec *coords;
    int ng;
    SceneGroup *groups;
    int other;
    ScenePart();
};
struct SceneData
{
    int np, ng, nc, nv;
    ScenePart *parts;
    SceneGroup *groups;
    SceneVec *coords, *verts, *copy;
    SceneData()
    {
        parts = 0;
        groups = 0;
        coords = 0;
        verts = 0;
        copy = 0;
        return;
    }
};
struct SceneReader
{
    int pad[38];
    int *data;
    SceneData *scene;
    ScenePart *current;
    void Load(char *);
};
void SceneReader::Load(char *name)
{
    int *a;
    SceneVec *d;
    SceneStream *e = fopen(name, sceneReadMode);
    if (!e)
        return;
    int g = _filelength(e->fd);
    data = (int *)new char[g];
    if (!fread(data, 1, g, e))
        return;
    fclose(e);
    scene = new SceneData;
    a = data;
    scene->np = *a;
    a++;
    scene->ng = *a;
    a++;
    scene->nc = *a;
    a++;
    scene->nv = *a;
    a++;
    scene->parts = new ScenePart[scene->np];
    scene->groups = new SceneGroup[scene->ng];
    scene->copy = new SceneVec[scene->nv];
    scene->coords = (SceneVec *)(a + scene->np * 4 + scene->ng);
    scene->verts = scene->coords + scene->nc;
    SceneVec *f;
    int h;
    SceneGroup *i;
    ScenePart *j;
    i = scene->groups;
    f = scene->coords;
    d = scene->verts;
    for (h = 0; h < scene->np; h++)
    {
        j = scene->parts + h;
        memcpy(&j->id, a, 4);
        a++;
        j->ng = *a;
        a++;
        j->nc = *a;
        a++;
        j->nv = *a;
        a++;
        j->groups = i;
        j->coords = f;
        j->verts = d;
        j->copy = scene->copy + (d - scene->verts);
        i += j->ng;
        f += j->nc;
        d += j->nv;
    }
    i = scene->groups;
    f = scene->coords;
    for (h = 0; h < scene->ng - 1; h++, i++)
    {
        i->active = 1;
        i->count = *a;
        a++;
        i->count = *a - i->count;
        i->data = f;
        f += i->count;
    }
    i->active = 1;
    i->count = scene->nc - *a;
    a++;
    i->data = f;
    current = scene->parts;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48e3da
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
struct AnimXY
{
    int x, y;
};
struct AnimPort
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
    virtual int *RGB(int *, int, int, int);
    int pad[18], x, y, unused, mode;
    short unused2;
    unsigned short low : 3, blend : 1, kind : 4, other : 8;
    int gap[2];
    void *font;
    void Mode(int, int);
    void Fill(Rect);
    void Text(char *, int);
    void Draw(int, int, AnimPort *, Rect);
};
struct AnimHost
{
    AnimPort *Begin(int);
    void End();
};
extern "C" AnimHost *animHost;
struct NoticeFont
{
    unsigned Width(char *);
};
struct NoticeText
{
    void Get(int, char *, int);
};
extern "C"
{
    extern NoticeText *noticeText;
    void *memset(void *, int, unsigned);
}
struct NoticePanel
{
    int pad[5], x, y;
    char gap[229];
    AnimPort *back, *front;
    char more[36];
    NoticeFont *font;
    char rest[200], active, unused[13], message[300];
    void Clear();
    void Show();
};
void NoticePanel::Show()
{
    Rect a;
    char b[80];
    AnimPort *c;
    int d, e;
    Rect f;
    int g;
    Rect h;
    AnimXY i;
    struct
    {
        AnimPort *p3;
        int old3;
        AnimPort *p2;
        int old2;
        AnimPort *p1;
        int old1;
        AnimPort *p;
        NoticeFont *font;
    } j;
    AnimXY k;
    struct
    {
        int oldB, oldA;
        AnimPort *pB;
        int blendB;
        AnimPort *pA;
        int blendA;
        AnimPort *p;
        int y, x0, y0;
    } l;
    active = 1;
    Clear();
    memset(message, 0, 300);
    noticeText->Get(69, b, 80);
    d = font->Width(b) / 2;
    a.Set(280 - d, 145, d + 360, 195);
    d = 320 - d;
    front->RGB(&e, 224, 224, 224);
    j.p1 = front;
    j.old1 = j.p1->mode;
    j.p1->mode = 1;
    Field();
    front->Fill(a);
    a.l += 10;
    a.t += 10;
    a.r -= 10;
    a.b -= 10;
    f = a;
    Field();
    j.p2 = front;
    j.old2 = j.p2->mode;
    j.p2->mode = 0;
    Field();
    front->RGB(&g, 0, 0, 0);
    front->Fill(a);
    a.l -= 10;
    a.t -= 10;
    a.r += 10;
    a.b += 10;
    h = a;
    Field();
    j.p3 = back;
    j.old3 = j.p3->mode;
    j.p3->mode = 1;
    Field();
    j.font = font;
    j.p = front;
    j.p->font = j.font;
    Field();
    Field();
    l.y = a.t + 15;
    l.p = front;
    l.y0 = l.p->y;
    l.x0 = l.p->x;
    k.x = l.x0;
    k.y = l.y0;
    Field();
    l.p->x = d;
    l.p->y = l.y;
    i = k;
    Field();
    l.pA = front;
    l.blendA = l.pA->blend;
    l.pA->blend = 0;
    l.pA->Mode(l.pA->kind, -1);
    Field();
    front->Text(b, 0);
    l.pB = front;
    l.blendB = l.pB->blend;
    l.pB->blend = 1;
    l.pB->Mode(l.pB->kind, -1);
    Field();
    c = animHost->Begin(0);
    l.oldA = c->blend;
    c->blend = 0;
    c->Mode(c->kind, -1);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    c->Draw(x + a.l, y + a.t, front, a);
    l.oldB = c->blend;
    c->blend = 1;
    c->Mode(c->kind, -1);
    Field();
    animHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4b1ccd
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    void *memset(void *, int, unsigned);
}
struct PalRGB
{
    char r, g, b;
};
union PalOut {
    struct
    {
        unsigned short b : 5, g : 5, r : 5, unused : 1;
    } p15;
    struct
    {
        unsigned short b : 5, g : 6, r : 5;
    } p16;
    PalRGB rgb;
    char bytes[4];
};
struct PalDevice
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
    virtual void Apply(PalOut *, int, int);
    int pad[27], depth, gap[8];
    PalOut *table;
    int rest[11], swap, shift;
    void Load(PalRGB *, int, int);
};
void PalDevice::Load(PalRGB *src, int start, int count)
{
    int a, b;
    PalRGB *c, d[256];
    c = d;
    memcpy(d, src, count * 3);
    if (swap)
    {
        for (b = 0; b < count; b++)
        {
            a = d[b].r;
            d[b].r = d[b].b;
            d[b].b = a;
        }
    }
    memset(&((table - 0)[start]), 0, count * sizeof(PalOut));
    switch (depth)
    {
    case 15:
        for (b = start; b < count + start; b++, c++)
        {
            table[b - 0].p15.r = c->r >> 3;
            table[b - 0].p15.g = c->g >> 3;
            table[b - 0].p15.b = c->b >> 3;
            table[b - 0].p15.unused = 0;
        }
        break;
    case 16:
        for (b = start; b < count + start; b++, c++)
        {
            table[b - 0].p16.r = c->r >> 3;
            table[b - 0].p16.g = c->g >> 2;
            table[b - 0].p16.b = c->b >> 3;
        }
        break;
    case 18:
        for (b = start; b < count + start; b++, c++)
        {
            table[b - 0].rgb = *c;
        }
        Apply(&((table - 0)[start]), start, count);
        break;
    case 24:
        for (b = start; b < count + start; b++, c++)
        {
            table[b - 0].bytes[2] = c->r;
            table[b - 0].bytes[1] = c->g;
            table[b - 0].bytes[0] = c->b;
        }
        break;
    case 32:
        if (shift)
        {
            for (b = start; b < count + start; b++, c++)
            {
                table[b - 0].bytes[0] = 0;
                table[b - 0].bytes[3] = c->r;
                table[b - 0].bytes[2] = c->g;
                table[b - 0].bytes[1] = c->b;
            }
        }
        else
        {
            for (b = start; b < count + start; b++, c++)
            {
                table[b - 0].bytes[3] = 0;
                table[b - 0].bytes[2] = c->r;
                table[b - 0].bytes[1] = c->g;
                table[b - 0].bytes[0] = c->b;
            }
        }
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41cb00
inline void Field()
{
    return;
}
struct ReadBox
{
    int l, t, r, b;
    ReadBox()
    {
        l = t = r = b = 0;
        return;
    }
    void Left(int v)
    {
        l = v;
        return;
    }
    void Right(int v)
    {
        r = v;
        return;
    }
};
struct ViewWindow
{
    virtual ~ViewWindow();
    int pad[2], style, unused;
    ReadBox rect;
    char gap[96];
    void Build(int, int, int, int, void *, int, int);
    ViewWindow(void *p)
    {
        style = 0;
        Build(0, 0, 0, 0, p, -1, 0);
        return;
    }
    ReadBox Bounds()
    {
        return rect;
    }
    void Area(ReadBox r)
    {
        rect = r;
        return;
    }
};
struct HudScreen
{
    int pad[2], width;
};
struct HudManager
{
    int pad;
    ViewWindow *root;
    int gap[5];
    HudScreen *screen;
};
extern "C"
{
    extern HudManager *hudManager;
    extern char hudFace[], hudLarge[], hudSmall[];
}
struct HudRoot;
struct HudWidget
{
    void Hide();
};
struct HudMap : HudWidget
{
    char data[340];
    HudMap(HudRoot *);
};
struct HudSide : HudWidget
{
    char data[244];
    HudSide(HudRoot *);
};
struct HudAction : HudWidget
{
    char data[686];
    HudAction(HudRoot *);
};
struct HudInventory : HudWidget
{
    char data[312];
    HudInventory(HudRoot *);
};
struct HudPanel : HudWidget
{
    char data[328];
    HudPanel(HudRoot *);
};
struct HudStatus : HudWidget
{
    char data[1348];
    HudStatus(HudRoot *);
};
struct HudInfo : HudWidget
{
    char data[296];
    HudInfo(int, int, int, int, HudRoot *);
};
struct HudFont
{
    char data[316];
    HudFont(char *, int, int, int, int, int);
};
struct HudRoot : ViewWindow
{
    int state, gap2[4], active;
    HudFont *main, *font;
    int code, flags;
    HudStatus *status;
    HudAction *action;
    HudSide *side;
    HudInventory *inventory;
    HudMap *map;
    HudPanel *panel;
    HudInfo *info;
    static ViewWindow *Root()
    {
        return hudManager->root;
    }
    void Size(int, int, int);
    void Prepare();
    void Start();
    HudRoot();
};
HudRoot::HudRoot() : ViewWindow(Root())
{
    ReadBox a = Root()->Bounds();
    Field();
    Field();
    Size(a.r, a.b, 1);
    flags = 0;
    code = 0xabcd;
    Field();
    Field();
    Field();
    if (hudManager->screen->width == 800)
        info = new HudInfo(140, 5, 520, 105, this);
    else
        info = new HudInfo(60, 5, 520, 105, this);
    info->Hide();
    map = new HudMap(this);
    side = new HudSide(this);
    inventory = new HudInventory(this);
    panel = new HudPanel(this);
    action = new HudAction(this);
    action->Hide();
    status = new HudStatus(this);
    status->Hide();
    state = 0;
    active = 0;
    font = new HudFont(hudFace, 7, 9, 9, 2, 1);
    Field();
    Field();
    if (hudManager->screen->width == 800)
        main = new HudFont(hudLarge, 1, 12, 12, 1, 1);
    else
        main = new HudFont(hudSmall, 1, 10, 10, 1, 1);
    Prepare();
    Start();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x404306
inline void Field()
{
    return;
}
struct DockRect
{
    int l, t, r, b;
    void L(int x)
    {
        l = x;
        return;
    }
    void T(int x)
    {
        t = x;
        return;
    }
    void R(int x)
    {
        r = x;
        return;
    }
    void B(int x)
    {
        b = x;
        return;
    }
};
struct DockHost
{
    int pad[5];
    DockRect box;
    DockRect Bounds()
    {
        return box;
    }
};
struct DockDesk
{
    int pad;
    DockHost *host;
    DockHost *Root()
    {
        return host;
    }
};
extern "C" DockDesk *dockDesk;
struct DockArt
{
    int pad[2], w, h;
};
struct DockPane
{
    int pad[33];
    DockArt *art;
    int more, flags, gap[4];
    DockRect edge, zone, spare, area;
    void Position();
};
void DockPane::Position()
{
    DockRect a;
    struct
    {
        DockHost *root;
        int bottomEdge, bottomZone, bottomR, bottomX, bottomB, bottomY, topB, topR, topX, rightEdge, rightZone, rightR,
            rightL, rightB, rightY, leftR, leftB, leftY;
    } b;
    b.root = dockDesk->Root();
    a = b.root->box;
    Field();
    if (flags & 2)
    {
        Field();
        Field();
        b.leftY = (a.b + 1 - art->h) / 2;
        edge.t = b.leftY;
        Field();
        Field();
        Field();
        b.leftB = art->h + edge.t - 1;
        edge.b = b.leftB;
        Field();
        edge.l = 0;
        Field();
        edge.r = 0;
        Field();
        zone = edge;
        zone.r = 6;
        Field();
        area = edge;
        Field();
        Field();
        b.leftR = art->w + area.l - 1;
        area.r = b.leftR;
        Field();
    }
    else if (flags & 1)
    {
        Field();
        Field();
        b.rightY = (a.b + 1 - art->h) / 2;
        edge.t = b.rightY;
        Field();
        Field();
        Field();
        b.rightB = art->h + edge.t - 1;
        edge.b = b.rightB;
        Field();
        Field();
        b.rightL = a.r - 1;
        edge.l = b.rightL;
        Field();
        Field();
        b.rightR = a.r;
        edge.r = b.rightR;
        Field();
        zone = edge;
        Field();
        b.rightZone = a.r - 6;
        zone.l = b.rightZone;
        Field();
        area = edge;
        Field();
        Field();
        b.rightEdge = a.r + 1 - art->w;
        area.l = b.rightEdge;
        Field();
    }
    else if (flags & 4)
    {
        edge.t = 0;
        Field();
        edge.b = 0;
        Field();
        Field();
        Field();
        b.topX = (a.r + 1 - art->w) / 2;
        edge.l = b.topX;
        Field();
        Field();
        Field();
        b.topR = art->w + edge.l - 1;
        edge.r = b.topR;
        Field();
        zone = edge;
        zone.b = 6;
        Field();
        area = edge;
        Field();
        Field();
        b.topB = art->h + area.t - 1;
        area.b = b.topB;
        Field();
    }
    else
    {
        Field();
        b.bottomY = a.b + (-1);
        edge.t = b.bottomY;
        Field();
        Field();
        b.bottomB = a.b;
        edge.b = b.bottomB;
        Field();
        Field();
        Field();
        b.bottomX = (a.r + 1 - art->w) / 2;
        edge.l = b.bottomX;
        Field();
        Field();
        Field();
        b.bottomR = art->w + edge.l - 1;
        edge.r = b.bottomR;
        Field();
        zone = edge;
        Field();
        b.bottomZone = a.b - 7;
        zone.t = b.bottomZone;
        Field();
        area = edge;
        Field();
        Field();
        b.bottomEdge = area.b + 1 - art->h;
        area.t = b.bottomEdge;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49d198
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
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
extern "C" void *memcpy(void *, const void *, unsigned);
struct PortPair
{
    int x, y;
};
struct PortImage
{
    int v, owner, w, h, bits, stride;
    PortPair origin;
    Rect bounds, clip;
    int flags;
    char *pixels;
    int *rows;
    int x, y, unused, mode;
    short mask;
    unsigned short low : 4, kind : 4, high : 8;
    int t60, gap[2], t6c, more[4], t80, t84, other[2], ink, *palette, t98, extra[2], sx, dx, cx, sy, dy, cy, lx, ly,
        data[4], tD4, tD8, tDC, tE0, tE4;
    void Mode(int, int);
    PortImage &Copy(PortImage *);
};
PortImage &PortImage::Copy(PortImage *src)
{
    int *a, b, c, d, e;
    struct
    {
        int *pal, *row;
        char *pixel;
    } f;
    Rect g, h;
    int i;
    struct
    {
        int ink;
        int *pal, *row;
        char *pixel;
    } j;
    Rect k;
    PortPair l;
    int m, n;
    owner = 0;
    if (this != src)
    {
        if (pixels)
        {
            f.pixel = pixels;
            j.pixel = f.pixel;
            operator delete(j.pixel);
        }
        if (rows)
        {
            f.row = rows;
            j.row = f.row;
            operator delete(j.row);
        }
        if (palette)
        {
            f.pal = palette;
            j.pal = f.pal;
            operator delete(j.pal);
        }
        Field();
        if (src->pixels)
        {
            w = src->w;
            Field();
            this->h = src->h;
            Field();
            bits = src->bits;
            Field();
            d = ((bits + 1) >> 3) * w * this->h;
            pixels = new char[d];
            Field();
            memcpy(pixels, src->pixels, d);
            rows = new int[w > this->h ? w : this->h];
            b = ((bits + 1) >> 3) * w;
            for (c = 0, a = rows, e = 0; c < this->h; c++, a++, e += b)
                *a = e;
            stride = b;
            flags &= ~1;
            flags &= ~2;
            flags &= ~4;
            flags &= ~8;
            g = src->bounds;
            Field();
            bounds = g;
            h = src->clip;
            Field();
            clip = h;
            Field();
            Mode(src->kind, -1);
            i = src->ink;
            Field();
            j.ink = i;
            ink = j.ink;
            Field();
            x = src->x;
            y = src->y;
            mode = src->mode;
            Field();
            mask = src->mask;
            Field();
            Field();
            if (src->palette)
            {
                palette = new int[256];
                Field();
                memcpy(palette, src->palette, 1024);
            }
            else
                palette = 0;
        }
        else
        {
            w = this->h = bits = d = 0;
            pixels = 0;
            rows = 0;
            palette = 0;
            ink = -1;
            x = y = 0;
            t98 = 0;
            sx = 65536;
            sy = 65536;
            cx = sx;
            cy = sy;
            dx = 0;
            dy = 0;
            lx = -1;
            ly = -1;
            tE4 = 0;
            tDC = 0;
            tE0 = 1;
            t60 = 0;
            t6c = 0;
            tD4 = 0;
            mode = 0;
            mask = -1;
            Field();
            Field();
            m = this->h - 1;
            n = w - 1;
            k.Set(0, 0, n, m);
            bounds = k;
            l.x = 0;
            l.y = 0;
            Field();
            origin = l;
            *(unsigned short *)((char *)this + 94) = 0;
            t80 = 0;
            t84 = 0;
            Field();
        }
    }
    return *this;
}
#endif
