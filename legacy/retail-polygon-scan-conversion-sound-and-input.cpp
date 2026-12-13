#pragma pack(1)
#if RETAIL_ROUTINE == 0x4aca16
inline void Field()
{
    return;
}
struct ScanPoint
{
    int x, y;
};
struct ScanRect
{
    int l, t, r, b;
};
struct ScanEdge
{
    short x, y, r, b;
};
struct ScanSpan
{
    short x;
    char pad[14];
};
extern "C"
{
    extern ScanPoint *scanVertices, scanScratch[];
    extern ScanEdge scanEdges[];
    extern ScanSpan scanSpans[];
}
struct ScanCanvas
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    char pad[28];
    ScanRect box;
    char gap[28];
    int x, y, other, fill;
    char more[60];
    int blend;
    int Clip(int, ScanPoint *, ScanPoint *);
    void Sort(ScanEdge *, int);
    void Add(ScanSpan *, ScanEdge *);
    void Order(ScanSpan *, int);
    int Advance(ScanSpan *, int, int);
    int *Source(int *, int, int);
    int *Mix(int *, int, int, int);
    int *Plot(int *, int, int, int);
    void Line(int, int);
    void Draw(int, ScanPoint *);
};
void ScanCanvas::Draw(int count, ScanPoint *points)
{
    ScanPoint *a;
    int b, c, d, e;
    ScanEdge *f;
    int g, h;
    ScanSpan *i;
    int j;
    ScanPoint *k;
    ScanRect l;
    struct
    {
        int index;
        ScanEdge *edge;
        int p, q, r, s;
    } m;
    ScanPoint n, o;
    c = 0;
    if (fill)
    {
        scanVertices = scanScratch;
        j = Clip(count, points, scanVertices);
        if (j)
        {
            if (j < 0)
            {
                j = count;
                scanVertices = points;
            }
            k = scanVertices + (j - 1);
            a = scanVertices;
            for (e = 0; j - 0 > e; e++, k = a, a++)
            {
                if (k->y - 0 == a->y)
                {
                    e--;
                    j--;
                    continue;
                }
                if (k->y - 0 <= a->y)
                {
                    scanEdges[e].x = k->x;
                    scanEdges[e].y = k->y;
                    scanEdges[e].r = a->x;
                    scanEdges[e].b = a->y;
                }
                else
                {
                    scanEdges[e].x = a->x;
                    scanEdges[e].y = a->y;
                    scanEdges[e].r = k->x;
                    scanEdges[e].b = k->y;
                }
                l = box;
                Field();
                Field();
                if (scanEdges[e].b == l.b)
                    scanEdges[e].b++;
            }
            if (j)
            {
                Sort(scanEdges, j);
                d = scanEdges[0].y;
                f = scanEdges;
                do
                {
                    while (scanEdges + j > f && f->y == d)
                    {
                        m.edge = f++;
                        m.index = c++;
                        Add(scanSpans + m.index, m.edge);
                    }
                    Order(scanSpans, c);
                    for (e = 0, i = scanSpans; c - 0 > e; e += 2, i += 2)
                    {
                        b = *Pixel(&m.s, i->x, d);
                        h = i[1].x - i->x;
                        if (h > 0)
                        {
                            if (blend)
                            {
                                g = *Source(&m.r, i->x, d);
                                b = *Mix(&m.q, g, b, h + 1);
                            }
                            else
                                b = *Plot(&m.p, g, b, h + 1);
                        }
                    }
                    d++;
                    c = Advance(scanSpans, c, d);
                } while (c || scanEdges + j > f);
            }
        }
    }
    else
    {
        o = points[count - 1];
        x = o.x;
        y = o.y;
        Field();
        for (e = 0; e - 0 < count; e++)
        {
            n = points[e];
            Line(n.x, n.y);
            Field();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fb418
struct DDBitmap
{
    int unused, w, h, row;
    short planes;
    unsigned short bits;
    void *data;
};
struct DDDesc
{
    int size, flags, h, w, other[22], caps;
};
struct DDFormat
{
    DDDesc desc;
    char gap[24];
    int depth;
};
struct DDSurface;
struct DDOps
{
    void *pad[17];
    int(__stdcall *GetDC)(DDSurface *, int *);
    void *gap[8];
    int(__stdcall *ReleaseDC)(DDSurface *, int);
    void *more[4];
    int(__stdcall *SetPalette)(DDSurface *, int);
};
struct DDSurface
{
    DDOps *ops;
};
struct DDDevice
{
    int Create(DDDesc *, DDSurface **, int);
};
extern "C"
{
    extern char bitmapNull[], bitmapMissing[], bitmapFailed[];
    int makeBitmapPalette(int, char *);
    __declspec(dllimport) int __stdcall GetModuleHandleA(int);
    __declspec(dllimport) int __stdcall LoadImageA(int, int, int, int, int, int);
    __declspec(dllimport) int __stdcall GetObjectA(int, int, int);
    __declspec(dllimport) int __stdcall CreateCompatibleDC(int);
    __declspec(dllimport) int __stdcall SelectObject(int, int);
    __declspec(dllimport) int __stdcall BitBlt(int, int, int, int, int, int, int, int, int);
    __declspec(dllimport) int __stdcall DeleteDC(int);
    __declspec(dllimport) int __stdcall DeleteObject(int);
}
struct BitmapDriver
{
    int unused, error;
    char pad[344];
    DDDevice *device;
    int handle;
    char gap[92];
    int count, extra;
    DDFormat formats[8];
    void Error(int, char *);
    int Load(DDSurface **, char *);
};
int BitmapDriver::Load(DDSurface **out, char *name)
{
    DDSurface *a;
    int b;
    DDDesc c;
    int d, e, f;
    DDFormat *g;
    DDBitmap h;
    int i, j, k;
    if (!out || !name)
    {
        error = 0x80070057;
        Error(error, bitmapNull);
        return error;
    }
    k = LoadImageA(GetModuleHandleA(0), (int)name, 0, 0, 0, 8192);
    if (!k)
        k = LoadImageA(0, (int)name, 0, 0, 0, 8208);
    if (!k)
    {
        error = 0x80070057;
        Error(error, bitmapMissing);
        return error;
    }
    GetObjectA(k, 24, (int)&h);
    g = 0;
    for (j = 0; count > j; j++)
    {
        if (formats[j].depth == h.bits)
        {
            g = &formats[j];
            break;
        }
    }
    if (!g)
    {
        error = 0x80004001;
        return error;
    }
    c = g->desc;
    c.flags |= 7;
    if (c.caps & 0x4000)
        c.caps -= 0x4000;
    c.caps |= 0x1800;
    c.h = h.h;
    c.w = h.w;
    error = device->Create(&c, &a, 0);
    if (error)
    {
        Error(error, bitmapFailed);
        return error;
    }
    b = CreateCompatibleDC(0);
    if (!b)
    {
    }
    SelectObject(b, k);
    error = a->ops->GetDC(a, &i);
    if (!error)
    {
        BitBlt(i, 0, 0, c.w, c.h, b, 0, 0, 0xcc0020);
        a->ops->ReleaseDC(a, i);
    }
    switch (h.bits)
    {
    case 8:
        f = 256;
        e = 68;
        d = makeBitmapPalette(handle, name);
        if (d)
            a->ops->SetPalette(a, d);
        break;
    case 4:
        f = 16;
        e = 1;
        d = makeBitmapPalette(handle, name);
        if (d)
            a->ops->SetPalette(a, d);
        break;
    }
    DeleteDC(b);
    DeleteObject(k);
    *out = a;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x407600
inline void Field()
{
    return;
}
struct MenuPoint
{
    int x, y;
    MenuPoint();
    void Set(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct MenuWindow
{
    virtual void Run();
    char pad[16];
    int x, y;
    char gap[204];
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
    char pad[161];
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
struct NavDisplay
{
    int pad[2], width;
};
struct NavWindows
{
    int pad[7];
    NavDisplay *screen;
};
extern "C"
{
    extern NavWindows *navWindows;
    extern NavEntry menuWide[], menuNarrow[];
    extern char menuName[], menuReady;
    extern MenuPoint widePoints[], smallPoints[];
    void closeSmallPoints();
    void closeWidePoints();
    int atexit(void (*)());
}
struct MenuDialog : MenuWindow
{
    virtual void Run();
    int state;
    MenuSkin *skin;
    MenuPart *help;
    MenuDialog(void *);
};
MenuDialog::MenuDialog(void *p) : MenuWindow(p, 4, menuName, -1, -1, 0)
{
    if (!(menuReady & 1))
    {
        menuReady = menuReady | 1;
        smallPoints[0].Set(0, 0);
        smallPoints[1].Set(500, 0);
        smallPoints[2].Set(392, 109);
        smallPoints[3].Set(110, 108);
        atexit(closeSmallPoints);
    }
    if (!(menuReady & 2))
    {
        menuReady = menuReady | 2;
        widePoints[0].Set(0, 0);
        widePoints[1].Set(625, 0);
        widePoints[2].Set(490, 135);
        widePoints[3].Set(135, 135);
        atexit(closeWidePoints);
    }
    NavEntry *a;
    MenuPart *b;
    unsigned c;
    MenuPoint d[4];
    int e;
    Field();
    Field();
    if (navWindows->screen->width == 800)
    {
        a = menuWide;
        skin = new MenuSkin(widePoints);
    }
    else
    {
        a = menuNarrow;
        skin = new MenuSkin(smallPoints);
    }
    Field();
    Field();
    Field();
    Field();
    skin->Place(x, y);
    for (c = 0; c < 10; c++)
    {
        for (e = 0; e < 4; e++)
        {
            d[e].x = a->points[e * 2];
            d[e].y = a->points[e * 2 + 1];
        }
        b = new MenuPart(this, a->id, a->x, a->y, a->image, a->count, d);
        if (a->id == 9)
            help = b;
        a++;
    }
    state = 0;
    help->v53();
    help->Hide();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x494181
inline void Field()
{
    return;
}
extern "C" char *strcpy(char *, const char *);
struct SoundPrefs
{
    char pad[29];
    int fx, muteFx, muteOther, unused, other;
    char gap[80];
    int music, muteMusic;
    char device[120];
    int master, muteMaster;
    void Setfx(int v)
    {
        fx = v;
        return;
    }
    void Setmaster(int v)
    {
        master = v;
        return;
    }
    void Setmusic(int v)
    {
        music = v;
        return;
    }
    void Setother(int v)
    {
        other = v;
        return;
    }
    void SetmuteFx(int v)
    {
        muteFx = v;
        return;
    }
    void SetmuteMaster(int v)
    {
        muteMaster = v;
        return;
    }
    void SetmuteMusic(int v)
    {
        muteMusic = v;
        return;
    }
    void SetmuteOther(int v)
    {
        muteOther = v;
        return;
    }
    void Device(char *s)
    {
        strcpy(device, s);
        return;
    }
};
extern "C" SoundPrefs *soundPrefs;
struct SoundButton
{
    char pad[36];
    int id;
    char gap[92], checked;
    char tail[67];
    int value;
    int Current();
    void Text(int, char *, int);
};
struct SoundOwner
{
    char pad[112];
    int restart;
    void Apply(int);
    void Change()
    {
        restart = 1;
        return;
    }
};
struct SoundDialog
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Help();
    char pad[265];
    SoundOwner *owner;
    char gap[56];
    SoundButton *master, *fx, *gap1, *music, *gap2, *other;
    void End(int);
    void Defaults();
    void Click(SoundButton *, int);
};
void SoundDialog::Click(SoundButton *button, int msg)
{
    int a;
    char b[80];
    int c;
    struct
    {
        SoundPrefs *dev;
        SoundOwner *panel;
        SoundPrefs *p7;
        int v7;
        SoundPrefs *p6;
        int v6;
        SoundPrefs *p5;
        int v5;
        SoundPrefs *p4;
        int v4;
        SoundPrefs *p3;
        int v3;
        SoundPrefs *p2;
        int v2;
        SoundPrefs *p1;
        int v1;
        SoundPrefs *p0;
        int v0;
    } d;
    a = button->id;
    Field();
    switch (a)
    {
    case 2:
        owner->Apply(1);
        End(0);
        break;
    case 1:
        owner->Apply(0);
        End(0);
        break;
    case 9:
        Help();
        break;
    case 2048:
        Defaults();
        break;
    case 2601:
        Field();
        d.v0 = 100 - fx->value;
        d.p0 = soundPrefs;
        d.p0->fx = d.v0;
        Field();
        break;
    case 2600:
        Field();
        d.v1 = 100 - master->value;
        d.p1 = soundPrefs;
        d.p1->master = d.v1;
        Field();
        break;
    case 2602:
        Field();
        d.v2 = 100 - music->value;
        d.p2 = soundPrefs;
        d.p2->music = d.v2;
        Field();
        break;
    case 2603:
        Field();
        d.v3 = 100 - other->value;
        d.p3 = soundPrefs;
        d.p3->other = d.v3;
        Field();
        break;
    case 2303:
        Field();
        d.v4 = button->checked;
        d.p4 = soundPrefs;
        d.p4->muteFx = d.v4;
        Field();
        break;
    case 2301:
        Field();
        d.v5 = button->checked;
        d.p5 = soundPrefs;
        d.p5->muteMaster = d.v5;
        Field();
        break;
    case 2304:
        Field();
        d.v6 = button->checked;
        d.p6 = soundPrefs;
        d.p6->muteMusic = d.v6;
        Field();
        break;
    case 2302:
        Field();
        d.v7 = button->checked;
        d.p7 = soundPrefs;
        d.p7->muteOther = d.v7;
        Field();
        break;
    case 2502:
        if (msg == 500)
        {
            c = button->Current();
            if (c != -1)
            {
                button->Text(c, b, 80);
                d.dev = soundPrefs;
                strcpy(d.dev->device, b);
                Field();
                d.panel = owner;
                d.panel->restart = 1;
                Field();
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x431543
inline void Field()
{
    return;
}
struct MouseDelta
{
    int x, y;
};
struct MouseRect
{
    int l, t, r, b;
    MouseRect Intersect(MouseRect);
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    MouseRect Shift(MouseDelta p)
    {
        p.x += 0;
        l += p.x;
        t += p.y;
        r += p.x;
        b += p.y;
        return *this;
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
    void Top(int v)
    {
        t = v;
        return;
    }
    void Bottom(int v)
    {
        b = v;
        return;
    }
};
struct MouseObstacle
{
    char pad[20];
    MouseRect box;
    void Bounds(MouseRect &v)
    {
        v = box;
        return;
    }
};
struct AvoidPointer
{
    void Move(int, int);
};
struct AvoidUI
{
    char pad[212];
    AvoidPointer *pointer;
};
extern "C"
{
    extern AvoidUI *avoidUI;
    int abs(int);
}
struct AvoidArea
{
    char pad[4296];
    MouseObstacle *obstacle;
    void Adjust(int, int, MouseRect, int *, int *);
};
void AvoidArea::Adjust(int x, int y, MouseRect box, int *px, int *py)
{
    MouseDelta a;
    int b;
    MouseRect c, d;
    int e, f;
    MouseRect g;
    int h, i, j, k;
    a.x = a.y = 0;
    Field();
    d = box;
    g.l = g.t = g.r = g.b = 0;
    Field();
    if (!obstacle)
        return;
    obstacle->Bounds(c);
    a.x = *px - x;
    a.y = *py - y;
    d.Shift(a);
    g = d.Intersect(c);
    if (!g.Valid())
        return;
    Field();
    Field();
    f = d.r - c.l + 1;
    Field();
    Field();
    i = c.b - d.t + 1;
    if (*py == y)
        *px -= -(-f);
    else if (*px == x)
        *py += i;
    else
    {
        j = *px - x;
        k = *py - y;
        b = abs(k) < abs(j) ? abs(j) : abs(k);
        j = (j << 16) / b;
        k = (k << 16) / b;
        e = 0;
        h = 0;
        for (; b; b--)
        {
            e += j;
            h += k;
            Field();
            g.Left(d.l - (e >> 16));
            Field();
            g.Right(d.r - (e >> 16));
            Field();
            g.Top(d.t - (h >> 16));
            Field();
            g.Bottom(d.b - (h >> 16));
            g = g.Intersect(c);
            if (!g.Valid())
                break;
        }
        if (!b)
        {
            *px = x;
            *py = y;
        }
        else
        {
            *px -= -(-(e >> 16));
            *py -= -(-(h >> 16));
        }
    }
    avoidUI->pointer->Move(*px, *py);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x413b8e
inline void Field()
{
    return;
}
struct PatrolActor
{
    char pad[17];
    int frame;
    char gap[5];
    int life, face, last;
    char tail[57], flags;
};
struct PatrolWin
{
    char pad[204];
    int flags;
    char gap[16];
    int count;
};
extern "C"
{
    extern short patrolX, patrolY;
}
struct Patrol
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
    char pad[437];
    PatrolWin *win;
    char gap[140], state, mode;
    char more[656];
    int level;
    char next[13];
    int waiting;
    char rest[43];
    int frame;
    char extra[20], pending;
    int spawnX, spawnY, face;
    char data[36];
    int count, time, delay, unused, x, y;
    char tail[52];
    int timer, start;
    PatrolActor actors[15];
    char end[24];
    int frame2;
    void Base(int);
    PatrolActor *Spawn(int);
    void Speech(int, int, int);
    void Update();
    void Refresh();
    void Animate();
    void Place(int, int, int);
    void Cursor(int, int);
    void Tick(int);
};
void Patrol::Tick(int msg)
{
    PatrolActor *a;
    int b;
    Base(msg);
    switch (msg)
    {
    case 1:
        frame++;
        if (frame >= 7)
            frame = 0;
        frame2++;
        if (frame2 >= 7)
            frame2 = 0;
        a = actors;
        for (b = 0; b < 15; b++, a++)
            if (a->flags & 1)
            {
                a->frame++;
                if (a->frame >= 10)
                    a->frame = 0;
                a->life -= 52;
                if (a->life <= 0)
                    a->flags = a->flags | 4;
            }
        time--;
        if (!time)
        {
            if (level == -1)
                time = 190;
            else
            {
                if (pending)
                {
                    patrolX = spawnX;
                    patrolY = spawnY;
                    a = Spawn(0);
                    if (a)
                    {
                        a->flags = a->flags | 8;
                        a->life = 30000;
                        a->face = face;
                        a->last = -1;
                    }
                    pending = 0;
                }
                for (b = start; count >= b; b++)
                    Spawn(-1);
                count++;
                if (count > 15)
                    count = 15;
                time = delay;
            }
        }
        if (!(mode & 1))
        {
            timer--;
            if (!timer)
            {
                if (!((state | mode) & 2))
                {
                    Spawn(1);
                    Spawn(18);
                    Speech(73, 37, 0);
                    mode = 2;
                }
                else
                    Spawn(-1);
                timer = 190;
            }
        }
        b = waiting;
        Update();
        if (waiting != b)
            Refresh();
        Animate();
        break;
    case 2:
        if (mode != 1)
        {
            if (waiting)
            {
                waiting--;
            }
            Refresh();
        }
        Place(x, y, 3);
        break;
    case 101:
        if (win)
        {
            Field();
            if (win->flags & 8)
                break;
            win->count++;
            Cursor(0, 0);
        }
        break;
    }
    v61();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x460ee8
extern "C"
{
    extern int sentryBrush, sentryLevel, sentryLimit, sentryPulse;
    extern char sentryHelp[];
    void sentryPaint(int, int);
    void centerSentry(int, int);
    void sentryShow(int);
    void sentryList(int);
    void sentryOn(int);
    void sentryOff(int);
    void sentryChoose(int);
    __declspec(dllimport) int __stdcall SetBkMode(int, int);
    __declspec(dllimport) int __stdcall GetDesktopWindow();
    __declspec(dllimport) int __stdcall EndDialog(int, int);
    __declspec(dllimport) int __stdcall GetDlgItem(int, int);
    __declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
    __declspec(dllimport) int __stdcall EnableWindow(int, int);
    __declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
    __declspec(dllimport) int __stdcall KillTimer(int, int);
    __declspec(dllimport) int __stdcall WinHelpA(int, int, int, int);
    int __stdcall SentryDialog(int window, unsigned msg, unsigned w, int l)
    {
        int a, b;
        switch (msg)
        {
        case 43:
            sentryPaint(w, l);
            break;
        case 309:
        case 310:
        case 312:
            SetBkMode(w, 1);
            return sentryBrush;
        case 272:
            centerSentry(window, GetDesktopWindow());
            sentryShow(window);
            sentryList(window);
            if (sentryLimit - 0 < sentryLevel)
                EndDialog(window, 1);
            if (sentryLevel == 2)
            {
                a = GetDlgItem(window, 2753);
                SendMessageA(a, 241, 1, 0);
                break;
            }
            else
            {
                a = GetDlgItem(window, 2753);
                SendMessageA(a, 241, 0, 0);
            }
            EnableWindow(GetDlgItem(window, 2754), 0);
            SetTimer(window, 0, 500, 0);
            return 1;
            break;
        case 275:
            if (sentryPulse >= 3)
            {
                sentryOn(window);
                sentryPulse = 0;
            }
            else
            {
                sentryOff(window);
                sentryPulse++;
            }
            break;
        case 273:
            switch ((int)(w & 65535))
            {
            case 2754:
                sentryChoose(window);
                EnableWindow(GetDlgItem(window, 2754), 0);
                break;
            case 1:
                KillTimer(window, 0);
                EndDialog(window, 1);
                break;
            case 2:
                KillTimer(window, 0);
                EndDialog(window, 2);
                break;
            case 9:
                WinHelpA(window, (int)sentryHelp, 1, 74);
                break;
            case 2753:
                if (SendMessageA(GetDlgItem(window, 2753), 240, 0, 0))
                    sentryLevel = 2;
                else
                    sentryLevel = 0;
                break;
            case 2750:
                EnableWindow(GetDlgItem(window, 2754), 1);
                break;
            }
            if (((w >> 16) & 65535) == 2)
            {
                sentryChoose(window);
                EnableWindow(GetDlgItem(window, 2754), 0);
            }
            break;
        case 536:
            switch (w)
            {
            case 0:
                return 1;
            case 6:
            case 7:
                return 1;
            case 4:
                return 1;
            }
            break;
        case 83:
            b = l;
            WinHelpA(window, (int)sentryHelp, 1, 74);
            return 1;
        }
        return 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x41a2e8
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    void Area(int vl, int vt, int vr, int vb)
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
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 > vt)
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
struct AnimPort
{
    int pad[2], w, h;
    void Copy(int, int, AnimPort *, Rect);
    void Blit(int, int, AnimPort *);
};
struct AnimUI
{
    char pad[28];
    AnimPort *screen;
    void Begin(int);
    void End();
};
struct OverlayFrame
{
    AnimPort *image;
    int x, y;
    Rect box;
    int frame, id, count, cols, unused;
    AnimPort *other;
    int dx, dy, total, width, gap;
    Rect clip;
};
extern "C"
{
    extern AnimUI *animUI;
    extern char overlayOne[], overlayTwo[], overlayExtra[];
    int boxMagnitude(int);
}
struct OverlayView
{
    char pad[377];
    AnimPort *dot;
    void Extra(AnimPort *, OverlayFrame *, char *);
    void Draw(AnimPort *, OverlayFrame *);
};
void OverlayView::Draw(AnimPort *dst, OverlayFrame *p)
{
    char *a;
    int b, c;
    AnimPort *d;
    int e;
    Rect f, g;
    Field();
    if (animUI->screen == dst)
        animUI->Begin(0);
    e = p->frame % p->count;
    Field();
    c = (boxMagnitude(p->box.b - p->box.t) + 1) * (e / p->cols);
    Field();
    b = (boxMagnitude(p->box.r - p->box.l) + 1) * (e % p->cols);
    Field();
    Field();
    f.Set(b, c, b + boxMagnitude(p->box.r - p->box.l), c + boxMagnitude(p->box.b - p->box.t));
    dst->Copy(p->x, p->y, p->image, f);
    Field();
    if (animUI->screen == dst)
        animUI->End();
    if (p->id == 34)
        Extra(dst, p, overlayExtra);
    if (!p->other)
        return;
    Field();
    if (animUI->screen == dst)
        animUI->Begin(0);
    e = p->frame % p->total;
    Field();
    c = (boxMagnitude(p->clip.b - p->clip.t) + 1) * (e / p->width);
    Field();
    b = (boxMagnitude(p->clip.r - p->clip.l) + 1) * (e % p->width);
    Field();
    Field();
    g.Area(b, c, b + boxMagnitude(p->clip.r - p->clip.l), c + boxMagnitude(p->clip.b - p->clip.t));
    dst->Copy(p->x + p->dx, p->dy + p->y, p->other, g);
    if (p->id == 32)
        a = overlayOne;
    else
        a = overlayTwo;
    a += p->frame * 2;
    d = dot;
    b = *a++;
    Field();
    Field();
    dst->Blit(p->x + b - d->w / 2, *a + p->y - d->h / 2, d);
    Field();
    if (animUI->screen == dst)
        animUI->End();
    return;
}
#endif
