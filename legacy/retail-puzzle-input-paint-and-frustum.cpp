#pragma pack(1)
#if RETAIL_ROUTINE == 0x42d453
inline void Field()
{
    return;
}
struct LayoutConfig
{
    char pad[0x119];
    int mode;
    char gap[0x184 - 0x11d];
    unsigned int flags;
    int Full()
    {
        return flags & 128;
    }
};
struct DisplaySize
{
    char pad[8];
    int width;
};
struct LayoutHost
{
    char pad[28];
    DisplaySize *screen;
};
extern "C"
{
    extern LayoutConfig *layoutCfg;
    extern LayoutHost *layoutHost;
    extern int layoutMargin;
}
struct PopupLayout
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
    virtual void Move(int, int);
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    char pad[16];
    int left, top;
    char gap[0x28e - 28];
    int rows, extra, step;
    char tail[16];
    int origin;
    void Fit();
};
void PopupLayout::Fit()
{
    struct
    {
        int bottom, limit;
    } f;
    Field();
    if (layoutCfg->flags & 1 && !layoutCfg->Full())
    {
    }
    else
    {
        Field();
        if (!layoutCfg->mode)
        {
            Field();
            Field();
            Move(left, origin);
        }
        else
        {
            Field();
            Field();
            f.bottom = step * rows + top + layoutMargin * 2 - 1;
            Field();
            Field();
            if (layoutHost->screen->width == 640)
                f.limit = 420;
            else
                f.limit = 500;
            if ((f.limit - 0) <= f.bottom)
            {
                Field();
                Field();
                Field();
                Field();
                Move(left, top - (f.bottom - f.limit) - 4);
            }
        }
    }
    v52();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48ac99
extern "C" int abs(int);
#pragma intrinsic(abs)
inline void Field()
{
    return;
}
struct Token
{
    char pad[8];
    int x, y;
    char gap[8];
    int tx, ty;
    unsigned char index;
};
struct TileBoard
{
    char pad[0x13c];
    short coords[512];
    int count;
    char gap[0x120b - 0x540];
    unsigned char used[32];
    void FindSlot(Token *);
};
void TileBoard::FindSlot(Token *t)
{
    struct
    {
        int index, dy, dx, mask, i, y, x, best, ty, distance;
        short *p;
        int tx;
        unsigned char *bits;
    } f;
    f.bits = used;
    f.p = coords;
    f.best = 9999;
    f.mask = 1;
    for (f.i = 0; f.i < count; f.i++)
    {
        if (*f.bits & f.mask)
            f.p += 2;
        else
        {
            f.x = *f.p++;
            f.y = *f.p++;
            Field();
            f.dx = abs(f.x - t->x);
            Field();
            f.dy = abs(f.y - t->y);
            if ((f.dx - 0) > f.dy)
                f.distance = f.dx + (f.dy >> 2);
            else
                f.distance = f.dy + (f.dx >> 2);
            if ((f.distance - 0) < f.best)
            {
                f.tx = f.x;
                f.ty = f.y;
                f.best = f.distance;
                f.index = f.i;
            }
        }
        if (f.mask == 128)
        {
            f.bits++;
            f.mask = 1;
        }
        else
            f.mask <<= 1;
    }
    t->tx = f.tx;
    t->ty = f.ty;
    t->index = f.index;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43300a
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
inline void Field()
{
    return;
}
struct Ink
{
    int color;
};
struct PaintCanvas
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual Ink *Color(Ink *, int, int, int);
    char pad[90];
    unsigned short mode : 3, enabled : 1, pen : 4, reserved : 8;
    char gap[0xd4 - 0x60];
    int key;
    void Set(int, int);
    void Copy(int, int, void *, Rect);
};
struct MenuCursor
{
    void Show(int);
};
struct ChoiceHost
{
    char pad[0xd4];
    MenuCursor *cursor;
    PaintCanvas *Begin(int);
    void End();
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
    char pad[16];
    int left, top;
    char gap0[0x105 - 28];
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
    void Paint(Choice *);
};
void ChoicePanel::Paint(Choice *c)
{
    struct
    {
        int old, value;
        Ink ink;
        PaintCanvas *surface;
        Choice *p;
    } f;
    for (f.p = head; f.p; f.p = f.p->next)
        Draw(f.p, canvas, 0);
    f.surface = choiceHost->Begin(0);
    f.old = f.surface->enabled;
    f.surface->enabled = 1;
    f.surface->Set(f.surface->pen, -1);
    Field();
    f.value = f.surface->Color(&f.ink, 252, 0, 252)->color;
    f.surface->key = f.value;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.surface->Copy((left - 0) + c->bounds.l, *(int *)((char *)c + 12) + ((int *)&left)[1], canvas, c->bounds);
    choiceHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46e4a2
struct ClipBox
{
    int l, t, r, b;
};
inline void Field()
{
    return;
}
struct ClipCanvas
{
    char pad[8];
    int width, height;
    char gap[16];
    ClipBox clip, full;
    void Set(int, int);
    void Draw(int, int, void *);
};
struct OverlaySprite
{
    unsigned char active, visible, unused;
    int x, y;
    char data[28];
    ClipCanvas *canvas;
    void *image;
    int Render();
};
int OverlaySprite::Render()
{
    struct
    {
        ClipCanvas *c;
        int x, y;
        ClipBox box;
    } f;
    if (canvas)
    {
        f.c = canvas;
        f.y = f.c->height - 1;
        f.x = f.c->width - 1;
        if (1)
        {
            if (f.x > 0)
            {
                f.box.l = 0;
                f.box.r = f.x;
            }
            else
            {
                f.box.l = f.x;
                f.box.r = 0;
            }
            if (f.y > 0)
            {
                f.box.t = 0;
                f.box.b = f.y;
            }
            else
            {
                f.box.t = f.y;
                f.box.b = 0;
            }
        }
        else
        {
            f.box.l = 0;
            f.box.r = f.x;
            f.box.t = 0;
            f.box.b = f.y;
        }
        Field();
        f.c->full = f.box;
        f.c->clip = f.c->full;
        Field();
    }
    if (active && visible && image)
    {
        canvas->Set(0, -1);
        canvas->Draw(x, y, image);
        return 1;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x417704
extern "C"
{
    int memcmp(const void *, const void *, unsigned);
    extern const char codePattern[5];
    int boxMagnitude(int);
    extern unsigned char codeSolved;
}
#pragma intrinsic(memcmp)
inline void Field()
{
    return;
}
struct Piece
{
    char pad[8];
    int l, t, r;
    char tail[38];
};
struct CodeBoard
{
    char pad[0x548];
    Piece pieces[55];
    char gap[0x120b - 0x548 - 55 * 58];
    signed char slots[5];
    char other[35];
    char value[5];
    void Sort(int);
    void Reset();
    int Place(Piece *, int, int);
    int Check();
};
int CodeBoard::Check()
{
    struct
    {
        int ok, i, mask, index;
        Piece *p;
    } f;
    Sort(0);
    if (memcmp(value, codePattern, 5))
    {
        Reset();
        return 0;
    }
    f.mask = 0;
    f.ok = 1;
    for (f.i = 0; f.i <= 4; f.i++)
    {
        f.index = slots[f.i];
        if (f.index == 99)
            continue;
        if (f.index >= 0)
        {
            if (f.mask & (1 << f.index))
                continue;
            f.p = &pieces[f.index];
            Field();
            if (boxMagnitude(f.p->r - f.p->l) + 1 > 60)
            {
                f.ok = Place(f.p, 0, f.i);
                if (!f.ok)
                    break;
            }
            f.mask |= 1 << f.index;
        }
    }
    if (f.ok)
    {
        codeSolved = 1;
        Field();
        Field();
        Field();
        return 1;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x44ec87
extern "C"
{
    void *memset(void *, int, unsigned);
    char *strcpy(char *, const char *);
    unsigned strlen(const char *);
}
#pragma intrinsic(strlen, strcpy, memset)
struct CueHeader
{
    int unused, limit, start, count;
    char pad[16];
};
struct Cue
{
    int size, time, end, type, active;
    char text[1];
};
extern "C"
{
    extern CueHeader *cueBlock;
    extern char *nextCue;
    extern int cueMax;
}
struct CueScript
{
    char pad[16];
    char *base;
    unsigned char *p;
    void Add();
};
void CueScript::Add()
{
    struct
    {
        int type;
        char *text;
        int time, len;
        Cue *cue;
    } f;
    f.type = *p;
    p++;
    f.time = *(unsigned short *)p;
    p += 2;
    f.text = base + *(unsigned short *)p;
    p += 2;
    if (!cueBlock)
    {
        cueBlock = (CueHeader *)new char[2048];
        memset(cueBlock, 0, 2048);
        cueBlock->limit = 16;
        cueBlock->start = 0;
        cueBlock->count = 0;
        nextCue = (char *)(cueBlock + 1);
    }
    f.cue = (Cue *)nextCue;
    f.cue->active = 1;
    f.cue->type = f.type;
    f.cue->time = f.time;
    f.cue->end = f.time + 10;
    strcpy(f.cue->text, f.text);
    f.len = strlen(f.text) + 1;
    f.cue->size = 20 + f.len;
    nextCue += 20 + f.len;
    if ((f.time - 0) > cueMax)
        cueMax = f.time;
    cueBlock->count++;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x415c21
extern "C"
{
    int strncmp(const char *, const char *, unsigned);
    void *memset(void *, int, unsigned);
    void *memmove(void *, const void *, unsigned);
}
#pragma intrinsic(memset)
struct PrefixPanel
{
    char pad[0x111];
    char target[0x4e3 - 0x111];
    int length;
    char input[21];
    void RetainPrefix();
};
void PrefixPanel::RetainPrefix()
{
    char *p;
    if (!strncmp(input, target, length))
        return;
    p = input + 1;
    for (--length; length > 0; --length)
    {
        if (!strncmp(p, target, length))
        {
            memmove(input, p, length);
            if (length < sizeof(input))
                memset(input + length, 0, sizeof(input) - length);
            break;
        }
        p++;
    }
    if (length <= 0)
    {
        memset(input, 0, sizeof(input));
        length = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48cb16
extern "C" int boxMagnitude(int);
inline void Field()
{
    return;
}
struct Slider
{
    int state, x, unused, type;
    char pre[36];
    int l, t, r;
    char gap[29];
    int dir;
    char tail[8];
    Slider *next;
};
struct TrackBoard
{
    char pad[0x7a5];
    Slider *first;
    int CanSlide(Slider *);
};
int TrackBoard::CanSlide(Slider *s)
{
    struct
    {
        int ok, x;
        Slider *p;
    } f;
    if (s->dir == -1 && s->x == 0)
        return 0;
    if (s->state == 0 && s->dir == 1 && s->x == 540)
        return 0;
    f.ok = 1;
    if (s->dir == 1)
    {
        Field();
        f.x = s->x + boxMagnitude(s->r - s->l) + 16;
    }
    else
        f.x = s->x - 15;
    for (f.p = first; f.p; f.p = f.p->next)
    {
        if ((f.p - 0) == s)
            continue;
        if (f.p->type == 2 || f.p->type == 3)
            continue;
        if (f.p->x <= (f.x - 0))
        {
            Field();
            if (f.p->x + boxMagnitude(f.p->r - f.p->l) + 1 > f.x)
            {
                f.ok = 0;
                break;
            }
        }
    }
    return f.ok;
}
#endif

#if RETAIL_ROUTINE == 0x503cd1
inline void Field()
{
    return;
}
struct Plane
{
    float x, y, z, w;
};
struct FrustumMatrix
{
    float m[16];
    void Translate(Plane *);
};
extern "C"
{
    extern float frustumDivisor;
    void TransformPlane(Plane *, Plane *, FrustumMatrix *);
}
struct Frustum
{
    char header[32];
    FrustumMatrix view, world;
    char gap[0x2e0 - 0xa0];
    Plane planes[5], local[5];
    float depth;
    void Refresh();
};
void Frustum::Refresh()
{
    struct
    {
        float scale;
        float x, y, z;
        int i;
        Plane v;
        char scratch[20];
    } f;
    Field();
    Field();
    Field();
    Field();
    view = world;
    f.v.x = world.m[8];
    f.v.y = world.m[9];
    f.v.z = world.m[10];
    f.v.x *= (f.scale = -(depth / frustumDivisor));
    f.v.y *= f.scale;
    f.v.z *= f.scale;
    Field();
    view.Translate(&f.v);
    f.x = view.m[12];
    f.y = view.m[13];
    f.z = view.m[14];
    for (f.i = 0; f.i <= 4; f.i++)
    {
        TransformPlane(&planes[f.i], &local[f.i], &world);
        planes[f.i].w = (const volatile float &)planes[f.i].y * f.y + (const volatile float &)planes[f.i].x * f.x +
                        (const volatile float &)planes[f.i].z * f.z;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4027d5
extern "C"
{
    int boxMagnitude(int);
    int sprintf(char *, const char *, ...);
    extern char driveFormat[];
}
inline void Field()
{
    return;
}
struct DriveScreen
{
    char pad[8];
    int w, h;
};
struct DriveHost
{
    char pad[28];
    DriveScreen *screen;
};
struct DriveConfig
{
    char pad[0x170];
    char drives[8];
    int count;
};
extern "C"
{
    extern DriveHost *driveHost;
    extern DriveConfig *driveConfig;
}
struct DriveLabel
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
    char pad[40];
    int flags;
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
};
struct DriveDialog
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
    virtual void Move(int, int);
    char pad[16];
    int l, t, r, b;
    DriveLabel *Find(int);
    void Fill();
};
void DriveDialog::Fill()
{
    struct
    {
        DriveConfig *cfg;
        int i;
        DriveLabel *item;
        char text[100];
    } f;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Move((driveHost->screen->w - (boxMagnitude(r - l) + 1)) / 2,
         (driveHost->screen->h - (boxMagnitude(b - t) + 1)) / 2);
    for (f.i = 0; f.i < 8; f.i++)
    {
        f.item = Find(f.i + 0xb04);
        if (!f.item)
            break;
        if (!f.item->Visible())
            break;
        Field();
        sprintf(f.text, driveFormat, driveConfig->drives[f.i]);
        f.item->Text(f.text, 0);
    }
    f.cfg = driveConfig;
    f.cfg->count = f.i;
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x418ff9
extern "C"
{
    int isalnum(int);
    int toupper(int);
}
inline void Field()
{
    return;
}
struct WordPanel
{
    char pad[0x123b];
    int state;
    char input[30];
    int pos;
    char gap[0x128c - 0x1261];
    int length;
    void Draw();
    void Check();
    void Forward(int);
    void Key(int);
};
void WordPanel::Key(int ch)
{
    Field();
    if (0)
        return;
    if (state >= 0 && (isalnum(ch) || ch == 32 || ch == 46 || ch == 8))
    {
        switch (ch)
        {
        case 8:
        case 46:
            if (pos == length - 1 && input[pos] != 32)
                ++pos;
            if (pos > 0)
                --pos;
            input[pos] = 32;
            break;
        default:
            input[pos] = toupper(ch);
            if (pos < length - 1)
                ++pos;
            break;
        }
        Draw();
        Check();
    }
    Forward(ch);
    return;
}
#endif
