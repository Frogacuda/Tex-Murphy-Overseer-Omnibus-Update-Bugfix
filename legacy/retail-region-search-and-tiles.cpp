#pragma pack(1)
#if RETAIL_ROUTINE == 0x42ffbe
inline void Field()
{
    return;
}
struct HitSurface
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
    virtual int Transparent(int, int);
};
struct Region
{
    char pre[4];
    HitSurface *surface;
    int l, t, r, b;
    char pad[30];
    Region *next;
    static int Contains(Region *&p, int x, int y)
    {
        return (x >= p->l && x <= p->r && y >= p->t && y <= p->b) ? 1 : 0;
    }
};
class RegionList
{
    char pad[0x109c];
    Region *first;
    int count;
    Region *next;

  public:
    Region *FirstAt(int, int);
};
Region *RegionList::FirstAt(int x, int y)
{
    Region *p;
    for (p = first; p; p = p->next)
    {
        if (Region::Contains(p, x, y))
        {
            Field();
            Field();
            if (!p->surface->Transparent(x - p->l, y - p->t))
                break;
        }
    }
    if (p)
        next = p->next;
    else
        next = 0;
    return p;
}
#endif

#if RETAIL_ROUTINE == 0x4300be
inline void Field()
{
    return;
}
struct HitSurface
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
    virtual int Transparent(int, int);
};
struct Region
{
    char pre[4];
    HitSurface *surface;
    int l, t, r, b;
    char pad[30];
    Region *next;
    static int Contains(Region *&p, int x, int y)
    {
        return (x >= p->l && x <= p->r && y >= p->t && y <= p->b) ? 1 : 0;
    }
};
class RegionList
{
    char pad[0x109c];
    Region *first;
    int count;
    Region *next;

  public:
    Region *NextAt(int, int);
};
Region *RegionList::NextAt(int x, int y)
{
    Region *p;
    for (p = next; p; p = p->next)
    {
        if (Region::Contains(p, x, y))
        {
            Field();
            Field();
            if (!p->surface->Transparent(x - p->l, y - p->t))
                break;
        }
    }
    if (p)
        next = p->next;
    else
        next = 0;
    return p;
}
#endif

#if RETAIL_ROUTINE == 0x440ac4
struct Rect
{
    int l, t, r, b;
};
struct Shade
{
    unsigned value;
};
class Window
{
};
class Canvas
{
  public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual Shade Key(int, int, int);
    char pre[8];
    int height;
    char pad[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    char space[0x74];
    Shade key;
    void SetRasterMode(int, int);
    void Blit(int, int, Canvas *, Rect);
    static void SetKey(Canvas *&s, Shade v)
    {
        s->key = v;
    }
    static int Enable(Canvas *&s)
    {
        int old = s->keyed;
        s->keyed = 1;
        s->SetRasterMode(s->mode, -1);
        return old;
    }
};
class WinMan
{
  public:
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C"
{
    extern WinMan *graphicsWinMan;
    int scrollMagnitude(int);
}
inline void FinishField()
{
    return;
}
class PuzzleTiles
{
    char head[0x14];
    int left, top;
    char pad[229];
    Canvas *image;
    char gap[337];
    int count;
    Rect tiles[1];

  public:
    void PaintTiles();
};
void PuzzleTiles::PaintTiles()
{
    if (!count)
        return;
    struct
    {
        int i;
        Canvas *s;
        Rect *tile;
    } f;
    f.s = graphicsWinMan->BeginPaint(0);
    Canvas::SetKey(f.s, f.s->Key(252, 0, 252));
    Canvas::Enable(f.s);
    f.tile = tiles;
    for (f.i = 0; f.i < count; ++f.i)
    {
        FinishField();
        FinishField();
        FinishField();
        FinishField();
        FinishField();
        FinishField();
        f.s->Blit((left * 1) + f.tile->l, *((int *)&left + 1) + f.tile->t, image, *f.tile);
        ++f.tile;
    }
    graphicsWinMan->EndPaint();
    count = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49098b
struct Rect
{
    int l, t, r, b;
};
struct Shade
{
    unsigned value;
};
class Window
{
};
class Canvas
{
  public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual Shade Key(int, int, int);
    char pre[8];
    int height;
    char pad[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    char space[0x74];
    Shade key;
    void SetRasterMode(int, int);
    void Blit(int, int, Canvas *, Rect);
    static void SetKey(Canvas *&s, Shade v)
    {
        s->key = v;
    }
    static int Enable(Canvas *&s)
    {
        int old = s->keyed;
        s->keyed = 1;
        s->SetRasterMode(s->mode, -1);
        return old;
    }
};
class WinMan
{
  public:
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C"
{
    extern WinMan *graphicsWinMan;
    int scrollMagnitude(int);
}
inline void FinishField()
{
    return;
}
class InventoryTiles
{
    char head[0x14];
    int left, top;
    char pad[233];
    Canvas *image;
    char gap[40];
    int count;
    Rect tiles[1];

  public:
    void PaintTiles();
};
void InventoryTiles::PaintTiles()
{
    if (!count)
        return;
    struct
    {
        int i;
        Canvas *s;
        Rect *tile;
    } f;
    f.s = graphicsWinMan->BeginPaint(0);
    Canvas::SetKey(f.s, f.s->Key(252, 0, 252));
    Canvas::Enable(f.s);
    f.tile = tiles;
    for (f.i = 0; f.i < count; ++f.i)
    {
        FinishField();
        FinishField();
        FinishField();
        FinishField();
        FinishField();
        FinishField();
        f.s->Blit((left * 1) + f.tile->l, *((int *)&left + 1) + f.tile->t, image, *f.tile);
        ++f.tile;
    }
    graphicsWinMan->EndPaint();
    count = 0;
    return;
}
#endif
