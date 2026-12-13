#pragma pack(1)
#if RETAIL_ROUTINE == 0x442940
struct OptionsDialog
{
    char storage[548];
    OptionsDialog(int, int, int, int, int, int, int, int, int);
    ~OptionsDialog();
    int Run();
};
extern "C" int showOptionsDialog(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    OptionsDialog dialog(a0, a1, a2, a3, a4, a5, a6, a7, a8);
    if (dialog.Run() == 1)
        return 1;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x41a9ad
inline void Field()
{
    return;
}
class PlaybackCursor
{
  public:
    void Set(int);
    void Restore();
};
struct PlaybackManager
{
    char pad[0xd4];
    PlaybackCursor *cursor;
};
extern "C"
{
    extern PlaybackManager *playbackManager;
    extern unsigned char playbackFlag;
    void waitPlayback(int, int);
}
struct PlaybackDialog
{
    char pad[1242];
    unsigned char unavailable;
    char tail[389];
    PlaybackDialog();
    ~PlaybackDialog();
    void Run();
};
extern "C" void showPlaybackDialog()
{
    playbackFlag = 0;
    Field();
    PlaybackDialog dialog;
    if (dialog.unavailable)
        return;
    dialog.Run();
    Field();
    if (playbackFlag == 1)
    {
        playbackManager->cursor->Set(1);
        waitPlayback(2000, 0);
        playbackManager->cursor->Restore();
    }
}
#endif

#if RETAIL_ROUTINE == 0x445c83
inline void Field()
{
    return;
}
struct ConfirmResource
{
    char *Text(int, char *, int);
};
struct ConfirmRoot
{
    void Alert(char *, char *, int);
};
struct ConfirmWindows
{
    char pad[4];
    ConfirmRoot *root;
};
extern "C"
{
    extern ConfirmWindows *confirmWindows;
    extern ConfirmResource *confirmResource;
    extern unsigned char confirmReady;
    void beginConfirm();
    void acceptConfirm();
    void cancelConfirm();
}
struct ConfirmDialog
{
    char storage[268];
    ConfirmDialog();
    ~ConfirmDialog();
    int Run();
};
extern "C" int showConfirmDialog()
{
    Field();
    if (confirmReady)
    {
        ConfirmDialog dialog;
        beginConfirm();
        if (dialog.Run() == 1)
        {
            acceptConfirm();
            return 1;
        }
        cancelConfirm();
    }
    else
    {
        struct
        {
            char message[100], title[100];
        } f;
        Field();
        confirmWindows->root->Alert(confirmResource->Text(24, f.title, 100), confirmResource->Text(15, f.message, 100),
                                    2);
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4759d0
extern "C" void *memset(void *, int, unsigned);
class VariantPanelBase
{
    char fields[4615];

  public:
    virtual void Paint();
    VariantPanelBase(int);
    ~VariantPanelBase();
};
class VariantPanel : public VariantPanelBase
{
    int state;

  public:
    virtual void Paint();
    VariantPanel(int);
};
VariantPanel::VariantPanel(int id) : VariantPanelBase(id ? 5 : 3)
{
    state = id;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x472f60
extern "C" void *memset(void *, int, unsigned);
class PatternPanelBase
{
    char fields[1239];

  public:
    virtual void Paint();
    PatternPanelBase(int);
    ~PatternPanelBase();
};
class PatternPanel : public PatternPanelBase
{
    char first[8], second[8];
    int state;

  public:
    virtual void Paint();
    PatternPanel(int);
};
PatternPanel::PatternPanel(int id) : PatternPanelBase(id)
{
    memset(first, 254, 8);
    memset(second, 254, 8);
    state = -1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x45889e
extern "C" char *strcpy(char *, const char *);
class Window;
class Resource32;
class Dialog
{
    char fields[0xfd];

  public:
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    virtual void Paint();
};
class TextPrompt : public Dialog
{
    char title[128];
    int value;

  public:
    TextPrompt(char *, int);
    virtual void Paint();
};
TextPrompt::TextPrompt(char *s, int v) : Dialog(0x418, 0, 0)
{
    strcpy(title, s);
    value = v;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4986fe
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);
class DecoderBase
{
    char pad[0x10];

  public:
    ~DecoderBase();
};
class LockedDecoder : public DecoderBase
{
    char *data;
    char pad[6];
    char *buffer;
    char *index;
    char lock[24];

  public:
    ~LockedDecoder();
};
LockedDecoder::~LockedDecoder()
{
    delete[] data;
    delete[] index;
    delete[] buffer;
    DeleteCriticalSection(lock);
    return;
}
#endif
