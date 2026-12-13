#pragma pack(1)
#if RETAIL_ROUTINE == 0x4612ee
extern "C"
{
    extern char helpTitle[], helpFile[];
    extern int helpFirst, helpSecond, helpCheck;
    void helpDraw(unsigned, int);
    void helpCenter(int, int);
    __declspec(dllimport) int wsprintfA(char *, char *, ...);
    __declspec(dllimport) int __stdcall GetDesktopWindow();
    __declspec(dllimport) int __stdcall GetWindowTextA(int, char *, int);
    __declspec(dllimport) int __stdcall SetWindowTextA(int, char *);
    __declspec(dllimport) int __stdcall GetDlgItemTextA(int, int, char *, int);
    __declspec(dllimport) int __stdcall SetDlgItemTextA(int, int, char *);
    __declspec(dllimport) int __stdcall EndDialog(int, int);
    __declspec(dllimport) int __stdcall GetDlgItem(int, int);
    __declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
    __declspec(dllimport) int __stdcall WinHelpA(int, char *, int, int);
    int __stdcall HelpDialog(int win, unsigned msg, unsigned w, int l)
    {
        char a[256], b[256];
        int c;
        switch (msg)
        {
        case 43:
            helpDraw(w, l);
            break;
        case 272:
            helpCenter(win, GetDesktopWindow());
            GetWindowTextA(win, a, 256);
            wsprintfA(b, a, helpTitle);
            SetWindowTextA(win, b);
            GetDlgItemTextA(win, 2757, a, 256);
            wsprintfA(b, a, helpFirst);
            SetDlgItemTextA(win, 2757, b);
            GetDlgItemTextA(win, 2758, a, 256);
            wsprintfA(b, a, helpSecond);
            SetDlgItemTextA(win, 2758, b);
            return 1;
            break;
        case 273:
            switch ((int)(w & 65535))
            {
            case 1:
                EndDialog(win, 1);
                break;
            case 2:
                EndDialog(win, 2);
                break;
            case 2753:
                if (SendMessageA(GetDlgItem(win, 2753), 240, 0, 0))
                    helpCheck = 1;
                else
                    helpCheck = 0;
                break;
            case 9:
                WinHelpA(win, helpFile, 1, 76);
                break;
            }
            break;
        case 536:
            switch (w)
            {
            case 0:
                return 1;
            case 6:
            case 7:
                return 1;
            case 4:
                return 1;
            }
            break;
        case 83:
            c = l;
            WinHelpA(win, helpFile, 1, 76);
            return 1;
        }
        return 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x41174c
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
            if (vl + 0 < vr)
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
extern "C" int boxMagnitude(int);
struct MarkPoint
{
    int x, y;
};
struct MarkerLayer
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
    virtual int *Color(int *, int, int, int);
    char pad[90];
    unsigned short low : 3, blend : 1, mode : 4, high : 8;
    char gap[116];
    int ink;
    void Mode(int, int);
    void Blit(int, int, MarkerLayer *, Rect);
};
struct MarkerPanel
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
    virtual void Update(Rect);
    char pad[253];
    MarkerLayer *layer;
    char gap[0xb58 - 0x105];
    MarkerLayer *art, *base;
    Rect rect;
    int frame;
    void Draw(int);
};
void MarkerPanel::Draw(int flags)
{
    MarkPoint a, b;
    int c;
    Rect d, e;
    int f;
    MarkerLayer *g;
    int h;
    struct
    {
        int l1, t1, r1, b1;
    } i;
    MarkPoint j;
    struct
    {
        int l2, t2, r2, b2;
    } k;
    MarkPoint l;
    int m;
    MarkerLayer *n;
    Field();
    h = (boxMagnitude(rect.b - rect.t) + 1) * frame;
    a.x = 0;
    a.y = h;
    Field();
    b.x = 221;
    b.y = 178;
    Field();
    f = *layer->Color(&c, 252, 0, 252);
    g = layer;
    g->ink = f;
    Field();
    n = layer;
    m = n->blend;
    n->blend = 1;
    n->Mode(n->mode, -1);
    Field();
    if (flags & 1)
        layer->Blit(b.x, b.y, base, rect);
    if (flags & 2)
    {
        j = a;
        i.b1 = (rect.b - 0 - 0 - 0 - 0) + j.y;
        i.r1 = (rect.r - 0 - 0 - 0 - 0) + j.x;
        i.t1 = (rect.t - 0 - 0 - 0 - 0) + j.y;
        i.l1 = (rect.l - 0 - 0 - 0 - 0) + j.x;
        d.Set(i.l1, i.t1, i.r1, i.b1);
        Field();
        layer->Blit(b.x, b.y, art, d);
    }
    l = b;
    k.b2 = (rect.b - 0 - 0 - 0 - 0) + l.y;
    k.r2 = (rect.r - 0 - 0 - 0 - 0) + l.x;
    k.t2 = (rect.t - 0 - 0 - 0 - 0) + l.y;
    k.l2 = (rect.l - 0 - 0 - 0 - 0) + l.x;
    e.Set(k.l2, k.t2, k.r2, k.b2);
    Field();
    Update(e);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x500fb0
inline void Field()
{
    return;
}
struct RenderNode
{
    int pad;
    void *data;
    int gap[3], dirty, tail[5];
    RenderNode();
    ~RenderNode();
    void Update();
};
struct RenderList
{
    int pad[13], a, gap[2], b, more[2], c, extra[2], d, last[2], e;
    void Begin(RenderNode *);
    void Submit(void *, void *);
};
struct RenderSet
{
    int pad[16], extras, count;
    char gap[0x7c - 0x48];
    void **extra;
    char more[0xb4 - 0x80];
    RenderList *list;
    char unused[0x100 - 0xb8];
    int active, sorted;
    RenderNode **buffers[2];
    int other[2];
    char data[0x1ac - 0x118];
    int s, t, u, v, w;
    void Render(void *);
};
void RenderSet::Render(void *p)
{
    int a;
    int c;
    RenderNode **d;
    void **e;
    int f;
    RenderNode **g;
    c = 0;
    a = count - 1;
    d = buffers[active];
    RenderNode b;
    active = 1 - active;
    g = buffers[active];
    if (sorted)
        for (c = 0; count > c; c++, d++, g++)
        {
            Field();
            if ((*d)->dirty)
            {
                sorted = c;
                break;
            }
            *g = *d;
        }
    if (count > c)
    {
        list->Begin(*d);
        for (; count > c; c++, d++)
        {
            Field();
            if ((*d)->dirty)
            {
                buffers[active][a] = *d;
                a--;
            }
            else
            {
                *g = *d;
                g++;
                list->Submit(p, (*d)->data);
                sorted++;
            }
        }
        a++;
        d = buffers[active] + a;
        for (c = a; count > c; c++, d++)
        {
            (*d)->Update();
            list->Submit(p, (*d)->data);
        }
    }
    else
    {
        b.data = data;
        list->Begin(&b);
    }
    s = list->a;
    t = list->b;
    u = list->c;
    v = list->e;
    w = list->d;
    e = extra;
    for (f = 0; extras > f; f++, e++)
        list->Submit(p, *e);
}
#endif

#if RETAIL_ROUTINE == 0x47c55e
inline void Field()
{
    return;
}
struct ActionLayer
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
    virtual int *Color(int *, int, int, int);
    char pad[90];
    unsigned short low : 3, h0 : 1, mode : 4, high : 8;
    char gap[116];
    int e0;
    void SetInk(int x)
    {
        e0 = x;
        return;
    }
    void Blend()
    {
        int old = h0;
        h0 = 1;
        Mode(mode, -1);
        return;
    }
    void Mode(int, int);
};
struct ActionWindows
{
    ActionLayer *Acquire(int);
    void Release();
    void Start(int, int, void *);
};
struct ActionArt
{
    char *name;
    int w, h, pad[2];
};
struct ActionBounds
{
    int l, t, rectBox, b;
    void Right(int v)
    {
        rectBox = v;
        return;
    }
    void Bottom(int v)
    {
        b = v;
        return;
    }
    ActionBounds()
    {
        l = t = rectBox = b = 0;
        return;
    }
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
    extern ActionWindows *actionWindows;
    extern ActionArt actionArt[];
    extern char actionArchive[];
}
struct ActionPanel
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
    virtual void Size(int, int, int);
    char pad[253];
    int x, y, w, h, state, gap[5], ids[4];
    VideoClip *clips[4];
    int coords[8][4];
    int selected, playing, extra[3], a, b, count;
    void Open();
};
void ActionPanel::Open()
{
    ActionLayer *a;
    ActionBounds b;
    int c, d;
    a = actionWindows->Acquire(0);
    a->SetInk(*a->Color(&d, 255, 0, 255));
    a->Blend();
    Field();
    Field();
    Move(x, y);
    Field();
    Field();
    Size(w, h, 1);
    for (c = 0; count > c; c++)
    {
        clips[c] = new VideoClip;
        if (clips[c])
        {
            Field();
            Field();
            clips[c]->Load(actionArchive, actionArt[ids[c]].name, a, coords[c][0], coords[c][1], 256, 1);
            b.l = 0;
            Field();
            b.t = 0;
            Field();
            b.Right(actionArt[ids[c]].w);
            b.Bottom(actionArt[ids[c]].h);
        }
    }
    v41();
    state = 0;
    playing = 0;
    this->a = 0;
    this->b = 0;
    selected = -1;
    actionWindows->Release();
    actionWindows->Start(55, 31, this);
}
#endif

#if RETAIL_ROUTINE == 0x47cb9b
inline void Field()
{
    return;
}
struct InkValue
{
    int value;
};
struct ActionLayer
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
    virtual InkValue Color(int, int, int);
    char pad[90];
    unsigned short low : 3, h0 : 1, mode : 4, high : 8;
    char gap[116];
    int e0;
    void SetInk(int x)
    {
        e0 = x;
        return;
    }
    void Blend()
    {
        int old = h0;
        h0 = 1;
        Mode(mode, -1);
        return;
    }
    void Mode(int, int);
};
struct ActionCursor
{
    void Enable(int);
    void Resume();
    void Get(int *, int *);
};
struct ActionTickHost
{
    char pad[212];
    ActionCursor *cursor;
    ActionLayer *Acquire(int);
    void Release();
};
struct ActionHint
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
    virtual ~ActionHint();
    char pad[140];
    ActionHint(void *, int, int, int, int, char *);
};
struct ActionText
{
    char *Get(int);
};
struct ActionVideo
{
    int Advance(int);
};
struct ActionTitle
{
    int id, pad[4];
    int Id()
    {
        Field();
        Field();
        Field();
        return id;
    }
};
extern "C"
{
    extern ActionTickHost *actionWindows;
    extern ActionTitle actionTitles[];
    extern ActionText *actionText;
}
struct ActionTick
{
    char pad[0x129];
    int ids[4];
    ActionVideo *clips[4];
    int coords[8][4];
    int selected, playing, extra[3], time;
    ActionHint *hint;
    int Pick(int, int);
    void Reset();
    void Tick(int);
};
void ActionTick::Tick(int msg)
{
    int a, b, c, d;
    ActionLayer *e;
    c = 0;
    if (selected)
    {
        c = 1;
        actionWindows->cursor->Enable(1);
    }
    time++;
    actionWindows->cursor->Get(&b, &d);
    a = Pick(b, d);
    if (selected != a)
    {
        if (hint)
        {
            delete hint;
            hint = 0;
        }
        Reset();
    }
    if (a >= 0 && !playing)
    {
        if (!c)
        {
            actionWindows->cursor->Enable(1);
            c = 1;
        }
        e = actionWindows->Acquire(0);
        e->SetInk(e->Color(255, 0, 255).value);
        e->Blend();
        e->Mode(0, -1);
        if (!clips[a]->Advance(0))
        {
            playing = 1;
            hint = new ActionHint(this, coords[a][0], coords[a][1], coords[a][2], coords[a][3],
                                  actionText->Get(actionTitles[ids[a]].Id()));
        }
        actionWindows->Release();
        selected = a;
    }
    if (c)
        actionWindows->cursor->Resume();
}
#endif

#if RETAIL_ROUTINE == 0x40b8e1
inline void Field()
{
    return;
}
struct TurnCursor
{
    void Hide(int);
    void Show();
};
struct TurnHost
{
    char pad[212];
    TurnCursor *cursor;
    void Acquire(int);
    void Release();
};
struct TurnEntry
{
    int id, unused, offset;
    char state;
};
extern "C"
{
    extern TurnHost *turnHost;
    extern char codeSolved;
    void turnWait(int, int);
}
struct TurnGrid
{
    char pad[0x120b], data[300];
    char *pc;
    int gap, done;
    char spare[20], buttons[28], states[12];
    TurnEntry moves[8];
    int selected, active, more[2], pending;
    void State(int, int);
    void Clear();
    void Draw(int, int, int);
    void Press(int, int);
    void Move(int);
    void Load(int, int);
    void Cue(int, int, int);
    void End(int);
    void Check(int);
    void Turn(int);
};
void TurnGrid::Turn(int n)
{
    int a;
    states[n] = 2;
    State(n, 1);
    if (selected != n)
    {
        Clear();
        Draw(0, 0, n);
    }
    else if (selected >= 0)
    {
        buttons[selected] = 1;
        Press(selected, 1);
    }
    turnHost->Acquire(0);
    Draw(1, 0, n);
    Move(moves[n].id);
    states[n] = 1;
    State(n, 1);
    turnHost->Release();
    selected = -1;
    active = 0;
    pending = 0;
    moves[n].state = 2;
    pc = data + moves[n].offset;
    a = *pc;
    pc++;
    Load(a, 0);
    if (a == 2)
    {
        codeSolved = 1;
        Field();
        done = 1;
        turnHost->cursor->Hide(1);
        Cue(96, 12, 1);
        turnHost->cursor->Show();
        End(0);
        return;
    }
    turnWait(1000, 1);
    moves[0].id = *pc;
    pc++;
    moves[0].offset = 0;
    Draw(0, 1, 0);
    Draw(1, 1, 0);
    selected = -1;
    active = 0;
    pending = 0;
    a = *pc;
    pc++;
    Load(a, 1);
    if (a == 2)
    {
        codeSolved = 0;
        Field();
        done = 1;
        turnHost->Acquire(0);
        turnWait(5000, 2);
        turnHost->Release();
        End(0);
    }
    else
        Check(1);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e8523
inline void Field()
{
    return;
}
struct HuffCode
{
    char data[1761];
};
struct JpegChannel
{
    char id, x, y, tables;
    int last;
};
extern "C"
{
    extern int scanOrder[];
    void *memset(void *, int, unsigned);
}
struct BlockReader
{
    int pad;
    char *cursor;
    char gap[25], components;
    int maxX, maxY, blocks, columns, extra[2];
    short *samples;
    int map[10];
    JpegChannel channels[4];
    HuffCode dc[2], ac[2];
    char more[0x1e0e - 0x1c0a];
    int bits, interval, marker, restart, left;
    unsigned Symbol(HuffCode *);
    unsigned Bits(int);
    void Decode();
};
void BlockReader::Decode()
{
    unsigned a;
    HuffCode *b;
    int c;
    unsigned d;
    int e;
    JpegChannel *f;
    int g;
    unsigned h;
    HuffCode *i;
    short *j;
    unsigned k, l;
    c = 0;
    memset(samples, 0, blocks * 128u);
    if (!left)
    {
        if (!restart)
        {
            *(short *)&c = *(short *)cursor;
            cursor += 2;
            if ((marker << 8) + 255 == c)
            {
                marker++;
                marker &= 247;
                restart = 1;
            }
        }
        left = interval;
    }
    if (restart)
    {
        for (e = 0; components > e; e++)
            channels[e].last = 0;
        bits = 0;
        restart = 0;
    }
    for (e = 0; blocks > e; e++)
    {
        g = map[e];
        f = channels + g;
        i = dc + ((f->tables >> 4) & 15);
        b = ac + (f->tables & 15);
        j = (samples - 0 - 0 - 0 - 0 - 0 - 0) + e * 64;
        d = Symbol(i);
        if (d)
        {
            a = Bits(d);
            k = a;
            if ((1u << (d - 1)) > k)
                k += (~0u << d) + 1;
            d = k;
            Field();
        }
        d += f->last;
        f->last = d;
        *j = (short)d;
        for (h = 1; h < 64; h++)
        {
            d = Symbol(b);
            a = d >> 4;
            if (d &= 15)
            {
                h += a;
                a = Bits(d);
                l = a;
                if ((1u << (d - 1)) > l)
                    l += (~0u << d) + 1;
                d = l;
                Field();
                j[scanOrder[h]] = (short)d;
            }
            else
            {
                if (a != 15)
                    break;
                h += 15;
            }
        }
    }
    left--;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ed4f3
inline void Field()
{
    return;
}
struct ListenerVector
{
    float x, y, z;
};
struct ListenerPose
{
    short x, z, y, unused, yaw, pitch, offset;
    int floor, ceiling, extra;
    short id;
};
struct ListenerNode
{
    void Set(short);
    int Find(float);
};
struct ListenerScene
{
    int pad[39];
    ListenerNode *space;
    int index, other;
    ListenerNode *node;
};
struct ListenerAudio
{
    void Set(ListenerVector *, ListenerVector *, ListenerVector *);
    void Bind(ListenerScene *);
};
struct ListenerCamera
{
    void Move(float, float, float);
    void Yaw(float);
    void Pitch(float);
};
extern "C"
{
    extern ListenerAudio *listenerAudio;
    extern float listenerScale, listenerHeight;
    extern double listenerRadians;
}
struct ListenerController
{
    char pad[276];
    ListenerCamera *camera;
    ListenerScene *scene;
    char gap[0x920 - 0x11c];
    float x, y, z, yaw, pitch, ceiling, floor, offset;
    int Position(ListenerPose *);
};
int ListenerController::Position(ListenerPose *p)
{
    ListenerVector a, b, c;
    Field();
    c.x = 0;
    c.y = 0;
    c.z = 1;
    Field();
    a.x = 0;
    a.y = 1;
    a.z = 0;
    Field();
    if (!p)
        return 0x80070057;
    if (p->x != -1)
        x = p->x / listenerScale;
    if (p->y != -1)
        y = p->y / listenerScale;
    if (p->z != -1)
        z = p->z / listenerScale;
    if (p->offset != -1)
        offset = p->offset / listenerScale;
    if (p->yaw != -1)
        yaw = p->yaw;
    if (p->pitch != -1)
        pitch = p->pitch;
    if (p->floor != -1)
        floor = p->floor / listenerHeight;
    if (p->ceiling != -1)
        ceiling = p->ceiling / listenerHeight;
    if (scene)
    {
        if (scene->node)
            scene->node->Set(p->id);
        if (scene->space)
            scene->index = scene->space->Find(floor);
    }
    camera->Move(x, y, z);
    b.x = x;
    b.y = y;
    b.z = z;
    listenerAudio->Set(&b, &c, &a);
    listenerAudio->Bind(scene);
    camera->Yaw(yaw * listenerRadians);
    camera->Pitch(pitch * listenerRadians);
    return 0;
}
#endif
