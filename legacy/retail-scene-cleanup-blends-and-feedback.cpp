#pragma pack(1)
#if RETAIL_ROUTINE == 0x42f126
struct StripLayer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~StripLayer();
};
struct StripWidget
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
    virtual ~StripWidget();
};
inline void Field()
{
    return;
}
struct ScreenParent
{
    virtual ~ScreenParent();
};
struct ScreenCursor
{
    void Restore();
    void Release();
};
struct ScreenHost
{
    char pad[0xd4];
    ScreenCursor *cursor;
    void Kill(void *, int);
    void Reset(int, int);
};
struct AudioSlots
{
    void Release(int);
};
struct ScreenResources
{
    void Free(void *);
};
extern "C"
{
    extern ScreenHost *screenOwner;
    extern AudioSlots *screenAudio;
    extern ScreenResources *screenResources;
}
struct ScreenBitmap
{
    ~ScreenBitmap();
};
struct Asset
{
    ScreenBitmap *bitmap;
    char *data;
};
struct Cell
{
    StripLayer *layer;
    int unused;
};
struct ScenePanel : ScreenParent
{
    char pad[0xfd];
    StripLayer *canvas, *overlay, *back;
    char a[0x125 - 0x10d];
    char *first, *second;
    char b[0x540 - 0x12d];
    void *ref;
    int cursor;
    char c[0x10c8 - 0x548];
    StripWidget *widget;
    char d[0x10d9 - 0x10cc];
    int count;
    StripLayer *layers[40];
    Asset assets[15];
    char end[10];
    int mask;
    virtual ~ScenePanel();
};
ScenePanel::~ScenePanel()
{
    struct
    {
        Asset *p;
        int i;
    } f;
    screenOwner->Kill(this, -1);
    for (f.i = 0; f.i < 31 && mask; ++f.i)
    {
        if (mask & 1)
            screenAudio->Release(f.i);
        mask >>= 1;
    }
    f.p = assets;
    for (f.i = 0; f.i < 15; f.i++)
    {
        if (f.p->data)
            delete f.p->data;
        if (f.p->bitmap)
            delete f.p->bitmap;
        ++f.p;
    }
    if (widget)
        delete widget;
    if (cursor)
    {
        screenOwner->cursor->Restore();
        screenOwner->cursor->Release();
    }
    if (back)
        delete back;
    if (first)
        delete first;
    if (second)
        delete second;
    for (f.i = 0; f.i < count; ++f.i)
        if (layers[f.i])
            delete layers[f.i];
    screenResources->Free(ref);
    if (canvas)
        delete canvas;
    if (overlay)
        delete overlay;
    screenOwner->Reset(0, 0);
    Field();
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x432c3a
struct Rect
{
    int l, t, r, b;
};
struct Choice
{
    char pre[8];
    Rect bounds;
    char gap[26];
    Choice *next;
};
struct MenuCursor
{
    void Show(int);
};
struct ChoiceHost
{
    char pad[0xd4];
    MenuCursor *cursor;
};
extern "C" ChoiceHost *choiceHost;
struct ChoicePanel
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
    virtual void Focus(Choice *);
    virtual void Draw(Choice *, void *, int);
    char pad[0x101];
    void *canvas;
    int unused, x, y;
    char gap[0x544 - 0x115];
    Choice *active;
    char gap2[0x10a0 - 0x548];
    Choice *head;
    void Prepare(Choice *);
    void Move(Choice *);
    void Frame(Rect);
    void Commit(Choice *);
    void Select(Choice *, int, int);
};
void ChoicePanel::Select(Choice *c, int px, int py)
{
    Choice *p;
    Prepare(c);
    Move(c);
    Focus(c);
    for (p = head; p; p = p->next)
        if (p + 0 != c)
            Draw(p, canvas, 0);
    Frame(c->bounds);
    choiceHost->cursor->Show(1);
    Draw(c, canvas, 1);
    active = c;
    x = px;
    y = py;
    Commit(c);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41885a
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Ink
{
    unsigned char data[4];
};
struct LineSurface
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
    virtual void Color(Ink *, int, int, int);
    char pad[0x4c - 4];
    int x, y, unused, style;
    short reserved;
    unsigned short mode : 3, enabled : 1, pen : 4, pad2 : 8;
    void Set(int, int);
    void Line(int, int);
};
struct DashPanel
{
    char data[0x1288];
    int step, count;
    void Dashes(LineSurface *);
};
void DashPanel::Dashes(LineSurface *c)
{
    struct
    {
        int last, first, x, y;
    } f;
    Point t;
    int ii;
    Point b;
    struct
    {
        Ink ink;
        int i, start;
    } a;
    a.start = 52;
    f.first = c->enabled;
    c->enabled = 0;
    c->Set(c->pen, -1);
    Field();
    c->Color(&a.ink, 24, 82, 82);
    ii = c->style;
    c->style = 0;
    Field();
    for (a.i = 0; a.i < count; a.i++)
    {
        f.y = c->y;
        f.x = c->x;
        t.x = f.x;
        t.y = f.y;
        Field();
        c->x = a.start;
        c->y = 226;
        b = t;
        Field();
        c->Line(a.start + 16, 226);
        a.start += step;
    }
    f.last = c->enabled;
    c->enabled = 1;
    c->Set(c->pen, -1);
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4876be
extern "C" int abs(int);
extern "C" int boxMagnitude(int);
#pragma intrinsic(abs)
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Rect
{
    int l, t, r, b;
};
struct Item
{
    char pad[8];
    Rect rect;
    Point target;
    char extra[26];
};
struct SnapPanel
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
    virtual void Update(Item *);
    char pad[0x115 - 4];
    int tolerance, count;
    char gap[0x548 - 0x11d];
    Item items[1];
    void Prepare();
    void Snap();
};
void SnapPanel::Snap()
{
    Point e;
    struct
    {
        int i;
        Item *p;
    } u;
    struct
    {
        Point offset;
        Rect moved;
    } f;
    e.x = e.y = 0;
    Field();
    Prepare();
    u.p = items;
    for (u.i = 0; u.i < count; u.i++, u.p++)
    {
        Update(u.p);
        Field();
        Field();
        e.x = u.p->target.x - u.p->rect.l - (boxMagnitude(u.p->rect.r - u.p->rect.l) + 1) / 2;
        Field();
        e.y = u.p->target.y - u.p->rect.b;
        if ((abs((unsigned)e.x) * 1) <= tolerance && abs(e.y) <= tolerance)
        {
            f.offset = e;
            u.p->rect.l += f.offset.x;
            u.p->rect.t += f.offset.y;
            u.p->rect.r += f.offset.x;
            u.p->rect.b += f.offset.y;
            f.moved = u.p->rect;
            Field();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44e182
inline void Field()
{
    return;
}
struct EffectConfig
{
    char pad[0x21];
    int mute;
    char gap[8];
    int level;
    char gap2[0x105 - 0x31];
    int disabled;
    int Disabled()
    {
        return disabled;
    }
    int Muted()
    {
        return mute;
    }
};
struct EffectMixer
{
    void Stop(int);
    int Attach(void *);
    void Volume(int, float);
    void Start(int);
};
extern "C"
{
    extern int nextEffect;
    extern EffectConfig *effectConfig;
    extern EffectMixer *effectMixer;
    extern double effectScale;
    void *FindEffect(int, int);
}
struct EffectScript
{
    char pad;
    unsigned char done, unused;
    unsigned short mode;
    char gap[0x98d - 5];
    int current;
    int Level();
    void Cycle();
};
void EffectScript::Cycle()
{
    struct
    {
        int slot;
        void *sample;
        int volume, index;
    } f;
    if (mode == 64)
    {
        f.index = nextEffect + 20;
        ++nextEffect;
        if (nextEffect == 3)
            nextEffect = 0;
        Field();
        effectMixer->Stop(current);
        f.sample = FindEffect(96, f.index);
        f.slot = effectMixer->Attach(f.sample);
        Field();
        if (effectConfig->disabled || effectConfig->Muted())
            f.volume = 0;
        else
        {
            f.volume = effectConfig->level;
            Field();
        }
        effectMixer->Volume(f.slot, (float)((f.volume * Level()) / effectScale));
        effectMixer->Start(f.slot);
        current = f.slot;
        Field();
    }
    done = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x480f18
typedef unsigned char Byte;
struct RGB
{
    Byte r, g, b;
};
union XRGB {
    struct
    {
        Byte unused, r, g, b;
    };
    unsigned long packed;
};
struct Palette
{
    char pad[168];
    RGB colors[256];
    char more[56];
    int levels;
};
extern "C" Byte *blendTable[];
struct Pixel
{
    unsigned short r : 5, g : 5, b : 5;
};
extern "C" void BlendPixel555(Palette *p, Byte weight, Pixel *dest, Byte index, Pixel *src)
{
    struct
    {
        Pixel out;
        short pad;
        Byte g, p1[3], reverse, p2[3], b, p3[3], r, p4[3];
    } f;
    f.reverse = p->levels - weight;
    f.b = p->colors[index].b >> 3;
    f.g = p->colors[index].g >> 3;
    f.r = p->colors[index].r >> 3;
    f.out.b = blendTable[f.reverse][src->b ^ 0] + blendTable[weight][f.b];
    f.out.g = blendTable[f.reverse][src->g ^ 0] + blendTable[weight][f.g];
    f.out.r = blendTable[f.reverse][src->r ^ 0] + blendTable[weight][f.r];
    *dest = f.out;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x481075
typedef unsigned char Byte;
struct RGB
{
    Byte r, g, b;
};
union XRGB {
    struct
    {
        Byte unused, r, g, b;
    };
    unsigned long packed;
};
struct Palette
{
    char pad[168];
    RGB colors[256];
    char more[56];
    int levels;
};
extern "C" Byte *blendTable[];
struct Pixel
{
    unsigned short r : 5, g : 6, b : 5;
};
extern "C" void BlendPixel565(Palette *p, Byte weight, Pixel *dest, Byte index, Pixel *src)
{
    struct
    {
        Pixel out;
        short pad;
        Byte g, p1[3], reverse, p2[3], b, p3[3], r, p4[3];
    } f;
    f.reverse = p->levels - weight;
    f.b = p->colors[index].b >> 3;
    f.g = p->colors[index].g >> 2;
    f.r = p->colors[index].r >> 3;
    f.out.b = blendTable[(unsigned)f.reverse][src->b << 0] + blendTable[weight][f.b];
    f.out.g = blendTable[f.reverse][src->g + 0] + blendTable[weight][f.g];
    f.out.r = blendTable[f.reverse][src->r + 0] + blendTable[weight][f.r];
    *dest = f.out;
    return;
}
#endif
