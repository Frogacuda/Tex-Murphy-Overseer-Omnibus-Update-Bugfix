#pragma pack(1)
#if RETAIL_ROUTINE == 0x45231b
enum
{
    PageLeft = 100,
    PageTop = 85,
    LineSpacing = 20,
    PrevButton = 2096,
    NextButton = 2095,
    PageGray = 208
};
inline void Field()
{
    return;
}
struct PageXY
{
    int x, y;
};
inline void SetXY(PageXY &out, int x, int y)
{
    out.x = x - 0;
    out.y = y;
    return;
}
struct PageRect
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
    void Local(PageRect &q, PageXY &pt)
    {
        int a, b, c, d;
        PageXY e = pt;
        a = this->b - e.y;
        b = r - e.x;
        c = t - e.y;
        d = l - e.x;
        q.Set(d, c, b, a);
        return;
    }
};
struct PagePort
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
    virtual void RGB(int *, int, int, int);
    int pad[21], mode;
    void Solid()
    {
        int old = mode;
        mode = 0;
        return;
    }
    void Text(int, int, char *);
    void Fill(PageRect);
    void Blit(int, int, PagePort *, PageRect);
};
struct PageButton
{
    int pad[5];
    PageRect box;
    void Enable();
    void Disable();
};
struct PageHost
{
    PagePort *Begin(int);
    void End();
};
extern "C"
{
    extern PageHost *pageHost;
    extern PageRect pageArea;
}
struct PagePanel
{
    int pad[5], x, y;
    char gap[229];
    PagePort *port;
    char spare[2482];
    char *lines[100];
    char prev[30], next[30], more[8];
    int page, last, total, other, count;
    void Clear(PagePort *);
    PageButton *Get(int);
    void Paint(int);
};
void PagePanel::Paint(int update)
{
    char *a;
    PagePort *b;
    int c;
    PageButton *d;
    int e, f, g;
    PageXY h;
    int i, j;
    PageRect k, l;
    int m;
    PageRect n, o;
    Field();
    Field();
    Field();
    Field();
    SetXY(h, x, y);
    if (!total)
        return;
    Clear(port);
    port->RGB(&i, PageGray, PageGray, PageGray);
    c = PageLeft;
    e = PageTop;
    f = count * page;
    for (g = 0; count > g; g++)
    {
        if (total <= f)
            break;
        a = lines[f];
        if (!a)
            break;
        port->Text(c, e, a);
        e += LineSpacing;
        f++;
    }
    port->Solid();
    d = Get(PrevButton);
    if (page > 0)
    {
        port->RGB(&j, 0, 192, 0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        port->Text(d->box.l - x + 4, d->box.t - y + 3, prev);
        k = d->box;
        Field();
        k.Local(l, h);
        port->Fill(l);
        d->Enable();
    }
    else
        d->Disable();
    d = Get(NextButton);
    if (last > page - 0)
    {
        port->RGB(&m, 0, 192, 0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        port->Text(d->box.l - x + 4, d->box.t - y + 3, next);
        n = d->box;
        Field();
        n.Local(o, h);
        port->Fill(o);
        d->Enable();
    }
    else
        d->Disable();
    if (update)
    {
        b = pageHost->Begin(0);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        b->Blit(x + pageArea.l, y - 0 + pageArea.t, port, pageArea);
        pageHost->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ea5d0
struct MixDriver;
struct MixOps
{
    int(__stdcall *Query)(MixDriver *, void *, void *);
    void *pad[4];
    int(__stdcall *Set)(MixDriver *, void *);
    void *gap[4];
    int(__stdcall *Open)(MixDriver *, void *, MixDriver *);
};
struct MixDriver
{
    MixOps *ops;
};
struct MixChannel
{
    char gap[100];
    void *first;
    char pad[8228];
    void *second;
    char rest[8264];
    int ready;
    MixChannel(MixDriver *, int);
};
struct MixMusic
{
    char gap[100];
    void *first;
    char pad[8228];
    void *second;
    char rest[8264];
    int ready;
    char extra[8204];
    MixMusic(MixDriver *, int);
};
extern "C"
{
    void *memset(void *, int, unsigned);
    extern void *mixWindow;
    extern char mixEngine[], mixOutput[], mixEngineId[], mixOutputId[], mixDeviceId[], mixLock[];
    unsigned long __stdcall mixWorker(void *);
    __declspec(dllimport) int __stdcall CoInitialize(void *);
    __declspec(dllimport) int __stdcall CoCreateInstance(void *, void *, int, void *, void *);
    __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, char *);
    __declspec(dllimport) void *__stdcall CreateThread(void *, int, unsigned long(__stdcall *)(void *), void *, int,
                                                       int *);
    __declspec(dllimport) void __stdcall InitializeCriticalSection(void *);
}
struct MixSetup
{
    int size, flags;
    void *window;
    int reserved;
};
struct MixOptions
{
    int size, mode, value, extra[2];
};
struct MixSystem
{
    MixDriver *engine, *device, *output;
    MixChannel *voices[10];
    MixMusic *music;
    int pad[5];
    void *events[34], *thread;
    int tid;
    float volume;
    int com, engineOK, deviceOK, outputOK, ready, running, eventsOK, threadOK, lockOK;
    MixSystem(int);
};
MixSystem::MixSystem(int config)
{
    MixSetup a;
    a.size = 0;
    memset(&a.flags, 0, 12);
    com = engineOK = deviceOK = outputOK = 0;
    ready = eventsOK = running = 0;
    lockOK = 0;
    engine = 0;
    device = 0;
    output = 0;
    music = 0;
    thread = 0;
    memset(voices, 0, 40);
    volume = 1.0f;
    memset(events, 0, 136);
    int d = CoInitialize(0);
    if (d >= 0)
        com = 1;
    else
        com = 0;
    if (!com)
        return;
    d = CoCreateInstance(mixEngine, 0, 1, mixEngineId, &engine);
    if (d >= 0)
        engineOK = 1;
    else
        engineOK = 0;
    if (!engineOK)
        return;
    d = engine->ops->Query(engine, mixDeviceId, &device);
    if (d >= 0)
        deviceOK = 1;
    else
        deviceOK = 0;
    if (!deviceOK)
        return;
    d = CoCreateInstance(mixOutput, 0, 1, mixOutputId, &output);
    if (d >= 0)
        outputOK = 1;
    else
        outputOK = 0;
    if (!outputOK)
        return;
    a.size = 16;
    a.window = mixWindow;
    d = output->ops->Open(output, &a, device);
    if (d >= 0)
        outputOK &= 1;
    else
        outputOK = 0;
    if (!outputOK)
        return;
    ready = 1;
    int b;
    for (b = 0; b < 10; b++)
    {
        voices[b] = new MixChannel(device, config);
        ready &= voices[b]->ready;
        if (!ready)
            return;
    }
    music = new MixMusic(device, config);
    ready &= music->ready;
    if (!ready)
        return;
    MixOptions c;
    memset(&c, 0, 20);
    c.size = 20;
    c.mode = 3;
    c.value = 0;
    engine->ops->Set(engine, &c);
    eventsOK = 1;
    for (b = 0; b < 34; b++)
    {
        events[b] = CreateEventA(0, 0, 0, 0);
        if (events[b])
            eventsOK &= 1;
        else
            eventsOK = 0;
    }
    if (!eventsOK)
        return;
    for (b = 0; b < 10; b++)
    {
        voices[b]->first = events[2 * b];
        voices[b]->second = events[2 * b + 1];
    }
    music->first = events[20];
    music->second = events[21];
    thread = CreateThread(0, 8192, mixWorker, this, 0, &tid);
    if (thread)
        threadOK = 1;
    else
        threadOK = 0;
    if (!threadOK)
        return;
    InitializeCriticalSection(mixLock);
    lockOK = 1;
    running = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x429729
struct MainHost
{
    void Pause();
    void Resume();
    void Send(unsigned, unsigned, int);
};
extern "C"
{
    extern MainHost *mainHost;
    extern int mainActive, mainLevel, mainWake, mainFocus;
    extern char powerLog[], powerMode[], powerAsk[], powerResume[], powerCritical[], powerSuspend[], powerOther[],
        mouseLog[], mouseMode[], mouseWake[], mouseFocus[];
    void mainStop();
    void mainStart();
    void mainReset();
    void mainExit();
    void *fopen(char *, char *);
    int fclose(void *);
    int fprintf(void *, char *, ...);
    __declspec(dllimport) void *__stdcall GetCurrentProcess();
    __declspec(dllimport) int __stdcall SetPriorityClass(void *, int);
    __declspec(dllimport) void *__stdcall BeginPaint(int, void *);
    __declspec(dllimport) int __stdcall EndPaint(int, void *);
    __declspec(dllimport) void __stdcall PostQuitMessage(int);
    __declspec(dllimport) int __stdcall DefWindowProcA(int, unsigned, unsigned, int);
}
extern "C" int __stdcall RetailMainProc(int hwnd, unsigned message, unsigned w, int l)
{
    char a[64];
    int b = 1;
    void *c, *d;
    switch (message)
    {
    case 28:
        mainActive = w;
        if (mainHost)
        {
            if (!mainActive)
            {
                mainStop();
                mainHost->Pause();
                SetPriorityClass(GetCurrentProcess(), 32);
            }
            else
            {
                SetPriorityClass(GetCurrentProcess(), 128);
                mainFocus = 1;
                mainStart();
                mainHost->Resume();
                mainReset();
            }
        }
        break;
    case 536:
        c = 0;
        if (mainLevel >= 4)
            c = fopen(powerLog, powerMode);
        switch (w)
        {
        case 0:
            if (c)
            {
                fprintf(c, powerAsk, w);
                fclose(c);
            }
            return 1;
        case 7:
            if (c)
            {
                fprintf(c, powerResume, w);
                fclose(c);
                mainWake = 1;
            }
            return 1;
        case 6:
            if (c)
            {
                fprintf(c, powerCritical, w);
                fclose(c);
            }
            return 1;
        case 4:
            if (c)
            {
                fprintf(c, powerSuspend, w);
                fclose(c);
            }
            if (mainHost && mainActive)
            {
                mainActive = 0;
                mainStop();
                mainHost->Pause();
                SetPriorityClass(GetCurrentProcess(), 32);
            }
            return 1;
        default:
            if (c)
            {
                fprintf(c, powerOther, w);
                fclose(c);
            }
        }
    case 20:
        return 1;
    case 15:
        if (mainActive)
        {
            BeginPaint(hwnd, a);
            EndPaint(hwnd, a);
        }
        return 0;
    case 256:
        if (mainHost)
            mainHost->Send(message, w, l);
        break;
    case 512:
        d = 0;
        if (mainLevel >= 4)
            d = fopen(mouseLog, mouseMode);
        if (d && mainWake == 1)
        {
            fprintf(d, mouseWake, w);
            mainWake = 0;
        }
        if (d && mainFocus == 1)
        {
            fprintf(d, mouseFocus, w);
            mainFocus = 0;
        }
        if (d)
            fclose(d);
    case 257:
    case 258:
    case 260:
    case 261:
    case 275:
    case 513:
    case 514:
    case 515:
    case 516:
    case 517:
    case 518:
        if (mainHost && mainActive)
            mainHost->Send(message, w, l);
        break;
    case 32:
        return 1;
    case 274:
        switch (w)
        {
        case 0xf100:
            if (mainHost)
                mainHost->Send(message, w, l);
            break;
        case 0xf140:
            if (mainHost)
            {
                mainActive = 0;
                mainStop();
                mainHost->Pause();
                SetPriorityClass(GetCurrentProcess(), 32);
                return 0;
            }
            break;
        case 0xf130:
            if (mainHost)
            {
                mainActive = 0;
                mainStop();
                mainHost->Pause();
                SetPriorityClass(GetCurrentProcess(), 32);
            }
            break;
        default:
            b = 0;
        }
        break;
    case 785:
        if (w == hwnd)
            break;
        break;
    case 16:
    case 18:
        mainExit();
        break;
    case 2:
        PostQuitMessage(0);
        break;
    default:
        b = 0;
        break;
    case 1:;
    }
    if (!b)
        return DefWindowProcA(hwnd, message, w, l);
    else
        return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4ee24e
inline void Field()
{
    return;
}
struct ReloadProgress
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
    virtual ~ReloadProgress();
    char data[542];
    ReloadProgress(void *, float, char *, char *);
    void Hide();
    void Show();
};
struct ReloadAssets
{
    int pad[22], count;
    void Start(char *, unsigned, int, int);
    void Finish();
};
struct ReloadDevice
{
    virtual void v0();
    virtual int Depth();
    virtual int Alpha();
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual int Load(ReloadAssets *, int, int *);
    int pad[84];
    unsigned size;
};
struct ReloadMouse
{
    void Cursor(int);
};
struct ReloadHost
{
    int pad;
    void *root;
    int gap[51];
    ReloadMouse *mouse;
    void *Root()
    {
        return root;
    }
};
struct ReloadRes
{
    void String(int, char *, int);
};
struct ReloadPrefs
{
    char pad[329];
    int percent;
};
struct ReloadTime
{
    void Query(int *, int *, int *);
};
extern "C"
{
    extern ReloadPrefs *reloadPrefs;
    extern ReloadProgress *reloadDialog;
    extern ReloadHost *reloadHost;
    extern ReloadRes *reloadRes;
    extern ReloadTime *reloadTime;
    extern int reloadOption, reloadX, reloadY;
    extern char reloadSkip;
    extern float reloadScale;
    void reloadStep(float);
    int sprintf(char *, char *, ...);
}
struct ReloadPair
{
    int last, current;
};
struct SceneReload
{
    int pad[2];
    char name[256];
    int id, busy;
    ReloadDevice *device;
    int gap;
    ReloadAssets *assets;
    int other;
    ReloadPair items[256];
    char rest[108];
    int mode;
    int Open(char *, int, int);
    void Close();
    int Begin();
};
int SceneReload::Begin()
{
    char a[128];
    int b;
    char c[128], d[128];
    int e, f;
    float g, h;
    int i, j;
    float l;
    int k, m;
    unsigned n;
    struct
    {
        int depth, spare, flags, unused;
    } o;
    if (!*(signed char *)name)
        return 0x80070057;
    if (!assets)
        return -1;
    busy = 1;
    Field();
    h = reloadPrefs->percent / reloadScale;
    Field();
    n = (unsigned)(g = device->size) * h;
    if (n < 0x400000)
        n = 0x400000;
    if (reloadDialog)
    {
        reloadDialog->Hide();
        delete reloadDialog;
        reloadDialog = 0;
        Close();
        m = Open(name, id, mode);
        busy = 0;
        return m;
    }
    Field();
    if (reloadSkip)
    {
        Close();
        busy = 0;
        return 0;
    }
    o.depth = device->Depth();
    e = device->Alpha();
    o.flags = 0;
    if (e)
        o.flags |= 1;
    if (o.depth == 15)
        o.flags |= 2;
    if (o.depth == 16)
        o.flags |= 4;
    assets->Start(name, n, o.flags, reloadOption == 1);
    reloadRes->String(id + 5000, a, 128);
    reloadRes->String(16018, c, 128);
    sprintf(d, c, a);
    reloadDialog = new ReloadProgress(reloadHost->Root(), 100.0f, d, name);
    reloadDialog->Show();
    l = reloadScale / assets->count;
    for (k = 0; assets->count > k && reloadDialog; k++)
    {
        items[k].last = items[k].current;
        m = device->Load(assets, k, &items[k].current);
        if (m)
        {
            reloadDialog->Hide();
            delete reloadDialog;
            reloadDialog = 0;
            reloadHost->mouse->Cursor(5);
            busy = 0;
            return -1;
        }
        reloadStep(l);
    }
    if (reloadDialog)
    {
        assets->Finish();
        reloadDialog->Hide();
        delete reloadDialog;
        reloadDialog = 0;
    }
    j = 0;
    b = 0;
    f = 0x20000000;
    reloadTime->Query(&f, &j, &b);
    reloadX = j;
    reloadY = b;
    busy = 0;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x410dbc
enum
{
    Restore = 1,
    DrawNew = 2,
    RemoveActor = 4,
    FrameInset = 4,
    KeyColor = 252,
    Slot0 = 0,
    Slot1,
    Slot2,
    Slot3,
    Slot4,
    Slot5,
    Slot6,
    Slot7
};
inline void Field()
{
    return;
}
struct DrawXY
{
    int x, y;
    void Place(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct DrawRect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb) { if (1) { if (vl < vr) { l = vl; r = vr; } else { l = vr; r = vl; } if (vt < vb) { t = vt; b = vb; } else { t = vb; b = vt; } } else { l = vl; r = vr; t = vt; b = vb; } return; } void Shift(DrawRect &q, DrawXY &pt)
    {
        int a, b, c, d;
        DrawXY e = pt;
        a = this->b + e.y;
        b = r + e.x;
        c = t + e.y;
        d = l + e.x;
        q.Set(d, c, b, a);
        return;
    }
    void Assign(int, int, int, int, int);
    void Offset(DrawRect &q, DrawXY &pt)
    {
        DrawXY a = pt;
        q.Assign(l + a.x, t + a.y, r + a.x, b + a.y, 1);
        return;
    }
    void Late(DrawRect &q, DrawXY &pt)
    {
        DrawXY a = pt;
        q.Assign(l - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 + a.x, t + a.y, r + a.x, b + a.y, 1);
        return;
    }
};
struct DrawPort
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
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(mode, -1);
        return;
    }
    void Blit(int, int, DrawPort *, DrawRect);
};
struct DrawActor
{
    int slot, x, y;
    char gap[5];
    int frame;
    char unused[65];
    DrawXY old;
    char rest, flags;
};
extern "C" int boxMagnitude(int);
struct DrawScene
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
    virtual void Update(DrawRect);
    char pad[253];
    DrawPort *port;
    char space[1171];
    DrawPort *sheet, *back;
    DrawRect rect;
    int unused, count;
    void Draw(DrawActor *, int);
};
void DrawScene::Draw(DrawActor *p, int flags)
{
    DrawXY a, b, c;
    int d;
    DrawRect e, f, g, h, i;
    Field();
    c.Place(0, (boxMagnitude(rect.b - rect.t) + 1) * p->slot);
    Field();
    a.Place(0, (boxMagnitude(rect.b - rect.t) + 1) * p->frame);
    b.Place(p->x - FrameInset, p->y - FrameInset);
    port->Ink(*port->RGB(&d, KeyColor, 0, KeyColor));
    port->Blend();
    if (flags & Restore)
    {
        if (p->old.x >= 0 && p->old.y >= 0)
        {
            rect.Offset(e, c);
            port->Blit(p->old.x, p->old.y, back, e);
            rect.Shift(f, p->old);
            Update(f);
        }
        if (p->flags & RemoveActor)
        {
            p->flags = 0;
            count--;
        }
    }
    if (flags & DrawNew)
    {
        p->old.x = b.x;
        p->old.y = b.y;
        rect.Late(g, b);
        back->Blit(0, c.y, port, g);
        rect.Shift(h, a);
        port->Blit(b.x, b.y, sheet, h);
        rect.Late(i, b);
        Update(i);
    }
    return;
}
#endif
