#pragma pack(1)
#if RETAIL_ROUTINE == 0x444382
struct ItemList
{
    short count;
    char pad[8];
    short ids[1];
};
extern "C"
{
    extern unsigned char itemChange;
    short *FindItemID(short *, int, int);
    void *memmove(void *, const void *, unsigned);
}
inline void Field()
{
    return;
}
extern "C" void ChangeItem(int id, unsigned char state, unsigned char *flags, ItemList *list)
{
    struct
    {
        int count;
        short *start, *found;
    } f;
    if ((flags[id] & 2) && state != 8)
        return;
    if (state == 8)
        state = 0;
    itemChange = 1;
    Field();
    if (state)
    {
        flags[id] &= 4;
        flags[id] |= state;
    }
    else
        flags[id] = 0;
    if (state == 4)
        return;
    f.start = list->ids;
    f.found = 0;
    f.count = list->count;
    if (f.count)
        f.found = FindItemID(f.start, id, f.count);
    if (state == 1)
    {
        if (!f.found)
        {
            memmove(f.start + 1, f.start, f.count * 2);
            *f.start = id;
            list->count++;
        }
    }
    else if (state == 2 || !state)
    {
        if (f.found)
        {
            f.count -= ((char *)f.found - (char *)f.start) / 2 + 1;
            memmove(f.found, f.found + 1, 2 * f.count);
            list->count--;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47fc7d
struct DiscFile
{
    char pad[0x15a];
    int size;
};
struct CopyManager
{
    DiscFile *Open(char *, int);
    int Read(DiscFile *, char *, int);
    int Write(DiscFile *, char *, int);
    void Close(DiscFile *);
};
extern "C" CopyManager *copyManager;
struct DiscProgress
{
    void Advance(float);
};
extern "C" int CopyDiscFile(DiscProgress *progress, char *name, char *dest)
{
    struct
    {
        DiscFile *in, *out;
        char *buf;
        int n, left;
    } f;
    f.in = 0;
    f.out = 0;
    f.in = copyManager->Open(name, 0);
    if (!f.in)
        return 0;
    if (dest)
    {
        f.out = copyManager->Open(dest, 33);
        if (!f.out)
        {
            copyManager->Close(f.in);
            return 0;
        }
    }
    f.buf = new char[8192];
    f.left = f.in->size;
    while ((f.n = f.left < 8192 ? f.left : 8192) != 0)
    {
        if (copyManager->Read(f.in, f.buf, f.n) != f.n)
            return 0;
        if (dest)
        {
            if (copyManager->Write(f.out, f.buf, f.n) != f.n)
                return 0;
        }
        f.left -= f.n;
        if (progress)
            progress->Advance((float)f.n);
    }
    delete[] f.buf;
    copyManager->Close(f.in);
    if (f.out)
        copyManager->Close(f.out);
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x422c57
inline void Field()
{
    return;
}
struct GreenButton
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
    virtual void Show(int);
    virtual void v43();
    virtual void v44();
    virtual void v45();
};
extern "C"
{
    extern unsigned char codeSolved;
    char *strcpy(char *, const char *);
    unsigned strlen(const char *);
}
#pragma intrinsic(strcpy, strlen)
struct GreenPanel
{
    char pad[0x84];
    int a;
    char gap[16];
    int b;
    char gap2[0x4df - 0x9c];
    char label[13];
    int locked;
    char gap3[8];
    char *answer;
    int len;
    char gap4[20];
    GreenButton *left, *right;
    int x;
    unsigned char rgb[3];
    GreenButton *status;
    int y;
    unsigned char rgb2[3];
    void Base(int);
    void Update(int);
};
void GreenPanel::Update(int id)
{
    Base(id);
    if (!locked)
    {
        Field();
        if (codeSolved == 3)
        {
            b = 0;
            a = 0;
            right->Show(1);
            x = 78;
            rgb[2] = 0;
            rgb[1] = 192;
            rgb[0] = 0;
            right->v41();
            left->Show(1);
            strcpy(label, answer);
            len = strlen(answer);
            left->v41();
            y = 59;
            rgb2[2] = 0;
            rgb2[1] = 192;
            rgb2[0] = 0;
            status->v45();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43e9ae
inline void Field()
{
    return;
}
struct TextFont
{
    char pad[19];
    short height;
};
struct Ink
{
    unsigned char r, g, b;
};
struct TextWindow
{
    char pad[20];
    int l, t, r, b;
};
struct WrapSurface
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
    virtual void Color(int *, Ink);
    char pad[96];
    TextFont *font;
    void Print(int, int, char *);
};
struct WrapHost
{
    WrapSurface *Begin(int);
    void End();
};
struct WrapBank
{
    char *Read(int, char *, int);
};
extern "C"
{
    extern WrapBank *wrapBank;
    extern WrapHost *wrapHost;
    int boxMagnitude(int);
    char *WrapLine(char *, int, int, char *, int *, TextFont *, int);
}
struct WrapPanel
{
    void Clear(TextWindow *);
    void Draw(TextWindow *, int, TextFont *, Ink *, int);
};
void WrapPanel::Draw(TextWindow *w, int id, TextFont *font, Ink *color, int flags)
{
    struct
    {
        int ink;
        char line[100];
        int width, y, x;
        WrapSurface *s;
        int adjust;
        char buffer[100];
        int len;
        char *p;
    } f;
    f.s = wrapHost->Begin(0);
    if (!(flags & 1))
        Clear(w);
    f.s->Color(&f.ink, *color);
    f.s->font = font;
    Field();
    Field();
    Field();
    Field();
    Field();
    f.y = w->t + (boxMagnitude(w->b - w->t) + 1 - font->height) / 2;
    f.p = wrapBank->Read(id, f.buffer, 100);
    Field();
    f.width = boxMagnitude(w->r - w->l) + 1;
    Field();
    f.adjust = 7;
    do
    {
        f.p = WrapLine(f.p, f.width, 0, f.line, &f.len, font, 0);
        if (*f.p)
        {
            f.y -= f.adjust;
            f.adjust = 0;
        }
        Field();
        Field();
        f.x = w->l + (f.width - f.len) / 2;
        f.s->Print(f.x, f.y, f.line);
        f.y += 14;
    } while (*f.p);
    wrapHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x489e53
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Ink
{
    unsigned char r, g, b;
};
struct TypingCanvas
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
    virtual void InkColor(int *, Ink);
    char pad[72];
    int x, y;
    void Print(char *, int);
};
struct TypingHost
{
    TypingCanvas *Begin(int);
    void End();
};
extern "C"
{
    extern TypingHost *typingHost;
    unsigned strlen(const char *);
}
#pragma intrinsic(strlen)
struct TypeControl
{
    char pad[20];
    int x, y, id;
};
struct TypePanel
{
    char pad[0x1bd];
    TypeControl *field;
    char gap[0x4eb - 0x1c1];
    char text[21];
    int pos, max, x, y, step;
    void Refresh(TypeControl *);
};
void TypePanel::Refresh(TypeControl *w)
{
    struct
    {
        int n;
        TypingCanvas *s;
        char ch[4];
    } a;
    Ink b;
    struct
    {
        int ink, i;
    } c;
    Point d;
    Point e;
    struct
    {
        int x, y;
    } f;
    struct
    {
        int x, y;
    } g;
    if (w->id != 0x7fc)
        return;
    b.b = 255;
    b.g = 0;
    b.r = 0;
    a.ch[1] = 0;
    a.n = strlen(text);
    a.n = a.n < max ? a.n : max;
    a.s = typingHost->Begin(0);
    a.s->InkColor(&c.ink, b);
    pos = 0;
    for (c.i = 0; c.i < a.n; c.i++)
    {
        a.ch[0] = text[c.i];
        Field();
        Field();
        Field();
        Field();
        g.y = field->y + y;
        g.x = step * pos + field->x + x;
        f.y = a.s->y;
        f.x = a.s->x;
        e.x = f.x;
        e.y = f.y;
        Field();
        a.s->x = g.x;
        a.s->y = g.y;
        d = e;
        Field();
        a.s->Print(a.ch, 0);
        pos++;
    }
    typingHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x45120b
inline void Field()
{
    return;
}
extern "C"
{
    double sin(double);
    double cos(double);
    double sqrt(double);
    int abs(int);
    extern short playerX, playerY, listenerAngle;
    extern double tenthDegree, radDivisor, panFloor, panHalf, panFull;
}
#pragma intrinsic(sin, cos, sqrt, abs)
struct SpatialScript
{
    void Position(int, int, int, short);
};
void SpatialScript::Position(int id, int x, int y, short scale)
{
    struct
    {
        short volume, pad;
        double angle, distance;
        int dy, depth, pan, side;
        double s, c;
        int dx;
    } f;
    Field();
    f.dx = x - playerX;
    Field();
    f.dy = y - playerY;
    Field();
    Field();
    f.angle = (listenerAngle % 10) * tenthDegree + listenerAngle / 10;
    f.angle /= radDivisor;
    f.s = sin(f.angle);
    f.c = cos(f.angle);
    f.side = (int)(f.dx * f.c - f.dy * f.s);
    f.depth = abs((int)(f.dx * f.s + f.dy * f.c));
    f.distance = sqrt((f.side | 0) * f.side + f.depth * f.depth);
    f.volume = 100 - (short)(f.distance / scale);
    if (f.volume < 0)
        f.volume = 0;
    if ((f.c = f.depth / f.distance) < panFloor)
        f.c = 0.175;
    if (f.side < 0)
        f.pan = (int)(f.c * panHalf);
    else
        f.pan = (int)(panFull - f.c * panHalf);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x470e6c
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
struct ItemCanvas
{
    char pad[8];
    int width, height;
    void Draw(int, int, void *);
    void Copy(int, int, ItemCanvas *, Rect);
};
struct ItemHost
{
    ItemCanvas *Begin(int);
    void End();
};
extern "C" ItemHost *itemHost;
struct BoardItem
{
    int unused;
    void *image;
    int x, y;
    char pad[34];
    BoardItem *next;
};
struct BoardView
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    char pad[16];
    int x, y;
    char gap[0x101 - 28];
    ItemCanvas *source, *canvas;
    char gap2[0x10a0 - 0x109];
    BoardItem *head;
    char rest[0x1a13 - 0x10a4];
    int dirty, state;
    void Prepare();
    void Paint(ItemCanvas *);
    void Draw();
};
void BoardView::Draw()
{
    BoardItem *a;
    Rect b;
    ItemCanvas *c;
    b.Set(159, 86, 474, 401);
    Prepare();
    v62();
    if (dirty || state)
    {
        Field();
        Field();
        canvas->Copy(b.l, b.t, source, b);
        Paint(canvas);
        dirty = state;
        for (a = head; a; a = a->next)
        {
            Field();
            Field();
            canvas->Draw(a->x, a->y, a->image);
        }
        c = itemHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c->Copy((x - 0) + b.l, (y - 0) + b.t, canvas, b);
        itemHost->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41de44
inline void Field()
{
    return;
}
struct InputWindow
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
    char pad[40];
    int flags;
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    void Disable();
};
struct CursorUI
{
    char pad[176];
    InputWindow *main;
    int unused;
    InputWindow *popup;
};
struct CursorMode
{
    char pad[34];
    unsigned char active;
};
struct CursorGate
{
    int Allowed();
};
struct CursorData
{
    char pad[264];
    int locked;
};
struct CursorStatus
{
    char pad[24];
    int busy;
};
extern "C"
{
    __declspec(dllimport) int __stdcall GetSystemMetrics(int);
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
    extern int cursorHook;
    void CursorAction(int, int);
    extern unsigned char popupMode, mouseEnabled;
    extern CursorUI *cursorUI;
    extern CursorMode *cursorMode;
    extern CursorGate *cursorGate;
    extern CursorStatus *cursorStatus;
}
struct MouseView
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void Up(int, int);
    char pad[0x98 - 4];
    int held;
    char gap[0xc0 - 0x9c];
    CursorData *data;
    int PopupOpen()
    {
        return popupMode;
    }
    int Locked()
    {
        return data->locked;
    }
    int Busy()
    {
        return cursorStatus->busy;
    }
    void Pan(int, int);
    void Set(int, int, int);
    void Motion(int, int);
};
void MouseView::Motion(int x, int y)
{
    Field();
    if (held)
    {
        if (!(GetAsyncKeyState(GetSystemMetrics(23) ? 1 : 2) & 0x8000))
        {
            Up(x, y);
            return;
        }
        Pan(x, y);
        return;
    }
    else
    {
        Field();
        if (cursorHook)
            CursorAction(x, y);
        else
        {
            Field();
            if (popupMode && cursorUI->popup->Visible())
            {
                cursorUI->popup->Disable();
                Field();
                if (cursorMode->active)
                    cursorUI->main->v52();
                return;
            }
        }
    }
    Field();
    if (mouseEnabled && !PopupOpen() && cursorGate->Allowed() && !Locked() && !Busy())
        Set(x, y, 1);
    return;
}
#endif
