#pragma pack(1)
#if RETAIL_ROUTINE == 0x4987bb
struct PackFind
{
    int attrs;
    char gap[16], stamp[8], more[292];
};
struct PackHead
{
    char pad[10];
    short count;
    char gap[30], tag[13];
};
struct PackFile
{
    char path[286], date[20], time[20];
    char *table;
    int attrs, count, unused, handle, length;
    char alt;
};
extern "C"
{
    extern char packDate[], packTime[], packAlt[], packName[], packMagic[], packTag[];
    int sprintf(char *, const char *, ...);
    char *strcpy(char *, const char *);
    int strcmp(const char *, const char *);
    __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
    __declspec(dllimport) int __stdcall _lcreat(char *, int);
    __declspec(dllimport) int __stdcall _lopen(char *, int);
    __declspec(dllimport) int __stdcall FindFirstFileA(char *, void *);
    __declspec(dllimport) int __stdcall FindClose(int);
    __declspec(dllimport) int __stdcall FileTimeToDosDateTime(void *, void *, void *);
}
struct PackDisk
{
    char pad[34], lock[24];
    PackFile *Find(char *);
    PackFile *Add(char *, int);
    void Remove(char *);
    int Size(PackFile *);
    void Read(PackFile *, void *, int);
    void Seek(PackFile *, int, int);
    PackFile *Open(char *, int);
};
PackFile *PackDisk::Open(char *path, int mode)
{
    char a[8];
    int b;
    PackFind c;
    int d, e;
    PackHead f;
    int g;
    PackFile *h;
    char i[20];
    e = 0;
    EnterCriticalSection(lock);
    h = Find(path);
    LeaveCriticalSection(lock);
    if (!h)
    {
        EnterCriticalSection(lock);
        h = Add(path, d);
        LeaveCriticalSection(lock);
        if (mode & 32)
            d = _lcreat(path, 0);
        else
            d = _lopen(path, mode);
        if (d == -1)
        {
            EnterCriticalSection(lock);
            Remove(path);
            LeaveCriticalSection(lock);
            return 0;
        }
        h->handle = d;
        h->length = Size(h);
        h->attrs = 0;
        h->alt = 0;
        FindClose(FindFirstFileA(path, &c));
        h->attrs = c.attrs;
        FileTimeToDosDateTime(c.stamp, &b, &g);
        sprintf(i, packDate, (b & 480) >> 5, b & 31, ((b & 65024) >> 9) + 1980);
        strcpy(h->date, i);
        sprintf(i, packTime, (g & 63488) >> 11, (g & 2016) >> 5, (g & 31) * 2);
        strcpy(h->time, i);
        Read(h, a, 4);
        a[4] = 0;
        Seek(h, 0, 0);
        if (!strcmp(a, packAlt))
        {
            strcpy(a, packName);
            h->alt = 1;
        }
        if (!strcmp(a, packMagic))
        {
            Read(h, &f, 55);
            if (!strcmp(f.tag, packTag))
            {
                if (h->alt)
                    Seek(h, 122, 0);
                h->table = new char[f.count * 17];
                Read(h, h->table, f.count * 17);
                Seek(h, 0, 0);
                h->count = f.count;
            }
        }
        else
            h->table = 0;
    }
    return h;
}
#endif

#if RETAIL_ROUTINE == 0x46ec28
inline void Field()
{
    return;
}
struct PathMouse
{
    void Warp(int, int);
};
struct PathUI
{
    int pad[53];
    PathMouse *mouse;
};
extern "C"
{
    extern PathUI *pathUI;
    int abs(int);
}
struct PathAnchor
{
    int pad[6], x, y;
};
struct PathWindow
{
    char pad[20];
    int x, y;
    char gap[0x544 - 28];
    PathAnchor *anchor;
    char more[0x120f - 0x548];
    int px, py, dx, dy;
    char moved;
    void Move(int, int);
    int Free(int, int);
    void Drag(int, int);
};
void PathWindow::Drag(int u, int v)
{
    int a, b, c, d, e, f, g, h, i, j, k, l, m, n;
    struct
    {
        int dy, y, dx;
    } o;
    if (!anchor)
    {
        Move(u, v);
        return;
    }
    Field();
    Field();
    u -= x - 0;
    Field();
    Field();
    v -= y - 0;
    if (abs(anchor->x - u) >= 9 || abs(anchor->y - v) >= 9)
        moved = 1;
    o.dx = u - px;
    o.dy = v - py;
    if (!((o.dy - 0 - 0) | o.dx))
        return;
    if (o.dy < 0)
        i = -1;
    else
        i = 1;
    j = py < v ? py : v;
    m = py > v ? py : v;
    if (o.dx < 0)
        g = -1;
    else
        g = 1;
    h = px < u ? px : u;
    k = px > u ? px : u;
    if (abs(o.dy) <= abs(o.dx))
    {
        a = abs(o.dx);
        b = 0;
    }
    else
    {
        a = abs(o.dy);
        b = 1;
    }
    o.dx = (o.dx << 8) / a;
    o.dy = (o.dy << 8) / a;
    n = px << 8;
    o.y = py << 8;
    for (d = 0; d - 0 < a; d++)
    {
        n += o.dx;
        o.y += o.dy;
        c = (n + 128) / 256;
        f = (o.y + 128) / 256;
        if (abs(c - px) > 1)
            c = px + g;
        if (abs(f - py) > 1)
            f = py + i;
        if (!Free(dx + c, dy + f))
        {
            if (b)
            {
                if (px == c)
                {
                    e = c - g;
                    c += g;
                }
                else
                {
                    if (px > c)
                        e = px + 1;
                    else
                        e = px - 1;
                    c = px;
                }
                l = f;
            }
            else
            {
                if (py == f)
                {
                    l = f - i;
                    f += i;
                }
                else
                {
                    if (py > f)
                        l = py + 1;
                    else
                        l = py - 1;
                    f = py;
                }
                e = c;
            }
            if (!Free(dx + c, dy + f))
            {
                if (!Free(dx + e, dy + l))
                    break;
                c = e;
                f = l;
            }
        }
        px = c;
        py = f;
        Field();
        Field();
        Field();
        Field();
        Move(x + c, y + f);
    }
    if (px != c || py != f)
    {
        Field();
        Field();
        Field();
        Field();
        pathUI->mouse->Warp(x + px, y + py);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x496455
inline void Field()
{
    return;
}
struct ListRGB
{
    char r, g, b;
};
struct ListXY
{
    int x, y;
};
struct ListBounds
{
    int l, t, r, b;
};
struct ListPalette
{
    ListRGB first;
    char pad[30];
    ListRGB selected;
    char more[12];
};
struct ListPort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Dispose(int);
    virtual void v9();
    virtual void RGB(int *, int, int, int);
    virtual void Color(int *, ListRGB);
    int unused, w, h;
    char gap[60];
    int x, y, other, mode, tmp[3], font;
    char pad[36];
    int ink;
    void Copy(int, int, ListPort *, ListBounds);
    void Mode(int, int);
    void Box(ListBounds);
    void Text(char *, int);
};
struct ListUI
{
    ListPort *Begin(void *);
    void End();
};
struct ListOwner
{
    int Active();
};
struct ListEvent
{
    ListOwner *owner;
    ListPort *port;
    ListBounds bounds;
    int pad, id, item, state, action;
};
struct ListSource
{
    char pad[80];
    ListPalette colors;
    void Get(int, char *);
};
extern "C"
{
    extern ListUI *listUI;
    extern int listPicture, listTypeface;
    ListPort *listLoad(int, int);
    void layerPrepare(ListPort *);
}
struct ListPainter
{
    char pad[257];
    ListSource *source;
    void Draw(ListEvent *);
};
void ListPainter::Draw(ListEvent *p)
{
    ListPort *a;
    ListBounds b;
    ListPort *c, *d;
    char e[128];
    int f;
    ListPalette g;
    int h;
    struct
    {
        int c5, c4, c3, c2, c1;
        ListPalette temp;
        int ink;
        ListPort *port, *src;
    } i;
    ListXY k;
    struct
    {
        int mode;
        ListSource *list;
        int ink, bottom, right, h, w, top;
    } l;
    ListXY m;
    struct
    {
        int x, y, ox, oy;
    } n;
    switch (p->id)
    {
    case 2039:
        if (p->owner->Active())
        {
            b.l = b.t = b.r = b.b = 0;
            Field();
            a = listLoad(0, listPicture);
            if (a)
            {
                if (p->action & 4)
                {
                    b.l = 0;
                    Field();
                    Field();
                    l.top = a->h / 2 + 1;
                    b.t = l.top;
                    Field();
                    Field();
                    l.w = a->w;
                    b.r = l.w;
                    Field();
                    Field();
                    l.h = a->h;
                    b.b = l.h;
                    Field();
                }
                else
                {
                    b.l = 0;
                    Field();
                    b.t = 0;
                    Field();
                    Field();
                    l.right = a->w;
                    b.r = l.right;
                    Field();
                    Field();
                    l.bottom = a->h / 2;
                    b.b = l.bottom;
                    Field();
                }
                c = listUI->Begin(p->owner);
                layerPrepare(c);
                Field();
                Field();
                c->Copy(p->bounds.l, p->bounds.t, a, b);
                listUI->End();
                i.port = a;
                i.src = i.port;
                if (i.src)
                {
                    i.src->Dispose(1);
                    Field();
                }
            }
        }
        break;
    case 2036:
        d = p->port;
        i.ink = d->ink;
        Field();
        f = i.ink;
        h = listTypeface;
        l.list = source;
        i.temp = l.list->colors;
        Field();
        g = i.temp;
        d->Mode(0, -1);
        l.mode = d->mode;
        d->mode = 1;
        Field();
        if (p->state & 1)
            d->Color(&i.c1, g.selected);
        else
            d->Color(&i.c2, g.first);
        d->Box(p->bounds);
        source->Get(p->item, e);
        switch (p->action)
        {
        default:
            d->RGB(&i.c3, 0, 0, 0);
            break;
        case 1:
            d->RGB(&i.c4, 31, 31, 31);
            break;
        case 2:
            d->RGB(&i.c5, 0, 0, 127);
            break;
        }
        d->font = h;
        Field();
        Field();
        Field();
        n.y = p->bounds.t;
        n.x = p->bounds.l;
        n.oy = d->y;
        n.ox = d->x;
        m.x = n.ox;
        m.y = n.oy;
        Field();
        d->x = n.x;
        d->y = n.y;
        k = m;
        Field();
        d->Text(e, 0);
        l.ink = f;
        d->ink = l.ink;
        Field();
        break;
    default:
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48d935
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
            if (vl - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 < vb)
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
struct SpriteXY
{
    int x, y;
};
struct SpriteCell
{
    int id, x, y, pad[4], frame, image;
    Rect old, src;
    char gap[29];
    int flags, other;
    SpriteCell *next;
};
struct SpritePort
{
    void Draw(int, int, int, Rect);
};
struct SpriteLock
{
    int Begin(int);
    void End();
};
extern "C"
{
    extern SpriteLock *spriteLock;
    int boxMagnitude(int);
}
struct SpriteScene
{
    char pad[261];
    SpritePort *port;
    char gap[1692];
    SpriteCell *head;
    Rect *Merge(Rect *, Rect, Rect);
    void Dirty(Rect);
    void After();
    void Flush();
    void Paint(int);
    void Finish(int);
    void Refresh();
};
void SpriteScene::Refresh()
{
    SpriteCell *a;
    Rect b;
    int c;
    SpriteXY d, e;
    Rect f, g, h, i;
    struct
    {
        int l, t, r, b;
    } j;
    SpriteXY k;
    struct
    {
        int l, t, r, b;
    } l;
    SpriteXY m;
    struct
    {
        int l, t, r, b;
    } n;
    SpriteXY o;
    d.x = d.y = 0;
    Field();
    e.x = e.y = 0;
    Field();
    b.l = b.t = b.r = b.b = 0;
    Field();
    c = spriteLock->Begin(0);
    for (a = head; a; a = a->next)
    {
        Field();
        e.x = (boxMagnitude(a->src.r - a->src.l) + 1) * a->frame;
        e.y = 0;
        k = e;
        j.b = a->src.b + k.y;
        j.r = a->src.r + k.x;
        j.t = a->src.t + k.y;
        j.l = a->src.l + k.x;
        f.Set(j.l, j.t, j.r, j.b);
        Field();
        port->Draw(a->x, a->y, a->image, f);
        d.x = a->x;
        d.y = a->y;
        if (a->flags & 4)
        {
            m = d;
            l.b = a->src.b + m.y;
            l.r = a->src.r + m.x;
            l.t = a->src.t + m.y;
            l.l = a->src.l + m.x;
            g.Set(l.l, l.t, l.r, l.b);
            Field();
            a->old = g;
            Dirty(a->old);
            a->flags &= ~4;
        }
        else
        {
            b = a->old;
            o = d;
            n.b = a->src.b + o.y;
            n.r = a->src.r + o.x;
            n.t = a->src.t + o.y;
            n.l = a->src.l + o.x;
            if (1)
            {
                if (n.l - 0 < n.r)
                {
                    h.l = n.l;
                    h.r = n.r;
                }
                else
                {
                    h.l = n.r;
                    h.r = n.l;
                }
                if (n.b - 0 > n.t)
                {
                    h.t = n.t;
                    h.b = n.b;
                }
                else
                {
                    h.t = n.b;
                    h.b = n.t;
                }
            }
            else
            {
                h.l = n.l;
                h.r = n.r;
                h.t = n.t;
                h.b = n.b;
            }
            Field();
            Field();
            a->old = h;
            b = *Merge(&i, a->old, b);
            Dirty(b);
        }
    }
    After();
    Flush();
    Paint(1);
    Finish(1);
    spriteLock->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44372f
struct BoxFind
{
    int flags;
    char data[40], name[276];
};
struct BoxWidget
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
    virtual void Label(char *, int);
    void Clear(int);
    void Add(char *, int);
};
extern "C"
{
    extern char boxRoot[], boxParent[], boxWildcard[], boxDot[], boxDots[];
    int _stricmp(char *, char *);
    char *strchr(char *, int);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    unsigned strlen(const char *);
    __declspec(dllimport) int __stdcall FindFirstFileA(char *, void *);
    __declspec(dllimport) int __stdcall FindNextFileA(int, void *);
    __declspec(dllimport) int __stdcall FindClose(int);
    __declspec(dllimport) int __stdcall GetCurrentDirectoryA(int, char *);
}
struct BoxFiles
{
    char pad[273];
    char *mask;
    char gap[264];
    int count;
    BoxWidget *Get(int);
    void Scan();
};
void BoxFiles::Scan()
{
    int a;
    BoxFind c;
    int e;
    BoxWidget *d, *f;
    char *g, *h;
    int i;
    char j[100], k[256], l[256], m[256];
    struct
    {
        char *tail, *first, *next;
    } n;
    e = 1;
    d = Get(0x813);
    d->Clear(1);
    if (!count)
    {
        a = FindFirstFileA(mask, &c);
        e = 1;
        while (a != -1 && e)
        {
            d->Add(c.name, 0);
            e = FindNextFileA(a, &c);
        }
        FindClose(a);
    }
    else
    {
        strcpy(j, mask);
        g = j;
        for (i = 0; i < count; i++)
        {
            h = g;
            g = strchr(h, 44);
            if (g)
            {
                *g = 0;
                g++;
            }
            a = FindFirstFileA(h, &c);
            e = 1;
            while (a != -1 && e)
            {
                d->Add(c.name, 0);
                e = FindNextFileA(a, &c);
            }
            FindClose(a);
        }
    }
    d = Get(0x812);
    d->Clear(1);
    GetCurrentDirectoryA(256, k);
    if (_stricmp(k, boxRoot))
        d->Add(boxParent, 0);
    a = FindFirstFileA(boxWildcard, &c);
    e = 1;
    while (a != -1 && e)
    {
        if (!_stricmp(c.name, boxDot) || !_stricmp(c.name, boxDots))
        {
            e = FindNextFileA(a, &c);
            continue;
        }
        if (c.flags & 16)
            d->Add(c.name, 0);
        e = FindNextFileA(a, &c);
    }
    FindClose(a);
    f = Get(0x815);
    GetCurrentDirectoryA(256, l);
    strcpy(m, l);
    n.first = strchr(m, 92);
    if (n.first && strlen(l) > 18)
    {
        n.next = strchr(n.first + 1, 92);
        n.tail = n.next;
        while (n.next && strlen(n.next) > 15)
        {
            n.next = strchr(n.tail + 1, 92);
            if (n.next)
                n.tail = n.next;
        }
        if (n.tail)
        {
            l[3] = 0;
            strcat(l, "...");
            strcat(l, n.tail);
        }
    }
    f->Label(l, 0);
    return;
}
#endif
