#pragma pack(1)
#if RETAIL_ROUTINE == 0x43d29e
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
struct StripPort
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
    int pad, w, h;
    char gap[78];
    unsigned short low : 3, key : 1, blend : 4;
    char more[116];
    int ink;
    void Mode(int, int);
    void Copy(int, int, StripPort *, Rect);
};
struct StripView;
struct StripManager
{
    char pad[28];
    StripPort *screen;
    StripPort *Begin(StripView *);
    void End();
};
struct StripFrame
{
    char pad[12];
    StripPort *sheet;
    int x, y, w, h, unused, visible;
    char gap[272];
    int index;
};
extern "C"
{
    extern StripManager *stripWindows;
    void prepareStrip(StripPort *);
}
struct StripView
{
    char pad[20];
    int x, y;
    char gap[104];
    StripPort *back, *front;
    int unused, mode;
    char more[156];
    int hidden;
    StripFrame *frame;
    int Special()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    void Paint(int a, int c)
    {
        Rect e;
        int f, g, h, i, j, k, l, m, n;
        struct
        {
            StripFrame *frame;
            StripPort *surface;
            int right, bottom;
        } o;
        o.surface = front;
        o.frame = frame;
        if (o.frame->visible)
        {
            i = o.surface->ink;
            Field();
            g = i;
            h = o.surface->key;
            Field();
            f = o.frame->index * o.frame->w;
            if (f < 0)
                f = 0 - f;
            k = *o.surface->RGB(&j, 255, 0, 255);
            o.surface->ink = k;
            Field();
            m = o.surface->key;
            o.surface->key = 1;
            o.surface->Mode(o.surface->blend, -1);
            Field();
            o.bottom = o.frame->h - 1;
            o.right = o.frame->w + f - 1;
            e.Set(f, 0, o.right, o.bottom);
            o.surface->Copy(a - o.frame->x, c - o.frame->y, o.frame->sheet, e);
            n = o.surface->key;
            o.surface->key = h;
            o.surface->Mode(o.surface->blend, -1);
            Field();
            l = g;
            o.surface->ink = l;
            Field();
        }
        return;
    }
    void Draw();
};
void StripView::Draw()
{
    int a;
    Rect b;
    int c;
    StripPort *d;
    Field();
    b.Set(0, 0, back->w, 0);
    Field();
    Field();
    if (stripWindows->screen->w == 800)
    {
        a = 320;
        c = 95;
        b.b = 135;
        Field();
    }
    else
    {
        a = 259;
        c = 74;
        b.b = 108;
        Field();
    }
    prepareStrip(front);
    Field();
    Field();
    front->Copy(b.l, b.t, back, b);
    if (!hidden)
    {
        Paint(a, c);
    }
    if (Special())
    {
        d = stripWindows->Begin(this);
        prepareStrip(d);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        d->Copy(x + b.l, y + b.t, front, b);
        stripWindows->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x448ae9
inline void Field()
{
    return;
}
struct VoiceRect
{
    int l, t, r, b;
};
struct VoiceRGB
{
    char r, g, b;
};
struct VoiceBox
{
    char pad[20];
    VoiceRect box;
    char gap[259], style;
    void Get(VoiceRGB *);
    void Set(VoiceRGB);
    void Color(int, int, int);
    void Resize(int, int, int, int);
    void Text(char *, int);
};
struct VoiceUI
{
    char pad[196];
    VoiceBox *panel;
};
struct VoiceData
{
    int Open(char *, int);
};
struct SpeechAudio
{
    int Open(int);
    void Play(int);
};
extern "C"
{
    extern VoiceUI *voiceUI;
    extern VoiceData *voiceData;
    extern SpeechAudio *speechAudio;
    extern VoiceRGB voiceBlack;
    extern char voiceExtension[], voiceBase[], voiceFmt[];
    void _splitpath(const char *, char *, char *, char *, char *);
    void _makepath(char *, const char *, const char *, const char *, const char *);
    int sprintf(char *, const char *, ...);
    char *strcpy(char *, const char *);
    int atoi(const char *);
    int boxMagnitude(int);
}
struct VoicePath
{
    char pad[265], file[325];
    int done, voice, handle, unused[3], number;
    char gap[21];
    VoiceRect area;
    int more[2];
    VoiceRect old;
    char style;
    VoiceRGB ink, shadow;
    void Load(char *);
    void Start();
};
void VoicePath::Start()
{
    char a[256], b[260], c[256], d[256], e[4];
    int f;
    char g[16];
    VoiceRect h;
    VoiceBox *i, *j;
    done = 1;
    if (number >= 0)
    {
        _splitpath(file, e, d, a, c);
        if (!number)
        {
            f = atoi(c + 1);
            if (f >= 182 && f <= 189)
                strcpy(c, voiceExtension);
            _makepath(b, e, d, voiceBase, c);
        }
        else
        {
            sprintf(g, voiceFmt, number);
            _makepath(b, e, d, g, c);
        }
        j = voiceUI->panel;
        h = j->box;
        Field();
        old = h;
        style = voiceUI->panel->style;
        Field();
        voiceUI->panel->Get(&ink);
        voiceUI->panel->Get(&shadow);
        Load(b);
        i = voiceUI->panel;
        i->style = 1;
        Field();
        voiceUI->panel->Set(voiceBlack);
        voiceUI->panel->Color(0, 96, 0);
        Field();
        Field();
        Field();
        Field();
        voiceUI->panel->Resize(area.l, area.t, boxMagnitude(area.r - area.l) + 1, boxMagnitude(area.b - area.t) + 1);
        voiceUI->panel->Text(b, 0);
        handle = voiceData->Open(b, 0);
        if (handle)
        {
            voice = speechAudio->Open(handle);
            if (voice >= 0)
            {
                speechAudio->Play(voice);
                done = 0;
            }
        }
        else
            number = -1;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e96eb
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
    ImageRect *Intersect(ImageRect *, ImageRect);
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
struct RawRect
{
    int x[4];
};
struct RasterImage
{
    char pad[32];
    ImageRect box, clip;
    int flags;
    char tail[180];
    ImageRect SetBox(ImageRect value)
    {
        ImageRect *d;
        RawRect c;
        ImageRect *b;
        ImageRect a = box;
        if (1)
            b = value.Intersect((ImageRect *)&c, clip);
        else
            b = &value;
        d = b;
        box = *d;
        return a;
    }
};
struct Raster8 : RasterImage
{
    Raster8(int, int, void *);
};
struct Raster24 : RasterImage
{
    Raster24(int, int, void *);
};
struct Raster32 : RasterImage
{
    Raster32(int, int, void *);
};
struct RasterDecode
{
    char pad[29];
    unsigned short height, width;
    char format;
    int x, y, unused, w, h;
    char gap[7668];
    void *data;
    RasterImage *Create();
};
RasterImage *RasterDecode::Create()
{
    int a;
    RasterImage *b;
    int c;
    a = w * x * 8;
    c = y * h * 8;
    switch (format)
    {
    case 1:
        b = new Raster8(a, c, data);
        data = 0;
        break;
    case 3:
        b = new Raster24(a, c, data);
        data = 0;
        break;
    case 4:
        b = new Raster32(a, c, data);
        data = 0;
        break;
    }
    b->flags &= ~1;
    Field();
    b->SetBox(ImageRect(0, 0, width - 1, height - 1));
    return b;
}
#endif

#if RETAIL_ROUTINE == 0x49bcaf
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
    int pixels, handle, x, y, unused, solid;
    short mask, style;
    int unused2, font, other, depth, pad, key, pad2, context, owner, driver, pad3, resource, index, palette, alpha,
        pad4[2], sx, tx, dx, sy, ty, dy, ex, ey, first, second, pad5[2], color, pad6, fraction, whole, offset;
    void Init();
    ImageCanvas(int, int, int, int, int);
};
ImageCanvas::ImageCanvas(int width, int height, int depthBits, int data, int address)
{
    context = 0;
    id = 0;
    font = 0;
    other = 0;
    first = imageFirst;
    second = imageSecond;
    w = width;
    h = height;
    bits = depthBits;
    pitch = ((depthBits + 7) >> 3) * width;
    clip = ImageRect(0, 0, width - 1, height - 1);
    resource = 0;
    pixels = address;
    handle = data;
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
    flags = *(int *)&flags | 2;
    flags &= ~4;
    flags &= ~8;
    palette = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43fc4c
inline void Field()
{
    return;
}
struct FocusPort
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
    char pad[90];
    unsigned short low : 3, key : 1, blend : 4;
    char more[116];
    int ink;
    void Mode(int, int);
    int Key()
    {
        int a = key;
        key = 1;
        Mode(blend, -1);
        return a;
    }
};
struct FocusUI
{
    char pad[28];
    FocusPort *screen;
    FocusPort *Begin(int);
    void End();
};
struct FocusChild;
struct FocusEvent
{
    FocusChild *child;
    int pad;
    int l, t, r, b;
    int unused, id, rest[3];
};
struct FocusOps;
struct FocusParent
{
    FocusOps *ops;
};
struct FocusOps
{
    void *pad[32];
    void (FocusParent::*Send)(FocusEvent *);
};
struct FocusChild
{
    char gap[36];
    int id;
    int more;
    int style;
    FocusParent *parent;
    char tail[152];
    int flags;
    void Show();
    void Paint(FocusPort *, int);
};
extern "C"
{
    extern FocusUI *focusUI;
    void *memset(void *, int, unsigned);
}
struct FocusDialog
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
    char pad[437];
    FocusChild *child;
    int Active()
    {
        return child->style & 512 ? 1 : 0;
    }
    void Base();
    void Restore();
};
void FocusDialog::Restore()
{
    FocusPort *a;
    FocusEvent b;
    int c;
    FocusParent *d;
    FocusOps *e;
    int f;
    Field();
    a = focusUI->screen;
    a->Key();
    f = *a->RGB(&c, 252, 0, 252);
    a->ink = f;
    Field();
    Base();
    v57();
    if (child)
    {
        Field();
        if (!(child->flags & 128))
            child->Show();
        if (Active())
        {
            b.l = b.t = b.r = b.b = 0;
            Field();
            Field();
            memset(&b, 0, sizeof(b));
            b.child = child;
            b.id = child->id;
            Field();
            d = child->parent;
            Field();
            e = d->ops;
            (d->*e->Send)(&b);
        }
        else
        {
            a = focusUI->Begin(0);
            child->Paint(a, 3);
            focusUI->End();
        }
    }
    return;
}
#endif
