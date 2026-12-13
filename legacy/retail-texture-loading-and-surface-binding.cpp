#pragma pack(1)
#if RETAIL_ROUTINE == 0x417857
struct CellShape
{
    char *data;
};
extern "C"
{
    extern char cellMask[], cellRequired[];
    int shapeCompare(char *, char *, int);
}
struct ShapePuzzle
{
    char pad[0x11fd], flags, more[13], cells[40], tail[5], r, g, b;
    CellShape *Find(int, int);
    CellShape *Next(int, int);
    void Mark(CellShape *, int);
    void Test();
};
void ShapePuzzle::Test()
{
    CellShape *a, *b;
    char c, *d;
    CellShape *e;
    char f;
    int g, h, i;
    char *j;
    int k;
    char l;
    l = 1;
    e = 0;
    d = cellMask;
    j = cellRequired;
    h = 140;
    for (i = 0; i < 5 && l; i++)
    {
        f = *d++;
        c = *j++;
        g = 140;
        for (k = 0; k < 8; k++)
        {
            a = Find(g, h);
            if (f & 1)
            {
                if (!a && !(c & 1))
                {
                    l = 0;
                    break;
                }
                if (a && !(c & 1) && !e && !shapeCompare(cells, a->data, 40))
                {
                    while ((b = Next(g, h)) != 0)
                    {
                        if (shapeCompare(cells, b->data, 40))
                            break;
                    }
                    if (!b)
                        e = a;
                }
            }
            else if (a)
            {
                l = 0;
                break;
            }
            f >>= 1;
            c >>= 1;
            g += 60;
        }
        h += 60;
    }
    if (!l)
        return;
    if (e)
    {
        this->b = 0;
        this->g = 148;
        r = 252;
        flags |= 2;
        Mark(e, 0);
        this->b = 255;
        this->g = 0;
        r = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x452cf2
struct TextFace;
struct PageStrings
{
    void Read(int, char *, int);
};
extern "C"
{
    extern PageStrings *pageStrings;
    void PageLoad(int, int, char *, int, int *);
    char *WrapText(char *, int, int, char *, int *, TextFace *, int);
    unsigned strlen(char *);
}
struct Paginator
{
    char pad[406];
    TextFace *font;
    char more[0x4db - 410], data[1500];
    char *lines[100];
    char prev[30], next[30], tail[12];
    int last, count, id, rows;
    void Start();
};
void Paginator::Start()
{
    int a;
    char *b, *c;
    int d;
    char e[1500], f;
    int g;
    pageStrings->Read(28, next, 30);
    pageStrings->Read(66, prev, 30);
    PageLoad(id, -1, e, 1500, &g);
    for (b = c = e; *b; b++, c++)
    {
        f = *b++;
        if (f == 92 && *b == 114)
        {
            f = 13;
            b++;
        }
        *c++ = f;
    }
    *c = 0;
    b = e;
    c = data;
    for (count = 0; *b && count < 100; count++)
    {
        lines[count] = c;
        b = WrapText(b, 446, 0, c, &d, font, 0);
        c += strlen(c) + 1;
    }
    if (count == 15)
    {
        last = 0;
        rows = 15;
    }
    else
    {
        a = (count + 13) / 14;
        last = a - 1 > 0 ? a - 1 : 0;
        rows = 14;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40e9fa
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
struct RowColor
{
    int n;
};
struct RowPoint
{
    int x, y;
};
struct RowCanvas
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
    virtual void Color(RowColor *, int, int, int);
    char gap[72];
    int x, y;
    void Text(char *, int);
    void Copy(int, int, RowCanvas *, Rect);
};
struct RowItem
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
    virtual void Show();
};
struct RowHost
{
    RowCanvas *Begin(int);
    void End();
};
struct RowStrings
{
    char *Read(int);
};
extern "C"
{
    extern RowHost *rowHost;
    extern RowStrings *rowStrings;
    extern char rowFlags[];
    extern int rowData[];
    void SetRowFont(RowCanvas *);
}
struct LabelRows
{
    char pad[20];
    int x, y;
    char more[229];
    RowCanvas *back;
    int pad2[2], count, indices[82];
    void Reset(int);
    RowItem *Get(int);
    void List(char);
};
void LabelRows::List(char redraw)
{
    RowCanvas *a;
    RowItem *b;
    int c, d;
    Rect e;
    RowPoint f;
    RowColor g;
    RowPoint h, i;
    RowCanvas *j;
    d = 0;
    Reset(redraw);
    count = 0;
    c = 144;
    while (d != 82)
    {
        Field();
        if (rowFlags[d] == 1 && rowData[d])
        {
            indices[count] = d;
            b = Get(count + 2201);
            b->Show();
            SetRowFont(back);
            j = back;
            i.y = j->y;
            i.x = j->x;
            h.x = i.x;
            h.y = i.y;
            Field();
            j->x = 82;
            j->y = c + 1;
            f = h;
            Field();
            back->Color(&g, 0, 0, 255);
            back->Text(rowStrings->Read(d + 12000), 0);
            count++;
            d++;
            c += 24;
        }
        else
            d++;
    }
    if (redraw)
    {
        e.Set(73, 139, 598, 426);
        a = rowHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        a->Copy(x + 73, y + 139, back, e);
        rowHost->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48f026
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
struct Coord
{
    int x, y;
};
struct Slot
{
    int id, x, y, kind, life, h, w;
    char gap[24];
    Rect box;
    char more[29];
    int state, age, pad[2];
};
extern "C" void *memset(void *, int, unsigned);
struct SlotPool
{
    char pad[489];
    int count;
    char gap[330];
    Slot slots[10];
    void Hide(Slot *);
    void Remove(Slot *);
    void Erase(Rect);
    void Load(Slot *, int);
    Slot *Get(int, int);
};
Slot *SlotPool::Get(int id, int param)
{
    Slot *a, *b;
    int c, d;
    Rect e;
    Coord f, g;
    int h, i, j, k;
    Coord l;
    d = 0;
    a = 0;
    b = slots;
    for (c = 0; c < 10; c++)
    {
        if (!b->state)
            break;
        if (b->kind == 3 && b->age > d)
        {
            a = b;
            d = b->age;
        }
        b++;
    }
    if (c == 10)
    {
        if (!a)
            return 0;
        b = a;
        Hide(b);
        Remove(b);
        g.y = b->y;
        g.x = b->x;
        f.x = g.x;
        f.y = g.y;
        Field();
        l = f;
        h = b->box.b + l.y;
        i = b->box.r + l.x;
        j = b->box.t + l.y;
        k = b->box.l + l.x;
        e.Set(k, j, i, h);
        Field();
        Erase(e);
    }
    memset(b, 0, 113);
    b->state = 5;
    b->id = id;
    Load(b, param);
    if (!id)
    {
        b->w = 50;
        b->h = 50;
        b->life = 400;
    }
    else
    {
        b->w = 4;
        b->h = 4;
        b->life = 10000;
        b->x = 600;
        count++;
    }
    return b;
}
#endif

#if RETAIL_ROUTINE == 0x50a09f
struct TrackKey
{
    float time;
    int pad[7];
};
struct TrackData
{
    char pad[144];
    int frame, more[5], count;
    TrackKey *keys;
};
extern "C"
{
    __declspec(dllimport) unsigned __stdcall TrackNow();
    extern float trackMillis;
}
struct TrackClock
{
    int frame;
    TrackData *data;
    int pad;
    unsigned start, period;
    int running, loop, chain, next, last, end;
    void Play(int);
    void Update();
};
void TrackClock::Update()
{
    float a;
    int b;
    unsigned c, d;
    union {
        float t;
        volatile float v;
        struct
        {
            volatile float t;
        } s;
    } e;
    b = data->count;
    if (!running)
        return;
    d = TrackNow();
    c = d - start;
    e.s.t = c / trackMillis;
    a = data->keys->time;
    if (e.s.t < a)
        frame = 0;
    else if (b * a < e.t)
        frame = end;
    else
    {
        frame = (int)(e.t / a);
        while (data->keys[frame].time < e.t && frame > 0)
            frame--;
    }
    if (loop)
    {
        if (last < frame)
        {
            frame = 0;
            start = d - c % period;
            last = data->count - 1;
        }
        data->frame = frame;
        return;
    }
    if (last <= frame)
    {
        if (chain)
        {
            running = 0;
            frame = 0;
            start = d - c % period;
            data->frame = frame;
            Play(next);
        }
        else
        {
            frame = last;
            running = 0;
            if (data->count - 1 <= frame)
                frame = 0;
            data->frame = frame;
        }
    }
    data->frame = frame;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fefd8
struct TexHeader
{
    int count, base, indices[3];
};
struct TexFrame
{
    int width, height, pad[5], offset, other;
};
extern "C"
{
    extern char texPitchFmt[];
    int sprintf(char *, char *, ...);
    __declspec(dllimport) void __stdcall OutputDebugStringA(char *);
    __declspec(dllimport) int __stdcall _llseek(int, int, int);
    __declspec(dllimport) unsigned __stdcall _lread(int, void *, unsigned);
    void UnpackTexture(int, int, char *, char *, char *, int, int, int, int);
}
struct TextureBank
{
    int file, pad, *sizes, gap[5];
    char *gamma;
    int more[13], count, tail[10];
    TexFrame *frames;
    int unused;
    TexHeader *entries;
    int Load(int, int, char *, char *, int);
};
int TextureBank::Load(int id, int frame, char *palette, char *output, int pitch)
{
    char a[0x2040];
    TexFrame *b;
    char c[0x11800];
    char *d;
    int e;
    TexHeader *f;
    int g;
    char h[80];
    if (id < 0 || count < id || !output || !file)
        return 0;
    f = entries + id;
    if (f->count <= frame)
        return 0;
    g = f->indices[frame];
    b = frames + (g - 0);
    if (b->width != pitch)
    {
        sprintf(h, texPitchFmt, id, pitch, b->width);
        OutputDebugStringA(h);
    }
    if (_llseek(file, b->offset, 0) == -1)
        return 0;
    if (!_lread(file, palette, 1024))
        return 0;
    d = palette;
    for (e = 0; e < 256; e++)
    {
        d[0] = gamma[d[0]];
        d[1] = gamma[d[1]];
        d[2] = gamma[d[2]];
        d += 4;
    }
    UnpackTexture(file, ((int *)((char *)sizes - 0))[g], output, a, c, 0, 0, 0, 0);
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x4ff74e
struct TexHeader
{
    int count, base, indices[3];
};
struct TexFrame
{
    int width, height, pad[5], offset, other;
};
extern "C"
{
    extern char texExt[];
    extern float texScale;
    void _splitpath(char *, char *, char *, char *, char *);
    void _makepath(char *, char *, char *, char *, char *);
    __declspec(dllimport) int __stdcall OpenFile(char *, char *, int);
    void *TexAlloc(int);
}
struct TextureFile
{
    int file, gap[6];
    void *buffer;
    int pad[2], mode, flag, more[10], count, tail[10];
    TexFrame *frames;
    int unused;
    TexHeader *entries;
    void Full(int);
    void Partial(int);
    void Open(char *, int, int, int);
};
void TextureFile::Open(char *path, int n, int flags, int full)
{
    char a[256], b[256], c[256], d[4], e[260];
    int f;
    TexFrame *g;
    int h, i;
    char j[136];
    mode = flags & 6;
    if (flags & 1)
        flag = 1;
    else
        flag = 0;
    _splitpath(path, d, b, c, a);
    _makepath(e, d, b, c, texExt);
    file = OpenFile(e, j, 0);
    if (file == -1)
        return;
    if (n)
    {
        n = (int)(n * texScale);
        if (full)
            Full(n >> (mode != 0));
        else
            Partial(n >> (mode != 0));
        if (mode)
        {
            f = 0;
            for (i = 0; count > i; i++)
            {
                g = frames + entries[i].base;
                h = g->height * g->width;
                if (f + 0 < h)
                    f = h;
            }
            buffer = TexAlloc(f);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49dcd0
inline void Field()
{
    return;
}
extern "C"
{
    extern int srcMono, dstMono;
}
struct PixSurface
{
    int pad[2], w, h, depth, gap[12], pixels;
    char more[22];
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char tail[52];
    int pal;
    PixSurface *src;
    int extra[8], mx, my, remain[11], colors, bits;
    int Depth()
    {
        return depth;
    }
    int W()
    {
        return w;
    }
    int H()
    {
        return h;
    }
    int Palette()
    {
        return pal;
    }
    int Pixels()
    {
        return pixels;
    }
    void Mode(int, int);
    void Bind(PixSurface *);
};
void PixSurface::Bind(PixSurface *p)
{
    int a;
    a = 0;
    if (p)
    {
        if (p->Depth() == 8 || p->Depth() == 16 && p->Palette())
        {
            Field();
            colors = p->pal;
        }
        Field();
        bits = p->pixels;
        if (p->Depth() == 1)
        {
            Field();
            srcMono = p->pixels;
        }
        if (depth == 1)
        {
            Field();
            dstMono = pixels;
        }
        if (!((p->W() - 1) & p->W()))
            mx = p->W() - 1;
        else
            mx = -1;
        if (!((p->H() - 1) & p->H()))
            my = p->H() - 1;
        else
            mx = -1;
        switch (p->Depth())
        {
        case 1:
            a = 1;
            break;
        case 8:
            a = 2;
            break;
        case 15:
            a = 3;
            break;
        case 16:
            if (p->Palette())
                a = 5;
            else
                a = 4;
            break;
        case 24:
            a = 6;
            break;
        case 32:
            a = 7;
            break;
        default:
            break;
        }
    }
    flags = a;
    Mode(pen, -1);
    src = p;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x471cf6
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
    char tail[0x74];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Clip(Rect);
    void Draw(int, int, Canvas *, Rect);
};

struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct Point
{
    int x, y;
};
extern "C" int barOffsets[];
struct ListXY
{
    int x, y;
};
struct ListStatus
{
    int Test(int);
};
extern "C"
{
    extern ListStatus *listStatus;
    extern ListXY listXY[];
    extern char listMark[], listKnown[];
    char *strcpy(char *, const char *);
}
struct PageList
{
    char pad[132];
    Canvas *back;
    char gap[96];
    Canvas *screen;
    char more[72];
    int count, pages, page, pad2;
    char *names[128];
    int ids[128];
    void Prepare();
    void Paint(Canvas *);
    void Print(Canvas *, int, int, char *);
    void Draw(int);
};
void PageList::Draw(int refresh)
{
    char a[64];
    int b, c, d, e;
    Shade f, g;
    int h;
    Canvas *i;
    e = -1;
    if (refresh)
        Prepare();
    i = screen;
    h = i->blend;
    i->blend = 0;
    i->Mode(i->pen, -1);
    Field();
    screen->Blit(0, 0, back);
    Paint(screen);
    if (pages > page)
    {
        b = page * 12;
        a[0] = 32;
        a[1] = 32;
        a[2] = 32;
        for (c = 0; c < 12; c++)
        {
            if (count <= b)
                break;
            d = ids[b];
            if (d != -1)
            {
                a[0] = 32;
                strcpy(a + 3, names[b]);
                screen->Color(&f, 40, 40, 40);
                Print(screen, listXY[c].x, listXY[c].y, a);
                if (e != d)
                {
                    Print(screen, listXY[c].x, listXY[c].y, listMark);
                    if (listStatus->Test(d))
                    {
                        screen->Color(&g, 128, 0, 0);
                        Print(screen, listXY[c].x, listXY[c].y, listKnown);
                    }
                }
            }
            e = d;
            b++;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x478766
inline void Field()
{
    return;
}
struct HoverHost
{
    void Cursor(int);
};
struct HoverData
{
    int pad[41], id;
};
struct HoverTarget
{
    int Hit(int, int);
};
extern "C"
{
    extern HoverHost *hoverHost;
    extern HoverData *hoverData;
    extern int hoverLock;
}
struct HoverBox
{
    char pad[44];
    int flags;
    char gap[92];
    int state, mode, unused, inside, extra, l, t, r, b;
    char tail[108];
    HoverTarget *target;
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
    void Enter();
    void Exit(int);
    int Move(int, int);
};
int HoverBox::Move(int x, int y)
{
    int a;
    HoverData *b;
    a = 0;
    if (Visible())
    {
        Field();
        Field();
        if (!hoverLock)
        {
            Field();
            switch (mode)
            {
            case 5:
            case 6:
                a = target->Hit(x, y);
                break;
            case 2:
                a = Hit(x, y);
                if (a && !(state & 128))
                    Enter();
                break;
            case 3:
                a = Hit(x, y);
                if (!a)
                    Exit(1);
                break;
            default:
                a = Hit(x, y);
                break;
            }
            if (a && !inside)
            {
                hoverHost->Cursor(5);
                b = hoverData;
                b->id = 0xabcd;
                Field();
            }
            inside = a;
        }
    }
    return a;
}
#endif
