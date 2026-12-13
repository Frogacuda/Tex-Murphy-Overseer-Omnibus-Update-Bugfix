#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c48f8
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
    void (ClipSheet::*Release)(int);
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
    char pad[48];
    ClipPic(char *);
    ~ClipPic();
    ClipSheet *Get(int, int);
};
struct PictureFrame
{
    char pad[20];
    Rect bounds;
    char gap[100];
    ClipSheet *image;
    void Load(char *, int);
};
void PictureFrame::Load(char *file, int state)
{
    Rect a;
    {
        ClipSheet *c, *d, *e;
        Rect f, g;
        ClipSheet *h;
        SheetOps *i;
        a = bounds;
        Field();
        clipHost->Acquire(0);
        if (image)
        {
            e = image;
            d = e;
            if (d)
            {
                (d->*d->ops->Release)(1);
                Field();
            }
        }
        h = clipHost->screen;
        Field();
        i = h->ops;
        Field();
        Field();
        image = (h->*i->Make)(boxMagnitude(a.r - a.l) - 3, boxMagnitude(a.b - a.t) - 3);
        ClipPic b(file);
        Field();
        c = b.Get(1, image->depth);
        f = c->box;
        Field();
        g.Set(f.l, f.b, f.r, f.t);
        Field();
        image->Stretch(a, c, g);
    }
    clipHost->Release();
    state = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4189aa
inline void Field()
{
    return;
}
struct PuzzleRect
{
    int l, t, r, b;
};
struct PuzzleChild
{
    char pad[20];
    PuzzleRect rect;
    PuzzleRect Bounds()
    {
        return rect;
    }
    void Hide();
    void Start();
    void Enable(int);
    void Resume();
};
struct PuzzleScreen
{
    int pad[4], depth;
    PuzzleScreen *Copy(PuzzleRect);
};
struct PuzzleAsset
{
    char pad[48];
    PuzzleAsset(char *, char *, int);
    ~PuzzleAsset();
    PuzzleScreen *Load(int, int);
};
struct PuzzleFiles
{
    int Push(char *, int);
    void Pop(int);
};
struct PuzzleWM
{
    int pad[7];
    PuzzleScreen *screen;
    char rest[180];
    PuzzleChild *cursor;
};
struct PuzzlePair
{
    int x, y;
};
extern "C"
{
    extern PuzzleFiles *puzzleFiles;
    extern PuzzleWM *puzzleWM;
    extern char puzzleDirectory[], puzzlePattern[], puzzleArchive[];
    void *memcpy(void *, const void *, unsigned);
    int sprintf(char *, const char *, ...);
}
struct PuzzleBoard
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
    char pad[0xfd];
    PuzzleScreen *layer;
    char gap[0x11fd - 0x105];
    char flags, extra[13];
    PuzzleScreen *art[8];
    PuzzlePair origin, position;
    char tail[0x1274 - 0x123b];
    PuzzleScreen *back;
    PuzzleChild *timer, *child;
    PuzzleChild *Find(int);
    void Setup();
    void Init();
    void Refresh(int);
    void Reset(int);
    void Cue(int, int, int);
};
void PuzzleBoard::Setup()
{
    int a;
    char b[16];
    int c;
    child = Find(2702);
    child->Hide();
    back = layer->Copy(child->Bounds());
    Init();
    Refresh(1);
    a = puzzleFiles->Push(puzzleDirectory, 0);
    for (c = 0; c < 8; c++)
    {
        sprintf(b, puzzlePattern, c + 8);
        PuzzleAsset d(puzzleArchive, b, 0);
        Field();
        Field();
        art[c] = d.Load(2, puzzleWM->screen->depth);
    }
    puzzleFiles->Pop(a);
    Reset(0);
    memcpy(&position, &origin, 8);
    if (!(flags & 1))
    {
        puzzleWM->cursor->Enable(1);
        v41();
        Cue(96, 17, 1);
        flags |= 1;
        puzzleWM->cursor->Resume();
    }
    timer->Start();
}
#endif

#if RETAIL_ROUTINE == 0x475b95
inline void Field()
{
    return;
}
struct SolvePoint
{
    int x, y;
};
struct SolveRect
{
    int l, t, r, b;
    SolveRect Offset(SolvePoint q)
    {
        SolvePoint p = q;
        l += p.x;
        t += p.y;
        r += p.x;
        b += p.y;
        return *this;
    }
};
struct SolvePiece
{
    int pad[2];
    SolveRect rect;
    char extra[34];
};
struct SolveScreen
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~SolveScreen();
    int pad[3], depth;
    void Draw(int, int, SolveScreen *);
};
struct SolveText
{
    int pad[51], flags;
    void Hide()
    {
        flags |= 8;
        return;
    }
    void Show(SolveScreen *, int);
};
struct SolveHost
{
    int pad[7];
    SolveScreen *screen;
    SolveScreen *Acquire(int);
    void Release();
};
struct SolveAsset
{
    char pad[48];
    SolveAsset(char *, char *, int);
    ~SolveAsset();
    SolveScreen *Read(int, int);
};
extern "C"
{
    extern SolveHost *solveHost;
    extern char codeSolved, solvePath[], solveName[];
    void solvePause(int, int);
}
struct SolvePanel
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
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    char pad[16];
    int x, y;
    char gap[0x101 - 28];
    SolveScreen *layer;
    char extra[20];
    int count;
    char space[0x548 - 0x11d];
    SolvePiece pieces[1];
    char more[0x10c8 - 0x582];
    SolveText *text;
    char tail[0x120b - 0x10cc];
    int enabled;
    void Open();
    void Check();
    void Finish();
    void Show();
};
void SolvePanel::Show()
{
    SolvePiece *a;
    SolveScreen *b;
    int c;
    SolveScreen *d;
    SolvePoint e;
    e.x = 1000;
    e.y = 0;
    Field();
    Open();
    Check();
    v64();
    Field();
    if ((codeSolved & 1) && enabled)
    {
        if (text)
            text->Hide();
        a = pieces;
        for (c = 0; count > c; c++)
        {
            a->rect.Offset(e);
            a++;
        }
        {
            SolveAsset f(solvePath, solveName, 0);
            Field();
            Field();
            d = f.Read(2, solveHost->screen->depth);
            layer->Draw(170, 146, d);
            delete d;
        }
        b = solveHost->Acquire(0);
        Field();
        Field();
        Field();
        Field();
        b->Draw(x, y, layer);
        if (text)
            text->Show(b, 3);
        solvePause(2000, 0);
        solveHost->Release();
    }
    Finish();
}
#endif

#if RETAIL_ROUTINE == 0x4f8fb0
struct DriverBase
{
    virtual void Reset();
    char pad[340];
    DriverBase();
    ~DriverBase();
};
struct DriverHost
{
    void Bind(int *);
};
struct DriverSlots
{
    int max, count;
    int *table;
    DriverSlots()
    {
        max = 5000;
        count = 157;
        table = new int[count];
        for (int j = 0; count > j; j++)
            table[j] = 0;
        return;
    }
};
struct DriverConfig
{
    int values[11];
};
struct GameDriver : DriverBase
{
    char *heap;
    DriverSlots *slots;
    DriverHost *host;
    int token, a, b, c;
    char gap[0x1a0 - 0x174];
    int option;
    char more[20];
    int zero;
    int other[3], index;
    char tail[0xc6c - 0x1cc];
    int flag;
    char pad2[0x2000];
    int current, table[256], last;
    virtual void Reset();
    void Init();
    void Configure(DriverConfig *);
    GameDriver(DriverHost *, int);
};
GameDriver::GameDriver(DriverHost *p, int flags)
{
    int i;
    DriverConfig j;
    host = p;
    if (host)
        host->Bind(&token);
    a = 0;
    b = 0;
    c = 0;
    if (flags & 2)
        option = 1;
    else
        option = 0;
    flag = 0;
    index = -1;
    zero = 0;
    current = 0;
    Init();
    last = 0;
    j.values[0] = 1;
    j.values[1] = 4;
    j.values[2] = 1;
    j.values[3] = 1;
    j.values[4] = 2;
    j.values[5] = 2;
    j.values[6] = 2;
    j.values[7] = 3;
    j.values[8] = 0;
    j.values[9] = 0;
    j.values[10] = 0;
    Configure(&j);
    heap = new char[0x23280];
    slots = new DriverSlots;
    for (i = 0; i < 256; i++)
        table[i] = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47a9b0
inline void Field()
{
    return;
}
struct ActionScript
{
    char pad[2], query;
    unsigned short chosen, options;
    char gap[0x98d - 7];
    int sound;
    int Run(int);
    int Options(int id)
    {
        query = 1;
        Field();
        int ok = Run(id);
        query = 0;
        Field();
        if (ok)
        {
            Field();
            return options;
        }
        return 0;
    }
};
struct ActionAudio
{
    void Stop(int);
    void Reset(int);
};
extern "C"
{
    extern ActionScript *actionScript;
    extern ActionAudio *actionAudio, *actionView;
}
struct ActionMenu
{
    char pad[0x1e5];
    int count;
    char tail[3];
    ActionMenu(int);
    ~ActionMenu();
    void Add(int);
    int Select(int, int, int);
};
extern "C" int ChooseAction(int source, int id, int x, int y, int z)
{
    int a, b;
    b = 0;
    a = actionScript->Options(id);
    if (a)
    {
        ActionMenu c(source);
        int d;
        ActionScript *e, *f, *g;
        if (a & 1)
            c.Add(1);
        if (a & 2)
            c.Add(2);
        if (a & 4)
            c.Add(4);
        if (a & 8)
            c.Add(8);
        if (a & 128)
            c.Add(128);
        if (a & 16)
            c.Add(16);
        if (a & 32)
            c.Add(32);
        if (a & 256)
            c.Add(256);
        if (a & 512)
            c.Add(512);
        Field();
        if (c.count > 0)
        {
            Field();
            d = c.Select(x, y, z);
            if (d > 0)
            {
                Field();
                actionAudio->Stop(actionScript->sound);
                e = actionScript;
                e->sound = -1;
                Field();
                g = actionScript;
                f = actionScript;
                f->chosen = (unsigned short)d;
                Field();
                b = actionScript->Run(id);
                Field();
                actionView->Reset(0);
            }
        }
    }
    return b;
}
#endif

#if RETAIL_ROUTINE == 0x4378d8
inline void Field()
{
    return;
}
struct ClipWindow
{
    void *Acquire(int);
    void Release();
    void Play(void *, int, int);
    void Stop(void *, int);
    void Pump();
};
struct VideoClip
{
    char pad[179];
    VideoClip();
    ~VideoClip();
    int Load(char *, char *, void *, int, int, int, int);
    void Start(int);
};
extern "C"
{
    extern ClipWindow *videoWin;
    extern char clipNameA[], clipNameB[], clipFileA[], clipFileB[];
}
struct DualClips
{
    char pad[20];
    int x, y;
    char gap[104];
    int done;
    char tail[0x4e8 - 0x88];
    VideoClip *first, *second;
    void Play();
};
void DualClips::Play()
{
    void *a;
    a = videoWin->Acquire(0);
    first = new VideoClip;
    Field();
    Field();
    Field();
    Field();
    if (first->Load(clipFileA, clipNameA, a, x + 125, y + 155, 256, 0))
    {
        second = new VideoClip;
        Field();
        Field();
        Field();
        Field();
        second->Load(clipFileB, clipNameB, a, x, y + 173, 256, 0);
        first->Start(1);
        second->Start(1);
        videoWin->Play(this, 0, 108);
        done = 0;
        while (!done)
            videoWin->Pump();
        videoWin->Stop(this, 0);
    }
    videoWin->Release();
    if (second)
        delete second;
    if (first)
        delete first;
}
#endif

#if RETAIL_ROUTINE == 0x442214
inline void Field()
{
    return;
}
struct PageOptions
{
    int pad[95], alternate;
};
extern "C" PageOptions *pageOptions;
struct PageOwner
{
    int parent, pad[7], page, next, gap[2], done;
    void Close();
    void Run();
};
struct GamePage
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
    virtual ~GamePage();
    void Show();
};
struct GamePage0 : GamePage
{
    char pad[269];
    GamePage0(PageOwner *, int);
};
struct GamePage1 : GamePage
{
    char pad[349];
    GamePage1(PageOwner *, int);
};
struct GamePage2 : GamePage
{
    char pad[499];
    GamePage2(PageOwner *, int);
};
struct GamePage3 : GamePage
{
    char pad[265];
    GamePage3(PageOwner *, int);
};
struct GamePage4 : GamePage
{
    char pad[265];
    GamePage4(PageOwner *, int, int);
};
void PageOwner::Run()
{
    GamePage *a;
    int b;
    done = 0;
    while (!done)
    {
        switch (page)
        {
        case 0:
            a = new GamePage0(this, parent);
            break;
        case 1:
            a = new GamePage1(this, parent);
            break;
        case 2:
            a = new GamePage2(this, parent);
            break;
        case 3:
            a = new GamePage3(this, parent);
            break;
        case 4:
            Field();
            if (pageOptions->alternate)
                b = 1023;
            else
                b = 1055;
            a = new GamePage4(this, parent, b);
            break;
        }
        a->Show();
        delete a;
        if (!done)
            page = next;
    }
    Close();
}
#endif

#if RETAIL_ROUTINE == 0x45ab40
struct SurfaceDesc
{
    int size, pad[20], depth, tail[5];
};
struct RawSurface
{
    void **ops;
};
struct SurfaceAPI
{
    void *pad[22];
    int(__stdcall *Describe)(RawSurface *, SurfaceDesc *);
};
struct EightSurface
{
    char pad[248];
    EightSurface(RawSurface *);
};
struct HighSurface
{
    char pad[248];
    HighSurface(RawSurface *);
};
struct SixteenSurface
{
    char pad[248];
    SixteenSurface(RawSurface *);
};
struct TwentyFourSurface
{
    char pad[248];
    TwentyFourSurface(RawSurface *);
};
struct ThirtyTwoSurface
{
    char pad[248];
    ThirtyTwoSurface(RawSurface *);
};
extern "C" void *MakeGameSurface(RawSurface *p, char high)
{
    SurfaceDesc a;
    a.size = 108;
    ((SurfaceAPI *)p->ops)->Describe(p, &a);
    switch (a.depth)
    {
    case 8:
        return new EightSurface(p);
    case 16:
        if (high)
            return new HighSurface(p);
        else
            return new SixteenSurface(p);
    case 24:
        return new TwentyFourSurface(p);
    case 32:
        return new ThirtyTwoSurface(p);
    default:
        return 0;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x48e921
inline void Field()
{
    return;
}
struct PuzzleRect
{
    int l, t, r, b;
};
struct PuzzleChild
{
    char pad[20];
    PuzzleRect rect;
    PuzzleRect Bounds()
    {
        return rect;
    }
    void Hide();
    void Start();
    void Enable(int);
    void Resume();
};
struct PuzzleScreen
{
    int pad[2], w, height, depth;
    PuzzleScreen *Copy(PuzzleRect);
};
struct PuzzleAsset
{
    char pad[48];
    PuzzleAsset(char *, char *, int);
    ~PuzzleAsset();
    PuzzleScreen *Load(int, int);
};
struct PuzzleFiles
{
    int Push(char *, int);
    void Pop(int);
};
struct PuzzleWM
{
    int pad[7];
    PuzzleScreen *screen;
    char rest[180];
    PuzzleChild *cursor;
    void Capture(void *, int);
    void Timer(void *, int, int);
};
struct PuzzlePair
{
    int x, y;
};
extern "C"
{
    extern PuzzleFiles *puzzleFiles;
    extern PuzzleWM *puzzleWM;
    extern char iconDirectory[], iconPattern[], iconArchive[];
    void *memcpy(void *, const void *, unsigned);
    int sprintf(char *, const char *, ...);
}
struct ItemArtRecord
{
    PuzzleScreen *image;
    char gap[17];
};
struct ItemMixer
{
    int Create(int);
    void Play(int);
};
extern "C"
{
    extern ItemArtRecord itemArtA[], itemArtB[];
    extern ItemMixer *itemMixer;
    int cueOpen(int, int);
    int boxMagnitude(int);
}
struct ItemGrid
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
    virtual void v47(int, int);
    char pad[16];
    int l, t, r, b;
    char gap[0x101 - 36];
    PuzzleScreen *layer;
    int unused;
    PuzzleScreen *icons[8];
    char tail[0x1f5 - 0x129];
    int ready;
    char extra[0x333 - 0x1f9];
    int current;
    char more[0x7b9 - 0x337];
    int channel, sample, mask;
    void Draw(PuzzleScreen *);
    int Pick(int, int);
    void Activate(int);
    void Init();
};
void ItemGrid::Init()
{
    int a;
    char b[16];
    ItemArtRecord *c;
    int d;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    v47((puzzleWM->screen->w - (boxMagnitude(r - l) + 1)) / 2,
        (puzzleWM->screen->height - (boxMagnitude(this->b - t) + 1)) / 2);
    Draw(layer);
    a = puzzleFiles->Push(iconDirectory, 0);
    c = itemArtA;
    for (d = 0; d < 8; d++)
    {
        sprintf(b, iconPattern, d);
        {
            PuzzleAsset e(iconArchive, b, 0);
            Field();
            Field();
            icons[d] = e.Load(2, puzzleWM->screen->depth);
        }
        if (d == 4)
            c = itemArtB;
        c->image = icons[d];
        c++;
    }
    puzzleFiles->Pop(a);
    puzzleWM->Capture(this, 1);
    v43();
    current = Pick(0, 0);
    Activate(current);
    ready = 1;
    sample = cueOpen(96, 19);
    if (!sample)
        return;
    channel = itemMixer->Create(sample);
    if (channel >= 0 && channel < 31)
        mask |= 1 << channel;
    itemMixer->Play(channel);
    puzzleWM->cursor->Enable(1);
    puzzleWM->Timer(this, 0, 1000);
}
#endif
