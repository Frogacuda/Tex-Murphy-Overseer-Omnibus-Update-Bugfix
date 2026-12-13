#pragma pack(1)
#if RETAIL_ROUTINE == 0x4a1726
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    void Set(int vl, int vt, int vr, int vb)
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
};
struct OriginPair
{
    int x, y;
};
extern "C"
{
    extern int allowExtract;
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct ExtractImage
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual void v3();
    virtual int *Next(int *, int, int);
    virtual void v5();
    virtual void v6();
    virtual ExtractImage *Make(int, int);
    char pad[20];
    OriginPair origin;
    Rect box;
    char gap[20];
    int pixels;
    char more[92];
    int sx, xx, dx, sy, yy, dy;
    char tail[32];
    int frac, whole, unused[2], cursor;
    int *Plot(int *, int, int, int);
    void Bind(ExtractImage *);
    void Setup(Rect &i, int l, int t, int r, int b)
    {
        struct
        {
            OriginPair o;
            int x, y, w, z;
        } o;
        o.o = origin;
        o.z = o.o.y + b;
        o.w = (r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + o.o.x;
        o.y = o.o.y + t;
        o.x = (l - 0 - 0 - 0 - 0 - 0 - 0 - 0) + o.o.x;
        i.Set(o.x, o.y, o.w, o.z);
        return;
    }
    ExtractImage *Extract(int, int, int, int);
};
ExtractImage *ExtractImage::Extract(int l, int t, int r, int b)
{
    Rect a;
    int c, d, e, f, g;
    ExtractImage *h;
    Rect i;
    int j, k, m, n;
    if (!pixels || !allowExtract)
        return 0;
    Setup(i, l, t, r, b);
    box.Intersect(&a, i);
    if (a.Valid())
    {
        Field();
        Field();
        h = Make(boxMagnitude(a.r - a.l) + 1, boxMagnitude(a.b - a.t) + 1);
        f = *h->Pixel(&j, 0, 0);
        h->Bind(this);
        h->sx = 65536;
        h->sy = 65536;
        if (!h->sx)
            h->dx = 0;
        else
            h->dx = ratioFixed(65536, h->sx);
        if (!h->sy)
            h->dy = 0;
        else
            h->dy = ratioFixed(65536, h->sy);
        h->whole = h->dx >> 16;
        h->frac = h->dx << 16;
        Field();
        Field();
        Field();
        g = *Pixel(&k, a.l, a.t);
        d = boxMagnitude(a.b - a.t) + 1;
        Field();
        c = boxMagnitude(a.r - a.l) + 1;
        Field();
        for (e = 0; d - 0 > e; e++)
        {
            f = *h->Plot(&m, g, f, c);
            g = h->cursor;
            g = *Next(&n, g, c);
        }
        h->Bind(0);
        return h;
    }
    else
        return 0;
}
#endif

#if RETAIL_ROUTINE == 0x468073
inline void Field()
{
    return;
}
struct ProfileList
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
    virtual void Refresh();
    int Current();
    void Text(int, char *);
    void Remove(int);
    int Find(char *);
    void Select(int);
    void Enable(int);
};
struct ProfileStore
{
    void Erase(char *);
    char pad, name[8191], active;
};
struct ProfilePrompt
{
    int Ask(char *, char *, int);
};
struct ProfileUI
{
    int pad;
    ProfilePrompt *prompt;
};
struct ProfileText
{
    char *Get(int, char *, int);
};
struct ProfileOwner
{
    void Enable(int);
};
extern "C"
{
    extern ProfileStore profiles;
    extern ProfileUI *profileUI;
    extern ProfileText *profileText;
    int strcmp(const char *, const char *);
    char *strcpy(char *, const char *);
}
struct ProfileDialog
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Notify(ProfileList *, int);
    char pad[253];
    ProfileOwner *owner;
    char flag, current[40];
    ProfileList *Child(int);
    void Remove();
};
void ProfileDialog::Remove()
{
    char a[200], b[100];
    ProfileList *c;
    int d;
    ProfileList *e;
    int f;
    char g[32];
    c = Child(2001);
    f = c->Current();
    if (f != -1)
        c->Text(f, g);
    else
        g[0] = 0;
    if (!g[0])
    {
        Field();
        profileUI->prompt->Ask(profileText->Get(14, a, 200), profileText->Get(15, b, 100), 2);
    }
    else
    {
        Field();
        if (profiles.active && !strcmp(g, current))
        {
            Field();
            profileUI->prompt->Ask(profileText->Get(16, a, 200), profileText->Get(15, b, 100), 2);
        }
        else
        {
            Field();
            d = profileUI->prompt->Ask(profileText->Get(17, a, 200), profileText->Get(15, b, 100), 4);
            if (d == 6)
            {
                profiles.Erase(g);
                c->Remove(f);
                c->Refresh();
                if (0)
                    strcpy(profiles.name, 0);
                else
                    profiles.name[0] = 0;
                Field();
                e = Child(2002);
                e->Enable(0);
                owner->Enable(0);
                if (!strcmp(g, current))
                    current[0] = 0;
                else
                {
                    c = Child(2001);
                    d = c->Find(current);
                    if (d != -1)
                    {
                        c->Select(d);
                        Notify(c, 700);
                    }
                }
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a542d
struct PaletteEntry
{
    char b, g, r, x;
};
union PixelValue {
    struct
    {
        unsigned short b : 5, g : 5, r : 5;
    } rgb555;
    struct
    {
        unsigned short b : 5, g : 6, r : 5;
    } rgb565;
    unsigned raw;
};
struct PaletteFormat
{
    char pad[64];
    unsigned flags;
    char gap[44];
    int depth;
    char more[32];
    PaletteEntry *colors;
    void Set(PaletteEntry *, int, int, int);
};
void PaletteFormat::Set(PaletteEntry *p, int bits, int rgb, int shift)
{
    PixelValue a;
    int b, c;
    if (!(flags >> 2 & 1) && colors)
        delete[] colors;
    flags = *(int *)&flags | 4;
    colors = p;
    if (bits)
        depth = bits;
    if (!rgb && bits)
        for (c = 0; c < 256; c++)
        {
            b = colors[c].r;
            colors[c].r = colors[c].b;
            colors[c].b = b;
        }
    if (shift && bits)
        for (c = 0; c < 256; c++)
            ((unsigned *)colors)[c] <<= 8;
    switch (bits)
    {
    case 15:
        for (c = 0; c < 256; c++)
        {
            a.rgb555.r = colors[c].r >> 3;
            a.rgb555.g = colors[c].g >> 3;
            a.rgb555.b = colors[c].b >> 3;
            ((unsigned *)colors)[c] = a.raw;
        }
        break;
    case 16:
        for (c = 0; c < 256; c++)
        {
            a.rgb565.r = colors[c].r >> 3;
            a.rgb565.g = colors[c].g >> 2;
            a.rgb565.b = colors[c].b >> 3;
            ((unsigned *)colors)[c] = a.raw;
        }
        break;
    case 18:
        for (c = 0; c < 256; c++)
        {
            colors[c].b >>= 2;
            colors[c].g >>= 2;
            colors[c].r >>= 2;
        }
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43bc41
inline void Field()
{
    return;
}
struct DragList;
struct DragUI
{
    void *Begin(DragList *);
    void End();
    void Timer(int, int, DragList *);
};
struct DragItems
{
    char pad[766];
    int stride;
    void Change(int);
    int Hit(int, int, int *);
};
extern "C"
{
    extern int dragging, dragHeight;
    extern DragItems *dragItems;
    extern DragUI *dragUI;
    extern short dragOffset;
    void updateDrag(int, int);
    void clearDrag();
    void refreshDrag();
}
struct DragList
{
    char pad[20];
    int left, top;
    char gap[116];
    int mode, active;
    char more[100];
    int count, index, pos, y, base, hover, timer, shown;
    char last[16];
    int sliding, locked;
    void Paint(void *);
    void Rebuild();
    void Draw(void *);
    int Inside(int, int);
    void Hide();
    void MoveBase(int, int);
    void SetOffset(int v)
    {
        dragOffset = v;
        return;
    }
    int Active()
    {
        return active;
    }
    int Special()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    void Move(int, int);
};
void DragList::Move(int x, int yy)
{
    int a, b;
    void *c;
    int d, e;
    Field();
    if (0)
        return;
    if (dragging)
        updateDrag(x, yy);
    if (sliding)
    {
        b = base - (y - yy);
        if (b < 0)
            b = 0;
        if (b > dragHeight)
            b = dragHeight;
        if (pos != b)
        {
            c = dragUI->Begin(this);
            d = index;
            index = count * b / dragHeight;
            if (index - 0 == count)
                index--;
            Field();
            SetOffset((dragItems->stride - 0) * index);
            clearDrag();
            Paint(c);
            pos = b;
            Rebuild();
            Draw(c);
            if (index != d)
            {
                dragItems->Change(Special() || Active() ? 1 : 0);
            }
            refreshDrag();
            dragUI->End();
        }
        return;
    }
    if (!dragging && !locked)
    {
        if (Inside(x, yy))
        {
            if (hover != -1)
                Hide();
            if (!shown && !timer)
            {
                dragUI->Timer(200, 20, this);
                timer = 1;
            }
            hover = -1;
        }
        else
        {
            Field();
            Field();
            Field();
            Field();
            e = dragItems->Hit(x - left, yy - top, &a);
            if (e == -1)
                Hide();
            else if (hover != e)
            {
                Hide();
                if (e != -1)
                {
                    dragUI->Timer(100, 20, this);
                    timer = 1;
                }
            }
            hover = e;
        }
    }
    MoveBase(x, yy);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x456f42
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Expand()
    {
        Rect a;
        a.Set(l - 1, t - 1, r + 1, b + 1);
        return a;
    }
    void Set(int vl, int vt, int vr, int vb)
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
};
struct HiliteBox;
struct HiliteItem
{
    char pad[20];
    Rect box;
    Rect Bounds()
    {
        return box;
    }
};
struct HiliteColor
{
    char r, g, b;
};
struct HiliteSlot
{
    HiliteItem *item;
    char gap[7];
};
struct HilitePort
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
    virtual HiliteColor Color(HiliteColor);
    char pad[84];
    int mode;
    int Mode()
    {
        int a = mode;
        mode = 0;
        return a;
    }
    void Outline(Rect);
};
struct HiliteUI
{
    HilitePort *Begin(int);
    void End();
};
extern "C" HiliteUI *hiliteUI;
struct HiliteBox
{
    char pad[269];
    HiliteColor on, off;
    HiliteSlot slots[20];
    int current;
    void Select(int);
};
void HiliteBox::Select(int n)
{
    HilitePort *a;
    if (current == n)
        return;
    a = hiliteUI->Begin(0);
    if (current >= 0)
    {
        a->Mode();
        a->Color(off);
        a->Outline(slots[current].item->Bounds().Expand());
    }
    current = n;
    if (current >= 0)
    {
        a->Mode();
        a->Color(on);
        a->Outline(slots[current].item->Bounds().Expand());
    }
    hiliteUI->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47f936
inline void Field()
{
    return;
}
struct GaugeRGB
{
    char r, g, b;
};
struct GaugePoint
{
    int x, y;
};
struct GaugeRect
{
    int l, t, r, b;
    void Right(int v)
    {
        r = v;
        return;
    }
};
struct GaugePort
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
    virtual GaugeRGB Color(GaugeRGB);
    char pad[72];
    int x, y, unused, mode;
    void Set(int, int);
    int Solid()
    {
        int a = mode;
        mode = 1;
        return a;
    }
    void Outline(GaugeRect);
    void Line(int, int);
    GaugePoint Move(int h, int v)
    {
        GaugePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = h;
        y = v;
        return a;
    }
};
struct GaugeLabel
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
    virtual void Set(char *, int);
};
struct Gauge;
struct GaugeUI
{
    GaugePort *Begin(Gauge *);
    void End();
};
extern "C"
{
    extern GaugeUI *gaugeUI;
    extern char percentText[];
    int sprintf(char *, const char *, ...);
    int boxMagnitude(int);
}
struct Gauge
{
    char pad[257];
    float total, value;
    char gap[256];
    GaugeRGB ink, light, dark;
    GaugeRect area;
    GaugeLabel *Child(int);
    void Add(float);
};
void Gauge::Add(float delta)
{
    int a;
    GaugeRect b;
    GaugePort *c;
    char d[12];
    value += delta;
    if (value > total)
        value = total;
    a = value * 100.0f / total;
    sprintf(d, percentText, a);
    Child(2073)->Set(d, 0);
    b = area;
    Field();
    Field();
    b.Right(b.l + (boxMagnitude(b.r - b.l) + 1) * a / 100);
    c = gaugeUI->Begin(this);
    c->Set(0, -1);
    c->Solid();
    c->Color(ink);
    c->Outline(b);
    c->Color(light);
    Field();
    Field();
    c->Move(b.l, b.b);
    Field();
    Field();
    c->Line(b.l, b.t);
    Field();
    Field();
    c->Line(b.r, b.t);
    c->Color(dark);
    Field();
    Field();
    c->Move(b.l, b.b);
    Field();
    Field();
    c->Line(b.r, b.b);
    Field();
    Field();
    c->Line(b.r, b.t);
    gaugeUI->End();
    return;
}
#endif
