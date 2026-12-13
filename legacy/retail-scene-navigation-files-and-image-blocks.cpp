#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e8fdf
struct BlockPoint
{
    int x, y;
};
struct JpegComponent
{
    unsigned char id, factor, rest[6];
};
struct JpegImage
{
    char pad[0x21];
    unsigned char channels;
    int maxX, maxY, blockCount, columns;
    char gap[8];
    short *samples;
    int map[10];
    JpegComponent comp[4];
    char toPixels[0x1e2a - 0x86];
    unsigned char *pixels;
    void PlaceMCU(BlockPoint);
};
void JpegImage::PlaceMCU(BlockPoint point)
{
    struct
    {
        unsigned sub;
        int repeatX, scaleY, component;
    } g;
    struct
    {
        int stride;
        unsigned char *base;
        int sx, repeatY;
        short *src;
        int sy, block, dy, dx, scaleX, step;
        unsigned char *dst;
        int previous, by, bx;
    } f;
    f.step = channels;
    f.stride = (maxX + 0) * columns * 8;
    f.base = pixels;
    f.base += (point.y * (f.stride) + point.x) * f.step;
    f.previous = -1;
    f.stride *= channels;
    for (f.block = 0; f.block < blockCount; f.block++)
    {
        f.src = (samples - 0 - 0 - 0) + f.block * 64;
        g.component = map[f.block];
        if ((f.previous - 0 - 0 - 0 - 0) != g.component)
        {
            f.bx = 0;
            f.by = 0;
            g.sub = 0;
            f.previous = g.component;
        }
        else
        {
            g.sub++;
            f.bx = g.sub & 1;
            f.by = (g.sub >> 1) & 1;
        }
        f.dx = (comp[g.component].factor >> 4) & 15;
        f.dy = comp[g.component].factor & 15;
        f.scaleX = maxX / f.dx;
        g.scaleY = maxY / f.dy;
        f.dx = (f.scaleX + 0) * f.step * 8;
        f.dy = g.scaleY * 8;
        f.dst = f.base + (((f.stride + 0) * f.by - 0) * (f.dy) + (f.bx - 0 - 0 - 0) * f.dx + g.component);
        for (f.sy = 0; f.sy < 8; f.sy++, f.src += 8)
            for (f.repeatY = 0; (f.repeatY + 0) < g.scaleY; f.repeatY++, f.dst += f.stride - f.dx, f.src -= 8)
                for (f.sx = 0; f.sx < 8; f.sx++, f.src++)
                    for (g.repeatX = 0; g.repeatX < (f.scaleX + 0); g.repeatX++, f.dst += f.step)
                        *f.dst = (unsigned char)*f.src;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50a858
inline void Field()
{
    return;
}
struct VisitPlane
{
    float x, y, z, d;
    int pad;
};
struct VisitFace
{
    short a, b, plane, m;
    unsigned key;
};
struct VisitNode
{
    short front, back, parent;
    VisitFace face;
};
struct VisitSet
{
    int pad[2];
    unsigned *mask;
};
extern "C"
{
    extern float visitNear, visitFar;
}
struct VisitTree
{
    int pad[23];
    VisitPlane *planes;
    int extra[2];
    VisitNode *nodes;
    int gap;
    union {
        struct
        {
            float x, y, z;
        };
        float position[3];
    };
    int more[2];
    VisitFace *dest;
    VisitSet *set;
    void Visit(int);
};
void VisitTree::Visit(int index)
{
    VisitNode *a;
    float b;
    VisitPlane *c;
    int d, e;
    a = nodes + (index & 0x7fff);
    c = planes + a->face.plane;
    Field();
    if ((b = ((float *)&y)[0] * c->y + position[2] * c->z + (double)x * c->x - c->d) < visitNear)
    {
        if (a->front)
            Visit(a->front);
        if (a->back)
            Visit(a->back);
    }
    else
    {
        if (a->back)
            Visit(a->back);
        if (b > visitFar)
        {
            d = (a->face.key & 0x7fe0) >> 5;
            e = a->face.key & 31;
            Field();
            if ((set->mask[d] >> e) & 1)
                *dest++ = a->face;
        }
        if (a->front)
            Visit(a->front);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4084fd
inline void Field()
{
    return;
}
struct HoverHost
{
    void Cursor(int);
};
struct HoverData
{
    int pad[41], id;
};
struct HoverTarget
{
    int Hit(int, int);
};
extern "C"
{
    extern HoverHost *hoverHost;
    extern HoverData *hoverData;
    extern int hoverLock;
}
struct SceneHover
{
    char pad[44];
    int flags;
    char gap[92];
    int state, mode, unused, inside, extra, l, t, r, b;
    char tail[44];
    int bottom, pad2[3];
    HoverTarget *target;
    void Outside();
    void Change();
    void Reset(int);
    int IsActive()
    {
        return mode == 6 ? 1 : 0;
    }
    unsigned long Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
    void Enter();
    void Exit(int);
    int Move(int, int);
};
int SceneHover::Move(int x, int y)
{
    int a;
    HoverData *b;
    a = 0;
    if (Visible())
    {
        Field();
        {
            switch (mode)
            {
            case 5:
            case 6:
                a = target->Hit(x, y);
                if (!a && !IsActive())
                    Outside();
                break;
            case 2:
                a = Hit(x, y);
                if (a)
                    Enter();
                break;
            case 3:
                a = Hit(x, y);
                if (!a)
                    Exit(1);
                break;
            case 7:
                a = target->Hit(x, y);
                if (a)
                    Change();
                else
                {
                    Field();
                    if (bottom + 60 < y)
                        Reset(1);
                }
                break;
            default:
                a = Hit(x, y);
                break;
            }
            if (a && !inside)
            {
                inside = 1;
                hoverHost->Cursor(5);
                b = hoverData;
                b->id = 0xabcd;
                Field();
            }
            inside = a;
        }
    }
    return a;
}
#endif

#if RETAIL_ROUTINE == 0x4789dc
struct TapControl;
struct TapHost
{
    void Cancel(int, TapControl *);
};
struct TapKeys
{
    void Read(char *);
};
struct TapMotion
{
    void Turn(float);
    void Move(float);
    void Slide(float);
    void Pitch(float);
    void Lift(float);
};
extern "C"
{
    extern TapHost *tapHost;
    extern TapKeys tapKeys;
    extern TapMotion *tapMotion;
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}
extern "C"
{
    extern float axisCenter, axisLow, axisHi;
    __declspec(dllimport) int __stdcall GetSystemMetrics(int);
}
inline void Field()
{
    return;
}
struct AxisInput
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
    virtual void Release(int, int);
    char pad[140];
    int mode, gap[35], active, extra[4], left, top, w, h, lastX, lastY;
    int Direct()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    void Base(int, int);
    void Drag(int, int);
};
void AxisInput::Drag(int x, int y)
{
    float a;
    int b;
    float c, d;
    int e;
    char f[20];
    int g;
    Field();
    if (0)
        return;
    if (!Direct())
        Base(x, y);
    else if (active)
    {
        if (!(GetAsyncKeyState(GetSystemMetrics(23) ? 2 : 1) & 0x8000))
        {
            Release(x, y);
            return;
        }
        tapKeys.Read(f);
        a = 1;
        e = GetAsyncKeyState(f[14]);
        if (e)
            a = 2;
        b = GetAsyncKeyState(f[12]);
        if (b)
            a = 1.5;
        g = GetAsyncKeyState(f[15]);
        if (g)
            a = 0.25;
        if ((c = axisCenter - float(x - left) / w) < axisLow)
            c = -1;
        if ((volatile float &)c > 1.0f)
            c = 1;
        if ((d = axisCenter - float(y - top) / this->h) < axisLow)
            d = -1;
        if ((volatile float &)d > 1.0f)
            d = 1;
        c = ((float *)&a)[0] * (volatile float &)c;
        d = ((float *)&a)[0] * (volatile float &)d;
        tapMotion->Pitch(c);
        tapMotion->Slide(d);
        lastX = x;
        lastY = y;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49a3e9
inline void Field()
{
    return;
}
extern "C"
{
    char *_strupr(char *);
    __declspec(dllimport) unsigned long __stdcall GetCurrentDirectoryA(unsigned long, char *);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    unsigned strlen(const char *);
    int strcmp(const char *, const char *);
    int sprintf(char *, const char *, ...);
    extern char fileMask[];
}
struct StoredFile
{
    char drive, pad, name[13], path[323];
    int refs;
};
struct FileIndex
{
    void First();
    int Last();
    StoredFile *Current();
    void Next();
    StoredFile *Find(char *);
};
StoredFile *FileIndex::Find(char *p)
{
    char a[256];
    int b;
    char c[272];
    StoredFile *d;
    b = 0;
    _strupr(p);
    if (p[1] != 58)
    {
        GetCurrentDirectoryA(256, a);
        if (a[strlen(a) - 1] != 92)
            strcat(a, "\\");
        strcat(a, p);
    }
    else
        strcpy(a, p);
    Field();
    First();
    for (b = 0; Last() >= b; b++)
    {
        Field();
        Field();
        Field();
        sprintf(c, fileMask, Current()->drive, Current()->path, Current()->name);
        if (!strcmp(c, a))
        {
            d = Current();
            Field();
            d->refs++;
            Field();
            return Current();
        }
        else
        {
            Field();
            Next();
        }
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x41333c
struct GridStep
{
    int x, y;
};
extern "C"
{
    extern GridStep stepOffsets[];
    int abs(int);
}
struct WalkerGrid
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
    virtual void Update();
    char pad[0xb70];
    int blocked;
    void Direction(int, int, int *, int *);
    int Allowed(int, int, int, int);
    void Place(int, int);
    void Draw(int, int, int);
    void Walk(int *, int *, int, int, int, int);
};
void WalkerGrid::Walk(int *x, int *y, int u, int v, int tx, int ty)
{
    int a, b, c, d, e, f, g, h, i, j, k;
    i = tx - *x;
    k = ty - *y;
    if (!(k | i))
        return;
    a = abs(k) > abs(i) ? abs(k) : abs(i);
    for (c = 0; c < a; c++)
    {
        h = *x;
        j = *y;
        i = tx - *x;
        k = ty - *y;
        if (!(k | i))
            break;
        Direction(i, k, &g, &e);
        for (d = 0; d <= 2; d++)
        {
            f = (d + 0) * e;
            b = ((f ^ 0) + g) & 7;
            h = stepOffsets[b].x + *x;
            j = stepOffsets[b].y + *y;
            if (Allowed(h, j, u, v))
            {
                *x = h;
                *y = j;
                break;
            }
            if (!d)
                continue;
            b = (g - f) & 7;
            h = stepOffsets[b].x + *x;
            j = stepOffsets[b].y + *y;
            if (Allowed(h, j, u, v))
            {
                *x = h;
                *y = j;
                break;
            }
        }
        if (d <= 2)
        {
            Place(*x, *y);
            Draw(*x, *y, 3);
            Update();
        }
        else
            blocked++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x5074a7
inline void Field()
{
    return;
}
extern "C"
{
    extern float pathTolerance, pathZero;
    double fabs(double);
}
struct WayPoint
{
    float x, y, z;
};
struct WayEntry
{
    float pad[4], count, height;
};
struct HeightPath
{
    int active, total, place, n;
    char *data;
    WayEntry *cursor;
    WayPoint start, end;
    float Follow();
    float Test(WayEntry *);
    float Move(float *, float *, float *, WayPoint, WayPoint);
};
float HeightPath::Move(float *y, float *p, float *q, WayPoint u, WayPoint v)
{
    WayEntry *a;
    float b;
    int c;
    char *d;
    int e;
    float f;
    d = data;
    f = *y;
    b = 0;
    e = active;
    start = u;
    end = v;
    if (active)
        f = Follow();
    if (!active)
        for (c = 0; total > c; c++, d += ((n + 1) * 24) & ~3)
        {
            a = (WayEntry *)d;
            n = (int)a->count;
            Field();
            Field();
            if (fabs(a->height - *y) < pathTolerance)
            {
                a++;
                if (Test(a) > pathZero)
                {
                    active = 1;
                    place = 0;
                    cursor = a;
                    f = Follow();
                    break;
                }
            }
            else
            {
                a = (WayEntry *)(n * 24 + (int)d);
                Field();
                Field();
                if (fabs(a->height - *y) < pathTolerance)
                {
                    if (Test(a) < pathZero)
                    {
                        active = 1;
                        place = n;
                        cursor = a + 1;
                        f = Follow();
                        break;
                    }
                }
            }
        }
    if (*y != f)
    {
        b = f - *y;
        *p += b;
        *q += b;
        *y = f;
    }
    return b;
}
#endif

#if RETAIL_ROUTINE == 0x48f383
struct ItemNode
{
    int pad[3], mode;
};
struct ItemHost
{
    void Pause(int, int);
    void Resume(int, int);
    void Help(void *, int);
};
extern "C"
{
    extern ItemHost *itemHost, *itemHelp;
    void itemOptions();
}
struct ItemPanel
{
    char pad[0x1f9], busy, modal, gap[0x333 - 0x1fb];
    ItemNode *current;
    char extra[0x7c7 - 0x337], key1, key2, key3;
    void End(int);
    void Dismiss();
    void Select(ItemNode *, int);
    void Open(ItemNode *);
    void Close(ItemNode *);
    void Activate(ItemNode *);
    void Key(int);
};
void ItemPanel::Key(int k)
{
    if (modal)
    {
        if (k == 27)
            End(0);
        else
            Dismiss();
        return;
    }
    if (busy && k != 27 && k != 112 && k != 115)
        return;
    switch (k)
    {
    case 39:
        Select(current, 1);
        break;
    case 37:
        Select(current, -1);
        break;
    case 38:
    case 40:
        if (!current->mode)
            Open(current);
        else if (current->mode == 1)
            Close(current);
        break;
    case 32:
        Activate(current);
        break;
    case 27:
        End(0);
        break;
    case 112:
        itemHost->Pause(0, -1);
        itemHelp->Help(this, 924);
        itemHost->Resume(0, -1);
        break;
    case 115:
        itemHost->Pause(0, -1);
        itemOptions();
        itemHost->Resume(0, -1);
    default:
        if (key1 == k || key2 == k)
            Close(current);
        else if (key3 == k)
            Open(current);
        break;
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x5063b0
inline void Field()
{
    return;
}
extern "C"
{
    extern float edgeLimit, edgeNegative, searchEdgeZero;
}
struct ViewPoint
{
    float x, y, z;
};
struct ViewEdge
{
    int start, end, flags;
};
struct ViewGroup
{
    int pad, count;
    ViewEdge *edges;
};
struct EdgeSearch
{
    int pad[3];
    ViewPoint *points;
    int gap[6];
    ViewGroup *groups;
    int index;
    ViewEdge *Next(ViewEdge *, float);
};
ViewEdge *EdgeSearch::Next(ViewEdge *prev, float depth)
{
    ViewPoint a, b;
    ViewEdge *c;
    float d;
    Field();
    Field();
    if (prev)
    {
        c = prev + 1;
        if (c - groups[index].edges >= groups[index].count)
            return 0;
    }
    else
        c = groups[index].edges;
    depth += edgeLimit;
    while (c - groups[index].edges < groups[index].count)
    {
        a = points[c->start];
        b = points[c->end];
        if ((a.x < edgeNegative && b.x < edgeNegative) || (a.x > edgeLimit && b.x > edgeLimit) ||
            (a.z < searchEdgeZero && b.z < searchEdgeZero))
        {
            c++;
            continue;
        }
        if (a.z > depth && b.z > depth)
        {
            c++;
            continue;
        }
        if (b.x < a.x)
            d = ((float *)&b.z)[0] * a.x - a.z * b.x;
        else
            d = a.z * b.x - ((float *)&b.z)[0] * a.x;
        if (d < searchEdgeZero)
        {
            c++;
            continue;
        }
        return c;
    }
    return 0;
}
#endif
