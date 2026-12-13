#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c6c99
inline void Field()
{
    return;
}
struct TipBox
{
    int l, t, r, b;
    TipBox()
    {
        l = t = r = b = 0;
        return;
    }
};
struct TipRGB
{
    char red, green, blue;
};
struct TipPoint
{
    int x, y;
};
struct TipFace
{
    char pad[9], height;
};
struct TipFont
{
    TipFace *face;
    unsigned Width(char *);
};
struct TipPort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual TipPort *Create(int, int);
    virtual void v8();
    virtual void v9();
    virtual void RGB(int *, int, int, int);
    virtual void Set(int *, TipRGB);
    int pad[18], x, y, unused, mode;
    short gap;
    unsigned short lo : 3, blend : 1, kind : 4, high : 8;
    int rest[2];
    TipFont *font;
    void Blit(int, int, TipPort *, TipBox);
    void Mode(int, int);
    void Frame(TipBox, TipRGB, TipRGB, int);
    void Line(int, int);
    void Print(char *, int);
    void Solid()
    {
        int old = mode - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        mode = 1;
        return;
    }
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Move(int u, int v, TipPoint &out)
    {
        TipPoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        out = a;
        return;
    }
};
extern "C" int boxMagnitude(int);
struct TipOwner
{
    int pad[5];
    TipBox box;
    int Width()
    {
        Field();
        return boxMagnitude(box.r - box.l) + 1u;
    }
};
struct TipHost
{
    int pad;
    TipOwner *owner;
    TipPort *Begin(int);
    void End();
};
extern "C"
{
    extern TipHost *tipHost;
    extern TipRGB tipColors[];
    extern char tipSpace[];
    extern int tipDX, tipDY;
    int boxMagnitude(int);
}
struct TipWidget
{
    int pad[5];
    TipBox box;
    char rest[47];
    TipRGB light, dark;
    char gap[66];
    TipPort *back;
    int misc;
    char *text;
    char unused;
    int x, y;
    TipBox area;
    char more[6], align;
    TipBox Bounds()
    {
        return box;
    }
    void Show();
};
void TipWidget::Show()
{
    TipBox b = Bounds();
    TipBox a;
    int c;
    TipPort *d = tipHost->Begin(0);
    Field();
    Field();
    c = d->font->Width(tipSpace) + d->font->Width(text);
    Field();
    Field();
    Field();
    Field();
    int e = (d->font->face->height / 2u) + d->font->face->height;
    int f, g;
    if (!align)
    {
        Field();
        f = b.r + tipDX;
        Field();
        Field();
        g = b.t + (boxMagnitude(b.b - b.t) + 1) / 2 - e / 2;
    }
    if (align == 1)
    {
        Field();
        Field();
        f = b.l + (boxMagnitude(b.r - b.l) + 1) / 2 - c / 2;
        Field();
        g = b.t - (e + tipDY / 2);
        Field();
        while (tipHost->owner->Width() <= f + c)
            f--;
    }
    x = f;
    y = g;
    back = d->Create(c, e);
    a.l = f;
    Field();
    a.t = g;
    Field();
    a.r = f + c - 1;
    Field();
    a.b = e - 0 + g - 1;
    Field();
    back->Blit(0, 0, d, a);
    area.l = 0;
    Field();
    area.t = 0;
    Field();
    area.r = c - 1;
    Field();
    area.b = e - 1;
    Field();
    d->Mode(0, -1);
    d->Solid();
    int h, i, k, n;
    TipPoint j, l, m;
    d->RGB(&h, 200, 200, 200);
    d->Frame(a, tipColors[13], tipColors[14], 4);
    d->Set(&i, light);
    d->Move(f, e - 0 + g - 1, j);
    d->Line(f, g);
    d->Line(f + c - 1, g);
    d->Set(&k, dark);
    d->Move(f, e - 0 + g - 1, l);
    d->Line(f + c - 1, e - 0 + g - 1);
    d->Line(f + c - 1, g);
    Field();
    Field();
    Field();
    d->Move(f + c / 2 - (d->font->Width(text) >> 1), g + e / 2 - (d->font->face->height / 2u), m);
    d->RGB(&n, 5, 5, 5);
    d->Blend();
    d->Print(text, 0);
    tipHost->End();
    return;
}
#endif
