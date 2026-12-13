#pragma pack(1)
#if RETAIL_ROUTINE == 0x4dbcdf
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (0)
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
struct SheetOps;
struct ClipSheet
{
    int Height()
    {
        return h;
    }
    SheetOps *ops;
    int unused, w, h, depth, more[3];
    Rect box, clip;
    void Stretch(Rect, ClipSheet *, Rect);
    void Mode(int, int);
    void Draw(int, int, ClipSheet *, Rect);
};
struct SheetOps
{
    void *pad[7];
    ClipSheet *(ClipSheet::*Make)(int, int);
    void *gap[2];
    int *(ClipSheet::*Color)(int *, int, int, int);
};
struct ClipHost
{
    int pad[7];
    ClipSheet *screen;
    void Acquire(int);
    void Release();
};
extern "C"
{
    extern ClipHost *clipHost;
    int boxMagnitude(int);
}
struct ClipPic
{
    char pad[40];
    int flags;
    char rest[4];
    ClipPic(char *, int);
    ~ClipPic();
    ClipSheet *Get(int, int);
};
struct ImageStrip
{
    char pad[12];
    ClipSheet *image;
    char gap[20];
    int state;
    char more[272];
    int end;
    void Set(ClipSheet *, int, int, int, int, int, int);
    ImageStrip(char *, int, int, int, int, int);
};
ImageStrip::ImageStrip(char *file, int count, int x, int y, int w, int h)
{
    state = 0;
    image = 0;
    end = 0;
    if (count > 0)
    {
        ClipPic a(file, 0);
        ClipSheet *b;
        Rect c, d, e, f, g;
        int i;
        ClipSheet *j;
        SheetOps *k;
        ClipSheet *l, *m;
        Field();
        Field();
        b = a.Get(1, clipHost->screen->depth);
        if (b)
        {
            j = clipHost->screen;
            Field();
            k = j->ops;
            Field();
            Field();
            image = (j->*k->Make)(b->w, b->h);
            Field();
            if (a.flags & 1)
            {
                c = b->box;
                Field();
                l = image;
                e = l->box;
                Field();
                d.Set(c.l, c.b, c.r, c.t);
                Field();
                image->Stretch(e, b, d);
            }
            else
            {
                f = b->box;
                Field();
                m = image;
                g = m->box;
                Field();
                image->Stretch(g, b, f);
            }
            Set(image, count, x, y, w, h, *(image->*image->ops->Color)(&i, 252, 0, 252));
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x403f80
inline void Field()
{
    return;
}
struct ControlBounds
{
    int l, t, r, b;
    ControlBounds()
    {
        l = t = r = b = 0;
        return;
    }
};
struct ViewWindow
{
    virtual ~ViewWindow();
    int pad[2], style, unused;
    ControlBounds rect;
    char gap[96];
    void Build(int, int, int, int, void *, int, int);
    ViewWindow(void *p)
    {
        style = 0;
        Build(0, 0, 0, 0, p, -1, 0);
        return;
    }
    void Move(int, int);
    void Resize(int, int, int);
    void Show();
};
extern "C" void *loadView(int, int);
struct SceneControl : ViewWindow
{
    void *image, *back;
    int id, mode, a, b, c;
    ControlBounds normal, down, over, active;
    int speed, timer;
    virtual ~SceneControl();
    void Setup();
    SceneControl(void *, int, int, int, int, int);
};
SceneControl::SceneControl(void *p, int index, int asset, int u, int v, int flags) : ViewWindow(p)
{
    mode = 0;
    Field();
    style = flags;
    a = 0;
    b = 0;
    timer = 0;
    speed = 20;
    id = index;
    image = loadView(0, asset);
    back = image;
    Setup();
    Field();
    Field();
    Move(normal.l, normal.t);
    Field();
    Field();
    Resize(normal.r, normal.b, 1);
    Show();
    mode = 2;
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x461f30
inline void Field()
{
    return;
}
struct BagIcon
{
    short id;
    char *pixels, *palette;
    char flag;
};
struct IconLayer
{
    int pad[37];
    char *palette;
    char extra[96];
    IconLayer(int, int, char *, char *);
    void Size(int, int);
};
struct IconWM
{
    int pad[7];
    IconLayer *screen;
};
extern "C"
{
    extern IconWM *iconWM;
    void *memset(void *, int, unsigned);
}
struct IconBag
{
    char *palette;
    IconLayer *layer;
    int current;
    char gap[12];
    char *rows, *block;
    char unused[90];
    short positions[120];
    BagIcon icons[36];
    BagIcon *first;
    int cols, lines, capacity;
    char more[24];
    short selected;
    IconBag();
};
IconBag::IconBag()
{
    BagIcon *a;
    char *b;
    short *c;
    short d;
    int e;
    short f, g;
    int h;
    short i, j;
    rows = new char[224];
    block = new char[0x24900];
    layer = new IconLayer(56, 56, rows, block);
    layer->Size(56, 56);
    palette = layer->palette;
    first = icons;
    current = 0;
    selected = -1;
    memset(icons, 0, 396);
    a = icons;
    b = block;
    for (e = 0; e < 36; e++)
    {
        a->id = -1;
        a->palette = b;
        a->pixels = b + 1024;
        b += 4160;
        a++;
    }
    Field();
    Field();
    if (((int *)iconWM->screen)[2] == 800)
    {
        cols = 5;
        lines = 6;
        capacity = 30;
        d = 48;
        g = 160;
        i = 70;
        j = 67;
    }
    else
    {
        cols = 4;
        lines = 5;
        capacity = 20;
        d = 48;
        g = 128;
        i = 64;
        j = 64;
    }
    c = positions;
    f = g;
    for (h = 0; cols > h; h++)
    {
        g = f;
        for (e = 0; lines > e; e++)
        {
            *c = d;
            c++;
            *c = g;
            c++;
            *c = d + 55;
            c++;
            *c = g + 55;
            c++;
            g += j;
        }
        d = (i - 0) + d;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x42a850
inline void Field()
{
    return;
}
struct ControlBounds
{
    int l, t, r, b;
    ControlBounds()
    {
        l = t = r = b = 0;
        return;
    }
};
struct ViewWindow
{
    virtual ~ViewWindow();
    int pad[2], style, unused;
    ControlBounds rect;
    char gap[96];
    void Build(int, int, int, int, void *, int, int);
    ViewWindow(void *p)
    {
        style = 0;
        Build(0, 0, 0, 0, p, -1, 2);
        return;
    }
    void Move(int, int);
    void Resize(int, int, int);
    void Raise();
};
struct ChoiceFont
{
    char *info;
};
struct ChoiceFiles
{
    ChoiceFont *Font(char *, char *);
};
struct ChoiceOptions
{
    char pad[388];
    int flags;
};
struct ChoiceScreen
{
    int pad[2], width, height;
};
struct ChoiceWM
{
    int pad[7];
    ChoiceScreen *screen;
};
struct ChoiceLine
{
    int pad[4];
    ChoiceLine();
};
extern "C"
{
    extern ChoiceWM *choiceWM;
    extern ChoiceOptions *choiceOptions;
    extern ChoiceFiles *choiceFiles;
    extern char choiceArt[], choiceFontName[], choiceFontFile[];
    extern int choiceMargin, choiceInset;
    void *readChoice(int, char *);
    void *memset(void *, int, unsigned);
}
inline int ChoiceFlags()
{
    return choiceOptions->flags;
}
struct ChoicePanel : ViewWindow
{
    char items[410];
    int active;
    void *art;
    int index;
    ChoiceFont *font;
    ChoiceLine lines[5];
    ControlBounds area;
    int a, b, height, space, c, d, x, y;
    virtual ~ChoicePanel();
    ChoicePanel(void *);
};
ChoicePanel::ChoicePanel(void *p) : ViewWindow(p)
{
    memset(items, 0, 410);
    a = 0;
    b = 250;
    c = -1;
    active = 0;
    index = 0;
    art = readChoice(0, choiceArt);
    d = 0;
    font = choiceFiles->Font(choiceFontFile, choiceFontName);
    Field();
    height = font->info[9];
    space = height / 8;
    height += space * 2;
    Field();
    if ((choiceOptions->flags & 1) && !(ChoiceFlags() & 128))
    {
        choiceMargin = 2;
        choiceInset = 3;
    }
    Field();
    Field();
    x = choiceWM->screen->width - 252;
    Field();
    Field();
    y = choiceWM->screen->height - (height * 5 + choiceMargin * 2);
    Move(x, y);
    Raise();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50415a
struct ViewMatrix
{
    float v[16];
    void Identity();
    ViewMatrix()
    {
        Identity();
        return;
    }
};
struct ViewPlane
{
    float v[4];
    ViewPlane();
};
struct VisibleItem
{
    int v[12];
    VisibleItem();
};
extern "C"
{
    extern float viewRatio, viewDivisor;
}
struct ViewVolume
{
    float type;
    float scale, unused, aspect, width, focal, cx, cy;
    ViewMatrix matrix0, matrix1, matrix2, matrix3, matrix4, matrix5, matrix6, matrix7, matrix8, matrix9, matrix10;
    ViewPlane planes[5], transformed[5];
    int gap, a, b, c, d, e, f, g, h, i, j, k, l;
    char *data;
    int extra;
    char *first, *second;
    int more[2];
    VisibleItem *items;
    int state;
    void Init();
    ViewVolume(float, float, float, float, float);
};
ViewVolume::ViewVolume(float w, float ht, float x, float y, float mode)
{
    state = 0;
    scale = 1;
    aspect = ht / w;
    type = mode;
    width = w;
    focal = ((float *)&w)[0] * viewRatio;
    cx = w / viewDivisor + x;
    cy = ht / viewDivisor + y;
    Init();
    a = 0;
    b = 0;
    h = 0;
    d = 0;
    e = 0;
    i = 0;
    data = new char[0xa0280];
    first = new char[0x6590];
    second = new char[0x6590];
    items = new VisibleItem[16000];
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47814b
inline void Field()
{
    return;
}
struct NavButton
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
    virtual int Hit(int, int);
    char pad[32];
    int id;
};
struct NavCursor
{
    void Get(int *, int *);
};
struct NavHost
{
    char pad[212];
    NavCursor *cursor;
    void Stop(int, void *);
    void Start(int, int, void *);
};
struct NavControls
{
    void Read(char *);
};
struct NavEngine
{
    void Stop();
    void Up();
    void Down();
    void Move4(float);
    void Move6(float);
    void Move0(float);
    void Move2(float);
    void Move9(float);
    void Move11(float);
    void Move10(float);
    void Move12(float);
    void Move8(float);
    void Move7(float);
};
extern "C"
{
    extern NavControls navControls;
    extern NavHost *navHost;
    extern NavEngine *navEngine;
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}
struct NavPanel
{
    char pad[332];
    int active, action;
    void Reset(int);
    void Button(NavButton *, int);
};
void NavPanel::Button(NavButton *p, int msg)
{
    int a, b, c;
    float d;
    int e, f;
    char g[20];
    int h;
    Field();
    if (0)
        return;
    a = p->id;
    Field();
    if (msg == 102)
    {
        if (a == 3)
        {
            navHost->cursor->Get(&b, &c);
            if (p->Hit(b, c))
                Reset(1);
        }
        else
        {
            if (active)
            {
                active = 0;
                navHost->Stop(80, this);
                navControls.Read(g);
                d = 1;
                f = GetAsyncKeyState(g[14]);
                if (f)
                    d = 2;
                e = GetAsyncKeyState(g[12]);
                if (e)
                    d = 1.5;
                h = GetAsyncKeyState(g[15]);
                if (h)
                    d = 0.25;
                switch (action)
                {
                case 4:
                    navEngine->Move4(d);
                    break;
                case 6:
                    navEngine->Move6(d);
                    break;
                case 0:
                    navEngine->Move0(d);
                    break;
                case 2:
                    navEngine->Move2(d);
                    break;
                case 9:
                    navEngine->Move9(d);
                    break;
                case 11:
                    navEngine->Move11(d);
                    break;
                case 10:
                    navEngine->Move10(d);
                    break;
                case 12:
                    navEngine->Move12(d);
                    break;
                case 8:
                    navEngine->Move8(d);
                    break;
                case 7:
                    navEngine->Move7(d);
                    break;
                default:
                    navEngine->Stop();
                    break;
                }
            }
            else
                navEngine->Stop();
        }
    }
    else if (msg == 101)
    {
        active = 0;
        action = a;
        switch (action)
        {
        case 5:
            navEngine->Up();
            break;
        case 1:
            navEngine->Down();
            break;
        case 4:
        case 6:
        case 0:
        case 2:
        case 9:
        case 11:
        case 10:
        case 12:
        case 8:
        case 7:
            active = 1;
            navHost->Start(80, 80, this);
            break;
        }
    }
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fd62c
struct TextureDesc
{
    int size, flags, height, width, pitch, pad[4];
    char *pixels;
    int tail[17];
};
struct TexturePixels
{
    int stride, pad[6];
    void *entries;
    char *pixels;
};
struct TexPalette;
struct PaletteAPI
{
    void *pad[6];
    int(__stdcall *SetEntries)(TexPalette *, int, int, int, void *);
};
struct TexPalette
{
    PaletteAPI *ops;
};
struct TexSurface;
struct SurfaceCalls
{
    void *pad[20];
    int(__stdcall *GetPalette)(TexSurface *, TexPalette **);
    void *gap[4];
    int(__stdcall *Lock)(TexSurface *, int, TextureDesc *, int, int);
    void *more[6];
    int(__stdcall *Unlock)(TexSurface *, int);
};
struct TexSurface
{
    SurfaceCalls *ops;
};
struct TextureRecord
{
    TexSurface *surface;
    int gap[2], id, pad[4];
};
struct TextureMode
{
    int pad[33], depth;
};
extern "C"
{
    void *memcpy(void *, const void *, unsigned);
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
    extern char texLock[], texLocked[], texUnlock[], texGet[], texSet[];
}
struct TextureDriver
{
    int pad, error;
    char gap[0xc6c - 8];
    TextureMode *mode;
    int unused;
    TextureRecord textures[255];
    char more[28];
    int count;
    void Report(int, char *);
    int ReplaceTexture(int, TexturePixels *);
};
int TextureDriver::ReplaceTexture(int id, TexturePixels *p)
{
    TexSurface *a;
    int b, c, d;
    TextureDesc e;
    char *f;
    int g, h, i, j;
    TexPalette *k;
    char *l;
    if (mode->depth != 8)
        return 0;
    g = -1;
    for (h = 0; count > h; h++)
        if (textures[h].id == id)
        {
            g = h;
            break;
        }
    if (g == -1)
    {
        error = 0x80070057;
        return error;
    }
    a = textures[g].surface;
    e.size = 108;
    error = a->ops->Lock(a, 0, &e, 2048, 0);
    if (error)
    {
        Report(error, texLock);
        return error;
    }
    d = 8;
    j = e.height;
    c = e.width;
    i = e.pitch;
    l = e.pixels;
    f = p->pixels;
    OutputDebugStringA(texLocked);
    for (b = 0; (b - 0) < j; b++)
    {
        memcpy(l, f, c);
        f += p->stride;
        l += i;
    }
    error = a->ops->Unlock(a, 0);
    if (error)
    {
        Report(error, texUnlock);
        return error;
    }
    error = a->ops->GetPalette(a, &k);
    if (error)
    {
        Report(error, texGet);
        return error;
    }
    error = k->ops->SetEntries(k, 0, 0, 256, p->entries);
    if (error)
    {
        Report(error, texSet);
        return error;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x440ec3
inline void Field()
{
    return;
}
struct SaveFooter
{
    unsigned bytes, span, id, tag;
};
extern "C"
{
    __declspec(dllimport) int __stdcall OpenFile(char *, char *, int);
    __declspec(dllimport) long __stdcall _llseek(int, long, int);
    __declspec(dllimport) unsigned __stdcall _lwrite(int, char *, unsigned);
    __declspec(dllimport) unsigned __stdcall _lread(int, char *, unsigned);
    __declspec(dllimport) int __stdcall _lclose(int);
    int lookupSave(int, unsigned, SaveFooter *, int *);
    void *memset(void *, int, unsigned);
    int saveEntry(char *name, char *data, unsigned size, unsigned id)
    {
        unsigned a;
        char *b;
        char c[136];
        SaveFooter d;
        int e, f;
        unsigned g, h, i, j;
        char *k, *l, *m, *n;
        a = size + 512;
        a -= -(-(a & 511));
        if (a - size < 16)
            a += 512;
        b = new char[512];
        if (!b)
            return 0;
        e = OpenFile(name, c, 18);
        if (e != -1)
        {
            if (lookupSave(e, id, &d, &f))
            {
                if (d.span >= a)
                    a = d.span;
                else if (f)
                {
                    i = _llseek(e, 0, 1);
                    h = d.span + i;
                    j = _llseek(e, 0, 2);
                    do
                    {
                        _llseek(e, h, 0);
                        _lread(e, b, 512);
                        _llseek(e, i, 0);
                        _lwrite(e, b, 512);
                        h += 512;
                        i += 512;
                    } while (j > h);
                    Field();
                }
                Field();
            }
            _lwrite(e, data, size);
            memset(b, 33, 512);
            g = a - (size + 16);
            while (g > 0)
            {
                if (g > 512)
                {
                    _lwrite(e, b, 512);
                    g -= 512;
                }
                else
                {
                    _lwrite(e, b, g);
                    g = 0;
                }
            }
            d.bytes = size;
            d.span = a;
            d.id = id;
            d.tag = 0x544f4f46;
            _lwrite(e, (char *)&d, 16);
            _lclose(e);
            k = b;
            m = k;
            ::operator delete(m);
            return 1;
        }
        l = b;
        n = l;
        ::operator delete(n);
        return 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x402a4e
inline void Field()
{
    return;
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
    virtual void Set(char *, int);
    virtual char *Text();
    char pad[32];
    int id;
};
struct DriveOptions
{
    char pad[341], letters[27], chosen[8];
    int count;
};
struct DriveOwner
{
    void Restore(int);
};
extern "C"
{
    extern DriveOptions *driveOptions;
    extern char drivePrev[], driveNext[];
    int sprintf(char *, const char *, ...);
    unsigned strlen(const char *);
    void *memchr(const void *, int, unsigned);
}
struct DriveDialog
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    char pad[261];
    DriveOwner *owner;
    DriveLabel *Child(int);
    void End(int);
    void Click(DriveLabel *, int);
};
void DriveDialog::Click(DriveLabel *button, int msg)
{
    int a;
    DriveLabel *b;
    int c;
    char *d;
    int e;
    char *f, g[8];
    int h;
    char *i, *j;
    DriveLabel *k;
    struct
    {
        DriveOptions *options;
        int value;
        DriveLabel *label;
        char *text, *list;
        int len;
        char buf[8], *ptr;
    } l;
    a = button->id;
    Field();
    switch (a)
    {
    case 2:
        owner->Restore(1);
        End(0);
        break;
    case 1:
        e = driveOptions->count;
        Field();
        for (c = 0; e > c; c++)
        {
            b = Child(c + 2820);
            if (!b)
                break;
            d = b->Text();
            *(char *)&l.value = *d;
            l.options = driveOptions;
            l.options->chosen[c - 0] = *(char *)&l.value;
            Field();
        }
        owner->Restore(0);
        End(0);
        break;
    case 9:
        v5();
        break;
    case 2810:
    case 2811:
    case 2812:
    case 2813:
    case 2814:
        k = Child(a + 10);
        j = k->Text();
        Field();
        i = driveOptions->letters;
        h = strlen(i);
        f = (char *)memchr(i, *j, h);
        if (f)
        {
            if (i != f)
                f--;
            else
                f = i + h - 1;
        }
        else
            f = i;
        sprintf(g, drivePrev, *f);
        k->Set(g, 0);
        break;
    case 2800:
    case 2801:
    case 2802:
    case 2803:
    case 2804:
        l.label = Child(a + 20);
        l.text = l.label->Text();
        Field();
        l.list = driveOptions->letters;
        l.len = strlen(l.list);
        l.ptr = (char *)memchr(l.list, *l.text, l.len);
        if (l.ptr)
        {
            if (l.list + l.len - 1 != l.ptr)
                l.ptr++;
            else
                l.ptr = l.list;
        }
        else
            l.ptr = l.list;
        sprintf(l.buf, driveNext, *l.ptr);
        l.label->Set(l.buf, 0);
        break;
    }
    return;
}
#endif
