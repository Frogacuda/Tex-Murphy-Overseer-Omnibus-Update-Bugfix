#pragma pack(1)
#if RETAIL_ROUTINE == 0x467f52
extern "C"
{
    char *strcpy(char *, const char *);
    void BeginProfile();
    void AcceptProfile();
    void CancelProfile();
    void LegacyProfile();
}
inline void Field()
{
    return;
}
struct ActiveProfile
{
    char pad;
    char name[97];
    char flag;
    void Reset();
    void Save();
    void Activate()
    {
        flag = 1;
        return;
    }
};
extern "C" ActiveProfile currentProfile;
struct ProfileView
{
    char pad[0xd9];
    char name[32];
    void SetName(char *p)
    {
        if (p)
            strcpy(name, p);
        else
            name[0] = 0;
        return;
    }
    void Refresh();
};
extern "C" ProfileView *profileView;
struct Session
{
    void Start(int, int, int);
};
extern "C" Session *profileSession;
struct PickProfileDialog
{
    char pad[520];
    PickProfileDialog();
    ~PickProfileDialog();
    int Run();
};
extern "C" int PickProfile()
{
    PickProfileDialog dlg;
    int result;
    BeginProfile();
    result = dlg.Run();
    if (result)
    {
        AcceptProfile();
        Field();
        if (1)
        {
            profileView->SetName(currentProfile.name);
            Field();
        }
        else
        {
            LegacyProfile();
            Field();
            Field();
        }
    }
    else
        CancelProfile();
    return result;
}
#endif

#if RETAIL_ROUTINE == 0x475fc8
extern "C"
{
    char *strcpy(char *, const char *);
    void BeginProfile();
    void AcceptProfile();
    void CancelProfile();
    void LegacyProfile();
}
inline void Field()
{
    return;
}
struct ActiveProfile
{
    char pad;
    char name[97];
    char flag;
    void Reset();
    void Save();
    void Activate()
    {
        flag = 1;
        return;
    }
};
extern "C" ActiveProfile currentProfile;
struct ProfileView
{
    char pad[0xd9];
    char name[32];
    void SetName(char *p)
    {
        if (p)
            strcpy(name, p);
        else
            name[0] = 0;
        return;
    }
    void Refresh();
};
extern "C" ProfileView *profileView;
struct Session
{
    void Start(int, int, int);
};
extern "C" Session *profileSession;
struct StartProfileDialog
{
    char pad[292];
    StartProfileDialog();
    ~StartProfileDialog();
    int Run();
};
extern "C" int StartProfile()
{
    StartProfileDialog dlg;
    BeginProfile();
    if (dlg.Run() == 1)
    {
        AcceptProfile();
        Field();
        currentProfile.Reset();
        profileSession->Start(1, 0, 0);
        currentProfile.Activate();
        currentProfile.Save();
        Field();
        Field();
        if (1)
        {
            profileView->SetName(currentProfile.name);
            profileView->Refresh();
            Field();
        }
        else
        {
            LegacyProfile();
            Field();
            Field();
        }
        return 1;
    }
    CancelProfile();
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x509510
struct SceneNode
{
    SceneNode();
    virtual ~SceneNode();
    char pad[24];
};
struct Matrix4
{
    void Identity();
    Matrix4()
    {
        Identity();
        return;
    }
    float data[16];
};
struct Vector3
{
    Vector3()
    {
        return;
    }
    float x, y, z;
};
struct PoseNode : SceneNode
{
    Matrix4 local;
    Vector3 pos, axis;
    float angle, pad;
    Vector3 translate, rotate;
    float angle2;
    Matrix4 world;
    int start, end;
    PoseNode();
};
PoseNode::PoseNode()
{
    start = 0;
    end = 0;
    translate.x = 0;
    translate.y = 0;
    translate.z = 0;
    rotate.x = 0;
    rotate.y = 1;
    rotate.z = 0;
    angle2 = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46f3dc
struct TimeWidget
{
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
    virtual ~TimeWidget();
};
struct TimedPanel
{
    virtual ~TimedPanel();
};
struct TManager
{
    void Kill(void *, int);
};
struct TPlayer
{
    void Finish();
};
extern "C"
{
    extern unsigned char timerEnabled, timerStarted;
    extern unsigned short timerPeriod, timerRemaining;
    extern int timerCount;
    extern TManager *timerManager;
    extern TPlayer timerPlayer;
}
inline void Field()
{
    return;
}
inline void SetRemaining(short ticks)
{
    timerRemaining = ticks;
    return;
}
struct TimerPanel : TimedPanel
{
    char pad[0x1a1b - 4];
    int remaining;
    char gap[8];
    TimeWidget *clock;
    virtual ~TimerPanel();
};
TimerPanel::~TimerPanel()
{
    if (clock)
        delete clock;
    Field();
    if (!timerEnabled)
        return;
    timerManager->Kill(this, -1);
    timerPlayer.Finish();
    Field();
    if (!timerStarted)
    {
        timerPeriod = 300;
        Field();
        timerRemaining = timerPeriod;
        timerStarted = 1;
        ++timerCount;
        Field();
    }
    SetRemaining(remaining * 55 / 100);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4181a4
struct StripLayer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~StripLayer();
};
struct StripWidget
{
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
    virtual ~StripWidget();
};
struct StripPanelBase
{
    virtual ~StripPanelBase();
};
struct StripManager
{
    void Stop(void *);
    void Free(void *);
};
extern "C" StripManager *stripManager;
struct StripPanel : StripPanelBase
{
    char pad[0x120b - 4];
    StripLayer *layers[8];
    char gap[0x1270 - 0x122b];
    void *sound;
    StripLayer *overlay;
    StripWidget *widget;
    virtual ~StripPanel();
};
StripPanel::~StripPanel()
{
    struct
    {
        int i;
        StripLayer **p;
    } f;
    if (widget)
        delete widget;
    if (overlay)
        delete overlay;
    if (sound)
    {
        stripManager->Stop(sound);
        stripManager->Free(sound);
    }
    f.p = layers;
    for (f.i = 0; f.i < 8; f.i++)
    {
        if (*f.p)
            delete *f.p;
        f.p++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x446c89
struct StripLayer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~StripLayer();
};
struct ClipDialogBase
{
    virtual ~ClipDialogBase();
};
struct ClipStore
{
    ~ClipStore();
};
struct ClipBuffer
{
    ~ClipBuffer();
};
struct ClipSound
{
    void Stop(int);
};
extern "C" ClipSound *clipSound;
struct ClipDialog : ClipDialogBase
{
    char pad[0x189 - 4];
    ClipStore *store;
    StripLayer *layer;
    char *data;
    char gap[4];
    ClipBuffer buffer;
    char gap2[0x252 - 0x19a];
    int sound;
    char gap3[0x27b - 0x256];
    char *extra;
    virtual ~ClipDialog();
};
ClipDialog::~ClipDialog()
{
    if (store)
        delete store;
    if (layer)
        delete layer;
    if (data)
        delete data;
    if (extra)
        delete extra;
    if (sound != -1)
        clipSound->Stop(sound);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43e5b8
struct StripLayer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~StripLayer();
};
struct StripWidget
{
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
    virtual ~StripWidget();
};
inline void Field()
{
    return;
}
struct ScreenParent
{
    virtual ~ScreenParent();
};
struct ScreenCursor
{
    void Restore();
};
struct ScreenHost
{
    char pad[0xd4];
    ScreenCursor *cursor;
    void Kill(void *, int);
    void Reset(int, int);
};
struct AudioSlots
{
    void Release(int);
};
struct ScreenResources
{
    void Free(void *);
};
extern "C"
{
    extern ScreenHost *screenOwner;
    extern AudioSlots *screenAudio;
    extern ScreenResources *screenResources;
}
struct ScreenBitmap
{
    ~ScreenBitmap();
};
struct Asset
{
    ScreenBitmap *bitmap;
    char *data;
};
struct Cell
{
    StripLayer *layer;
    int unused;
};
struct PatternScreen : ScreenParent
{
    char pad[0xfd];
    StripLayer *canvas;
    char gap[0x139 - 0x105];
    Cell cells[10];
    int count;
    char gap2[9];
    void *ref;
    char gap3[0x1b9 - 0x19a];
    StripWidget *widget;
    char gap4[12];
    Asset assets[15];
    char gap5[10];
    int mask;
    virtual ~PatternScreen();
};
PatternScreen::~PatternScreen()
{
    struct
    {
        Asset *p;
        int i;
    } f;
    screenOwner->Kill(this, -1);
    for (f.i = 0; f.i < 31 && mask; ++f.i)
    {
        if (mask & 1)
            screenAudio->Release(f.i);
        mask >>= 1;
    }
    f.p = assets;
    for (f.i = 0; f.i < 15; f.i++)
    {
        if (f.p->data)
            delete f.p->data;
        if (f.p->bitmap)
            delete f.p->bitmap;
        ++f.p;
    }
    for (f.i = 0; f.i < count; f.i++)
        delete cells[f.i].layer;
    if (widget)
        delete widget;
    if (ref)
        screenResources->Free(ref);
    if (canvas)
        delete canvas;
    Field();
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48c490
struct StripLayer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~StripLayer();
};
struct StripWidget
{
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
    virtual ~StripWidget();
};
struct ScreenParent
{
    virtual ~ScreenParent();
};
struct ScreenCursor
{
    void Restore();
};
struct ScreenHost
{
    char pad[0xd4];
    ScreenCursor *cursor;
    void Kill(void *, int);
    void Reset(int, int);
};
struct AudioSlots
{
    void Release(int);
};
struct ScreenResources
{
    void Free(void *);
};
extern "C"
{
    extern ScreenHost *screenOwner;
    extern AudioSlots *screenAudio;
    extern ScreenResources *screenResources;
}
struct ScreenBitmap
{
    ~ScreenBitmap();
};
struct Asset
{
    ScreenBitmap *bitmap;
    char *data;
};
struct Cell
{
    StripLayer *layer;
    int unused;
};
struct TileScreen : ScreenParent
{
    char pad[0xfd];
    StripLayer *canvas;
    StripLayer *overlay;
    StripLayer *layers[8];
    char gap[0x1fa - 0x129];
    unsigned char hidden;
    char gap2[0x7a9 - 0x1fb];
    Asset assets[2];
    char gap3[8];
    int mask;
    virtual ~TileScreen();
};
TileScreen::~TileScreen()
{
    struct
    {
        Asset *p;
        int i;
    } f;
    screenOwner->Kill(this, -1);
    if (hidden)
        screenOwner->cursor->Restore();
    for (f.i = 0; f.i < 31 && mask; ++f.i)
    {
        if (mask & 1)
            screenAudio->Release(f.i);
        mask >>= 1;
    }
    f.p = assets;
    for (f.i = 0; f.i < 2; f.i++)
    {
        if (f.p->data)
            delete f.p->data;
        if (f.p->bitmap)
            delete f.p->bitmap;
        ++f.p;
    }
    for (f.i = 0; f.i < 8; f.i++)
        if (layers[f.i])
            delete layers[f.i];
    if (overlay)
        delete overlay;
    if (canvas)
        delete canvas;
    screenOwner->Reset(0, 0);
    return;
}
#endif
