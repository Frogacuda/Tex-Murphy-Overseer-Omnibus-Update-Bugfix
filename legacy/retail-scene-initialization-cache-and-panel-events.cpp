#pragma pack(1)
#if RETAIL_ROUTINE == 0x41266c
inline void Field()
{
    return;
}
struct PlayRect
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
    void Right(int v)
    {
        r = v;
        return;
    }
    void Bottom(int v)
    {
        b = v;
        return;
    }
};
struct PlayImage
{
    int pad[2], w, h;
    void Blit(int, int, PlayImage *, PlayRect);
    PlayImage *Copy(PlayRect);
};
struct PlayControl
{
    int pad[5], x, y, gap[28];
    PlayImage *image;
    char rest[55];
    int frames;
};
struct PlayOverlay
{
    int pad[51], flags;
    void Init();
};
struct PlayMouse
{
    void Limit(int, int, int, int);
    void Move(int, int);
    void Get(int *, int *);
};
struct PlayHost
{
    int pad[53];
    PlayMouse *mouse;
    void Timer(void *, int, int);
};
extern "C"
{
    extern PlayHost *playHost;
    int boxMagnitude(int);
    void playDelay(int, int);
}
struct PlayWindow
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
    int pad[4], x, y;
    char gap[229];
    PlayImage *bg;
    int skip[13];
    PlayImage *assets[8];
    char spare[96];
    PlayOverlay *overlay;
    char rest[140], flags, ready;
    char space[680];
    PlayImage *one;
    PlayRect r1;
    PlayImage *two;
    PlayRect r2;
    char fill[77];
    int state, initial, extra, mx, my, pad2[7];
    PlayImage *four, *backup;
    PlayRect r4;
    int value;
    char pad3[1444];
    PlayImage *three, *reserved;
    PlayRect r3;
    void Base();
    PlayControl *Get(int);
    void Select(int);
    void Show(int, int, int);
    void Start();
};
void PlayWindow::Start()
{
    PlayRect a, b;
    int c;
    PlayControl *d;
    int e, f, g;
    PlayOverlay *h, *i;
    Base();
    d = Get(1);
    c = d->image->h;
    Field();
    Field();
    e = c / d->frames;
    Field();
    b.Set(0, c - e, d->image->w - 1, c - 1);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    bg->Blit(d->x - x, d->y - y, d->image, b);
    one = assets[0];
    r1.l = 0;
    Field();
    r1.t = 0;
    Field();
    Field();
    r1.Right(one->w - 1);
    Field();
    r1.Bottom(one->h / 8 - 1);
    two = assets[2];
    r2.l = 0;
    Field();
    r2.t = 0;
    Field();
    Field();
    r2.Right(two->w - 1);
    Field();
    r2.Bottom(two->h / 7 - 1);
    three = assets[4];
    r3.l = 0;
    Field();
    r3.t = 0;
    Field();
    Field();
    r3.Right(three->w - 1);
    Field();
    r3.Bottom(three->h / 7 - 1);
    four = assets[6];
    r4.l = 0;
    Field();
    r4.t = 0;
    Field();
    Field();
    r4.Right(four->w - 1);
    Field();
    r4.Bottom(four->h / 10 - 1);
    a = r4;
    Field();
    a.Bottom((boxMagnitude(a.b - a.t) + 1) * 15 - 1);
    backup = bg->Copy(a);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    playHost->mouse->Limit(x + 15, y + 15, x + 625, y + 465);
    Field();
    Field();
    Field();
    Field();
    playHost->mouse->Move(x + 600, y + 400);
    mx = 600;
    my = 400;
    playHost->Timer(this, 1, 52);
    playHost->Timer(this, 2, 3000);
    value = 190;
    state = initial;
    Select(2);
    if (overlay)
    {
        overlay->Init();
        h = overlay;
        h->flags |= 8;
        Field();
    }
    if (!(flags & 1))
    {
        v41();
        playHost->mouse->Get(&f, &g);
        Show(73, 36, 1);
        ready = 1;
        playDelay(100, 0);
        playHost->mouse->Move(f, g);
    }
    if (overlay)
    {
        i = overlay;
        i->flags &= ~8;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x422de7
inline void Field()
{
    return;
}
extern "C"
{
    int strcmp(const char *, const char *);
    unsigned strlen(const char *);
    void *memset(void *, int, unsigned);
    extern char codeSolved, entryCode[], autoCode[];
    void playDelay(int, int);
}
struct EntryMouse
{
    void Hold(int);
    void Release();
};
struct EntryHost
{
    int pad[53];
    EntryMouse *mouse;
};
extern "C" EntryHost *entryHost;
struct EntryControl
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
    virtual void Show();
    virtual void Hide(int);
    virtual void v43();
    virtual void v44();
    virtual void Update();
    int id[9];
};
struct EntryLabel
{
    EntryControl *item;
    int id;
    char r, g, b;
};
struct EntryWindow
{
    char pad[1243];
    int length;
    char text[13];
    int mode, state;
    char *answer, *second;
    int pos, limit, gap[4];
    EntryControl *display;
    EntryLabel first, next;
    void Close(int);
    void Sound(int, int);
    void Paint();
    void Press(EntryControl *, int);
};
void EntryWindow::Press(EntryControl *button, int event)
{
    char b = 1;
    if (event != 100)
        return;
    int c = button->id[8];
    Field();
    Field();
    if (codeSolved && c != 1 && c != 2)
        return;
    int a;
again:
    switch (c)
    {
    case 1:
    case 2:
        Close(0);
        break;
    case 2211:
        if (b)
            Sound(11, 0);
        if (mode == 1)
        {
            if (!strcmp(entryCode, text))
            {
                codeSolved = 1;
                Field();
                entryHost->mouse->Hold(1);
                playDelay(300, 2);
                Sound(12, 1);
                entryHost->mouse->Release();
                Close(0);
                break;
            }
        }
        else if (!strcmp(answer, text))
        {
            if (state == 1)
            {
                first.id = 79;
                first.b = 0;
                first.g = 192;
                first.r = 0;
                first.item->Update();
                state = 2;
                answer = second;
            }
            else
            {
                first.item->Hide(1);
                first.id = 78;
                first.b = 0;
                first.g = 192;
                first.r = 0;
                first.item->Show();
                next.id = 51;
                next.b = 0;
                next.g = 192;
                next.r = 0;
                next.item->Update();
                codeSolved = 1;
                Field();
                break;
            }
        }
        else if (state == 2)
        {
            next.id = 52;
            next.b = 255;
            next.g = 0;
            next.r = 0;
            next.item->Update();
            playDelay(2000, 1);
            next.item->Hide(1);
            next.id = 0;
            next.item->Show();
        }
        b = 0;
    case 2210:
        if (b)
            Sound(10, 0);
        length = 0;
        memset(text, 0, 13);
        display->Hide(1);
        display->Show();
        pos = 0;
        break;
    default:
        a = c - 2200;
        if (a < 0 || a > 9)
            break;
        Sound(a, 0);
        if (length < 12)
        {
            text[length] = a + 48;
            length++;
        }
        if (limit - 0 > pos)
        {
            pos++;
            Paint();
        }
        if (mode == 1 && !strcmp(autoCode, text))
        {
            codeSolved = 1;
            Field();
            entryHost->mouse->Hold(1);
            playDelay(300, 2);
            Sound(12, 1);
            entryHost->mouse->Release();
            Close(0);
            break;
        }
        if (strlen(answer) == length)
        {
            c = 2211;
            b = 0;
            goto again;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40cb3b
inline void Field()
{
    return;
}
struct PanelSettings
{
    char pad[301];
    int a, b, m, c, d, e, f, g, h, i;
    char space[43];
    int j;
    void Setm(int k)
    {
        if (k == 1 || k == 0)
            m = k;
        return;
    }
    void Seta(int k)
    {
        if (k == 1 || k == 0)
            a = k;
        return;
    }
    void Setb(int k)
    {
        if (k >= 0 && k <= 3)
            b = k;
        return;
    }
    void Setc(int k)
    {
        if (k == 1 || k == 0)
            c = k;
        return;
    }
    void Setd(int k)
    {
        if (k == 1 || k == 0)
            d = k;
        return;
    }
    void Sete(int k)
    {
        if (k >= 0 && k <= 3)
            e = k;
        return;
    }
    void Setf(int k)
    {
        if (k >= 0 && k <= 1)
            f = k;
        return;
    }
    void Setg(int k)
    {
        g = k;
        return;
    }
    void Seth(int k)
    {
        if (k >= 0 && k <= 2)
            h = k;
        return;
    }
    void Seti(int k)
    {
        if (k >= 0 && k <= 1)
            i = k;
        return;
    }
    void Setj(int k)
    {
        j = k;
        return;
    }
};
struct PanelButton
{
    int pad[9], id;
    char space[92], state;
    char State()
    {
        return state;
    }
    void Set(int);
    char On();
};
struct PanelOwner
{
    int pad[24], x, y, z, changed;
    void Apply(int);
};
struct PanelSlider
{
    int pad[50], value;
};
struct PanelMessages
{
    char *Get(int);
};
struct PanelRoot
{
    void Message(char *, char *, int);
};
struct PanelHost
{
    int pad;
    PanelRoot *root;
};
extern "C"
{
    extern PanelSettings *panelSettings;
    extern PanelHost *panelHost;
    extern PanelMessages *panelMessages;
    extern int panelValues[], panelValue;
}
struct SettingsPanel
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Reset();
    char pad[253];
    PanelOwner *owner;
    PanelSlider *slider;
    void Close(int);
    void Defaults();
    PanelButton *Get(int);
    void Press(PanelButton *, int);
};
void SettingsPanel::Press(PanelButton *item, int)
{
    PanelButton *a;
    int b, c;
    PanelButton *d;
    int e = item->id;
    Field();
    switch (e)
    {
    case 2:
        owner->Apply(1);
        Close(0);
        break;
    case 1:
        owner->Apply(0);
        Close(0);
        break;
    case 9:
        Reset();
        break;
    case 2048:
        Defaults();
        break;
    case 2765:
        panelSettings->Seta(item->State());
        break;
    case 2771:
        panelSettings->Setm(item->State());
        break;
    case 2772:
        b = item->State();
        panelSettings->Setc(b);
        if (b)
        {
            panelSettings->Setd(b);
            a = Get(2773);
            a->Set(b);
        }
        break;
    case 2773:
        b = item->State();
        panelSettings->Setd(b);
        if (!b)
        {
            panelSettings->Setc(b);
            a = Get(2772);
            a->Set(b);
        }
        break;
    case 2400:
    case 2401:
    case 2402:
        panelSettings->Seth(e - 2400);
        break;
    case 2767:
    case 2768:
        d = Get(e);
        Field();
        b = d->On();
        if (b == 1)
        {
            c = e - 2767;
            if (c >= 0 && c < 3)
                panelSettings->Setb(panelValues[c]);
            else
                panelSettings->Setb(panelValues[2]);
            Field();
            if (panelSettings->b != panelValue)
            {
                Field();
                panelHost->root->Message(panelMessages->Get(16014), panelMessages->Get(16013), 2);
            }
        }
        break;
    case 2102:
    case 2103:
        panelSettings->Setj(e - 2102);
        break;
    case 2774:
        panelSettings->Sete(item->State() + 2);
        break;
    case 2780:
        panelSettings->Setf(item->State());
        break;
    case 2113:
        panelSettings->Seti(item->State());
        break;
    case 2766:
        owner->x = item->State();
        break;
    case 2775:
        owner->y = item->State();
        break;
    case 2777:
        Close(0);
        break;
    case 2600:
        Field();
        panelSettings->Setg(100 - slider->value);
        owner->changed = 1;
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43dfc0
inline void Field()
{
    return;
}
extern "C" void *memset(void *, int, unsigned);
struct PlayDef
{
    int id;
    char *file, *name;
    int gap;
    char count, unused, style, delay;
    int index;
    char b, g, r;
    signed char x, y;
    int title, info, args[8], px[2], py[2];
    char blue, green, red;
    int extra;
};
struct PlayCell
{
    int data[4];
    PlayCell();
};
struct PlayHelper
{
    int data[57];
    PlayHelper(void *, int, int, int, int, int, int, int, int);
    void Init(int);
};
struct PlayLayer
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
    unsigned short low : 3, blend : 1, mode : 4, high : 8;
    char gap[116];
    int ink;
    void Mode(int, int);
    void Ink(int x)
    {
        ink = x;
        return;
    }
    void Blend()
    {
        int old = blend;
        blend = 1;
        Mode(mode, -1);
        return;
    }
};
struct PlayManager
{
    int pad[7];
    PlayLayer *screen;
};
struct PlayRes
{
    int Find(int);
    void String(int, char *, int);
};
struct PlaySettings
{
    int Find(int, int, int);
};
extern "C"
{
    extern char codeSolved, playHelp;
    extern PlayDef playDefs[];
    extern int playFont;
    extern PlayManager *playManager;
    extern PlayRes *playRes;
    extern PlaySettings playSettings;
    PlayLayer *playImage(char *, char *);
}
struct PlayBase
{
    virtual void Draw();
    int pad[2], style;
    char gap[241];
    PlayBase(int, int, int);
    ~PlayBase();
    void Setup(PlayLayer *, int, int, int, int, int, int, int, int);
};
struct PlayScene : PlayBase
{
    PlayLayer *bg;
    unsigned id;
    int state, info;
    char title[40];
    int assets[20], count, active, delay;
    char type;
    int resource, font;
    char r, g, b;
    int x, y, extra, index, start, end;
    PlayHelper *helper;
    int gap, px, py, slots[30], unused[2];
    char flags, ready;
    int choice, more;
    char red, green, blue;
    int current;
    PlayCell cells[40];
    char failed;
    virtual void Draw();
    char Load();
    PlayScene(unsigned);
};
PlayScene::PlayScene(unsigned which) : PlayBase(playDefs[which].id, 0, 0)
{
    PlayDef *a;
    PlayLayer *b;
    int c, d;
    codeSolved = 0;
    Field();
    failed = 0;
    count = 0;
    choice = 0;
    current = 0;
    flags = 0;
    ready = 0;
    helper = 0;
    bg = 0;
    resource = 0;
    unused[0] = 0;
    memset(assets, 0, 80);
    memset(slots, 0, 120);
    if (which >= 20)
    {
        failed = 1;
        return;
    }
    id = which;
    a = &playDefs[id];
    resource = playRes->Find(30008);
    font = playFont;
    this->b = a->b;
    g = a->g;
    r = a->r;
    x = a->x;
    y = a->y;
    blue = a->blue;
    green = a->green;
    red = a->red;
    style = 0;
    bg = playImage(a->file, a->name);
    if (!bg)
    {
        failed = 1;
        return;
    }
    bg->Blend();
    bg->Ink(*bg->RGB(&c, 252, 0, 252));
    Field();
    b = playManager->screen;
    b->Blend();
    b->Ink(*b->RGB(&d, 252, 0, 252));
    Setup(bg, 0, font, 8, 16, 0, 0, 640, 480);
    count = a->count;
    if (count)
    {
        failed = Load();
        if (failed)
            return;
    }
    type = a->style;
    delay = a->delay;
    active = 1;
    state = 0;
    playRes->String(a->title, title, 40);
    info = a->info;
    extra = a->extra;
    index = playSettings.Find(a->index, 0, 0);
    start = index + 17;
    end = start + 4;
    Field();
    if (playHelp == 1 && a->args[0])
    {
        helper = new PlayHelper(this, a->args[0], a->args[1], a->args[2], a->args[3], a->args[4], a->args[5],
                                a->args[6], a->args[7]);
        helper->Init(index);
    }
    Field();
    if (playHelp == 1)
    {
        px = a->px[1];
        py = a->py[1];
    }
    else
    {
        px = a->px[0];
        py = a->py[0];
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4242e0
enum
{
    slot0Data,
    slot0Palette,
    slot1Data,
    slot1Palette,
    slot2Data,
    slot2Palette,
    slot3Data,
    slot3Palette,
    slot4Data,
    slot4Palette,
    slot5Data,
    slot5Palette,
    slot6Data,
    slot6Palette,
    slot7Data,
    slot7Palette,
    slot8Data,
    slot8Palette,
    slot9Data,
    slot9Palette,
    slot10Data,
    slot10Palette,
    slot11Data,
    slot11Palette,
    slot12Data,
    slot12Palette,
    slot13Data,
    slot13Palette,
    slot14Data,
    slot14Palette
};
inline void Field()
{
    return;
}
extern "C" void *memset(void *, int, unsigned);
struct CacheRect
{
    int l, t, r, b;
    CacheRect()
    {
        l = t = r = b = 0;
        return;
    }
    CacheRect(int x, int y, int u, int v)
    {
        if (1)
        {
            if (x < u)
            {
                l = x;
                r = u;
            }
            else
            {
                l = u;
                r = x;
            }
            if (y < v)
            {
                t = y;
                b = v;
            }
            else
            {
                t = v;
                b = y;
            }
        }
        else
        {
            l = x;
            r = u;
            t = y;
            b = v;
        }
        return;
    }
    CacheRect Expand()
    {
        CacheRect a(l - 3, t - 3, r + 3, b + 3);
        return a;
    }
};
struct CachePort
{
    int pad[2], w, space[34], data, more[24];
    CachePort(int, int, char *, char *);
    void Init(int, int);
};
struct CacheItem
{
    short id;
    char *data, *palette;
    char state;
};
struct CacheHost
{
    int pad[7];
    CachePort *screen;
};
struct CacheRes
{
    int Find(int);
};
extern "C"
{
    extern CacheHost *cacheHost;
    extern CacheRes *cacheRes;
    extern char cacheWide[], cacheSmall[];
}
struct CachePanel
{
    int data;
    CachePort *port;
    int state, active, extra;
    char *lines, *pixels;
    char gap[13];
    CacheItem items[15], *first;
    int selected, count, unused, stamp;
    char *layout;
    int resource;
    CacheRect box, button;
    char flag;
    CachePanel();
};
CachePanel::CachePanel()
{
    lines = new char[224];
    pixels = new char[62400];
    port = new CachePort(56, 56, lines, pixels);
    port->Init(56, 56);
    data = port->data;
    first = items;
    memset(items, 0, 165);
    CacheItem *a = items;
    char *b = pixels;
    int c;
    for (c = 0; c < 15; c++)
    {
        a->id = -1;
        a->palette = b;
        a->data = b + 1024;
        b += 4160;
        a++;
    }
    stamp = -999999;
    selected = -2;
    active = 0;
    state = 0;
    resource = cacheRes->Find(30008);
    flag = 0;
    Field();
    Field();
    if (cacheHost->screen->w == 800)
    {
        CacheRect d(25, 160, 340, 562);
        count = 6;
        layout = cacheWide;
        box = d.Expand();
        button.l = 65;
        Field();
        button.t = 110;
        Field();
        button.r = 108;
        Field();
        button.b = 129;
        Field();
    }
    else
    {
        CacheRect e(18, 132, 270, 449);
        count = 5;
        layout = cacheSmall;
        box = e.Expand();
        button.l = 45;
        Field();
        button.t = 88;
        Field();
        button.r = 88;
        Field();
        button.b = 107;
        Field();
    }
    return;
}
#endif
