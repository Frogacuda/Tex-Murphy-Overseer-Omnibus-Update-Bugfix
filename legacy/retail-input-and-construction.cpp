#pragma pack(1)
#if RETAIL_ROUTINE == 0x470533
extern "C" unsigned char inputWindowMode;
inline int GetWindowMode()
{
    return inputWindowMode;
}
inline int DisableWindowInput()
{
    return 0;
}
struct InputWindow
{
    void Forward(int x, int y);
    void Handle(int x, int y);
};
void InputWindow::Handle(int x, int y)
{
    if (DisableWindowInput())
        return;
    if (GetWindowMode() == 1)
        return;
    Forward(x, y);
}
#endif

#if RETAIL_ROUTINE == 0x407add
extern "C" unsigned QueryVisibleWindowState();
struct SceneManager
{
    int Begin(int);
};
extern "C" SceneManager *startupSceneManager;
inline void BeginManagedScene()
{
    startupSceneManager->Begin(1);
    return;
}
struct SceneStartup
{
    char prefix[232];
    unsigned windowState;
    void Finish();
    void Begin();
};
void SceneStartup::Begin()
{
    enum
    {
        managedStartup = 1
    };
    if (managedStartup)
    {
        BeginManagedScene();
    }
    else
    {
        windowState = QueryVisibleWindowState();
    }
    Finish();
}
#endif

#if RETAIL_ROUTINE == 0x4b8057
struct PixelIntensity
{
    unsigned char IsBright(int, int, int);
};
unsigned char PixelIntensity::IsBright(int r, int g, int b)
{
    if (11 * (b + 0) + 30 * (r + 0) + 59 * (g + 0) > 12750)
        return 1;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x463f12
struct FocusButton;
struct Target
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify(FocusButton *, int);
};
struct FocusButton
{
    char prefix[48];
    Target *parent;
    char middle[80];
    int active;
    Target *Parent()
    {
        return parent;
    }
    void Capture(int);
    void Drop();
    void SetState(int);
    void Press(int, int);
};
void FocusButton::Press(int, int)
{
    if (active)
    {
        Capture(0);
        SetState(4);
        Parent()->Notify(this, 101);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x463f73
struct FocusButton;
struct Target
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify(FocusButton *, int);
};
struct FocusButton
{
    char prefix[48];
    Target *parent;
    char middle[80];
    int active;
    Target *Parent()
    {
        return parent;
    }
    void Capture(int);
    void Drop();
    void SetState(int);
    void Release(int, int);
};
void FocusButton::Release(int, int)
{
    if (active)
    {
        Parent()->Notify(this, 102);
        SetState(2);
        Drop();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50946e
extern "C" void *BuildTrackData(int, float *);
struct TrackDefinition
{
    virtual void Reset();
    int count;
    float *points;
    int a, b, c;
    void *data;
    TrackDefinition(int, float *, int, int, int);
};
TrackDefinition::TrackDefinition(int n, float *p, int x, int y, int z)
{

    count = n;
    points = p;
    a = x;
    b = y;
    c = z;
    data = BuildTrackData(n, p);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x444c10
struct PairElement
{
    int x, y;
    PairElement();
};
struct PairGroup
{
    PairElement items[4];
    void Finish();
    PairGroup(const PairGroup *);
};
PairGroup::PairGroup(const PairGroup *other)
{
    *this = *other;
    Finish();
    return;
}
#endif
