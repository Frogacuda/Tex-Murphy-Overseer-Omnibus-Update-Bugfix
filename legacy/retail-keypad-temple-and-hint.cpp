#pragma pack(1)
#if RETAIL_ROUTINE == 0x451dc1
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
class Resource32
{
  public:
    void GetString(int, char *, int);
};
struct ClueDef
{
    int label, clue;
};
extern "C"
{
    extern ClueDef cluePuzzleDefs[];
    extern Resource32 *puzzleResources;
}
struct Screen
{
    char pad[100];
    int color;
    void Color(int c)
    {
        color = c;
        return;
    }
};
class PuzzlePanel
{
  public:
    char pad[0xfd];
    Screen *surface;
    char more[0x91];
    int color;
    char extra[0x340];
    unsigned char failed;
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
};
struct Bounds
{
    int l, t, r, b;
    Bounds()
    {
        l = t = r = b = 0;
        return;
    }
};
class CluePuzzle : public PuzzlePanel
{
    char before[0x7a8];
    int item, mode, a, b, c, clue, d;
    unsigned char hasLabel;
    Bounds box;
    int start, x, y;
    char label[20];
    int state[5];
    char done;
    int time, selected;

  public:
    CluePuzzle(int, int);
    void RefreshClue();
};
CluePuzzle::CluePuzzle(int id, int m) : PuzzlePanel(9)
{
    item = id;
    mode = m;
    if (failed)
        return;
    surface->Color(color);
    a = 0;
    c = 0;
    time = 0;
    clue = cluePuzzleDefs[item].clue;
    if (clue != -1)
        RefreshClue();
    int n = cluePuzzleDefs[item].label;
    if (n >= 0)
    {
        puzzleResources->GetString(n, label, 20);
        hasLabel = 1;
    }
    else
        hasLabel = 0;
    memset(state, 0, sizeof(state));
    x = 0;
    y = 0;
    start = 0;
    done = 0;
    selected = -1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x415620
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
class PuzzlePanel
{
  public:
    char fields[0x4d7];
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
    void PlayResource(char *, char *, int, int);
};
struct KeypadDef
{
    short values[8];
};
extern "C"
{
    extern KeypadDef keypadDefs[];
    extern char keypadLib[], keypadSound[];
}
class KeypadKey
{
    char fields[80];

  public:
    KeypadKey(KeypadDef *);
    void Place(int, int);
};
class KeypadPuzzle : public PuzzlePanel
{
    int mode, count, state;
    char digits[21];
    KeypadKey *keys[6];

  public:
    KeypadPuzzle(int);
};
KeypadPuzzle::KeypadPuzzle(int m) : PuzzlePanel(m + 10)
{
    struct
    {
        int i;
        int counts[3];
        KeypadDef *p;
    } f;
    f.counts[0] = 4;
    f.counts[1] = 5;
    f.counts[2] = 6;
    mode = m;
    count = f.counts[mode];
    f.p = keypadDefs;
    for (f.i = 0; f.i < count; ++f.i)
    {
        keys[f.i] = new KeypadKey(f.p);
        keys[f.i]->Place(0, 0);
        ++f.p;
    }
    state = 0;
    memset(digits, 0, sizeof(digits));
    PlayResource(keypadLib, keypadSound, 6, 0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4738d0
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
class AAFont;
class Resource32
{
  public:
    AAFont *GetAAFont(char *, char *);
};
struct DialProfile
{
    int Flag(int);
};
extern "C"
{
    extern DialProfile letterDialProfile;
    extern unsigned char dialSolved;
    extern char letterDialFontLib[], letterDialFontFile[];
    extern Resource32 *puzzleResources;
}
inline void Solved()
{
    dialSolved = 1;
    return;
}
class DialControl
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
    virtual ~DialControl();
};
class PuzzlePanel
{
  public:
    char pad[0x1b5];
    DialControl *control;
    int unused, offset;
    char more[0x316];
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
};
class LetterDial : public PuzzlePanel
{
    char digits[6];
    AAFont *font;
    int mode, selection, active;

  public:
    LetterDial(int);
};
LetterDial::LetterDial(int m) : PuzzlePanel(m + 4)
{
    mode = m;
    selection = 0;
    active = 0;
    memset(digits, 32, 6);
    digits[5] = 0;
    if (!m)
        offset += 2;
    if (letterDialProfile.Flag(4) || letterDialProfile.Flag(5))
    {
        if (control)
        {
            delete control;
            control = 0;
        }
        Solved();
    }
    font = puzzleResources->GetAAFont(letterDialFontLib, letterDialFontFile);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x496e50
class BoardCanvas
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
    virtual ~BoardCanvas();
    void PaintImage(int, int, BoardCanvas *);
};
extern "C"
{
    extern char templeImageLib[], templeImageFile[];
    BoardCanvas *loadTempleImage(char *, char *);
    extern unsigned char dialSolved;
}
inline void Solved()
{
    dialSolved = 1;
    return;
}
class GameBoard
{
  public:
    char pad[0xfd];
    BoardCanvas *front, *back;
    char phase[0xfab];
    int *saveData;
    char fields[0x152];
    unsigned char failed;
    GameBoard(int);
    virtual ~GameBoard();
};
class TempleBoard : public GameBoard
{
    int bits;

  public:
    TempleBoard();
    void ShowPiece(int, int);
};
TempleBoard::TempleBoard() : GameBoard(4)
{
    struct
    {
        BoardCanvas *image;
        int i;
        int *p;
    } f;
    f.image = loadTempleImage(templeImageLib, templeImageFile);
    if (!f.image)
    {
        failed = 1;
        return;
    }
    front->PaintImage(460, 147, f.image);
    back->PaintImage(460, 147, f.image);
    f.p = saveData;
    bits = *f.p;
    if (bits == 1023)
        Solved();
    for (f.i = 0; f.i < 10; ++f.i)
        if (*(&bits + 0) & (1 << f.i))
            ShowPiece(f.i, 0);
    delete f.image;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x446a84
class AAFont;
class Canvas;
class Resource32;
class Window
{
  public:
    virtual void v();
};
class Dialog : public Window
{
  public:
    char fields[0xfd];
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    void Customize(Canvas *, int, AAFont *, int, int, int, int, int, int);
};
struct PanelResource
{
    char data[0xb9];
    PanelResource();
    ~PanelResource();
};
struct CenterBox
{
    int l, t, r, b;
    CenterBox()
    {
        l = t = r = b = 0;
        return;
    }
};
struct CenterDisplay
{
    char pre[8];
    int width;
};
struct CenterWindows
{
    char pre[28];
    CenterDisplay *display;
};
extern "C"
{
    extern CenterWindows *centerWindows;
    extern AAFont *menuDefaultFont;
}
inline void Field()
{
    return;
}
class CenteredResourceDialog : public Dialog
{
    AAFont *font;
    int active;
    char pad[128];
    int a, b, c, d;
    PanelResource resource;
    int selection;
    char more[28];
    int x, y;
    char flag;
    int pos;
    CenterBox frame;
    int vals[2];
    CenterBox bounds;

  public:
    CenteredResourceDialog();
};
CenteredResourceDialog::CenteredResourceDialog() : Dialog(1006, 0, 0)
{
    font = menuDefaultFont;
    a = 0;
    b = 0;
    c = 0;
    pos = 0;
    active = 0;
    selection = -1;
    Field();
    Field();
    if (centerWindows->display->width == 800)
    {
        x = 80;
        y = 60;
    }
    else
    {
        x = 0;
        y = 0;
    }
    Customize(0, 0, font, 8, 16, 0, 0, 640, 480);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4892f0
class AAFont;
class Font;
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
    char space1[8];
    AAFont *font;
    char space2[0x68];
    Shade key;
    void SetRasterMode(int, int);
    void Image(int, int, Canvas *);
    void SetFont(AAFont *v)
    {
        font = v;
        return;
    }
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
class Resource32
{
  public:
    Font *GetFont(int);
    AAFont *GetAAFont(char *, char *);
};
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
extern "C"
{
    extern Resource32 *puzzleResources;
    Canvas *loadPanelImage(char *, char *);
}
extern "C"
{
    extern char alphabetLib[], alphabetFile[], alphabetFontLib[], alphabetFontFile[];
    void *memset(void *, int, unsigned);
}
#pragma intrinsic(memset)
class PuzzlePanel : public Dialog
{
  public:
    char ext[0x3d9];
    unsigned char failed;
    PuzzlePanel(unsigned);
    virtual ~PuzzlePanel();
};
class AlphabetPuzzle : public PuzzlePanel
{
    Canvas *image;
    AAFont *font;
    AlphabetPuzzle *self;
    int state;
    char letters[21];
    int a, b, c, d, e, f, g;

  public:
    AlphabetPuzzle();
};
AlphabetPuzzle::AlphabetPuzzle() : PuzzlePanel(8)
{
    self = this;
    flags = 0;
    image = loadPanelImage(alphabetLib, alphabetFile);
    if (!image)
    {
        failed = 1;
        return;
    }
    image->Enable();
    image->SetKey(image->Key(252, 0, 252));
    font = puzzleResources->GetAAFont(alphabetFontLib, alphabetFontFile);
    Customize(image, 0, font, 8, 16, 0, 0, 640, 480);
    state = 0;
    memset(letters, 0, sizeof(letters));
    a = 0;
    b = 15;
    c = 8;
    d = 3;
    e = 20;
    f = 32;
    g = 45;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40daa5
class AAFont;
class Font;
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
    char space1[8];
    AAFont *font;
    char space2[0x68];
    Shade key;
    void SetRasterMode(int, int);
    void Image(int, int, Canvas *);
    void SetFont(AAFont *v)
    {
        font = v;
        return;
    }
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
class Resource32
{
  public:
    Font *GetFont(int);
    AAFont *GetAAFont(char *, char *);
};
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
extern "C"
{
    extern Resource32 *puzzleResources;
    Canvas *loadPanelImage(char *, char *);
}
extern "C"
{
    extern char hintLib[], hintFile[], hintOverlayLib[], hintOverlayFile[];
    extern short hintBalance;
    extern unsigned char hintChanged;
}
inline void Changed()
{
    hintChanged = 1;
    return;
}
class HintPanel : public Dialog
{
    Canvas *image, *overlay;
    AAFont *font;
    char ext[0x11c];
    int failed;

  public:
    HintPanel();
};
HintPanel::HintPanel() : Dialog(1032, 0, 0)
{
    failed = 0;
    overlay = 0;
    image = loadPanelImage(hintLib, hintFile);
    if (!image)
    {
        failed = 1;
        return;
    }
    overlay = loadPanelImage(hintOverlayLib, hintOverlayFile);
    if (!overlay)
    {
        failed = 1;
        return;
    }
    image->Enable();
    image->SetKey(image->Key(252, 0, 252));
    overlay->Enable();
    overlay->SetKey(overlay->Key(252, 0, 252));
    hintBalance = hintBalance - 1;
    Changed();
    Customize(image, 0, 0, 8, 16, 0, 0, 640, 480);
    font = menuDefaultFont;
    image->SetFont(font);
    return;
}
#endif
