#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c4fe0
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect Shrink()
    {
        l++;
        t++;
        r--;
        b--;
        return *this;
    }
    void T1(int x)
    {
        t = x - 0 - 0 - 0;
        return;
    }
    void B2(int x)
    {
        b = x - 0 - 0 - 0;
        return;
    }
    void L3(int x)
    {
        l = x - 0 - 0;
        return;
    }
    void R4(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void R5(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void B6(int x)
    {
        b = x - 0;
        return;
    }
    void T7(int x)
    {
        t = x;
        return;
    }
    void B8(int x)
    {
        b = x;
        return;
    }
    void L(int x)
    {
        l = x;
        return;
    }
    void R(int x)
    {
        r = x;
        return;
    }
    void T(int x)
    {
        t = x;
        return;
    }
    void B(int x)
    {
        b = x;
        return;
    }
    void Size(int vl, int vt, int vr, int vb)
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
    TableRect *Intersect(TableRect *, TableRect);
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char b, g, r;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
    TableInk();
};
struct TablePort;
struct TableFont
{
    struct Face
    {
        char pad[9], height;
    } *face;
    unsigned Measure(char *);
    void Text(TablePort *, char *, int);
};
struct TablePort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual TablePort *Make(int, int);
    virtual void v8();
    virtual void v9();
    virtual TableInk RGB(int, int, int);
    virtual TableInk Color(TableRGB);
    int pad, w, h, depth, pad2[3];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    char extra[36];
    int ink;
    char spare2[64];
    int key;
    void Key(int v)
    {
        key = v;
        return;
    }
    void Draw(int, int, TablePort *);
    void Clear()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 0;
        Mode(kind, -1);
        return;
    }
    void Outline()
    {
        int old = mode - 0 - 0;
        mode = 0;
        return;
    }
    void Set(int v)
    {
        ink = v;
        return;
    }
    void Line(int, int);
    void Blit(int, int, TablePort *, TableRect);
    void Gradient(TableRect, TableRGB, TableRGB, int);
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    int Depth()
    {
        return depth;
    }
    void Solid()
    {
        int old = mode - 0 - 0;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
    }
    TableRect Clip(TableRect e)
    {
        TableRect a = box;
        TableRect *b;
        TableRect c;
        TableRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        return a;
    }
};
struct ButtonDisplay
{
    int pad[2];
    void *focus;
    TablePort *Lock(void *);
    void Unlock();
    int Check(int);
};
extern "C"
{
    extern ButtonDisplay *buttonDisplay;
    extern TableRGB buttonColors[];
    extern int buttonKey;
    int boxMagnitude(int);
}
class Button
{
    int pad[5];
    TableRect box;
    int extra;
    char *title;
    int flags;
    char gap[32];
    TableRGB normal, light, dark, text, pad1[2], shadow, pad2[2], disabled;
    char more[22];
    TablePort *up, *down;
    char rest[6], style, cached, skip[3];
    TablePort *cache;
    char spare[37];
    int focus;
    int Visible();
    void DrawItem(char);
};
void Button::DrawItem(char state)
{
    TableRect a, b;
    TablePort *c;
    int d, e;
    b = box;
    Field();
    a.l = a.t = a.r = a.b = 0;
    Field();
    if (!Visible())
        return;
    if (flags & 2)
        return;
    c = buttonDisplay->Lock(this);
    if (cached && cache && !(state & 4))
    {
        a.l = 0;
        Field();
        Field();
        a.R5(boxMagnitude(b.r - b.l) + 1);
        a.t = 0;
        Field();
        Field();
        a.B6(boxMagnitude(b.b - b.t) + 1);
        c->Mode(0, -1);
        Field();
        Field();
        c->Draw(b.l, b.t, cache);
        buttonDisplay->Unlock();
        return;
    }
    if (!(style & 16))
    {
        c->Mode(0, -1);
        c->Solid();
        if (!(style & 2))
            c->Gradient(b, buttonColors[13], buttonColors[14], 4);
    }
    if (title && !up)
    {
        c->Blend();
        Field();
        Field();
        Field();
        Field();
        e = b.t + (boxMagnitude(b.b - b.t) + 1) / 2 - (unsigned)c->font->face->height / 2;
        Field();
        Field();
        Field();
        d = b.l + (boxMagnitude(b.r - b.l) + 1) / 2 - c->font->Measure(title) / 2;
        if (flags & 16)
        {
            Field();
            d = b.l + 3;
        }
        if (flags & 16384)
        {
            Field();
            Field();
            d = b.r - (c->font->Measure(title) + 5);
        }
        if (buttonDisplay->Check(1))
        {
            c->Color(shadow);
            if (!(state & 4))
                c->Move(d + 1, e + 1);
            else
                c->Move(d + 2, e + 2);
            c->Print(title, 1);
        }
        c->Color(flags & 8 ? disabled : text);
        Field();
        if ((buttonDisplay->focus == this && !(flags & 8)) || (state & 4))
            c->Color(buttonColors[15]);
        if (!(state & 4))
            c->Move(d, e);
        else
            c->Move(d + 1, e + 1);
        c->Print(title, 1);
    }
    if (up)
    {
        c->Mode(0, -1);
        if (style & 32)
        {
            c->Blend();
            c->Key(buttonKey);
        }
        else
            c->Clear();
        if (!(state & 4) || (style & 16))
        {
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            c->Draw(b.l + (boxMagnitude(b.r - b.l) + 1) / 2 - up->w / 2,
                    b.t + (boxMagnitude(b.b - b.t) + 1) / 2 - up->h / 2, up);
        }
        if ((state & 4) && down)
        {
            Field();
            Field();
            c->Draw(b.l, b.t, down);
        }
        if ((state & 4) && !down)
        {
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            c->Draw(b.l + (boxMagnitude(b.r - b.l) + 1) / 2 - up->w / 2 + 1,
                    b.t + (boxMagnitude(b.b - b.t) + 1) / 2 - up->h / 2 + 1, up);
        }
        c->Clear();
    }
    if (style & 2)
    {
        buttonDisplay->Unlock();
        return;
    }
    if ((state & 4) && !(style & 16))
    {
        c->Color(normal);
        Field();
        Field();
        c->Move(b.l + 2, b.b - 2);
        Field();
        Field();
        c->Line(b.l + 2, b.t + 2);
        Field();
        Field();
        c->Line(b.r - 2, b.t + 2);
    }
    if (!(style & 16))
    {
        c->RGB(1, 1, 1);
        c->Mode(0, -1);
        c->Outline();
        c->Fill(b);
        Field();
        if (buttonDisplay->focus == this || focus)
        {
            b.Shrink();
            c->Fill(b);
        }
        c->Mode(0, -1);
        c->Outline();
        if (state & 4)
            c->Color(dark);
        else
            c->Color(light);
        Field();
        Field();
        c->Move(b.l + 1, b.b - 1);
        Field();
        Field();
        c->Line(b.l + 1, b.t + 1);
        Field();
        Field();
        c->Line(b.r - 1, b.t + 1);
        if (state & 4)
            c->Color(light);
        else
            c->Color(dark);
        Field();
        Field();
        c->Move(b.r - 1, b.t + 1);
        Field();
        Field();
        c->Line(b.r - 1, b.b - 1);
        Field();
        Field();
        c->Line(b.l + 2, b.b - 1);
    }
    if (cached && !cache && !(state & 4))
    {
        Field();
        Field();
        cache = c->Make(boxMagnitude(b.r - b.l) + 1, boxMagnitude(b.b - b.t) + 1);
        cache->Mode(0, -1);
        cache->Blit(0, 0, c, b);
    }
    buttonDisplay->Unlock();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4d1776
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void Tile(int x, int y)
    {
        if (1)
        {
            if ((y + 1) * x - 1 > x * y)
            {
                l = x * y;
                r = (y + 1) * x - 1;
            }
            else
            {
                l = (y + 1) * x - 1;
                r = x * y;
            }
            if (x > 0)
            {
                t = 0;
                b = x;
            }
            else
            {
                t = x;
                b = 0;
            }
        }
        else
        {
            l = x * y;
            r = (y + 1) * x - 1;
            t = 0;
            b = x;
        }
        return;
    }
    TableRect Shrink()
    {
        l++;
        t++;
        r--;
        b--;
        return *this;
    }
    void T1(int x)
    {
        t = x - 0 - 0 - 0;
        return;
    }
    void B2(int x)
    {
        b = x - 0 - 0 - 0;
        return;
    }
    void L3(int x)
    {
        l = x - 0 - 0;
        return;
    }
    void R4(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void R5(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void B6(int x)
    {
        b = x - 0;
        return;
    }
    void T7(int x)
    {
        t = x;
        return;
    }
    void B8(int x)
    {
        b = x;
        return;
    }
    void L(int x)
    {
        l = x;
        return;
    }
    void R(int x)
    {
        r = x;
        return;
    }
    void T(int x)
    {
        t = x;
        return;
    }
    void B(int x)
    {
        b = x;
        return;
    }
    void Size(int vl, int vt, int vr, int vb)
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
    TableRect *Intersect(TableRect *, TableRect);
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char b, g, r;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
    TableInk();
};
struct TablePort;
struct TableFont
{
    struct Face
    {
        char pad[9], height;
    } *face;
    unsigned Measure(char *);
    void Text(TablePort *, char *, int);
};
struct TablePort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual TablePort *Make(int, int);
    virtual void v8();
    virtual void v9();
    virtual TableInk RGB(int, int, int);
    virtual TableInk Color(TableRGB);
    int pad, w, h, depth, pad2[3];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    char extra[36];
    int ink;
    char spare2[64];
    int key;
    int Ink()
    {
        return ink;
    }
    void Key(int v)
    {
        key = v - 0;
        return;
    }
    void Draw(int, int, TablePort *);
    void Clear()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 0;
        Mode(kind, -1);
        return;
    }
    void Outline()
    {
        int old = mode - 0 - 0;
        mode = 0;
        return;
    }
    void Set(int v)
    {
        ink = v;
        return;
    }
    void Line(int, int);
    void Blit(int, int, TablePort *, TableRect);
    void Gradient(TableRect, TableRGB, TableRGB, int);
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    int Depth()
    {
        return depth;
    }
    void Solid()
    {
        int old = mode - 0 - 0;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
    }
    TableRect Clip(TableRect e)
    {
        TableRect a = box;
        TableRect *b;
        TableRect c;
        TableRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        return a;
    }
};
struct ButtonDisplay
{
    int pad[2];
    void *focus;
    TablePort *Lock(void *);
    void Unlock();
    int Check(int);
};
extern "C"
{
    extern ButtonDisplay *buttonDisplay;
    extern TableRGB buttonColors[];
    extern int buttonKey;
    int boxMagnitude(int);
}
struct CheckColor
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
};
struct CheckMsg
{
    void *child;
    TablePort *port;
    TableRect box;
    int type, id, index, flags, data;
};
struct CheckOwner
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
    virtual void Dispatch(CheckMsg *);
};
extern "C"
{
    extern int checkBlack, bevelWidth;
    void *memset(void *, int, unsigned);
}
class Checkbox
{
    int pad[2], dirty, redraw;
    TablePort *back;
    TableRect box;
    int id;
    char *title;
    int flags;
    CheckOwner *owner;
    char gap[28];
    TableRGB normal, light, dark, text, other[2], shadow, more[2], disabled, gray, rest[4], active;
    int unused;
    int checked, armed, pressed;
    TablePort *sheet;
    int Visible();
    int Enabled()
    {
        return (flags - 0 - 0 - 0 - 0) & 8 ? 0 : 1;
    }
    int Custom()
    {
        return (flags - 0 - 0 - 0 - 0) & 512 ? 1 : 0;
    }
    CheckOwner *Parent()
    {
        return owner;
    }
    void Draw();
};
void Checkbox::Draw()
{
    int a, b;
    TableRect c;
    int d;
    TableRect e, g;
    int h;
    TablePort *i;
    CheckMsg j;
    int k, l, m, n, o;
    {
        int A, B;
        j.box.l = j.box.t = j.box.r = j.box.b = 0;
        Field();
        Field();
        if (!Visible())
            return;
        c.l = c.t = c.r = c.b = 0;
        Field();
        g.l = g.t = g.r = g.b = 0;
        Field();
        e = box;
        Field();
        Field();
        if (buttonDisplay->focus == this)
            h = 1;
        else
            h = 0;
        a = checked;
        d = 0;
        if (!Enabled())
            m = 1;
        else
            m = 0;
        if (!Enabled())
            h = 0;
        if (pressed && armed)
        {
            if (!a)
                a = 1;
            else
                a = 0;
        }
        if (pressed)
            d = 1;
        if (Custom())
        {
            memset(&j, 0, 44);
            j.child = this;
            j.type = 134;
            j.id = id;
            j.box = box;
            if (!Enabled())
                j.flags |= 4;
            Field();
            if (buttonDisplay->focus == this)
                j.flags |= 16;
            Parent()->Dispatch(&j);
            return;
        }
        i = buttonDisplay->Lock(this);
        Field();
        Field();
        b = i->font->face->height - 1;
        if (back && redraw && dirty)
        {
            Field();
            Field();
            Field();
            Field();
            i->Draw(box.l, box.t, back);
        }
        if (sheet)
        {
            A = (pressed * 2) | (h * 4) | a;
            B = sheet->h;
            Field();
            Field();
            Field();
            n = e.b - e.t;
            o = 0;
            if ((n - 0) > B)
                o = (n - B) / 2;
            int aa, ab;
            ((CheckColor *)i)->RGB(&aa, 255, 0, 255);
            i->Blend();
            ab = i->ink;
            Field();
            i->Key((volatile int &)ab);
            Field();
            Field();
            TableRect tile;
            tile.Tile(B, A);
            i->Blit(e.l + o, e.t + o, sheet, tile);
        }
        else
        {
            i->Mode(0, -1);
            Field();
            c.L((volatile int &)e.l + 2);
            Field();
            c.T((volatile int &)e.t + 2);
            Field();
            c.R((volatile int &)e.l + b + 2);
            Field();
            c.B((volatile int &)e.b - 2);
            k = e.l;
            Field();
            Field();
            Field();
            Field();
            l = ((unsigned)i->font->face->height - b) / 2 + e.t;
            g.l = k;
            Field();
            g.t = l;
            Field();
            g.b = l + b - 1;
            Field();
            g.r = k + b - 1;
            Field();
            i->Mode(0, -1);
            i->Color(normal);
            i->Solid();
            i->Fill(g);
            g.l = k + 1;
            Field();
            g.t = l + 1;
            Field();
            g.b = l + b - 1;
            Field();
            g.r = k + b - 1;
            Field();
            if (!a && !d)
            {
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(light);
                i->Move(k, l + b);
                i->Line(k, l);
                i->Line(k + b, l);
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(dark);
                i->Move(k, l + b);
                i->Line(k + b, l + b);
                i->Line(k + b, l);
                i->Gradient(g, buttonColors[13], buttonColors[14], 4);
                i->Color(dark);
                if (flags & 8)
                {
                    i->Color(gray);
                    i->Solid();
                    c.l = k + 3;
                    Field();
                    c.t = l + 3;
                    Field();
                    c.r = k + b - 3;
                    Field();
                    c.b = l + b - 3;
                    Field();
                    i->Fill(c);
                }
            }
            if (!a && d)
            {
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(dark);
                i->Move(k, l + b);
                i->Line(k, l);
                i->Line(k + b, l);
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(light);
                i->Move(k, l + b);
                i->Line(k + b, l + b);
                i->Line(k + b, l);
                i->Gradient(g, buttonColors[13], buttonColors[14], 4);
                i->Color(flags & 8 ? gray : normal);
                i->Solid();
                c.l = k + 3;
                Field();
                c.t = l + 3;
                Field();
                c.r = k + b - 3;
                Field();
                c.b = l + b - 3;
                Field();
            }
            if (a && d)
            {
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(dark);
                i->Move(k, l + b);
                i->Line(k, l);
                i->Line(k + b, l);
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(light);
                i->Move(k, l + b);
                i->Line(k + b, l + b);
                i->Line(k + b, l);
                i->Gradient(g, buttonColors[14], buttonColors[13], 4);
                i->RGB(1, 1, 1);
                i->Solid();
                c.l = k + b / 3;
                Field();
                c.t = l + b / 3;
                Field();
                c.r = k + b - b / 3;
                Field();
                c.b = l + b - b / 3;
                Field();
                i->Fill(c);
            }
            if (a && !d)
            {
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(dark);
                i->Move(k, l + b);
                i->Line(k, l);
                i->Line(k + b, l);
                if (h)
                    i->Set(checkBlack);
                else
                    i->Color(light);
                i->Move(k, l + b);
                i->Line(k + b, l + b);
                i->Line(k + b, l);
                i->Gradient(g, buttonColors[14], buttonColors[13], 4);
                i->RGB(1, 1, 1);
                i->Solid();
                c.l = k + b / 3;
                Field();
                c.t = l + b / 3;
                Field();
                c.r = k + b - b / 3;
                Field();
                c.b = l + b - b / 3;
                Field();
                i->Fill(c);
            }
        }
        if (title && *title)
        {
            i->Clear();
            if (buttonDisplay->Check(1))
            {
                i->Color(shadow);
                Field();
                Field();
                i->Move((e.l - 0) + bevelWidth / 4 + b + 1, (volatile int &)e.t + 3);
                i->Print(title, 1);
            }
            if (h)
                i->Color(active);
            else
                i->Color(flags & 8 ? disabled : text);
            Field();
            Field();
            i->Move((e.l - 0) + bevelWidth / 4 + b, (volatile int &)e.t + 2);
            i->Print(title, 1);
        }
        buttonDisplay->Unlock();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4cff3e
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void Tile(int x, int y)
    {
        if (1)
        {
            if ((y + 1) * x - 1 > (y - 0) * x)
            {
                l = (y - 0) * x;
                r = (y + 1) * x - 1;
            }
            else
            {
                l = (y + 1) * x - 1;
                r = (y - 0) * x;
            }
            if (x > 0)
            {
                t = 0;
                b = x;
            }
            else
            {
                t = x;
                b = 0;
            }
        }
        else
        {
            l = (y - 0) * x;
            r = (y + 1) * x - 1;
            t = 0;
            b = x;
        }
        return;
    }
    TableRect Shrink()
    {
        l++;
        t++;
        r--;
        b--;
        return *this;
    }
    void T1(int x)
    {
        t = x - 0 - 0 - 0;
        return;
    }
    void B2(int x)
    {
        b = x - 0 - 0 - 0;
        return;
    }
    void L3(int x)
    {
        l = x - 0 - 0;
        return;
    }
    void R4(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void R5(int x)
    {
        r = x - 0 - 0;
        return;
    }
    void B6(int x)
    {
        b = x - 0;
        return;
    }
    void T7(int x)
    {
        t = x;
        return;
    }
    void B8(int x)
    {
        b = x;
        return;
    }
    void L(int x)
    {
        l = x;
        return;
    }
    void R(int x)
    {
        r = x;
        return;
    }
    void T(int x)
    {
        t = x;
        return;
    }
    void B(int x)
    {
        b = x;
        return;
    }
    void Size(int vl, int vt, int vr, int vb)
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
    TableRect *Intersect(TableRect *, TableRect);
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char b, g, r;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
    TableInk();
};
struct TablePort;
struct TableFont
{
    struct Face
    {
        char pad[9], height;
    } *face;
    unsigned Measure(char *);
    void Text(TablePort *, char *, int);
};
struct TablePort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual TablePort *Make(int, int);
    virtual void v8();
    virtual void v9();
    virtual TableInk RGB(int, int, int);
    virtual TableInk Color(TableRGB);
    int pad, w, h, depth, pad2[3];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    char extra[36];
    int ink;
    char spare2[64];
    int key;
    int Ink()
    {
        return ink;
    }
    void Key(int v)
    {
        key = v - 0;
        return;
    }
    void Draw(int, int, TablePort *);
    void Clear()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 0;
        Mode(kind, -1);
        return;
    }
    void Outline()
    {
        int old = mode - 0 - 0;
        mode = 0;
        return;
    }
    void Set(int v)
    {
        ink = v;
        return;
    }
    void Line(int, int);
    void Blit(int, int, TablePort *, TableRect);
    void Gradient(TableRect, TableRGB, TableRGB, int);
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    int Depth()
    {
        return depth;
    }
    void Solid()
    {
        int old = mode - 0 - 0;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
    }
    TableRect Clip(TableRect e)
    {
        TableRect a = box;
        TableRect *b;
        TableRect c;
        TableRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        return a;
    }
};
struct ButtonDisplay
{
    int pad[2];
    void *focus;
    TablePort *Lock(void *);
    void Unlock();
    int Check(int);
};
extern "C"
{
    extern ButtonDisplay *buttonDisplay;
    extern TableRGB buttonColors[];
    extern int buttonKey;
    int boxMagnitude(int);
}
struct CheckColor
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
};
struct CheckMsg
{
    void *child;
    TablePort *port;
    TableRect box;
    int type, id, index, flags, data;
};
struct CheckOwner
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
    virtual void Dispatch(CheckMsg *);
};
extern "C"
{
    extern int checkBlack, bevelWidth;
    void *memset(void *, int, unsigned);
}
class Radio
{
    int pad[2], dirty, redraw;
    TablePort *back;
    TableRect box;
    int id;
    char *title;
    int flags;
    CheckOwner *owner;
    char gap[28];
    TableRGB normal, light, dark, text, other[2], shadow, more[2], disabled, gray, rest[4], active;
    int unused;
    int checked, armed, pressed;
    TablePort *sheet;
    int Visible();
    int Enabled()
    {
        return (flags - 0 - 0 - 0 - 0) & 8 ? 0 : 1;
    }
    int Custom()
    {
        return (flags - 0 - 0 - 0 - 0) & 512 ? 1 : 0;
    }
    CheckOwner *Parent()
    {
        return owner;
    }
    void Draw();
};
extern "C"
{
    extern float radioShade, radioReverse;
    unsigned strlen(const char *);
}
void Radio::Draw()
{
    int a;
    {
        int saved;
        {
            int b;
            {
                TableRect c;
                {
                    int d;
                    {
                        float blue;
                        {
                            TableRect e;
                            {
                                float dr;
                                {
                                    float red;
                                    {
                                        int h;
                                        {
                                            float dg;
                                            {
                                                TablePort *i;
                                                {
                                                    CheckMsg j;
                                                    {
                                                        float green;
                                                        {
                                                            int k;
                                                            {
                                                                int x0;
                                                                {
                                                                    int l;
                                                                    {
                                                                        int line;
                                                                        {
                                                                            float db;
                                                                            {
                                                                                int y0;
                                                                                {
                                                                                    int m;
                                                                                    {
                                                                                        int n;
                                                                                        {
                                                                                            int o;
                                                                                            {
                                                                                                int A;
                                                                                                {
                                                                                                    int B;
                                                                                                    {
                                                                                                        c.l = c.t =
                                                                                                            c.r = c.b =
                                                                                                                0;
                                                                                                        Field();
                                                                                                        e = box;
                                                                                                        Field();
                                                                                                        j.box
                                                                                                            .l = j.box
                                                                                                                     .t =
                                                                                                            j.box.r =
                                                                                                                j.box
                                                                                                                    .b =
                                                                                                                    0;
                                                                                                        Field();
                                                                                                        Field();
                                                                                                        if (!Visible())
                                                                                                            return;
                                                                                                        Field();
                                                                                                        if (buttonDisplay
                                                                                                                ->focus ==
                                                                                                            this)
                                                                                                            h = 1;
                                                                                                        else
                                                                                                            h = 0;
                                                                                                        a = checked;
                                                                                                        d = 0;
                                                                                                        if (!Enabled())
                                                                                                            m = 1;
                                                                                                        else
                                                                                                            m = 0;
                                                                                                        if (!Enabled())
                                                                                                            h = 0;
                                                                                                        if (armed)
                                                                                                        {
                                                                                                            if (pressed)
                                                                                                                d = 1;
                                                                                                            else
                                                                                                                d = 0;
                                                                                                        }
                                                                                                        if (Custom())
                                                                                                        {
                                                                                                            memset(&j,
                                                                                                                   0,
                                                                                                                   44);
                                                                                                            j.child =
                                                                                                                this;
                                                                                                            j.type =
                                                                                                                135;
                                                                                                            j.id = id;
                                                                                                            j.box = box;
                                                                                                            if (!Enabled())
                                                                                                                j.flags |=
                                                                                                                    4;
                                                                                                            Field();
                                                                                                            if (buttonDisplay
                                                                                                                    ->focus ==
                                                                                                                this)
                                                                                                                j.flags |=
                                                                                                                    16;
                                                                                                            Parent()
                                                                                                                ->Dispatch(
                                                                                                                    &j);
                                                                                                            return;
                                                                                                        }
                                                                                                        i = buttonDisplay
                                                                                                                ->Lock(
                                                                                                                    this);
                                                                                                        if (back &&
                                                                                                            redraw &&
                                                                                                            dirty)
                                                                                                        {
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            i->Draw(
                                                                                                                box.l,
                                                                                                                box.t,
                                                                                                                back);
                                                                                                        }
                                                                                                        Field();
                                                                                                        Field();
                                                                                                        b = i->font
                                                                                                                ->face
                                                                                                                ->height -
                                                                                                            1;
                                                                                                        if (sheet)
                                                                                                        {
                                                                                                            A = (h *
                                                                                                                 4) |
                                                                                                                (d *
                                                                                                                 2) |
                                                                                                                a;
                                                                                                            B = sheet
                                                                                                                    ->h;
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            n = e.b -
                                                                                                                e.t;
                                                                                                            o = 0;
                                                                                                            if ((n -
                                                                                                                 0) > B)
                                                                                                                o = (n -
                                                                                                                     B) /
                                                                                                                    2;
                                                                                                            int aa, ab;
                                                                                                            ((CheckColor
                                                                                                                  *)i)
                                                                                                                ->RGB(
                                                                                                                    &aa,
                                                                                                                    255,
                                                                                                                    0,
                                                                                                                    255);
                                                                                                            i->Blend();
                                                                                                            ab = i->ink;
                                                                                                            Field();
                                                                                                            i->Key(
                                                                                                                (volatile int
                                                                                                                     &)
                                                                                                                    ab);
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            TableRect
                                                                                                                tile;
                                                                                                            tile.Tile(
                                                                                                                B, A);
                                                                                                            i->Blit(
                                                                                                                e.l + o,
                                                                                                                e.t + o,
                                                                                                                sheet,
                                                                                                                tile);
                                                                                                        }
                                                                                                        else
                                                                                                        {
                                                                                                            i->Mode(0,
                                                                                                                    -1);
                                                                                                            k = e.l;
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            l = ((unsigned)i
                                                                                                                     ->font
                                                                                                                     ->face
                                                                                                                     ->height -
                                                                                                                 b) /
                                                                                                                    2 +
                                                                                                                e.t;
                                                                                                            k += b / 2;
                                                                                                            x0 = k;
                                                                                                            y0 = l;
                                                                                                            dr =
                                                                                                                normal
                                                                                                                    .r -
                                                                                                                normal.r *
                                                                                                                    radioShade;
                                                                                                            dr /= b;
                                                                                                            dg =
                                                                                                                normal
                                                                                                                    .g -
                                                                                                                normal.g *
                                                                                                                    radioShade;
                                                                                                            dg /= b;
                                                                                                            db =
                                                                                                                normal
                                                                                                                    .b -
                                                                                                                normal.b *
                                                                                                                    radioShade;
                                                                                                            db /= b;
                                                                                                            if (d)
                                                                                                            {
                                                                                                                red =
                                                                                                                    (unsigned)normal
                                                                                                                        .r;
                                                                                                                green =
                                                                                                                    (unsigned)normal
                                                                                                                        .g;
                                                                                                                blue =
                                                                                                                    (unsigned)normal
                                                                                                                        .b;
                                                                                                            }
                                                                                                            else
                                                                                                            {
                                                                                                                red =
                                                                                                                    normal
                                                                                                                        .r *
                                                                                                                    radioShade;
                                                                                                                green =
                                                                                                                    normal
                                                                                                                        .g *
                                                                                                                    radioShade;
                                                                                                                blue =
                                                                                                                    normal
                                                                                                                        .b *
                                                                                                                    radioShade;
                                                                                                                dr *=
                                                                                                                    radioReverse;
                                                                                                                dg =
                                                                                                                    ((float
                                                                                                                          *)&dg -
                                                                                                                     0)[0] *
                                                                                                                    radioReverse;
                                                                                                                db *=
                                                                                                                    radioReverse;
                                                                                                            }
                                                                                                            i->RGB(
                                                                                                                (int)
                                                                                                                    red,
                                                                                                                (int)
                                                                                                                    green,
                                                                                                                (int)
                                                                                                                    blue);
                                                                                                            for (line =
                                                                                                                     0;
                                                                                                                 line <=
                                                                                                                 b / 2;
                                                                                                                 line++)
                                                                                                            {
                                                                                                                i->Move(
                                                                                                                    k,
                                                                                                                    l);
                                                                                                                i->Line(
                                                                                                                    k - b / 2,
                                                                                                                    l + b / 2);
                                                                                                                red -=
                                                                                                                    dr;
                                                                                                                blue -=
                                                                                                                    db;
                                                                                                                green -=
                                                                                                                    dg;
                                                                                                                i->RGB(
                                                                                                                    (int)
                                                                                                                        red,
                                                                                                                    (int)
                                                                                                                        green,
                                                                                                                    (int)
                                                                                                                        blue);
                                                                                                                if (line !=
                                                                                                                    b / 2)
                                                                                                                {
                                                                                                                    i->Move(
                                                                                                                        k,
                                                                                                                        l + 1);
                                                                                                                    i->Line(
                                                                                                                        k - b / 2 +
                                                                                                                            1,
                                                                                                                        l + b / 2);
                                                                                                                    red -=
                                                                                                                        dr;
                                                                                                                    blue -=
                                                                                                                        db;
                                                                                                                    green -=
                                                                                                                        dg;
                                                                                                                    i->RGB(
                                                                                                                        (int)
                                                                                                                            red,
                                                                                                                        (int)
                                                                                                                            green,
                                                                                                                        (int)
                                                                                                                            blue);
                                                                                                                }
                                                                                                                l++;
                                                                                                                k++;
                                                                                                            }
                                                                                                            l = y0;
                                                                                                            k = x0;
                                                                                                            if (checked)
                                                                                                            {
                                                                                                                saved =
                                                                                                                    b;
                                                                                                                b -= - -(
                                                                                                                    bevelWidth /
                                                                                                                    2);
                                                                                                                l +=
                                                                                                                    bevelWidth /
                                                                                                                    4;
                                                                                                                i->RGB(
                                                                                                                    1,
                                                                                                                    1,
                                                                                                                    1);
                                                                                                                for (
                                                                                                                    line =
                                                                                                                        0;
                                                                                                                    line <=
                                                                                                                    b / 2;
                                                                                                                    line++)
                                                                                                                {
                                                                                                                    i->Move(
                                                                                                                        k,
                                                                                                                        l);
                                                                                                                    i->Line(
                                                                                                                        k - b / 2,
                                                                                                                        l + b / 2);
                                                                                                                    if (line !=
                                                                                                                        b / 2)
                                                                                                                    {
                                                                                                                        i->Move(
                                                                                                                            k,
                                                                                                                            l + 1);
                                                                                                                        i->Line(
                                                                                                                            k - b / 2 +
                                                                                                                                1,
                                                                                                                            l + b / 2);
                                                                                                                    }
                                                                                                                    l++;
                                                                                                                    k++;
                                                                                                                }
                                                                                                                b = saved;
                                                                                                            }
                                                                                                            Field();
                                                                                                            if (buttonDisplay
                                                                                                                    ->focus ==
                                                                                                                this)
                                                                                                            {
                                                                                                                i->Set(
                                                                                                                    checkBlack);
                                                                                                                k = e.l;
                                                                                                                Field();
                                                                                                                Field();
                                                                                                                Field();
                                                                                                                Field();
                                                                                                                l = ((unsigned)i
                                                                                                                         ->font
                                                                                                                         ->face
                                                                                                                         ->height -
                                                                                                                     b) /
                                                                                                                        2 +
                                                                                                                    e.t;
                                                                                                                k += b /
                                                                                                                     2;
                                                                                                                i->Move(
                                                                                                                    k,
                                                                                                                    l);
                                                                                                                i->Line(
                                                                                                                    k - b / 2,
                                                                                                                    l + b / 2);
                                                                                                                i->Line(
                                                                                                                    k,
                                                                                                                    l + (b &
                                                                                                                         ~1));
                                                                                                                i->Line(
                                                                                                                    k + b / 2,
                                                                                                                    l + b / 2);
                                                                                                                i->Line(
                                                                                                                    k,
                                                                                                                    l);
                                                                                                            }
                                                                                                        }
                                                                                                        if (title &&
                                                                                                            strlen(
                                                                                                                title))
                                                                                                        {
                                                                                                            i->Clear();
                                                                                                            if (buttonDisplay
                                                                                                                    ->Check(
                                                                                                                        1))
                                                                                                            {
                                                                                                                i->Color(
                                                                                                                    shadow);
                                                                                                                Field();
                                                                                                                Field();
                                                                                                                i->Move(
                                                                                                                    (e.l -
                                                                                                                     0) +
                                                                                                                        bevelWidth /
                                                                                                                            4 +
                                                                                                                        b +
                                                                                                                        1,
                                                                                                                    (volatile int
                                                                                                                         &)e
                                                                                                                            .t +
                                                                                                                        3);
                                                                                                                i->Print(
                                                                                                                    title,
                                                                                                                    1);
                                                                                                            }
                                                                                                            if (h)
                                                                                                                i->Color(
                                                                                                                    active);
                                                                                                            else
                                                                                                                i->Color(
                                                                                                                    flags & 8
                                                                                                                        ? disabled
                                                                                                                        : text);
                                                                                                            Field();
                                                                                                            Field();
                                                                                                            i->Move(
                                                                                                                (e.l -
                                                                                                                 0) +
                                                                                                                    bevelWidth /
                                                                                                                        4 +
                                                                                                                    b,
                                                                                                                (volatile int
                                                                                                                     &)e.t +
                                                                                                                    2);
                                                                                                            i->Print(
                                                                                                                title,
                                                                                                                1);
                                                                                                        }
                                                                                                        buttonDisplay
                                                                                                            ->Unlock();
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x4a5767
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
            if (vr - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 > vt)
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
extern "C"
{
    int boxMagnitude(int);
    int ratioFixed(int, int);
    int spriteMul(int, int);
    int spriteFloor(int);
    int spriteCeil(int);
    int spriteRound(int);
    void spritePalette(int *, int *);
    extern char spriteLevels[];
}
struct ZoomSprite
{
    unsigned short type, w, h, pad;
    char palette, rest[23];
};
struct ZoomPixel
{
    int bits;
};
struct ZoomPort
{
    virtual void v0();
    virtual ZoomPixel At(int, int);
    char pad[28];
    Rect box;
    char gap[28];
    int x, y, more[2];
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, enabled : 1, mode : 4, high : 3;
    char unused[20];
    short **z;
    short *depth;
    int pad2;
    unsigned fog;
    char gap2[16];
    int *map;
    ZoomPort *source;
    int space[2], sx, acc, dx, sy, other, dy;
    char more2[28];
    int shade, frac, whole, phase, read;
    int Mode(int, int);
    void Source(ZoomPort *);
    ZoomPixel Plot(void *, int, int);
    void Lookup(unsigned);
    void Scale(int u, int v)
    {
        sx = u;
        sy = v;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        frac = dx << 16;
        return;
    }
    int Fog()
    {
        if (enabled)
            return mode;
        else
            return -1;
    }
    int Blend(int v)
    {
        int a = blend;
        blend = v;
        Mode(kind, -1);
        return a;
    }
    int Effect(int v, int n)
    {
        int a = mode - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        if (!enabled)
            a = -1;
        if (v == -1)
        {
            mode = 0;
            enabled = 0;
        }
        else
        {
            enabled = 1;
            mode = v;
        }
        shade = n;
        Mode(kind, -1);
        return a;
    }
    void Paint(ZoomSprite *, ZoomPort *, int);
};
void ZoomPort::Paint(ZoomSprite *s, ZoomPort *p, int center)
{
    Rect OUT;
    ZoomPixel b;
    int c, d, e, f, g, h, j, k;
    Rect l;
    int m, n, o;
    {
        char *A;
        int B;
        int *C;
        int D[256];
        int E, F, G, I, H, J, K, L, M, N, O;
        {
            int za, zb;
            int *zc;
            int zd, ze, zf;
            ZoomPort *zg;
            int zh, zi;
            char *zj;
            int zk, zl, zm, zn, zo;
            f = 0;
            Field();
            zg = source;
            if (!sy)
                Scale(sx, sx);
            if (!center)
            {
                zb = spriteFloor(x);
                ze = spriteFloor(y);
                zd = s->w << 16;
                g = s->h << 16;
                J = (0 - x) & 65535;
                G = (0 - y) & 65535;
            }
            else
            {
                zd = s->w * sx;
                g = s->h * sy;
                F = x - (zd >> 1);
                I = y - g;
                J = (0 - F) & 65535;
                G = (0 - I) & 65535;
                zb = spriteFloor(F);
                ze = spriteFloor(I);
            }
            if (!spriteRound(g))
                return;
            OUT.Set(zb, ze, zb + spriteCeil(zd) - 1, ze + spriteCeil(g) - 1);
            OUT.Intersect(&l, box);
            if (!l.Valid())
                return;
            Field();
            Field();
            zk = spriteMul(((l.t - OUT.t) << 16) + G, dy);
            o = spriteFloor(zk);
            m = s->h;
            if (m <= o)
                return;
            Field();
            Field();
            O = l.l - OUT.l;
            Field();
            Field();
            k = box.r - OUT.l;
            j = boxMagnitude(l.b - l.t) + 1;
            Field();
            Field();
            Field();
            c = spriteFloor((l.l - OUT.l) * dx);
            if (s->palette)
                A = (char *)s + 1056;
            else
                A = (char *)s + 32;
            e = l.l;
            Field();
            h = l.t;
            Field();
            for (zf = 0; zf < o; zf++)
            {
                A += 2;
                zi = *(unsigned short *)A;
                A += zi + 2;
            }
            m -= - -o;
            zl = zk & 65535;
            zj = *(unsigned short *)(A + 2) + A + 4;
            if (Fog() != -1 && !fog)
                zm = 0;
            if (Fog() != -1 && fog > 0)
            {
                if (spriteMul(zd, g) / 65536 < 900)
                {
                    L = shade;
                    zh = L;
                    if (s->type == 1536)
                        L *= 3;
                    if (L > 4095)
                        L = 4095;
                    B = read;
                    d = Mode(14, L);
                    f = 1;
                }
                else
                {
                    Lookup(fog);
                    Field();
                    zc = p->map;
                    spritePalette(zc, D);
                    B = read;
                    L = shade;
                    zh = L;
                    if (L > 4095)
                        L = 4095;
                    d = Mode(10, spriteLevels[L]);
                    zn = Effect(-1, 0);
                    zo = Blend(0);
                    Source(0);
                    C = D;
                    for (zf = 1; zf < 256; zf++)
                    {
                        C++;
                        Plot(C, (int)C, 1);
                    }
                    Effect(zn, zh);
                    Blend(zo);
                    Mode(d, -1);
                    read = B;
                    p->map = D;
                    Field();
                    f = 2;
                }
            }
            Source(p);
            while (j)
            {
                za = *(unsigned short *)A;
                A += 2;
                zi = *(unsigned short *)A;
                A += 2;
                if (!zi)
                    goto advance;
                if (za + zi < c)
                    goto advance;
                if (s->type == 1024)
                    M = (sx * za) >> 16;
                else
                    M = spriteCeil(sx * za - J);
                if ((M - 0) < O)
                    M = O;
                if (k < M)
                    goto advance;
                if (s->type == 1024)
                {
                    H = za << 16;
                    K = 0;
                    n = 0;
                }
                else
                {
                    H = ratioFixed((M << 16) + J, sx);
                    K = H << 16;
                    n = spriteFloor(H) - za;
                }
                if ((zi - 0) > n)
                {
                    E = spriteCeil(spriteMul(((za + zi) << 16) - H, sx));
                    A += n;
                }
                else
                    E = 1;
                if ((E - 0 - 0) + M > k)
                    E = k - M + 1;
                if (E)
                {
                    N = (e - 0 - 0) + M - O;
                    while (zl < 65536 && j)
                    {
                        b = At((e - 0 - 0) + M - O, h);
                        if (enabled && z)
                        {
                            Field();
                            Field();
                            depth = z[h - box.t] + N - box.l;
                        }
                        phase = K;
                        Plot(A, b.bits, E);
                        zl += dy;
                        h++;
                        j--;
                    }
                }
                else
                {
                advance:
                    while (zl < 65536 && j)
                    {
                        zl += dy;
                        h++;
                        j--;
                    }
                }
                while (zl >= 65536 && m)
                {
                    zl -= 65536;
                    A = zj;
                    zj += *(unsigned short *)(A + 2) + 4;
                    m--;
                }
                if (m <= 0)
                    break;
            }
            if (f == 1)
            {
                Mode(d, -1);
                read = B;
            }
            if (f == 2)
            {
                p->map = zc;
                Field();
            }
            Source(zg);
        }
    }
    return;
}
#endif
