#pragma pack(1)
#if RETAIL_ROUTINE == 0x4fa89c
struct Device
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
    virtual int __stdcall Begin();
    virtual int __stdcall End();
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
    virtual int __stdcall Set(int, int);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual int __stdcall Draw(int, int, int, int, int);
};
struct DrawGroup
{
    int texture;
    unsigned count;
};
extern "C"
{
    extern char startError[], drawError[], finishError[];
}
struct DrawDriver
{
    int pad, status;
    char gap[16];
    unsigned limit;
    char more[0x16c - 28];
    Device *device;
    void Error(int, char *);
    int Render(int, int, DrawGroup *, int, int, int);
};
int DrawDriver::Render(int addr, int p, DrawGroup *groups, int q, int total, int count)
{
    struct
    {
        int i, left;
        unsigned remain;
        int n, take, start;
    } f;
    f.n = 0;
    f.take = 0;
    f.left = total;
    f.remain = 0;
    f.i = 0;
    f.start = addr;
    status = device->Begin();
    if (status)
    {
        Error(status, startError);
        return status;
    }
    while (count - 0 > f.i)
    {
        f.remain = groups[f.i].count;
        device->Set(1, groups[f.i].texture);
        while (f.remain > 0)
        {
            if (limit < f.remain)
                f.take = limit;
            else
                f.take = f.remain;
            f.n = f.take * 3;
            if (f.n > 0)
                status = device->Draw(4, 3, f.start, f.n, 5);
            if (status)
            {
                Error(status, drawError);
                return status;
            }
            f.remain -= f.take - 0;
            f.start += f.n * 32;
        }
        f.i++;
        f.left -= f.take - 0;
    }
    status = device->End();
    if (status)
    {
        Error(status, finishError);
        return status;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x47cf9a
struct Area
{
    int l, t, r, b;
};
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
    char extra[0x30];
    int tint;
    char tail[0x40];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Draw(Area);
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
struct Icon
{
    void Start();
    void State(int);
    void Show();
};
struct IconPanel
{
    char pad[0x139];
    Icon *icons[4];
    char extra[64];
    Area areas[4];
    void Paint();
};
void IconPanel::Paint()
{
    struct
    {
        int blend, fill, tint, ink;
        Shade key2, key;
        int g, i, a, r, b;
        Canvas *c;
    } f;
    f.c = graphicsWinMan->BeginPaint(0);
    f.fill = f.c->fill;
    f.c->fill = 1;
    Field();
    f.ink = f.c->Color(&f.key, 255, 0, 255)->value;
    f.c->ink = f.ink;
    Field();
    f.blend = f.c->blend;
    f.c->blend = 1;
    f.c->Mode(f.c->pen, -1);
    Field();
    f.r = 170;
    f.g = 170;
    f.b = 100;
    f.a = 64;
    f.c->Mode(5, f.a);
    f.tint = f.c->Color(&f.key2, f.r, f.g, f.b)->value;
    f.c->tint = f.tint;
    Field();
    for (f.i = 0; f.i < 4; f.i++)
        if (icons[f.i])
            f.c->Draw(areas[f.i]);
    f.c->Mode(0, -1);
    for (f.i = 0; f.i < 4; f.i++)
        if (icons[f.i])
        {
            icons[f.i]->Start();
            icons[f.i]->State(0);
            icons[f.i]->Show();
        }
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x431939
extern "C" int abs(int);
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
    Bounds *Intersect(Bounds *, Bounds);
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
};
struct Piece
{
    int pad[2];
    Bounds box;
};
inline void Offset(Piece *p, Point a, Bounds &d)
{
    Point f = a;
    p->box.l += f.x;
    p->box.t += f.y;
    p->box.r += f.x;
    p->box.b += f.y;
    d = p->box;
    return;
}
struct AvoidHost
{
    char pad[28];
    Piece *screen;
};
extern "C" AvoidHost *avoidHost;
struct Block
{
    char pad[20];
    Bounds box;
};
struct AvoidPanel
{
    char pad[0x10c8];
    Block *block;
    void Adjust(Piece *);
};
void AvoidPanel::Adjust(Piece *p)
{
    Point a;
    Bounds b, c, d;
    Block *e;
    a.x = a.y = 0;
    Field();
    if (block)
    {
        e = block;
        b = e->box;
        Field();
        p->box.Intersect(&c, b);
        if (c.Valid())
        {
            Field();
            Field();
            Field();
            if (avoidHost->screen->box.l / 2 > b.l)
            {
                Field();
                Field();
                a.x = b.r - p->box.l + 1;
            }
            else
            {
                Field();
                Field();
                a.x = b.l - p->box.r - 1;
            }
            Field();
            Field();
            Field();
            if (avoidHost->screen->box.t / 2 > b.t)
            {
                Field();
                Field();
                a.y = b.b - p->box.t + 1;
            }
            else
            {
                Field();
                Field();
                a.y = b.t - p->box.b - 1;
            }
            if (abs(a.y) < abs(a.x))
                a.x = 0;
            else
                a.y = 0;
            Offset(p, a, d);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x502f3c
struct MaskPart
{
    int pad[2];
    unsigned *bits;
};
struct MaskTable
{
    int count;
    int *enabled;
    int mode;
    char pad[12];
    unsigned *base;
    int p[2];
    unsigned *clip;
    int unused, words;
    unsigned *const out;
    MaskPart *parts;
};
inline void Field()
{
    return;
}
struct MaskObject
{
    char pad[48];
    int active;
    char gap[48];
    MaskTable *table;
    void Merge();
};
void MaskObject::Merge()
{
    struct
    {
        MaskTable *t;
        unsigned state[2], bits, inv;
    } f;
    int a, b;
    if (active)
    {
        f.t = table;
        if (f.t->mode == 1)
        {
            for (a = 0; a < f.t->words; a++)
            {
                f.t->out[a + 0] = f.t->base[a + 0];
                for (b = 0; b < f.t->count; b++)
                    if (f.t->enabled[b + 0])
                        *(f.t->out + a) |= f.t->parts[b + 0].bits[a + 0];
                if (0)
                    *(f.t->out + a) &= f.t->clip[a + 0];
            }
        }
        else
        {
            f.state[0] = 0;
            f.state[1] = ~0U;
            for (a = 0; a < f.t->words; a++)
            {
                f.t->out[a + 0] = ~0U;
                for (b = 0; b < f.t->count; b++)
                {
                    f.inv = ~f.t->parts[b + 0].bits[a + 0];
                    f.bits = f.t->parts[b + 0].bits[a + 0] & f.state[f.t->enabled[b + 0]];
                    *(f.t->out + a) &= f.bits | f.inv;
                }
                *(f.t->out + a) |= f.t->base[a + 0];
                if (0)
                    *(f.t->out + a) &= f.t->clip[a + 0];
            }
        }
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x455fbf
extern "C" void *memset(void *, int, unsigned);
struct Marker
{
    char pad[44];
    int flags;
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
};
struct Entry
{
    Marker *m;
    int id;
    char count, last, changed;
};
struct GroupPanel
{
    char pad[275];
    Entry slots[20];
    int gap, n;
    void Count();
};
void GroupPanel::Count()
{
    Entry *a, *b;
    char c[256];
    int d;
    memset(c, 0, 256);
    a = slots;
    for (d = 0; n > d; d++)
    {
        if (a->m->Visible())
        {
            c[a->id]++;
            a->last = a->count;
        }
        a++;
    }
    a = slots;
    for (d = 0; n > d; d++)
    {
        if (a->m->Visible())
        {
            a->count = c[a->id];
        }
        a++;
    }
    a = &slots[3];
    b = &slots[10];
    if (b->id == a->id && a->count == 2)
    {
        a->count = 1;
        b->count = 1;
    }
    a = slots;
    for (d = 0; n > d; d++)
    {
        if (a->count > 1 && a->last == 1)
            a->changed = 1;
        else if (a->count == 1 && a->last > 1)
            a->changed = 1;
        a++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40b61e
inline void Field()
{
    return;
}
struct Area
{
    int l, t, r, b;
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
};
struct PickPanel;
struct PickHost
{
    void Capture(PickPanel *, int);
    PickPanel *Find(PickPanel *, int, int);
};
extern "C"
{
    extern PickHost *pickHost;
    extern Area pickLeft, pickRight;
}
struct PickRow
{
    char active, pad[12];
};
struct PickPanel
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
    virtual void Click(int, int);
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
    virtual void Refresh();
    char pad[16];
    int x, y;
    char gap[0x133f - 28];
    int locked;
    char more[72];
    PickRow rows[10];
    void Left(int);
    void Right(int);
    void Pick(int, int);
};
void PickPanel::Pick(int u, int v)
{
    int a, b, c;
    PickPanel *d;
    Field();
    Field();
    a = u - x;
    Field();
    Field();
    b = v - y;
    pickHost->Capture(0, 0);
    d = pickHost->Find(this, u, v);
    if (d && d != this)
        d->Click(u, v);
    if (!locked)
    {
        if (pickLeft.Hit(a, b) && (b - 270) % 20 != 19)
        {
            c = (b - 270) / 20;
            if (rows[c].active == 1)
                Left(c);
        }
        else if (pickRight.Hit(a, b) && (b - 270) % 20 != 19)
        {
            c = (b - 270) / 20;
            if (rows[c].active == 1)
                Right(c);
        }
    }
    pickHost->Capture(this, 1);
    Refresh();
    return;
}
#endif
