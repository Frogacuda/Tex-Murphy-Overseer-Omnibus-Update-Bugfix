#pragma pack(1)
#if RETAIL_ROUTINE == 0x426ae6
inline void Field()
{
    return;
}
struct Slot
{
    char pad[10];
    char flags;
};
struct Link
{
    char prefix[2];
    char id, pad[2], group, rest[3];
};
struct Catalog
{
    short count, start, pad[3], entries[1];
};
extern "C"
{
    extern char flagState[], indexMap[], *groupMap[];
    extern Link linkMap[];
}
struct FlagPanel
{
    char pad[41];
    Slot slots[15];
    int gap, choice, limit;
    Slot *Find(int);
    void Update();
};
void FlagPanel::Update()
{
    struct
    {
        int start;
        char *list;
        int id, i;
        Catalog *cat;
        int n;
        short *entry;
        Slot *s;
    } f;
    f.s = slots;
    for (f.i = 0; f.i < 15; f.i++)
    {
        if (!(f.s->flags & 2))
            f.s->flags &= ~1;
        f.s++;
    }
    Field();
    f.cat = (Catalog *)(flagState + 0x10fb);
    f.n = f.cat->count;
    f.start = f.cat->start;
    if ((f.start + 0) < f.n)
    {
        f.n -= f.start - 0;
        f.entry = &((short *)((char *)f.cat + 10))[f.start];
        if (limit < f.n)
            f.n = limit;
        for (; f.n; f.n--)
        {
            if (*f.entry != -1)
            {
                f.id = indexMap[*f.entry];
                if (f.id != -1)
                {
                    f.s = Find(linkMap[f.id].id);
                    if (f.s)
                        f.s->flags |= 1;
                }
            }
            f.entry++;
        }
    }
    if (choice >= 0)
    {
        f.list = groupMap[linkMap[choice].group];
        for (f.i = 0; f.i < 6; f.i++)
        {
            f.id = *f.list++;
            if (f.id != 255)
            {
                f.s = Find(linkMap[f.id].id);
                if (f.s)
                    f.s->flags |= 1;
            }
            else
                break;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x5072b6
struct TrackNode
{
    float x, y, u, v, area, height;
};
extern "C" float trackZero, trackOne;
struct HeightTrack
{
    int active, pad, index, count, unk;
    TrackNode *current;
    int gap[3];
    float x, z, y;
    float Side(TrackNode *);
    float Height();
};
float HeightTrack::Height()
{
    float a;
    struct
    {
        float x, d;
        TrackNode *next;
        int moved;
        float t, last, v;
    } f;
    float w;
    TrackNode *z;
    f.last = 0;
    f.next = current;
    z = f.next - 1;
    f.moved = 0;
    while (index < count && (f.d = Side(f.next) > 0))
    {
        z = f.next;
        f.next++;
        index++;
        f.moved = 1;
        f.last = f.d;
    }
    if (f.moved && index >= count)
    {
        active = 0;
        return z->height;
    }
    if (!f.moved)
    {
        while (index > 0 && (f.d = Side(z) < 0))
        {
            f.next = z;
            z--;
            index--;
            f.last = f.d;
        }
        if (index <= 0)
        {
            active = 0;
            return z->height;
        }
    }
    f.d = f.last;
    current = f.next;
    f.x = z->x - x;
    a = z->y - y;
    w = z->u - x;
    f.v = z->v - y;
    f.d = f.x * f.v - w * a;
    f.t = f.d / z->area;
    if (f.t < trackOne)
        return (z->height - z[-1].height) * f.t / trackOne + z[-1].height;
    return z->height;
}
#endif

#if RETAIL_ROUTINE == 0x42f709
inline void Field()
{
    return;
}
struct Area
{
    int l, t, r, b;
};
struct XY
{
    int x, y;
};
struct DragSurface
{
    int pad[2];
    Area box;
    void Draw(int, int, DragSurface *, Area);
};
struct DragHost
{
    DragSurface *Lock(int);
    void Unlock();
};
extern "C" DragHost *dragHost;
struct DragPanel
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
    virtual void Redraw(DragSurface *, DragSurface *, int);
    char pad[16];
    const int x, y;
    char gap[0x105 - 28];
    DragSurface *back;
    int unk;
    int px, py;
    char gap2[0x544 - 0x115];
    DragSurface *surf;
    void Clear(Area);
    void Mark(Area);
    void Move(int, int);
};
void DragPanel::Move(int u, int v)
{
    Area a;
    DragSurface *b;
    XY c, d;
    Area e;
    XY f, g;
    Area *h;
    c.x = c.y = 0;
    Field();
    a = surf->box;
    Clear(surf->box);
    f.y = v - py;
    f.x = u - px;
    c.x = f.x;
    c.y = f.y;
    d = c;
    Field();
    g = d;
    h = &surf->box;
    h->l += g.x;
    h->t += g.y;
    h->r += g.x;
    h->b += g.y;
    e = *h;
    Field();
    px = u;
    py = v;
    Mark(surf->box);
    b = dragHost->Lock(0);
    Redraw(surf, back, 1);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    b->Draw(x + a.l, y + a.t, back, a);
    dragHost->Unlock();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4194a6
inline void Field()
{
    return;
}
struct Slide
{
    int pad[2], l, t, r, b, x, y;
};
extern "C" int sliding;
struct ClampPanel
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
    virtual void v63();
    virtual void v64();
    virtual void Draw();
    char pad[16];
    int x, y;
    char gap[0x10d - 28];
    int px, py;
    char gap2[0x544 - 0x115];
    Slide *s;
    void Start();
    void End(int, int);
    void Clamp(int, int);
};
void ClampPanel::Clamp(int u, int v)
{
    int a, b, c, d, e, f;
    Field();
    if (0)
        return;
    Start();
    sliding = 0;
    Draw();
    sliding = 1;
    if (s)
    {
        Field();
        d = s->x - s->l;
        Field();
        f = s->y - s->t;
    }
    else
        d = f = 0;
    if (s && (d || f))
    {
        b = s->t;
        Field();
        e = b;
        a = s->r;
        Field();
        c = a;
        if (b < 240)
            e = 240;
        if (e < 300 && c > 455)
        {
            if (c > 542)
                e = 310;
            else
                c = 442;
        }
        if (b != e || a != c)
        {
            Move(px + c - a, py + e - b);
            Field();
            Field();
            Field();
            Field();
            End(x + c, y + e);
        }
        else
            End(u, v);
    }
    else
        End(u, v);
    return;
}
#endif
