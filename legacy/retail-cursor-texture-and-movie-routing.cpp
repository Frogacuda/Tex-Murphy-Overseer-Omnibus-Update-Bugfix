#pragma pack(1)
#if RETAIL_ROUTINE == 0x499a80
inline void Field()
{
    return;
}
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    char *strtok(char *, const char *);
    char *_strrev(char *);
    char *_strupr(char *);
    unsigned strlen(const char *);
    void *memset(void *, int, unsigned);
    __declspec(dllimport) int __stdcall GetCurrentDirectoryA(int, char *);
}
struct FileParts
{
    char drive, flag, name[13], path[311];
    int field, gap[2], valid, mode;
    char rest[5];
};
struct FileList
{
    FileParts *Current();
    void Add(FileParts *);
    FileParts *Top()
    {
        return Current();
    }
    FileParts *Parse(char *, int);
};
FileParts *FileList::Parse(char *name, int mode)
{
    char *a;
    FileParts *b;
    int c;
    char d, e;
    e = 0;
    d = 0;
    c = 0;
    b = new FileParts;
    memset(b, 0, 351);
    Add(b);
    Field();
    Top()->field = 0;
    Top()->mode = mode;
    Top()->flag = 0;
    Top()->valid = 1;
    _strupr(name);
    while (name[c++])
    {
        if (name[c] == 58)
            d = 1;
        else if (name[c] == 92)
            e = 1;
    }
    if (!e && !d)
    {
        GetCurrentDirectoryA(270, Top()->path);
        Top()->drive = Top()->path[0];
        _strrev(Top()->path);
        a = strtok(Top()->path, ":");
        _strrev(a);
        strcpy(Top()->path, a);
        strcat(Top()->path, "\\");
        strcpy(Top()->name, name);
    }
    else if (e == 1 && d == 1)
    {
        Top()->drive = *name;
        strcpy(Top()->name, name);
        _strrev(Top()->name);
        a = strtok(Top()->name, "\\");
        _strrev(Top()->name);
        strcpy(Top()->path, name);
        _strrev(Top()->path);
        c = 0;
        while (Top()->path[c] != 92)
            c++;
        _strrev(Top()->path);
        Top()->path[strlen(Top()->path) - c] = 0;
        _strrev(Top()->path);
        a = strtok(Top()->path, ":");
        _strrev(Top()->path);
    }
    else if (e == 1 && !d)
    {
        GetCurrentDirectoryA(270, Top()->path);
        Top()->drive = Top()->path[0];
        _strrev(Top()->path);
        a = strtok(Top()->path, ":");
        _strrev(a);
        strcpy(Top()->path, a);
        strcat(Top()->path, "\\");
        strcat(Top()->path, name);
        _strrev(Top()->path);
        c = 0;
        while (Top()->path[c] != 92)
        {
            Top()->name[c] = Top()->path[c];
            c++;
        }
        _strrev(Top()->path);
        Top()->path[strlen(Top()->path) - c] = 0;
        _strrev(Top()->name);
    }
    return b;
}
#endif

#if RETAIL_ROUTINE == 0x4fb7e8
struct MapDesc
{
    int size, flags, h, w, pitch, space[4];
    void *data;
    int gap[16], caps;
};
struct MapFormat
{
    MapDesc desc;
    int indexed, pad[3], alpha, reserved, bits;
};
struct MapSurface;
struct MapOps
{
    int pad;
    int(__stdcall *AddRef)(MapSurface *);
    int(__stdcall *Release)(MapSurface *);
    int rest[9];
    int(__stdcall *Next)(MapSurface *, int *, MapSurface **);
    int gap[12];
    int(__stdcall *Lock)(MapSurface *, int, MapDesc *, int, int);
    int more[5];
    int(__stdcall *Palette)(MapSurface *, void *);
    int(__stdcall *Unlock)(MapSurface *, int);
};
struct MapSurface
{
    MapOps *ops;
};
struct MapFactory
{
    int Create(MapDesc *, MapSurface **, int);
    int Chain(MapSurface **, MapDesc *, int);
};
extern "C"
{
    extern char mapMsg0[], mapMsg1[], mapMsg2[], mapMsg3[], mapMsg4[], mapMsg5[], mapMsg6[], mapMsg7[];
    void map8(void *, int, int, int, int);
    void map16(void *, int, int, int, int);
    void map24(void *, int, int, int, int);
    void *mapPalette(void *, int, int);
}
struct MapDevice
{
    int unused, error, pad[86];
    MapFactory *factory;
    void *device;
    int space[14], hardware, rest[8], count, extra;
    MapFormat formats[32];
    void Report(int, char *);
    int Allocate(MapSurface **, void **, int, int, int, int);
};
int MapDevice::Allocate(MapSurface **out, void **palette, int height, int width, int bits, int levels)
{
    MapSurface *a;
    int b;
    MapDesc c, d;
    MapSurface *e;
    void *f;
    MapSurface *g;
    MapFormat *h;
    int i, j, k;
    if (!out)
    {
        error = 0x80070057;
        Report(error, mapMsg0);
        return error;
    }
    if (!palette && (bits == 8 || bits == 4))
    {
        error = 0x80070057;
        Report(error, mapMsg1);
        return error;
    }
    h = 0;
    for (j = 0; count > j; j++)
    {
        if (formats[j].bits == bits)
        {
            if (formats[j].indexed != 1 && bits == 8)
                continue;
            h = &formats[j];
            break;
        }
    }
    if (!h)
    {
        error = 0x80004001;
        return error;
    }
    d = h->desc;
    d.flags |= 7;
    d.caps |= 0x1000;
    if (d.caps & 0x4000)
        d.caps -= 0x4000;
    if (hardware)
        d.caps |= 0x800;
    else
    {
        if (d.caps & 0x800)
            d.caps -= 0x800;
        d.caps |= 0x20004000;
    }
    d.h = height;
    d.w = width;
    if (!levels)
    {
        error = factory->Create(&d, &a, 0);
        if (error)
        {
            Report(error, mapMsg2);
            return error;
        }
    }
    else
    {
        error = factory->Chain(&a, &d, levels);
        if (error)
        {
            levels = 0;
            error = factory->Create(&d, &a, 0);
            if (error)
            {
                Report(error, mapMsg3);
                return error;
            }
        }
    }
    i = 0x401000;
    c.size = 108;
    b = 0;
    g = a;
    g->ops->AddRef(g);
    error = 0;
    while (!error)
    {
        b++;
        error = g->ops->Lock(g, 0, &c, 0, 0);
        if (error)
        {
            Report(error, mapMsg4);
            return error;
        }
        k = 0;
        if (h->alpha)
            k = 1;
        switch (bits)
        {
        case 8:
            map8(c.data, c.h, c.w, c.pitch, 1);
            g->ops->Unlock(g, 0);
            f = mapPalette(device, bits, b);
            if (!f)
            {
                error = 1;
                Report(error, mapMsg5);
                return error;
            }
            error = g->ops->Palette(g, f);
            if (error)
            {
                Report(error, mapMsg6);
                return error;
            }
            if (b == 1)
                *palette = f;
            break;
        case 15:
        case 16:
            map16(c.data, c.h, c.w, c.pitch, k);
            g->ops->Unlock(g, 0);
            break;
        case 24:
            map24(c.data, c.h, c.w, c.pitch, k);
            g->ops->Unlock(g, 0);
            break;
        default:
            g->ops->Unlock(g, 0);
        }
        error = g->ops->Next(g, &i, &e);
        g->ops->Release(g);
        g = e;
    }
    if (error && error != 0x887600ff)
    {
        Report(error, mapMsg7);
        return error;
    }
    *out = a;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4e46b4
inline void Field()
{
    return;
}
struct LabelRect
{
    int l, t, r, b;
    void Left(int v)
    {
        l = v;
        return;
    }
    void Top(int v)
    {
        t = v;
        return;
    }
    void Right(int v)
    {
        r = v;
        return;
    }
    void Bottom(int v)
    {
        b = v;
        return;
    }
};
struct LabelRGB
{
    char r, g, b;
};
struct LabelXY
{
    int x, y;
};
struct LabelFace
{
    char pad[9], height;
};
struct StaticLabelFace
{
    LabelFace *face;
    unsigned Width(char *);
};
struct LabelPort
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
    struct Ink
    {
        int v;
        Ink();
    };
    virtual void Color(int *, LabelRGB);
    int pad[18], x, y, other, mode;
    short unused;
    unsigned short lo : 3, blend : 1, kind : 4, high : 8;
    int gap[2];
    StaticLabelFace *font;
    void Fill(LabelRect);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    LabelXY Move(int u, int v)
    {
        LabelXY a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    void Mode(int, int);
    void Draw(int, int, void *);
    void Text(char *, int);
};
struct ScrollBarView;
struct LabelEvent
{
    ScrollBarView *view;
    LabelPort *port;
    LabelRect rect;
    int code, id, pad, flags, last;
};
struct LabelOps;
struct LabelOwner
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
    virtual void Dispatch(LabelEvent *);
};
struct LabelOps
{
    void *pad[32];
    void (LabelOwner::*Paint)(LabelEvent *);
};
struct LabelManager
{
    int pad[2];
    ScrollBarView *active;
    LabelPort *Begin(ScrollBarView *);
    void End();
};
extern "C"
{
    int boxMagnitude(int);
    extern LabelManager *labelManager;
    void *memset(void *, int, unsigned);
}
struct ScrollBarView
{
    int pad[2];
    void *image1, *image2, *image;
    LabelRect box;
    int id;
    char *text;
    int flags;
    LabelOwner *owner;
    char gap[28];
    LabelRGB color;
    char rest[49];
    void *icon;
    int ih, iw, unused, low, high, pos, skip, start, end, page;
    void Left(LabelPort *, int, int, int);
    void Right(LabelPort *, int, int, int);
    void Raised(LabelPort *, LabelRect);
    void Flat(LabelPort *, LabelRect);
    LabelOwner *Parent()
    {
        return owner;
    }
    int Ready();
    char *Wrap(char *, char *, int, LabelPort *);
    int Custom()
    {
        return flags & 512 ? 1 : 0;
    }
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
    void Paint();
};
void ScrollBarView::Paint()
{
    LabelRect a;
    int b;
    LabelPort *c;
    int d, e;
    LabelEvent f;
    int g;
    LabelOwner *h;
    LabelOps *i;
    struct
    {
        int left, bottom, top, right, end, start;
    } j;
    if (!Ready())
        return;
    a = box;
    Field();
    c = labelManager->Begin(this);
    Field();
    Field();
    Field();
    if ((boxMagnitude(box.b - box.t) + 1) * 3 < (boxMagnitude(a.r - a.l) + 1))
    {
        Field();
        Field();
        Field();
        d = (boxMagnitude(a.r - a.l) + 1) - (boxMagnitude(box.b - box.t) + 1) * 3 + 2;
        e = high - page - low;
        if (e <= 0)
            b = 0;
        else
        {
            Field();
            Field();
            Field();
            Field();
            Field();
            b = (pos - low) * d / (high - page - low) + (boxMagnitude(box.b - box.t) + 1) / 2 +
                boxMagnitude(box.b - box.t) + a.l + 1;
        }
        Field();
        Field();
        start = b - (boxMagnitude(box.b - box.t) + 1) / 2 - 1;
        Field();
        Field();
        end = start + boxMagnitude(box.b - box.t);
    }
    else
    {
        d = 0;
        start = -1;
        end = -1;
    }
    Field();
    if (labelManager->active == this && Visible())
        Raised(c, a);
    else
        Flat(c, a);
    Field();
    Field();
    Left(c, a.l + 1, a.t + 1, 1);
    Field();
    Field();
    Field();
    Field();
    Right(c, a.r - (boxMagnitude(box.b - box.t) + 1) + 2, a.t + 1, 1);
    Field();
    j.top = a.t + 1;
    a.t = j.top;
    Field();
    Field();
    j.bottom = a.b - 1;
    a.b = j.bottom;
    Field();
    Field();
    Field();
    Field();
    j.left = a.l + boxMagnitude(box.b - box.t);
    a.l = j.left;
    Field();
    Field();
    Field();
    Field();
    j.right = a.r - (boxMagnitude(box.b - box.t) + 1) + 1;
    a.r = j.right;
    Field();
    if (Custom())
    {
        f.rect.l = f.rect.t = f.rect.r = f.rect.b = 0;
        Field();
        Field();
        f.view = this;
        f.port = c;
        f.rect = a;
        f.code = 132;
        f.id = id;
        Field();
        f.pad = pos;
        f.flags = 0;
        f.last = 0;
        h = owner;
        Field();
        i = *(LabelOps **)h;
        (h->*i->Paint)(&f);
    }
    else
    {
        c->Color(&g, color);
        c->Solid();
        c->Fill(a);
        j.start = start;
        a.l = j.start;
        Field();
        j.end = end;
        a.r = j.end;
        Field();
        Raised(c, a);
        c->Blend();
        if (icon)
        {
            Field();
            Field();
            Field();
            Field();
            c->Draw(((boxMagnitude(a.r - a.l) + 1) >> 1) + a.l - (iw >> 1),
                    ((boxMagnitude(a.b - a.t) + 1) >> 1) + a.t - (ih >> 1), icon);
        }
    }
    labelManager->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4db4fc
inline void Field()
{
    return;
}
struct CursorColor
{
    int value;
};
struct CursorRect
{
    int l, t, r, b;
    CursorRect()
    {
    }
    CursorRect(CursorRect &src, int)
    {
        if (0)
        {
            if (src.l < src.r)
            {
                l = src.l;
                r = src.r;
            }
            else
            {
                l = src.r;
                r = src.l;
            }
            if (src.b < src.t)
            {
                t = src.b;
                b = src.t;
            }
            else
            {
                t = src.t;
                b = src.b;
            }
        }
        else
        {
            l = src.l;
            r = src.r;
            t = src.b;
            b = src.t;
        }
        return;
    }
    CursorRect Flip()
    {
        return CursorRect(*this, 1);
    }
};
struct CursorLayer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual CursorLayer *Create(int, int);
    virtual void v8();
    virtual void v9();
    virtual CursorColor RGB(int, int, int);
    int Width()
    {
        return w;
    }
    int Height()
    {
        return h;
    }
    int unused, w, h, depth, gap[3];
    CursorRect bounds;
    CursorRect Box()
    {
        return bounds;
    }
    void Stretch(CursorRect, CursorLayer *, CursorRect);
};
struct CursorPack
{
    int data[10], flags, other;
    CursorPack(char *, char *, int);
    CursorPack(char *, int);
    ~CursorPack();
    CursorLayer *Read(int, int);
};
struct CursorHost
{
    int pad[7];
    CursorLayer *screen;
    CursorLayer *Screen()
    {
        return screen;
    }
};
extern "C"
{
    extern CursorHost *cursorHost;
    extern char curPic[], curPicAlt[], curErr[], curAnim[], curAnimAlt[], curAnimErr[], curBad[];
    CursorLayer *curRead(char *, char *);
    char *strcpy(char *, const char *);
    __declspec(dllimport) int __stdcall LoadCursorA(int, int);
    __declspec(dllimport) int wsprintfA(char *, char *, ...);
    __declspec(dllimport) void __stdcall OutputDebugStringA(char *);
}
struct GameCursor
{
    int id, pad[2];
    CursorLayer *pic;
    int gap[5], state, more[2];
    char file[264];
    int extra;
    void Set(int);
    void Setup(CursorLayer *, int, int, int, int, int, int);
    GameCursor(int, char *);
};
GameCursor::GameCursor(int type, char *name)
{
    char a[64];
    CursorPack *b;
    CursorLayer *c;
    char d[64], e[64];
    state = 0;
    pic = 0;
    extra = 0;
    if (name)
        strcpy(file, name);
    else
        file[0] = 0;
    switch (type)
    {
    case 0:
        Set(LoadCursorA(0, 32512));
        break;
    case 1:
        Set(LoadCursorA(0, 32514));
        break;
    case 2:
        Set(LoadCursorA(0, 32645));
        break;
    case 3:
        Set(LoadCursorA(0, 32642));
        break;
    case 4:
        Set(LoadCursorA(0, 32644));
        break;
    case 5:
        if (file[0])
            pic = curRead(file, curPic);
        else
            pic = curRead(0, curPicAlt);
        if (pic)
            Setup(pic, 2, 0, 0, 1000000, 1, pic->RGB(255, 0, 255).value);
        else
        {
            wsprintfA(a, curErr);
            OutputDebugStringA(a);
            Set(LoadCursorA(0, 0x7f00));
        }
        break;
    case 6:
        if (file[0])
            b = new CursorPack(file, curAnim, 0);
        else
            b = new CursorPack(curAnimAlt, 0);
        if (!b)
        {
            wsprintfA(d, curAnimErr);
            OutputDebugStringA(d);
            Set(LoadCursorA(0, 0x7f02));
            return;
        }
        Field();
        Field();
        c = b->Read(1, cursorHost->screen->depth);
        if (c)
        {
            pic = cursorHost->Screen()->Create(c->Width(), c->Height());
            Field();
            if (b->flags & 1)
                pic->Stretch(pic->Box(), c, c->Box().Flip());
            else
                pic->Stretch(pic->Box(), c, c->Box());
            Setup(pic, 15, 10, 10, 1, 1, pic->RGB(252, 0, 252).value);
        }
        delete b;
        break;
    default:
        wsprintfA(e, curBad, id);
        OutputDebugStringA(e);
        return;
    }
}
#endif

#if RETAIL_ROUTINE == 0x46761d
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char r, g, b;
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
struct TableFont
{
    int Width(char *);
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
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void RGB(int *, int, int, int);
    virtual TableInk Color(TableRGB);
    int pad[7];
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
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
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
struct TableList
{
    int pad[20];
    TableColors colors;
    TableColors Colors()
    {
        return colors;
    }
    void Read(int, char *);
};
struct TableEvent
{
    TableList *list;
    TablePort *port;
    TableRect box;
    int pad[2], index, flags;
};
struct TableCell
{
    int pad;
    TableRect box;
    int gap[4], offset;
    int flags;
};
struct TableWindow
{
    int pad;
    TableCell cells[6];
    void Split(char *);
    void Select(char *);
    void Paint(TableEvent *);
};
void TableWindow::Paint(TableEvent *msg)
{
    TableRect a;
    TableCell *b;
    char *c, d[284];
    TableList *e;
    TableFont *f;
    int g, h, i;
    TableColors j;
    int k;
    TablePort *l;
    l = msg->port;
    e = msg->list;
    a.l = a.t = a.r = a.b = 0;
    Field();
    a = l->Bounds();
    j = e->Colors();
    e->Read(msg->index, d);
    Split(d);
    i = msg->box.t;
    Field();
    k = msg->box.b;
    Field();
    b = cells;
    for (h = 0; h < 6; h++)
    {
        b->box.t = i;
        Field();
        b->box.b = k;
        Field();
        b++;
    }
    l->Mode(0, -1);
    l->Solid();
    if (msg->flags & 1)
        l->Color(j.rest[10]);
    else
        l->Color(j.normal);
    l->Fill(msg->box);
    if (msg->flags & 1)
    {
        if (msg->flags & 16)
            l->Color(j.rest[6]);
        else
            l->Color(j.rest[11]);
    }
    else
        l->Color(j.rest[3]);
    l->Blend();
    Field();
    f = l->font;
    b = cells;
    c = d;
    for (h = 0; h < 6; h++)
    {
        if (!(b->flags & 0x4000))
        {
            Field();
            l->Move(b->box.l, i + 1);
        }
        else
        {
            Field();
            g = b->box.r - f->Width(b->offset + c);
            l->Move(g, i + 1);
        }
        l->Clip(b->box);
        l->Print(b->offset + c, 0);
        b++;
    }
    if (msg->flags & 1)
        Select(d);
    l->Clip(a);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x42dbf0
inline void Field()
{
    return;
}
struct StoryPlayer
{
    char data[688];
    StoryPlayer();
    ~StoryPlayer();
    void Run(int, int, int, int, int, int, char);
};
struct StorySettings
{
    char pad[281];
    int captions;
    char gap[95];
    int mode;
};
struct StoryHost
{
    void Play(int, int, int);
};
struct StoryMedia
{
    void Open(char *, int, int, int);
    void Play(int);
};
extern "C"
{
    extern StorySettings *storyPrefs;
    extern StoryHost *storyHost;
    extern StoryMedia *storyMedia;
    extern char storySeen, storyDirty, storyHelp, storyFlag, storyState[], codeSolved;
    extern short storyScore;
    void storyReset();
    void storyCue(int);
    char storyCheck(char, int);
    void storyFile(int, int, char *);
    __declspec(dllimport) int __stdcall _lopen(char *, int);
    __declspec(dllimport) int __stdcall _lread(int, void *, int);
    __declspec(dllimport) int __stdcall _lclose(int);
}
struct StoryScene
{
    char pad[793], flags, disc, media;
    int Ready(int);
    void Done();
    int Dispatch(int);
};
int StoryScene::Dispatch(int id)
{
    int a = 1, b, c, d, e = 0;
    char f, g, h, i;
    char j[128];
    int k;
    char l[8];
    if (Ready(id))
    {
        storyReset();
        Field();
        if (!storyPrefs->mode)
        {
            disc = 1;
            if (media)
                media = 1;
        }
        switch (id)
        {
        case 242:
            storyCue(139);
            storyHost->Play(7, 1, 0);
            break;
        case 247:
            storyCue(419);
            storyCue(696);
            storyHost->Play(5, 1, 0);
            break;
        case 146:
            storyCue(419);
            storyHost->Play(5, 0, 0);
            break;
        case 102:
            storyCue(323);
            storyHost->Play(4, 0, 0);
            break;
        case 109:
            storyCue(329);
            storyHost->Play(26, 1, 0);
            break;
        case 110:
            storyCue(326);
            storyHost->Play(26, 0, 0);
            break;
        case 125:
            storyCue(347);
            storyHost->Play(25, 0, 0);
            break;
        case 38:
            storyCue(48);
            storyHost->Play(2, 0, 0);
            break;
        case 111:
            storyCue(334);
            storyHost->Play(8, 0, 0);
            break;
        case 191:
            storyCue(554);
            storyHost->Play(1, 0, 0);
            break;
        case 68:
            storyCue(487);
            storyCue(609);
            storyHost->Play(7, 0, 0);
            break;
        default:
            if (id == 93)
            {
                Field();
                if (!storySeen)
                {
                    storySeen = 1;
                    Field();
                    storyScore = storyScore + 10;
                    storyDirty = 1;
                    Field();
                    Field();
                    if (storyHelp == 1)
                    {
                        storyScore = storyScore + 10;
                        storyDirty = 1;
                        Field();
                    }
                }
            }
            Field();
            if (storyCheck(disc, 1))
            {
                e = (media - 0) & disc;
                c = flags & 16;
                d = flags & 2;
                b = flags & 1 ? 0 : -1;
                if (id == 112)
                {
                    g = storyState[105];
                    Field();
                    f = storyState[114];
                    Field();
                    if ((g & 4) && (f & 4))
                        b = 1;
                }
                else if (id == 114)
                {
                    i = storyState[105];
                    Field();
                    h = storyState[112];
                    Field();
                    if ((i & 4) && (h & 4))
                        b = 1;
                }
                else if (id == 49)
                {
                    Field();
                    if (storyFlag & 3)
                        b = -1;
                }
                if (e)
                {
                    storyFile(id, disc, j);
                    k = _lopen(j, 2);
                    if (k)
                    {
                        _lread(k, l, 8);
                        _lclose(k);
                    }
                    if (l[4] == 18 && l[5] == 175)
                    {
                        StoryPlayer m;
                        m.Run(id, c, 1, b, d, 1, disc);
                    }
                    else
                    {
                        Field();
                        storyMedia->Open(j, storyPrefs->captions, 0, 0);
                        storyMedia->Play(0);
                        if (id == 132 || id == 156)
                        {
                            StoryPlayer n;
                            n.Run(id, 0, 1, 0, d, 0, disc);
                        }
                    }
                }
                else
                {
                    StoryPlayer o;
                    o.Run(id, c, 0, b, d, 1, disc);
                }
                Field();
                Done();
            }
            a = 0;
            break;
        }
        if (a)
        {
            char saved = storyState[id];
            Field();
            storyState[id] = saved | 4;
            storyDirty = 1;
            Field();
            Field();
            if (codeSolved & 1)
                Done();
        }
    }
    return 0;
}
#endif
