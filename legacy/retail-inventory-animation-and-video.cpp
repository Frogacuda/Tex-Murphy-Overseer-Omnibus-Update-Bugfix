#pragma pack(1)
#if RETAIL_ROUTINE == 0x415dc0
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
class ConfigurationMenu : public Dialog
{
    Canvas *surface;
    AAFont *font;
    int item;
    ThumbImage *texture;

  public:
    ConfigurationMenu(int id, Canvas *s);
};
ConfigurationMenu::ConfigurationMenu(int id, Canvas *s) : Dialog(1026, 0, 0)
{
    item = id;
    font = menuDefaultFont;
    flags = 0;
    surface = s;
    surface->SetKey(surface->Key(252, 0, 252));
    surface->Enable();
    {
        ThumbLoader loader(cfgTextureLib, cfgTextureName, 0);
        Field();
        Field();
        texture = loader.Load(2, thumbGraphics->screen->depth);
        Customize(surface, 0, font, 8, 16, 0, 0, 640, 480);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46b720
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
    virtual Shade *Key(Shade *, int, int, int);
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
    extern char videoPuzzleLib[], videoPuzzleFile[], *videoPuzzleState;
}
inline void Field()
{
    return;
}
class VideoPuzzleDialog : public Dialog
{
    Canvas *image;
    AAFont *font;
    Font *small;
    unsigned char state;
    char ext[8];
    unsigned char failed;
    void InitVideo();

  public:
    VideoPuzzleDialog();
};
VideoPuzzleDialog::VideoPuzzleDialog() : Dialog(1014, 0, 0)
{
    struct
    {
        Canvas *en;
        int old;
        char *statePtr;
        Canvas *fontSurface;
        AAFont *fv;
        Canvas *keySurface;
        Shade kv, result;
    } f;
    f.statePtr = videoPuzzleState;
    *f.statePtr = 0;
    Field();
    failed = 0;
    small = 0;
    flags = 0;
    image = loadPanelImage(videoPuzzleLib, videoPuzzleFile);
    if (!image)
    {
        failed = 1;
        return;
    }
    f.en = image;
    f.old = f.en->keyed;
    f.en->keyed = 1;
    f.en->SetRasterMode(f.en->mode, -1);
    Field();
    f.kv = *image->Key(&f.result, 252, 0, 252);
    f.keySurface = image;
    f.keySurface->key = f.kv;
    Field();
    font = menuDefaultFont;
    f.fv = font;
    f.fontSurface = image;
    f.fontSurface->font = f.fv;
    Field();
    small = puzzleResources->GetFont(30008);
    Customize(image, 0, font, 8, 16, 0, 0, 640, 480);
    state = 0;
    InitVideo();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46f150
struct Box
{
    int left, top, right, bottom;
    Box()
    {
        left = top = right = bottom = 0;
        return;
    }
    Box(int x1, int y1, int x2, int y2, int normalize)
    {
        if (normalize)
        {
            if (x1 < x2)
            {
                left = x1;
                right = x2;
            }
            else
            {
                left = x2;
                right = x1;
            }
            if (y1 < y2)
            {
                top = y1;
                bottom = y2;
            }
            else
            {
                top = y2;
                bottom = y1;
            }
        }
        else
        {
            left = x1;
            right = x2;
            top = y1;
            bottom = y2;
        }
        return;
    }
};
struct BitmapFont
{
    char pad[19];
    short height;
};
class GameBoard
{
  public:
    char pre[0x10b8];
    int fontHeight;
    char pad[0x14b];
    GameBoard(int);
    virtual ~GameBoard();
    void SetHeight(int h)
    {
        fontHeight = h;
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
    extern unsigned char compactMode;
    extern CenterWindows *centerWindows;
}
inline void Field()
{
    return;
}
class BoardLabel
{
  public:
    char pad[0x84];
    int width;
    int unused;
    BitmapFont *font;
    char more[0x26];
    BoardLabel(GameBoard *, int);
    void SetWidth(int w)
    {
        width = w;
        return;
    }
};
class SlidingBoard : public GameBoard
{
    char pre[0x300];
    Box box;
    char before[0x4e4];
    int x, y, pad2[2], state, a, b, c, selected, d;
    BoardLabel *label;

  public:
    SlidingBoard();
};
SlidingBoard::SlidingBoard() : GameBoard(2)
{
    box = Box(159, 86, 474, 401, 1);
    state = 0;
    x = 100;
    y = 100;
    a = 0;
    b = 0;
    selected = -1;
    label = new BoardLabel(this, 5000);
    Field();
    if (!compactMode)
        label->SetWidth(300);
    else
        label->SetWidth(120);
    Field();
    Field();
    if (centerWindows->display->width == 640)
    {
        Field();
        SetHeight(label->font->height);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4630c4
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
    extern char inventoryFrameFile[], inventoryFrameLib[], inventoryThumbLib[];
}
struct InventoryLibraries
{
    void *Open(char *, int);
    void Close(void *);
};
struct InventoryList
{
    short count, start, pad[3], items[256];
};
struct ThumbProfile
{
    char fields[0x767];
    InventoryList list;
};
extern "C"
{
    extern InventoryLibraries *inventoryLibs;
    extern ThumbProfile thumbProfile;
}
inline void Field()
{
    return;
}
class InventoryThumbnails
{
    int pad[2];
    ThumbImage *frame;
    char fields[0x2f6];
    int capacity;

  public:
    void ResetPage();
    void Load(int);
    void LoadVisible();
};
void InventoryThumbnails::LoadVisible()
{
    struct
    {
        int start, i;
        InventoryList *list;
        int n;
        short *entry;
        void *lib;
    } f;
    f.lib = inventoryLibs->Open(inventoryThumbLib, 0);
    if (!frame)
    {
        ThumbLoader loader(inventoryFrameLib, inventoryFrameFile, 0);
        Field();
        Field();
        frame = loader.Load(2, thumbGraphics->screen->depth);
    }
    ResetPage();
    Field();
    f.list = &thumbProfile.list;
    f.n = f.list->count;
    f.start = f.list->start;
    if (f.start * 1 < f.n)
    {
        f.n -= f.start;
        f.entry = f.start * 1 + (short *)((char *)f.list + 10);
        if (capacity < f.n)
            f.n = capacity;
        for (f.i = 0; f.i < (f.n * 1); ++f.i)
        {
            if (*f.entry != -1)
                Load(*f.entry);
            ++f.entry;
        }
    }
    inventoryLibs->Close(f.lib);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43f143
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
    extern char inventoryFrameFile[], inventoryFrameLib[], inventoryThumbLib[];
}
struct InventoryLibraries
{
    void *Open(char *, int);
    void Close(void *);
};
extern "C" InventoryLibraries *inventoryLibs;
inline void Field()
{
    return;
}
struct FrameDef
{
    int flags;
    char *lib;
    int unused;
    char *pattern;
    unsigned char options, delay;
    char tail[74];
};
struct AnimFrame
{
    Canvas *image;
    int delay;
};
extern "C"
{
    extern FrameDef puzzleAnimDefs[];
    int sprintf(char *, const char *, ...);
}
class PuzzleAnimation
{
    char hdr[0x105];
    int id;
    char pad[48];
    AnimFrame frames[10];
    int count;

  public:
    int LoadFrames();
};
int PuzzleAnimation::LoadFrames()
{
    struct
    {
        int i;
        char name[16];
        void *lib;
        FrameDef *def;
        AnimFrame *p;
    } f;
    f.def = &puzzleAnimDefs[id];
    f.lib = inventoryLibs->Open(f.def->lib, 0);
    f.p = frames;
    for (f.i = 0; f.i < count; ++f.i)
    {
        sprintf(f.name, f.def->pattern, f.i);
        {
            ThumbLoader loader(f.def->lib, f.name, 0);
            Field();
            Field();
            f.p->image = (Canvas *)loader.Load(2, thumbGraphics->screen->depth);
        }
        f.p->image->SetKey(f.p->image->Key(252, 0, 252));
        f.p->image->Enable();
        f.p->delay = f.def->delay;
        ++f.p;
    }
    inventoryLibs->Close(f.lib);
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x43d6b7
class CursorCanvas
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual CursorCanvas *Create(int, int);
    int flags, width, height, depth;
};
struct ThumbImage
{
    int fields[2];
    int width, height, depth;
};
struct ThumbGraphics
{
    char pad[28];
    CursorCanvas *screen;
};
struct ThumbLoader
{
    char fields[48];
    ThumbLoader(char *, char *, int);
    ~ThumbLoader();
    ThumbImage *Load(int, int);
};
struct CursorScratch
{
    ThumbImage *image;
    CursorCanvas *saved;
    int active, x, y, pad[2], w, h, l, t, r, b, extra[5], dirty;
};
struct CursorPlayer
{
    char pad[0x31e];
    short cursor;
};
extern "C"
{
    extern ThumbGraphics *thumbGraphics;
    extern CursorScratch cursorScratch;
    extern CursorPlayer *cursorPlayer;
    extern char cursorFormatName[], cursorLibraryName[];
    int sprintf(char *, const char *, ...);
}
inline void Field()
{
    return;
}
extern "C" void SetInventoryCursor(int id)
{
    struct
    {
        char name[16];
        CursorCanvas *s;
    } f;
    Field();
    f.s = thumbGraphics->screen;
    if (id == -1)
    {
        cursorScratch.image = 0;
        cursorScratch.w = 0;
        cursorScratch.h = 0;
        cursorScratch.l = 0;
        cursorScratch.t = 0;
        cursorScratch.r = f.s->width;
        Field();
        cursorScratch.b = f.s->height;
        Field();
    }
    else
    {
        sprintf(f.name, cursorFormatName, id);
        ThumbLoader loader(cursorLibraryName, f.name, 0);
        Field();
        Field();
        cursorScratch.image = loader.Load(2, thumbGraphics->screen->depth);
        cursorScratch.w = cursorScratch.image->width;
        Field();
        cursorScratch.h = cursorScratch.image->height;
        Field();
        cursorScratch.l = 45;
        cursorScratch.t = 37;
        Field();
        cursorScratch.r = f.s->width - (cursorScratch.w - 45);
        Field();
        cursorScratch.b = f.s->height - (cursorScratch.h - 37);
    }
    cursorScratch.x = 0;
    cursorScratch.y = 0;
    cursorPlayer->cursor = (short)id;
    cursorScratch.active = 0;
    cursorScratch.saved = f.s->Create(cursorScratch.w, cursorScratch.h);
    cursorScratch.dirty = 1;
    return;
}
#endif
