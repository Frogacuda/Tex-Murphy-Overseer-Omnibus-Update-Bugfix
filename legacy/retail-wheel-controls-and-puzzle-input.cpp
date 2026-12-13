#pragma pack(1)
#if RETAIL_ROUTINE == 0x432e1c
extern "C"
{
    int abs(int);
    extern char codeSolved;
}
inline void Field()
{
    return;
}
struct Piece
{
    int gap[2], x, y, pad[2], tx, ty;
    char drawn, state, tail[24];
};
struct PieceBoard
{
    char gap[0x115];
    int dist, n, pad, type;
    char more[23];
    short coords[512];
    int index, last[2];
    Piece pieces[1];
    int Check();
};
int PieceBoard::Check()
{
    Piece *a;
    short *b;
    int c, d, e;
    a = pieces;
    for (e = 0; n > e; e++)
    {
        if (a->state)
            break;
        Field();
        if (abs(a->x - a->tx) > dist)
            break;
        Field();
        if (abs(a->y - a->ty) > dist)
            break;
        a++;
    }
    if (n != e && (type == 3 || type == 5))
    {
        a = pieces;
        b = coords + index * 2;
        for (e = 0; n > e; e++)
        {
            c = *b++;
            d = *b++;
            if (a->state != 4)
                break;
            Field();
            if (abs(a->x - c) > dist + 2)
                break;
            Field();
            if (abs(a->y - d) > dist + 2)
                break;
            a++;
        }
    }
    if (n == e)
    {
        codeSolved = 1;
        Field();
        Field();
        Field();
        return 1;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x50c51a
extern "C"
{
    double sqrt(double);
    extern float basisZero;
}
#pragma intrinsic(sqrt)
inline void Field()
{
    return;
}
struct Axis
{
    float x, y, z;
};
struct Basis
{
    float x, y, z, w;
};
extern "C" void AdjustBasis(Basis *p)
{
    union {
        Axis v;
        struct
        {
            float x, y, z;
        };
    } a, b, c;
    Axis d, e;
    float f, g;
    d.z = p[0].z;
    d.y = p[0].y;
    d.x = p[0].x;
    b.x = d.x;
    b.y = d.y;
    b.v.z = d.z;
    Field();
    e.z = p[1].z;
    e.y = p[1].y;
    e.x = p[1].x;
    c.x = e.x;
    c.y = e.y;
    c.z = e.z;
    Field();
    Field();
    a.x = b.y * c.z - c.y * b.z;
    a.v.y = b.v.z * c.x - c.z * b.x;
    a.z = c.y * b.x - b.y * c.x;
    Field();
    Field();
    f = sqrt(a.v.z * a.v.z + a.y * a.v.y + a.x * a.x);
    Field();
    if (f != basisZero)
    {
        a.x /= f;
        a.v.y /= f;
        a.z /= f;
    }
    Field();
    b.x = c.y * a.z - a.v.y * c.z;
    b.y = c.z * a.x - a.z * c.x;
    b.v.z = a.v.y * c.x - c.y * a.x;
    Field();
    Field();
    g = sqrt(b.v.z * b.v.z + b.y * b.y + b.x * b.x);
    Field();
    if (g != basisZero)
    {
        b.x /= g;
        b.y /= g;
        b.v.z /= g;
    }
    Field();
    p[0].x = b.x;
    p[0].y = b.y;
    p[0].z = b.v.z;
    p[2].x = a.x;
    p[2].y = a.v.y;
    p[2].z = a.z;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43eb42
struct RGB
{
    char r, g, b;
};
struct TextFace
{
    char *data;
    char pad[15];
    short height;
    int Width(char *);
};
struct Names
{
    char *Get(int, char *, int);
};
extern "C" Names *labelNames;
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
    virtual void Set(Shade *, RGB);
    char prefix[4];
    int width, height;
    char pad[0x3c];
    int x, y, u;
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    int unused2, padding;
    TextFace *face;
    char tail[0x6c];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Line(char *, int);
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
struct Cell
{
    int pad[5], l, t, r, b;
};
struct XY
{
    int x, y;
};
extern "C"
{
    int boxMagnitude(int);
    char *WrapText(char *, int, int, char *, int *, TextFace *, int);
}
struct CellList
{
    void Erase(Cell *);
    void Label(Cell *, int, TextFace *, RGB *, int);
};
void CellList::Label(Cell *p, int id, TextFace *font, RGB *color, int flags)
{
    char *a;
    int b;
    char c[100];
    int d;
    Canvas *e;
    int f, g, h;
    char i[100];
    Shade j;
    XY k, l, m;
    e = graphicsWinMan->BeginPaint(0);
    if (!(flags & 1))
        Erase(p);
    e->Set(&j, *color);
    e->face = font;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    g = ((unsigned)(boxMagnitude(p->b - p->t) + 1 - font->data[9]) >> 1) + p->t;
    a = labelNames->Get(id, c, 100);
    Field();
    h = boxMagnitude(p->r - p->l) + 1;
    Field();
    d = 7;
    do
    {
        a = WrapText(a, h, 0, i, &b, font, 1);
        if (*a)
        {
            g -= d;
            d = 0;
        }
        Field();
        Field();
        f = p->l + (h - b) / 2;
        m.y = e->y;
        m.x = e->x;
        l.x = m.x;
        l.y = m.y;
        Field();
        e->x = f;
        e->y = g;
        k = l;
        Field();
        e->Line(i, 0);
        g += 14;
    } while (*a);
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x412fce
struct WalkPoint
{
    int x, y;
};
struct Walker
{
    int pad, x, y, area, node;
    char gap;
    int steps;
    char dir, more[69], flags;
};
extern "C"
{
    extern WalkPoint walkStep[];
    int rand();
}
struct WalkGrid
{
    int Try(int, int, int *, int *);
    void Advance(Walker *);
};
void WalkGrid::Advance(Walker *p)
{
    int a, b, c, d, e, f;
    for (c = 0; p->steps > c; c++)
    {
        for (b = 0; b < 5; b++)
        {
            if (b == 4 && (rand() & 15) < 5)
                continue;
            if (rand() & 1)
                d = b;
            else
                d = 0 - b;
            a = (p->dir + d) & 7;
            e = walkStep[a].x + p->x;
            f = walkStep[a].y + p->y;
            if (Try(e, f, &p->area, &p->node))
            {
                p->x = e;
                p->y = f;
                p->dir = a;
                break;
            }
            if (!b || b == 4)
                continue;
            a = (p->dir - d) & 7;
            e = walkStep[a].x + p->x;
            f = walkStep[a].y + p->y;
            if (Try(e, f, &p->area, &p->node))
            {
                p->x = e;
                p->y = f;
                p->dir = a;
                break;
            }
        }
        if (b == 5 || p->area == -1)
        {
            p->flags |= 4;
            break;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x479db7
struct TapControl;
struct TapHost
{
    void Cancel(int, TapControl *);
};
struct TapKeys
{
    void Read(char *);
};
struct TapMotion
{
    void Turn(float);
    void Move(float);
    void Slide(float);
    void Pitch(float);
    void Lift(float);
};
extern "C"
{
    extern TapHost *tapHost;
    extern TapKeys tapKeys;
    extern TapMotion *tapMotion;
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}
struct TapControl
{
    char pad[332];
    int active, dir;
    void Base(int);
    void Tick(int);
};
void TapControl::Tick(int t)
{
    float a;
    int b, c;
    char d[20];
    int e;
    if (t == 80)
    {
        if (active)
        {
            active = 0;
            tapHost->Cancel(80, this);
            tapKeys.Read(d);
            a = 1;
            c = GetAsyncKeyState(d[14]);
            if (c)
                a = 2;
            b = GetAsyncKeyState(d[12]);
            if (b)
                a = 1.5;
            e = GetAsyncKeyState(d[15]);
            if (e)
                a = 0.25;
            switch (dir)
            {
            case 4:
                tapMotion->Turn(a);
                break;
            case 6:
                tapMotion->Turn(-a);
                break;
            case 0:
                tapMotion->Move(a);
                break;
            case 2:
                tapMotion->Move(-a);
                break;
            case 9:
                tapMotion->Slide(a);
                break;
            case 11:
                tapMotion->Slide(-a);
                break;
            case 10:
                tapMotion->Pitch(-a);
                break;
            case 12:
                tapMotion->Pitch(a);
                break;
            case 8:
                tapMotion->Lift(a);
                break;
            case 7:
                tapMotion->Lift(-a);
                break;
            default:
                break;
            }
            dir = 0;
        }
    }
    else
        Base(t);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x455683
extern "C"
{
    extern char codeSolved;
    char *strcpy(char *, const char *);
    void *memset(void *, int, unsigned);
    void *memcpy(void *, const void *, unsigned);
}
inline void Field()
{
    return;
}
struct LetterBox
{
    char pad[36];
    int id;
    void Get(char *, int);
};
struct WordEntryPanel
{
    char pad[132];
    int status, gap[4], time;
    char more[0x4f5 - 156], reset[130], words[5][26], tail[16], hint;
    void Close(int);
    void Type(int);
    int Check();
    void Update();
    void Change(LetterBox *, int);
};
void WordEntryPanel::Change(LetterBox *p, int msg)
{
    char *a, *b;
    LetterBox *c;
    char d[26];
    int e;
    char f;
    int g;
    g = p->id;
    Field();
    switch (g)
    {
    case 1:
    case 2:
        if (msg == 100)
            Close(0);
        break;
    case 2350:
    case 2351:
    case 2352:
    case 2353:
    case 2354:
        if (msg == 600)
        {
            c = p;
            c->Get(d, 26);
            a = d;
            b = words[g - 2350];
            for (e = 0; e < 26; e++)
            {
                f = *a++;
                if (*b++ != f)
                {
                    Type(f);
                    break;
                }
                if (!f)
                    break;
            }
            b = words[g - 2350];
            memset(b, 0, 26);
            strcpy(b, d);
            if (Check())
            {
                codeSolved = 1;
                Field();
                Close(0);
            }
            Field();
            if (codeSolved == 3)
            {
                time = 0;
                status = 0;
                hint = 1;
                memcpy(words, reset, 130);
                Update();
            }
        }
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41686e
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
extern "C" int boxMagnitude(int);
struct Block
{
    int pad[2];
    Rect box;
    char tail[34];
};
struct BlockBoard
{
    char gap[0x548];
    Block blocks[56];
    char pad[19];
    signed char cells[4][8];
    void Start(int);
    void Mark(Block *, Rect *);
    int Wide(Block *, int, int);
    int Small(Block *, int, int);
    int Scan(int);
};
int BlockBoard::Scan(int p)
{
    Block *a;
    int b, c, d, e, f, g;
    Rect h;
    e = 1;
    Start(p);
    if (cells[0][1] == -1 && cells[0][2] == -1 && cells[0][3] == -1)
    {
        h.Set(165, 46, 346, 109);
        Mark(0, &h);
        Start(0);
        return 0;
    }
    c = 0;
    for (d = 0; d <= 3; d++)
    {
        for (f = 0; f < 8; f++)
        {
            b = cells[d][f];
            if (b == 99)
                continue;
            if (b >= 0)
            {
                if (c & (1 << b))
                    continue;
                a = blocks + b;
                Field();
                if (boxMagnitude(a->box.r - a->box.l) + 1 > 60)
                    g = Wide(a, d, f);
                else
                    g = Small(a, d, f);
                if (!g)
                {
                    e = 0;
                    break;
                }
                c |= 1 << b;
            }
        }
        if (!e)
            break;
    }
    if (!e)
        Mark(a, 0);
    Start(0);
    return e;
}
#endif

#if RETAIL_ROUTINE == 0x41b0a3
inline void Field()
{
    return;
}
struct LeverCursor
{
    void Get(int *, int *);
    void Hide(int);
    void Show();
};
struct LeverHost
{
    char pad[28];
    void *screen;
    char gap[180];
    LeverCursor *cursor;
};
extern "C"
{
    extern LeverHost *leverHost;
    void LeverDelay(int, int);
}
struct LeverMessage
{
    char pad[28];
    int id, more[2], flags;
};
struct LeverArt
{
    int pad[3], frame, more[4];
};
struct LeverPart
{
    int id;
    char pad[84];
};
struct LeverPanel
{
    char pad[24];
    int y;
    char gap[0x4fb - 28];
    union {
        LeverPart parts[3];
        struct
        {
            char more[232];
            LeverArt arts[3];
            int direction, next, tail[4], busy;
        };
    };
    void Draw(void *, LeverArt *);
    void Move();
    void Click(LeverMessage *);
};
void LeverPanel::Click(LeverMessage *p)
{
    LeverArt *a;
    int b, c, d, e, f, g;
    void *h;
    signed char k[7] = {1, 2, 3, 2, 1, 0, -1};
    signed char *j, i[7] = {4, 5, 6, 5, 4, 0, -1};
    e = d = c = b = 0;
    Field();
    if (p->flags & 4)
    {
        if (busy)
        {
            p->flags = 2;
            return;
        }
        leverHost->cursor->Get(&f, &g);
        Field();
        Field();
        g -= -(-y);
        if (g <= 105)
        {
            j = i;
            direction = 1;
        }
        else
        {
            j = k;
            direction = -1;
        }
        if (p->id == 2201)
            direction *= -1;
        busy = 1;
        leverHost->cursor->Hide(1);
        Field();
        h = leverHost->screen;
        a = arts + (p->id - 2200);
        for (; *j != -1; j++)
        {
            a->frame = *j;
            Draw(h, a);
            LeverDelay(160, 2);
        }
        p->flags = 2;
        leverHost->cursor->Show();
        next = parts[p->id - 2200].id;
        Move();
        busy = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4743c9
inline void Field()
{
    return;
}
struct InputPad;
struct InputHost
{
    int pad[2];
    InputPad *focus;
};
extern "C"
{
    extern InputHost *inputHost;
    extern char codeSolved;
    int padChar(int);
    int padUpper(int);
    int padCompare(char *, char *);
    char *strcpy(char *, const char *);
}
struct InputPad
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
    virtual void Focus();
    virtual void v44();
    virtual void Refresh();
    char gap[32];
    int id;
    char pad[0x111 - 40], solution[970], text[14];
    int pos;
    InputPad *Get(int);
    void End(int);
    void Draw(int);
    void Move(int);
    void Base(int);
    void Show();
    void Press(int);
};
void InputPad::Press(int k)
{
    int a;
    InputPad *b;
    Field();
    if (0)
        return;
    {
        if (padChar(k) || k == 32)
        {
            text[pos] = padUpper(k);
            b = Get(pos + 2200);
            b->Refresh();
            Field();
            Field();
            if (!padCompare(text, solution))
            {
                codeSolved = 1;
                Field();
                End(0);
            }
            pos++;
            if (pos > 4)
                pos = 0;
            Draw(1);
            Move(-1);
        }
        if (k == 9)
        {
            Field();
            b = inputHost->focus;
            if (b == this)
            {
                b = Get(pos + 2200);
                b->Focus();
            }
        }
        Base(k);
        if (k == 9)
        {
            Field();
            b = inputHost->focus;
            Field();
            a = b->id - 2200;
            if (a >= 0 && a <= 4)
            {
                pos = a;
                Draw(1);
                Move(-1);
            }
        }
        Field();
        if (codeSolved == 3)
        {
            strcpy(text, solution);
            Show();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41a0d4
inline void Field()
{
    return;
}
struct WheelRect
{
    int l, t, r, b;
};
struct WheelCanvas
{
    void Copy(int, int, WheelCanvas *, WheelRect);
};
struct WheelCursor
{
    void Hide(int);
    void Show();
};
struct WheelHost
{
    char gap[212];
    WheelCursor *cursor;
    WheelCanvas *Begin(int);
    void End();
};
extern "C"
{
    extern WheelHost *wheelHost;
    extern char codeSolved;
    void LeverDelay(int, int);
}
struct Wheel
{
    int pad[7], index, n, tail[13];
};
struct Wheels
{
    char pad[20];
    int x, y;
    char gap[229];
    WheelCanvas *back;
    char more[0x4db - 261];
    Wheel wheels[3];
    char tail[96];
    int delta, count;
    WheelRect box;
    void Render(WheelCanvas *, Wheel *);
    void Paint(int, int);
    void Done(int);
    void Rotate();
};
void Wheels::Rotate()
{
    Wheel *a;
    WheelCanvas *b;
    int c, d, e;
    wheelHost->cursor->Hide(1);
    for (c = 0; count > c; c++)
    {
        a = wheels;
        e = delta;
        for (d = 0; d < 3; d++)
        {
            a->index += e;
            if (a->index >= a->n)
                a->index = 0;
            else if (a->index < 0)
                a->index = a->n - 1;
            a++;
            e = 0 - e;
        }
        Render(back, wheels);
        Render(back, wheels + 2);
        Render(back, wheels + 1);
        Paint(0, 0);
        b = wheelHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        b->Copy(x * 1 + box.l, y * 1 + box.t, back, box);
        wheelHost->End();
        LeverDelay(40, 2);
    }
    wheelHost->cursor->Show();
    if (!wheels[0].index && !wheels[1].index && !wheels[2].index)
    {
        codeSolved = 1;
        Field();
        Done(0);
    }
    return;
}
#endif
