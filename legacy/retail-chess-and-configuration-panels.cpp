#pragma pack(1)
#if RETAIL_ROUTINE == 0x40be50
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
struct ThumbImage
{
    char pad[16];
    int depth;
};
struct ThumbGraphics
{
    char pad[28];
    ThumbImage *screen;
};
struct ThumbLoader
{
    char data[48];
    ThumbLoader(char *, char *, int);
    ~ThumbLoader();
    ThumbImage *Load(int, int);
};
extern "C"
{
    extern ThumbGraphics *thumbGraphics;
    extern char cfgTextureName[], cfgTextureLib[];
}
inline void Field()
{
    return;
}
extern "C"
{
    extern char ConfigIconsFormat[], ConfigIconsLib[];
    int sprintf(char *, const char *, ...);
    void *memset(void *, int, unsigned);
}
#pragma intrinsic(memset)
class ConfigIcons : public Dialog
{
    int mode, state;
    ThumbImage *images[4];

  public:
    ConfigIcons(int, Canvas *);
};
ConfigIcons::ConfigIcons(int id, Canvas *s) : Dialog(1047, 0, 0)
{
    struct
    {
        int i;
        ThumbLoader *loader;
        char name[80];
    } f;
    mode = id;
    flags = 0;
    s->SetKey(s->Key(252, 0, 252));
    s->Enable();
    state = 0;
    memset(images, 0, sizeof(images));
    for (f.i = 0; f.i < 4; ++f.i)
    {
        sprintf(f.name, ConfigIconsFormat, f.i + 1);
        f.loader = new ThumbLoader(ConfigIconsLib, f.name, 0);
        Field();
        Field();
        images[f.i] = f.loader->Load(2, thumbGraphics->screen->depth);
        delete f.loader;
    }
    Customize(s, 0, menuDefaultFont, 8, 16, 0, 0, 640, 480);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x493370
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
struct ThumbImage
{
    char pad[16];
    int depth;
};
struct ThumbGraphics
{
    char pad[28];
    ThumbImage *screen;
};
struct ThumbLoader
{
    char data[48];
    ThumbLoader(char *, char *, int);
    ~ThumbLoader();
    ThumbImage *Load(int, int);
};
extern "C"
{
    extern ThumbGraphics *thumbGraphics;
    extern char cfgTextureName[], cfgTextureLib[];
}
inline void Field()
{
    return;
}
extern "C"
{
    extern char ConfigGalleryFormat[], ConfigGalleryLib[];
    int sprintf(char *, const char *, ...);
    void *memset(void *, int, unsigned);
}
#pragma intrinsic(memset)
class ConfigGallery : public Dialog
{
    Canvas *surface;
    int pad;
    AAFont *font;
    int mode;
    ThumbImage *images[14];
    int a, b, c, d, e, f0;

  public:
    ConfigGallery(int, Canvas *);
};
ConfigGallery::ConfigGallery(int id, Canvas *s) : Dialog(1022, 0, 0)
{
    struct
    {
        int i;
        ThumbLoader *loader;
        char name[80];
    } f;
    mode = id;
    font = menuDefaultFont;
    a = 0;
    b = 0;
    e = 0;
    d = 0;
    f0 = 0;
    memset(images, 0, sizeof(images));
    flags = 0;
    surface = s;
    surface->SetKey(surface->Key(252, 0, 252));
    surface->Enable();
    for (f.i = 0; f.i < 14; ++f.i)
    {
        sprintf(f.name, ConfigGalleryFormat, f.i);
        f.loader = new ThumbLoader(ConfigGalleryLib, f.name, 0);
        Field();
        Field();
        images[f.i] = f.loader->Load(2, thumbGraphics->screen->depth);
        delete f.loader;
    }
    Customize(surface, 0, font, 8, 16, 0, 0, 640, 480);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48c050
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
struct GridCell
{
    int d[4];
    GridCell();
};
struct MeanEntry
{
    char data[113];
    MeanEntry();
};
struct MeanProfile
{
    void Restore(char *);
};
extern "C"
{
    void *memset(void *, int, unsigned);
    extern unsigned char dialSolved;
    extern AAFont *puzzleDefaultFont;
    extern MeanProfile letterDialProfile;
    extern char meanLib[], meanFile[], meanTitleLib[], meanTitleFile[], meanLabel[], meanSoundLib[], meanSoundFile[];
}
#pragma intrinsic(memset)
inline void ResetSolved()
{
    dialSolved = 0;
    return;
}
class MeanPanel : public Dialog
{
    Canvas *image;
    Canvas *overlay;
    int handles[8];
    AAFont *font;
    AAFont *altFont;
    int phase;
    GridCell cells[10];
    int row;
    int column;
    char reserved1dd[12];
    int a, b, c;
    char reserved1f5[4];
    char active, ready;
    int index;
    char *label;
    int count;
    char tiles[300];
    char reserved333[4];
    MeanEntry entries[10];
    int scroll, position;
    int range[4];
    char reserved7b9[8];
    int frame;
    char saved[20];
    char failed;

  public:
    MeanPanel();
    void Layout(Canvas *);
    void Play(char *, char *, int);
};
MeanPanel::MeanPanel() : Dialog(1004, 0, 0)
{
    ResetSolved();
    font = 0;
    altFont = 0;
    frame = 0;
    phase = 0;
    scroll = 0;
    position = 0;
    a = 0;
    b = 0;
    c = 0;
    active = 0;
    count = 0;
    memset(tiles, 0, sizeof(tiles));
    memset(handles, 0, sizeof(handles));
    memset(entries, 0, sizeof(entries));
    memset(range, 0, sizeof(range));
    failed = 0;
    flags = 0;
    image = loadPanelImage(meanLib, meanFile);
    if (!image)
    {
        failed = 1;
        return;
    }
    overlay = loadPanelImage(meanTitleLib, meanTitleFile);
    if (!overlay)
    {
        failed = 1;
        return;
    }
    ready = 1;
    image->Enable();
    image->SetKey(image->Key(252, 0, 252));
    overlay->Enable();
    overlay->SetKey(overlay->Key(252, 0, 252));
    font = menuDefaultFont;
    altFont = puzzleDefaultFont;
    Layout(image);
    row = -1;
    column = -1;
    index = 0;
    label = meanLabel;
    Customize(image, 0, font, 8, 16, 0, 0, 640, 480);
    letterDialProfile.Restore(saved);
    Play(meanSoundLib, meanSoundFile, 2);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x409482
class GameBoard
{
    char pad[0x1207];

  public:
    GameBoard(int);
    virtual ~GameBoard();
};
struct ChessBox
{
    int l, t, r, b;
    ChessBox()
    {
        l = t = r = b = 0;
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
struct ChessImage
{
    int fields[2];
    int w, h;
};
class AAFont;
class Resource32
{
  public:
    AAFont *GetAAFont(char *, char *);
};
struct InventoryLibraries
{
    void *Open(char *, int);
    void Read(void *, char *, char **);
    void Close(void *);
};
extern "C"
{
    extern InventoryLibraries *inventoryLibs;
    extern Resource32 *puzzleResources;
    extern char chessDefsLib[], chessMovesName[], chessLib1[], chessImg1[], chessLib2[], chessImg2[], chessFontLib[],
        chessFontName[];
    ChessImage *loadChessImage(char *, char *);
    void *memset(void *, int, unsigned);
}
#pragma intrinsic(memset)
inline void Field()
{
    return;
}
class ChessBoard : public GameBoard
{
    char moves[300];
    char *cursor;
    AAFont *font;
    int state;
    ChessImage *white;
    ChessBox whiteBox;
    char whiteFlags[8];
    ChessImage *black;
    ChessBox blackBox;
    char blackFlags[8];
    char reserved137b[4];
    char board[104];
    int selected, turn;
    char reserved13ef[8];
    int side;
    char reserved13fb[388];
    int active;
    char first;

  public:
    ChessBoard();
    void PlacePieces();
};
ChessBoard::ChessBoard() : GameBoard(12)
{
    font = 0;
    white = 0;
    black = 0;
    active = 0;
    first = 1;
    void *lib = inventoryLibs->Open(chessDefsLib, 0);
    if (!lib)
        return;
    cursor = moves;
    inventoryLibs->Read(lib, chessMovesName, &cursor);
    ++cursor;
    inventoryLibs->Close(lib);
    white = loadChessImage(chessLib1, chessImg1);
    black = loadChessImage(chessLib2, chessImg2);
    font = puzzleResources->GetAAFont(chessFontLib, chessFontName);
    whiteBox.l = 0;
    Field();
    whiteBox.t = 0;
    Field();
    Field();
    whiteBox.Right(white->w - 1);
    Field();
    whiteBox.Bottom(white->h / 3 - 1);
    blackBox.l = 0;
    Field();
    blackBox.t = 0;
    Field();
    Field();
    blackBox.Right(black->w - 1);
    Field();
    blackBox.Bottom(black->h / 3 - 1);
    turn = 0;
    side = 0;
    memset(whiteFlags, 1, 8);
    memset(blackFlags, 1, 8);
    selected = -1;
    memset(board, 0, sizeof(board));
    state = 0;
    PlacePieces();
    return;
}
#endif
