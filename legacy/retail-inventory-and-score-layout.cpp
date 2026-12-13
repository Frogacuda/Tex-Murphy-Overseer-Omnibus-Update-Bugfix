#pragma pack(1)
#if RETAIL_ROUTINE == 0x46335b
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
            if ((vl - 0) < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if ((vt - 0) < vb)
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
struct ItemCanvas
{
    char pad[8];
    int width, height;
    void Set(int, int);
    void Copy(int, int, ItemCanvas *, Rect);
};
struct ItemHost
{
    ItemCanvas *Begin(int);
    void End();
};
struct ItemWindow
{
    char pad[20];
    int x, y;
    char rest[16];
    int flags;
    int Hidden()
    {
        return flags & 2 ? 1 : 0;
    }
};
struct ItemUI
{
    char pad[184];
    ItemWindow *window;
};
extern "C"
{
    extern ItemUI *itemUI;
    extern ItemHost *itemHost;
}
struct EntryPanel
{
    char pad[16];
    ItemCanvas *canvas;
    ItemWindow *parent;
    char gap[0x7a - 24];
    short x, y;
    void Prepare();
    void Fill();
    void Refresh(int);
};
void EntryPanel::Refresh(int paint)
{
    Rect a;
    ItemCanvas *b;
    Field();
    Field();
    a.Set(x - 2, y - 2, canvas->width - 1, canvas->height - 1);
    Prepare();
    Fill();
    if (!itemUI)
        return;
    if (!itemUI->window->Hidden() && paint)
    {
        canvas->Set(0, -1);
        b = itemHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        b->Copy(parent->x + x - 2, parent->y + y - 2, canvas, a);
        itemHost->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40e00b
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
            if (vl < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt < vb)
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
struct ScoreCanvas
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
    char pad[72];
    int x, y;
    void Print(char *, int);
    void Copy(int, int, ScoreCanvas *, Rect);
};
struct ScoreHost
{
    ScoreCanvas *Begin(int);
    void End();
};
struct Point
{
    int x, y;
};
extern "C"
{
    int sprintf(char *, const char *, ...);
    extern ScoreHost *scoreHost;
    extern short displayedNumber;
    extern char scoreFormat[];
    void ScoreStyle(ScoreCanvas *);
}
struct ScorePanel
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    ScoreCanvas *canvas;
    void Prepare(int);
    void Show(unsigned char);
};
void ScorePanel::Show(unsigned char draw)
{
    char a[12];
    ScoreCanvas *b;
    Rect c;
    Point d;
    int e;
    Point f;
    struct
    {
        ScoreCanvas *s;
        int x, y;
    } g;
    Prepare(draw);
    Field();
    sprintf(a, scoreFormat, displayedNumber);
    ScoreStyle(canvas);
    g.s = canvas;
    g.y = g.s->y;
    g.x = g.s->x;
    f.x = g.x;
    f.y = g.y;
    Field();
    g.s->x = 560;
    g.s->y = 93;
    d = f;
    Field();
    canvas->Ink(&e, 255, 0, 0);
    canvas->Print(a, 0);
    if (draw)
    {
        c.Set(540, 92, 623, 111);
        b = scoreHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        b->Copy(x + 540, y + 92, canvas, c);
        scoreHost->End();
    }
    return;
}
#endif
