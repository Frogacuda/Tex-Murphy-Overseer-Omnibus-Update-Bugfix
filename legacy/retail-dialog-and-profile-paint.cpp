#pragma pack(1)
#if RETAIL_ROUTINE == 0x437341
struct GraphicButton
{
    char pad[0x8c];
    void *bitmap;
    void SetupGraphic(int, unsigned char *, int, int, int, int);
};
struct Graphic
{
    void *bitmap;
    int count;
};
struct DialPuzzle
{
    char pad[0x139];
    Graphic slots[10];
    char gap[0x352];
    unsigned char digits[9];
    int offset;
    void InitBase();
    GraphicButton *Item(int);
    void Initialize();
};
void DialPuzzle::Initialize()
{
    struct
    {
        int digit, i;
        GraphicButton *button;
        unsigned char states[8];
    } f;
    f.states[0] = 0;
    f.states[1] = 1;
    f.states[2] = 2;
    f.states[3] = 3;
    f.states[4] = 255;
    InitBase();
    for (f.i = 0; f.i <= 2; ++f.i)
    {
        f.button = Item(f.i + 0x898);
        f.digit = digits[f.i + offset] - 48;
        f.button->bitmap = slots[f.digit].bitmap;
        f.button->SetupGraphic(slots[f.digit].count, f.states, 40, 0, 0, 0);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48bf87
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int changeDirectory(const char *);
    extern char playerDirectory[], parentDirectory[];
}
struct PlayerResources
{
    void *Open(char *, int);
    void Write(void *, void *, int);
    void Close(void *);
};
extern "C" PlayerResources *playerFiles;
struct PlayerProfile
{
    char marker, name[31];
    int Save();
};
int PlayerProfile::Save()
{
    struct
    {
        char path[36];
        void *file;
    } f;
    if (changeDirectory(playerDirectory) == 0)
    {
        strcpy(f.path, name);
        strcat(f.path, ".plr");
        f.file = playerFiles->Open(f.path, 32);
        playerFiles->Write(f.file, this, 256);
        playerFiles->Close(f.file);
        changeDirectory(parentDirectory);
        return 0;
    }
    return -1;
}
#endif

#if RETAIL_ROUTINE == 0x442793
struct PaintRect
{
    int l, t, r, b;
};
struct Bitmap
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual ~Bitmap();
};
struct CaptureCanvas
{
    Bitmap *Capture(PaintRect);
};
struct Manager
{
    char pad[4];
    void *root;
    void *Root()
    {
        return root;
    }
    CaptureCanvas *Begin(void *);
    void End();
};
extern "C" Manager *captureManager;
struct ScreenCapture
{
    char pad[0x34];
    int active;
    Bitmap *saved;
    PaintRect bounds;
    int Active()
    {
        return active;
    }
    void Update();
};
inline void Dispose(Bitmap *ptr)
{
    delete ptr;
    return;
}
void ScreenCapture::Update()
{
    if (saved)
    {
        delete saved;
        saved = 0;
    }
    if (active == 1)
    {
        CaptureCanvas *canvas = captureManager->Begin(captureManager->Root());
        saved = canvas->Capture(bounds);
        captureManager->End();
    }
    return;
}
#endif
