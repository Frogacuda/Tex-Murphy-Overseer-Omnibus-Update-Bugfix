#pragma pack(1)
#if RETAIL_ROUTINE == 0x439da8
struct OverlayState
{
    char fields[0x98d];
    int id;
    int Id()
    {
        return id;
    }
    void Forget()
    {
        id = -1;
        return;
    }
};
struct AudioPanel
{
    void End(int);
};
struct OverlayHost
{
    void Activate(int);
};
extern "C"
{
    extern OverlayState *overlayState;
    extern AudioPanel *audioPanel;
    extern OverlayHost *overlayHost;
}
struct BasePanel
{
    char fields[0x108];
    void OnCancel();
};
struct OverlayPanel : BasePanel
{
    int first, second;
    int HasFirst()
    {
        return first;
    }
    int HasSecond()
    {
        return second;
    }
    void OnCancel();
};
void OverlayPanel::OnCancel()
{
    if (second && HasFirst())
    {
        audioPanel->End(overlayState->Id());
        overlayState->Forget();
        overlayHost->Activate(1);
    }
    else
        BasePanel::OnCancel();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x45808c
struct DrivePath
{
    char path[4];
};
struct DiscRecord
{
    char drive;
    char pad[29];
};
extern "C"
{
    extern DiscRecord discs[];
    extern unsigned char readyMask;
    extern char discName[], discFormat[];
    extern DrivePath rootTemplate;
    int discIndex(unsigned char);
    void markDiscPresent(unsigned short);
    int sprintf(char *, const char *, ...);
    int compareLabels(const char *, const char *);
    __declspec(dllimport) int __stdcall GetVolumeInformationA(char *, char *, unsigned, unsigned *, unsigned *,
                                                              unsigned *, char *, unsigned);
    int checkDiscVolume(int selected)
    {
        struct
        {
            char volume[32], expected[32];
            int disc;
            DrivePath root;
        } f;
        f.root = rootTemplate;
        if ((unsigned char)selected & readyMask)
            return 1;
        f.disc = discIndex(selected);
        f.root.path[0] = discs[f.disc - 1].drive;
        GetVolumeInformationA(f.root.path, f.volume, 30, 0, 0, 0, 0, 0);
        sprintf(f.expected, discFormat, discName, f.disc);
        if (!compareLabels(f.expected, f.volume))
        {
            markDiscPresent(selected);
            return 1;
        }
        else
            return 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x419807
extern "C" void *memcpy(void *, const void *, unsigned);
struct PointPair
{
    int x, y;
};
struct SurfaceSize
{
    char fields[0x84];
    int height;
};
extern "C" unsigned char compactMode;
inline int CompactMode()
{
    return compactMode;
}
struct ScreenLayout
{
    char prefix[0x10b4];
    int *destination;
    char region[0x173];
    PointPair position;
    char gap[0x45];
    SurfaceSize *surface;
    void Refresh();
    void SetPlacement();
    SurfaceSize *Surface()
    {
        return surface;
    }
};
void ScreenLayout::SetPlacement()
{
    struct
    {
        int y;
        int *dest;
    } f;
    Refresh();
    if (!CompactMode())
        f.y = 180 - Surface()->height;
    else
        f.y = 120 - Surface()->height;
    f.dest = destination;
    *f.dest++ = f.y;
    memcpy(f.dest, &position, sizeof(position));
    return;
}
#endif
