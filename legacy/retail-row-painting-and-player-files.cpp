#pragma pack(1)
#if RETAIL_ROUTINE == 0x4fd135
struct Description
{
    int size, flags, height, width, pitch;
    int pad[4];
    void *pixels;
    char more[68];
};
struct Surface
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
    virtual int __stdcall Lock(int, Description *, int, int);
};
struct SurfaceRecord
{
    int id;
    Surface *surface;
    int pad[3];
    void *ptr;
    int pitch;
    unsigned count;
};
extern "C" char surfaceError[];
struct SurfaceList
{
    int pad, status;
    char gap[0xc70 - 8];
    SurfaceRecord list[256];
    int count;
    void Error(int, char *);
    void *Lock(int, int *);
};
void *SurfaceList::Lock(int id, int *pitch)
{
    int a;
    void *b;
    int c;
    Description d;
    a = -1;
    for (c = 0; count > c; c++)
    {
        if (list[c].id == id)
        {
            a = c;
            break;
        }
    }
    if (a == -1)
    {
        status = 0x80070057;
        Error(status, surfaceError);
        return 0;
    }
    list[c].ptr = 0;
    if (!list[c].ptr)
    {
        d.size = 108;
        status = list[c].surface->Lock(0, &d, 1, 0);
        if (status)
            return 0;
        if (pitch)
        {
            list[c].pitch = d.pitch;
            *pitch = d.pitch;
        }
        b = d.pixels;
        list[c].ptr = b;
        list[c].count = 0;
    }
    else
    {
        b = list[c].ptr;
        *pitch = list[c].pitch;
        list[c].count++;
        if (list[c].count > 5)
            list[c].ptr = 0;
    }
    return b;
}
#endif

#if RETAIL_ROUTINE == 0x47f20f
extern "C"
{
    char *strcpy(char *, const char *);
    __declspec(dllimport) int __stdcall lstrlenA(char *);
}
extern "C" int TrimName(char *s)
{
    int a, b;
    char *c;
    a = 0;
    while (s[a] == 32)
        a++;
    strcpy(s, s + a);
    if (!*s)
        return 0;
    b = lstrlenA(s);
    b--;
    a = b;
    while (s[a] == 32)
        a--;
    if (b != a)
    {
        a++;
        s[a] = 0;
    }
    if (!*s)
        return 0;
    c = s;
    while (*c)
    {
        if ((*c >= 48 && *c <= 57) || (*c >= 65 && *c <= 90) || (*c >= 97 && *c <= 122) || *c == 95 || *c == 45 ||
            *c == 32 || *c == 46 || *c == 126)
            c++;
        else
            return 0;
    }
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x46f5c0
struct Rect
{
    int l, t, r, b;
};
struct RootWindow
{
    char pad[20];
    Rect box;
};
struct RGB
{
    char r, g, b;
};
struct TextFace
{
    char pad[19];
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
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    int unused2;
    TextFace *face;
    char tail[0x6c];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(int, int, char *);
};
inline void Field()
{
    return;
}
struct WinMan
{
    int pad;
    RootWindow *root;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
extern "C"
{
    int boxMagnitude(int);
    void FlashWait(int, int);
}
struct Notice
{
    char pad[24];
    int y;
    char more[0x540 - 28];
    TextFace *face;
    void Blink(int, RGB);
};
void Notice::Blink(int id, RGB rgb)
{
    char a[40];
    Canvas *b;
    int c, d, e;
    Rect f;
    Shade g, h;
    TextFace *i;
    RootWindow *j;
    Field();
    j = graphicsWinMan->root;
    f = j->box;
    Field();
    labelNames->Get(id, a, 40);
    b = graphicsWinMan->BeginPaint(0);
    i = face;
    b->face = i;
    Field();
    Field();
    c = (boxMagnitude(f.r - f.l) + 1 - face->Width(a)) / 2;
    Field();
    Field();
    d = y + 447;
    for (e = 0; e < 10; e++)
    {
        if (e)
            FlashWait(500, 0);
        if (e & 1)
            b->Color(&g, 0, 0, 0);
        else
            b->Set(&h, rgb);
        b->Text(c, d, a);
    }
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48b2d5
extern "C"
{
    char *strcpy(char *dst, const char *src);
    char *strcat(char *dst, const char *src);
    int _chdir(char *directory);
    int _findfirst(char *mask, void *info);
    int _findnext(int handle, void *info);
    int _findclose(int);
    __declspec(dllimport) int __stdcall DeleteFileA(char *);
    extern char playersDir[], saveDir[], playerDirectoryParent[], saveParent[];
}
struct SearchEntry
{
    int attributes, created, accessed, modified, length;
    char name[260];
};
enum PlayerSearch
{
    NoFiles = -1,
    FoundFile = 0,
    NameCapacity = 36
};
struct PlayerStore
{
    void Remove(char *);
};
void PlayerStore::Remove(char *name)
{
    char a[NameCapacity];
    int b, c;
    SearchEntry d;
    if (!_chdir(playersDir))
    {
        strcpy(a, name);
        strcat(a, ".plr");
        DeleteFileA(a);
        _chdir(playerDirectoryParent);
    }
    if (!_chdir(saveDir))
    {
        strcpy(a, name);
        strcat(a, ".*");
        c = _findfirst(a, &d);
        if (c == NoFiles)
            b = NoFiles;
        else
            b = FoundFile;
        while (!b)
        {
            DeleteFileA(d.name);
            b = _findnext(c, &d);
        }
        if (c != -1)
            _findclose(c);
        _chdir(saveParent);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x407da2
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    unsigned strlen(const char *);
    int FindLogo(char *, void *);
}
struct LogoMovie
{
    char pad[20];
    int state;
    void Play(char *, int, int, int);
    void End(int);
};
extern "C" LogoMovie *logoMovie;
struct LogoPath
{
    char path[80];
    int Get(int);
};
struct FindInfo
{
    int pad[5];
    char name[260];
};
inline void Field()
{
    return;
}
extern "C" void PlayLogo()
{
    char a[128];
    FindInfo b;
    LogoPath c;
    char *d;
    int e;
    LogoMovie *f;
    c.path[0] = 0;
    Field();
    f = logoMovie;
    f->state = 0;
    Field();
    if (c.Get(0))
    {
        strcpy(a, c.path);
        Field();
        strcat(a, "AcceLogo.*");
        if (FindLogo(a, &b) != -1)
        {
            d = b.name;
            while (*d != 46)
            {
                if (!*d)
                    return;
                d++;
            }
            e = strlen(a);
            a[e - 2] = 0;
            strcat(a, d);
            logoMovie->Play(a, 0, 0, 0);
            logoMovie->End(0);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4233b7
struct RGB
{
    char r, g, b;
};
struct TextFace
{
    char pad[19];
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
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    int unused2;
    TextFace *face;
    char tail[0x6c];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Text(int, int, char *);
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
struct OwnerItem
{
    char pad[20];
    int x, y;
};
struct OwnerInfo
{
    OwnerItem *item;
    char pad[24];
    int id;
};
struct OwnerPanel
{
    char pad[406];
    TextFace *face;
    char gap[0x51c - 410];
    int label;
    RGB tint;
    int unused, title;
    RGB other;
    void Redraw();
    void Draw(OwnerItem *, int, TextFace *, RGB *, int);
    void Paint(OwnerInfo *);
};
void OwnerPanel::Paint(OwnerInfo *p)
{
    char *a;
    int b;
    Canvas *c;
    OwnerItem *d;
    char e[28];
    Canvas *f;
    int g;
    Shade h, i;
    int j;
    TextFace *k;
    int l, m;
    Field();
    c = graphicsWinMan->screen;
    d = p->item;
    g = c->ink;
    Field();
    b = g;
    j = c->Color(&h, 0, 0, 0)->value;
    c->ink = j;
    Field();
    m = c->blend;
    c->blend = 1;
    c->Mode(c->pen, -1);
    Field();
    switch (p->id)
    {
    case 2044:
        Redraw();
        break;
    case 2049:
        if (label)
        {
            f = graphicsWinMan->BeginPaint(0);
            a = labelNames->Get(label, e, 25);
            k = face;
            f->face = k;
            Field();
            f->Set(&i, tint);
            Field();
            Field();
            Field();
            Field();
            f->Text(d->x, d->y, a);
            graphicsWinMan->EndPaint();
        }
        break;
    case 2092:
        if (title)
            Draw(d, title, face, &other, 1);
        break;
    }
    l = b;
    c->ink = l;
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x42690e
struct FlagsState
{
    void Set(int, int);
};
struct FlagReader
{
    int Open(char *, int);
    void Close(int);
};
extern "C"
{
    extern FlagReader *flagReader;
    extern char flagFirst, flagSecond, flagThird, flagFile[];
}
inline int Second()
{
    return flagSecond;
}
inline int Third()
{
    return flagThird & 2;
}
inline void Field()
{
    return;
}
struct Slot
{
    char pad[10];
    char flags;
};
struct Link
{
    char prefix[2];
    char id, pad[2], group, rest[3];
};
struct Catalog
{
    short count, start, pad[3], entries[1];
};
extern "C"
{
    extern char flagState[], indexMap[], *groupMap[];
    extern Link linkMap[];
}
struct FlagPanel
{
    char pad[41];
    Slot slots[15];
    int gap, choice, limit;
    void Read(int);
    void Update();
    void Load();
};
void FlagPanel::Load()
{
    struct
    {
        int start;
        char *list;
        int id, i;
        Catalog *cat;
        int n;
        short *entry;
        int file;
    } f;
    Field();
    if (flagFirst && Second() && !Third())
        ((FlagsState *)flagState)->Set(59, 1);
    f.file = flagReader->Open(flagFile, 0);
    Update();
    Field();
    f.cat = (Catalog *)(flagState + 0x10fb);
    f.n = f.cat->count;
    f.start = f.cat->start;
    if ((f.start + 0) < f.n)
    {
        f.n -= f.start - 0;
        f.entry = &((short *)((char *)f.cat + 10))[f.start];
        if (limit < f.n)
            f.n = limit;
        for (f.i = 0; f.i + 0 < f.n; f.i++)
        {
            if (*f.entry != -1)
            {
                f.id = indexMap[*f.entry];
                if (f.id != -1)
                {
                    Read(linkMap[f.id].id);
                }
            }
            f.entry++;
        }
    }
    if (choice >= 0)
    {
        f.list = groupMap[linkMap[choice].group];
        for (f.i = 0; f.i < 6; f.i++)
        {
            f.id = *f.list++;
            if (f.id != 255)
            {
                Read(linkMap[f.id].id);
            }
            else
                break;
        }
    }
    flagReader->Close(f.file);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40a540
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
extern "C" int boxMagnitude(int);
struct RowPanel
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    Canvas *front, *back;
    char more[4666];
    Canvas *image;
    Rect box;
    char frames[12];
    void LeftRow(int, int);
};
void RowPanel::LeftRow(int id, int update)
{
    Point a, b;
    Canvas *c;
    Rect d, e, f;
    int g;
    Rect h;
    Point i;
    Rect j;
    Point k;
    Rect l;
    Point m;
    a.x = 390;
    a.y = id * 20 + 270;
    Field();
    Field();
    g = (boxMagnitude(box.b - box.t) + 1) * frames[id];
    b.x = 0;
    b.y = g;
    Field();
    i = b;
    h.b = box.b + i.y;
    h.r = box.r + i.x;
    h.t = box.t + i.y;
    h.l = box.l + i.x;
    d.Set(h.l, h.t, h.r, h.b);
    Field();
    front->Draw(a.x, a.y, image, d);
    k = b;
    j.b = box.b + k.y;
    j.r = box.r + k.x;
    j.t = box.t + k.y;
    j.l = box.l + k.x;
    e.Set(j.l, j.t, j.r, j.b);
    Field();
    back->Draw(a.x, a.y, image, e);
    if (update)
    {
        c = graphicsWinMan->BeginPaint(0);
        Field();
        Field();
        Field();
        Field();
        m = a;
        l.b = box.b + m.y;
        l.r = box.r + m.x;
        l.t = box.t + m.y;
        l.l = box.l + m.x;
        f.Set(l.l, l.t, l.r, l.b);
        Field();
        c->Draw(x - 0 - 0 - 0 + a.x, y - 0 - 0 - 0 + a.y, front, f);
        graphicsWinMan->EndPaint();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40a947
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
    void Bounds(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl < vr + 0)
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
extern "C" int boxMagnitude(int);
struct RowPanel
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    Canvas *front, *back;
    char more[4694];
    Canvas *image;
    Rect box;
    char frames[12];
    void RightRow(int, int);
};
void RowPanel::RightRow(int id, int update)
{
    Point a, b;
    Canvas *c;
    Rect d, e, f;
    int g;
    Rect h;
    Point i;
    Rect j;
    Point k;
    Rect l;
    Point m;
    a.x = 568;
    a.y = id * 20 + 270;
    Field();
    Field();
    g = (boxMagnitude(box.b - box.t) + 1) * frames[id];
    b.x = 0;
    b.y = g;
    Field();
    i = b;
    h.b = box.b + i.y;
    h.r = box.r + i.x;
    h.t = box.t + i.y;
    h.l = box.l + i.x;
    d.Set(h.l, h.t, h.r, h.b);
    Field();
    front->Draw(a.x, a.y, image, d);
    k = b;
    j.b = box.b + k.y;
    j.r = box.r + k.x;
    j.t = box.t + k.y;
    j.l = box.l + k.x;
    e.Set(j.l, j.t, j.r, j.b);
    Field();
    back->Draw(a.x, a.y, image, e);
    if (update)
    {
        c = graphicsWinMan->BeginPaint(0);
        Field();
        Field();
        Field();
        Field();
        m = a;
        l.b = box.b + m.y;
        l.r = box.r + m.x;
        l.t = box.t + m.y;
        l.l = box.l + m.x;
        f.Bounds(l.l, l.t, l.r, l.b);
        Field();
        c->Draw(x + a.x, y - 0 + a.y, front, f);
        graphicsWinMan->EndPaint();
    }
    return;
}
#endif
