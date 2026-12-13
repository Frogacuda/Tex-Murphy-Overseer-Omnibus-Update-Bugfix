#pragma pack(1)
#if RETAIL_ROUTINE == 0x48c98d
struct TileMask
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
    virtual int Pixel(int, int);
};
struct Area
{
    int l, t, r, b;
    int Contains(int x, int y)
    {
        return l <= x && x <= r && t <= y && y <= b ? 1 : 0;
    }
};
struct TargetTile
{
    int state, x, y;
    char pad[12];
    int count, unused;
    TileMask *mask;
    char gap[16];
    Area bounds;
    char tail[37];
    TargetTile *next;
};
struct TileSweep
{
    char pad[0x7a5];
    TargetTile *head;
    void Clear(TargetTile *);
    int Sweep(int, int, int);
};
int TileSweep::Sweep(int x, int y, int end)
{
    struct
    {
        int sx, dir, swap, ex, sy, hit;
        TargetTile *p;
    } f;
    if ((end - 0) < x)
    {
        f.swap = x;
        x = end;
        end = f.swap;
        f.dir = -1;
    }
    else
        f.dir = 1;
    f.hit = 0;
    for (f.p = head; f.p; f.p = f.p->next)
    {
        if (f.p->state == 1 && f.dir == -1)
            continue;
        f.sx = x - f.p->x;
        f.sy = y - f.p->y;
        f.ex = end - f.p->x;
        for (; f.sx <= f.ex; f.sx++)
        {
            if (!f.p->bounds.Contains(f.sx, f.sy))
                continue;
            if (!f.p->mask->Pixel(f.sx, f.sy))
            {
                --f.p->count;
                if (!f.p->count)
                    Clear(f.p);
                f.hit = 1;
                break;
            }
        }
        if (f.hit)
            break;
    }
    return f.hit;
}
#endif

#if RETAIL_ROUTINE == 0x5066d6
struct Vec
{
    float x, y, z;
};
struct Edge
{
    int first, second;
    float length;
};
extern "C" float edgeMin, edgeSolverZero, edgeBias;
inline void Field()
{
    return;
}
struct EdgeSolver
{
    char pad[12];
    Vec *points;
    Vec normal;
    float Solve(float, Edge *);
};
float EdgeSolver::Solve(float z, Edge *e)
{
    struct
    {
        float len, dz;
        Vec tmp;
        float width, amount;
        Vec b;
        float cross;
    } f;
    Vec a;
    float w;
    struct
    {
        float out, distance, left;
    } zz;
    f.len = e->length;
    Field();
    Field();
    Field();
    a = points[e->first];
    f.b = points[e->second];
    if (f.b.x < a.x)
    {
        f.tmp = a;
        a = f.b;
        f.b = f.tmp;
    }
    if ((f.width = f.b.x - a.x) < edgeMin)
        return z;
    zz.left = a.z - z;
    w = f.b.z - z;
    if ((zz.distance = (f.cross = f.b.x * zz.left - a.x * w) / f.len) < edgeSolverZero)
    {
        zz.out = z - (edgeBias - zz.distance) * f.len / f.width;
        f.dz = f.b.z - a.z;
        normal.x = (f.amount = (z - zz.out) * f.dz / f.len) * f.width / f.len;
        normal.z = f.dz * f.amount / f.len;
        return zz.out;
    }
    return z;
}
#endif

#if RETAIL_ROUTINE == 0x469296
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Ink
{
    unsigned char data[4];
};
struct LineSurface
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
    virtual void Color(Ink *, int, int, int);
    char pad[0x4c - 4];
    int x, y, unused, style;
    short reserved;
    unsigned short mode : 3, enabled : 1, pen : 4, pad2 : 8;
    void Set(int, int);
    void Line(int, int);
};
struct PathPanel
{
    char pad[0x120b];
    unsigned char path[1];
    void Outline(LineSurface *, int, int, int);
};
void PathPanel::Outline(LineSurface *s, int x, int y, int n)
{
    struct
    {
        short *index;
        unsigned char *p;
    } a;
    int b, c;
    struct
    {
        int sy, sx;
    } d;
    Point e;
    Ink f;
    Point g;
    Point h;
    struct
    {
        int x, y;
    } i;
    Point j;
    struct
    {
        int x, y;
    } k;
    a.index = (short *)path;
    if (*a.index <= n)
        return;
    a.index += n + 1;
    a.p = path + *a.index;
    d.sx = *a.p++;
    d.sy = *a.p++;
    i.y = s->y;
    i.x = s->x;
    h.x = i.x;
    h.y = i.y;
    Field();
    s->x = d.sx + x;
    s->y = d.sy + y;
    e = h;
    Field();
    s->Color(&f, 190, 120, 11);
    while (*a.p != 255)
    {
        b = *a.p++;
        c = *a.p++;
        s->Line(x + b, y + c);
        k.y = s->y;
        k.x = s->x;
        j.x = k.x;
        j.y = k.y;
        Field();
        s->x = x + b;
        s->y = y + c;
        g = j;
        Field();
    }
    s->Line(d.sx + x, d.sy + y);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4568a3
inline void Field()
{
    return;
}
struct Bounds
{
    int l, t, r, b;
    int Contains(int x, int y)
    {
        return l <= x && x <= r && t <= y && y <= b ? 1 : 0;
    }
};
struct KeyButton
{
    char pre[20];
    Bounds box;
    char gap[8];
    int flags;
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
};
struct KeyRow
{
    KeyButton *button;
    char data[7];
};
struct KeyMap
{
    char pad[32];
    int current, previous;
    int Hit(int, int);
};
struct KeyConfig
{
    char pad[0x101];
    KeyMap *map;
    char gap[14];
    KeyRow rows[20];
    int active, count;
    int Apply();
    void End(int);
    void Select(int);
    void Click(int, int);
};
void KeyConfig::Click(int x, int y)
{
    struct
    {
        KeyMap *save;
        KeyButton *btn;
        Bounds box;
        int i;
        KeyRow *p;
    } f;
    if (map->Hit(x, y) >= 0)
    {
        if (!Apply())
            End(0);
        else
        {
            f.save = map;
            f.save->previous = f.save->current;
            Field();
        }
    }
    else
    {
        f.p = rows;
        for (f.i = 0; f.i < count; f.i++)
        {
            if (f.p->button->Visible())
            {
                f.btn = f.p->button;
                f.box = f.btn->box;
                Field();
                if (f.box.Contains(x, y))
                {
                    if (active == f.i)
                        Select(-1);
                    else
                        Select(f.i);
                    break;
                }
            }
            f.p++;
        }
        if (f.i >= count)
            Select(-1);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x425f6b
inline void Field()
{
    return;
}
struct Bounds
{
    int l, t, r, b;
};
struct NumFont
{
    int Width(char *);
};
struct NumSurface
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
    virtual void Ink(int *, int, int, int);
    char pad[84];
    int style;
    char more[8];
    NumFont *font;
    void Fill(Bounds);
    void Draw(int, int, char *);
};
extern "C"
{
    extern short displayedNumber;
    extern char counterFormat[];
    int sprintf(char *, const char *, ...);
    int boxMagnitude(int);
}
struct NumberView
{
    char pad[12];
    NumSurface *surface;
    char gap[0xde - 16];
    int last, unused;
    NumFont *font;
    char extra[16];
    Bounds box;
    void Refresh();
};
void NumberView::Refresh()
{
    struct
    {
        NumSurface *first;
        int style;
        NumSurface *second;
        NumFont *face;
        int cyan, black, x;
        char text[60];
    } f;
    Field();
    if ((short)(displayedNumber + 0) == ((const volatile int &)last))
        return;
    f.first = surface;
    f.style = f.first->style;
    f.first->style = 1;
    Field();
    surface->Ink(&f.black, 0, 0, 0);
    surface->Fill(box);
    surface->Ink(&f.cyan, 0, 148, 252);
    f.face = font;
    f.second = surface;
    f.second->font = f.face;
    Field();
    Field();
    last = displayedNumber;
    sprintf(f.text, counterFormat, last);
    Field();
    Field();
    f.x = box.l + (boxMagnitude(box.r - box.l) + 1 - font->Width(f.text)) / 2;
    Field();
    surface->Draw(f.x, box.t + 2, f.text);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4199ae
extern "C"
{
    int boxMagnitude(int);
    int abs(int);
}
#pragma intrinsic(abs)
inline void Field()
{
    return;
}
struct Bounds
{
    int l, t, r, b;
};
struct PuzzleItem
{
    char pad[8];
    Bounds box;
    char rest[9];
    unsigned char kind;
};
struct MagnetBoard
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
    virtual void Move(int, int);
    char pad[0x10d - 4];
    int x, y, range;
    char gap[0x13c - 0x119];
    short goalX, goalY;
    char other[0x544 - 0x140];
    PuzzleItem *item;
    void Select(int);
    void Snap();
};
void MagnetBoard::Snap()
{
    struct
    {
        Bounds *h, *w;
        int dy, dx, top, left;
    } f;
    if (!item)
        return;
    if (item->kind == 2 || item->kind == 6)
        return;
    Field();
    f.w = &item->box;
    Field();
    f.h = &item->box;
    Field();
    f.left = item->box.l + ((boxMagnitude(f.w->r - f.w->l) + 1) - (boxMagnitude(f.h->b - f.h->t) + 1)) / 2;
    f.top = item->box.t;
    Field();
    f.dx = goalX - f.left;
    if (abs(f.dx) <= (range - 0))
    {
        f.dy = goalY - f.top;
        if (abs(f.dy) <= (range - 0))
        {
            Select(39);
            Field();
            f.dx = goalX - item->box.l;
            Move((x - 0) + f.dx, (y - 0) + f.dy);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f575a
struct FrameSlot
{
    char *source, *decoded;
    int width, height, stride, index, flags, offset;
};
struct MovieCache
{
    char pad[0x18c];
    FrameSlot *frames;
    int count;
    int Clear();
};
int MovieCache::Clear()
{
    int i;
    for (i = 0; i < count; i++)
    {
        if (frames[i].source)
        {
            delete[] frames[i].source;
            frames[i].source = 0;
        }
        if (frames[i].decoded)
        {
            delete[] frames[i].decoded;
            frames[i].decoded = 0;
        }
        frames[i].height = 0;
        frames[i].width = 0;
        frames[i].stride = 0;
        frames[i].index = -1;
        frames[i].flags = 0;
        frames[i].offset = 0;
    }
    count = 0;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4923e1
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Bounds
{
    int l, t, r, b;
};
struct LetterCanvas
{
    void *Save(int, int, int, int);
};
struct LetterHost
{
    void Set(void *, int);
    void Timer(void *, int, int);
};
extern "C"
{
    extern Bounds letterArea;
    extern LetterHost *letterHost;
    extern unsigned char codeSolved;
    void *memset(void *, int, unsigned);
}
#pragma intrinsic(memset)
struct LetterPanel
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
    char pad[0xfd];
    LetterCanvas *canvas;
    char gap[0x4db - 0x105];
    void *saved;
    char spare[0x549 - 0x4df];
    char text[106];
    void Prepare();
    void Draw(int);
    int Check();
    void Start();
};
void LetterPanel::Start()
{
    Point a;
    Bounds b;
    struct
    {
        int l, t, r, b;
    } c;
    Point d;
    a.x = 311;
    a.y = 162;
    Field();
    Prepare();
    d = a;
    c.b = letterArea.b + d.y;
    c.r = letterArea.r + d.x;
    c.t = letterArea.t + d.y;
    c.l = letterArea.l + d.x;
    if (1)
    {
        if ((c.l * 1) < c.r)
        {
            b.l = c.l;
            b.r = c.r;
        }
        else
        {
            b.l = c.r;
            b.r = c.l;
        }
        if (c.t < c.b)
        {
            b.t = c.t;
            b.b = c.b;
        }
        else
        {
            b.t = c.b;
            b.b = c.t;
        }
    }
    else
    {
        b.l = c.l;
        b.r = c.r;
        b.t = c.t;
        b.b = c.b;
    }
    Field();
    Field();
    saved = canvas->Save(b.l, b.t, b.r, b.b);
    if (!text[0])
    {
        memset(text, 32, 106);
        text[105] = 0;
    }
    Draw(0);
    letterHost->Set(this, 1);
    v43();
    letterHost->Timer(this, 0, 250);
    if (Check())
    {
        codeSolved = 1;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x444a83
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" unsigned tickRemainder;
inline void Field()
{
    return;
}
struct EventClock
{
    char pad[0x14f];
    unsigned short ticks[32];
    unsigned char active[32];
    char gap[0x2002 - 0x1af];
    int count;
    unsigned last;
    int reset;
    void Update();
};
void EventClock::Update()
{
    struct
    {
        unsigned now;
        int i;
        unsigned rem;
    } f;
    f.now = GetTickCount();
    Field();
    if (reset)
    {
        last = f.now;
        reset = 0;
        Field();
    }
    if (count)
    {
        if ((last - 0) <= f.now)
            tickRemainder += f.now - last;
        else
            tickRemainder = f.now;
        if (tickRemainder > 100)
        {
            f.rem = tickRemainder % 100;
            tickRemainder /= 100;
            for (f.i = 0; f.i < 32; f.i++)
            {
                Field();
                if (active[f.i])
                {
                    Field();
                    if ((ticks[f.i] + 0) < tickRemainder)
                    {
                        ticks[f.i] = 0;
                        active[f.i] = 0;
                        --count;
                    }
                    else
                        ticks[f.i] -= (unsigned short)tickRemainder;
                }
            }
            tickRemainder = f.rem;
        }
    }
    last = f.now;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x457684
inline void Field()
{
    return;
}
struct DiscConfig
{
    char pad[0x170];
    char drives[8];
    int count;
    int Count()
    {
        return count;
    }
};
struct Root
{
    char path[30];
};
extern "C"
{
    extern DiscConfig *discConfig;
    extern Root scanRoots[];
    extern unsigned char driveMask, localMask;
    int optical(char);
    int fixedDrive(char);
    int remoteDrive(char);
    void readVolume(char, char *);
    unsigned char scanBit(int);
    extern char discPrefix[], volumeFormat[];
    int sprintf(char *, const char *, ...);
    int _stricmp(const char *, const char *);
    void ScanVolumes();
}
extern "C" void ScanVolumes()
{
    struct
    {
        char drive;
        char pad[3];
        int i;
        char expected[32], actual[32];
    } f;
    localMask = 0;
    driveMask = 0;
    for (f.i = 0; f.i < discConfig->Count(); f.i++)
    {
        f.drive = discConfig->drives[f.i];
        Field();
        scanRoots[f.i].path[0] = f.drive;
        scanRoots[f.i].path[1] = 58;
        scanRoots[f.i].path[2] = 92;
        scanRoots[f.i].path[3] = 0;
        if (optical(f.drive))
        {
            readVolume(f.drive, f.actual);
            sprintf(f.expected, volumeFormat, discPrefix, f.i + 1);
            if (!_stricmp(f.expected, f.actual))
                driveMask |= scanBit(f.i + 1);
        }
        else if (fixedDrive(f.drive) || remoteDrive(f.drive))
        {
            driveMask |= scanBit(f.i + 1);
            localMask |= scanBit(f.i + 1);
            Field();
        }
    }
    return;
}
#endif
