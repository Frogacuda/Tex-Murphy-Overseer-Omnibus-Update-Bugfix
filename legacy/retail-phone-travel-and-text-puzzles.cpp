#pragma pack(1)
#if RETAIL_ROUTINE == 0x454680
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)
class AAFont;
class Resource32
{
  public:
    AAFont *GetAAFont(char *, char *);
    void GetString(int, char *, int);
};
extern "C"
{
    extern Resource32 *puzzleResources;
    extern AAFont *puzzleDefaultFont;
    extern char fontLibName[], fontFileName[];
}
class PuzzlePanel
{
  public:
    char pad[0xd5];
    AAFont *font;
    char more[0xe4];
    int offset;
    char end[0x316];
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
};
class TextPuzzle : public PuzzlePanel
{
    char label[26], choices[5][26], pad2[0x82];
    int a, b, c;
    AAFont *titleFont;
    char done;

  public:
    TextPuzzle(int);
};
TextPuzzle::TextPuzzle(int mode) : PuzzlePanel(mode + 15)
{
    a = -1;
    b = -1;
    done = 0;
    titleFont = puzzleResources->GetAAFont(fontLibName, fontFileName);
    font = puzzleDefaultFont;
    memset(choices, 0, sizeof(choices));
    for (int i = 0; i < 5; ++i)
        puzzleResources->GetString(i + 640, choices[i], 26);
    if (mode == 0)
        offset += 2;
    puzzleResources->GetString(645, label, 26);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x474bf0
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)
struct DialCanvas
{
    char pad[100];
    int color;
};
struct DialWindows
{
    char pad[28];
    DialCanvas *canvas;
};
extern "C" DialWindows *dialWindows;
inline void Field()
{
    return;
}
class PuzzlePanel
{
  public:
    char prefix[0x192];
    int color;
    char more[0x341];
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
};
class DialPuzzle : public PuzzlePanel
{
    int state;
    char digits[21];
    int active, limit, index, start, count, max, mode, pick, width, height;
    DialPuzzle *self;

  public:
    DialPuzzle(int, unsigned);
};
DialPuzzle::DialPuzzle(int m, unsigned id) : PuzzlePanel(id)
{
    struct
    {
        int c;
        DialCanvas *cv;
    } f;
    mode = m;
    self = this;
    active = 0;
    state = 0;
    memset(digits, 0, sizeof(digits));
    switch (m)
    {
    case 0:
        start = 0;
        limit = 10;
        break;
    case 1:
        start = 5;
        limit = 9;
        break;
    }
    index = 0;
    count = 0;
    max = 10;
    pick = -1;
    width = 32;
    height = 45;
    Field();
    f.cv = dialWindows->canvas;
    f.c = color;
    f.cv->color = f.c;
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x422770
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern "C"
{
    extern char phoneLibrary[], phoneTrack[];
    void *memchr(const void *, int, unsigned);
}
#pragma function(memchr)
class PuzzlePanel
{
  public:
    char pad[0x10d];
    char name[40];
    char more[0x3a2];
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
    void PlayResource(char *, char *, int, int);
};
class PhonePuzzle : public PuzzlePanel
{
    int state;
    char digits[13];
    int option, active;
    char *first, *last;
    int cursor, limit, index, step, count, base, gap[2], flag;
    char extra[7];
    int timeout;

  public:
    PhonePuzzle(int);
};
PhonePuzzle::PhonePuzzle(int m) : PuzzlePanel(1)
{
    option = m;
    cursor = 0;
    state = 0;
    memset(digits, 0, sizeof(digits));
    limit = 11;
    index = 0;
    step = 2;
    count = 0;
    base = 10;
    flag = 0;
    timeout = 0;
    char *p = (char *)memchr(name, 32, 40);
    if (p)
    {
        *p++ = 0;
        last = p;
    }
    else
        last = name;
    first = name;
    active = 1;
    PlayResource(phoneLibrary, phoneTrack, 13, 0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x491891
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)
class AAFont;
class Resource32
{
  public:
    void GetString(int, char *, int);
};
extern "C"
{
    extern char invalidPhrase[];
    extern Resource32 *puzzleResources;
    extern AAFont *puzzleDefaultFont;
    int strncmp(const char *, const char *, unsigned);
    unsigned strlen(const char *);
}
#pragma intrinsic(strlen)
class PuzzlePanel
{
  public:
    char pad[0x196];
    AAFont *font;
    char more[0x33d];
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
};
class PhrasePuzzle : public PuzzlePanel
{
    int selection;
    char text[106], extra[106];
    int lines, a, b, c, lengths[5], active;
    char done;

  public:
    PhrasePuzzle();
};
PhrasePuzzle::PhrasePuzzle() : PuzzlePanel(14)
{
    struct
    {
        int len, i;
        char *p;
    } f;
    selection = 0;
    done = 0;
    f.p = text;
    memset(text, 32, sizeof(text));
    lines = -1;
    for (f.i = 0; f.i < 5; ++f.i)
    {
        puzzleResources->GetString(f.i + 630, f.p, 21);
        if (!strncmp(f.p, invalidPhrase, 7))
            break;
        f.len = strlen(f.p);
        lengths[f.i] = f.len;
        f.p[f.len] = 32;
        f.p += 21;
        ++lines;
    }
    *f.p = 0;
    a = 0;
    b = 0;
    c = 0;
    active = 1;
    font = puzzleDefaultFont;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47ac6e
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
class Resource32;
class Window
{
  public:
    virtual void v();
    void SetRestore();
};
class Dialog : public Window
{
    char fields[0xfd];

  public:
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
};
struct PanelBox
{
    int l, t, r, b;
    PanelBox()
    {
        l = t = r = b = 0;
        return;
    }
};
struct GridCell
{
    int data[4];
    GridCell();
};
class GridDialog : public Dialog
{
    PanelBox box;
    int extra[2];
    int x[4], y[4], state[4];
    GridCell cells[4], saved[4];
    char pad[24];
    int a, b;

  public:
    GridDialog(Window *);
};
GridDialog::GridDialog(Window *w) : Dialog(1018, 0, w)
{
    int row = 0, column = 0;
    memset(x, 0, sizeof(x));
    memset(y, 0, sizeof(y));
    memset(state, 0, sizeof(state));
    a = 0;
    b = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4271c2
extern "C"
{
    extern char gearSoundLib[], gearSoundFile[];
    void *__cdecl memset(void *, int, unsigned int);
}
#pragma intrinsic(memset)
class PuzzlePanel
{
  public:
    char fields[0x4d7];
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
    void PlayResource(char *, char *, int, int);
};
class Resource32
{
  public:
    void GetString(int, char *, int);
};
extern "C"
{
    extern Resource32 *puzzleResources;
    extern short travelChoiceLeft[], travelChoiceIcon[];
    extern char travelChoiceLibrary[], travelChoiceSound[];
}
struct TravelChoice
{
    int id, l, t, r, b, icon, y, flags;
    TravelChoice();
    void Left(int v)
    {
        l = v;
        return;
    }
    void Top(int v)
    {
        t = v;
        return;
    }
    void Right(int v)
    {
        r = v;
        return;
    }
    void Bottom(int v)
    {
        b = v;
        return;
    }
};
class TravelPuzzle : public PuzzlePanel
{
    TravelChoice choices[3];
    char done;
    char pad[16];
    char yes[10], no[10];

  public:
    TravelPuzzle();
};
TravelPuzzle::TravelPuzzle() : PuzzlePanel(17)
{
    struct
    {
        int i, left;
        TravelChoice *p;
    } f;
    puzzleResources->GetString(74, yes, 10);
    puzzleResources->GetString(75, no, 10);
    memset(choices, 0, sizeof(choices));
    f.p = choices;
    for (f.i = 0; f.i < 3; ++f.i)
    {
        f.left = travelChoiceLeft[f.i];
        f.p->Left(f.left);
        f.p->Top(170);
        f.p->Right(f.left + 139);
        f.p->Bottom(308);
        f.p->icon = travelChoiceIcon[f.i];
        f.p->y = 329;
        f.p->flags = 0;
        ++f.p;
    }
    PlayResource(travelChoiceLibrary, travelChoiceSound, 1, 0);
    done = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47f3c4
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
class Resource32;
class Window
{
  public:
    virtual void v();
    void SetRestore();
};
class Dialog : public Window
{
    char fields[0xfd];

  public:
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
};
struct PanelBox
{
    int l, t, r, b;
    PanelBox()
    {
        l = t = r = b = 0;
        return;
    }
};
struct DialogColor
{
    int rgb;
};
struct ColorTriple
{
    unsigned char r, g, b;
};
class CaptionPanel : public Dialog
{
    int color;
    int pad;
    char label[128], desc[128];
    ColorTriple colors[3];
    PanelBox box;

  public:
    CaptionPanel(int, int, char *, char *);
};
CaptionPanel::CaptionPanel(int id, int c, char *l, char *d) : Dialog(1020, 0, 0)
{
    memcpy(&color, &c, 4);
    label[0] = 0;
    if (l)
        strcpy(label, l);
    desc[0] = 0;
    if (d)
        strcpy(desc, d);
    colors[0].b = 254;
    colors[0].g = 200;
    colors[0].r = 37;
    colors[1].b = 254;
    colors[1].g = 221;
    colors[1].r = 122;
    colors[2].b = 235;
    colors[2].g = 176;
    colors[2].r = 1;
    SetRestore();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x402600
struct Shade
{
    unsigned value;
};
class Canvas
{
  public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual Shade Key(int, int, int);
    char pre[8];
    int height;
    char pad[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    char space[0x74];
    Shade key;
    void SetRasterMode(int, int);
    void Image(int, int, Canvas *);
    void SetKey(Shade v)
    {
        key = v;
        return;
    }
    int Enable()
    {
        int old = keyed;
        keyed = 1;
        SetRasterMode(mode, -1);
        return old;
    }
};
class AAFont;
class Resource32;
class Window
{
  public:
    virtual void v();
    char pad[8];
    int flags;
};
class Dialog : public Window
{
  public:
    char fields[0xf1];
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    void Customize(Canvas *, int, AAFont *, int, int, int, int, int, int);
};
extern "C" AAFont *menuDefaultFont;
class ImageMenu : public Dialog
{
    Canvas *surface;
    AAFont *font;
    int item;

  public:
    ImageMenu(int id, Canvas *s, int dialogId);
};
ImageMenu::ImageMenu(int id, Canvas *s, int dialogId) : Dialog(dialogId, 0, 0)
{
    item = id;
    font = menuDefaultFont;
    flags = 0;
    surface = s;
    surface->SetKey(surface->Key(252, 0, 252));
    surface->Enable();
    Customize(surface, 0, font, 8, 16, 0, 0, 640, 480);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x476ab0
struct Shade
{
    unsigned value;
};
class Canvas
{
  public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual Shade Key(int, int, int);
    char pre[8];
    int height;
    char pad[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    char space[0x74];
    Shade key;
    void SetRasterMode(int, int);
    void Image(int, int, Canvas *);
    void SetKey(Shade v)
    {
        key = v;
        return;
    }
    int Enable()
    {
        int old = keyed;
        keyed = 1;
        SetRasterMode(mode, -1);
        return old;
    }
};
class AAFont;
class Resource32;
class Window
{
  public:
    virtual void v();
    char pad[8];
    int flags;
};
class Dialog : public Window
{
  public:
    char fields[0xf1];
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    void Customize(Canvas *, int, AAFont *, int, int, int, int, int, int);
};
extern "C" AAFont *menuDefaultFont;
class ProfileMenu : public Dialog
{
    Canvas *surface;
    AAFont *font;
    int item;

  public:
    ProfileMenu(int id, Canvas *s);
};
ProfileMenu::ProfileMenu(int id, Canvas *s) : Dialog(1025, 0, 0)
{
    item = id;
    font = menuDefaultFont;
    flags = 0;
    surface = s;
    surface->SetKey(surface->Key(252, 0, 252));
    surface->Enable();
    Customize(surface, 0, font, 8, 16, 0, 0, 640, 480);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x455da0
struct Shade
{
    unsigned value;
};
class Canvas
{
  public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual Shade Key(int, int, int);
    char pre[8];
    int height;
    char pad[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    char space[0x74];
    Shade key;
    void SetRasterMode(int, int);
    void Image(int, int, Canvas *);
    void SetKey(Shade v)
    {
        key = v;
        return;
    }
    int Enable()
    {
        int old = keyed;
        keyed = 1;
        SetRasterMode(mode, -1);
        return old;
    }
};
class AAFont;
class Resource32;
class Window
{
  public:
    virtual void v();
    char pad[8];
    int flags;
};
class Dialog : public Window
{
  public:
    char fields[0xf1];
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    void Customize(Canvas *, int, AAFont *, int, int, int, int, int, int);
};
extern "C" AAFont *menuDefaultFont;
class PaletteMenu : public Dialog
{
    int item;
    Canvas *surface;
    AAFont *font;
    unsigned char colors[6];
    char pad2[0xdc];
    int selected;

  public:
    PaletteMenu(int id, Canvas *s);
};
PaletteMenu::PaletteMenu(int id, Canvas *s) : Dialog(1024, 0, 0)
{
    item = id;
    font = menuDefaultFont;
    selected = -1;
    flags = 0;
    surface = s;
    surface->SetKey(surface->Key(252, 0, 252));
    surface->Enable();
    colors[2] = 255;
    colors[1] = 255;
    colors[0] = 255;
    colors[5] = 48;
    colors[4] = 48;
    colors[3] = 72;
    Customize(surface, 0, font, 8, 16, 0, 0, 640, 480);
    return;
}
#endif
