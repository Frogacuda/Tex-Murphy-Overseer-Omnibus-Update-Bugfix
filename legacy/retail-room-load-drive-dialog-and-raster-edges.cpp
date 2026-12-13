#pragma pack(1)
#if RETAIL_ROUTINE == 0x47345a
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
struct DigitFont
{
    int Width(char *);
};
struct DigitPort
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
    char gap[84];
    int mode, skip[2];
    DigitFont *font;
    void Box(Rect);
    void Text(int, int, char *);
};
struct DigitUI
{
    DigitPort *Begin(int);
    void End();
};
struct DigitButton
{
    char gap[20];
    int x, y;
};
struct Digits
{
    signed char digit[8];
};
extern "C"
{
    extern DigitUI *digitUI;
    extern char digitFmt[];
    int sprintf(char *, const char *, ...);
    int boxMagnitude(int);
    int memcmp(const void *, const void *, unsigned);
    void *memcpy(void *, const void *, unsigned);
}
struct DigitPanel
{
    char gap[406];
    DigitFont *font;
    char more[833];
    Digits now, old;
    DigitButton *Child(int);
    void Render();
};
void DigitPanel::Render()
{
    Rect a;
    char b[16];
    DigitPort *c;
    int d, e;
    signed char f, g;
    DigitButton *h;
    DigitFont *i;
    int j, k;
    Rect l;
    int m;
    struct
    {
        int mode3, mode2, mode1, x;
        DigitFont *font;
        int y, r, b;
    } n;
    a.l = a.t = a.r = a.b = 0;
    Field();
    if (!memcmp(&now, &old, 8))
        return;
    c = digitUI->Begin(0);
    Field();
    i = c->font;
    n.font = font;
    c->font = n.font;
    Field();
    for (e = 0; e < 8; e++)
    {
        g = now.digit[e];
        f = old.digit[e];
        if (f - 0 != g)
        {
            h = Child(e + 2210);
            Field();
            Field();
            n.x = h->x + 1;
            a.l = n.x;
            Field();
            Field();
            n.r = a.l + 25;
            a.r = n.r;
            Field();
            Field();
            Field();
            n.y = h->y + 37;
            a.t = n.y;
            Field();
            Field();
            n.b = a.t + 17;
            a.b = n.b;
            Field();
            switch (g)
            {
            case -2:
                n.mode1 = c->mode;
                c->mode = 1;
                Field();
                c->Color(&j, 0, 0, 0);
                c->Box(a);
                break;
            default:
                n.mode2 = c->mode;
                c->mode = 1;
                Field();
                c->Color(&k, 0, 0, 0);
                {
                    Rect inside;
                    struct
                    {
                        int l, t, r, b;
                    } z;
                    z.b = a.b - 1;
                    z.r = a.r - 1;
                    z.t = a.t + 1;
                    z.l = a.l + 1;
                    inside.Set(z.l - 0, z.t - 0, z.r, z.b);
                    l = inside;
                    Field();
                }
                c->Box(l);
                c->Color(&m, 0, 192, 0);
                if (g >= 0)
                {
                    sprintf(b, digitFmt, g);
                    Field();
                    Field();
                    Field();
                    d = a.l + (boxMagnitude(a.r - a.l) + 1 - c->font->Width(b)) / 2;
                    Field();
                    c->Text(d, a.t + 2, b);
                }
                n.mode3 = c->mode;
                c->mode = 0;
                Field();
                c->Box(a);
            }
        }
    }
    digitUI->End();
    memcpy(&old, &now, 8);
    c->font = i;
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49b822
inline void Field()
{
    return;
}
struct ImagePoint
{
    int x, y;
    ImagePoint()
    {
        x = y = 0;
        return;
    }
    ImagePoint(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct ImageRect
{
    int l, t, r, b;
    ImageRect()
    {
        l = t = r = b = 0;
        return;
    }
    ImageRect(int a, int c, int d, int e, int normalize = 1)
    {
        if (normalize)
        {
            if (d > a)
            {
                l = a;
                r = d;
            }
            else
            {
                l = d;
                r = a;
            }
            if (e > c)
            {
                t = c;
                b = e;
            }
            else
            {
                t = e;
                b = c;
            }
        }
        else
        {
            l = a;
            r = d;
            t = c;
            b = e;
        }
        return;
    }
};
extern "C"
{
    extern char imageFirst, imageSecond;
    void initImageTables();
}
struct ImageCanvas
{
    virtual void Draw();
    int id, w, h, bits, pitch;
    ImagePoint origin;
    ImageRect box, clip;
    unsigned flags;
    int pixels, *handle, x, y, unused, solid;
    short mask, style;
    int unused2, font, other, depth, pad, key, pad2, context, owner, driver, pad3, resource, index, palette, alpha,
        pad4[2], sx, tx, dx, sy, ty, dy, ex, ey, first, second, pad5[2], color, pad6, fraction, whole, offset;
    void Init();
    ImageCanvas(int, int, int, int);
};
ImageCanvas::ImageCanvas(int width, int height, int depthBits, int address)
{
    int *a;
    int b, c, d;
    b = ((depthBits + 1) >> 3) * width;
    context = 0;
    id = 0;
    font = 0;
    other = 0;
    first = imageFirst;
    second = imageSecond;
    w = width;
    h = height;
    clip = ImageRect(0, 0, width - 1, height - 1);
    bits = depthBits;
    pitch = b;
    if (depthBits == 1)
        b = width;
    pixels = address;
    handle = new int[w > h ? w : h];
    for (c = 0, a = handle, d = 0; c < h; c++, a++, d += b)
        *a = d;
    index = -1;
    x = y = 0;
    alpha = 0;
    sx = 65536;
    sy = 65536;
    dx = sx;
    dy = sy;
    tx = 0;
    ty = 0;
    ex = -1;
    ey = -1;
    offset = 0;
    fraction = 0;
    whole = 1;
    unused2 = 0;
    depth = 0;
    color = 0;
    solid = 0;
    mask = -1;
    Field();
    Field();
    box = ImageRect(0, 0, w - 1, h - 1, 0);
    origin = ImagePoint(0, 0);
    style = 0;
    owner = 0;
    driver = 0;
    Field();
    initImageTables();
    Init();
    key = 0;
    flags = *(int *)&flags | 1;
    flags &= ~2;
    flags &= ~4;
    flags &= ~8;
    palette = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x5015a5
struct MapUV
{
    float u, v;
};
struct UVFace
{
    short n;
    unsigned short start;
    short pad, id;
    int tag;
};
struct UVModel
{
    int pad[2];
    MapUV *uv;
    int unused, count;
    UVFace *faces;
};
struct UVWorld
{
    int pad[5];
    MapUV *uv;
    int gap[2], count;
    UVFace *faces;
};
struct UVImage
{
    int w, h, more[7];
};
struct UVRef
{
    int count, index, ids[3];
};
struct UVSet
{
    char pad[52];
    MapUV *scale;
    int more[2], fixed, moving, skip[4], count, rest[8];
    UVModel **models;
    int blank;
    UVImage *images;
    int tmp;
    UVRef *refs;
    int gap[9];
    UVWorld *world;
    void Square();
};
void UVSet::Square()
{
    MapUV *a;
    UVModel *b;
    UVImage *c;
    int d, e, f, g;
    UVModel *h;
    UVFace *i;
    int j;
    if (!scale)
        scale = new MapUV[count];
    for (e = 0; e < count; e++)
    {
        j = refs[e].ids[refs[e].index];
        c = &images[j];
        d = c->h > c->w ? c->h : c->w;
        scale[e].u = (float)c->w / d;
        scale[e].v = (float)c->h / d;
        c->w = d;
        c->h = d;
        for (f = 1; f < refs[e].count; f++)
        {
            j = refs[e].index + f;
            c = &images[j];
            d = c->h > c->w ? c->h : c->w;
            c->w = d;
            c->h = d;
        }
    }
    i = world->faces;
    for (e = 0; e < world->count; e++, i++)
    {
        f = i->id;
        a = &world->uv[i->start];
        for (g = 0; g < i->n; g++, a++)
        {
            a->u *= scale[f].u;
            a->v *= scale[f].v;
        }
    }
    for (e = 0; e < fixed; e++)
    {
        b = models[e];
        i = b->faces;
        for (f = 0; f < b->count; f++)
        {
            a = &b->uv[i->start];
            j = i->id;
            for (g = 0; g < i->n; g++)
            {
                a->u *= scale[j].u;
                a->v *= scale[j].v;
                a++;
            }
            i++;
        }
    }
    for (e = 0; e < moving; e++)
    {
        h = models[fixed + e];
        i = h->faces;
        for (f = 0; f < h->count; f++)
        {
            a = &h->uv[i->start];
            j = i->id;
            for (g = 0; g < i->n; g++)
            {
                a->u *= scale[j].u;
                a->v *= scale[j].v;
                a++;
            }
            i++;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x462923
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Grow()
    {
        l -= 2;
        t -= 2;
        r += 2;
        b += 2;
        return *this;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
struct SlotPort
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
    virtual int *RGB(int *, int, int, int);
    char pad[64];
    int pixels;
    char gap[16];
    int mode;
    short unused;
    unsigned short low : 3, key : 1, blend : 4;
    char rest[48];
    int ink, palette;
    char more[60];
    int mask;
    void Mode(int, int);
    void Copy(int, int, SlotPort *, Rect);
    void Blit(int, int, SlotPort *);
    void Box(Rect);
};
struct SlotArt
{
    short id;
    int pixels, palette;
};
struct SlotState
{
    short id;
    char show;
};
struct SlotArea
{
    short edge[4];
};
extern "C"
{
    extern char slotFlags[];
    extern int slotFill, slotBorder;
}
struct SlotPage
{
    int unused;
    SlotPort *art, *tile, *back, *front;
    int pad[3];
    SlotState slots[30];
    SlotArea areas[30];
    char gap[436];
    short selected;
    SlotArt *Find(int);
    void Paint(int, int);
};
void SlotPage::Paint(int pos, int id)
{
    SlotArt *a;
    char b;
    Rect c;
    short *d;
    SlotState *e;
    int f, g, h, i;
    Rect j;
    int k;
    struct
    {
        SlotPort *key;
        int old;
        SlotPort *dst2;
        int m2;
        SlotPort *dst1;
        int m1;
        SlotPort *port5;
        int value5;
        SlotPort *port4;
        int value4;
        SlotPort *port3;
        int value3;
        SlotPort *port2;
        int value2;
        SlotPort *port1;
        int value1;
    } l;
    if (id >= 0 && selected == id)
        id = -2;
    Field();
    if (slotFlags[id] & 4)
        b = 0;
    else
        b = 1;
    e = &slots[pos];
    if (e->id == id && e->show == b)
        return;
    d = areas[pos].edge;
    f = *d++;
    h = *d++;
    g = *d++;
    i = *d;
    c.Set(f, h, g - 0, i - 0);
    e->show = 0;
    if (id == -1)
    {
        c.l -= 2;
        c.t -= 2;
        c.r += 2;
        c.b += 2;
        j = c;
        Field();
        front->Copy(f - 2, h - 2, back, c);
        e->id = -1;
        return;
    }
    l.value1 = *front->RGB(&k, 252, 0, 252);
    l.port1 = front;
    l.port1->mask = l.value1;
    Field();
    l.key = front;
    l.old = l.key->key;
    l.key->key = 1;
    l.key->Mode(l.key->blend, -1);
    Field();
    if (e->id == -1)
        front->Blit(f - 2, h - 2, tile);
    else
    {
        l.dst1 = front;
        l.m1 = l.dst1->mode;
        l.dst1->mode = 1;
        Field();
        l.value2 = slotFill;
        l.port2 = front;
        l.port2->ink = l.value2;
        Field();
        front->Box(c);
    }
    if (id >= 0)
    {
        a = Find(id);
        if (a)
        {
            l.value3 = a->pixels;
            l.port3 = art;
            l.port3->pixels = l.value3;
            Field();
            l.value4 = a->palette;
            l.port4 = art;
            l.port4->palette = l.value4;
            Field();
            front->Blit(f, h, art);
            if (b)
            {
                l.dst2 = front;
                l.m2 = l.dst2->mode;
                l.dst2->mode = 0;
                Field();
                l.value5 = slotBorder;
                l.port5 = front;
                l.port5->ink = l.value5;
                Field();
                front->Box(c);
                e->show = 1;
            }
        }
    }
    e->id = id;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43a00e
inline void Field()
{
    return;
}
struct LayerRect
{
    int l, t, r, b;
};
struct LayerPort
{
    int unused[2], w, h, pad[4];
    LayerRect box;
    void Copy(int, int, LayerPort *, LayerRect);
    void Scale(LayerRect, LayerPort *, LayerRect);
};
struct LayerChild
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
    virtual void Paint(int);
    char pad[56];
    LayerChild *next;
};
struct LayerRoot
{
    char pad[20];
    LayerRect box;
};
struct LayerUI
{
    int pad;
    LayerRoot *root;
    LayerPort *Begin(void *);
    void End();
};
extern "C"
{
    extern LayerUI *layerUI;
    void layerPrepare(LayerPort *);
    int boxMagnitude(int);
}
struct Layer
{
    char gap[52];
    LayerChild *head;
    char pad[80];
    LayerPort *image;
    int tmp, type, active, unused, width, more[4], x, y, skip[6];
    LayerRect box;
    void Paint(int);
};
void Layer::Paint(int msg)
{
    LayerChild *a;
    LayerPort *b;
    LayerRect c, d, e;
    LayerPort *f;
    LayerRect g;
    int h, i;
    LayerPort *j;
    LayerRect k;
    struct
    {
        LayerPort *p;
        LayerRoot *root;
        int left, bottom, top, right, height, width;
        LayerPort *q;
        int x;
    } l;
    if (msg)
    {
        switch (type)
        {
        case 5:
        case 6:
        case 7:
            e.l = e.t = e.r = e.b = 0;
            Field();
            c.l = c.t = c.r = c.b = 0;
            Field();
            Field();
            l.root = layerUI->root;
            d = l.root->box;
            Field();
            e.l = 0;
            Field();
            Field();
            l.width = image->w;
            e.r = l.width;
            Field();
            e.t = 0;
            Field();
            Field();
            l.height = image->h;
            e.b = l.height;
            Field();
            c.l = 0;
            Field();
            Field();
            l.right = image->w;
            c.r = l.right;
            Field();
            Field();
            l.top = box.t;
            c.t = l.top;
            Field();
            Field();
            l.bottom = box.b;
            c.b = l.bottom;
            Field();
            b = layerUI->Begin(this);
            layerPrepare(b);
            b->Scale(c, image, e);
            layerUI->End();
            break;
        case 3:
            Field();
            if (!active)
            {
                f = layerUI->Begin(this);
                layerPrepare(f);
                l.p = image;
                g = l.p->box;
                Field();
                Field();
                l.left = boxMagnitude(g.r - g.l) - 5;
                g.l = l.left;
                Field();
                i = x;
                Field();
                h = y;
                Field();
                f->Copy(i, h, image, g);
                layerUI->End();
                return;
            }
        case 9:
            j = layerUI->Begin(this);
            layerPrepare(j);
            l.q = image;
            k = l.q->box;
            Field();
            Field();
            l.x = boxMagnitude(k.r - k.l) + 1 - width;
            k.l = l.x;
            Field();
            Field();
            Field();
            j->Copy(box.l, box.t, image, k);
            layerUI->End();
            break;
        default:
            return;
        }
        Field();
        a = head;
        while (a)
        {
            a->Paint(msg);
            Field();
            a = a->next;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47d416
inline void Field()
{
    return;
}
struct RoomData
{
    char pad[842];
    short a[200], b[200], c[200], d[200];
    int Read(char *, char *);
    short *Start(short *);
    short *Items(short *);
    short *Events(short *);
    short *End(short *);
};
struct RoomScene
{
    char pad[280];
    int loaded;
    int Ready()
    {
        if (loaded)
            return 1;
        else
            return 0;
    }
    void Resume();
    void Close();
    int Open(char *, int, int);
};
struct RoomPrompt
{
    void Ask(char *, char *, int);
};
struct RoomUI
{
    int pad;
    RoomPrompt *prompt;
};
struct RoomText
{
    char *Get(int);
};
struct RoomAudio
{
    void Stop();
};
extern "C"
{
    extern RoomData *roomData;
    extern RoomScene *roomScene;
    extern RoomAudio roomAudio;
    extern RoomUI *roomUI;
    extern RoomText *roomText;
    extern short roomNo;
    extern char roomState, roomList[], roomPattern[], testList[], testFile[];
    char *strcpy(char *, const char *);
    char *strchr(const char *, int);
    int roomName(int, int, char *);
    void roomShutdown();
    __declspec(dllimport) void __stdcall ExitProcess(int);
}
struct RoomLoader
{
    int unused, last;
    int Load(int, char, short *);
};
int RoomLoader::Load(int id, char flag, short *ptr)
{
    int a;
    char *b;
    int c;
    char d[16];
    short *e;
    int f, g;
    char *h, i[80];
    int j;
    short *k, *l;
    struct
    {
        short *p3, *p2, *p1, *p0;
    } m;
    struct
    {
        RoomData *p3;
        int v3;
        RoomData *p2;
        int v2;
        RoomData *p1;
        int v1;
        RoomData *p0;
        int v0;
    } o;
    roomNo = id;
    Field();
    roomState = flag;
    Field();
    e = ptr;
    while (*(k = e++) != -1)
    {
    }
    while (*(l = e++) != -1)
    {
    }
    c = *e++;
    if (id)
    {
        b = roomList;
        strcpy(d, roomPattern);
        d[1] = c / 10 + 48;
        d[2] = c % 10 + 48;
    }
    else
    {
        b = testList;
        strcpy(d, testFile);
    }
    if (!roomData->Read(b, d))
        return 0;
    a = *e++;
    e = roomData->Start(e);
    for (g = 0;; g++)
    {
        m.p0 = e++;
        o.v0 = *m.p0;
        o.p0 = roomData;
        o.p0->c[g] = o.v0;
        Field();
        if ((short)o.v0 == -1)
            break;
        m.p1 = e++;
        o.v1 = *m.p1;
        o.p1 = roomData;
        o.p1->d[g] = o.v1;
        Field();
    }
    for (g = 0;; g++)
    {
        m.p2 = e++;
        o.v2 = *m.p2;
        o.p2 = roomData;
        o.p2->a[g] = o.v2;
        Field();
        if ((short)o.v2 == -1)
            break;
        m.p3 = e++;
        o.v3 = *m.p3;
        o.p3 = roomData;
        o.p3->b[g] = o.v3;
        Field();
    }
    e = roomData->Items(e);
    e = roomData->Events(e);
    e = roomData->End(e);
    f = *e++;
    if (id)
    {
        if (last == id && roomScene->Ready() == 1)
            roomScene->Resume();
        else if (roomName(a, 0, i))
        {
            h = strchr(i, 46);
            *h = 0;
            roomScene->Close();
            j = roomScene->Open(i, id, f);
            if (j)
            {
                roomAudio.Stop();
                Field();
                roomUI->prompt->Ask(roomText->Get(16016), roomText->Get(16015), 2);
                roomShutdown();
                ExitProcess(-1);
            }
        }
        else
            return 0;
    }
    last = id;
    roomNo = id;
    Field();
    roomState = flag;
    Field();
    last = id;
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x42f8e3
inline void Field()
{
    return;
}
struct LampXY
{
    int x, y;
};
struct Rect
{
    int l, t, r, b;
    void Top(int y)
    {
        t = y;
        return;
    }
    Rect Add(LampXY p)
    {
        LampXY q = p;
        l += q.x;
        t += q.y;
        r += q.x;
        b += q.y;
        return *this;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb > vt)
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
struct PanelPort
{
    void Scale(Rect, PanelPort *, Rect);
    void Copy(int, int, PanelPort *, Rect);
    void Blit(int, int, PanelPort *);
};
struct PanelItem
{
    int id;
    PanelPort *image;
    Rect box;
    char gap[12], scale, flags;
};
struct PanelUI
{
    PanelPort *Begin(int);
    void End();
};
extern "C"
{
    extern PanelUI *panelUI;
    int boxMagnitude(int);
}
struct ScaledPanel
{
    char gap[20];
    int x, y;
    void Draw(PanelItem *, PanelPort *, int);
};
void ScaledPanel::Draw(PanelItem *p, PanelPort *d, int flags)
{
    PanelPort *a;
    Rect b, c;
    LampXY e;
    Rect f;
    int g, h;
    LampXY i;
    int j, k, l, m;
    if (p->scale == 100)
    {
        Field();
        Field();
        d->Blit(p->box.l, p->box.t, p->image);
        if (flags & 1)
        {
            a = panelUI->Begin(0);
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            a->Copy((x - 0 - 0) + p->box.l, (y - 0 - 0) + p->box.t, d, p->box);
            panelUI->End();
        }
    }
    else
    {
        Field();
        Field();
        g = p->box.t;
        h = p->box.l;
        e.x = h;
        e.y = g;
        Field();
        Field();
        Field();
        j = (boxMagnitude(p->box.b - p->box.t) + 1) * p->scale / 100 - 1;
        k = (boxMagnitude(p->box.r - p->box.l) + 1) * p->scale / 100 - 1;
        b.Set(0, 0, k, j);
        Field();
        Field();
        l = boxMagnitude(p->box.b - p->box.t);
        m = boxMagnitude(p->box.r - p->box.l);
        c.Set(0, 0, m, l);
        Field();
        if (b.r < 0)
        {
            b.r = 0;
            Field();
        }
        Field();
        if (b.b < 0)
        {
            b.b = 0;
            Field();
        }
        if (p->flags & 8)
        {
            Field();
            Field();
            e.y += (boxMagnitude(p->box.b - p->box.t) + 1) - (boxMagnitude(b.b - b.t) + 1);
        }
        else
        {
            Field();
            Field();
            e.y += ((boxMagnitude(p->box.b - p->box.t) + 1) - (boxMagnitude(b.b - b.t) + 1)) / 2;
        }
        Field();
        Field();
        e.x += ((boxMagnitude(p->box.r - p->box.l) + 1) - (boxMagnitude(b.r - b.l) + 1)) / 2;
        i = e;
        b.l += i.x;
        b.t += i.y;
        b.r += i.x;
        b.b += i.y;
        f = b;
        Field();
        d->Scale(b, p->image, c);
        if (flags & 1)
        {
            a = panelUI->Begin(0);
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            a->Copy(x + b.l, y + b.t, d, b);
            panelUI->End();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4aa31b
struct EdgeWide
{
    int lo, hi;
};
struct EdgeVertex
{
    int x, y, value[4];
};
struct GradientEdge
{
    int x, step, increment, dx, dy, error, delta[4], value[4], adjust[4];
};
extern "C"
{
    int edgeRow(int);
    int edgeRound(int);
    __int64 MultiplyWide(int, int);
    __int64 DivideWithRemainder(int, int);
    void AddWide(EdgeWide *, EdgeWide *);
    void edgeSub(EdgeWide *, EdgeWide *);
    int DivideWide(EdgeWide *, int);
    int edgeFloor(int);
    int edgeLow(EdgeWide *);
    int edgeMul(int, int);
    extern int gradientX[4], gradientY[4];
    int SetupGradient(GradientEdge *p, EdgeVertex *s, EdgeVertex *t, int flags)
    {
        EdgeWide a, b;
        int c, d, e;
        __int64 f, g, h, i;
        int j[13];
        c = edgeRow(t->y) - edgeRow(s->y);
        p->dy = t->y - s->y;
        if (c && p->dy >= 256)
        {
            p->dx = t->x - s->x;
            e = edgeRound(s->y) - s->y;
            f = MultiplyWide(p->dx, e);
            a = *(EdgeWide *)&f;
            g = MultiplyWide(p->dy, s->x + 65536);
            b = *(EdgeWide *)&g;
            AddWide(&a, &b);
            b.hi = 0;
            b.lo = 1;
            edgeSub(&a, &b);
            p->x = edgeFloor(DivideWide(&a, p->dy));
            h = MultiplyWide(p->x, p->dy);
            b = *(EdgeWide *)&h;
            edgeSub(&a, &b);
            p->error = edgeLow(&a);
            i = DivideWithRemainder(p->dx, p->dy);
            b = *(EdgeWide *)&i;
            p->step = b.lo << 16;
            p->dx = b.hi;
            p->increment = 65536;
            d = p->x - s->x;
            if ((flags & 1) || (flags & 4))
            {
                p->value[0] = edgeMul(e, gradientY[0]) + edgeMul(d, gradientX[0]) + s->value[0];
                p->delta[0] = gradientY[0] + edgeMul(p->step, gradientX[0]);
                if (p->increment >= 0)
                    p->adjust[0] = gradientX[0];
                else
                    p->adjust[0] = -gradientX[0];
            }
            if (flags & 4)
            {
                p->value[1] = edgeMul(e, gradientY[1]) + edgeMul(d, gradientX[1]) + s->value[1];
                if (p->value[1] < 0)
                    p->value[1] = 0;
                p->delta[1] = gradientY[1] + edgeMul(p->step, gradientX[1]);
                if (p->increment >= 0)
                    p->adjust[1] = gradientX[1];
                else
                    p->adjust[1] = -gradientX[1];
                p->value[2] = edgeMul(e, gradientY[2]) + edgeMul(d, gradientX[2]) + s->value[2];
                if (p->value[2] < 0)
                    p->value[2] = 0;
                p->delta[2] = gradientY[2] + edgeMul(p->step, gradientX[2]);
                if (p->increment >= 0)
                    p->adjust[2] = gradientX[2];
                else
                    p->adjust[2] = -gradientX[2];
            }
            if (flags & 2)
            {
                p->value[3] = edgeMul(e, gradientY[3]) + edgeMul(d, gradientX[3]) + s->value[3];
                p->delta[3] = gradientY[3] + edgeMul(p->step, gradientX[3]);
                if (p->increment >= 0)
                    p->adjust[3] = gradientX[3];
                else
                    p->adjust[3] = -gradientX[3];
            }
            return edgeRow(t->y);
        }
        else
            return -1;
    }
}
#endif

#if RETAIL_ROUTINE == 0x417d40
inline void Field()
{
    return;
}
struct LampFont
{
    unsigned Width(char *);
};
struct LampPoint
{
    int x, y;
};
struct LampColor
{
    int value;
    LampColor();
};
struct LampPort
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
    virtual LampColor Color(int, int, int);
    int pad[18], x, y, gap[5];
    LampFont *font;
    void Font(LampFont *f)
    {
        font = f;
        return;
    }
    LampPoint Move(int u, int v)
    {
        LampPoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    void Text(char *, int);
};
struct LampBase
{
    virtual ~LampBase();
    LampBase(int);
    char pad[253];
    LampPort *back, *front;
    char gap[0x10bc - 0x109];
    int height;
    char rest[0x120b - 0x10c0];
};
struct LampScreen
{
    int pad[2], width;
};
struct LampUI
{
    int pad[7];
    LampScreen *screen;
};
struct LampFiles
{
    LampFont *Font(char *, char *);
    void Get(int, char *, int);
};
struct LampStyle
{
    char pad[19];
    short height;
};
struct LampTimer
{
    char pad[140];
    LampStyle *style;
    char gap[38];
    LampTimer(LampBase *, int);
};
extern "C"
{
    extern LampUI *lampUI;
    extern LampFiles *lampFiles;
    extern char lampFace[], lampFile[];
    void *memset(void *, int, unsigned);
    void *memcpy(void *, const void *, unsigned);
}
struct LampPuzzle : LampBase
{
    int slots[8];
    char states[8], used[8];
    int id;
    char name[15], copy[15], gap[19];
    LampFont *font;
    int pos;
    LampTimer *timer;
    int unused, x, y, time, len;
    void Reset();
    void Frame(LampPort *);
    void Height()
    {
        int a = timer->style->height;
        height = a;
        return;
    }
    LampPuzzle();
};
LampPuzzle::LampPuzzle() : LampBase(7)
{
    char a[50];
    int b;
    font = lampFiles->Font(lampFace, lampFile);
    x = 2;
    y = 2;
    pos = 0;
    time = 40;
    len = 9;
    Reset();
    memcpy(copy, name, 15);
    memset(slots, 0, 32);
    memset(used, 0, 8);
    id = -1;
    memset(states, 0, 8);
    timer = new LampTimer(this, 5000);
    Field();
    Field();
    if (lampUI->screen->width == 640)
    {
        Field();
        Height();
    }
    Frame(back);
    Frame(front);
    lampFiles->Get(60, a, 50);
    b = ((398 - font->Width(a)) >> 1) + 23;
    back->Font(font);
    back->Color(24, 82, 82);
    back->Move(b, 169);
    back->Text(a, 0);
    front->Font(font);
    front->Color(24, 82, 82);
    front->Move(b, 169);
    front->Text(a, 0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49b358
inline void Field()
{
    return;
}
struct ImagePoint
{
    int x, y;
    ImagePoint()
    {
        x = y = 0;
        return;
    }
    ImagePoint(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct ImageRect
{
    int l, t, r, b;
    ImageRect()
    {
        l = t = r = b = 0;
        return;
    }
    ImageRect(int a, int c, int d, int e, int normalize = 1)
    {
        if (normalize)
        {
            if (d > a)
            {
                l = a;
                r = d;
            }
            else
            {
                l = d;
                r = a;
            }
            if (e > c)
            {
                t = c;
                b = e;
            }
            else
            {
                t = e;
                b = c;
            }
        }
        else
        {
            l = a;
            r = d;
            t = c;
            b = e;
        }
        return;
    }
};
extern "C"
{
    extern char imageFirst, imageSecond;
    void initImageTables();
}
struct ImageCanvas
{
    virtual void Draw();
    int id, w, h, bits, pitch;
    ImagePoint origin;
    ImageRect box, clip;
    unsigned flags;
    int pixels, *handle, x, y, unused, solid;
    short mask, style;
    int unused2, font, other, depth, pad, key, pad2, context, owner, driver, pad3, resource, index, palette, alpha,
        pad4[2], sx, tx, dx, sy, ty, dy, ex, ey, first, second, pad5[2], color, pad6, fraction, whole, offset;
    void Init();
    ImageCanvas(int, int, int);
};
ImageCanvas::ImageCanvas(int width, int height, int depthBits)
{
    int *a;
    int b, c, d;
    context = 0;
    id = 0;
    b = ((depthBits + 1) >> 3) * width;
    font = 0;
    other = 0;
    first = imageFirst;
    second = imageSecond;
    clip = ImageRect(0, 0, width - 1, height - 1);
    w = width;
    h = height;
    bits = depthBits;
    if (depthBits == 1)
    {
        pixels = (int)new char[((w + 7) >> 3) * h];
        b = width;
    }
    else
        pixels = (int)new char[((bits + 1) >> 3) * (h - 0) * w];
    handle = new int[h - 0 > w ? h - 0 : w];
    pitch = b;
    for (c = 0, a = handle, d = 0; c < h; c++, a++, d += b)
        *a = d;
    index = -1;
    x = y = 0;
    alpha = 0;
    sx = 65536;
    sy = 65536;
    dx = sx;
    dy = sy;
    tx = 0;
    ty = 0;
    ex = -1;
    ey = -1;
    offset = 0;
    fraction = 0;
    whole = 1;
    unused2 = 0;
    depth = 0;
    color = 0;
    solid = 0;
    mask = -1;
    Field();
    Field();
    box = ImageRect(0, 0, w - 1, h - 1, 0);
    origin = ImagePoint(0, 0);
    style = 0;
    owner = 0;
    driver = 0;
    Field();
    initImageTables();
    Init();
    key = 0;
    flags &= ~1;
    flags &= ~2;
    flags &= ~4;
    flags &= ~8;
    palette = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x442b00
inline void Field()
{
    return;
}
struct DiskChoice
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
    virtual void Text(char *, int);
    virtual void v51();
    virtual void v52();
    virtual void Hide();
};
struct DiskCombo
{
    char pad[172];
    int field;
    void Add(char *, int);
    int Count();
    void Select(int);
    int Find(char *);
    int Index();
    void Get(int, char *);
};
struct DiskUI
{
    void Cursor(int);
};
struct DiskLabels
{
    char pad[12], first[25], second[25], third[25];
};
extern "C"
{
    extern DiskUI *diskUI;
    extern char diskReset, diskPath[];
    char *strcpy(char *, const char *);
    char *strncpy(char *, const char *, unsigned);
    int strncmp(const char *, const char *, unsigned);
    __declspec(dllimport) int __stdcall GetCurrentDirectoryA(int, char *);
    __declspec(dllimport) int __stdcall SetCurrentDirectoryA(char *);
    __declspec(dllimport) int __stdcall GetLogicalDriveStringsA(int, char *);
    __declspec(dllimport) char *__stdcall LocalAlloc(int, int);
    __declspec(dllimport) int __stdcall lstrlenA(char *);
    __declspec(dllimport) int __stdcall CharUpperBuffA(char *, int);
    __declspec(dllimport) int __stdcall LocalFree(char *);
}
struct DiskDialog : DiskChoice
{
    char gap[253];
    int help;
    char *title, *label;
    int pad[2];
    char path[256];
    DiskLabels *labels;
    DiskChoice *Child(int);
    void Scan();
    void Init();
};
void DiskDialog::Init()
{
    char a[8], *b;
    DiskChoice *c;
    char *d;
    DiskCombo *e;
    int f;
    DiskChoice *g;
    int h;
    char i[4];
    int j;
    diskUI->Cursor(6);
    if (diskReset)
    {
        diskReset = 0;
        *diskPath = 0;
    }
    if (help < 0)
        Child(9)->Hide();
    if (labels)
    {
        if (*labels->first)
        {
            c = Child(2061);
            c->Text(labels->first, 0);
        }
        if (*labels->second)
        {
            c = Child(2062);
            c->Text(labels->second, 0);
        }
        else
        {
            c = Child(2062);
            c->Hide();
        }
        if (*labels->third)
        {
            c = Child(2063);
            c->Text(labels->third, 0);
        }
        else
        {
            c = Child(2063);
            c->Hide();
        }
    }
    else
    {
        c = Child(2061);
        c->Hide();
        c = Child(2062);
        c->Hide();
        c = Child(2063);
        c->Hide();
    }
    g = Child(2064);
    g->Text(label, 0);
    Text(title, 0);
    GetCurrentDirectoryA(256, path);
    if (*diskPath)
        SetCurrentDirectoryA(diskPath);
    Scan();
    j = GetLogicalDriveStringsA(0, b);
    b = LocalAlloc(64, j + 1);
    GetLogicalDriveStringsA(j, b);
    e = (DiskCombo *)Child(2065);
    Field();
    h = e->field;
    while (*b)
    {
        strcpy(i, b);
        d = i + lstrlenA(i) - 1;
        *d = 0;
        CharUpperBuffA(i, lstrlenA(i));
        e->Add(i, 0);
        if (!strncmp(i, path, 1))
            e->Select(e->Count() - 1);
        b += lstrlenA(b) + 1;
    }
    LocalFree(b);
    if (*diskPath)
    {
        f = SetCurrentDirectoryA(diskPath);
        strncpy(a, diskPath, 2);
        a[2] = 0;
        e->Select(e->Find(a));
    }
    else
    {
        f = SetCurrentDirectoryA(path);
        strncpy(a, path, 2);
        a[2] = 0;
        e->Select(e->Find(a));
    }
    if (!f)
    {
        e->Get(e->Index(), path);
        SetCurrentDirectoryA(path);
    }
    diskUI->Cursor(5);
    return;
}
#endif
