#pragma pack(1)
#if RETAIL_ROUTINE == 0x4ca7f6
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
    TableRect *Init(int, int, int, int, int);
    void Crop(int vl, int vt, int vr, int vb)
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
    void Size(int vl, int vt, int vr, int vb)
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
struct Ink
{
    int data;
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
    virtual ~TablePort();
    virtual void v9();
    virtual Ink Color(int, int, int);
    int pad[1], w, h, more[4];
    TableRect box, clip;
    char space[30];
    unsigned short low : 3, keyed : 1, mode : 4, high : 8;
    char skip[116];
    Ink ink;
    Ink Key()
    {
        return ink;
    }
    void Set(int v)
    {
        ink.data = v;
        return;
    }
    int Keyed()
    {
        return keyed;
    }
    int Enable()
    {
        int a = keyed;
        keyed = 1;
        Raster(mode, -1);
        return a;
    }
    void Raster(int, int);
    void Keyed(int);
    void Blit(int, int, TablePort *, TableRect);
    TableRect Bounds()
    {
        return *(&box - 0);
    }
    TableRect Limit()
    {
        return *(&clip - 0);
    }
    void Reset()
    {
        TableRect a;
        a.Size(0, 0, w - 1, h - 1);
        clip = a;
        box = clip;
        return;
    }
    TableRect Restore(TableRect e)
    {
        TableRect a = clip;
        TableRect b, c, d;
        clip = *e.Intersect(&c, *b.Init(0, 0, w - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 1, h - 1, 1));
        box = *box.Intersect(&d, clip);
        return a;
    }
    TableRect RestoreInline(TableRect e)
    {
        TableRect a = clip;
        TableRect b, c, d;
        b.Size(0, 0, w - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 1, h - 1);
        clip = *e.Intersect(&c, b);
        box = *box.Intersect(&d, clip);
        return a;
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
struct MouseImage
{
    ~MouseImage();
    void Assign(MouseImage *);
    int Type()
    {
        return type;
    }
    int SW()
    {
        return sw;
    }
    int SH()
    {
        return sh;
    }
    int Same(MouseImage *q)
    {
        return spare == q->spare ? 1 : 0;
    }
    int type, pad, count, spare, dx, dy, w, h, period, pixels, mode;
    char gap[0x108];
    int timer, frame;
    TablePort *saved;
    int sw, sh, valid;
    void Draw(TablePort *p, int x, int y)
    {
        TableRect a;
        int b;
        Ink c;
        int d;
        if (pixels)
        {
            c = p->Key();
            d = p->Keyed();
            b = frame * w;
            if (b < 0)
                b = 0 - b;
            p->Set(p->Color(255, 0, 255).data);
            p->Keyed(1);
            a.Init(b, 0, b + w - 1, h - 1, 1);
            p->Blit(x - dx, y - dy, (TablePort *)spare, a);
            p->Keyed(d);
            p->Set(*(int *)&c);
        }
        return;
    }
    int Advance()
    {
        int a;
        if (mode || frame)
        {
            timer--;
            if (timer <= 0)
            {
                timer = period;
                a = frame;
                a++;
                if (count <= a)
                {
                    if (!mode)
                        a = 0;
                    else if (mode == 1)
                        a = 0;
                    else if (mode == 2)
                        a = 0 - count + 2;
                }
                frame = a;
                Field();
                return 1;
            }
        }
        return 0;
    }
    int Native()
    {
        return type == 129 ? 1 : 0;
    }
    int Active()
    {
        return type == 130 ? 1 : 0;
    }
    void Erase(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Size(0, 0, w - 1, h - 1);
            p->Blit(x - dx, y - dy, q, a);
        }
        return;
    }
    void Capture(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Crop(x - dx, y - dy, x - dx + w - 1, y - dy + h - 1);
            q->Blit(0, 0, p, a);
            valid = 1;
            return;
        }
        valid = 0;
        return;
    }
};
struct MouseScreen
{
    int pad[7];
    TablePort *port;
    TablePort *Screen()
    {
        return port;
    }
    int Lock();
    void Unlock();
};
extern "C"
{
    extern MouseScreen *mouseScreen;
    __declspec(dllimport) int __stdcall ShowCursor(int);
    __declspec(dllimport) void __stdcall Sleep(unsigned long);
    __declspec(dllimport) int __stdcall SetCursor(int);
    __declspec(dllimport) int __stdcall GetCursorPos(void *);
}
struct MouseView
{
    int pad;
    MouseImage *owned;
    int gap, hide, show, busy, animating, setting;
    TablePort *p;
    int more[4], visible;
    MouseImage img;
    struct Pos
    {
        int x, y;
    } pos;
    int release;
    void Change(MouseImage *);
};
void MouseView::Change(MouseImage *q)
{
    TableRect a;
    char b;
    TableRect c;
    a.l = a.t = a.r = a.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    if (!setting)
    {
        b = 1;
        setting = 1;
    }
    else
        b = 0;
    if (!q)
    {
        if (b)
            setting = 0;
        return;
    }
    Field();
    if (!q->type)
    {
        if (b)
            setting = 0;
        return;
    }
    if (img.Same(q))
    {
        if (b)
            setting = 0;
        return;
    }
    if (visible > 0)
    {
        show = 1;
        while (busy || animating)
            Sleep(1);
        Field();
        if (img.Native())
            ShowCursor(0);
        else
        {
            Field();
            if (img.Active() && img.valid)
            {
                if (mouseScreen->Lock())
                {
                    a = p->Bounds();
                    c = p->Limit();
                    p->Reset();
                    p->Clip(p->Limit());
                    img.Erase(p, img.saved, pos.x, pos.y);
                    p->RestoreInline(c);
                    p->Clip(a);
                }
                mouseScreen->Unlock();
                img.valid = 0;
            }
        }
        show = 0;
    }
    img.Assign(q);
    Field();
    if (img.type == 1 || (img.Type() == 129))
    {
        img.type = 129;
        Field();
        Field();
        SetCursor(img.pad);
        ShowCursor(1);
    }
    else
    {
        Field();
        if (img.type == 2 || (img.Type() == 130))
        {
            img.type = 130;
            Field();
            if (!img.saved || (q->w - 0 - 0 > img.SW()) || (img.SH() < q->h))
            {
                if (img.saved)
                    delete img.saved;
                Field();
                if (q->w - 0 - 0 > img.sw)
                {
                    img.sw = q->w;
                    Field();
                }
                Field();
                if (img.sh < q->h)
                {
                    img.sh = q->h;
                    Field();
                }
                img.saved = mouseScreen->Screen()->Make(img.sw, img.sh);
            }
            if (visible > 0)
            {
                show = 1;
                while (busy || animating)
                    Sleep(1);
                GetCursorPos(&pos);
                if (mouseScreen->Lock())
                {
                    a = p->Bounds();
                    c = p->Limit();
                    p->Reset();
                    p->Clip(p->Limit());
                    img.Capture(p, img.saved, pos.x, pos.y);
                    img.Draw(p, pos.x, pos.y);
                    p->Restore(c);
                    p->Clip(a);
                }
                mouseScreen->Unlock();
                show = 0;
            }
        }
    }
    if (owned && release)
    {
        delete owned;
        owned = 0;
        release = 1;
    }
    if (b)
        setting = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4cbd79
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
    TableRect *Init(int, int, int, int, int);
    void Size(int vl, int vt, int vr, int vb)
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
struct TablePort
{
    int pad[2], w, h, more[4];
    TableRect box, clip;
    void Blit(int, int, TablePort *, TableRect);
    TableRect Bounds()
    {
        return box;
    }
    TableRect Limit()
    {
        return clip;
    }
    void Reset()
    {
        TableRect a;
        a.Size(0, 0, w - 1, h - 1);
        clip = a;
        box = clip;
        return;
    }
    TableRect Restore(TableRect e)
    {
        TableRect a = clip;
        TableRect b, c, d;
        clip = *e.Intersect(&c, *b.Init(0, 0, w - 1, h - 1, 1));
        box = *box.Intersect(&d, clip);
        return a;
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
struct MouseImage
{
    ~MouseImage();
    void Assign(int);
    int type, pad, count, spare, dx, dy, w, h, period, pixels, mode;
    char gap[0x108];
    int timer, frame;
    TablePort *saved;
    int more[2], valid;
    void Draw(TablePort *, int, int);
    int Advance()
    {
        int a;
        if (mode || frame)
        {
            timer--;
            if (timer <= 0)
            {
                timer = period;
                a = frame;
                a++;
                if (count <= a)
                {
                    if (!mode)
                        a = 0;
                    else if (mode == 1)
                        a = 0;
                    else if (mode == 2)
                        a = 0 - count + 2;
                }
                frame = a;
                Field();
                return 1;
            }
        }
        return 0;
    }
    int Native()
    {
        return type == 129 ? 1 : 0;
    }
    int Active()
    {
        return type == 130 ? 1 : 0;
    }
    void Erase(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Size(0, 0, w - 1, h - 1);
            p->Blit(x - dx, y - dy, q, a);
        }
        return;
    }
    void Capture(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Init(x - dx, y - dy, x - dx + w - 1, y - dy + h - 1, 1);
            q->Blit(0, 0, p, a);
            valid = 1;
            return;
        }
        valid = 0;
        return;
    }
};
struct MouseScreen
{
    int Lock();
    void Unlock();
};
extern "C"
{
    extern MouseScreen *mouseScreen;
    __declspec(dllimport) int __stdcall ShowCursor(int);
    __declspec(dllimport) void __stdcall Sleep(unsigned long);
    __declspec(dllimport) int __stdcall SetCursor(int);
}
struct MouseView
{
    int pad;
    MouseImage *owned;
    int gap, hide, show, busy, animating, setting;
    TablePort *p;
    int more[4], visible;
    MouseImage img;
    struct Pos
    {
        int x, y;
    } pos;
    int release;
    void SetHandle(int handle);
};
void MouseView::SetHandle(int handle)
{
    TableRect a;
    char b;
    TableRect c;
    a.l = a.t = a.r = a.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    if (!setting)
    {
        setting = 1;
        b = 1;
    }
    else
        b = 0;
    if (visible > 0)
    {
        Field();
        if (img.Native())
            ShowCursor(0);
        else
        {
            Field();
            if (img.Active())
            {
                show = 1;
                while (busy || animating)
                    Sleep(1);
                if (mouseScreen->Lock())
                {
                    a = p->Bounds();
                    c = p->Limit();
                    p->Reset();
                    p->Clip(p->Limit());
                    img.Erase(p, img.saved, pos.x, pos.y);
                    p->Restore(c);
                    p->Clip(a);
                }
                mouseScreen->Unlock();
                img.valid = 0;
                show = 0;
            }
        }
        img.Assign(handle);
        img.type = 129;
        Field();
        SetCursor(handle);
        ShowCursor(1);
    }
    else
    {
        img.Assign(handle);
        img.type = 129;
        Field();
        SetCursor(handle);
    }
    if (owned && release)
    {
        delete owned;
        owned = 0;
        release = 1;
    }
    if (b)
        setting = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x430294
enum
{
    PieceByteX,
    PieceByteXHigh,
    PieceByteY,
    PieceByteYHigh,
    PieceByteState,
    PieceByteOrder
};
inline void Field()
{
    return;
}
struct PieceSprite
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual PieceSprite *Make(int, int, int *, char *);
    int unused, w, h, depth;
};
struct PieceArchive
{
    char pad[48];
    PieceArchive(char *, char *, int);
    ~PieceArchive();
    PieceSprite *Read(int, int);
};
struct PieceSetup
{
    int id;
    char *file;
    int extra;
    char *pattern, *layout, *coords;
    char pad[5], frames, gap[4], kind, more[11], options, tail[71];
};
struct PieceFiles
{
    void *Open(char *, int);
    int Unpack(void *, char *, char **);
    void Close(void *);
};
struct PieceBoard;
struct PieceScreen
{
    int pad[7];
    PieceSprite *port;
    void Attach(PieceBoard *, int);
    void Timer(PieceBoard *, int, int);
};
extern "C"
{
    extern PieceSetup pieceSetup[];
    extern PieceFiles *pieceFiles;
    extern PieceScreen *pieceScreen;
    int boxMagnitude(int);
    int sprintf(char *, const char *, ...);
}
struct PieceRect
{
    int l, t, r, b;
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 < vb)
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
struct PiecePos
{
    short x, y;
    char state, order;
};
struct PiecePair
{
    short x, y;
};
struct PiecePoint
{
    int x, y;
    void Set(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct BoardItem
{
    int id;
    PieceSprite *current;
    PieceRect box;
    PiecePoint pos;
    char index, state, kind, order, amount, flags;
    PieceSprite *sprites[2];
    char count, frame, seq[10];
};
struct PieceBoard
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
    virtual void Show();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void Position(int, int);
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void InitItem(BoardItem *);
    virtual void v57();
    virtual void v58();
    virtual PieceSprite *Sprite(int, int, int);
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void Refresh();
    int unused[4];
    PieceRect bounds;
    char pad[225];
    PieceSprite *port, *work;
    char gap[12];
    int count, extra, type;
    int *rows;
    char *data;
    char gap2[15];
    PiecePair pairs[256];
    int pairCount, more[2];
    BoardItem items[50];
    int head, tail, saved, spare;
    short *layout;
    char *start, *end;
    char gap3[16];
    PieceBoard *parent;
    char loaded, gap4[12];
    int total;
    PieceSprite *images[1];
    void Link(BoardItem *);
    void Reset(BoardItem *, int, int);
    void Finish();
    void Init();
};
void PieceBoard::Init()
{
    PiecePos *a;
    BoardItem *b, *c;
    PieceSetup *d;
    void *e;
    char *f;
    int g, h;
    char i[16];
    int j, k;
    PieceSprite *l;
    int m, n, o;
    {
        int y;
        Field();
        Field();
        Field();
        Field();
        k = (pieceScreen->port->h - (boxMagnitude(bounds.b - bounds.t) + 1)) / 2;
        if (parent && k)
        {
            Field();
            Field();
            if (parent->bounds.b >= k)
            {
                Field();
                Field();
                k = parent->bounds.b + 1;
            }
        }
        Field();
        Field();
        Field();
        Field();
        Position((pieceScreen->port->w - (boxMagnitude(bounds.r - bounds.l) + 1)) / 2, k);
        d = &pieceSetup[type];
        e = pieceFiles->Open(d->file, 0);
        f = (char *)pairs;
        pairCount = pieceFiles->Unpack(e, d->coords, &f) / 4;
        if (!*layout)
        {
            f = (char *)(layout + 1);
            pieceFiles->Unpack(e, d->layout, &f);
            start = (char *)((count - 0 - 0 - 0) + (PiecePos *)((char *)layout + 2));
            end = start + 4;
            if (d->kind)
                loaded = 1;
        }
        h = 0;
        j = 0;
        o = 0;
        for (k = 0; k < total; k++)
        {
            sprintf(i, d->pattern, o++);
            {
                PieceArchive pack(d->file, i, 0);
                Field();
                Field();
                l = pack.Read(2, pieceScreen->port->depth);
                images[k] = l;
            }
            g = l->w;
            Field();
            y = l->h;
            Field();
            h = (y)*g > h ? (y)*g : h;
            j = (g < y ? y : g) > j ? (g < y ? y : g) : j;
        }
        pieceFiles->Close(e);
        a = (PiecePos *)(layout + 1);
        b = items;
        for (k = 0; k < count; k++)
        {
            for (m = 0; m < d->frames; m++)
            {
                b->sprites[m] = Sprite(k, d->frames, m);
                b->seq[m] = m;
            }
            b->id = k;
            b->current = b->sprites[0];
            b->frame = 0;
            b->count = d->frames;
            b->kind = d->kind;
            Field();
            Field();
            {
                PieceRect rect;
                rect.Size(a->x, a->y, b->current->w + a->x - 1, b->current->h + a->y - 1);
                b->box = rect;
            }
            b->state = a->state;
            b->order = a->order;
            b->amount = 100;
            b->flags = d->options;
            if (b->flags & 2)
                InitItem(b);
            else
            {
                PiecePoint pos;
                pos.Set(pairs[k].x, pairs[k].y);
                b->pos = pos;
                b->index = k;
            }
            b++;
            a++;
        }
        rows = new int[j];
        Field();
        data = new char[((port->depth + 7) >> 3) * h];
        work = port->Make(0, 0, rows, data);
        head = 0;
        tail = 0;
        for (k = 0; k < count; k++)
        {
            c = &items[count - 1];
            for (b = items; b <= c; b++)
                if (b->order == k)
                {
                    break;
                }
            Link(b);
            n = b->state;
            b->state = 0;
            Reset(b, n, 0);
        }
        saved = head;
        Finish();
        Refresh();
        pieceScreen->Attach(this, 1);
        Show();
        pieceScreen->Timer(this, 101, 1000);
        pieceScreen->Timer(this, 231, 100);
    }
}
#endif

#if RETAIL_ROUTINE == 0x42ac84
inline void Field()
{
    return;
}
struct ReplyRect
{
    int l, t, r, b;
    void Top(int v)
    {
        t = v;
        return;
    }
    void Bottom(int v)
    {
        b = v;
        return;
    }
    void Extent(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 > vl)
            {
                l = vl - 0;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 > vt)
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
            l = vl - 0;
            r = vr;
            t = vt;
            b = vb;
        }
        return;
    }
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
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
    void SizeX(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 - 0 - 0 - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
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
    void SizeY(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 - 0 - 0 - 0 > vt)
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
struct ReplyText
{
    char text[81], id;
};
struct ReplyFont
{
    int Width(char *);
};
struct ReplyPort
{
    int pad[2], width;
};
struct ReplyScreen
{
    int pad[7];
    ReplyPort *port;
};
struct ReplyPrefs
{
    char pad[388];
    int flags;
};
struct ReplyControl
{
    void Enable(int);
};
extern "C"
{
    extern ReplyScreen *replyScreen;
    extern int replyInset;
    extern ReplyControl *replyControl;
    extern ReplyPrefs *replyPrefs;
    char *strcpy(char *, const char *);
}
struct ReplyBox
{
    char pad[20];
    ReplyRect box;
    char space[96];
    ReplyText lines[5];
    int spare;
    ReplyPort *icon;
    int more;
    ReplyFont *font;
    ReplyRect areas[5];
    char gap[16];
    int count, width, height;
    void Set(ReplyRect a)
    {
        box = a;
        return;
    }
    void Append(char *, char);
};
void ReplyBox::Append(char *text, char id)
{
    ReplyRect a;
    int b;
    if (count < 5 && text && *text)
    {
        strcpy(lines[count].text, text);
        lines[count].id = id;
        Field();
        b = ((icon - 0 - 0 - 0)->width + 2 * replyInset - 0 - 0) + font->Width(text) + 13;
        if (width < b)
            width = b;
        count += 1;
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        a.Extent(replyScreen->port->width - 2 - width, box.t, replyScreen->port->width - 2,
                 count * height + box.t + 2 * replyInset);
        Field();
        if (replyPrefs->flags & 1)
        {
            Field();
            if (!(replyPrefs->flags & 128))
            {
                a.Top(480 - (count * height + replyInset * 2));
                switch (count)
                {
                case 1:
                    Field();
                    a.Bottom(((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + 2 * replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[0].Size(a.l + replyInset, a.t + replyInset, a.r - replyInset,
                                  ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset);
                    break;
                case 2:
                    Field();
                    a.Bottom(((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + 2 * replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[0].SizeX(a.l + replyInset, a.t + replyInset, a.r - replyInset,
                                   ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[1].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + replyInset);
                    break;
                case 3:
                    a.b = 480;
                    Field();
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[0].Size(a.l + replyInset, a.t + replyInset, a.r - replyInset,
                                  ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[1].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[2].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 3 + replyInset);
                    break;
                case 4:
                    a.b = 480;
                    Field();
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[0].Size(a.l + replyInset, a.t + replyInset, a.r - replyInset,
                                  ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[1].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[2].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 3 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[3].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 3 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 4 + replyInset);
                    replyControl->Enable(1);
                    break;
                case 5:
                    a.b = 480;
                    Field();
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[0].Size(a.l + replyInset, a.t + replyInset, a.r - replyInset,
                                  ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[1].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 1 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[2].SizeY(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 2 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 3 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[3].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 3 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 4 + replyInset);
                    Field();
                    Field();
                    Field();
                    Field();
                    areas[4].Size(
                        a.l + replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 4 + replyInset,
                        a.r - replyInset, ((ReplyRect *)((char *)&a + 0 + 0 + 0))->t + height * 5 + replyInset);
                    replyControl->Enable(1);
                    break;
                }
            }
        }
        Set(a);
    }
    return;
}
#endif
