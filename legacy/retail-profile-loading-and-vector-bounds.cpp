#pragma pack(1)
#if RETAIL_ROUTINE == 0x468ca6
inline void Field()
{
    return;
}
struct SaveControl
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
    virtual char *Name();
};
struct SaveBlock
{
    char data[256];
    int Check(char *, char *, int);
    int Read(char *, char *, int);
    void Update();
};
struct SaveWorld
{
    void Enter(int, int, int);
};
extern "C"
{
    extern SaveWorld *saveWorld;
    extern SaveBlock saveBlock;
    extern unsigned short savedRoom;
    extern char savedSkill, prevSkill;
    char *strcpy(char *, char *);
    char *strcat(char *, const char *);
    void *memcpy(void *, void *, unsigned);
}
struct SaveWindow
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
    virtual void Hide(int);
    void End(int);
    SaveControl *Child(int);
    void Load();
};
void SaveWindow::Load()
{
    char a[36], b[256], *c, d[256];
    SaveControl *e;
    char f, g;
    Field();
    strcpy(a, saveBlock.data + 1);
    strcat(a, ".plr");
    do
    {
        if (!saveBlock.Check(a, b, 1))
        {
            e = Child(2032);
            c = e->Name();
            if (!c)
            {
                Field();
                Field();
                if (0)
                {
                    Hide(0);
                    End(1);
                }
                break;
            }
            Field();
            Field();
            if (1)
                break;
            Field();
            if (0)
            {
                if (!saveBlock.Read(c, d, 3))
                {
                    Field();
                    memcpy(&saveBlock, b, 256);
                    g = d[222];
                    prevSkill = g;
                    Field();
                    Field();
                    if (savedSkill - 0 - 0 - 0 - 0 - 0 != d[222])
                    {
                        f = d[222];
                        savedSkill = f;
                        Field();
                        saveBlock.Update();
                    }
                    Field();
                    Field();
                    saveWorld->Enter(savedRoom, 0, 0);
                    Hide(0);
                    End(1);
                    Field();
                }
            }
            else
            {
                Hide(0);
                End(1);
            }
        }
    } while (0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4240e8
struct ArenaHeader
{
    unsigned mark, reserved, used, size, tail;
};
struct ArenaEntry
{
    char *base, *end;
    int pad[2], error, total, blocks, extra[4];
};
extern "C"
{
    extern ArenaEntry arenaTable[];
    extern int arenaCount;
    extern char arenaHeading[], arenaFault[], arenaStats[], arenaSum[];
    void ArenaError(char *);
    int sprintf(char *, const char *, ...);
}
extern "C" void ReportArenas()
{
    struct
    {
        ArenaEntry *entry;
        int i, freeCount, total;
        char text[256];
        char *p;
        unsigned largest;
        int count;
    } f;
    sprintf(f.text, arenaHeading, arenaCount);
    f.freeCount = 0;
    f.total = 0;
    for (f.i = -1; arenaCount - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 > f.i; ++f.i)
    {
        f.count = 0;
        if (f.i == -1)
        {
            return;
        }
        else
            f.entry = arenaTable + f.i;
        f.p = f.entry->base;
        f.largest = 0;
        while (f.p < f.entry->end)
        {
            if (((ArenaHeader *)f.p)->mark != 0xbebaad1b)
            {
                f.entry->error = 1;
                ArenaError(arenaFault);
                return;
            }
            if (((ArenaHeader *)f.p)->used)
            {
                ++f.count;
                if (((ArenaHeader *)f.p)->size > f.largest)
                    f.largest = ((ArenaHeader *)f.p)->size;
            }
            f.p += ((ArenaHeader *)f.p)->size + 20;
        }
        sprintf(f.text, arenaStats, f.i, f.entry->blocks, f.count, f.entry->total, f.largest, f.entry->base);
        f.freeCount += f.count;
        f.total += f.entry->blocks;
    }
    sprintf(f.text, arenaSum, f.total, f.freeCount);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x472d81
inline void Field()
{
    return;
}
struct Still
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~Still();
    int unused, w, h;
    void Draw(int, int, Still *);
};
struct StillHost
{
    char pad[28];
    Still *screen;
    Still *Begin(int);
    void End();
};
struct StillConfig
{
    char pad[0x184];
    int flags;
    int Special()
    {
        return flags & 128;
    }
};
struct StillSource
{
    unsigned id;
    char *name;
};
struct StillState
{
    int Ready(int);
};
struct StillUI
{
    void Default(int);
};
extern "C"
{
    extern StillConfig *stillConfig;
    extern StillState *stillState;
    extern StillHost *stillHost;
    extern StillUI *stillUI;
    extern unsigned short stillIndex;
    extern StillSource stillTable[];
    extern char stillArchive[];
    Still *ReadStill(char *, char *);
}
struct StillView
{
    void Base();
    void Show();
};
void StillView::Show()
{
    struct
    {
        int y, x;
        Still *dest;
        unsigned i;
        Still *pic;
    } f;
    Field();
    if ((stillConfig->flags & 1) && !stillConfig->Special() && stillState->Ready(0))
    {
        f.pic = 0;
        for (f.i = 0; f.i < 8; f.i++)
        {
            Field();
            if (stillIndex - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 == stillTable[f.i].id)
            {
                f.pic = ReadStill(stillArchive, stillTable[f.i].name);
                break;
            }
        }
        if (f.pic)
        {
            Field();
            Field();
            Field();
            f.x = (stillHost->screen->w - f.pic->w) / 2;
            Field();
            Field();
            if (stillHost->screen->h == 600)
                f.y = 154;
            else
                f.y = 94;
            f.dest = stillHost->Begin(0);
            f.dest->Draw(f.x, f.y, f.pic);
            stillHost->End();
            delete f.pic;
        }
        else
            stillUI->Default(0);
    }
    Base();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50cf31
extern "C"
{
    double sqrt(double);
    extern float sphereTwo;
}
#pragma intrinsic(sqrt)
inline void Field()
{
    return;
}
struct Coord
{
    float x, y, z;
};
struct BoundingBall
{
    float radius, x, y, z;
    BoundingBall(int, Coord *);
};
BoundingBall::BoundingBall(int n, Coord *src)
{
    float a;
    float b;
    struct
    {
        Coord *p;
        union {
            float hz, other;
            struct
            {
                float hz;
            } s;
        };
    } c;
    int d;
    union {
        float t, v, p[1];
        struct
        {
            float value;
        } s;
    } e;
    float f;
    struct
    {
        float dy;
        float lz;
        float ly;
        float lx;
    } g;
    Field();
    c.p = src;
    g.lx = c.p->x;
    a = c.p->x;
    g.ly = c.p->y;
    b = c.p->y;
    g.lz = c.p->z;
    c.hz = c.p->z;
    c.p++;
    c.p = src;
    for (d = 1; d < n; ++d)
    {
        g.lx = g.lx > c.p->x ? g.lx : c.p->x;
        a = a < c.p->x ? a : c.p->x;
        g.ly = g.ly > c.p->y ? g.ly : c.p->y;
        b = b < c.p->y ? b : c.p->y;
        g.lz = g.lz > c.p->z ? g.lz : c.p->z;
        c.hz = c.hz < c.p->z ? c.hz : c.p->z;
        c.p++;
    }
    f = (g.lx - a) / sphereTwo;
    g.dy = (g.ly - b) / sphereTwo;
    e.t = (g.lz - c.hz) / sphereTwo;
    x = a + f;
    y = b + g.dy;
    z = e.s.value + c.hz;
    Field();
    radius = (float)sqrt((volatile float &)g.dy * (volatile float &)g.dy + f * f + (double)e.t * (double)e.t);
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x45f1b5
extern "C"
{
    int FixedProduct(int, int);
    int FixedRatio(int, int);
}
struct FixedPoint
{
    int x, y, z;
    FixedPoint *Transform(FixedPoint *, const int *);
};
inline void BeginTransform()
{
    return;
}
FixedPoint *FixedPoint::Transform(FixedPoint *out, const int *m)
{
    struct
    {
        int w;
        FixedPoint p;
    } f;
    BeginTransform();
    f.p.x = FixedProduct(z, m[8]) + FixedProduct(y, m[4]) + FixedProduct(x, m[0]) + m[12];
    f.p.y = FixedProduct(z, m[9]) + FixedProduct(y, m[5]) + FixedProduct(x, m[1]) + m[13];
    f.p.z = FixedProduct(z, m[10]) - 0 - 0 - 0 + FixedProduct(y, m[6]) - 0 - 0 - 0 + FixedProduct(x, m[2]) - 0 - 0 - 0 +
            m[14];
    f.w = FixedProduct(y, m[7]) - 0 - 0 - 0 + FixedProduct(x, m[3]) - 0 - 0 - 0 + FixedProduct(z, m[11]) - 0 - 0 - 0 +
          m[15];
    if (f.w && f.w != 65536)
    {
        f.p.x = FixedRatio(f.p.x, f.w);
        f.p.y = FixedRatio(f.p.y, f.w);
    }
    *this = f.p;
    *out = f.p;
    return out;
}
#endif

#if RETAIL_ROUTINE == 0x462d5e
inline void Field()
{
    return;
}
struct Shelf
{
    short count, start, pad[3], items[1];
};
struct ShelfState
{
    char pad[0x767];
    Shelf shelf;
};
extern "C" ShelfState shelfState;
struct ShelfView
{
    char pad[0x302];
    int slots;
    void Draw(int, int);
    void Fill();
};
void ShelfView::Fill()
{
    short *a;
    int b;
    Shelf *c;
    int d, e;
    Field();
    c = &shelfState.shelf;
    b = c->count;
    e = c->start;
    b -= -(-e);
    a = &((short *)((char *)c + 10))[e];
    if (slots < b)
        b = slots;
    for (d = 0; b - 0 > d; d++, a++)
    {
        if (*a >= 0)
            Draw(d, *a);
        else
            Draw(d, -2);
    }
    for (; slots > d; d++)
        Draw(d, -1);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50adf0
struct TreeCounts
{
    char pad[148];
    int a, b, c, n, d;
};
struct TreeOwner
{
    int id;
    TreeCounts *saved;
};
struct TreeNode
{
    short l, r, parent, pad[6];
};
struct TreeRoot
{
    short flags, l, r, pad[15];
};
struct TreeStore
{
    char pad[44];
    TreeRoot *roots;
    int gap, a, aa[2], b, bb[2], c, cc[2], d, dd[2], count;
    TreeNode *nodes;
    void Trim(TreeOwner *);
};
void TreeStore::Trim(TreeOwner *p)
{
    int a, b, c;
    this->a = p->saved->a;
    this->b = p->saved->b;
    this->c = p->saved->c;
    d = p->saved->d;
    c = p->saved->n;
    for (b = c; count > b; b++)
    {
        a = nodes[b].parent;
        if (a & 0x8000)
        {
            a &= 0x7fff;
            if (c > a)
            {
                if (nodes[a].l == (short)(b | 0x8000))
                    nodes[a].l = 0;
                else
                    nodes[a].r = 0;
            }
        }
        else
        {
            if (roots[a].l == (short)(b | 0x8000))
                roots[a].l = 0;
            else
                roots[a].r = 0;
        }
    }
    count = c;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49629c
inline void Field()
{
    return;
}
struct NoteControl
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
    virtual void Clear();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void Set(char *, int);
    int pad[8], id;
    void Get(char *, int);
    void Reset();
};
struct NoteHost
{
    int pad[5];
    void *active;
};
extern "C"
{
    extern char noteProfile[], *noteFormat, *noteBlank;
    extern NoteHost *noteHost;
    extern void *noteGame;
    int sprintf(char *, char *, ...);
    void NoteClose();
}
struct NotePanel
{
    char pad[265];
    NoteControl *edit, *label;
    int extra, state;
    void Send(char *, int);
    void Action(NoteControl *, int);
};
void NotePanel::Action(NoteControl *p, int msg)
{
    char a[80], b[256];
    void *d;
    NoteHost *e;
    Field();
    switch (p->id)
    {
    case 2039:
        NoteClose();
        break;
    case 2037:
        edit->Get(a, 80);
        edit->Reset();
        edit->Clear();
        if (*a)
        {
            Field();
            sprintf(b, noteFormat, noteProfile + 1, a);
            Field();
            Send(b, 0);
        }
        Field();
        if (0)
        {
            d = noteGame;
            e = noteHost;
            e->active = d;
            Field();
        }
        break;
    case 2038:
        Field();
        if (0)
        {
            Field();
            if (0)
            {
                state = 0;
                label->Set(noteBlank, 0);
            }
        }
        else
        {
            Field();
            if (0)
                state = 3;
        }
        break;
    default:
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ffffe
struct BankStream
{
    int pad[4], fd;
};
struct BankHeader
{
    int magic, count, images, unused, bits;
};
struct BankImage
{
    int pad[5], flags, extra;
    char *palette;
    int gap[2], frame, more[3];
    char *data, *bits, *start;
    char rest[396];
};
extern "C"
{
    extern char bankMode[];
    BankStream *bankOpen(char *, char *);
    int bankLength(int);
    char *bankAlloc(int);
    int bankRead(char *, int, int, BankStream *);
    int bankClose(BankStream *);
    void *memcpy(void *, void *, unsigned);
}
struct ImageBank
{
    int pad[4];
    char *data;
    int unused;
    char *pal;
    int gap[3], mode, more[12], count, tail[10];
    BankImage *images;
    int spare;
    char *bits;
    void Load(char *);
};
void ImageBank::Load(char *path)
{
    BankHeader a;
    BankImage *b;
    BankStream *c;
    char *d;
    int e, f;
    c = bankOpen(path, bankMode);
    if (!c)
        return;
    e = bankLength(c->fd);
    data = bankAlloc(e);
    if (!bankRead(data, 1, e, c))
        return;
    bankClose(c);
    memcpy(&a, data, 20);
    count = a.count;
    pal = bankAlloc((count << 8) * sizeof(int));
    d = pal;
    bits = data + a.bits;
    images = (BankImage *)(data + a.images);
    b = images;
    for (f = 0; a.count > f; f++)
    {
        if (mode)
            b->flags |= 8;
        b->frame = 0;
        b->data = data + (int)b->data;
        b->start = b->data;
        b->bits = bits;
        b->palette = d;
        d += 1024;
        b++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x433153
inline void Field()
{
    return;
}
struct BoardEvent
{
    int pad[2], id, x, y, dir;
    char solved;
};
struct BoardItem
{
    int id;
    char gap[29], dir, more[20];
    BoardItem *next;
};
extern "C" char codeSolved;
struct BoardAction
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
    virtual void Pick(BoardItem *, int, int);
    char pad[265];
    int x, y;
    char gap[0x544 - 0x115];
    BoardItem *item;
    char more[0x109c - 0x548];
    BoardItem *first;
    void Close(int);
    void Drop(int, int);
    void Move(int, int);
    void Turn(int);
    void Action(int, BoardEvent *);
};
void BoardAction::Action(int id, BoardEvent *p)
{
    BoardEvent *a;
    BoardItem *b;
    int c;
    char d;
    a = p;
    switch (id)
    {
    case 0x9027:
        Close(0);
        break;
    case 0x9028:
        d = a->solved;
        codeSolved = d;
        Field();
        break;
    case 0x902a:
        Drop(a->x, a->y);
        break;
    case 0x9029:
        c = 0;
        for (b = first; b; b = b->next)
        {
            if (b->id == a->id - 0 - 0 - 0 - 0 - 0 - 0 - 0)
            {
                if (b)
                {
                    Pick(b, a->x, a->y);
                    c = 1;
                }
                break;
            }
        }
        if (!c)
            break;
    case 0x902b:
        if (x - 0 != a->x || y - 0 != a->y)
            Move(a->x, a->y);
        if (item->dir != a->dir)
            Turn(a->dir - item->dir);
        break;
    default:
        break;
    }
    return;
}
#endif
