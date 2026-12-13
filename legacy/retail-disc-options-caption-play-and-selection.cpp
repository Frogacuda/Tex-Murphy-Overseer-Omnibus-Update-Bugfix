#pragma pack(1)
#if RETAIL_ROUTINE == 0x441dc3
inline void Field()
{
    return;
}
struct OptionConfig
{
    char pad[33];
    int mute;
    char gap[92];
    int volume, disabled;
    char more[120];
    int master, unused, value;
    char rest[24];
    int control, tmp, mode, tmp2, width, height, depth, driver, tmp3, level;
    void Load(int);
    void Get(int *, int *, int *, int *);
    void Save();
};
struct OptionKeys
{
    void Get(char *);
    void Set(char *);
    void Save();
};
struct OptionScene
{
    void Setup(int, int, int, int);
    void Control(int);
    void Resize(int, int, int);
    void Reset();
    void Begin();
};
struct OptionSound
{
    char pad[260];
    OptionSound(int);
    ~OptionSound();
    void Volume(float);
};
extern "C"
{
    extern OptionConfig *optionConfig;
    extern OptionKeys optionKeys;
    extern OptionScene *optionScene;
    extern OptionSound *optionSound;
    extern int optDriver, optMode, optHeight, optWidth, optDepth, optValue, optFirst, optSecond, optLevel, optMusic;
    void optionUpdate();
    void optionStop();
    void optionPlay(int, int);
    void musicVolume(int);
    int memcmp(const void *, const void *, unsigned);
}
struct OptionsPanel
{
    char pad[48];
    int done;
    char gap[24], keys[20];
    int first, second, disabled, reset, restart;
    void Apply(int);
};
void OptionsPanel::Apply(int action)
{
    char a[20];
    int b, c, d, e, f, g;
    float h, i;
    f = optDriver;
    switch (action)
    {
    case 1:
        optionConfig->Load(0);
        done = 1;
        break;
    case 0:
        optionKeys.Get(a);
        if (memcmp(a, keys, 20))
        {
            optionKeys.Set(keys);
            optionKeys.Save();
        }
        optionConfig->Get(&c, &d, &b, &e);
        optionScene->Setup(c, d, e, b);
        optionConfig->Save();
        g = optionConfig->control;
        Field();
        optionScene->Control(g);
        optMode = optionConfig->mode;
        Field();
        optHeight = optionConfig->height;
        Field();
        optWidth = optionConfig->width;
        Field();
        optDepth = optionConfig->depth;
        Field();
        optDriver = optionConfig->driver;
        Field();
        optValue = optionConfig->value;
        Field();
        optFirst = first;
        optSecond = second;
        optionScene->Resize(optHeight, optWidth, optDepth);
        optionUpdate();
        Field();
        if (restart)
        {
            optionStop();
            optionPlay(optMusic, optMusic);
        }
        Field();
        h = optionConfig->master / 100.0f;
        if (f != optDriver)
        {
            delete optionSound;
            optionSound = new OptionSound(optDriver);
        }
        Field();
        optionSound->Volume(optionConfig->mute ? 0.0f : h);
        Field();
        if (disabled - 0 != optionConfig->disabled)
        {
            Field();
            if (optionConfig->disabled)
                optionStop();
            else
                optionPlay(optMusic, optMusic);
        }
        Field();
        musicVolume(i = optionConfig->volume * h);
        if (reset)
        {
            optLevel = optionConfig->level;
            Field();
            optionScene->Reset();
            optionScene->Begin();
        }
        done = 1;
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x440605
inline void Field()
{
    return;
}
struct SpeechColor
{
    char r, g, b;
};
struct SpeechBox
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
    virtual void Tick(int);
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual ~SpeechBox();
    virtual void v40();
    virtual void Show();
    virtual void Hide(int);
    char pad[291], mode;
    SpeechBox(int, int, int, int, void *);
    void Init();
    void Color(SpeechColor);
    void Set(char *, int);
    void Style()
    {
        mode = 3;
        return;
    }
};
struct SpeechScreen
{
    int pad[2], w, h;
    int Width()
    {
        Field();
        return w;
    }
    int Height()
    {
        Field();
        return h;
    }
};
struct SpeechCursor
{
    void Save(int);
    void Restore();
};
struct SpeechUI
{
    char pad[28];
    SpeechScreen *screen;
    char gap[180];
    SpeechCursor *cursor;
};
struct SpeechFiles
{
    void Close(int);
};
struct SpeechAudio
{
    int Open(int);
    void Play(int);
    int Status(int);
};
extern "C"
{
    extern SpeechUI *speechUI;
    extern SpeechFiles *speechFiles;
    extern SpeechAudio *speechAudio;
    int openSpeech(int, int);
    void speechText(int, int, char *);
    __declspec(dllimport) unsigned __stdcall GetTickCount();
}
struct SpeechPanel
{
    char pad[577];
    int file, voice;
    short unused;
    int mask;
    SpeechBox *box;
    SpeechColor color;
    void Play(int, int, int);
};
void SpeechPanel::Play(int group, int id, int flags)
{
    int a;
    char b[256];
    unsigned c;
    if (file)
    {
        speechFiles->Close(file);
        file = 0;
    }
    file = openSpeech(group, id);
    if (!file)
        return;
    voice = speechAudio->Open(file);
    if (voice >= 0 && voice < 31)
        mask |= 1 << voice;
    if (flags)
    {
        speechUI->cursor->Save(1);
        box = new SpeechBox(0, speechUI->screen->Height() - 76, speechUI->screen->Width(), 76, this);
        box->Init();
        box->Style();
        box->Color(color);
        speechText(group, id, b);
        box->Set(b, 0);
        box->Show();
    }
    speechAudio->Play(voice);
    if (flags)
    {
        c = GetTickCount();
        do
        {
            if (GetTickCount() - c >= 88)
            {
                box->Tick(340);
                c = GetTickCount();
            }
            a = speechAudio->Status(voice);
        } while (a && a != 3);
        box->Hide(1);
        delete box;
        box = 0;
        speechUI->cursor->Restore();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x433f0c
inline void Field()
{
    return;
}
struct SpeechColor
{
    char r, g, b;
};
struct SpeechBox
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
    virtual void Tick(int);
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual ~SpeechBox();
    virtual void v40();
    virtual void Show();
    virtual void Hide(int);
    char pad[291], mode;
    SpeechBox(int, int, int, int, void *);
    void Init();
    void Color(SpeechColor);
    void Set(char *, int);
    void Style()
    {
        mode = 3;
        return;
    }
};
struct SpeechScreen
{
    int pad[2], w, h;
    int Width()
    {
        Field();
        return w;
    }
    int Height()
    {
        Field();
        return h;
    }
};
struct SpeechCursor
{
    void Save(int);
    void Restore();
};
struct SpeechUI
{
    char pad[28];
    SpeechScreen *screen;
    char gap[180];
    SpeechCursor *cursor;
};
struct SpeechFiles
{
    void Close(int);
};
struct SpeechAudio
{
    int Open(int);
    void Play(int);
    int Status(int);
};
extern "C"
{
    extern SpeechUI *speechUI;
    extern SpeechFiles *speechFiles;
    extern SpeechAudio *speechAudio;
    int openSpeech(int, int);
    void speechText(int, int, char *);
    __declspec(dllimport) unsigned __stdcall GetTickCount();
}
struct SpeechGame
{
    char pad[4597];
    int file, voice;
    short unused;
    int mask;
    SpeechBox *box;
    SpeechColor color;
    void Play(int, int, int);
};
void SpeechGame::Play(int group, int id, int flags)
{
    int a;
    char b[256];
    unsigned c;
    if (file)
    {
        speechFiles->Close(file);
        file = 0;
    }
    file = openSpeech(group, id);
    if (!file)
        return;
    voice = speechAudio->Open(file);
    if (voice >= 0 && voice < 31)
        mask |= 1 << voice;
    if (flags & 3)
    {
        speechUI->cursor->Save(1);
        box = new SpeechBox(0, speechUI->screen->Height() - 76, speechUI->screen->Width(), 76, this);
        box->Init();
        box->Style();
        box->Color(color);
        speechText(group, id, b);
        box->Set(b, 0);
        box->Show();
    }
    speechAudio->Play(voice);
    if (flags & 1)
    {
        c = GetTickCount();
        do
        {
            if (GetTickCount() - c >= 88)
            {
                box->Tick(340);
                c = GetTickCount();
            }
            a = speechAudio->Status(voice);
        } while (a && a != 3);
        box->Hide(1);
        delete box;
        box = 0;
        speechUI->cursor->Restore();
    }
    else if (flags & 2)
        speechUI->cursor->Restore();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4671b7
inline void Field()
{
    return;
}
struct ColumnRect
{
    int l, t, r, b;
};
struct SaveColumn
{
    int id;
    ColumnRect a, b;
    int offset, style;
};
struct SaveList
{
    char pad[20];
    ColumnRect box;
    char rest[8];
    int style;
    char gap[104];
    int low, high, start, end, other[3], sort, extra, state, more[2], order;
    ColumnRect Bounds()
    {
        return box;
    }
    void Hide();
    int Count();
    void Sort();
    void Choose(int);
    void Text(int, char *);
};
struct SaveWindow
{
    SaveList *Child(int);
};
struct SaveRecord;
typedef void (*SaveCallback)(SaveList *, SaveRecord *, char *);
struct SaveArchive
{
    void Each(SaveList *, SaveCallback);
};
extern "C"
{
    extern char columnName[], columnOrder[];
    extern int columnIndex;
    extern SaveArchive saveArchive;
    void AppendSave(SaveList *, SaveRecord *, char *);
    void setupColumns(SaveWindow *, char *);
}
struct SaveColumns
{
    SaveWindow *win;
    SaveColumn cols[6];
    void Update();
    void Before();
    void Select(char *);
    void Enable(char *);
    void Load();
};
void SaveColumns::Load()
{
    char a[284];
    SaveList *b;
    int c;
    SaveList *d;
    ColumnRect e, f;
    int g, h, i, j;
    for (c = 0; c < 6; c++)
    {
        d = win->Child(cols[c].id);
        e = d->box;
        Field();
        cols[c].a = e;
        f = d->box;
        Field();
        cols[c].b = f;
        Field();
        cols[c].style = d->style;
        d->Hide();
    }
    Field();
    g = cols[2].b.l;
    cols[1].b.r = g;
    Field();
    cols[0].offset = (a + 135) - a;
    cols[1].offset = (a + 16) - a;
    cols[2].offset = (a + 25) - a;
    cols[3].offset = (a + 71) - a;
    cols[4].offset = (a + 84) - a;
    cols[5].offset = (a + 139) - a;
    Update();
    setupColumns(win, columnName);
    b = win->Child(2002);
    b->state = 0;
    Field();
    b->sort = (a + 135) - a;
    Field();
    h = columnOrder[columnIndex];
    b->order = h;
    Field();
    Field();
    i = 1000 - b->low + 1;
    b->high = i;
    Field();
    Field();
    j = 0x45178 - b->start + 16;
    b->end = j;
    Field();
    Before();
    saveArchive.Each(b, AppendSave);
    if (b->Count())
    {
        b->Sort();
        b->Choose(0);
        b->Text(0, a);
        Select(a);
        Enable(a);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x457cd7
inline void Field()
{
    return;
}
struct DiscPrompt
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
    virtual ~DiscPrompt();
    char pad[385];
    DiscPrompt(char *, int);
    int Show();
};
struct DiscPointer
{
    int Level();
    void Set(int);
    void Restore(int, int);
};
struct DiscUI
{
    char pad[212];
    DiscPointer *pointer;
    void Change(int);
    void Enter(int, int);
    void Leave(int, int);
};
struct DiscOptions
{
    char pad[367], choices[16];
    void Save();
    void Choose(int i, char l)
    {
        choices[i] = l;
        return;
    }
};
struct DiscLabels
{
    char *Text(int);
};
struct DiscSource
{
    char letter;
    char pad[29];
};
extern "C"
{
    extern DiscUI *discUI;
    extern DiscOptions *discOptions;
    extern DiscLabels *discLabels;
    extern DiscSource discSources[];
    extern char discID[], discMask[];
    int discNumber(int);
    int discReady(int);
    char lookupDisc(char *);
    void waitDisc(int);
    void cancelDisc();
    void quitDisc();
    void pumpDisc(int);
    int sprintf(char *, const char *, ...);
    __declspec(dllimport) void __stdcall ExitProcess(unsigned);
    char FindDisc(int id, char opt)
    {
        int a, b, c;
        char d, e, f[80], *g, h;
        DiscPrompt *i;
        int j, k;
        char l, m[16];
        e = 0;
        d = 0;
        a = 0;
        c = discNumber(id);
        while (!e)
        {
            h = discSources[c - 1].letter;
            if (discReady(id))
            {
                d = h;
                e = 1;
            }
            else
            {
                if (a)
                {
                    discUI->Change(6);
                    waitDisc(2000);
                    discUI->Change(5);
                    a = 0;
                    continue;
                }
                k = discNumber(id);
                discUI->Enter(0, -1);
                j = discUI->pointer->Level();
                if (j < 1)
                    discUI->pointer->Set(1);
                sprintf(m, discMask, discID, k);
                l = lookupDisc(m);
                if (l)
                {
                    d = l;
                    discSources[k - 1].letter = d;
                    discOptions->Choose(k, l);
                    discOptions->Save();
                    return d;
                }
                g = discLabels->Text(34);
                sprintf(f, g, k, h);
                i = new DiscPrompt(f, opt);
                b = i->Show();
                Field();
                delete i;
                switch (b)
                {
                case 1:
                    a = 1;
                    break;
                case 2:
                    if (opt)
                    {
                        d = 0;
                        e = 1;
                    }
                    break;
                case 2101:
                    cancelDisc();
                    break;
                case 2762:
                    d = 0;
                    e = 1;
                    quitDisc();
                    ExitProcess(-1);
                    break;
                }
                if (j < 1)
                    discUI->pointer->Restore(j, 1);
                discUI->Leave(0, -1);
            }
            if (!e)
                pumpDisc(-1);
        }
        return d;
    }
}
#endif

#if RETAIL_ROUTINE == 0x456a3a
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Expand()
    {
        Rect a;
        a.Set(l - 1, t - 1, r + 1, b + 1);
        return a;
    }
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
            if (vt + 0 < vb)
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
struct HiliteBox;
struct HiliteItem
{
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual char *Text();
    char pad[16];
    Rect box;
    Rect Bounds()
    {
        return box;
    }
};
struct HiliteColor
{
    char r, g, b;
};
struct HiliteSlot
{
    HiliteItem *item;
    int id;
    char flag, gap[2];
};
struct GaugePoint
{
    int x, y;
};
struct HilitePort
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
    virtual int *Color(int *, HiliteColor);
    char pad[72];
    int x, y, pad2, mode;
    int Mode(int value)
    {
        int a = mode;
        mode = value;
        return a;
    }
    void Write(char *, int);
    GaugePoint Move(int h, int v)
    {
        GaugePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = h;
        y = v;
        return a;
    }
    void Outline(int, int, int, int);
};
struct HiliteUI
{
    HilitePort *Begin(int);
    void End();
};
extern "C" HiliteUI *hiliteUI;
struct HiliteBox
{
    char pad[89];
    HiliteColor text;
    char gap[177];
    HiliteColor on, off;
    HiliteSlot slots[20];
    int current;
    int Which(HiliteItem *);
    void Draw(HiliteSlot *);
};
void HiliteBox::Draw(HiliteSlot *slot)
{
    char *a;
    HilitePort *b;
    HiliteItem *c;
    int d;
    HiliteItem *e;
    struct
    {
        int m, l;
        Rect k, j;
        int i, h;
        Rect g;
        int f;
    } f;
    GaugePoint h;
    int i, j;
    GaugePoint n;
    struct
    {
        int left, top, right, bottom;
        Rect outer;
        int tx, ty, px, py;
    } o;
    e = slot->item;
    b = hiliteUI->Begin(0);
    b->RGB(&f.f, 16, 16, 16);
    i = b->mode;
    b->mode = 1;
    Field();
    f.g = e->box;
    Field();
    b->Outline(f.g.l, f.g.t, f.g.r, f.g.b);
    if (current >= 0)
        c = slots[current].item;
    else
        c = 0;
    if (e - 0 == c)
        b->Color(&f.h, on);
    else
        b->Color(&f.i, off);
    j = b->mode;
    b->mode = 0;
    Field();
    f.j = e->box;
    Field();
    o.bottom = f.j.b + 1;
    o.right = f.j.r + 1;
    o.top = f.j.t - 1;
    o.left = f.j.l - 1;
    if (1)
    {
        if (o.left + 0 < o.right)
        {
            o.outer.l = o.left;
            o.outer.r = o.right;
        }
        else
        {
            o.outer.l = o.right;
            o.outer.r = o.left;
        }
        if (o.top + 0 < o.bottom)
        {
            o.outer.t = o.top;
            o.outer.b = o.bottom;
        }
        else
        {
            o.outer.t = o.bottom;
            o.outer.b = o.top;
        }
    }
    else
    {
        o.outer.l = o.left;
        o.outer.r = o.right;
        o.outer.t = o.top;
        o.outer.b = o.bottom;
    }
    Field();
    f.k = o.outer;
    Field();
    b->Outline(f.k.l, f.k.t, f.k.r, f.k.b);
    a = e->Text();
    if (a)
    {
        d = Which(e);
        if (d >= 0)
            d = slots[d].flag;
        if (d == 1)
            b->Color(&f.l, text);
        else
            b->RGB(&f.m, 255, 0, 0);
        Field();
        Field();
        Field();
        Field();
        o.ty = e->box.t + 2;
        o.tx = e->box.l + 10;
        o.py = b->y;
        o.px = b->x;
        n.x = o.px;
        n.y = o.py;
        Field();
        b->x = o.tx;
        b->y = o.ty;
        h = n;
        Field();
        b->Write(a, 0);
    }
    hiliteUI->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40e1c9
inline void Field()
{
    return;
}
struct ChoiceButton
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
    char pad[32];
    int id;
};
extern "C"
{
    extern char choiceFlags[], choiceDirty;
    extern short choiceScore;
    void applyChoice(int);
}
struct ChoiceMenu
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
    char pad[469];
    int picking, pick;
    char more[40];
    int pages, index, unused, selected;
    char gap[12];
    int *items;
    void End(int);
    void Pick();
    void Clear(int);
    void Update(int);
    ChoiceButton *Child(int);
    void Show(int);
    void Select(int *, int *);
    void Reset(int);
    void Erase(int);
    int Previous();
    int Next();
    void Page(int);
    void Click(ChoiceButton *, int);
};
void ChoiceMenu::Click(ChoiceButton *button, int msg)
{
    ChoiceButton *a;
    int b, c, d;
    ChoiceButton *e;
    int f;
    ChoiceButton *g, *h;
    int i;
    d = button->id;
    Field();
    switch (d)
    {
    case 1:
    case 2:
        End(0);
        break;
    case 9:
        v5();
        v43();
        break;
    case 2201:
    case 2202:
    case 2203:
    case 2204:
    case 2205:
    case 2206:
    case 2207:
    case 2208:
    case 2209:
    case 2210:
    case 2211:
    case 2212:
        if (picking)
        {
            pick = d - 2201;
            picking = 0;
            Pick();
        }
        else
        {
            applyChoice(items[index]);
            i = items[index];
            choiceFlags[i] = choiceFlags[i] | 2;
            choiceDirty = 1;
            Field();
            choiceScore = choiceScore - 4;
            choiceDirty = 1;
            Field();
            Clear(1);
            Update(1);
            e = Child(selected + 2201);
            e->v53();
            Show(selected);
            f = index;
            Select(&f, &selected);
        }
        v43();
        break;
    case 2093:
        if (!picking)
        {
            picking = 1;
            Reset(1);
            a = Child(2213);
            a->v53();
            a = Child(2214);
            a->v53();
            v43();
        }
        break;
    case 2213:
        for (b = 2201; b <= 2212; b++)
        {
            g = Child(b);
            g->v53();
        }
        Erase(1);
        c = Previous();
        Page(c);
        if (pages <= 2)
        {
            a = Child(2213);
            a->v53();
        }
        v43();
        break;
    case 2214:
        for (b = 2201; b <= 2212; b++)
        {
            h = Child(b);
            h->v53();
        }
        Erase(1);
        c = Next();
        Page(c);
        a = Child(2213);
        a->v52();
        v43();
        break;
    default:
        break;
    }
    return;
}
#endif
