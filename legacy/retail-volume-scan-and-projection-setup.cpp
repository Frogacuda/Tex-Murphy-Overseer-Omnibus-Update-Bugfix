#pragma pack(1)
#if RETAIL_ROUTINE == 0x447671
struct PollCanvas
{
    void Blit(int, int, PollCanvas *);
};
struct PollHost
{
    PollCanvas *Begin(int);
    void End();
};
struct PollAudio
{
    int State(int);
};
struct PollAnimation
{
    int Update(int);
};
struct PollCaption
{
    void Draw(int, PollCanvas *);
};
struct PollScene
{
    char pad[196];
    PollCaption *caption;
};
extern "C"
{
    extern PollHost *pollHost;
    extern PollAudio *pollAudio;
    extern PollScene *pollScene;
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}
struct PollWindow
{
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void d();
    virtual void Close();
    char pad[257];
    int playing;
    char gap[128];
    PollAnimation *anim;
    PollCanvas *image;
    char more[0x24e - 0x191];
    int finished, handle;
    char rest[16];
    int mode;
    char spare[8];
    int x, y;
    char tail[25];
    int busy;
    void Tick(int);
};
void PollWindow::Tick(int id)
{
    short a;
    PollCanvas *b;
    if (id == 10 && !busy)
    {
        busy = 1;
        if (playing)
        {
            if (mode >= 0 && !finished && (!pollAudio->State(handle) || pollAudio->State(handle) == 3))
            {
                finished = 1;
                handle = -1;
            }
            if (anim)
            {
                b = pollHost->Begin(0);
                if (anim->Update(0))
                {
                    pollScene->caption->Draw(0, image);
                    b->Blit(x, y, image);
                }
                pollHost->End();
            }
            else if (handle == -1)
                playing = 0;
        }
        a = (GetAsyncKeyState(27) - 0 - 0 - 0 - 0) | (GetAsyncKeyState(13) - 0 - 0 - 0) |
            (GetAsyncKeyState(32) - 0 - 0) | (GetAsyncKeyState(2) - 0) | (GetAsyncKeyState(1));
        if (a & 0x8000)
        {
            playing = 0;
            Close();
        }
        busy = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x460d45
struct ClassName
{
    char text[16];
};
extern "C"
{
    extern char sageIni[], sageSection[], restoreKey[], restoreOff[], restoreOn[], levelFmt[], agentKey[];
    extern ClassName sageClass;
    extern int sageMode, sageFlag, sageInstance;
    int __stdcall SageDialog(int, int, int, int);
    __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char *, char *, char *, char *);
    __declspec(dllimport) int __stdcall FindWindowA(char *, int);
    __declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
    __declspec(dllimport) int wsprintfA(char *, char *, ...);
    __declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
    __declspec(dllimport) void __stdcall Sleep(int);
}
extern "C" int SageCheck(int owner)
{
    ClassName a;
    int b, c;
    char d[12];
    int e;
    WritePrivateProfileStringA(sageSection, restoreKey, restoreOff, sageIni);
    if (sageMode == 2)
        return 1;
    a = sageClass;
    b = FindWindowA(a.text, 0);
    if (!b)
    {
        return 1;
    }
    else
    {
        c = 2761;
        if (!sageMode)
            c = DialogBoxParamA(sageInstance, 1041, owner, (int)SageDialog, 0);
        if (c == 2761)
        {
            wsprintfA(d, levelFmt, sageMode);
            WritePrivateProfileStringA(sageSection, agentKey, d, sageIni);
            if (sageMode <= 1 && !sageFlag)
            {
                WritePrivateProfileStringA(sageSection, restoreKey, restoreOn, sageIni);
                PostMessageA(b, 16, 0, 0);
                e = 0;
                while (FindWindowA(a.text, 0) && e < 10)
                {
                    e++;
                    Sleep(100);
                }
                if (e >= 10)
                    return -1;
            }
            return 1;
        }
        else
            return 0;
    }
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x445900
struct TitleItem
{
    char pad[217];
    unsigned short primary, alternate;
    char useAlt;
};
struct TitleStrings
{
    void Get(int, char *, int);
};
extern "C"
{
    extern TitleStrings *titleStrings;
    extern char titleFlags[];
    unsigned strlen(const char *);
    char *strcpy(char *, const char *);
    char *strncpy(char *, const char *, unsigned);
}
extern "C" void ItemTitle(TitleItem *p, char *out, unsigned size)
{
    char a[256];
    int b, c;
    if (!p->useAlt)
        titleStrings->Get(p->primary + 5000, a, 256);
    else
    {
        c = p->alternate;
        if (c)
        {
            if (titleFlags[c >> 3] & (1 << (c & 7)))
                titleStrings->Get(18, a, 256);
            else
                a[0] = 0;
            b = strlen(a);
            titleStrings->Get(c + 6000, a + b, 256 - b);
        }
        else
            titleStrings->Get(19, a, 256);
    }
    if (strlen(a) < size)
        strcpy(out, a);
    else
    {
        strncpy(out, a, size - 1);
        out[size - 1] = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4acee0
struct Span
{
    char color, x, n, flags;
};
extern "C"
{
    extern Span spanRows[256][16];
    extern char spanCounts[];
    extern int spanMax;
    void *memmove(void *, const void *, unsigned);
}
struct SpanManager
{
    void Insert(Span, int);
};
void SpanManager::Insert(Span s, int y)
{
    int a, b, c, d, e, f;
    Span *g;
    g = spanRows[y];
    a = spanCounts[y];
    b = 0;
    d = 0;
    for (f = 0; a > f && g->x <= s.x; f++)
        g++;
    g--;
    e = g->n + g->x;
    c = g->color;
    g->n = s.x - g->x;
    if (g->n)
        g++;
    else
        d = 1;
    if (s.n + s.x < e)
        b = 1;
    if (a > f && (b || !d))
        memmove(g + b + 1, g + d, (a - f) * 4);
    *g = s;
    g++;
    if (b)
    {
        g->x = s.n + s.x;
        g->n = e - g->x;
        g->color = c;
    }
    spanCounts[y] = spanCounts[y] - d + b + 1;
    if (spanCounts[y] > spanMax)
        spanMax = spanCounts[y];
    return;
}
#endif

#if RETAIL_ROUTINE == 0x466b98
inline void Field()
{
    return;
}
struct ProfileField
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
};
struct ProfileBox
{
    ProfileField *Child(int);
};
struct ProfileData
{
    char data[180];
};
struct ProfileHost
{
    void *Begin(int);
    void End();
};
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    extern char profileBase[];
    extern ProfileHost *profileHost;
}
struct ProfileDetails
{
    ProfileBox *box;
    void Prepare(ProfileData *);
    void Fill(ProfileData *);
};
void ProfileDetails::Fill(ProfileData *p)
{
    char a[36];
    void *b;
    unsigned c;
    ProfileField *d;
    int e[4];
    e[0] = 2032;
    e[1] = 2022;
    e[2] = 2021;
    e[3] = 2020;
    if (!p)
    {
        for (c = 0; c < 4; c++)
        {
            d = box->Child(e[c]);
            d->Set(0, 0);
        }
        return;
    }
    b = profileHost->Begin(0);
    Prepare(p);
    Field();
    strcpy(a, profileBase + 1);
    strcat(a, ".");
    strcat(a, p->data + 135);
    d = box->Child(2032);
    d->Set(a, 0);
    d = box->Child(2022);
    d->Set(p->data + 65, 0);
    d = box->Child(2021);
    d->Set(p->data + 34, 0);
    d = box->Child(2020);
    d->Set(p->data + 139, 0);
    profileHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x457afe
inline void Field()
{
    return;
}
struct VolumeConfig
{
    char pad[376];
    int count;
};
extern "C"
{
    extern VolumeConfig *volumeConfig;
    extern char volumeIgnore, flagCurrent, volumePaths[][30], volumeBase[], volumeName[];
    extern int driveTemplate;
    void *memset(void *, int, unsigned);
    unsigned strlen(const char *);
    int toupper(int);
    int CompareName(char *, char *, unsigned);
    __declspec(dllimport) int __stdcall GetVolumeInformationA(char *, char *, int, int, int, int, int, int);
}
extern "C" void RefreshFlags()
{
    int a;
    char b[28];
    int c;
    char d[32];
    int e, f, g;
    union {
        int val;
        char s[4];
    } h;
    int i;
    h.val = driveTemplate;
    memset(b, 0, 26);
    g = volumeConfig->count;
    Field();
    i = 1;
    f = strlen(volumeBase);
    for (e = 0; g + 0 > e; e++, i <<= 1)
    {
        if (i & volumeIgnore)
            continue;
        h.s[0] = volumePaths[e][0];
        c = toupper(h.s[0]) - 65;
        if (c < 0 || c > 25)
            continue;
        if (b[c])
            continue;
        GetVolumeInformationA(h.s, d, 30, 0, 0, 0, 0, 0);
        if (!CompareName(volumeName, d, f))
        {
            a = d[f] - 48;
            b[c] = a;
        }
        else
            b[c] = 255;
    }
    flagCurrent = volumeIgnore;
    i = 1;
    for (e = 0; g + 0 > e; e++, i <<= 1)
    {
        if (i & volumeIgnore)
            continue;
        c = toupper(volumePaths[e][0]) - 65;
        if (b[c] == e + 1)
            flagCurrent |= 1 << e;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49e45d
inline void Field()
{
    return;
}
struct TextureLine
{
    virtual void v();
    virtual int *Start(int *, int, int);
    int pad, width;
};
extern "C" int spanLength(int, int);
struct SpanWriter
{
    char pad[152];
    TextureLine *line;
    int x, y, step, accum, rate;
    char gap[12];
    int mask;
    char more[36];
    int phase;
    int *Copy(int *, int, int, int);
    int *Write(int *, int, int, int);
};
int *SpanWriter::Write(int *out, int src, int dst, int count)
{
    int a, b, c, d, e, f, g, h, i;
    b = line->width;
    Field();
    accum += rate * count;
    a = (accum >> 16) + x;
    accum &= 0xffff;
    phase = (rate * x) << 16;
    d = spanLength(step, b);
    if (b + 0 <= a)
    {
        c = spanLength(b - x, step);
        if (count + 0 < c)
            c = count;
        if (c)
        {
            dst = *Copy(&e, src, dst, c);
            count -= c - 0;
        }
        while (count + 0 >= d)
        {
            src = *line->Start(&f, 0, y);
            dst = *Copy(&g, src, dst, d);
            count -= d - 0;
        }
        src = *line->Start(&h, 0, y);
    }
    if (count > 0)
        dst = *Copy(&i, src, dst, count);
    x = mask & a;
    *out = dst;
    return out;
}
#endif

#if RETAIL_ROUTINE == 0x48c799
extern "C" int rand();
struct Actor
{
    char pad[12];
    int mode;
    char gap[69];
    int action, ticks;
    int unused[2], time;
};
struct ActorGame
{
    int pad, score, gap, mode, unused, limit, level;
};
struct ActorPanel
{
    char pad[819];
    ActorGame *game;
    void Walk(Actor *, int);
    void Idle(Actor *);
    void Act(Actor *);
    void Tick(Actor *);
};
void ActorPanel::Tick(Actor *p)
{
    int a;
    if (p->mode == 3)
    {
        p->time++;
        return;
    }
    if (p->mode == 2)
        return;
    if (!p->ticks)
    {
        p->action = rand() % 3;
        switch (p->action)
        {
        case 0:
        case 1:
            Walk(p, -1);
            p->ticks = (rand() & 3) * 20 + 1;
            break;
        case 2:
            Idle(p);
            p->ticks = rand() % 10 + 10;
            break;
        }
    }
    p->ticks--;
    if (game->score > 200 && game->limit / 2 < game->level)
    {
        Act(p);
        return;
    }
    switch (p->action)
    {
    case 0:
    case 1:
        a = 20;
        if (!game->mode)
            a = 12;
        a -= game->score / 80 - 0;
        if (rand() % a < 3)
            Act(p);
        break;
    case 2:
        if (!(rand() % 3))
            Act(p);
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47f692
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
struct Popup;
struct PopupHost
{
    void *Begin(Popup *);
    void End();
};
extern "C" PopupHost *popupHost;
struct PopupChild
{
    char pad[20];
    Rect box;
};
struct Popup
{
    char pad[261];
    int state;
    char gap[265];
    Rect box;
    void Open(int);
    PopupChild *Child(int);
    void Draw(void *, Rect, int, int);
    void Setup();
};
void Popup::Setup()
{
    void *a;
    Rect b, c;
    int d, e, f, g;
    PopupChild *h;
    Rect i, j;
    state = 0;
    Open(0);
    h = Child(2072);
    b = h->box;
    Field();
    j.b = b.b - 2;
    j.r = b.r - 2;
    j.t = b.t + 2;
    j.l = b.l + 2;
    i.Set(j.l, j.t, j.r, j.b);
    c = i;
    Field();
    box = c;
    Field();
    d = box.l + 1;
    box.l = d;
    Field();
    Field();
    e = box.r - 2;
    box.r = e;
    Field();
    Field();
    f = box.t + 1;
    box.t = f;
    Field();
    Field();
    g = box.b - 1;
    box.b = g;
    Field();
    a = popupHost->Begin(this);
    Draw(a, box, 1, 0);
    popupHost->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x503af7
extern "C"
{
    double sin(double);
    double cos(double);
    double tan(double);
    double atan(double);
    extern float planeDouble, planeNeg;
    extern double planePi;
}
#pragma intrinsic(sin, cos, tan, atan)
inline void Field()
{
    return;
}
struct Plane
{
    float x, y, z, d;
};
struct Projection
{
    float angle, width, height, ratio;
    char pad[0x320];
    Plane top, bottom, left, right, nearPlane;
    float depth;
    void Setup();
};
void Projection::Setup()
{
    float a;
    a = angle / planeDouble;
    Field();
    Field();
    depth = width / (tan(a) * planeDouble);
    left.x = cos(planePi - a);
    left.y = 0;
    left.z = sin(planePi - a);
    left.d = 0.0001f;
    right.x = left.x * planeNeg;
    right.y = left.y;
    right.z = left.z;
    right.d = 0.0001f;
    height = width * ratio;
    Field();
    a = atan(height / planeDouble / depth);
    Field();
    top.x = 0;
    top.y = cos(planePi - a);
    top.z = sin(planePi - a);
    top.d = 0.0001f;
    bottom.x = top.x;
    bottom.y = top.y * planeNeg;
    bottom.z = top.z;
    bottom.d = 0.0001f;
    nearPlane.x = 0;
    nearPlane.y = 0;
    nearPlane.z = 1;
    nearPlane.d = 0.5f;
    return;
}
#endif
