#pragma pack(1)
#if RETAIL_ROUTINE == 0x47e968
struct PushButton;
struct Owner
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void Event(PushButton *, int);
};
struct PushButton
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual int Hit(int, int);
    char pad[44];
    Owner *owner;
    char pad2[0x50];
    int enabled, pressed;
    char pad3[20];
    unsigned char flags;
    Owner *Parent()
    {
        return owner;
    }
    void State(int);
    void Capture(int);
    void Release();
    void Down(int, int);
    void Up(int, int);
};
void PushButton::Down(int x, int y)
{
    if (!enabled)
        return;
    if (flags & 1)
    {
        if (pressed)
            State(2);
        else
            State(4);
        Parent()->Event(this, 100);
    }
    else if (!pressed)
    {
        Capture(0);
        State(4);
    }
}
#endif

#if RETAIL_ROUTINE == 0x47ea20
struct PushButton;
struct Owner
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void Event(PushButton *, int);
};
struct PushButton
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual int Hit(int, int);
    char pad[44];
    Owner *owner;
    char pad2[0x50];
    int enabled, pressed;
    char pad3[20];
    unsigned char flags;
    Owner *Parent()
    {
        return owner;
    }
    void State(int);
    void Capture(int);
    void Release();
    void Down(int, int);
    void Up(int, int);
};
void PushButton::Up(int x, int y)
{
    if (!enabled)
        return;
    if (flags & 1)
        return;
    if (pressed)
    {
        Release();
        State(2);
        if (Hit(x, y))
        {
            Parent()->Event(this, 100);
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x464600
struct ScreenSize
{
    int width, height;
};
struct SurfaceInfo
{
    char pad[8];
    int width, height;
};
struct ScreenManager
{
    char pad[28];
    SurfaceInfo *surface;
    SurfaceInfo *Surface()
    {
        return surface;
    }
};
extern "C"
{
    extern ScreenSize screenModes[];
    extern ScreenManager *displayManager;
}
struct ModeLayout
{
    char pad[0x121];
    int mode;
    void Bounds(int *, int *, int *, int *);
};
inline int screenWidth()
{
    return displayManager->Surface()->width;
}
inline int screenHeight()
{
    return displayManager->Surface()->height;
}
void ModeLayout::Bounds(int *x, int *y, int *width, int *height)
{
    struct
    {
        int choice, h, w;
    } f;
    f.w = screenWidth();
    f.h = screenHeight();
    if (f.w == 800 && mode == 0)
        f.choice = mode;
    else
        f.choice = mode + 1;
    *width = screenModes[f.choice].width;
    *height = screenModes[f.choice].height;
    *x = (f.w - *width) / 2;
    *y = (f.h - *height) / 2;
    return;
}
#endif
