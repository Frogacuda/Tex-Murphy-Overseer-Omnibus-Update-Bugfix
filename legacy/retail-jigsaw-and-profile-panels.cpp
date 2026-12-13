#pragma pack(1)
#if RETAIL_ROUTINE == 0x436e20
extern "C"
{
    extern char briefImageName[], briefImageLibrary[], briefSoundName[], briefSoundLibrary[];
    void *readBriefImage(char *, char *);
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
class BriefingPanel : public PuzzlePanel
{
    char digits[9];
    int a, b, c;
    void *image;

  public:
    BriefingPanel(unsigned);
};
BriefingPanel::BriefingPanel(unsigned id) : PuzzlePanel(id)
{
    memset(digits, 48, sizeof(digits));
    a = 0;
    b = 0;
    c = 0;
    image = readBriefImage(briefImageLibrary, briefImageName);
    PlayResource(briefSoundLibrary, briefSoundName, 1, 0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46e620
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
    extern char jigsawImageFile[], jigsawImageLib[], jigsawSoundFile[], jigsawSoundLib[];
}
class GameBoard
{
  public:
    char pad[0x1207];
    GameBoard(int);
    virtual ~GameBoard();
    void PlayTrack(char *, char *, int, int);
};
struct Pair
{
    int a, b;
    Pair()
    {
        a = b = 0;
        return;
    }
};
inline void Field()
{
    return;
}
class JigsawPanel : public GameBoard
{
    ThumbImage *img;
    Pair pair;

  public:
    JigsawPanel();
};
JigsawPanel::JigsawPanel() : GameBoard(10)
{
    {
        ThumbLoader loader(jigsawImageLib, jigsawImageFile, 0);
        Field();
        Field();
        img = loader.Load(2, thumbGraphics->screen->depth);
        PlayTrack(jigsawSoundLib, jigsawSoundFile, 1, 0);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x467da0
struct Rect
{
    int l, t, r, b;
};
class Resource32;
class Window
{
  public:
    virtual void v0();
    char pad[0x10];
    Rect bounds;
    void Size(int, int, int);
};
class Dialog : public Window
{
  public:
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    void Customize(void *, int, void *, int, int, int, int, int, int);
    void MakeNonMoveable();
};
struct DialogWindows
{
    char pad[4];
    Window *root;
};
extern "C" DialogWindows *dialogWindows;
inline void Field()
{
    return;
}
struct ProfileData
{
    unsigned words[64];
};
extern "C" ProfileData activeProfileData;
class ProfileControl
{
    char pad[0x10c];

  public:
    ProfileControl(Dialog *);
};
class ProfileDialog : public Dialog
{
    char pad[221];
    ProfileControl *view;
    ProfileData data;

  public:
    ProfileDialog();
};
ProfileDialog::ProfileDialog() : Dialog(1000, 0, 0)
{
    Field();
    data = activeProfileData;
    view = new ProfileControl(this);
    MakeNonMoveable();
    Customize(0, 1, 0, 8, 16, 0, 0, 640, 480);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x445a9b
struct Rect
{
    int l, t, r, b;
};
class Resource32;
class Window
{
  public:
    virtual void v0();
    char pad[0x10];
    Rect bounds;
    void Size(int, int, int);
};
class Dialog : public Window
{
  public:
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    void Customize(void *, int, void *, int, int, int, int, int, int);
    void MakeNonMoveable();
};
struct DialogWindows
{
    char pad[4];
    Window *root;
};
extern "C" DialogWindows *dialogWindows;
inline void Field()
{
    return;
}
struct ProfileData
{
    unsigned words[64];
};
extern "C" ProfileData activeProfileData;
class ProfileControl
{
    char pad[0x10c];

  public:
    ProfileControl(Dialog *);
};
inline void Snapshot(Rect &box, Window *w)
{
    box = w->bounds;
    return;
}
class ProfileSelect : public Dialog
{
    char pad[228];
    ProfileControl *view;
    ProfileData data;

  public:
    ProfileSelect();
};
ProfileSelect::ProfileSelect() : Dialog(1001, 0, 0)
{
    Rect box;
    Field();
    Snapshot(box, dialogWindows->root);
    Field();
    Field();
    Size(box.r, box.b, 1);
    view = new ProfileControl(this);
    MakeNonMoveable();
    Customize(0, 1, 0, 8, 16, 0, 0, 640, 480);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x419ef0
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
struct GearAssembly
{
    char fields[88];
    GearAssembly();
};
struct GearPosition
{
    char fields[32];
    GearPosition();
};
struct GearRange
{
    int a, b, c, d;
    GearRange()
    {
        a = b = c = d = 0;
        return;
    }
};
class GearPanel : public PuzzlePanel
{
    GearAssembly assemblies[3];
    GearPosition positions[3];
    int a, b;
    GearRange range;
    int c;

  public:
    GearPanel();
};
GearPanel::GearPanel() : PuzzlePanel(6)
{
    memset(assemblies, 0, sizeof(assemblies));
    memset(positions, 0, sizeof(positions));
    a = 0;
    b = 0;
    c = 0;
    PlayResource(gearSoundLib, gearSoundFile, 1, 0);
    return;
}
#endif
