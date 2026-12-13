#pragma pack(1)
#if RETAIL_ROUTINE == 0x43ed6d
struct RGB
{
    char r, g, b;
};
struct TextFace
{
    char pad[19];
    short height;
    int Width(char *);
};
struct Names
{
    char *Get(int, char *, int);
};
extern "C" Names *labelNames;
struct Shade
{
    unsigned value;
};
struct Window;
class Canvas
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    virtual void Set(Shade *, RGB);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    int unused2;
    TextFace *face;
    char tail[0x6c];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void CenterText(int, int, char *);
};
inline void Field()
{
    return;
}
struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
extern "C" int boxMagnitude(int);
struct CaptionButton
{
    int pad[5], l, t, r, b;
    char gap[104];
    Canvas *image;
    void Caption(char *, RGB *, int, int);
};
struct CaptionHost
{
    char pad[20];
    int x, y;
    char more[229];
    Canvas *back;
    char gap[145];
    TextFace *font;
    int unused;
    RGB color;
    int p, q;
    CaptionButton *Get(int);
    void Draw();
};
void CaptionHost::Draw()
{
    int a;
    CaptionButton *b;
    int c;
    char d[30];
    Shade e, f;
    int g;
    Canvas *h;
    TextFace *i;
    Canvas *j;
    TextFace *k;
    Canvas *l;
    int m;
    Canvas *n;
    labelNames->Get(29, d, 30);
    b = Get(1);
    if (b->image)
    {
        g = b->image->Color(&e, 252, 0, 252)->value;
        h = b->image;
        h->ink = g;
        Field();
        n = b->image;
        m = n->blend;
        n->blend = 1;
        n->Mode(n->pen, -1);
        Field();
        i = font;
        j = b->image;
        j->face = i;
        Field();
        b->Caption(d, &color, p, q);
    }
    else
    {
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        a = b->l - x + (boxMagnitude(b->r - b->l) + 1 - font->Width(d)) / 2;
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c = b->t - y + (boxMagnitude(b->b - b->t) + 1 - font->height) / 2;
        k = font;
        l = back;
        l->face = k;
        Field();
        back->Set(&f, color);
        back->CenterText(a, c, d);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47d869
inline void Field()
{
    return;
}
struct RoomSound
{
    void Reset();
};
struct RoomMotion
{
    void Stop();
};
struct RoomArea
{
    char pad[295], hidden;
    void Set(int, int, int, int);
};
struct RoomGame
{
    int gap[49];
    RoomArea *area;
    void Init();
};
struct RoomClock
{
    char enabled, gap[36], paused;
    void Mode(int, int);
    void Start(int);
    void Rate(int);
};
struct RoomHost
{
    int gap[7];
    int *screen;
};
struct RoomQueue
{
    void Reset(int);
};
extern "C"
{
    extern RoomHost *roomHost;
    extern RoomGame *roomGame;
    extern RoomSound *roomSound;
    extern RoomClock *roomClock;
    extern RoomMotion *roomMotion;
    extern RoomQueue *roomQueue;
    extern short roomIds[];
    extern char roomFlag, roomTmp, roomA, roomB, roomC, roomD, roomFile[], roomPath[];
    char *strcpy(char *, const char *);
}
struct RoomLoader
{
    char *data;
    int current, ready;
    int Load(char *, char *);
    void Open(int, int, char *);
    void Setup(int);
    int Enter(int, int, int);
};
int RoomLoader::Enter(int id, int mode, int unused)
{
    int *a;
    char b[16], *c;
    int d;
    RoomArea *e;
    RoomClock *f, *g;
    roomQueue->Reset(0);
    roomIds[0] = -1;
    roomIds[2] = -1;
    roomIds[4] = -1;
    roomIds[6] = -1;
    Field();
    Field();
    if (roomHost->screen[2] == 800)
        roomGame->area->Set(140, 5, 520, 105);
    else
        roomGame->area->Set(60, 5, 520, 105);
    e = roomGame->area;
    e->hidden = 0;
    Field();
    roomFlag = 0;
    Field();
    strcpy(b, roomFile);
    b[1] = id / 10 + 48;
    b[2] = id % 10 + 48;
    d = Load(roomPath, b);
    if (!d)
        return 0;
    a = (int *)(data + 4);
    c = (*a * 1) + data;
    roomSound->Reset();
    if (current != id && id > 0)
        roomMotion->Stop();
    Open(id, mode, c);
    if (id > 0)
        Setup(mode);
    roomClock->Mode(0, 1);
    f = roomClock;
    f->enabled = 1;
    Field();
    ready = 1;
    roomTmp = 0;
    Field();
    roomA = 1;
    Field();
    roomB = 1;
    Field();
    g = roomClock;
    g->paused = 0;
    Field();
    roomC = !mode + 0;
    Field();
    roomD = 0;
    Field();
    roomGame->Init();
    roomClock->Start(0);
    if (mode)
        roomClock->Rate(100);
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x460486
struct AlertKey
{
    char text[15];
};
struct IgnoreKey
{
    char text[16];
};
extern "C"
{
    extern AlertKey alertKey;
    extern IgnoreKey ignoreKey;
    extern char sentryFile[], iniName[], sentrySection[], checkerKey[], sentryAgent[], screenKey[], screenTime[],
        sentryName[], alertList[], ignoreList[], alertBlank[], ignoreBlank[];
    extern int checkerLevel, agentLevel, screenLevel, screenDelay, sentryInstance;
    __declspec(dllimport) int __stdcall GetModuleFileNameA(int, char *, int);
    __declspec(dllimport) int __stdcall lstrlenA(char *);
    __declspec(dllimport) char *__stdcall lstrcatA(char *, char *);
    __declspec(dllimport) int __stdcall GetPrivateProfileIntA(char *, char *, int, char *);
    __declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
    __declspec(dllimport) int wsprintfA(char *, char *, ...);
    __declspec(dllimport) int __stdcall GetPrivateProfileStringA(char *, char *, char *, char *, int, char *);
}
extern "C" void SentryOptions()
{
    char *a;
    IgnoreKey b;
    char c[256];
    AlertKey d;
    int e;
    d = alertKey;
    b = ignoreKey;
    GetModuleFileNameA(0, sentryFile, 256);
    e = lstrlenA(sentryFile);
    while (e && sentryFile[e] != 92)
        e--;
    sentryFile[e + 1] = 0;
    lstrcatA(sentryFile, iniName);
    e = 1;
    checkerLevel = GetPrivateProfileIntA(sentrySection, checkerKey, 0, sentryFile);
    agentLevel = GetPrivateProfileIntA(sentrySection, sentryAgent, 0, sentryFile);
    screenLevel = GetPrivateProfileIntA(sentrySection, screenKey, 0, sentryFile);
    screenDelay = GetPrivateProfileIntA(sentrySection, screenTime, 20, sentryFile);
    LoadStringA(sentryInstance, 15105, sentryName, 64);
    if (GetAsyncKeyState(16) & 32768)
    {
        checkerLevel = 0;
        agentLevel = 0;
        screenLevel = 0;
    }
    a = alertList;
    while (1)
    {
        wsprintfA(c, d.text, e);
        GetPrivateProfileStringA(sentrySection, c, alertBlank, a, 64, sentryFile);
        if (!*a)
            break;
        a += lstrlenA(a) + 1;
        e++;
    }
    e = 1;
    a = ignoreList;
    while (1)
    {
        wsprintfA(c, b.text, e);
        GetPrivateProfileStringA(sentrySection, c, ignoreBlank, a, 64, sentryFile);
        if (!*a)
            break;
        a += lstrlenA(a) + 1;
        e++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x437459
inline void Field()
{
    return;
}
struct Digit
{
    int pad[9], id, more[25], image;
    void Update(char);
};
extern "C"
{
    extern char codeSolved, resetDigits[];
    int strncmp(char *, char *, unsigned);
    int memcmp(void *, void *, unsigned);
    void *memset(void *, int, unsigned);
}
struct DigitLock
{
    char pad[0x111], answer[40];
    int image;
    char more[0x4db - 0x13d], digits[9];
    int pos;
    void End(int);
    void Paint(int, int);
    void Advance();
    Digit *Get(int);
    void Message(Digit *, int);
};
void DigitLock::Message(Digit *p, int msg)
{
    char *a;
    Digit *b;
    int c, d;
    char e;
    Field();
    if (0)
        return;
    d = p->id;
    Field();
    switch (d)
    {
    case 1:
    case 2:
        if (msg == 100)
            End(0);
        break;
    case 2042:
        pos = 0;
        if (strncmp(digits, resetDigits, 3))
        {
            memset(digits, 48, 9);
            for (c = 0; c < 3; c++)
            {
                b = Get(c + 2200);
                b->image = image;
                e = 1;
                b->Update(e);
            }
            Paint(0, 0);
        }
        break;
    default:
        if (msg == 100)
        {
            a = digits + (pos + d - 2200);
            *a = *a + 1;
            if (*a > 57)
                *a = 48;
            Field();
            Field();
            if (!memcmp(answer + pos, digits + pos, 3))
            {
                if (pos == 6)
                {
                    codeSolved = 1;
                    Field();
                    End(0);
                    Field();
                    Field();
                }
                else
                {
                    pos += 3;
                    if (pos <= 6)
                    {
                        Advance();
                        memset(digits + pos, 48, 3);
                        for (c = 0; c < 3; c++)
                        {
                            b = Get(c + 2200);
                            b->image = image;
                            e = 1;
                            b->Update(e);
                        }
                        Paint(0, 0);
                    }
                    Field();
                    Field();
                }
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x470146
inline void Field()
{
    return;
}
struct WallPiece
{
    int pad[2], x, y;
    char gap[17], dir;
};
struct WallCell
{
    char type;
    unsigned short flags;
};
extern "C"
{
    extern unsigned short wallMasks[];
    extern char wallSteps[];
}
struct WallGrid
{
    char pad[0x120b];
    WallCell cells[256];
    int l, t, r, b;
    int Hit(int x, int y)
    {
        return l <= x && r >= x && t <= y && b >= y ? 1 : 0;
    }
    void Update(WallPiece *, int);
};
void WallGrid::Update(WallPiece *p, int n)
{
    unsigned short a;
    char *b;
    int c, d, e, f, g;
    d = p->x;
    Field();
    e = p->y;
    Field();
    if (!Hit(d, e))
        return;
    Field();
    d = (d - l) / 21;
    Field();
    e = (e - t) / 21;
    if (n > 3)
        n = 3;
    a = wallMasks[(p->dir >> 1) + n * 4];
    b = wallSteps;
    for (; a; a >>= 1)
    {
        if (!(a & 1))
        {
            b += 3;
            continue;
        }
        c = *b++ + d;
        f = *b++ + e;
        g = *b++;
        if (g == 0)
        {
            if (c < 15 && f <= 15)
                cells[f * 16 + c].flags |= 0x800;
            c++;
            if (c <= 15 && f <= 15)
                cells[f * 16 + c].flags |= 0x400;
        }
        else
        {
            if (c <= 15 && f < 15)
                cells[f * 16 + c].flags |= 0x200;
            f++;
            if (c <= 15 && f <= 15)
                cells[f * 16 + c].flags |= 0x100;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41355a
extern "C" int abs(int);
struct WalkAngle
{
    void Choose(int, int, int *, int *);
};
void WalkAngle::Choose(int x, int y, int *d, int *s)
{
    *s = 1;
    if (x == 0)
    {
        if (y > 0)
            *d = 4;
        else
            *d = 0;
    }
    else if (y == 0)
    {
        if (x > 0)
            *d = 2;
        else
            *d = 6;
    }
    else if (x > 0)
    {
        if (y < 0)
        {
            if (abs(y) / 2 >= x)
                *d = 0;
            else if (x / 2 >= abs(y))
            {
                *d = 2;
                *s = -1;
            }
            else
            {
                *d = 1;
                if (abs(y) > x)
                    *s = -1;
            }
        }
        else
        {
            if (y / 2 >= x)
            {
                *d = 4;
                *s = -1;
            }
            else if (x / 2 >= y)
                *d = 2;
            else
            {
                *d = 3;
                if (y / 1 < x)
                    *s = -1;
            }
        }
    }
    else
    {
        if (y < 0)
        {
            if (abs(y) / 2 >= abs(x))
            {
                *d = 0;
                *s = -1;
            }
            else if (abs(x) / 2 >= abs(y))
                *d = 6;
            else
            {
                *d = 7;
                if (abs(y) < abs(x))
                    *s = -1;
            }
        }
        else
        {
            if (y / 2 >= abs(x))
                *d = 4;
            else if (abs(x) / 2 >= y)
            {
                *d = 6;
                *s = -1;
            }
            else
            {
                *d = 5;
                if (abs(x) < y)
                    *s = -1;
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4191fe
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
struct Shade
{
    unsigned value;
};
struct Window;
class Canvas
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char tail[0x74];
    unsigned ink;
    void Mode(int, int);
    void Blit(int, int, Canvas *);
    void Clip(Rect);
    void Draw(int, int, Canvas *, Rect);
};

struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct Point
{
    int x, y;
};
extern "C" int barOffsets[];
struct HomeXY
{
    int x, y;
};
extern "C" HomeXY blockHomes[];
struct HomePiece
{
    int id;
    Canvas *img;
    Rect box;
    char tail[34];
};
struct HomePuzzle
{
    char pad[20];
    int x, y;
    char gap[233];
    Canvas *back;
    char more[0x548 - 265];
    HomePiece pieces[56];
    char tail[51], occupied[16];
    int index;
    HomePiece *Find(int, int);
    void Detach(HomePiece *, int, int);
    void Refresh(int);
    void Clear();
    void Reset();
    void Draw(HomePiece *);
    void Restore(HomePiece *);
    void Base(int, int);
    void Drop(int, int);
};
void HomePuzzle::Drop(int px, int py)
{
    HomePiece *a, *b;
    Canvas *c;
    HomeXY d;
    Rect f;
    Shade g;
    int h;
    HomeXY i;
    int j;
    Field();
    if (0)
        return;
    if (index >= 0)
    {
        d.x = d.y = 0;
        Field();
        Field();
        Field();
        Field();
        Field();
        b = Find(px - x, py - y);
        a = pieces + index;
        Detach(a, 0, 1);
        Field();
        d.x = blockHomes[index].x - a->box.l;
        Field();
        d.y = blockHomes[index].y - a->box.t;
        i = d;
        a->box.l += i.x;
        a->box.t += i.y;
        a->box.r += i.x;
        a->box.b += i.y;
        f = a->box;
        Field();
        occupied[index] = 0;
        Refresh(1);
        Clear();
        Reset();
        index = -1;
        if (b)
        {
            Draw(b);
            Restore(b);
        }
        Field();
        Field();
        back->Blit(a->box.l, a->box.t, a->img);
        c = graphicsWinMan->BeginPaint(0);
        h = c->Color(&g, 252, 0, 252)->value;
        c->ink = h;
        Field();
        j = c->blend;
        c->blend = 1;
        c->Mode(c->pen, -1);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        c->Blit(x - 0 + a->box.l, y - 0 - 0 - 0 + a->box.t, a->img);
        graphicsWinMan->EndPaint();
    }
    Base(px, py);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4261b7
inline void Field()
{
    return;
}
struct Destination
{
    char pad[5], scene, room, entry, flags;
};
struct TravelPanel
{
    char pad[144];
    int mode, gap[29], active;
    void Switch()
    {
        if (0)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else if (mode == 6)
        {
            mode = 5;
            return;
        }
        return;
    }
    void A(int);
    void B(int);
    void C(int);
};
struct TravelGame
{
    char pad[192];
    TravelPanel *panel;
};
struct TravelClock
{
    int Test(int, int);
    void Ask();
};
struct TravelScene
{
    void Load(int, int, int);
};
struct TravelRoom
{
    void Enter(int, int, int);
};
extern "C"
{
    extern Destination travelList[];
    extern char travelFlag, codeSolved;
    extern unsigned short travelSceneId, travelRoomId;
    extern TravelClock *travelClock;
    extern TravelGame *travelGame;
    extern TravelScene *travelScene;
    extern TravelRoom *travelRoom;
}
struct TravelMap
{
    char pad[210];
    int index;
    int Check();
    void Close();
    void Go(int);
};
void TravelMap::Go(int forced)
{
    Destination *a;
    unsigned b;
    TravelPanel *c, *d;
    if (forced)
    {
        Field();
        if (travelFlag)
        {
            for (b = 0; b < 41; b++)
            {
                Field();
                if (travelList[b].scene == travelSceneId)
                {
                    index = b;
                    break;
                }
            }
        }
        else
        {
            for (b = 0; b < 41; b++)
            {
                Field();
                if (travelList[b].room == travelRoomId)
                {
                    index = b;
                    break;
                }
            }
        }
    }
    if (index < 0)
        return;
    if (travelClock->Test(175, 0))
    {
        codeSolved = 1;
        Field();
        travelClock->Ask();
        Field();
        if (!codeSolved)
            return;
    }
    if (!forced && !Check())
        return;
    Field();
    a = travelList + index;
    Close();
    c = travelGame->panel;
    c->active = 0;
    Field();
    d = travelGame->panel;
    d->Switch();
    travelGame->panel->A(0);
    travelGame->panel->B(0);
    travelGame->panel->C(0);
    if (a->scene != 255)
    {
        Field();
        Field();
        travelScene->Load(a->scene, a->entry, 0);
        Field();
        Field();
    }
    else if (a->room != 255)
    {
        Field();
        travelRoom->Enter(a->room, a->entry, 0);
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f21a9
struct RasterVertex
{
    float x, y, z, rhw, pad[2], u, v;
};
struct RasterWork
{
    float dx, gap[4], du, dv, more[13];
    RasterVertex *pts;
};
extern "C"
{
    extern float rasterOne, rasterScale;
}
struct Gradients
{
    float z[3], u[3], v[3], dy[3];
    Gradients(RasterWork *, float);
};
Gradients::Gradients(RasterWork *p, float det)
{
    int a;
    float b, c, d;
    b = rasterOne / det;
    c = -b;
    for (a = 0; a < 3; a++)
    {
        d = p->pts[a].rhw * rasterScale;
        z[a] = d;
        u[a] = d * p->pts[a].u;
        v[a] = d * p->pts[a].v;
    }
    p->dx = ((p->pts[0].y - p->pts[2].y) * (z[1] - z[2]) - (p->pts[1].y - p->pts[2].y) * (z[0] - z[2])) * b;
    dy[0] = ((p->pts[0].x - p->pts[2].x) * (z[1] - z[2]) - (p->pts[1].x - p->pts[2].x) * (z[0] - z[2])) * c;
    p->du = ((p->pts[0].y - p->pts[2].y) * (u[1] - u[2]) - (p->pts[1].y - p->pts[2].y) * (u[0] - u[2])) * b;
    dy[1] = ((p->pts[0].x - p->pts[2].x) * (u[1] - u[2]) - (p->pts[1].x - p->pts[2].x) * (u[0] - u[2])) * c;
    p->dv = ((p->pts[0].y - p->pts[2].y) * (v[1] - v[2]) - (p->pts[1].y - p->pts[2].y) * (v[0] - v[2])) * b;
    dy[2] = ((p->pts[0].x - p->pts[2].x) * (v[1] - v[2]) - (p->pts[1].x - p->pts[2].x) * (v[0] - v[2])) * c;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f240b
struct RasterVertex
{
    float x, y, z, rhw, pad[2], u, v;
};
struct RasterWork
{
    float dx, gap[4], du, dv, more[13];
    RasterVertex *pts;
};
extern "C"
{
    extern double triOne;
    extern float rasterScale;
}
struct Gradients
{
    float z[3], u[3], v[3], dy[3];
    Gradients(RasterWork *, RasterVertex *, RasterVertex *, RasterVertex *);
};
Gradients::Gradients(RasterWork *p, RasterVertex *i, RasterVertex *j, RasterVertex *k)
{
    float a, b, c;
    a = triOne / ((i->y - k->y) * (j->x - k->x) - (j->y - k->y) * (i->x - k->x));
    b = -a;
    c = i->rhw * rasterScale;
    z[0] = c;
    u[0] = c * i->u;
    v[0] = c * i->v;
    c = j->rhw * rasterScale;
    z[1] = c;
    u[1] = c * j->u;
    v[1] = c * j->v;
    c = k->rhw * rasterScale;
    z[2] = c;
    u[2] = c * k->u;
    v[2] = c * k->v;
    p->dx = ((i->y - k->y) * (z[1] - z[2]) - (j->y - k->y) * (z[0] - z[2])) * a;
    dy[0] = ((i->x - k->x) * (z[1] - z[2]) - (j->x - k->x) * (z[0] - z[2])) * b;
    p->du = ((i->y - k->y) * (u[1] - u[2]) - (j->y - k->y) * (u[0] - u[2])) * a;
    dy[1] = ((i->x - k->x) * (u[1] - u[2]) - (j->x - k->x) * (u[0] - u[2])) * b;
    p->dv = ((i->y - k->y) * (v[1] - v[2]) - (j->y - k->y) * (v[0] - v[2])) * a;
    dy[2] = ((i->x - k->x) * (v[1] - v[2]) - (j->x - k->x) * (v[0] - v[2])) * b;
    return;
}
#endif
