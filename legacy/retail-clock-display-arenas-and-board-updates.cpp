#pragma pack(1)
#if RETAIL_ROUTINE == 0x41ba0b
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
struct TimeFont
{
    char pad[19];
    short height;
    int Width(char *);
};
struct TimeCanvas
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
    virtual void Color(int *, int, int, int);
    char pad[84];
    int style;
    void Print(int, int, char *);
    void Fill(Rect);
};
extern "C" int timeWidth;
struct TimePanel
{
    char pad[200];
    TimeFont *font;
    void Display(TimeCanvas *, int, int, int);
};
void TimePanel::Display(TimeCanvas *s, int x, int y, int sec)
{
    struct
    {
        int minutes, width, gap;
        char text[12];
    } a;
    Rect b;
    int c;
    int d;
    int e, f;
    a.text[0] = sec / 3600 + 48;
    sec %= 3600;
    a.text[1] = 58;
    a.minutes = sec / 60;
    sec %= 60;
    a.text[2] = a.minutes / 10 + 48;
    a.text[3] = a.minutes % 10 + 48;
    a.text[4] = 58;
    a.text[5] = sec / 10 + 48;
    a.text[6] = sec % 10 + 48;
    a.text[7] = 0;
    s->Print(x, y, a.text);
    a.width = font->Width(a.text);
    a.gap = timeWidth - a.width;
    if (a.gap > 0)
    {
        d = s->style;
        s->style = 1;
        Field();
        s->Color(&c, 0, 0, 0);
        e = font->height + y;
        f = timeWidth + x - 1;
        if (1)
        {
            if ((a.width + x) < f)
            {
                b.l = (a.width + x);
                b.r = f;
            }
            else
            {
                b.l = f;
                b.r = (a.width + x);
            }
            if ((y + 0) < (e + 0))
            {
                b.t = y;
                b.b = e;
            }
            else
            {
                b.t = e;
                b.b = y;
            }
        }
        else
        {
            b.l = (a.width + x);
            b.r = f;
            b.t = y;
            b.b = e;
        }
        Field();
        s->Fill(b);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x473257
inline void Field()
{
    return;
}
extern "C"
{
    extern unsigned char codeSolved;
    int memcmp(const void *, const void *, unsigned);
}
#pragma intrinsic(memcmp)
struct DigitControl
{
    char pad[36];
    int id;
};
struct DigitPanel
{
    char pad[0x111];
    char target[8];
    char gap[0x4db - 0x119];
    signed char slots[8];
    char gap2[8];
    int selected;
    void Update();
    void End(int);
    void Handle(DigitControl *, int);
};
void DigitPanel::Handle(DigitControl *w, int event)
{
    struct
    {
        int id, i, k;
    } f;
    Field();
    if (0)
        return;
    f.id = w->id;
    Field();
    switch (f.id)
    {
    case 1:
    case 2:
        if (event == 100)
            End(0);
        break;
    default:
        if (event != 101)
            break;
        f.k = f.id - 2200;
        if (f.k >= 0 && f.k <= 9)
        {
            if (selected > -1)
            {
                slots[selected] = f.k + 48;
                Update();
                Field();
                Field();
                if (!memcmp(slots, target, 8))
                {
                    codeSolved = 1;
                    Field();
                    Field();
                    Field();
                    End(0);
                }
            }
        }
        else if (f.k >= 10 && f.k <= 17)
        {
            for (f.i = 0; f.i < 8; f.i++)
                if (slots[f.i] == -1)
                    slots[f.i] = -2;
            selected = f.k - 10;
            slots[selected] = -1;
            Update();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x423f30
struct Arena
{
    char *start, *end;
    char pad[36];
};
extern "C"
{
    extern char *stackTop;
    extern Arena arenas[];
    extern int lastArena, priorArena, arenaCount, heapBytes;
    void ReturnBlock(Arena *, char *);
    __declspec(dllimport) void *__stdcall GlobalHandle(void *);
    __declspec(dllimport) int __stdcall GlobalUnlock(void *);
    __declspec(dllimport) void *__stdcall GlobalFree(void *);
}
extern "C" void ReleaseBlock(char *p)
{
    int z;
    int i;
    char *b;
    __asm { mov b, esp }
    if (b <= p && p <= stackTop) return;
    if (p < arenas[lastArena].end && p >= arenas[lastArena].start)
    {
        ReturnBlock(&arenas[lastArena], p);
        return;
    }
    if (p < arenas[priorArena].end && p >= arenas[priorArena].start)
    {
        ReturnBlock(&arenas[priorArena], p);
        return;
    }
    i = 0;
    do
    {
        if (arenas[i].start <= p && p < arenas[i].end)
        {
            ReturnBlock(&arenas[i], p);
            return;
        }
        i++;
    } while (i < arenaCount);
    GlobalUnlock(GlobalHandle(p));
    z = (int)GlobalFree(GlobalHandle(p));
    heapBytes -= z;
    p = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48cf50
inline void Field()
{
    return;
}
extern "C"
{
    int rand();
    int boxMagnitude(int);
}
struct RailItem
{
    int state, x, y, type;
    char pad[36];
    int l, t, r, b;
    char gap[17];
    int lane, rate;
    char extra[12];
    RailItem *next;
};
struct RailStats
{
    int unused, points, pad, flag;
};
struct RailBoard
{
    char pad[0x1e9];
    int phase, level, unused, delay;
    char gap[0x333 - 0x1f9];
    RailStats *stats;
    char gap2[0x7a5 - 0x337];
    RailItem *head;
    RailItem *Make(int, int);
    void Init(RailItem *);
    void Next();
};
void RailBoard::Next()
{
    struct
    {
        int special;
        RailItem *p;
    } f;
    delay = (rand() % 3 + 1) * 20;
    if (stats->points >= 320)
        delay /= 2;
    if (phase == 2)
        return;
    for (f.p = head; f.p; f.p = f.p->next)
    {
        if (f.p->state == 1 && f.p->type != 3)
        {
            Field();
            if (f.p->x + boxMagnitude(f.p->r - f.p->l) >= 600)
                break;
        }
    }
    if (f.p)
        return;
    if (!stats->flag && stats->points / 80 > level)
        f.special = 1;
    else
        f.special = 0;
    f.p = Make(1, f.special);
    if (!f.p)
        return;
    Init(f.p);
    if (!f.special)
        f.p->lane = 0;
    else
        f.p->lane = 2;
    f.p->rate = 10;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x422a07
inline void Field()
{
    return;
}
struct Shade
{
    unsigned char r, g, b;
};
struct LetterSurface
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
    virtual void Color(int *, Shade);
    char pad[90];
    unsigned short flags : 3, on : 1, pen : 4, other : 8;
    int unused;
    void *font;
    char gap[108];
    int key;
    void Set(int, int);
    void Print(int, int, char *);
};
struct LetterScreen
{
    LetterSurface *Begin(int);
    void End();
};
extern "C" LetterScreen *letterScreen;
struct LetterWindow
{
    char pad[20];
    int x, y;
};
struct GreenPanel
{
    char pad[0x196];
    void *font;
    char gap[0x4df - 0x19a];
    char label[29];
    int len;
    char extra[8];
    int dx, dy, step;
    LetterWindow *window;
    void Paint();
};
void GreenPanel::Paint()
{
    struct
    {
        int old, restore;
        void *font;
        int key, c2, c1, saved;
    } c;
    struct
    {
        int i;
        LetterSurface *s;
        char ch[4];
        int prev;
    } a;
    Shade b;
    a.s = letterScreen->Begin(0);
    c.saved = a.s->key;
    Field();
    a.prev = c.saved;
    c.key = *a.s->RGB(&c.c1, 0, 0, 0);
    a.s->key = c.key;
    Field();
    c.old = a.s->on;
    a.s->on = 1;
    a.s->Set(a.s->pen, -1);
    Field();
    c.font = font;
    a.s->font = c.font;
    Field();
    b.b = 0;
    b.g = 192;
    b.r = 0;
    a.ch[1] = 0;
    for (a.i = 0; a.i < len; ++a.i)
    {
        a.ch[0] = label[a.i];
        a.s->Color(&c.c2, b);
        Field();
        Field();
        Field();
        Field();
        a.s->Print(step * a.i + window->x + dx, window->y + dy, a.ch);
    }
    c.restore = a.prev;
    a.s->key = c.restore;
    Field();
    letterScreen->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x509ef3
extern "C"
{
    __declspec(dllimport) unsigned long __stdcall timeGetTime();
    extern float keyScale;
}
struct MotionKey
{
    float time;
    char rest[28];
};
struct MotionTrack
{
    char pad[168];
    int count;
    MotionKey *keys;
};
struct KeyPlayer
{
    int current;
    MotionTrack *data;
    unsigned long unused, start, duration;
    int running, loop, wrap, target, end, count;
    void Play(int);
};
void KeyPlayer::Play(int last)
{
    if (last == -1)
    {
        end = data->count - 1;
        loop = 1;
        if (!running)
        {
            start = timeGetTime();
            start -= (long)(data->keys[current].time * keyScale);
            running = 1;
        }
        return;
    }
    loop = 0;
    if (current == last)
    {
        running = 0;
        return;
    }
    last = data->count - 1 < last ? data->count - 1 : last;
    if (current > last)
    {
        end = count - 1;
        wrap = 1;
        target = last;
    }
    else
    {
        end = last;
        wrap = 0;
    }
    count = data->count;
    duration = (long)(data->keys[count - 1].time * keyScale);
    if (!running)
    {
        start = timeGetTime();
        start -= (long)(data->keys[current].time * keyScale);
        running = 1;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ee87a
struct MapDevice
{
    virtual void v0();
    virtual int Depth();
    virtual int Mode();
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void Upload(int, char *, int);
};
struct MapLibrary
{
    char pad[88];
    int count;
    void Reset();
    void Load(char *, int, int, int);
    void Palette(int, char *);
    void Close();
};
extern "C" int mapDeviceMode;
struct MapLoader
{
    char pad[8];
    char path[264];
    MapDevice *device;
    int unused;
    MapLibrary *lib;
    void Load();
};
void MapLoader::Load()
{
    int a;
    char b[1024] = {0};
    struct
    {
        int depth, flags, i;
    } f;
    if (!lib)
        return;
    lib->Reset();
    f.depth = device->Depth();
    a = device->Mode();
    f.flags = 0;
    if (a)
        f.flags |= 1;
    if (f.depth == 15)
        f.flags |= 2;
    if (f.depth == 16)
        f.flags |= 4;
    lib->Load(path, 0, f.flags, mapDeviceMode == 1);
    for (f.i = 0; f.i < lib->count; f.i++)
    {
        lib->Palette(f.i, b);
        device->Upload(f.i, b, 256);
    }
    lib->Close();
    return;
}
#endif
