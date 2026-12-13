#pragma pack(1)
#if RETAIL_ROUTINE == 0x42c5b2
inline void Field()
{
    return;
}
extern "C" int boxMagnitude(int);
struct RowRect
{
    int l, t, r, b;
    void Set(int x, int y, int u, int v)
    {
        if (1)
        {
            if (x < u)
            {
                l = x;
                r = u;
            }
            else
            {
                l = u;
                r = x;
            }
            if (y < v)
            {
                t = y;
                b = v;
            }
            else
            {
                t = v;
                b = y;
            }
        }
        else
        {
            l = x;
            r = u;
            t = y;
            b = v;
        }
        return;
    }
    void Left(int x)
    {
        l = x;
        return;
    }
    void Right(int x)
    {
        r = x;
        return;
    }
    void Bottom(int x)
    {
        b = x;
        return;
    }
};
struct RowPoint
{
    int x, y;
};
struct RowPort
{
    int pad[2], w, h, space[15], x, y, unused, mode;
    short gap;
    unsigned short lo : 3, blend : 1, kind : 4, high : 8;
    int rest[12], color;
    void Ink(int c)
    {
        color = c;
        return;
    }
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Opaque()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 0;
        Mode(kind, -1);
        return;
    }
    void Move(int u, int v, RowPoint &out)
    {
        RowPoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        out = a;
        return;
    }
    void Mode(int, int);
    void Fill(RowRect);
    void Draw(int, int, RowPort *);
};
struct RowFont
{
    void Text(RowPort *, char *, int);
};
extern "C"
{
    extern int rowBlack, rowWhite, rowEdge, rowBorder;
    void rowPrepare(RowPort *);
}
struct RowPanel
{
    int pad[5];
    RowRect box;
    char gap[96], names[5][82], space[4];
    RowPort *icon, *port;
    RowFont *font;
    int more[24], count, unused, height, baseline;
    void Frame(RowPort *, RowRect, int, int);
    void Show();
};
void RowPanel::Show()
{
    RowRect a;
    Field();
    Field();
    Field();
    Field();
    a.Set(0, 0, boxMagnitude(box.r - box.l), boxMagnitude(box.b - box.t));
    port->Mode(5, 64);
    port->Ink(rowBlack);
    port->Solid();
    port->Fill(a);
    Frame(port, a, rowBorder, 1);
    port->Mode(0, -1);
    char *b = names[0];
    int c;
    for (c = 0; count > c; c++)
    {
        rowPrepare(port);
        RowRect e;
        e.l = e.t = e.r = e.b = 0;
        Field();
        int d = height * c + rowEdge;
        e.Left(rowEdge + 3);
        Field();
        e.Right(port->w - rowEdge - 3);
        e.t = d + 3;
        Field();
        Field();
        e.Bottom(e.t + height - 6);
        Frame(port, e, 1, 0);
        e.l++;
        e.t++;
        e.r--;
        e.b--;
        RowRect f = e;
        Field();
        port->Mode(0, -1);
        Field();
        port->Draw(rowBorder + rowEdge, d + (height - icon->h) / 2, icon);
        port->Opaque();
        port->Ink(rowBlack);
        Field();
        RowPoint g, h;
        port->Move(icon->w + rowEdge + 9, baseline + d + 1, g);
        font->Text(port, b, 0);
        port->Ink(rowWhite);
        Field();
        port->Move(icon->w + rowEdge + 8, baseline + d, h);
        font->Text(port, b, 0);
        b += 82;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x421be8
inline void Field()
{
    return;
}
struct SubRect
{
    int l, t, r, b;
    SubRect *Intersect(SubRect *, SubRect);
};
struct SubPoint
{
    int x, y;
};
struct SubPort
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
    int pad[7];
    SubRect box, clip;
    int space[3], x, y, gap, mode;
    void Fill(SubRect);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Move(int u, int v, SubPoint &out)
    {
        SubPoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        out = a;
        return;
    }
    SubRect Bounds()
    {
        return box;
    }
    void Clip(SubRect &out, SubRect e)
    {
        SubRect a = box;
        SubRect *b;
        SubRect c;
        SubRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        out = a;
        return;
    }
};
struct SubHost
{
    SubPort *Begin(int);
    void End();
};
struct SubSettings
{
    char pad[281];
    int on;
};
extern "C"
{
    extern SubSettings *subSettings;
    extern SubHost *subHost;
    int boxMagnitude(int);
    char *wrapSubtitle(char *, int, int, char *, int *, void *, int);
}
struct Subtitle
{
    int start, end;
    char flag;
    char *text;
};
struct SubtitleStream
{
    int pad;
    char flags;
    int last, frame;
    char gap[1308];
    Subtitle *current, *end;
    int spacing;
    void *font, *alternate;
    SubRect area;
    int Bottom()
    {
        return area.b;
    }
    void Advance();
};
void SubtitleStream::Advance()
{
    SubPort *a;
    char *d;
    SubRect c, k, o;
    int j, l, m, e, f, g, h;
    char i[200];
    SubPoint n;
    char b = 0;
    for (; current < end; current++)
    {
        if (current->start > frame)
            break;
        if (current->end >= frame)
        {
            b = 1;
            break;
        }
    }
    Field();
    if (!subSettings->on)
        return;
    if (!b)
    {
        if (flags & 2)
        {
            a = subHost->Begin(0);
            a->Solid();
            a->RGB(&j, 0, 0, 0);
            a->Fill(area);
            subHost->End();
            flags = flags & ~2;
        }
    }
    else if (current->start != last || !(flags & 2))
    {
        a = subHost->Begin(0);
        c = a->box;
        Field();
        a->Clip(k, area);
        a->Solid();
        a->RGB(&l, 0, 0, 0);
        a->Fill(area);
        d = current->text;
        a->RGB(&m, 0, 255, 0);
        Field();
        g = area.t + 2;
        Field();
        f = area.l + 2;
        h = boxMagnitude(area.r - area.l) + 1;
        Field();
        do
        {
            if (alternate)
            {
                d = wrapSubtitle(d, h, 0, i, &e, alternate, 0);
                a->Text(f, g, i);
            }
            else if (font)
            {
                d = wrapSubtitle(d, h, 0, i, &e, font, 1);
                a->Move(f, g, n);
                a->Print(i, 0);
            }
            g += spacing;
        } while (*d && Bottom() >= g);
        a->Clip(o, c);
        subHost->End();
        last = current->start;
        flags = flags | 2;
    }
    return;
}
#endif
