#pragma pack(1)
#if RETAIL_ROUTINE == 0x477b4a
inline void Field()
{
    return;
}
struct NavPair
{
    int x, y;
    NavPair();
};
struct NavBounds
{
    int x, y;
    NavBounds()
    {
        x = y = 0;
        return;
    }
};
struct NavRect
{
    int l, t, r, b;
    NavRect()
    {
        l = t = r = b = 0;
        return;
    }
};
struct NavBase
{
    virtual void Run();
    char pad[228];
    NavBase(void *, int, char *, int, int, int);
    ~NavBase();
};
struct NavSkin
{
    char pad[80];
    NavSkin(char *);
};
struct NavPart
{
    char pad[165];
    NavPart(void *, int, int, int, int, int, NavPair *);
};
struct NavEntry
{
    char id;
    short x, y;
    int image;
    char count, points[8];
};
struct NavDisplay
{
    int pad[2], width;
};
struct NavWindows
{
    int pad[7];
    NavDisplay *screen;
};
extern "C"
{
    extern NavWindows *navWindows;
    extern NavEntry navWide[], navNarrow[];
    extern char navName[], navWideSkin[], navNarrowSkin[];
}
struct NavDialog : NavBase
{
    virtual void Run();
    NavPart *buttons[13];
    NavSkin *skin;
    int state;
    NavRect rect;
    NavBounds a, b, c;
    NavDialog(void *);
};
NavDialog::NavDialog(void *p) : NavBase(p, 0, navName, -1, -1, 0)
{
    NavEntry *d;
    NavPair e[4];
    int f, g;
    Field();
    Field();
    if (navWindows->screen->width == 800)
    {
        d = navWide;
        skin = new NavSkin(navWideSkin);
    }
    else
    {
        d = navNarrow;
        skin = new NavSkin(navNarrowSkin);
    }
    for (f = 0; f < 13; f++)
    {
        for (g = 0; g < 4; g++)
        {
            e[g].x = d->points[g * 2];
            e[g].y = d->points[g * 2 + 1];
        }
        buttons[f] = new NavPart(this, d->id, d->x, d->y, d->image, d->count, e);
        d++;
    }
    state = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x461783
struct DrawHelpItem
{
    int pad[2], index, action, state, win, dc, l, t, r, b;
};
extern "C"
{
    extern int helpBitmapA, helpBitmapB, helpLogo, helpIconA, helpIconB;
    __declspec(dllimport) int __stdcall BitBlt(int, int, int, int, int, int, int, int, int);
    __declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
    __declspec(dllimport) int __stdcall GetSysColor(int);
    __declspec(dllimport) int __stdcall CreateSolidBrush(int);
    __declspec(dllimport) int __stdcall SelectObject(int, int);
    __declspec(dllimport) int __stdcall PatBlt(int, int, int, int, int, int);
    __declspec(dllimport) int __stdcall DeleteObject(int);
    __declspec(dllimport) int __stdcall SetBkMode(int, int);
    __declspec(dllimport) int __stdcall SetTextColor(int, int);
    __declspec(dllimport) int __stdcall lstrlenA(int);
    __declspec(dllimport) int __stdcall TextOutA(int, int, int, int, int);
    void DrawHelp(unsigned id, DrawHelpItem *p)
    {
        int a, b, c, d, e;
        char f[256];
        int g;
        a = 12;
        b = 12;
        switch (id)
        {
        case 2756:
            BitBlt(p->dc, p->l, p->t, a, a, helpBitmapA, 12, 0, 0xcc0020);
            break;
        case 2755:
            BitBlt(p->dc, p->l, p->t, a, a, helpBitmapB, 12, 0, 0xcc0020);
            break;
        case 2751:
            BitBlt(p->dc, p->l, p->t, 320, 102, helpLogo, 0, 0, 0xcc0020);
            break;
        case 2750:
            if (p->index == -1)
                return;
            SendMessageA(p->win, 393, p->index, (int)f);
            switch (f[0])
            {
            case 111:
                g = helpIconA;
                break;
            case 98:
                g = helpIconB;
                break;
            }
            if (p->state & 1)
                c = GetSysColor(13);
            else
                c = GetSysColor(5);
            d = CreateSolidBrush(c);
            e = SelectObject(p->dc, d);
            p->l += a + 4;
            PatBlt(p->dc, p->l, p->t, p->r - p->l, p->b - p->t, 0xf00021);
            SelectObject(p->dc, e);
            DeleteObject(d);
            SetBkMode(p->dc, 1);
            BitBlt(p->dc, p->l - a - 2, ((p->b - p->t) >> 1) + p->t - (a >> 1), a, a, g, 0, 0, 0xcc0020);
            if (p->state & 1)
                SetTextColor(p->dc, GetSysColor(14));
            else
                SetTextColor(p->dc, GetSysColor(8));
            TextOutA(p->dc, p->l + 2, p->t + 1, (int)(f + 1), lstrlenA((int)f) - 1);
            break;
        }
        return;
    }
}
#endif

#if RETAIL_ROUTINE == 0x44fe00
inline void Field()
{
    return;
}
struct CueAudio
{
    int Status(int);
    void Stop(int);
    int Create(int);
    void SetVolume(int, float);
    void Play(int);
};
struct CueApp
{
    int pad[49];
    CueAudio *queue;
};
struct CueSettings
{
    char pad[33];
    int muted, gap[2], volume;
    char tail[0x105 - 0x31];
    int paused;
};
extern "C"
{
    extern CueAudio *cueAudio;
    extern CueApp *cueApp;
    extern CueSettings *cueSettings;
    extern short cueNumber;
    extern double cueScale;
    int cuePath(int, int, char *);
    int cueOpen(int, int);
    void cueRetry();
}
inline int CueMuted()
{
    return cueSettings->muted;
}
struct CueQueue
{
    int pad[49];
    CueQueue *queue;
    void Request(char *, int);
    void Ask(char *p, int n)
    {
        queue->Request(p, n);
        return;
    }
    void Track(int);
    void Reset();
};
struct WaitHost
{
    int pad[47];
    WaitHost *panel;
    int extra[5];
    WaitHost *cursor;
    void Start(int);
    void Clear();
    void Set(int);
    void Flush(int);
};
extern "C"
{
    extern char waitMode;
    extern WaitHost *waitWM;
    void waitBegin();
    int waitPoll(int);
}
struct CueScript
{
    char pad[20];
    char *pc;
    char more[0x66a - 24];
    short bank[200], sample[200];
    char extra[0x98d - 0x98a];
    int playing;
    int Volume();
    void WaitSound();
};
void CueScript::WaitSound()
{
    int a, b, c, d, e, f, g;
    char h[128];
    char *i;
    CueQueue *j, *k;
    b = 0;
    ((WaitHost *)cueApp)->Start(1);
    ((WaitHost *)cueApp)->panel->Clear();
    waitWM->cursor->Set(6);
    Field();
    cueAudio->Stop(playing);
    i = pc++;
    Field();
    a = *i;
    cueNumber = (short)a;
    c = 0;
    do
    {
        Field();
        Field();
        if (cuePath(bank[a], sample[a], h))
        {
            Field();
            ((CueQueue *)cueApp)->Ask(h, (waitMode == 0) ? 1 : 0);
        }
        Field();
        Field();
        f = cueOpen(bank[a], sample[a]);
        if (!f)
            cueRetry();
        c++;
    } while (!f && c <= 3);
    if (f)
    {
        g = cueAudio->Create(f);
        Field();
        if (cueSettings->paused || CueMuted())
            d = 0;
        else
        {
            d = cueSettings->volume;
            Field();
        }
        cueAudio->SetVolume(g, ((Volume() - 0) * d) / cueScale);
        cueAudio->Play(g);
        k = (CueQueue *)cueApp;
        k->queue->Track(g);
        Field();
        playing = g;
        Field();
        waitBegin();
        do
        {
            e = cueAudio->Status(g);
            if (!e || e == 3)
                b = 1;
            if (waitPoll(5) == -1)
            {
                b = 1;
                cueAudio->Stop(g);
            }
        } while (!b);
        waitWM->Flush(5);
    }
    j = (CueQueue *)cueApp;
    j->queue->Reset();
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x431bcd
inline void Field()
{
    return;
}
struct KeyRect
{
    int l, t, r, b;
};
struct KeyPiece
{
    int pad[2];
    KeyRect rect;
    char extra[10], step;
};
struct KeyCursor
{
    void Get(int *, int *);
    void Show();
    void Reset();
    void Hide(int);
};
struct KeyWM
{
    int pad[2];
    void *focus;
    char gap[200];
    KeyCursor *cursor;
    void Pause(int, int);
    void Resume(int, int);
    void Help(void *, int);
};
extern "C"
{
    extern KeyWM *keyWM, *keyHelp;
    void itemOptions();
}
struct KeyPuzzle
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
    virtual void Release(int, int);
    char pad[308];
    int help;
    char gap[0x544 - 0x13c];
    KeyPiece *piece;
    void Rotate(int);
    void End(int);
    void Key(int);
};
void KeyPuzzle::Key(int key)
{
    void *a;
    KeyRect b;
    int c, d;
    KeyWM *e, *f;
    b.l = b.t = b.r = b.b = 0;
    Field();
    Field();
    if (0)
        return;
    if (piece)
        b = piece->rect;
    switch (key)
    {
    case 39:
        if (piece && piece->step)
        {
            Rotate(piece->step);
            Field();
            Field();
        }
        break;
    case 37:
        if (piece && piece->step)
        {
            Rotate(0 - piece->step);
            Field();
            Field();
        }
        break;
    case 112:
        if (help)
        {
            if (piece)
            {
                keyWM->cursor->Get(&c, &d);
                keyWM->cursor->Show();
                keyWM->cursor->Reset();
            }
            Field();
            a = keyWM->focus;
            keyWM->Pause(0, -1);
            keyHelp->Help(this, help);
            keyWM->Resume(0, -1);
            e = keyWM;
            e->focus = a;
            Field();
            if (piece)
            {
                keyWM->cursor->Hide(1);
                Release(c, d);
            }
        }
        break;
    case 115:
        if (piece)
        {
            keyWM->cursor->Get(&c, &d);
            keyWM->cursor->Show();
            keyWM->cursor->Reset();
        }
        Field();
        a = keyWM->focus;
        keyWM->Pause(0, -1);
        itemOptions();
        keyWM->Resume(0, -1);
        f = keyWM;
        f->focus = a;
        Field();
        if (piece)
        {
            keyWM->cursor->Hide(1);
            Release(c, d);
        }
        break;
    case 27:
        End(0);
        break;
    default:
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x461aa6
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
    extern int discBrush, discMode, discExtra;
    __declspec(dllimport) int __stdcall SetBkMode(unsigned, int);
    __declspec(dllimport) int __stdcall DefWindowProcA(int, unsigned, unsigned, int);
    int __stdcall DiscOptions(int win, unsigned msg, unsigned w, int l)
    {
        char a[1024], b[1024];
        switch (msg)
        {
        case 309:
        case 310:
        case 312:
            SetBkMode(w, 1);
            return discBrush;
        case 272:
            helpCenter(win, GetDesktopWindow());
            GetDlgItemTextA(win, 0xacb, b, 1024);
            wsprintfA(a, b, helpTitle, helpTitle, helpTitle);
            SetDlgItemTextA(win, 0xacb, a);
            SendMessageA(GetDlgItem(win, 0xac2), 241, 1, 0);
            break;
        case 273:
            switch ((int)(w & 65535))
            {
            case 0xac9:
                EndDialog(win, 0xac9);
                break;
            case 2:
                EndDialog(win, 0xaca);
                break;
            case 0xac2:
            case 0xac7:
            case 0xac8:
            case 0xacc:
                discExtra = 0;
                if (SendMessageA(GetDlgItem(win, 0xac2), 242, 0, 0))
                    discMode = 0;
                if (SendMessageA(GetDlgItem(win, 0xacc), 240, 0, 0))
                {
                    discMode = 0;
                    discExtra = 1;
                }
                if (SendMessageA(GetDlgItem(win, 0xac7), 240, 0, 0))
                    discMode = 1;
                if (SendMessageA(GetDlgItem(win, 0xac8), 240, 0, 0))
                    discMode = 2;
                break;
            default:
                return DefWindowProcA(win, msg, w, l);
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
        }
        return 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x409ca9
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
struct LabelFont
{
    char *metrics;
    unsigned Width(char *);
};
struct LabelScreen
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
    char pad[72];
    int x, y, unused, mode, extra[3];
    LabelFont *font;
    void Fill(Rect);
    void Draw(char *, int);
    void Blit(int, int, LabelScreen *, Rect);
};
struct LabelWM
{
    LabelScreen *Acquire(int);
    void Release();
};
extern "C"
{
    extern LabelWM *labelWM;
    int boxMagnitude(int);
}
struct LabelPoint
{
    int x, y;
};
struct TurnLabels
{
    char pad[20];
    int x, y;
    char gap[0x101 - 28];
    LabelScreen *layer;
    char tail[0x133b - 0x105];
    LabelFont *font;
    char extra[0x152f - 0x133f];
    char *first, *second;
    void Draw(int, int);
};
void TurnLabels::Draw(int state, int side)
{
    char *a;
    Rect b;
    LabelScreen *c;
    int d, e;
    LabelPoint f;
    int g;
    LabelPoint h;
    int i, j;
    LabelFont *k;
    LabelScreen *l;
    struct
    {
        int x, y;
        LabelScreen *layer;
        int old;
    } m;
    LabelPoint n;
    struct
    {
        LabelScreen *screen;
        int px, py;
    } o;
    Field();
    Field();
    Field();
    Field();
    m.y = y;
    m.x = x;
    f.x = m.x;
    f.y = m.y;
    Field();
    b.Set(30, 410, 359, 459);
    switch (state)
    {
    case 0:
        a = 0;
        break;
    case 1:
        a = first;
        break;
    case 2:
        a = second;
        break;
    }
    m.layer = layer;
    m.old = m.layer->mode;
    m.layer->mode = 1;
    Field();
    layer->Color(&g, 24, 24, 24);
    layer->Fill(b);
    if (a)
    {
        Field();
        Field();
        d = ((boxMagnitude(b.r - b.l) + 1 - font->Width(a)) >> 1) + b.l;
        Field();
        Field();
        Field();
        e = ((unsigned)(boxMagnitude(b.b - b.t) + 1 - font->metrics[9]) >> 1) + b.t;
        k = font;
        l = layer;
        l->font = k;
        Field();
        o.screen = layer;
        o.py = o.screen->y;
        o.px = o.screen->x;
        n.x = o.px;
        n.y = o.py;
        Field();
        o.screen->x = d;
        o.screen->y = e;
        h = n;
        Field();
        if (!side)
            layer->Color(&i, 255, 255, 0);
        else
            layer->Color(&j, 0, 104, 255);
        layer->Draw(a, 0);
    }
    c = labelWM->Acquire(0);
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    c->Blit(x + b.l, y + b.t, layer, b);
    labelWM->Release();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x503e2a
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
    int gap, a, b, c, d, e, f, g, h, i, j, k;
    float l;
    char *data;
    char *extra;
    char *first, *second;
    int more;
    char *third;
    VisibleItem *items;
    int state;
    void Init();
    ViewVolume();
};
ViewVolume::ViewVolume()
{
    state = 0;
    aspect = 0.75;
    scale = 1;
    type = 1.0471999645233154f;
    width = 640;
    focal = -640;
    cx = 320;
    cy = 240;
    Init();
    a = 0;
    b = 0;
    c = 0;
    h = 0;
    d = 0;
    e = 0;
    i = 0;
    l = 300;
    h = 0;
    data = new char[0xa0280];
    extra = new char[6400];
    first = new char[0x6590];
    second = new char[0x6590];
    third = new char[0x6590];
    items = new VisibleItem[16000];
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4c4ccd
inline void Field()
{
    return;
}
struct PressRect
{
    int l, t, r, b;
};
struct PressLayer
{
    void Blit(int, int, PressLayer *, PressRect);
};
struct PressWM
{
    PressLayer *Acquire(void *);
    void Release();
};
struct PressOps;
struct PressOwner
{
    PressOps *ops;
};
struct PressOps
{
    void *pad[6];
    void (PressOwner::*Notify)(void *, int);
};
extern "C"
{
    extern PressWM *pressWM;
    void *memchr(const void *, int, unsigned);
    __declspec(dllimport) unsigned long __stdcall GetTickCount();
}
struct PressFrames
{
    char pad[20];
    int x, y;
    char more[16];
    int flags;
    PressOwner *owner;
    char gap[88];
    PressLayer *layer;
    char extra[16], down, space[36], repeat, unused;
    int count, delay;
    char tail[12];
    signed char order[20];
    PressRect area;
    void Set(int);
    void Animate(char *);
};
void PressFrames::Animate(char *mode)
{
    unsigned a;
    signed char *b;
    PressLayer *c;
    unsigned d;
    int e;
    PressOwner *f;
    PressOps *g;
    PressOwner *h;
    PressOps *i;
    if (flags & 2)
        return;
    if ((*mode & 1) || ((*mode & 4) && down) || ((*mode & 2) && !down) || order[0] == -1)
    {
        if (*mode & 4)
            e = 0;
        else if (*mode & 2)
            e = count - 1;
        else if (down)
            e = 0;
        else
            e = count - 1;
        Set(e);
        c = pressWM->Acquire(this);
        Field();
        Field();
        Field();
        Field();
        c->Blit(x, y, layer, area);
        pressWM->Release();
    }
    else
    {
        if (*mode & 4)
            b = order;
        else
        {
            b = (signed char *)memchr(order, 0, 20);
            b++;
        }
        for (; *b != -1; b++)
        {
            Set(*b);
            c = pressWM->Acquire(this);
            Field();
            Field();
            Field();
            Field();
            c->Blit(x, y, layer, area);
            pressWM->Release();
            if (!*b)
            {
                if (flags & 4096)
                {
                    f = owner;
                    Field();
                    g = f->ops;
                    (f->*g->Notify)(this, 101);
                }
                if (!repeat)
                    break;
                *mode = 2;
            }
            if (b[1] != -1)
            {
                a = GetTickCount();
                d = delay + a;
                while (GetTickCount() <= d)
                    ;
            }
        }
        if (*mode & 2)
        {
            h = owner;
            Field();
            i = h->ops;
            (h->*i->Notify)(this, 100);
        }
    }
    return;
}
#endif
