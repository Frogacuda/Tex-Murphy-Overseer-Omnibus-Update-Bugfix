#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c0bc9
inline void Field()
{
    return;
}
struct InputWindow
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(unsigned);
    virtual void v9(unsigned);
    virtual void v10(unsigned);
    virtual void v11(unsigned);
    virtual void v12(unsigned);
    virtual void v13();
    virtual void v14(int, int);
    virtual void v15(int, int);
    virtual void v16(int, int);
    virtual void v17(int, int);
    virtual void v18(int, int);
    virtual void v19(int, int);
    virtual void v20(int, int);
    virtual void v21(int, int);
    virtual void v22(int, int);
    virtual void v23(int, int);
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
    virtual int v43();
    int pad[10], flags;
    int Visible()
    {
        return flags & 8 ? 0 : 1;
    }
};
struct InputCursor
{
    void Move(int, int);
};
struct InputHost
{
    int quit, pad;
    InputWindow *active;
    int space[35], stop, extra[14];
    InputCursor *mouse;
    InputWindow *Hit(int, int);
    void Menu();
    void Dispatch(unsigned, unsigned, unsigned);
};
extern "C" InputHost *inputHost;
void InputHost::Dispatch(unsigned msg, unsigned key, unsigned p)
{
    InputWindow *a;
    switch (msg)
    {
    case 512:
        mouse->Move(p & 65535, (p >> 16) & 65535);
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
            a->v23(p & 65535, (p >> 16) & 65535);
        break;
    case 513:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
        {
            Field();
            if (inputHost->active == a || (a->Visible() && a->v43()) || !a->Visible())
                a->v14(p & 65535, (p >> 16) & 65535);
        }
        break;
    case 514:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
            a->v15(p & 65535, (p >> 16) & 65535);
        break;
    case 256:
        if (active)
            active->v10(key);
        break;
    case 258:
        if (active)
            active->v12(key);
        break;
    case 257:
        if (active)
            active->v11(key);
        break;
    case 260:
        if (key == 18)
            break;
        if (active)
            active->v8(key);
        break;
    case 261:
        if (key == 18)
            break;
        if (key == 121 && (p & 0x20000000))
            Menu();
        if (key == 115 && (p & 0x20000000))
        {
            stop = 1;
            quit = 1;
            Field();
        }
        if (active)
            active->v9(key);
        break;
    case 515:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
        {
            Field();
            if (a->flags & 2048)
                a->v16(p & 65535, (p >> 16) & 65535);
            else
                a->v14(p & 65535, (p >> 16) & 65535);
        }
        break;
    case 516:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
        {
            Field();
            if (inputHost->active == a || (a->Visible() && a->v43()) || !a->Visible())
                a->v17(p & 65535, (p >> 16) & 65535);
        }
        break;
    case 517:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
            a->v18(p & 65535, (p >> 16) & 65535);
        break;
    case 518:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
        {
            Field();
            if (a->flags & 2048)
                a->v19(p & 65535, (p >> 16) & 65535);
            else
                a->v17(p & 65535, (p >> 16) & 65535);
        }
        break;
    case 519:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
        {
            Field();
            if (inputHost->active == a || (a->Visible() && a->v43()) || !a->Visible())
                a->v20(p & 65535, (p >> 16) & 65535);
        }
        break;
    case 520:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
            a->v21(p & 65535, (p >> 16) & 65535);
        break;
    case 521:
        a = Hit(p & 65535, (p >> 16) & 65535);
        if (a)
        {
            Field();
            if (a->flags & 2048)
                a->v22(p & 65535, (p >> 16) & 65535);
            else
                a->v20(p & 65535, (p >> 16) & 65535);
        }
        break;
    case 259:
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4faa71
enum
{
    TriangleList = 4,
    TransformedLit = 3,
    RenderFlags = 5,
    TextureState = 1
};
extern "C"
{
    void *memset(void *, int, unsigned);
    extern char groupStart[], groupEnd[], groupDraw[], groupLast[];
}
inline void Field()
{
    return;
}
struct GroupVertex
{
    float x, y, z, w;
    unsigned color, spec;
    float u, v;
};
struct GroupFace
{
    short pad[3], tex;
};
struct GroupDevice;
struct GroupOps
{
    int pad[10];
    int(__stdcall *Begin)(GroupDevice *);
    int(__stdcall *End)(GroupDevice *);
    int gap[11];
    int(__stdcall *State)(GroupDevice *, int, int);
    int more[5];
    int(__stdcall *Draw)(GroupDevice *, int, int, GroupVertex *, unsigned, int);
};
struct GroupDevice
{
    GroupOps *ops;
};
struct GroupMask
{
    int count, words;
    union {
        unsigned *bits;
        char *bytes;
    };
    void Set(int v, int state)
    {
        unsigned a, b;
        int c = v >> 5, d = v & 31;
        if (state)
        {
            b = 1 << d;
            bits[c] |= b;
        }
        else
        {
            a = ~(1 << d);
            bits[c] &= a;
        }
        return;
    }
};
struct GroupRenderer
{
    int unused, error, pad[4];
    unsigned limit;
    char space[316];
    GroupVertex *temp;
    GroupMask *used;
    int gap[3];
    GroupDevice *device;
    char more[11012];
    int handles[256];
    void Report(int, char *);
    int Render(GroupVertex *, int *, int *, GroupFace **, int);
};
int GroupRenderer::Render(GroupVertex *vertices, int *starts, int *sizes, GroupFace **faces, int count)
{
    GroupVertex *a;
    int b, c, d;
    short e;
    int f;
    unsigned g, h;
    short i;
    int j, k;
    unsigned l;
    int m, n, o;
    if (!count)
        return 0;
    memset(used->bytes, 0, used->words * 4u);
    m = 0;
    error = device->ops->Begin(device);
    if (error)
    {
        Report(error, groupStart);
        return error;
    }
    for (;;)
    {
        d = m;
        i = faces[d]->tex;
        j = 0;
        used->Set(d, 1);
        c = starts[d];
        k = c + 1;
        for (b = 1; sizes[d] - 1 > b; b++, k++)
        {
            temp[j] = vertices[c];
            j++;
            temp[j] = vertices[k];
            j++;
            temp[j] = vertices[k + 1];
            j++;
        }
        for (;;)
        {
            d++;
            if (d >= count)
            {
                l = j / 3;
                a = temp;
                f = handles[i];
                device->ops->State(device, TextureState, f);
                while (l > 0)
                {
                    if (limit < l)
                        g = limit;
                    else
                        g = l;
                    h = g * 3;
                    if (h > 0)
                        error = device->ops->Draw(device, TriangleList, TransformedLit, a, h, RenderFlags);
                    if (error)
                    {
                        Report(error, groupDraw);
                        return error;
                    }
                    l -= g;
                    a += h;
                }
                goto finish;
            }
            e = faces[d]->tex;
            if (e - 0 != i)
            {
                n = d >> 5;
                o = d & 31;
                Field();
                if (!((used->bits[n] >> o) & 1))
                {
                    m = d;
                    break;
                }
            }
            else
            {
                used->Set(d, 1);
                c = starts[d];
                k = c + 1;
                for (b = 1; sizes[d] - 1 > b; b++, k++)
                {
                    temp[j] = vertices[c];
                    j++;
                    temp[j] = vertices[k];
                    j++;
                    temp[j] = vertices[k + 1];
                    j++;
                }
            }
        }
        while ((++d) < count)
        {
            e = faces[d]->tex;
            if (e - 0 == i)
            {
                used->Set(d, 1);
                c = starts[d];
                k = c + 1;
                for (b = 1; sizes[d] - 1 > b; b++, k++)
                {
                    temp[j] = vertices[c];
                    j++;
                    temp[j] = vertices[k];
                    j++;
                    temp[j] = vertices[k + 1];
                    j++;
                }
            }
        }
        l = j / 3;
        a = temp;
        f = handles[i];
        device->ops->State(device, TextureState, f);
        while (l > 0)
        {
            if (limit < l)
                g = limit;
            else
                g = l;
            h = g * 3;
            if (h > 0)
                error = device->ops->Draw(device, TriangleList, TransformedLit, a, h, RenderFlags);
            if (error)
            {
                Report(error, groupLast);
                return error;
            }
            l -= g;
            a += h;
        }
    }
finish:
    error = device->ops->End(device);
    if (error)
    {
        Report(error, groupEnd);
        return error;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x42067f
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void Top(int v)
    {
        t = v;
        return;
    }
    TableRect *Intersect(TableRect *, TableRect);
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
struct TableFace
{
    char pad[9], height;
};
struct TableFont
{
    TableFace *face;
    int Width(char *);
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
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void RGB(int *, int, int, int);
    virtual void Color(int *, TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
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
    void Font(TableFont *f)
    {
        font = f;
        return;
    }
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Move(TablePoint &save, int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        save = a;
        return;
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
struct ThreeList
{
    int pad[9], id;
    void Read(int, char *);
};
struct ThreeEvent
{
    ThreeList *list;
    TablePort *port;
    TableRect box;
    int pad[2], index, flags, selected;
};
extern "C"
{
    char *threeToken(char *);
    int boxMagnitude(int);
    void *memset(void *, int, unsigned);
}
struct ThreePanel
{
    char pad[80];
    TableRGB bg;
    char gap[9];
    TableRGB fg;
    char more[30];
    TableRGB selected;
    char extra[133];
    ThreeList *list;
    char rest[17];
    TableFont *font;
    void Paint(ThreeEvent *);
};
void ThreePanel::Paint(ThreeEvent *msg)
{
    char a[512];
    int b, c;
    TableFont *d = 0;
    char *e;
    int f;
    TablePoint g, h;
    int i, j;
    TablePoint k, l;
    TablePort *m;
    memset(a, 0, 512);
    c = 0;
    Field();
    switch (msg->list->id)
    {
    case 2050:
        list->Read(msg->index, a);
        if (a[0] == 92)
        {
            if (a[1] == 42)
            {
                Field();
                d = msg->port->font;
                msg->port->Font(font);
                c = 1;
                Field();
                Field();
                msg->box.Top(msg->box.t - (boxMagnitude(msg->box.b - msg->box.t) + 1));
            }
            else if (a[1] == 45)
                return;
        }
        msg->port->Mode(0, -1);
        msg->port->Solid();
        msg->port->Color(&f, bg);
        msg->port->Fill(msg->box);
        msg->port->Blend();
        if (c)
        {
            Field();
            Field();
            Field();
            msg->port->Move(g, msg->box.l + 2, msg->box.b - font->face->height - 1);
        }
        else
        {
            Field();
            Field();
            msg->port->Move(h, msg->box.l + 2, msg->box.t);
        }
        msg->port->Color(&i, fg);
        if (msg->selected >= 0)
            msg->port->Color(&j, selected);
        if (c)
            e = threeToken(a + 2);
        else
            e = threeToken(a);
        if (e)
        {
            msg->port->Print(e, 0);
            e = threeToken(0);
            if (e)
            {
                Field();
                b = msg->port->font->Width(e);
                Field();
                Field();
                Field();
                msg->port->Move(k, msg->box.l + (boxMagnitude(msg->box.r - msg->box.l) + 1) / 2 - b / 2,
                                msg->box.t + 1);
                msg->port->Print(e, 0);
                e = threeToken(0);
                if (e)
                {
                    Field();
                    b = msg->port->font->Width(e);
                    Field();
                    Field();
                    msg->port->Move(l, msg->box.r - 2 - b, msg->box.t + 1);
                    msg->port->Print(e, 0);
                }
            }
        }
        break;
    }
    if (d)
    {
        m = msg->port;
        m->font = d;
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x45d396
struct ExitDesktop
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
    virtual void Show(int);
};
extern "C"
{
    extern int quitMode;
    extern char quitFile[];
    void stopInput();
    void stopServices();
    void stopDisplay();
}
struct ExitPanel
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
    virtual ~ExitPanel();
};
extern "C" ExitPanel *quitPanel;
struct ExitJournal
{
    ~ExitJournal();
};
extern "C" ExitJournal *quitJournal;
struct ExitOptions
{
    ~ExitOptions();
};
extern "C" ExitOptions *quitOptions;
struct ExitStory
{
    ~ExitStory();
};
extern "C" ExitStory *quitStory;
struct ExitCache
{
    ~ExitCache();
};
extern "C" ExitCache *quitCache;
struct ExitInventory
{
    ~ExitInventory();
};
extern "C" ExitInventory *quitInventory;
struct ExitSubtitles
{
    ~ExitSubtitles();
};
extern "C" ExitSubtitles *quitSubtitles;
struct ExitGlide
{
    ~ExitGlide();
};
extern "C" ExitGlide *quitGlide;
struct ExitDirect
{
    ~ExitDirect();
};
extern "C" ExitDirect *quitDirect;
struct ExitScene
{
    void Close();
    ~ExitScene();
};
extern "C" ExitScene *quitScene;
struct ExitInput
{
    ~ExitInput();
};
extern "C" ExitInput *quitInput;
struct ExitDefaults
{
    ~ExitDefaults();
};
extern "C" ExitDefaults *quitDefaults;
struct ExitSettings
{
    void Save();
    ~ExitSettings();
};
extern "C" ExitSettings *quitSettings;
struct ExitVideo
{
    ~ExitVideo()
    {
        return;
    }
};
extern "C" ExitVideo *quitVideo;
struct ExitHost
{
    int pad;
    ExitDesktop *root;
    ExitDesktop *Desktop()
    {
        return root;
    }
    ~ExitHost();
};
extern "C" ExitHost *quitHost;
struct ExitResources
{
    ~ExitResources();
};
extern "C" ExitResources *quitResources;
struct ExitFiles
{
    void *Find(char *, int);
    void Remove(void *);
    void Flush();
    ~ExitFiles();
};
extern "C" ExitFiles *quitFiles;
struct ExitClock
{
    ~ExitClock();
};
extern "C" ExitClock *quitClock;
struct ExitMixer
{
    void Stop();
    void Pause();
    ~ExitMixer();
};
extern "C" ExitMixer *quitMixer;
extern "C" void shutdownRetailServices()
{
    void *a;
    if (quitMixer)
    {
        quitMixer->Stop();
        quitMixer->Pause();
    }
    stopInput();
    if (quitPanel)
    {
        delete quitPanel;
        quitPanel = 0;
    }
    if (quitJournal)
    {
        delete quitJournal;
        quitJournal = 0;
    }
    if (quitOptions)
    {
        delete quitOptions;
        quitOptions = 0;
    }
    if (quitStory)
    {
        delete quitStory;
        quitStory = 0;
    }
    if (quitCache)
    {
        delete quitCache;
        quitCache = 0;
    }
    if (quitInventory)
    {
        delete quitInventory;
        quitInventory = 0;
    }
    if (quitSubtitles)
    {
        delete quitSubtitles;
        quitSubtitles = 0;
    }
    if (quitScene)
        quitScene->Close();
    if (quitMode == 3)
    {
        if (quitGlide)
        {
            delete quitGlide;
            quitGlide = 0;
        }
    }
    else
    {
        if (quitDirect)
        {
            delete quitDirect;
            quitDirect = 0;
        }
    }
    if (quitScene)
    {
        delete quitScene;
        quitScene = 0;
    }
    if (quitInput)
    {
        delete quitInput;
        quitInput = 0;
    }
    if (quitFiles)
    {
        a = quitFiles->Find(quitFile, 1);
        if (a)
            quitFiles->Remove(a);
        quitFiles->Flush();
    }
    stopServices();
    if (quitDefaults)
    {
        delete quitDefaults;
        quitDefaults = 0;
    }
    if (quitSettings)
    {
        quitSettings->Save();
        delete quitSettings;
        quitSettings = 0;
    }
    if (quitVideo)
    {
        delete quitVideo;
        quitVideo = 0;
    }
    stopDisplay();
    if (quitHost)
    {
        quitHost->Desktop()->Show(0);
        delete quitHost;
        quitHost = 0;
    }
    if (quitResources)
    {
        delete quitResources;
        quitResources = 0;
    }
    if (quitFiles)
    {
        delete quitFiles;
        quitFiles = 0;
    }
    if (quitClock)
    {
        delete quitClock;
        quitClock = 0;
    }
    if (quitMixer)
    {
        delete quitMixer;
        quitMixer = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x446e99
inline void Field()
{
    return;
}
struct SceneBox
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
struct SceneLayer
{
    char pad[88];
    int mode;
    short unused;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int gap[2], font, more[9], ink;
    void Mode(int, int);
    void Opaque()
    {
        int old = blend;
        blend = 0;
        Mode(kind, -1);
        return;
    }
    void Ink(int c)
    {
        ink = c;
        return;
    }
    void Font(int f)
    {
        font = f;
        return;
    }
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Fill(SceneBox);
    SceneLayer *Copy(SceneBox);
};
struct SceneClip
{
    char data[179];
    SceneClip();
    int Load(char *, char *, SceneLayer *, int, int, int, int);
    void Start(int);
};
struct SceneError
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
    virtual ~SceneError();
    char data[273];
    SceneError(char *, char *, int);
    void Run();
};
struct SceneHost
{
    SceneLayer *Begin(int);
    void End();
    void Timer(int, int, void *);
};
extern "C"
{
    void storyFile(int, int, char *);
    void _splitpath(char *, char *, char *, char *, char *);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int sprintf(char *, char *, ...);
    __declspec(dllimport) void __stdcall OutputDebugStringA(char *);
    int scenePacked(char *);
    SceneLayer *sceneRead(char *, char *);
    extern SceneHost *sceneHost;
    extern int sceneBlack;
    extern char *scenePack;
    extern char sceneProblem[], sceneTitle[];
}
struct ScenePlayer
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
    char pad[213];
    int font;
    char rest[40];
    int ready;
    char path[128];
    SceneClip *clip;
    SceneLayer *port;
    char gap[201];
    int id, internal, animated, option, unused, display, x, y;
    char disc;
    void Special();
    void Close(int);
    void Begin();
    void Show();
};
void ScenePlayer::Begin()
{
    SceneLayer *a;
    int b;
    char *c;
    char d[256], e[16], f[16];
    SceneBox g;
    SceneError *h;
    char i[256];
    Move(x, y);
    storyFile(id, disc, path);
    if (display)
    {
        if (internal)
        {
            Special();
            b = 1;
        }
        else
        {
            _splitpath(path, 0, 0, f, e);
            strcpy(d, f);
            strcat(d, e);
            if (scenePacked(d))
                c = scenePack;
            else
            {
                strcpy(d, path);
                c = 0;
            }
            if (animated)
            {
                clip = new SceneClip;
                a = sceneHost->Begin(0);
                g.Set(x, y, x + 640, y + 480);
                port = a->Copy(g);
                port->Opaque();
                port->Ink(sceneBlack);
                port->Solid();
                port->Fill(g);
                port->Font(font);
                if (c)
                    b = clip->Load(c, d, port, 0, 0, 256, 0);
                else
                    b = clip->Load(d, 0, port, 0, 0, 256, 0);
                if (b)
                    clip->Start(1);
                sceneHost->End();
            }
            else
            {
                port = sceneRead(c, d);
                if (port)
                {
                    port->Font(font);
                    b = 1;
                }
                else
                    b = 0;
            }
        }
        if (!b)
        {
            sprintf(i, sceneProblem, path);
            OutputDebugStringA(i);
            h = new SceneError(sceneTitle, path, 2);
            h->Run();
            delete h;
            Close(-1);
        }
    }
    else
        b = 1;
    if (b)
    {
        sceneHost->Timer(60, 10, this);
        ready = 1;
        if (option >= 0)
            Show();
    }
}
#endif

#if RETAIL_ROUTINE == 0x4881d2
inline void Field()
{
    return;
}
struct TickRect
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
struct TickPoint
{
    int x, y;
};
struct TickPort
{
    int pad[2], w, rest[16], x, y, unused, mode, gap[3];
    void *font;
    int spare[9], ink;
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    void Ink(int x)
    {
        ink = x;
        return;
    }
    void Font(void *x)
    {
        font = x;
        return;
    }
    void Fill(TickRect);
    void Print(char *, int);
    TickPoint Move(int u, int v)
    {
        TickPoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
};
struct TickHost
{
    int pad[7];
    TickPort *screen;
    TickPort *Begin(int);
    void End();
};
struct TickWindow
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
    virtual void Repaint();
};
struct TickText
{
    int data[2];
    TickText(TickWindow *);
    ~TickText();
    void Clear();
    void Append(char *, int);
};
struct TickInk
{
    int value;
    TickInk();
};
struct TickColors
{
    TickInk Get(int);
};
struct TickRecord
{
    int size, frame, unused, color, lang;
    char text[1];
};
extern "C"
{
    extern TickHost *tickHost;
    extern TickColors *tickColors;
    extern int tickBlack, tickWhite, tickDebug, tickX[], tickY[], tickRows[2][16];
    extern void *tickFont;
    char *tickWrap(char *, int, int, char *, int *, void *, int);
}
struct TickTrack
{
    int active, pad;
    char name[128];
    int last, lang;
    TickRecord *first, *current;
    int count, index;
    TickWindow *window;
    char append;
    int Update(int);
};
int TickTrack::Update(int time)
{
    int a = 0;
    TickPort *b;
    TickRect c;
    int d, e, f;
    TickRecord *g;
    int h;
    TickRecord *i;
    Field();
    if (active)
    {
        TickText j(window);
        c.l = c.t = c.r = c.b = 0;
        Field();
        Field();
        Field();
        if (tickHost->screen->w == 640)
        {
            c.Set(0, 420, 640, 480);
            d = 0;
        }
        else
        {
            c.Set(0, 500, 720, 600);
            d = 1;
        }
        if (last > time)
            return 0;
        else if (index == -1)
        {
            f = 0;
            i = first;
        }
        else
        {
            f = index;
            i = current;
        }
        b = tickHost->Begin(0);
        g = i;
        int k;
        void *l;
        char *m;
        char n[4][128];
        struct
        {
            int lines;
            void *font;
            int width;
        } o;
        for (e = f; count > f; f++)
        {
            if (lang == i->lang)
            {
                if (i->frame > time)
                {
                    i = g;
                    f = e;
                    break;
                }
                g = i;
                e = f;
            }
            i = (TickRecord *)((char *)i + i->size);
        }
        if (count <= f)
        {
            i = g;
            f = e;
        }
        if (current != i)
        {
            a = 1;
            if (!append)
            {
                if (window)
                    j.Clear();
                else
                {
                    b->Solid();
                    b->Ink(tickBlack);
                    b->Fill(c);
                }
                k = f;
            }
            else if (f == -1 || index > f)
            {
                if (window)
                    j.Clear();
                else
                {
                    b->Solid();
                    b->Ink(tickBlack);
                    b->Fill(c);
                }
                k = 0;
            }
            else
                k = index + 1;
            for (; k - 0 <= f; k++)
            {
                if (lang == i->lang)
                {
                    if (window)
                        j.Append(i->text, i->color);
                    else
                    {
                        Field();
                        l = b->font;
                        o.font = tickFont;
                        m = i->text;
                        o.lines = 0;
                        b->font = o.font;
                        Field();
                        b->Ink(tickColors->Get(i->color).value);
                        while (*m && o.lines != 4)
                        {
                            m = tickWrap(m, 580, 3, n[o.lines], &o.width, o.font, 1);
                            o.lines++;
                        }
                        for (h = 0; o.lines > h; h++)
                        {
                            b->Move(tickX[d], tickRows[d][(o.lines - 1) * 4 + h]);
                            b->Print(n[h], 0);
                        }
                        if (tickDebug >= 3)
                        {
                            b->Ink(tickWhite);
                            b->Move(tickX[d], tickY[d]);
                            b->Print(name, 0);
                        }
                        b->Font(l);
                    }
                }
                g = i;
                i = (TickRecord *)((char *)i + i->size);
            }
            if (window)
                window->Repaint();
            index = f;
            current = g;
        }
        last = time;
        tickHost->End();
    }
    return a;
}
#endif
