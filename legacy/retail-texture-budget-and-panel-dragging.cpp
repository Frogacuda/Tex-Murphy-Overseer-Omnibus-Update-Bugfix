#pragma pack(1)
#if RETAIL_ROUTINE == 0x433478
extern "C" int boxMagnitude(int);
struct DragCursor
{
    void Move(int, int);
};
inline void Field()
{
    return;
}
struct Area
{
    volatile int l, t, r, b;
};
struct XY
{
    int x, y;
};
struct DragSurface
{
    int pad[2];
    Area box;
    char gap[9], angle;
    void Draw(int, int, DragSurface *, Area);
};
struct DragHost
{
    char pad[212];
    DragCursor *cursor;
    DragSurface *Lock(int);
    void Unlock();
};
extern "C" DragHost *dragHost;
struct DragPanel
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
    virtual void Redraw(DragSurface *, DragSurface *, int);
    char pad[16];
    const int x, y;
    char gap[0x105 - 28];
    DragSurface *back;
    int unk;
    int px, py;
    char gap2[0x544 - 0x115];
    DragSurface *surf;
    void Clear(Area);
    void Mark(Area);
    int Get()
    {
        return py;
    }
    void Turn(int);
    void Rotate(DragSurface *, int, int);
    void Finish(DragSurface *);
};
void DragPanel::Turn(int delta)
{
    Area a;
    DragSurface *b;
    Area *c, *d;
    a = surf->box;
    if (delta)
    {
        Clear(a);
        Rotate(surf, (surf->angle + delta) & 7, 1);
        Mark(surf->box);
        b = dragHost->Lock(0);
        Redraw(surf, back, 1);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        b->Draw(x + a.l, (y - 0) + a.t, back, a);
        Field();
        if (surf->box.r < px || surf->box.b < Get())
        {
            Field();
            c = &surf->box;
            Field();
            px = surf->box.l + (boxMagnitude(c->r - c->l) + 1) / 2;
            Field();
            d = &surf->box;
            Field();
            py = surf->box.t + (boxMagnitude(d->b - d->t) + 1) / 2;
            dragHost->cursor->Move(px, py);
        }
        Finish(surf);
        dragHost->Unlock();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43214c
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
struct Piece
{
    int pad[2];
    Rect box;
};
struct XY
{
    int x, y;
};
extern "C" int grabBusy;
struct PickPanel;
struct PickHost
{
    void Capture(PickPanel *, int);
    PickPanel *Find(PickPanel *, int, int);
};
extern "C"
{
    extern PickHost *pickHost;
}
struct PickRow
{
    char active, pad[12];
};
struct PickPanel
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
    virtual void Click(int, int);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void Drag(int, int);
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
    virtual void Refresh();
    char pad[16];
    int x, y;
    char gap[0x10d - 28];
    int px, py;
    char more[0x544 - 0x115];
    Piece *piece;
    void Limit(int, int, Rect, int *, int *);
    void Move(int, int);
    void Grab(int, int);
};
void PickPanel::Grab(int u, int v)
{
    XY a;
    PickPanel *b;
    XY c;
    Rect d;
    XY e;
    Rect f;
    XY g;
    Rect *h;
    a.x = a.y = 0;
    Field();
    Field();
    if (0)
        return;
    if (grabBusy)
        return;
    if (!piece)
    {
        pickHost->Capture(0, 0);
        b = pickHost->Find(this, u, v);
        if (b && b != this)
        {
            grabBusy = 1;
            b->Drag(u, v);
            grabBusy = 0;
        }
        pickHost->Capture(this, 1);
        Refresh();
        return;
    }
    Field();
    Field();
    Field();
    Field();
    e.y = y;
    e.x = x;
    a.x = e.x;
    a.y = e.y;
    c = a;
    Field();
    g = a;
    h = &piece->box;
    f.b = (h->b * 1) + g.y;
    f.r = h->r + g.x;
    f.t = h->t + g.y;
    f.l = h->l + g.x;
    d.Set(f.l, f.t, f.r, f.b);
    Field();
    Limit(px, py, d, &u, &v);
    if (px != u || py != v)
    {
        Move(u, v);
        Field();
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43f9e8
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
struct FrameCanvas
{
    int pad[2], width, height;
    void Draw(int, int, FrameCanvas *, Rect);
};
struct FrameSlot
{
    FrameCanvas *image;
    int count;
};
struct FrameChild
{
    char pad[20];
    int x, y;
};
struct FrameTimer;
struct FrameHost
{
    FrameCanvas *Begin(int);
    void End();
    void Kill(FrameTimer *, int);
};
struct FrameAudio
{
    int State(int);
};
extern "C"
{
    extern FrameHost *frameHost;
    extern FrameAudio *frameAudio;
}
struct FrameTimer
{
    char pad[0x139];
    FrameSlot slots[10];
    int gap, current, index;
    char more[0x241 - 0x195];
    int pending, handle;
    char flags, saved;
    FrameChild *Child(int);
    void Tick(int);
};
void FrameTimer::Tick(int id)
{
    FrameSlot *a;
    FrameCanvas *b;
    int c;
    FrameChild *d;
    int e;
    Rect f;
    switch (id)
    {
    case 100:
        a = &slots[index];
        current++;
        if (a->count <= current)
            current = 0;
        d = Child(2045);
        if (d)
        {
            Field();
            e = a->image->height / a->count;
            Field();
            f.Set(0, 0, a->image->width, e);
            if (current)
            {
                f.t = e;
                Field();
                f.b = e * 4 - 1;
                Field();
            }
            b = frameHost->Begin(0);
            Field();
            Field();
            Field();
            Field();
            b->Draw(d->x, d->y, a->image, f);
            frameHost->End();
        }
        break;
    case 101:
        if (pending)
        {
            c = frameAudio->State(handle);
            if (!c || c == 3)
            {
                pending = 0;
                flags |= saved;
                saved = 0;
            }
        }
        break;
    case 231:
        Field();
        frameHost->Kill(this, 231);
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44f9a5
inline void Field()
{
    return;
}
struct PlayWindow
{
    void Message(char *, char *, int);
};
struct PlayHost
{
    int pad;
    PlayWindow *w;
};
struct PlayFiles
{
    void Close(int);
};
struct PlayObject
{
    void Reset();
    void End();
};
struct PlayScene
{
    char pad[176];
    PlayObject *a;
    int gap[2];
    PlayObject *b;
    void Pause(int);
};
struct PlayConfig
{
    char pad[281];
    int mode;
};
struct Movie
{
    char Run(char *, int, int, int);
};
struct PlayNames
{
    char *Get(int);
};
extern "C"
{
    extern PlayHost *playHost;
    extern PlayScene *playScene;
    extern PlayConfig *playConfig;
    extern Movie *movie;
    extern PlayNames *playNames;
    extern PlayFiles *playFiles;
    extern char playMode;
    void MakePath(int, int, char *);
    int TryFile(int, int);
    void RefreshFlags();
}
struct PlayScript
{
    char pad[20];
    char *pc;
    char gap[9], enabled, unused, result;
    char tail[0x34a - 36];
    short first[200], second[200];
    unsigned short Read();
    void Play();
};
void PlayScript::Play()
{
    struct
    {
        char *p;
        int id, r, s, tries, y, file, x;
        char name[128];
        PlayWindow *w;
    } f;
    Field();
    f.w = playHost->w;
    f.s = Read();
    f.r = Read();
    f.p = pc;
    pc++;
    Field();
    f.id = *f.p;
    Field();
    f.x = first[f.id];
    Field();
    f.y = second[f.id];
    f.tries = 0;
    do
    {
        MakePath(f.x, f.y, f.name);
        f.file = TryFile(f.x, f.y);
        if (!f.file)
            RefreshFlags();
        f.tries++;
    } while (!f.file && f.tries <= 3);
    if (f.file)
        playFiles->Close(f.file);
    else
        f.name[0] = 0;
    if (*f.name)
    {
        playScene->Pause(0);
        playScene->b->Reset();
        Field();
        Field();
        result = movie->Run(f.name, playConfig->mode, playMode, 0);
        playMode = 0;
        Field();
        if (enabled && !result)
            playScene->a->End();
    }
    else
        f.w->Message(playNames->Get(16004), f.name, 2);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40f33f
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
struct XY
{
    int x, y;
};
struct WrapCanvas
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
    char pad[72];
    int x, y;
    void Text(char *, int);
    void Draw(int, int, WrapCanvas *, Rect);
};
struct WrapHost
{
    WrapCanvas *Begin(int);
    void End();
};
struct WrapNames
{
    char *Get(int);
};
extern "C"
{
    extern WrapHost *wrapHost;
    extern WrapNames *wrapNames;
    void ButtonSetup(WrapCanvas *);
    char *Wrap(char *, int, int, char *, int *, int, int);
}
struct WrapPanel
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    WrapCanvas *back;
    int unused, font, more, items[51], current;
    void Paint();
};
void WrapPanel::Paint()
{
    Rect a;
    WrapCanvas *b;
    int c, d;
    char *e;
    char f[152];
    int g;
    XY h;
    int i;
    XY j;
    struct
    {
        WrapCanvas *s;
        int x, y;
    } k;
    c = 0;
    ButtonSetup(back);
    back->Color(&g, 255, 0, 0);
    e = wrapNames->Get(items[current] + 12000);
    do
    {
        e = Wrap(e, 330, 0, f, &d, font, 1);
        k.s = back;
        k.y = k.s->y;
        k.x = k.s->x;
        j.x = k.x;
        j.y = k.y;
        Field();
        k.s->x = 187;
        k.s->y = c * 16 + 75;
        h = j;
        Field();
        back->Color(&i, 255, 0, 0);
        back->Text(f, 0);
        c++;
    } while (*e);
    a.Set(185, 73, 521, 109);
    b = wrapHost->Begin(0);
    Field();
    Field();
    Field();
    Field();
    b->Draw(x + 185, y + 73, back, a);
    wrapHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4696cf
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
struct CycleImage
{
    char pad[8];
    Rect box;
    void Draw(int, int, CycleImage *, Rect);
};
struct CycleHost
{
    CycleImage *Begin(int);
    void End();
};
struct CycleOverlay
{
    void Show(CycleImage *, int);
};
extern "C" CycleHost *cycleHost;
struct CyclePanel
{
    char pad[20];
    int x, y;
    char gap[0x105 - 28];
    CycleImage *back;
    char more[0x548 - 0x109];
    CycleImage image;
    char gap2[0x10c8 - 0x560];
    CycleOverlay *top;
    char active;
    char gap3[0x152b - 0x10cd];
    int frame, next, ticks;
    void Base(int);
    void Decorate(int);
    void Clear(Rect);
    void Select(int, int);
    void Mark(Rect);
    void Redraw(CycleImage *);
    void Tick(int);
};
void CyclePanel::Tick(int id)
{
    Rect a;
    CycleImage *b;
    int c;
    Base(id);
    if (ticks == -1)
        return;
    if (id == 101)
    {
        a.Set(131, 0, 491, 479);
        ticks--;
        if (ticks > 0)
            return;
        if (active)
            Decorate(0);
        Clear(image.box);
        if (frame != -1)
        {
            Select(-1, 0);
            ticks = 5;
        }
        else
        {
            c = next;
            next++;
            Select(c, 0);
            ticks = 1;
            if (next > 2)
                next = 0;
        }
        Mark(image.box);
        Redraw(&image);
        if (top)
        {
            Field();
            Field();
            if (!y)
                top->Show(back, 3);
        }
        b = cycleHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        b->Draw(x + a.l, y + a.t, back, a);
        cycleHost->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x433cd6
inline void Field()
{
    return;
}
struct SortNode
{
    char pad[20];
    int key;
    char gap[26];
    SortNode *next;
};
struct SortPanel
{
    char pad[0x109c];
    SortNode *last, *first, *current;
    void Add(SortNode *);
    int Sort(int);
};
int SortPanel::Sort(int mode)
{
    SortNode *a;
    int b;
    SortNode **c;
    int d, e;
    SortNode *f[50];
    int g, h;
    SortNode **i;
    d = 0;
    g = 0;
    for (a = first; a; a = a->next)
    {
        f[g] = a;
        g++;
    }
    for (b = (g + 1) / 2; b; b = (b + 1) / 2)
    {
        for (e = 0; e + b < g; e++)
        {
            h = 0;
            if (mode == 1)
            {
                Field();
                Field();
                if (f[e + b]->key < f[e]->key)
                    h = 1;
            }
            else
            {
                Field();
                Field();
                if (f[e + b]->key > f[e]->key)
                    h = 1;
            }
            if (h)
            {
                a = f[e];
                f[e] = f[e + b];
                f[e + b] = a;
                d = 1;
            }
        }
        if (b == 1)
            break;
    }
    if (d)
    {
        last = 0;
        first = 0;
        c = f;
        for (e = 0; g > e; e++)
        {
            i = c;
            c++;
            Add(*i);
        }
        current = last;
    }
    return d;
}
#endif

#if RETAIL_ROUTINE == 0x4ff966
struct Level
{
    int w, h, pad[7];
};
struct Texture
{
    int count, selected, items[3];
};
struct Order
{
    int id, key;
};
struct TextureBank
{
    int pad;
    Order *order;
    char gap[36];
    int square;
    char more[40];
    int count;
    char rest[40];
    Level *levels;
    int unused;
    Texture *tex;
    void Fit(int);
};
void TextureBank::Fit(int bytes)
{
    int a, b;
    Level *c;
    int d, e, f, g, h;
    for (d = 0; count > d; d++)
    {
        tex[d].selected = tex[d].count - 1;
        a = tex[d].selected;
        c = &levels[((Texture *)((int *)tex + a))[d].items[0]];
        b = a * 2;
        if (square)
        {
            h = c->h > c->w ? c->h : c->w;
            g = h * h;
        }
        else
            g = c->h * c->w >> b;
        bytes -= g - 0;
        bytes -= 1024;
    }
    for (d = 1; d < 3; d++)
        for (e = 0; count > e; e++)
        {
            f = order[e].id;
            a = tex[f].selected;
            if (a)
            {
                a--;
                c = &levels[tex[f].items[a]];
                if (square)
                {
                    h = c->h > c->w ? c->h : c->w;
                    g = h * h;
                }
                else
                    g = c->h * c->w;
                g += 1024;
                if (g + 0 < bytes)
                {
                    tex[f].selected = a;
                    bytes -= g - 0;
                }
            }
        }
    return;
}
#endif
