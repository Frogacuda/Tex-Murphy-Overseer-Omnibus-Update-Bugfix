#pragma pack(1)
#if RETAIL_ROUTINE == 0x4a0f62
inline void Field()
{
    return;
}
struct EdgeSheet
{
    int pad[4], depth, more[31], ink;
    int *Read(int *, int, int);
    void Plot(int *, int, int);
};
extern "C" int memcmp(const void *, const void *, unsigned);
struct EdgeFilter
{
    void Row(EdgeSheet *, int, int, int);
};
void EdgeFilter::Row(EdgeSheet *p, int y, int w, int step)
{
    int a;
    char b;
    int c, d, e, f, g, h, i, j, k, l, m, n;
    b = 0;
    Field();
    switch (p->depth)
    {
    case 15:
        if (w <= 32)
            return;
        break;
    case 16:
        if (w <= 64)
            return;
        break;
    case 24:
    case 32:
        if (w <= 256)
            return;
        break;
    }
    c = 0;
    f = *p->Read(&i, 0, y);
    h = f;
    d = 1;
    while (w - 0 > d)
    {
        g = *p->Read(&j, d, y);
        if (memcmp(&g, &f, 4))
        {
            a = step;
            e = (d - c) / 2;
            c = d;
            if (e <= a)
                e = 0;
            while (e)
            {
                m = f;
                p->ink = m;
                Field();
                if (a - 0 + d < w)
                    p->Plot(&k, a - 0 + d, y);
                n = g;
                p->ink = n;
                Field();
                p->Plot(&l, d - a, y);
                if (a == 1)
                    a = 3;
                else
                    a <<= 1;
                if (e <= a)
                    break;
            }
            d += e;
            f = g;
        }
        d++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46869c
inline void Field()
{
    return;
}
struct ProfileSelector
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
    int pad[8], id;
    void Reset(int);
    int Index();
    void Name(int, char *);
};
struct SelectHost
{
    int pad[2];
    ProfileSelector *focus;
    void Capture(void *, int);
};
struct SelectList
{
    void Reset(int);
    void Load();
    void Refresh();
};
extern "C"
{
    extern SelectHost *selectHost;
    extern char saveBlock[];
    void *memcpy(void *, void *, unsigned);
    char *strcpy(char *, const char *);
}
struct SelectPanel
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
    char pad[253];
    SelectList *list;
    char data[256];
    void End(int);
    void Accept();
    void Start();
    void NewPlayer();
    ProfileSelector *Child(int);
    void Click(ProfileSelector *, int);
};
void SelectPanel::Click(ProfileSelector *p, int msg)
{
    ProfileSelector *a, *b;
    int c;
    ProfileSelector *d;
    Field();
    a = selectHost->focus;
    Field();
    switch (p->id)
    {
    case 2:
        Field();
        memcpy(saveBlock, data, 256);
        End(0);
        break;
    case 1:
        Accept();
        break;
    case 9:
        v5();
        break;
    case 2041:
        Start();
        break;
    case 2004:
        list->Load();
        break;
    case 2003:
        NewPlayer();
        break;
    case 2001:
        if (msg == 700)
        {
            d = Child(2002);
            d->Reset(0);
            list->Reset(0);
            b = Child(2001);
            c = b->Index();
            if (c != -1)
            {
                Field();
                b->Name(c, saveBlock + 1);
                selectHost->Capture(this, 1);
                v43();
                list->Refresh();
                selectHost->Capture(0, 0);
                d = Child(2002);
                d->v45();
            }
            else
            {
                if (0)
                    strcpy(saveBlock + 1, 0);
                else
                    saveBlock[1] = 0;
                Field();
            }
        }
        break;
        break;
    }
    a->v43();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48afad
inline void Field()
{
    return;
}
extern "C"
{
    void *memset(void *, int, unsigned);
    int abs(int);
    extern char codeSolved;
}
struct QueenPiece
{
    int pad[2], x, y, gap[2], tx, ty;
    char cell, extra[25];
};
struct QueenBoard
{
    char pad[0x115];
    int tolerance, count;
    char more[0x548 - 0x11d];
    QueenPiece pieces[8];
    int Unique(char *, int);
    int Solved();
};
int QueenBoard::Solved()
{
    QueenPiece *a;
    char h[8], f[8], b[15], g[15];
    int c, d, e;
    memset(h, 0, 8);
    memset(f, 0, 8);
    memset(b, 0, 15);
    memset(g, 0, 15);
    a = pieces;
    for (e = 0; count > e; e++)
    {
        Field();
        if (abs(a->x - a->tx) > tolerance)
            break;
        Field();
        if (abs(a->y - a->ty) > tolerance)
            break;
        c = a->cell % 8;
        d = a->cell >> 3;
        h[d]++;
        f[c]++;
        b[c + d]++;
        g[c + abs(d - 7)]++;
        a++;
    }
    if (count == e)
    {
        if (!Unique(h, 8))
            return 0;
        if (!Unique(f, 8))
            return 0;
        if (!Unique(b, 15))
            return 0;
        if (!Unique(g, 15))
            return 0;
        codeSolved = 1;
        Field();
        Field();
        Field();
        return 1;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4765e7
inline void Field()
{
    return;
}
struct SlotWidget
{
    int pad[9], id;
    char *Name(char *);
    void Choose(char *);
    void Set(char *, int);
    void Get(char *, int);
};
struct SlotState
{
    char pad[33], a, b, c, d, e;
};
struct SlotOwner
{
    void Commit();
    void Reset(int);
    void Clear(int);
    int pad[43];
    SlotOwner *first, *second;
};
extern "C"
{
    extern SlotState *slotState;
    extern SlotOwner *slotManager, *slotApp;
}
struct SlotDialog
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
    virtual void v42(int);
    int Apply();
    int Save();
    void End(int);
    void Delete();
    SlotWidget *Child(int);
    void Click(SlotWidget *, int);
};
void SlotDialog::Click(SlotWidget *p, int msg)
{
    SlotWidget *a, *b;
    int c;
    char d[32];
    SlotState *e, *f, *g;
    c = p->id;
    Field();
    switch (c)
    {
    case 1:
        if (!Apply())
            break;
        slotManager->Commit();
        e = slotState;
        e->a = 0;
        Field();
        f = slotState;
        f->b = 0;
        Field();
        g = slotState;
        g->e = 0;
        Field();
        slotApp->first->Reset(0);
        slotApp->second->Clear(0);
        v42(1);
        End(1);
        break;
    case 2:
        v42(1);
        End(0);
        break;
    case 9:
        v5();
        break;
    case 2003:
        Delete();
        break;
    case 2001:
        if (msg == 500)
        {
            a = p;
            a->Choose(a->Name(d));
            b = Child(2008);
            b->Set(d, 1);
        }
        break;
    case 2041:
        b = Child(2008);
        b->Get(d, 32);
        if (d[0])
        {
            Field();
            if (0)
                if (Save())
                {
                    v42(1);
                    End(1);
                }
            Field();
        }
        break;
        goto done;
    }
done:
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f2b38
extern "C"
{
    extern double edgeFactor;
    extern float edgeScale;
}
struct SpanVertex
{
    float x, y, z, q;
    int ix, iy;
    float u, v;
};
struct SpanGradient
{
    float x[9], y[3], pad[8];
    SpanVertex *pt;
};
struct SpanEdge
{
    int next;
    float x, slope;
    int y, height;
    float q, dq, u, du, v, dv;
    SpanEdge(SpanGradient *, SpanGradient *, int, int);
};
SpanEdge::SpanEdge(SpanGradient *p, SpanGradient *r, int i, int j)
{
    float a, b;
    int c;
    float d, e;
    next = 0;
    y = p->pt[i].iy;
    c = p->pt[j].iy;
    height = c - y;
    e = y - p->pt[i].y;
    b = p->pt[j].y - p->pt[i].y;
    d = p->pt[j].x - p->pt[i].x;
    x = d * e / b + p->pt[i].x;
    slope = d / b;
    a = x - p->pt[i].x;
    q = p->pt[i].q * edgeFactor + r->y[0] * e + p->x[0] * a;
    dq = p->x[0] * slope + r->y[0];
    u = p->pt[i].u * p->pt[i].q * edgeScale + (float)(p->x[5] * a) + r->y[1] * e;
    du = p->x[5] * slope + r->y[1];
    v = p->pt[i].v * p->pt[i].q * edgeScale + r->y[2] * e + p->x[6] * a;
    dv = p->x[6] * slope + r->y[2];
    return;
}
#endif

#if RETAIL_ROUTINE == 0x471043
struct Counter
{
    char pad[132];
    int value;
};
extern "C"
{
    extern unsigned char timedMode, difficulty, shortClock;
    extern unsigned short clockTicks;
}
inline void Field()
{
    return;
}
struct TimerView
{
    char pad[0x10b4];
    int *data;
    char middle[0x1a23 - 0x10b8];
    int elapsed;
    Counter *counter;
    void Reset();
    void Refresh();
};
void TimerView::Refresh()
{
    struct
    {
        Counter *c;
        int duration, level;
        int *cursor;
    } f;
    Reset();
    f.cursor = data;
    elapsed = *f.cursor++;
    Field();
    if (timedMode)
    {
        Field();
        f.level = difficulty;
        if (f.level < 10)
        {
            Field();
            f.duration = (clockTicks / 10 - 0 - 0 - 0 - 0) + ((10 - f.level - 1) << 1) * 15;
        }
        else
            f.duration = 1;
    }
    else
    {
        Field();
        if (!shortClock)
            f.duration = 300 - elapsed;
        else
            f.duration = 120 - elapsed;
    }
    if (f.duration < 1)
        f.duration = 1;
    f.c = counter;
    f.c->value = f.duration;
    Field();
    return;
}
#endif
