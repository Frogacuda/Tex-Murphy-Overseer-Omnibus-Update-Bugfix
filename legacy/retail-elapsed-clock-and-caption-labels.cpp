#pragma pack(1)
#if RETAIL_ROUTINE == 0x47a64a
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
struct TimeFont
{
    char pad[19];
    short height;
    int Width(char *);
};
struct TimeCanvas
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
    virtual void Color(int *, int, int, int);
    char pad[84];
    int style;
    char gap[8];
    TimeFont *font;
    void Print(int, int, char *);
    void Fill(Rect);
};
extern "C" void DisplayElapsed(TimeCanvas *s, int x, int y, int width, int digits, int sec)
{
    struct
    {
        char text[12];
        char *p;
    } a;
    int b, c, d;
    Rect e;
    int f, g, h;
    a.text[0] = sec / 3600 + 48;
    sec %= 3600;
    a.text[1] = 58;
    d = sec / 60;
    sec %= 60;
    a.text[2] = d / 10 + 48;
    a.text[3] = d % 10 + 48;
    a.text[4] = 58;
    a.text[5] = sec / 10 + 48;
    a.text[6] = sec % 10 + 48;
    a.text[7] = 0;
    a.p = &a.text[7 - digits];
    Field();
    b = s->font->Width(a.p);
    s->Print(x, y, a.p);
    c = width - b;
    if (c > 0)
    {
        g = s->style;
        s->style = 1;
        Field();
        s->Color(&f, 0, 0, 0);
        Field();
        h = s->font->height + y - 1;
        if (1)
        {
            if (((x - 0) + b) < ((width - 0) + x - 1))
            {
                e.l = ((x - 0) + b);
                e.r = ((width - 0) + x - 1);
            }
            else
            {
                e.l = ((width - 0) + x - 1);
                e.r = ((x - 0) + b);
            }
            if (y < h)
            {
                e.t = y;
                e.b = h;
            }
            else
            {
                e.t = h;
                e.b = y;
            }
        }
        else
        {
            e.l = ((x - 0) + b);
            e.r = ((width - 0) + x - 1);
            e.t = y;
            e.b = h;
        }
        Field();
        s->Fill(e);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4971b9
inline void Field()
{
    return;
}
struct Shade
{
    unsigned char r, g, b;
};
struct LetterSurface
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
    virtual void Color(int *, Shade);
    char pad[90];
    unsigned short flags : 3, on : 1, pen : 4, other : 8;
    int unused;
    void *font;
    char gap[108];
    int key;
    void Set(int, int);
    void Print(int, int, char *);
};
struct LetterScreen
{
    LetterSurface *Begin(int);
    void End();
};
extern "C" LetterScreen *letterScreen;
extern "C"
{
    extern char *captionLabels[];
    extern unsigned char captionY[];
}
struct LabelPanel
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    LetterSurface *back, *front;
    char extra[0x540 - 0x109];
    void *font;
    void Label(int, int);
};
void LabelPanel::Label(int id, int paint)
{
    struct
    {
        int old;
        void *font;
        int key, ink4, ink3, ink2, ink1;
        LetterSurface *s;
    } f;
    back->RGB(&f.ink1, 0, 0, 0);
    back->Print(488, captionY[id] + 168, captionLabels[id]);
    front->RGB(&f.ink2, 0, 0, 0);
    front->Print(488, captionY[id] + 168, captionLabels[id]);
    if (paint)
    {
        f.s = letterScreen->Begin(0);
        f.key = *f.s->RGB(&f.ink3, 252, 0, 252);
        f.s->key = f.key;
        Field();
        f.old = f.s->on;
        f.s->on = 1;
        f.s->Set(f.s->pen, -1);
        Field();
        f.s->RGB(&f.ink4, 0, 0, 0);
        f.font = font;
        f.s->font = f.font;
        Field();
        Field();
        Field();
        Field();
        Field();
        f.s->Print(x + 488, y + captionY[id] + 168, captionLabels[id]);
        letterScreen->End();
    }
    return;
}
#endif
