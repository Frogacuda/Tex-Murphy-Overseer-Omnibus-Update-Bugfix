#pragma pack(1)
#if RETAIL_ROUTINE == 0x4fc26a
struct TexDesc
{
    int size, flags, height, width, pitch, pad[4];
    void *pixels;
    int more[16], caps;
};
struct TexKey
{
    int low, high;
};
struct TexSurf
{
    virtual int __stdcall v0();
    virtual int __stdcall AddRef();
    virtual int __stdcall Release();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall Attached(int *, TexSurf **);
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall v20();
    virtual int __stdcall v21();
    virtual int __stdcall v22();
    virtual int __stdcall v23();
    virtual int __stdcall v24();
    virtual int __stdcall Lock(int, TexDesc *, int, int);
    virtual int __stdcall v26();
    virtual int __stdcall v27();
    virtual int __stdcall v28();
    virtual int __stdcall Key(int, TexKey *);
    virtual int __stdcall v30();
    virtual int __stdcall Palette(void *);
    virtual int __stdcall Unlock(int);
};
struct TexLevel
{
    int w, h, pad[3], flags, more[3];
};
struct TexMip
{
    int count, start, index[3];
};
struct TexBank
{
    char pad[0x84];
    TexLevel *levels;
    int gap;
    TexMip *mips;
    void High(int, int, void *, int);
    void Low(int, int, int *, void *, int);
};
struct TexFactory
{
    int Make(TexDesc *, TexSurf **, int);
    int Chain(TexSurf **, TexDesc *, int);
};
struct TexFormat
{
    char pad[0x84];
    int depth;
};
extern "C"
{
    extern int mipEnabled, texMask;
    extern char texMsgA[], texMsgB[], texMsgC[], texMsgD[], texMsgE[], texMsgF[], texMsgG[], texMsgH[];
}
struct TexLoader
{
    int pad, error;
    char gap[0x158];
    TexFactory *factory;
    int device;
    char gap2[0x38];
    int video;
    char gap3[0xc6c - 0x1a4];
    TexFormat *format;
    void Report(int, char *);
    void *Palette(int, int, int *);
    int Load(TexSurf **, void **, TexBank *, int);
};
int TexLoader::Load(TexSurf **out, void **pal, TexBank *bank, int index)
{
    int a;
    TexSurf *b;
    int c;
    TexDesc d;
    int e;
    TexDesc f;
    TexSurf *g;
    int h;
    void *i;
    TexSurf *j;
    TexMip *k;
    TexLevel *l;
    int m, n;
    struct
    {
        TexKey key;
        int height, unused, blue, caps, green, colors[256];
    } o;
    o.unused = 0;
    if (!out || !bank)
    {
        error = 0x80070057;
        Report(error, texMsgA);
        return error;
    }
    if (!format)
    {
        error = 0x80004001;
        return error;
    }
    k = bank->mips + index;
    l = bank->levels + k->index[k->start];
    o.height = l->h;
    e = l->w;
    n = format->depth;
    if (n == 15)
        n = 16;
    if (mipEnabled == 1)
        h = k->count - k->start;
    else
        h = 1;
    if (!pal && (n == 8 || n == 4))
    {
        error = 0x80070057;
        Report(error, texMsgB);
        return error;
    }
    f = *(TexDesc *)format;
    f.flags |= 7;
    f.caps |= 0x1000;
    if (f.caps & 0x4000)
        f.caps -= 0x4000;
    if (video)
        f.caps |= 0x800;
    else
    {
        if (f.caps & 0x800)
            f.caps -= 0x800;
        f.caps |= 0x20004000;
    }
    f.height = o.height;
    f.width = e;
    f.pitch = n / 8 * e;
    if (h == 1)
    {
        error = factory->Make(&f, &b, 0);
        if (error)
        {
            Report(error, texMsgC);
            return error;
        }
    }
    else
    {
        error = factory->Chain(&b, &f, h);
        if (error)
        {
            h = 0;
            error = factory->Make(&f, &b, 0);
            if (error)
            {
                Report(error, texMsgD);
                return error;
            }
        }
    }
    o.caps = 0x401000;
    d.size = 108;
    c = 0;
    j = b;
    j->AddRef();
    error = 0;
    while (!error)
    {
        c++;
        a = k->start + c - 1;
        error = j->Lock(0, &d, 1, 0);
        if (error)
        {
            Report(error, texMsgE);
            return error;
        }
        if (n == 16)
            bank->High(index, a, d.pixels, d.pitch);
        else
            bank->Low(index, a, o.colors, d.pixels, d.pitch);
        j->Unlock(0);
        if (n == 8)
        {
            i = Palette(device, n, o.colors);
            if (!i)
            {
                error = 1;
                Report(error, texMsgF);
                return error;
            }
            error = j->Palette(i);
            if (error)
            {
                Report(error, texMsgG);
                return error;
            }
            if (c == 1)
                *pal = i;
        }
        if (l->flags & 1)
        {
            switch (format->depth)
            {
            case 8:
                if (!texMask)
                {
                    o.key.low = 0;
                    o.key.high = 0;
                }
                else
                {
                    o.key.low = 255;
                    o.key.high = 255;
                }
                j->Key(8, &o.key);
                break;
            case 15:
                m = 31;
                o.green = 0;
                o.blue = 31;
                o.key.low = (o.green << 5) + (m << 10) + o.blue;
                o.key.high = o.key.low;
                j->Key(8, &o.key);
                break;
            case 16:
                m = 31;
                o.green = 0;
                o.blue = 31;
                o.key.low = (o.green << 5) + (m << 11) + o.blue;
                o.key.high = o.key.low;
                j->Key(8, &o.key);
                break;
            }
        }
        error = j->Attached(&o.caps, &g);
        j->Release();
        j = g;
    }
    if (error && error != 0x887600ff)
    {
        Report(error, texMsgH);
        return error;
    }
    *out = b;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x40c1ad
inline void Field()
{
    return;
}
struct SoundSlider
{
    char data[241];
    SoundSlider(int, int, int, int, void *, int, int);
    void Range(int, int, int);
    void Value(int);
    void Skin(int, int, int, int, int, int, int, int);
};
struct OptionsClip
{
    char pad[296];
    OptionsClip(int, int, int, int, int, int, int, int);
    ~OptionsClip();
};
struct VideoChoice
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
    virtual void Hide();
    void Set(int);
    void Check(int);
};
struct VideoScreen
{
    int pad[2], w, h;
};
struct VideoManager
{
    int pad[7];
    VideoScreen *screen;
};
struct VideoPreferences
{
    char pad[0x12d];
    int fps, mode, bi, tri, mip, sound, env, detail, software, anim;
    char extra[0x27];
    int type, play;
};
struct VideoCaps
{
    int pad[24], first, last;
};
extern "C"
{
    extern VideoPreferences *videoOptions;
    extern int videoCurrent, videoModes[], videoFixed, videoAllowed, videoCount;
    extern VideoManager *videoManager;
    int boxMagnitude(int);
}
struct VideoMenu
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
    int pad[4], l, t, r, b;
    char gap[221];
    VideoCaps *caps;
    SoundSlider *slider;
    int back, parts[3];
    VideoChoice *Get(int);
    void Setup();
};
void VideoMenu::Setup()
{
    int a;
    VideoChoice *b;
    int c;
    OptionsClip d(0, 0, 0, 0, 0, -1, -1, 0);
    int e;
    VideoChoice *f, *g;
    b = Get(0xacd);
    Field();
    b->Set(videoOptions->fps);
    c = videoOptions->mode;
    Field();
    if (videoCurrent - 0 - 0 != c)
        c = videoCurrent;
    if (c >= 0 && c < 5)
        a = videoModes[c];
    else
        a = videoModes[4];
    if (!videoFixed && videoAllowed)
    {
        f = Get(a + 0xacf);
        f->Check(1);
        Field();
    }
    else
    {
        f = Get(0xacf);
        f->Hide();
        f = Get(0xad0);
        f->Hide();
        g = Get(0x83b);
        g->Hide();
    }
    if (videoCurrent != 3)
    {
        f = Get(0x960);
        f->Hide();
        f = Get(0x961);
        f->Hide();
        f = Get(0x962);
        f->Hide();
        g = Get(0x840);
        g->Hide();
        b = Get(0xad4);
        Field();
        b->Set(videoOptions->tri);
        b = Get(0xad3);
        Field();
        b->Set(videoOptions->bi);
        b = Get(0xad5);
        Field();
        b->Set(videoOptions->mip);
    }
    else
    {
        b = Get(0xad4);
        b->Hide();
        g = Get(0x83d);
        g->Hide();
        b = Get(0xad3);
        b->Hide();
        g = Get(0x83c);
        g->Hide();
        b = Get(0xad5);
        b->Hide();
        g = Get(0x83e);
        g->Hide();
        Field();
        f = Get(videoOptions->software + 0x960);
        f->Check(1);
        Field();
    }
    b = Get(0xad6);
    Field();
    b->Set(videoOptions->sound - 2);
    b = Get(0xadc);
    Field();
    b->Set(videoOptions->env);
    b = Get(0x841);
    Field();
    b->Set(videoOptions->anim);
    Field();
    if (videoOptions->type == 1)
    {
        Field();
        f = Get(videoOptions->play + 0x836);
        f->Check(1);
        Field();
    }
    else
    {
        g = Get(0x838);
        g->Hide();
        f = Get(0x836);
        f->Hide();
        f = Get(0x837);
        f->Hide();
    }
    b = Get(0xace);
    if (videoCount >= 1)
        b->Set(caps->first);
    else
    {
        b->Hide();
        g = Get(0xadb);
        g->Hide();
    }
    b = Get(0xad7);
    if (videoCount >= 3)
        b->Set(caps->last);
    else
    {
        b->Hide();
        Get(0xada)->Hide();
    }
    slider = new SoundSlider(62, 195, 18, 194, this, 0xa28, 0);
    slider->Range(0, 109, 10);
    Field();
    slider->Value(100 - videoOptions->detail);
    slider->Skin(parts[0], 2, parts[1], -13, parts[2], 2, back, 0);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Move((videoManager->screen->w - (boxMagnitude(r - l) + 1)) / 2,
         (videoManager->screen->h - (boxMagnitude(this->b - t) + 1)) / 2);
}
#endif

#if RETAIL_ROUTINE == 0x4ed963
inline void Field()
{
    return;
}
struct LoadMeter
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
    virtual ~LoadMeter();
    char pad[542];
    LoadMeter(int, float, char *, char *);
    void Show();
    void Close();
};
struct LoadObject
{
    char pad[464];
    int Id();
};
struct LoadScene
{
    char pad[56];
    int count;
    char rest[28];
    int textures, objects;
    char gap[40];
    LoadObject *list;
    char gap2[36];
    float distance;
    char tail[384];
    LoadScene(char *, unsigned, int, int);
    void Detail(int);
    void Ready();
};
struct LoadSlot
{
    int id, flags;
};
struct LoadRenderer
{
    virtual void v0();
    virtual int Depth();
    virtual int Accelerated();
    virtual void extra0();
    virtual void extra1();
    virtual void extra2();
    virtual void extra3();
    virtual void extra4();
    virtual void extra5();
    virtual void extra6();
    virtual void extra7();
    virtual int Upload(LoadScene *, int, LoadSlot *);
    int pad[2], hardware;
    char rest[0x144];
    unsigned budget;
};
struct LoadCamera
{
    char pad[0x3b0];
    float distance;
    void Reset();
};
struct LoadSettings
{
    char pad[0x149];
    int detail;
};
struct LoadCursor
{
    void Select(int);
};
struct LoadScreen
{
    int pad, owner;
    char gap[204];
    LoadCursor *cursor;
};
struct LoadText
{
    void Get(int, char *, int);
};
struct LoadMusic
{
    void Play(int);
};
struct LoadDisplay
{
    void Format(int *, int *, int *);
};
extern "C"
{
    extern LoadMusic *loadMusic;
    extern LoadText *loadText;
    extern LoadScreen *loadScreen;
    extern LoadSettings *loadPrefs;
    extern LoadDisplay *loadDisplay;
    extern LoadMeter *loadMeter;
    extern float loadHundred;
    extern int mipEnabled, loadRed, loadGreen, loadApp;
    char *strcpy(char *, const char *);
    int sprintf(char *, const char *, ...);
    void loadAdvance(float);
    void loadPump();
    void loadBegin(int);
    void loadEnd(int);
}
struct LoadWorld
{
    int pad[2];
    char name[256];
    int scene, active;
    LoadRenderer *renderer;
    LoadCamera *camera;
    LoadScene *world;
    int *indices;
    int gap;
    LoadSlot textures[269];
    int detail;
    LoadSlot objects[256];
    void Clear();
    int Enter(char *, int, int);
};
int LoadWorld::Enter(char *file, int id, int level)
{
    char a[128];
    int b;
    char c[128];
    int d;
    float e;
    char f[128];
    float g;
    int h, i;
    float j;
    int k, l, m;
    unsigned n;
    struct
    {
        int reserved, depth, flags, extra;
    } o;
    if (!file)
        return 0x80070057;
    loadMusic->Play(0);
    detail = level;
    active = 1;
    strcpy(name, file);
    scene = id;
    Clear();
    loadScreen->cursor->Select(6);
    loadText->Get(scene + 5000, a, 128);
    loadText->Get(16017, c, 128);
    sprintf(f, c, a);
    loadMeter = new LoadMeter(loadScreen->owner, (Field(), 100.0f), f, file);
    loadMeter->Show();
    Field();
    g = loadPrefs->detail / loadHundred;
    Field();
    e = (float)renderer->budget;
    n = (unsigned)e * g;
    if (n < 0x400000)
        n = 0x400000;
    o.depth = renderer->Depth();
    m = renderer->Accelerated();
    o.flags = 0;
    if (m)
        o.flags |= 1;
    if (o.depth == 15)
        o.flags |= 2;
    if (o.depth == 16)
        o.flags |= 4;
    world = new LoadScene(file, n, o.flags, mipEnabled == 1);
    if (!world)
    {
        loadMeter->Close();
        delete loadMeter;
        loadMeter = 0;
        loadScreen->cursor->Select(5);
        active = 0;
        return -1;
    }
    if (renderer->hardware)
        world->Detail(detail + 2);
    else
        world->Detail(detail);
    camera->distance = world->distance;
    camera->Reset();
    for (h = 0; world->objects > h; h++)
    {
        objects[h].flags = 0;
        objects[h].id = world->list[h].Id();
    }
    indices = new int[world->count + 1];
    j = loadHundred / world->textures;
    for (k = 0; world->textures > k && loadMeter; k++)
    {
        l = renderer->Upload(world, k, textures + k);
        if (l)
        {
            loadMeter->Close();
            delete loadMeter;
            loadMeter = 0;
            loadScreen->cursor->Select(5);
            active = 0;
            return -1;
        }
        loadAdvance(j);
        if (k % 10 == 9)
            loadPump();
    }
    if (loadMeter)
    {
        world->Ready();
        loadMeter->Close();
        delete loadMeter;
        loadMeter = 0;
    }
    i = 0;
    b = 0;
    d = 0x20000000;
    loadDisplay->Format(&d, &i, &b);
    loadRed = i;
    loadGreen = b;
    loadScreen->cursor->Select(5);
    loadBegin(loadApp);
    loadEnd(loadApp);
    active = 0;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x42577a
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 < vb)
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
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char r, g, b;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
    TableInk();
};
struct TravelFont
{
    char pad[19];
    short height;
};
struct TravelPort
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
    virtual TableInk RGB(int, int, int);
    virtual TableInk Color(TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more;
    TravelFont *font;
    int pad3[27], ink;
    void Ink(int a)
    {
        ink = a;
        return;
    }
    void Blit(int, int, TravelPort *, TableRect);
    void Stretch(TableRect, TravelPort *, TableRect);
    void Line(int, int);
    void SetFont(TravelFont *f)
    {
        font = f;
        return;
    }
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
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
struct TravelPage
{
    char data[48];
    TravelPage(char *, char *, int);
    ~TravelPage();
    TravelPort *Read(int, int);
};
struct TravelText
{
    void Get(int, char *, int);
    TravelFont *Font(int);
    void Release(TravelFont *);
};
struct TravelScreen
{
    int pad[2], w, h, bits;
};
struct TravelDisplay
{
    int pad[7];
    TravelScreen *screen;
};
struct TravelEntry
{
    char id, rest[8];
};
extern "C"
{
    extern TravelEntry travelList[];
    extern TravelText *travelText;
    extern TravelDisplay *travelDisplay;
    extern char travelFormat[], travelArchive[];
    int boxMagnitude(int);
    int sprintf(char *, const char *, ...);
    char *travelWrap(char *, int, int, char *, int *, TravelFont *, int);
}
struct TravelPicture
{
    int pad[2];
    TravelPort *back, *port;
    char gap[24];
    signed char current;
    char rest[185];
    short *coords;
    void Show(int);
};
void TravelPicture::Show(int index)
{
    int a;
    char *b;
    int c;
    TableRect d;
    int e;
    char f[80];
    int g;
    short *h;
    int i, j, k, l, m;
    struct
    {
        TravelFont *font;
        int width;
    } n;
    int o;
    if (current == index)
        return;
    m = current;
    if (m < 0)
        c = m;
    else
        c = travelList[m].id;
    if (index < 0)
        i = -2;
    else
        i = travelList[index].id;
    current = index;
    if (c == i)
        return;
    h = coords + 48;
    j = *h;
    h++;
    l = *h;
    h++;
    k = *h;
    h++;
    o = *h;
    d.Set(j, l, k, o);
    {
        struct
        {
            char name[16];
            int x;
            char line[80];
        } p;
        if (i < 0)
        {
            port->Blit(j, l, back, d);
            travelText->Get(83, f, 80);
            n.font = travelText->Font(30008);
            port->Ink(port->RGB(252, 0, 252).value);
            port->Blend();
            port->SetFont(n.font);
            port->RGB(224, 224, 224);
            Field();
            Field();
            a = d.t + (boxMagnitude(d.b - d.t) + 1 - n.font->height) / 2;
            Field();
            Field();
            if (travelDisplay->screen->w == 800)
                n.width = 212;
            else
                n.width = 169;
            b = f;
            g = 10;
            do
            {
                b = travelWrap(b, n.width, 0, p.line, &e, n.font, 0);
                if (*b)
                {
                    a -= -(-g);
                    g = 0;
                }
                Field();
                p.x = d.l + (n.width - e) / 2;
                port->Text(p.x, a, p.line);
                a += 20;
            } while (*b);
            travelText->Release(n.font);
            current = -2;
            return;
        }
        port->Ink(port->RGB(252, 0, 252).value);
        port->Blend();
        if (i >= 0)
        {
            sprintf(p.name, travelFormat, i);
            TravelPage q(travelArchive, p.name, 0);
            Field();
            Field();
            TravelPort *r = q.Read(1, travelDisplay->screen->bits);
            port->Stretch(d, r, r->Bounds());
            Field();
            Field();
            if (travelDisplay->screen->w == 640)
            {
                l += 119;
                port->Move(j, l);
                port->Mode(0, -1);
                port->RGB(0, 0, 0);
                port->Line(j + 49, l + 49);
                port->Move(j, l + 1);
                port->Line(j + 48, l + 49);
            }
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x481533
inline void Field()
{
    return;
}
struct RunRGB
{
    char r, g, b;
};
union RunInk {
    RunRGB rgb;
    char bytes[4];
    struct
    {
        unsigned short b : 5, g : 5, r : 5;
    } low;
    struct
    {
        unsigned short b : 5, g : 6, r : 5;
    } high;
};
struct RunDisplay
{
    int data[4], bits, pad[44], rgb, alpha;
};
struct RunTable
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
    virtual void Set(RunInk *, int, int);
};
struct PaletteRuns
{
    char pad[0x98];
    RunTable *table;
    RunDisplay *screen;
    int gap[2];
    RunRGB palette[256];
    void Read(char *, short);
};
void PaletteRuns::Read(char *src, short shift)
{
    short a, b, c;
    RunRGB *d;
    RunInk e[256];
    int f;
    c = 0;
    a = *(short *)src;
    src += 2;
    d = (RunRGB *)src;
    for (; a > 0; a--)
    {
        c += *src;
        src++;
        b = *src;
        src++;
        if (!b)
            b = 256;
        d = (RunRGB *)src;
        Field();
        switch (screen->bits)
        {
        case 8:
            for (f = 0; b > f; f++)
            {
                e[f].rgb = d[f];
            }
            break;
        case 15:
            for (f = 0; b > f; f++)
            {
                e[f].low.r = d[f].r >> (shift + 1);
                e[f].low.g = d[f].g >> (shift + 1);
                e[f].low.b = d[f].b >> (shift + 1);
            }
            break;
        case 16:
            for (f = 0; b > f; f++)
            {
                e[f].high.r = d[f].r >> (shift + 1);
                e[f].high.g = d[f].g >> shift;
                e[f].high.b = d[f].b >> (shift + 1);
            }
            break;
        case 24:
        case 32:
            if (screen->rgb)
            {
                if (screen->alpha)
                {
                    for (f = 0; b > f; f++)
                    {
                        e[f].bytes[1] = d[f].r << (2 - shift);
                        e[f].bytes[2] = d[f].g << (2 - shift);
                        e[f].bytes[3] = d[f].b << (2 - shift);
                        e[f].bytes[0] = 0;
                    }
                }
                else
                {
                    for (f = 0; b > f; f++)
                    {
                        e[f].bytes[0] = d[f].r << (2 - shift);
                        e[f].bytes[1] = d[f].g << (2 - shift);
                        e[f].bytes[2] = d[f].b << (2 - shift);
                    }
                }
            }
            else
            {
                if (screen->alpha)
                {
                    for (f = 0; b > f; f++)
                    {
                        e[f].bytes[3] = d[f].r << (2 - shift);
                        e[f].bytes[2] = d[f].g << (2 - shift);
                        e[f].bytes[1] = d[f].b << (2 - shift);
                        e[f].bytes[0] = 0;
                    }
                }
                else
                {
                    for (f = 0; b > f; f++)
                    {
                        e[f].bytes[2] = d[f].r << (2 - shift);
                        e[f].bytes[1] = d[f].g << (2 - shift);
                        e[f].bytes[0] = d[f].b << (2 - shift);
                    }
                }
            }
            break;
        }
        if (screen->rgb)
        {
            for (f = 0; b > f; f++)
            {
                palette[c + f].r = d[f].r << (2 - shift);
                palette[c + f].g = d[f].g << (2 - shift);
                palette[c + f].b = d[f].b << (2 - shift);
            }
        }
        else
        {
            for (f = 0; b > f; f++)
            {
                palette[c + f].b = d[f].r << (2 - shift);
                palette[c + f].g = d[f].g << (2 - shift);
                palette[c + f].r = d[f].b << (2 - shift);
            }
        }
        table->Set(e, c, b);
        c = (b - 0 - 0 - 0 - 0 - 0) + c;
        src += b * 3;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4d796b
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 < vb)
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
    void Stem(int vl, int vt, int vr, int vb)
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
    void Top(int n)
    {
        t = n - 0 - 0 - 0 - 0 - 0;
        return;
    }
    void Left(int n)
    {
        l = n - 0;
        return;
    }
    void Bottom(int n)
    {
        b = n - 0 - 0 - 0;
        return;
    }
    void Right(int n)
    {
        r = n;
        return;
    }
    void Inset(TableRect &v)
    {
        TableRect a;
        a.Set(v.l - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 + 1,
              v.t + 1, v.r - 1, v.b - 1);
        *this = a;
        return;
    }
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char r, g, b;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
};
struct GroupFace
{
    char pad[9], height;
};
struct GroupFont
{
    GroupFace *face;
    int Width(char *);
};
struct ArrowPort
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
    virtual TableInk *RGB(TableInk *, int, int, int);
    virtual TableInk *Color(TableInk *, TableRGB);
    int pad, w, h, pad2[4];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    GroupFont *font;
    int gap2[9], shade, extra[16], ink;
    void Ink(int n)
    {
        ink = n - 0;
        return;
    }
    void Shade(int n)
    {
        shade = n;
        return;
    }
    TableInk Plot(int, int);
    void Blit(int, int, ArrowPort *, TableRect);
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(TableRect);
    void Text(int, int, char *);
    void Line(int, int);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    TablePoint Move(int q, int w)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = q;
        y = w;
        return a;
    }
};
extern "C"
{
    int boxMagnitude(int);
    extern int arrowDim;
}
struct ArrowControl
{
    int pad[5];
    TableRect box;
    int extra[2], flags;
    char gap[32];
    TableRGB normal, other, fg;
    char more[43];
    ArrowPort *up, *center, *down, *rest;
    TableRect top, bottom;
    void Raised(ArrowPort *, TableRect);
    void Lowered(ArrowPort *, TableRect);
    int Disabled()
    {
        return flags & 8 ? 0 : 1;
    }
    void Shift(TableRect &r, TablePoint &v)
    {
        struct
        {
            TablePoint p;
            int l, t, r, b;
        } s;
        s.p = v;
        s.b = (top.b - 0 - 0 - 0) + s.p.y;
        s.r = top.r + s.p.x;
        s.t = top.t + s.p.y;
        s.l = top.l + s.p.x;
        r.Set(s.l, s.t, s.r, s.b);
        return;
    }
    void Up(ArrowPort *, int);
};
void ArrowControl::Up(ArrowPort *p, int pressed)
{
    TableRect a, b;
    int c, d, e, f;
    TablePoint g;
    TableInk h;
    TableRect i;
    TableInk j;
    TableRect k;
    TableInk l;
    if (up)
    {
        g.x = g.y = 0;
        Field();
        if (pressed)
        {
            Field();
            Field();
            g.x = down->w - (boxMagnitude(bottom.r - bottom.l) + 1);
            Field();
            Field();
            g.y = down->h - (boxMagnitude(bottom.b - bottom.t) + 1);
        }
        p->Ink(p->RGB(&h, 252, 0, 252)->value);
        p->Blend();
        Field();
        Field();
        Field();
        Field();
        {
            Shift(i, g);
            p->Blit(box.l, box.t, up, i);
            return;
        }
    }
    {
        Field();
        Field();
        e = box.l + 1;
        Field();
        Field();
        f = box.t + 1;
        Field();
        Field();
        Field();
        Field();
        b.Set(e, f, e + boxMagnitude(box.r - box.l) - 2, f + boxMagnitude(box.r - box.l) - 2);
        if (pressed)
            Lowered(p, b);
        else
            Raised(p, b);
        p->Mode(0, -1);
        p->Color(&j, normal);
        p->Solid();
        {
            k.Inset(b);
            p->Fill(k);
        }
        Field();
        Field();
        c = e + (boxMagnitude(box.r - box.l) - 1) / 2;
        Field();
        Field();
        d = f + (boxMagnitude(box.r - box.l) - 1) / 2 - 4;
        if (!pressed)
        {
            c++;
            d++;
        }
        if (!Disabled())
            p->Color(&l, fg);
        else
            p->Shade(arrowDim);
        p->Plot(c, d);
        c--;
        d++;
        p->Move(c, d);
        p->Line(c + 2, d);
        c--;
        d++;
        p->Move(c, d);
        p->Line(c + 4, d);
        c--;
        d++;
        p->Move(c, d);
        p->Line(c + 6, d);
        c += 2;
        d++;
        a.Stem(c, d, c + 2, d + 3);
        p->Solid();
        p->Fill(a);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4d822c
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 < vb)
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
    void Outer(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 > vt)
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
    void Stem(int vl, int vt, int vr, int vb)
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
    void Top(int n)
    {
        t = n - 0 - 0 - 0 - 0 - 0;
        return;
    }
    void Left(int n)
    {
        l = n - 0;
        return;
    }
    void Bottom(int n)
    {
        b = n - 0 - 0 - 0;
        return;
    }
    void Right(int n)
    {
        r = n;
        return;
    }
    void Inset(TableRect &v)
    {
        TableRect a;
        a.Set(v.l - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 + 1,
              v.t + 1, v.r - 1, v.b - 1);
        *this = a;
        return;
    }
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char r, g, b;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
};
struct GroupFace
{
    char pad[9], height;
};
struct GroupFont
{
    GroupFace *face;
    int Width(char *);
};
struct ArrowPort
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
    virtual TableInk *RGB(TableInk *, int, int, int);
    virtual TableInk *Color(TableInk *, TableRGB);
    int pad, w, h, pad2[4];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    GroupFont *font;
    int gap2[9], shade, extra[16], ink;
    void Ink(int n)
    {
        ink = n - 0;
        return;
    }
    void Shade(int n)
    {
        shade = n;
        return;
    }
    TableInk Plot(int, int);
    void Blit(int, int, ArrowPort *, TableRect);
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(TableRect);
    void Text(int, int, char *);
    void Line(int, int);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    TablePoint Move(int q, int w)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = q;
        y = w;
        return a;
    }
};
extern "C"
{
    int boxMagnitude(int);
    extern int arrowDim;
}
struct ArrowControl
{
    int pad[5];
    TableRect box;
    int extra[2], flags;
    char gap[32];
    TableRGB normal, other, fg;
    char more[43];
    ArrowPort *up, *center, *down, *rest;
    TableRect top, bottom;
    void Raised(ArrowPort *, TableRect);
    void Lowered(ArrowPort *, TableRect);
    int Disabled()
    {
        return flags & 8 ? 0 : 1;
    }
    void Shift(TableRect &r, TablePoint &v)
    {
        struct
        {
            TablePoint p;
            int l, t, r, b;
        } s;
        s.p = v;
        s.b = (bottom.b - 0 - 0 - 0) + s.p.y;
        s.r = bottom.r + s.p.x;
        s.t = bottom.t + s.p.y;
        s.l = bottom.l + s.p.x;
        r.Set(s.l, s.t, s.r, s.b);
        return;
    }
    void Down(ArrowPort *, int);
};
void ArrowControl::Down(ArrowPort *p, int pressed)
{
    TableRect a, b;
    int c, d, e, f;
    TablePoint g;
    TableInk h;
    TableRect i;
    TableInk j;
    TableRect k;
    TableInk l;
    if (down)
    {
        g.x = g.y = 0;
        Field();
        if (pressed)
        {
            Field();
            Field();
            g.x = down->w - (boxMagnitude(bottom.r - bottom.l) + 1);
            Field();
            Field();
            g.y = down->h - (boxMagnitude(bottom.b - bottom.t) + 1);
        }
        p->Ink(p->RGB(&h, 252, 0, 252)->value);
        p->Blend();
        Field();
        Field();
        Field();
        Field();
        Field();
        {
            Shift(i, g);
            p->Blit(box.l, box.b - (boxMagnitude(bottom.b - bottom.t) + 1) + 1, down, i);
            return;
        }
    }
    {
        Field();
        Field();
        e = box.l + 1;
        Field();
        Field();
        Field();
        Field();
        f = box.b - (boxMagnitude(box.r - box.l) + 1) + 2;
        Field();
        Field();
        Field();
        Field();
        b.Outer(e, f, e + boxMagnitude(box.r - box.l) - 2, f + boxMagnitude(box.r - box.l) - 2);
        if (pressed)
            Lowered(p, b);
        else
            Raised(p, b);
        p->Mode(0, -1);
        p->Color(&j, normal);
        p->Solid();
        {
            k.Inset(b);
            p->Fill(k);
        }
        Field();
        Field();
        c = e + (boxMagnitude(box.r - box.l) - 1) / 2;
        Field();
        Field();
        d = f + (boxMagnitude(box.r - box.l) - 1) / 2 + 3;
        if (!pressed)
        {
            c++;
            d++;
        }
        if (!Disabled())
            p->Color(&l, fg);
        else
            p->Shade(arrowDim);
        p->Plot(c, d);
        c--;
        d--;
        p->Move(c, d);
        p->Line(c + 2, d);
        c--;
        d--;
        p->Move(c, d);
        p->Line(c + 4, d);
        c--;
        d--;
        p->Move(c, d);
        p->Line(c + 6, d);
        c += 2;
        d--;
        a.Stem(c, d - 3, c + 2, d);
        p->Solid();
        p->Fill(a);
    }
    return;
}
#endif
