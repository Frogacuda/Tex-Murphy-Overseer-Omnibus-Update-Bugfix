#pragma pack(1)
#if RETAIL_ROUTINE == 0x41d3d2
inline void Field()
{
    return;
}
struct MotionKeys
{
    void Get(char *);
};
struct MotionState
{
    void Axis0(float);
    void Axis1(float);
    void Axis5(float);
    void Axis6(float);
    void Axis9(float);
    void Axis10();
    void Axis11(float);
    void Axis2(float);
    void Axis4(float);
    void Axis7(float);
    void Axis8(float);
    void Reset();
};
struct JournalInfo
{
    char pad[2445];
    int id;
};
struct JournalAudio
{
    void Stop(int);
};
extern "C"
{
    extern JournalInfo *journalInfo;
    extern JournalAudio *journalAudio;
    extern char motionActive, motionPaused;
    extern MotionKeys motionKeys;
    extern MotionState *motionState;
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}
struct MotionWindow
{
    int Busy();
    void Poll(int);
};
void MotionWindow::Poll(int msg)
{
    float a;
    int b, c, d, e;
    char f[20];
    int g;
    JournalInfo *h;
    Field();
    if (!motionActive)
        return;
    if (Busy())
        return;
    motionKeys.Get(f);
    Field();
    if (!motionPaused)
    {
        a = 1.0f;
        d = GetAsyncKeyState(f[14]);
        if (d)
            a = 3.0f;
        b = GetAsyncKeyState(f[12]);
        if (b)
            a = 2.0f;
        e = GetAsyncKeyState(f[15]);
        if (e)
            a = 0.25f;
        g = f[0];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis0(a);
        g = f[1];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis1(a);
        g = f[5];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis5(a);
        g = f[6];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis6(a);
        g = f[9];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis9(a);
        g = f[10];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis10();
        g = f[11];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis11(a);
        g = f[2];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis2(a);
        g = f[4];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis4(a);
        g = f[7];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis7(a);
        g = f[8];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Axis8(a);
        g = f[3];
        c = GetAsyncKeyState(g);
        if (c)
            motionState->Reset();
        c = GetAsyncKeyState(27) | GetAsyncKeyState(13) | GetAsyncKeyState(32);
        if (c & 32768)
        {
            Field();
            journalAudio->Stop(journalInfo->id);
            h = journalInfo;
            h->id = -1;
            Field();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x410949
extern "C"
{
    int abs(int);
    void *memcpy(void *, const void *, unsigned);
}
struct PathActor
{
    int pad, x, y, level;
    char mode, gap[9];
    int speed, facing, last;
    short route[28];
    char moving;
    char flags;
};
struct PathFinder
{
    char pad[1243];
    int level;
    char gap[13];
    int waiting;
    char tail[51];
    int heading;
    char more[77];
    int x, y;
    int Check(int, int, int *, char *);
    void Move(PathActor *);
};
void PathFinder::Move(PathActor *actor)
{
    short a[24];
    char b;
    short *c;
    int d, e, f, g, h, i, j, k, l;
    k = x - actor->x;
    if (abs(k) > 8)
        return;
    l = y - actor->y;
    if (abs(l) > 8)
        return;
    d = actor->x;
    e = actor->y;
    i = actor->level;
    b = actor->mode;
    j = 12;
    c = a + j * 2 - 1;
    h = 0;
    for (;;)
    {
        k = x - d;
        l = y - e;
        if (!k && !l)
        {
            if (level != i)
                k = 20;
            break;
        }
        if (j == h)
            break;
        f = d;
        if (k)
            f += k / abs(k);
        g = e;
        if (l)
            g += l / abs(l);
        if (Check(f, g, &i, &b))
        {
            d = f;
            e = g;
            *c-- = e;
            *c-- = d;
            h++;
            continue;
        }
        if (k)
        {
            f = d + k / abs(k);
            g = e;
            if (Check(f, g, &i, &b))
            {
                d = f;
                *c-- = g;
                *c-- = f;
                h++;
                continue;
            }
        }
        if (l)
        {
            g = e + l / abs(l);
            f = d;
            if (Check(f, g, &i, &b))
            {
                e = g;
                *c-- = g;
                *c-- = f;
                h++;
                continue;
            }
        }
        break;
    }
    if (!k && !l)
    {
        if (h <= 1)
            actor->last = -1;
        else
        {
            memcpy(actor->route, c + 3, (h - 1) * 4);
            actor->last = h - 2;
        }
        actor->flags = (actor->flags - 0) | 8;
        if (!heading)
            actor->facing = 3999;
        else
            actor->facing = heading - 1;
        if (actor->speed < 20000)
            actor->speed = 20000;
        if (!actor->moving)
        {
            waiting--;
            if (waiting < 0)
                waiting = 0;
            actor->moving = 1;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x438e1b
inline void Field()
{
    return;
}
struct DragControl
{
    char pad[20];
    int x, y, m, n, id;
    void Set(int, int, int, int);
};
struct Journal;
struct JournalUI
{
    void *Begin(Journal *);
    void End();
    void Timer(int, int, Journal *);
};
struct JournalInfo
{
    char pad[2445];
    int id;
};
struct JournalAudio
{
    void Stop(int);
};
struct JournalView
{
    void Change(int, int);
    void Done(int);
};
extern "C"
{
    extern JournalView *journalView;
    extern JournalInfo *journalInfo;
    extern JournalAudio *journalAudio;
}
struct DragItems
{
    char pad[766];
    int stride;
    void Change(int);
    int Hit(int, int, int *);
};
extern "C"
{
    extern int dragging, journalHeight;
    extern DragItems *dragItems;
    extern JournalUI *journalUI;
    extern short journalIndex;
    void updateDrag(int, int);
    void refreshDrag();
}
struct Journal
{
    char pad[20];
    int left, top;
    char gap[116];
    int mode, active;
    char more[108];
    int image, extra, playing, unused;
    int count, index, pos, y, base, hover, timer, shown;
    char last[16];
    int sliding, locked;
    void Paint(void *);
    void Rebuild();
    void Draw(void *);
    int Inside(int, int);
    void Hide();
    void MoveBase(int, int);
    void SetOffset(int v)
    {
        journalIndex = v;
        return;
    }
    int Active()
    {
        return active;
    }
    int Special()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    void Toggle(int);
    void Close(int, int);
    void Click(DragControl *, int);
};
void Journal::Click(DragControl *control, int msg)
{
    int a;
    DragControl *b;
    int c, d;
    void *e;
    int f;
    void *g;
    JournalInfo *h;
    Field();
    switch (control->id)
    {
    case 2:
        b = control;
        Field();
        Field();
        Field();
        Field();
        a = b->x - left;
        Field();
        Field();
        Field();
        Field();
        c = b->y - top;
        Field();
        if (active)
        {
            Toggle(0);
            b->Set(2, image, a, c);
        }
        else
        {
            Toggle(1);
            b->Set(4, image, a, c);
        }
        break;
    case 3:
        Close(1, 1);
        break;
    case 0:
        d = index - 1;
        if (d >= 0)
        {
            e = journalUI->Begin(this);
            Paint(e);
            index = d;
            SetOffset(index);
            pos = index * journalHeight / (count - 1);
            Rebuild();
            Field();
            journalView->Change(active | Special(), -1);
            Draw(e);
            journalUI->End();
        }
        break;
    case 1:
        f = index + 1;
        if (count > f)
        {
            g = journalUI->Begin(this);
            Paint(g);
            index = f;
            SetOffset(index);
            pos = index * journalHeight / (count - 1);
            Rebuild();
            Draw(g);
            Field();
            journalView->Change(active | Special(), -1);
            journalUI->End();
        }
        break;
    case 4:
        if (playing)
        {
            Field();
            journalAudio->Stop(journalInfo->id);
            h = journalInfo;
            h->id = -1;
            Field();
            journalView->Done(0);
        }
        break;
    default:
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46fc75
inline void Field()
{
    return;
}
struct PuzzleXY
{
    int x, y;
};
struct PuzzleRect
{
    int l, t, r, b;
    PuzzleRect Add(PuzzleXY p)
    {
        l += p.x;
        t += p.y;
        r += p.x;
        b += p.y;
        return *this;
    }
};
struct PuzzleEntry
{
    char id;
    short v;
};
struct PuzzleOwner
{
    char pad[136], flags;
    void Resume();
};
struct PuzzleData
{
    int Open(char *, int);
    void Read(int, char *, char **);
    void Close(int);
};
struct PuzzleCursor
{
    void Show(int);
    void Restore();
};
struct PuzzleEnd;
struct PuzzleUI
{
    char pad[212];
    PuzzleCursor *cursor;
    void Timer(PuzzleEnd *, int, int);
};
extern "C"
{
    extern PuzzleUI *puzzleUI;
    extern PuzzleData *puzzleData;
    extern char puzzleSource[], puzzleTable[], codeSolved, puzzleTimed;
    extern unsigned short puzzleDelay;
}
struct PuzzleEnd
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
    char pad[1356];
    PuzzleRect first;
    char gap[158];
    PuzzleRect second;
    char more[3055], flags;
    char sep[13];
    PuzzleEntry table[256];
    char tail[1292];
    int state, time;
    char end[8];
    PuzzleOwner *owner;
    void Clear();
    void Update();
    void Setup(int, int, int);
    void End(int);
    void Finish();
};
void PuzzleEnd::Finish()
{
    PuzzleEntry *a;
    char *b;
    int c;
    char d[256];
    PuzzleXY e;
    int f;
    PuzzleRect g, h;
    PuzzleOwner *i;
    PuzzleXY j, k;
    e.x = 1000;
    e.y = 0;
    Field();
    Clear();
    Field();
    if (first.l < 1000)
    {
        j = e;
        first.l += j.x;
        first.t += j.y;
        first.r += j.x;
        first.b += j.y;
        g = first;
        Field();
    }
    Field();
    if (second.l < 1000)
    {
        k = e;
        second.l += k.x;
        second.t += k.y;
        second.r += k.x;
        second.b += k.y;
        h = second;
        Field();
    }
    c = puzzleData->Open(puzzleSource, 0);
    b = d;
    puzzleData->Read(c, puzzleTable, &b);
    puzzleData->Close(c);
    a = table;
    for (f = 0; f < 256; f++)
    {
        a->v = *b;
        b++;
        a++;
    }
    puzzleUI->cursor->Show(1);
    v41();
    Update();
    if (!(flags & 1))
    {
        Setup(96, 6, 1);
        flags = flags | 1;
    }
    puzzleUI->cursor->Restore();
    if (state == 2)
    {
        codeSolved = 1;
        Field();
        i = owner;
        i->flags = i->flags | 2;
        Field();
        End(0);
    }
    else
    {
        owner->Resume();
        Field();
        if (puzzleTimed)
        {
            puzzleUI->Timer(this, 0, 55);
            Field();
            time = puzzleDelay * 100 / 55;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x471971
inline void Field()
{
    return;
}
struct NoteStrings
{
    char *Get(int, char *, int);
};
extern "C"
{
    unsigned strlen(const char *);
    char *strcpy(char *, const char *);
    extern NoteStrings *noteStrings;
    extern short noteCount, noteIDs[];
    char *wrapNote(char *, int, int, char *, int *, void *, int);
}
inline int CountNotes()
{
    return noteCount;
}
struct PagedNotes
{
    char pad[236];
    void *font;
    char gap[68];
    int count, pages, unused[2];
    char *lines[128];
    int ids[128];
    void Load();
};
void PagedNotes::Load()
{
    int a, b, c;
    char d[256];
    int e;
    char f[128], *g;
    int h;
    for (c = 0; c < 128; c++)
        if (lines[c])
        {
            delete[] lines[c];
            lines[c] = 0;
        }
    count = 0;
    for (c = 0; CountNotes() > c; c++)
    {
        Field();
        e = noteIDs[c];
        noteStrings->Get(e + 10000, d, 256);
        a = 0;
        g = d;
        while (*g)
        {
            g = wrapNote(g, 295, 3, f, &b, font, 1);
            lines[count] = new char[strlen(f) + 2];
            strcpy(lines[count], f);
            ids[count] = e;
            count++;
            if (count % 12 == 0 && *g)
            {
                for (h = count + a; count <= h; h--)
                {
                    lines[h] = lines[h - (a + 1)];
                    ids[h] = ids[h - (a + 1)];
                }
                for (; count - (a + 1) <= h; h--)
                {
                    lines[h] = 0;
                    ids[h] = -1;
                }
                count++;
            }
            a++;
        }
    }
    pages = count / 12;
    if (count % 12)
        pages++;
    else
    {
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x471280
inline void Field()
{
    return;
}
struct NoteColor
{
    int value;
};
struct NotePort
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
    virtual NoteColor RGB(int, int, int);
    char pad[90];
    unsigned short unused : 3, key : 1, blend : 4;
    char more[116];
    int ink;
    void Ink(int v)
    {
        ink = v;
        return;
    }
    void Mode(int, int);
    int Key()
    {
        int a = key;
        key = 1;
        Mode(blend, -1);
        return a;
    }
};
struct NoteBase
{
    virtual void Run();
    char pad[128];
    NotePort *port;
    char gap[96];
    NoteBase(void *, int, char *, int, int, int);
    ~NoteBase();
};
struct NoteSkin
{
    char pad[80];
    NoteSkin(char *);
};
struct NoteStrings
{
    char *Get(int, char *, int);
    void *Font(char *, char *);
};
extern "C"
{
    extern NoteStrings *noteStrings;
    void *memset(void *, int, unsigned);
    extern char noteName[], noteFamily[], noteSize[], noteArt[], noteUp[], noteDown[];
}
struct NoteDialog : NoteBase
{
    virtual void Run();
    int state;
    void *font;
    NoteSkin *up, *down, *buttons[14];
    int page, count, pages, active, enabled;
    char *lines[128];
    int ids[128];
    void Reset();
    void Text(NotePort *, int, int, char *);
    NoteDialog(void *);
};
NoteDialog::NoteDialog(void *p) : NoteBase(p, 0, noteName, -1, -1, 0)
{
    char *a, b[12], *c;
    int d;
    state = 0;
    font = noteStrings->Font(noteFamily, noteSize);
    active = 0;
    count = 0;
    pages = 0;
    memset(lines, 0, 512);
    memset(ids, 0, 512);
    Field();
    Reset();
    c = noteArt;
    for (d = 0; d < 14; d++)
    {
        buttons[d] = new NoteSkin(c);
        c += 16;
    }
    up = new NoteSkin(noteUp);
    down = new NoteSkin(noteDown);
    enabled = 1;
    port->Ink(port->RGB(0, 0, 0).value);
    port->Key();
    a = noteStrings->Get(27, b, 10);
    port->RGB(255, 0, 0);
    page = 0;
    Text(port, 132, -7, a);
    page = 0;
    port->Ink(port->RGB(252, 0, 252).value);
    port->RGB(0, 0, 0);
    port->Mode(0, -1);
    return;
}
#endif
