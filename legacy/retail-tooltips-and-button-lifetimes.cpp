#pragma pack(1)
#if RETAIL_ROUTINE == 0x41dff9
inline void Field()
{
    return;
}
struct HotBar
{
    void Clear();
};
struct HotActions
{
    void F2();
    void F3();
    void F4();
    void F9();
};
extern "C"
{
    extern int hoverLock;
    extern char altD, altF;
    void DismissLock();
}
struct HotView
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Help();
    char pad[176];
    HotActions *actions;
    int gap;
    HotBar *bar;
    void Base(int);
    int Alt();
    void Hide(int);
    void F7();
    void F8();
    void Press(int);
};
void HotView::Press(int key)
{
    Field();
    if (0)
        return;
    Field();
    if (hoverLock)
        DismissLock();
    Base(key);
    if (!Alt())
    {
        switch (key)
        {
        case 112:
            Hide(0);
            bar->Clear();
            Help();
            break;
        case 113:
            Hide(0);
            bar->Clear();
            actions->F2();
            break;
        case 114:
            Hide(0);
            bar->Clear();
            actions->F3();
            break;
        case 115:
            Hide(0);
            bar->Clear();
            actions->F4();
            break;
        case 118:
            F7();
            break;
        case 119:
            F8();
            break;
        case 120:
            Hide(0);
            bar->Clear();
            actions->F9();
            break;
        }
    }
    else
    {
        switch (key)
        {
        case 70:
            altF = 1;
            Field();
            break;
        case 68:
            altD = 1;
            Field();
            break;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4495a4
extern "C"
{
    extern char iniFallback[], iniMissing[];
    int strcmp(char *, char *);
    int iniSpace(int);
    int atoi(char *);
    __declspec(dllimport) int __stdcall GetPrivateProfileStringA(char *, char *, char *, char *, int, char *);
}
extern "C" char ReadIntOption(char *section, char *name, int def, int *out, char *file)
{
    char a[64];
    int b, c;
    char *d;
    b = 0;
    c = 0;
    GetPrivateProfileStringA(section, name, iniFallback, a, 64, file);
    if (!strcmp(iniMissing, a))
    {
        *out = def;
        return 0;
    }
    d = a;
    while (iniSpace(*d))
        d++;
    if (*d == 48 && (d[1] == 120 || d[1] == 88))
    {
        d += 2;
        while (!c)
        {
            switch (*d)
            {
            case 48:
            case 49:
            case 50:
            case 51:
            case 52:
            case 53:
            case 54:
            case 55:
            case 56:
            case 57:
                b = *d - 48 + (b << 4);
                break;
            case 65:
            case 66:
            case 67:
            case 68:
            case 69:
            case 70:
                b = *d - 65 + (b << 4) + 10;
                break;
            case 97:
            case 98:
            case 99:
            case 100:
            case 101:
            case 102:
                b = *d - 97 + (b << 4) + 10;
                break;
            default:
                c = 1;
                break;
            }
            d++;
        }
    }
    else
        b = atoi(d);
    *out = b;
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x43cfd0
inline void Field()
{
    return;
}
struct HintBox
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
    virtual ~HintBox();
    char pad[140];
    HintBox(void *, int, int, int, int, char *);
};
struct HintCursor
{
    void Get(int *, int *);
};
struct HintHost
{
    char pad[212];
    HintCursor *cursor;
    void Stop(int, void *);
};
struct HintText
{
    void Get(int, char *, int);
};
extern "C"
{
    extern HintHost *hintHost;
    extern HintText *hintText;
}
struct HintPanel
{
    char pad[272];
    int id, gap;
    HintBox *box;
    void Clear();
    int Hit(int, int);
    void Base(int);
    void Tick(int);
};
void HintPanel::Tick(int t)
{
    char a[60];
    int b, c;
    if (t == 20)
    {
        Clear();
        hintHost->cursor->Get(&b, &c);
        if (Hit(b, c))
        {
            hintText->Get(3223, a, 60);
            box = new HintBox(this, b - 8, c + 24, b + 16, c + 24, a);
        }
        else if (id != -1)
        {
            hintText->Get(id + 4000, a, 60);
            box = new HintBox(this, b - 8, c + 24, b + 16, c + 24, a);
        }
    }
    else
        Base(t);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x439e33
inline void Field()
{
    return;
}
struct HintBox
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
    virtual ~HintBox();
    char pad[140];
    HintBox(void *, int, int, int, int, char *);
};
struct HintCursor
{
    void Get(int *, int *);
};
struct HintHost
{
    char pad[212];
    HintCursor *cursor;
    void Stop(int, void *);
};
struct HintText
{
    void Get(int, char *, int);
};
extern "C"
{
    extern HintHost *hintHost;
    extern HintText *hintText;
}
struct HintBounds
{
    int pad[6], top, right;
    int Right()
    {
        Field();
        return right;
    }
};
struct HintStrip
{
    char pad[248];
    HintBounds *parent;
    char gap[44];
    int id, active;
    HintBox *box;
    void Base(int);
    void Tick(int);
};
void HintStrip::Tick(int t)
{
    char a[60];
    int b, c;
    if (t == 21)
    {
        hintHost->Stop(21, this);
        active = 0;
        hintHost->cursor->Get(&b, &c);
        hintText->Get(id + 5000, a, 60);
        if (box)
        {
            delete box;
            box = 0;
        }
        Field();
        Field();
        if (parent->top < c + 51 && parent->Right() >= b + 16)
        {
            Field();
            Field();
            b = parent->right - 12;
        }
        box = new HintBox(this, b - 8, c + 24, b + 16, c + 24, a);
    }
    else
        Base(t);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x500803
inline void Field()
{
    return;
}
struct MotionKey
{
    MotionKey()
    {
        Field();
        Field();
        return;
    }
    int tick, n, pad[2];
    int *data;
    char gap[28];
};
struct MotionFile
{
    int pad[4], fd;
};
extern "C"
{
    extern char motionMode[];
    MotionFile *bankOpen(char *, char *);
    int bankLength(int);
    void *bankAlloc(int);
    int bankRead(void *, int, int, MotionFile *);
    int bankClose(MotionFile *);
}
struct MotionData
{
    char pad[168];
    MotionKey *key;
    int *data;
    void Load(char *);
};
void MotionData::Load(char *path)
{
    int *a;
    MotionFile *b;
    int c;
    b = bankOpen(path, motionMode);
    if (!b)
        return;
    c = bankLength(b->fd);
    data = (int *)bankAlloc(c);
    if (!bankRead(data, 1, c, b))
        return;
    a = data;
    key = new MotionKey;
    key->n = *a++;
    key->data = a;
    key->tick = 0;
    bankClose(b);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44eddd
inline void Field()
{
    return;
}
struct RollLabel
{
    char pad[148];
    int height;
};
struct RollDialog
{
    char pad[132];
    RollLabel *label;
    RollDialog();
    ~RollDialog();
};
struct RollCanvas
{
    char pad[104];
    char **font;
};
struct RollHost
{
    RollCanvas *Begin(int);
    void End();
};
struct RollText
{
    int head[4], gap[4];
    char data[1];
};
struct RollPlayer
{
    int active;
    RollText *file;
    char pad[128];
    int pos, mode;
    char *data;
    int from, count, to;
    RollLabel *label;
    char flag;
    int cursor, extra[2], speed;
    void Frame(int);
};
extern "C"
{
    extern RollHost *rollHost;
    extern RollText *rollFile;
    extern RollPlayer rollPlayer;
    extern int rollFrames, rollSpeed;
    void rollFree(void *);
    void LeverDelay(int, int);
}
struct RollScript
{
    int pad[5];
    char *cursor;
    void Run();
};
void RollScript::Run()
{
    RollCanvas *a;
    RollDialog b;
    int c;
    RollText *d, *e;
    RollLabel *g;
    int f;
    cursor += 7;
    Field();
    a = rollHost->Begin(0);
    rollPlayer.file = rollFile;
    rollPlayer.active = 1;
    rollPlayer.data = rollFile->data;
    rollPlayer.count = rollFile->head[3];
    rollPlayer.cursor = 0;
    rollPlayer.speed = rollSpeed;
    rollPlayer.pos = -1;
    rollPlayer.from = 0;
    rollPlayer.to = -1;
    rollPlayer.mode = 1;
    rollPlayer.label = b.label;
    Field();
    Field();
    f = (*a->font)[9] + 2;
    g = b.label;
    g->height = f;
    Field();
    rollPlayer.flag = 0;
    rollHost->End();
    for (c = 0; c <= rollFrames; c++)
    {
        rollPlayer.Frame(c);
        LeverDelay(100, 1);
    }
    LeverDelay(9000, 3);
    d = rollFile;
    e = d;
    rollFree(e);
    rollFile = 0;
}
#endif

#if RETAIL_ROUTINE == 0x4960ab
inline void Field()
{
    return;
}
struct EntryPanel;
struct EntryBox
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
    virtual void Clear();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void Set(char *, int);
    char pad[132];
    int limit;
    void Fill(char *, int);
};
struct EntryData
{
    int pad[2];
    EntryData(EntryBox *);
};
extern "C"
{
    extern char panelCaption[], *noteBlank, *noteStatus;
    void SetEntryTitle(EntryPanel *, char *);
}
struct EntryPanel
{
    char pad[257];
    EntryBox *list;
    EntryData *info;
    EntryBox *edit, *label, *button;
    int state;
    EntryBox *Child(int);
    void Init();
};
inline void Limit(EntryBox *a)
{
    a->limit = 80;
    return;
}
void EntryPanel::Init()
{
    SetEntryTitle(this, panelCaption);
    list = Child(2036);
    info = new EntryData(list);
    button = Child(2039);
    button->Clear();
    edit = Child(2035);
    Limit(edit);
    edit->Fill(noteBlank, 1);
    edit->Clear();
    label = Child(2038);
    Field();
    if (0)
    {
        state = 0;
        label->Set(noteBlank, 0);
    }
    else
    {
        state = 2;
        label->Set(noteStatus, 0);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40d890
inline void Field()
{
    return;
}
struct SkillDialog
{
    char pad[553];
    int failed;
    char tail[3];
    SkillDialog();
    ~SkillDialog();
    void Open();
};
struct SkillWindow
{
    int Ask(char *, char *, int);
};
struct SkillHost
{
    int unused;
    SkillWindow *window;
};
struct SkillConfig
{
    char gap[285];
    int enabled;
};
struct SkillProfile
{
    void Save();
};
struct SkillText
{
    void Get(int, char *, int);
};
extern "C"
{
    extern SkillHost *skillHost;
    extern SkillText *skillText;
    extern SkillConfig *skillConfig;
    extern SkillProfile skillProfile;
    extern char savedSkill, prevSkill;
    extern int skillBusy;
}
inline void Enable(SkillConfig *d)
{
    d->enabled = 1;
    return;
}
extern "C" int SkillPrompt()
{
    char a[80], b[400];
    SkillDialog c;
    skillBusy = 1;
    Field();
    Field();
    if (savedSkill == 1)
    {
        skillText->Get(84, a, 80);
        skillText->Get(86, b, 400);
        Field();
        if (skillHost->window->Ask(b, a, 4) == 6)
        {
            savedSkill = 0;
            Field();
            prevSkill = 0;
            Field();
            skillProfile.Save();
            Enable(skillConfig);
        }
        else
            return 0;
    }
    Field();
    if (!skillConfig->enabled)
    {
        skillText->Get(84, a, 80);
        skillText->Get(85, b, 400);
        Field();
        skillHost->window->Ask(b, a, 2);
        return 0;
    }
    if (c.failed)
        return 0;
    c.Open();
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x4450c0
inline void Field()
{
    return;
}
struct HintFont
{
    char *metrics;
    int Width(char *);
};
struct HintScreen
{
    int pad[2], w, h, gap[22];
    HintFont *font;
};
struct ScreenHost
{
    int pad[7];
    HintScreen *screen;
};
extern "C" ScreenHost *screenHost;
struct HintBoundsRect
{
    int l, t, r, b;
    HintBoundsRect()
    {
        l = t = r = b = 0;
        return;
    }
};
struct BoxWindow
{
    virtual ~BoxWindow();
    int pad[2], style, unused;
    HintBoundsRect rect;
    int other;
    char *text;
    char gap[92];
    void Build(char *, int, int, int, int, void *, int, int);
    BoxWindow(void *p, char *s)
    {
        style = 0;
        Build(s, 1, 1, 1, 1, p, -1, 128);
        return;
    }
    void Move(int, int);
    void Resize(int, int, int);
    void Raise();
    void Show();
};
struct HintBox : BoxWindow
{
    int x, y;
    virtual ~HintBox();
    HintBox(void *, int, int, int, int, char *);
};
HintBox::HintBox(void *p, int left, int top, int right, int bottom, char *s) : BoxWindow(p, s)
{
    int a, b;
    HintScreen *c;
    Field();
    c = screenHost->screen;
    Field();
    Field();
    a = c->font->Width(text) + 8;
    Field();
    Field();
    b = c->font->metrics[9] + 8;
    x = right;
    y = bottom;
    Field();
    if (x + a > c->w)
    {
        if (left - 0 < a)
        {
            x = 0;
            y = bottom;
        }
        else
            x = left - a;
    }
    Field();
    if (y + b > c->h)
        y = top - b;
    Move(x, y);
    Resize(x + a, y + b, 1);
    Raise();
    Show();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47dc40
inline void Field()
{
    return;
}
struct HintFont
{
    char *metrics;
    int Width(char *);
};
struct HintScreen
{
    int pad[2], w, h, gap[22];
    HintFont *font;
};
struct ScreenHost
{
    int pad[7];
    HintScreen *screen;
};
extern "C" ScreenHost *screenHost;
struct HintBoundsRect
{
    int l, t, r, b;
    HintBoundsRect()
    {
        l = t = r = b = 0;
        return;
    }
};
struct BoxWindow
{
    virtual ~BoxWindow();
    int pad[2], style, unused;
    HintBoundsRect rect;
    int other;
    char *text;
    int flags;
    char gap[84];
    void Create(int, int, int, int, BoxWindow *, int, int);
    BoxWindow(BoxWindow *p, int id, int x, int y)
    {
        style = 0;
        Create(x, y, -1, -1, p, id, 0);
        return;
    }
    int Left()
    {
        Field();
        return rect.l;
    }
    int Top()
    {
        Field();
        return rect.t;
    }
    void SetFlag(int b)
    {
        flags = b;
        return;
    }
    void Move(int, int);
    void Resize(int, int, int);
    void Raise();
    void Show();
};
struct ButtonMask
{
    char pad[80];
    ButtonMask(int);
};
extern "C" HintScreen *ReadButton(int, int);
struct RoomArtButton : BoxWindow
{
    int ready, state;
    HintScreen *img;
    int type, x, y, count;
    char flag;
    ButtonMask *mask;
    virtual ~RoomArtButton();
    RoomArtButton(BoxWindow *, int, int, int, int, int, int);
};
RoomArtButton::RoomArtButton(BoxWindow *p, int id, int kind, int px, int py, int image, int hit)
    : BoxWindow(p, id, p->Left() + px, p->Top() + py)
{
    ready = 0;
    count = 1;
    type = kind;
    img = ReadButton(0, image);
    if (!img)
        return;
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    Resize(rect.l - 0 + img->w - 1, rect.t - 0 + img->h - 1, 1);
    state = 0;
    mask = 0;
    if (hit)
        mask = new ButtonMask(hit);
    flag = 0;
    ready = 1;
    Field();
    SetFlag(flags | 128);
}
#endif

#if RETAIL_ROUTINE == 0x47de8f
inline void Field()
{
    return;
}
struct HintFont
{
    char *metrics;
    int Width(char *);
};
struct HintScreen
{
    int pad[2], w, h, gap[22];
    HintFont *font;
};
struct ScreenHost
{
    int pad[7];
    HintScreen *screen;
};
extern "C" ScreenHost *screenHost;
struct HintBoundsRect
{
    int l, t, r, b;
    HintBoundsRect()
    {
        l = t = r = b = 0;
        return;
    }
};
struct BoxWindow
{
    virtual ~BoxWindow();
    int pad[2], style, unused;
    HintBoundsRect rect;
    int other;
    char *text;
    int flags;
    char gap[84];
    void Create(int, int, int, int, BoxWindow *, int, int);
    BoxWindow(BoxWindow *p, int id, int x, int y)
    {
        style = 0;
        Create(x, y, -1, -1, p, id, 0);
        return;
    }
    int Left()
    {
        Field();
        return rect.l;
    }
    int Top()
    {
        Field();
        return rect.t;
    }
    void SetFlag(int b)
    {
        flags = b;
        return;
    }
    void Move(int, int);
    void Resize(int, int, int);
    void Raise();
    void Show();
};
struct ButtonMask
{
    char pad[80];
    ButtonMask(int);
};
extern "C" HintScreen *ReadButton(int, int);
struct StripRoomArtButton : BoxWindow
{
    int ready, state;
    HintScreen *img;
    int type, x, y, count;
    char flag;
    ButtonMask *mask;
    virtual ~StripRoomArtButton();
    StripRoomArtButton(BoxWindow *, int, int, int, int, int, int);
};
StripRoomArtButton::StripRoomArtButton(BoxWindow *p, int id, int px, int py, int image, int num, int hit)
    : BoxWindow(p, id, p->Left() + px, p->Top() + py)
{
    int a;
    ready = 0;
    x = px;
    y = py;
    count = num;
    type = 0;
    img = ReadButton(0, image);
    if (!img)
        return;
    Field();
    a = img->h / num;
    Field();
    Field();
    Field();
    Field();
    Field();
    Resize(rect.l - 0 + img->w - 1, rect.t + a - 1, 1);
    state = 0;
    if (hit)
        mask = new ButtonMask(hit);
    else
        mask = 0;
    flag = 0;
    ready = 1;
    Field();
    SetFlag(flags | 128);
}
#endif
