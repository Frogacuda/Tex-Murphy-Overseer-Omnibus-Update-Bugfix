#pragma pack(1)
#if RETAIL_ROUTINE == 0x47e3ba
inline void Field()
{
    return;
}
struct FrameXY
{
    int x, y;
    void Set(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct Rect
{
    Rect Sub(FrameXY p)
    {
        l -= -(-p.x);
        t -= -(-p.y);
        r -= -(-p.x);
        b -= -(-p.y);
        return *this;
    }
    Rect Add(const FrameXY &v)
    {
        FrameXY p = v;
        l += p.x;
        t += p.y;
        r += p.x;
        b += p.y;
        return *this;
    }
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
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
struct FramePort
{
    int pad[3], height;
    void Blit(int, int, FramePort *, Rect);
};
struct FrameButton;
struct FrameUI
{
    FramePort *Begin(FrameButton *);
    void End();
};
extern "C"
{
    extern FrameUI *frameUI;
    extern int dragging;
    void refreshDrag();
    void prepareFrame(FramePort *);
    int boxMagnitude(int);
}
struct FrameButton
{
    char pad[20];
    Rect box;
    char gap[12];
    FrameButton *parent;
    char more[88];
    FramePort *image, *alt;
    int unused[2], count;
    void Show(char);
};
void FrameButton::Show(char mode)
{
    FrameXY a;
    Rect b;
    FramePort *c;
    FrameXY d;
    Rect e, f, g;
    int h, i;
    FrameXY j, k;
    Field();
    Field();
    Field();
    Field();
    b.Set(0, 0, boxMagnitude(box.r - box.l), boxMagnitude(box.b - box.t));
    a.x = a.y = 0;
    Field();
    c = frameUI->Begin(this);
    prepareFrame(c);
    if (mode == 4)
    {
        Field();
        Field();
        Field();
        Field();
        c->Blit(box.l, box.t, image, b);
    }
    else if (mode == 2)
    {
        if (alt)
        {
            e = box;
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            h = parent->box.t;
            i = parent->box.l;
            d.x = i;
            d.y = h;
            Field();
            j = d;
            e.l -= -(-j.x);
            e.t -= -(-j.y);
            e.r -= -(-j.x);
            e.b -= -(-j.y);
            f = e;
            Field();
            Field();
            Field();
            Field();
            Field();
            c->Blit(box.l, box.t, alt, e);
        }
        else if (count > 1)
        {
            a.x = 0;
            Field();
            Field();
            Field();
            a.y = image->height - (boxMagnitude(box.b - box.t) + 1);
            k = a;
            b.l += k.x;
            b.t += k.y;
            b.r += k.x;
            b.b += k.y;
            g = b;
            Field();
            Field();
            Field();
            Field();
            Field();
            c->Blit(box.l, box.t, image, b);
        }
    }
    Field();
    if (dragging)
        refreshDrag();
    frameUI->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43b024
inline void Field()
{
    return;
}
struct DragControl
{
    char pad[20];
    int x, y, m, n, id;
    void Set(int, int, int, int);
};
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
    char more[88];
    int image;
    char gap2[8];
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
    void Toggle(int);
    void Close(int, int);
    void Click(DragControl *, int);
};
void DragList::Click(DragControl *control, int msg)
{
    int a;
    DragControl *b;
    int c, d;
    void *e;
    int f;
    void *g;
    Field();
    switch (control->id)
    {
    case 2:
        b = control;
        Field();
        Field();
        Field();
        Field();
        a = b->x - left;
        Field();
        Field();
        Field();
        Field();
        c = b->y - top;
        Field();
        if (active)
        {
            Toggle(0);
            b->Set(2, image, a, c);
        }
        else
        {
            Toggle(1);
            b->Set(4, image, a, c);
        }
        break;
    case 3:
        Close(1, 1);
        break;
    case 0:
        d = index - 1;
        if (d >= 0)
        {
            e = dragUI->Begin(this);
            Paint(e);
            index = d;
            Field();
            SetOffset((dragItems->stride - 0) * index);
            pos = index * dragHeight / (count - 1);
            Rebuild();
            clearDrag();
            dragItems->Change(Special() || Active() ? 1 : 0);
            Draw(e);
            refreshDrag();
            dragUI->End();
        }
        break;
    case 1:
        f = index + 1;
        if (count > f)
        {
            g = dragUI->Begin(this);
            Paint(g);
            index = f;
            Field();
            SetOffset((dragItems->stride - 0) * index);
            pos = index * dragHeight / (count - 1);
            Rebuild();
            clearDrag();
            Draw(g);
            dragItems->Change(Special() || Active() ? 1 : 0);
            refreshDrag();
            dragUI->End();
        }
        break;
    default:
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x419b2f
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
            if (vb - 0 - 0 > vt)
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
struct LampPoint
{
    int x, y;
};
struct LampSet
{
    char state[8];
};
struct LampPort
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
    int pad, w, h;
    char gap[78];
    unsigned short unused : 3, key : 1, blend : 4;
    char more[116];
    int color;
    void Copy(int, int, LampPort *, Rect);
    void Mode(int, int);
};
struct LampUI
{
    LampPort *Begin(int);
    void End();
};
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    extern LampUI *lampUI;
    extern LampPoint lampPoints[];
}
struct LampPanel
{
    char pad[20];
    int x, y;
    char gap[229];
    LampPort *back, *front;
    char tail[4354];
    LampPort *lights[8];
    LampSet current, prev;
    void Refresh(int);
};
void LampPanel::Refresh(int draw)
{
    char *a, *b;
    int c;
    LampPort *d;
    int e;
    LampPort *f;
    LampPoint *g;
    int h;
    Rect i, j;
    int k, l, m;
    c = 0;
    a = current.state;
    b = prev.state;
    g = lampPoints;
    for (e = 0; e < 8; e++)
    {
        if (*b != *a)
        {
            f = lights[e];
            Field();
            h = f->h / 3;
            Field();
            i.Set(0, *a * h, f->w - 1, *a * h + h - 1);
            back->Copy(g->x, g->y, f, i);
            front->Copy(g->x, g->y, f, i);
            c = 1;
        }
        a++;
        b++;
        g++;
    }
    if (c && draw)
    {
        Field();
        Field();
        j.Area(lampPoints[0].x, lampPoints[0].y, lampPoints[7].x + lights[7]->h / 3 - 1,
               lampPoints[7].y + lights[7]->w - 1);
        d = lampUI->Begin(0);
        l = *d->RGB(&k, 252, 0, 252);
        d->color = l;
        Field();
        m = d->key;
        d->key = 1;
        d->Mode(d->blend, -1);
        Field();
        Field();
        Field();
        Field();
        Field();
        d->Copy((x - 0) + lampPoints[0].x, (y - 0) + lampPoints[0].y, back, j);
        lampUI->End();
        memcpy(&prev, &current, 8);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47a2cb
inline void Field()
{
    return;
}
struct BadgePoint
{
    int x, y;
    void Set(int a)
    {
        a += 0;
        x = a;
        y = 0;
        return;
    }
};
struct BadgeRect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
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
    void Right(int x)
    {
        r = x;
        return;
    }
    void Left(int x)
    {
        l = x;
        return;
    }
    BadgeRect Shift(const BadgePoint &v)
    {
        BadgePoint p = v;
        l += p.x;
        t += p.y;
        r += p.x;
        b += p.y;
        return *this;
    }
};
struct BadgeFont
{
    char pad[19];
    short height;
    int Width(char *);
};
struct BadgeRGB
{
    char r, g, b;
};
struct BadgePixel
{
    int value;
};
struct BadgePort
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
    virtual BadgePixel *RGB(BadgePixel *, int, int, int);
    virtual BadgePixel *Color(BadgePixel *, BadgeRGB);
    char pad[84];
    int mode;
    short unused;
    unsigned short low : 3, key : 1, blend : 4;
    int gap;
    BadgeFont *font;
    char more[108];
    int ink;
    int Ink()
    {
        return ink;
    }
    void SetFont(BadgeFont *f)
    {
        font = f;
        return;
    }
    void SetInk(int i)
    {
        ink = i;
        return;
    }
    int Solid()
    {
        int a = mode;
        mode = 1;
        return a;
    }
    int Key(int q)
    {
        int a = key;
        key = q;
        Mode(blend, -1);
        return a;
    }
    void Mode(int, int);
    void Write(int, int, char *);
    void Outline(BadgeRect);
};
struct BadgeManager
{
    char pad[28];
    BadgePort *screen;
    BadgePort *Begin(int);
    void End();
};
extern "C"
{
    extern BadgeManager *badgeManager;
    extern char badgeSample[];
    int boxMagnitude(int);
    void badgeDraw(BadgePort *, int, int, int, int, int, int);
}
struct StatusBadge
{
    char pad[132];
    int value;
    char gap;
    BadgeRGB color;
    BadgeFont *font;
    int unused;
    char label[30];
    int x;
    void Draw(int);
};
void StatusBadge::Draw(int flags)
{
    BadgeRect a;
    int b;
    BadgePort *c;
    BadgePoint d;
    BadgeFont *e;
    int f, g, h, i;
    BadgeRect j;
    struct
    {
        int r1, q1, p1, o, n, m, l, k, z;
    } k;
    BadgePoint l;
    int m, n;
    k.r1 = x + 10;
    d.x = k.r1;
    d.y = 0;
    Field();
    a.Set(0, 0, 26, font->height - 1);
    k.k = font->Width(badgeSample) + 3;
    a.r = k.k;
    Field();
    c = badgeManager->Begin(0);
    Field();
    e = c->font;
    f = c->ink;
    Field();
    b = f;
    k.l = (int)font;
    c->font = (BadgeFont *)k.l;
    Field();
    m = c->key;
    c->key = 0;
    c->Mode(c->blend, -1);
    Field();
    c->Mode(0, -1);
    k.m = c->Color((BadgePixel *)&g, color)->value;
    c->ink = k.m;
    Field();
    if (flags & 1)
    {
        c->RGB((BadgePixel *)&h, 0, 148, 252);
        c->Write(0, 0, label);
    }
    c->Color((BadgePixel *)&i, color);
    k.q1 = c->mode;
    c->mode = 1;
    Field();
    Field();
    k.n = a.l - 3;
    a.l = k.n;
    Field();
    l = d;
    a.l += l.x;
    a.t += l.y;
    a.r += l.x;
    a.b += l.y;
    j = a;
    Field();
    c->Outline(j);
    Field();
    k.o = a.l + 3;
    a.l = k.o;
    Field();
    c->RGB((BadgePixel *)&k.z, 255, 0, 0);
    Field();
    Field();
    Field();
    Field();
    badgeDraw(badgeManager->screen, a.l, a.t, boxMagnitude(a.r - a.l) + 1, 4, value, 0);
    c->SetFont(e);
    k.p1 = b;
    c->ink = k.p1;
    Field();
    n = c->key;
    c->key = 1;
    c->Mode(c->blend, -1);
    Field();
    badgeManager->End();
    return;
}
#endif
