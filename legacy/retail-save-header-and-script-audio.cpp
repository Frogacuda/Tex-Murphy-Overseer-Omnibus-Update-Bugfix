#pragma pack(1)
#if RETAIL_ROUTINE == 0x48b854
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int strcmp(const char *, const char *);
    extern char autosave[], defaultPlayerInit[], defaultPlayerName[];
}
inline void Field()
{
    return;
}
struct Header
{
    char version, name[64], data[157];
    unsigned char difficulty;
    char rest[33];
};
struct Player
{
    int Read(char *, Player *, int);
    void Init(char *, unsigned char);
};
extern "C" Player currentPlayer;
struct Options
{
    char pad[217], playerName[64];
    void SetPlayer(char *name)
    {
        if (name)
            strcpy(playerName, name);
        else
            playerName[0] = 0;
        return;
    }
};
extern "C" Options *gameOptions;
struct SaveSlots
{
    char version, name[32];
    int Read(char *, Header *, int);
    void Refresh();
    int Restore();
};
int SaveSlots::Restore()
{
    char path[36];
    Header info;
    if (Read(autosave, &info, 3) == -1)
        return -1;
    Field();
    if (strcmp(name, info.name))
    {
        strcpy(path, info.name);
        strcat(path, ".plr");
        Field();
        if (currentPlayer.Read(path, &currentPlayer, 1) == -1)
        {
            currentPlayer.Init(info.name, info.difficulty);
            Refresh();
            gameOptions->SetPlayer(info.name);
            Field();
            if (currentPlayer.Read(path, &currentPlayer, 1) == -1)
            {
                currentPlayer.Init(defaultPlayerInit, info.difficulty);
                Refresh();
                gameOptions->SetPlayer(defaultPlayerName);
            }
        }
        else
            gameOptions->SetPlayer(info.name);
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x48bda2
typedef unsigned char Byte;
struct Header
{
    Byte version;
    char name[64];
    Byte location;
    short year;
    Byte month, day, hour, minute, second;
    char description[144];
    short scene, position;
    Byte mode, difficulty;
    short room;
    char reserved[31];
};
struct DateParts
{
    int second, minute, hour, day, month, year;
};
struct Player
{
    Byte version;
    char name[64];
};
struct Files
{
    void *Open(char *, int);
    void Write(void *, void *, int);
    void Close(void *);
};
extern "C"
{
    void *memset(void *, int, unsigned int);
    char *strncpy(char *, const char *, unsigned int);
    char *strcpy(char *, const char *);
    long time(long *);
    DateParts *localtime(long *);
    int _chdir(const char *);
    extern char gameDir[], parentSaveDir[];
    extern Byte difficultyMode;
    extern Player currentPlayer;
    extern Files *saveFiles;
}
struct GameData
{
    short scene;
    Byte gap;
    short position;
    Byte mode;
    char reserved[7];
    short room;
    char pad[186];
    Byte location;
    Byte remaining[0x1f00 - 0xca];
};
struct SaveSlots
{
    char pad[256];
    GameData data;
    int Write(char *, char *);
};
int SaveSlots::Write(char *name, char *description)
{
    struct
    {
        int result;
        Header header;
        void *file;
        long now;
        DateParts *date;
    } f;
    memset(&f.header, 0, sizeof(Header));
    strcpy(f.header.name, currentPlayer.name);
    f.header.version = 1;
    f.header.difficulty = difficultyMode;
    f.header.location = data.location;
    f.header.scene = data.scene;
    f.header.position = data.position;
    f.header.mode = data.mode;
    f.header.room = data.room;
    if (description)
        strncpy(f.header.description, description, 143);
    f.now = time(0);
    f.date = localtime(&f.now);
    f.header.year = f.date->year;
    f.header.month = f.date->month;
    f.header.day = f.date->day;
    f.header.hour = f.date->hour;
    f.header.minute = f.date->minute;
    f.header.second = f.date->second;
    f.result = -1;
    if (!_chdir(gameDir))
    {
        f.file = saveFiles->Open(name, 32);
        if (f.file)
        {
            saveFiles->Write(f.file, &f.header, 256);
            saveFiles->Write(f.file, &data, 0x1f00);
            saveFiles->Close(f.file);
            f.result = 0;
        }
        _chdir(parentSaveDir);
    }
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x451573
typedef unsigned char Byte;
inline void Field()
{
    return;
}
struct AudioBank
{
    void *Find(int);
};
struct Mixer
{
    int Attach(void *, int, int);
    void SetVolume(int, float);
    void Start(int);
};
struct AudioConfig
{
    char pad[29];
    int volume, mute;
    char mid[224];
    int disabled;
    int Disabled()
    {
        return disabled;
    }
    int Muted()
    {
        return mute;
    }
    int Level()
    {
        if (Disabled() || Muted())
            return 0;
        return volume;
    }
};
extern "C"
{
    extern AudioConfig *soundSettings;
    extern AudioBank *soundBank;
    extern Mixer *mixer;
    extern int soundSlots[];
    extern double volumeScale;
}
struct AudioScript
{
    char pre[20];
    Byte *cursor;
    Byte Decode(int);
    void Play();
};
void AudioScript::Play()
{
    struct
    {
        Byte *arg;
        int slot;
        Byte id;
        char gap[3];
        void *sample;
        int volume;
    } f;
    f.arg = cursor++;
    Field();
    f.id = Decode(*f.arg);
    f.sample = soundBank->Find(f.id);
    if (!f.sample)
        return;
    f.slot = mixer->Attach(f.sample, 1, -1);
    if (f.slot >= 0)
    {
        soundSlots[f.slot] = f.id;
        Field();
        if (soundSettings->disabled || soundSettings->Muted())
            f.volume = 0;
        else
        {
            f.volume = soundSettings->volume;
            Field();
        }
        mixer->SetVolume(f.slot, (float)((double)(float)f.volume / volumeScale));
        mixer->Start(f.slot);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47ca7a
struct Shade
{
    unsigned value;
};
struct Window;
class Canvas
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
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    short unused;
    unsigned short flags : 3, blend : 1, pen : 4, other : 8;
    char tail[0x74];
    unsigned ink;
    void Mode(int, int);
    void Draw(int, int, int, int);
};
inline void Field()
{
    return;
}
struct WinMan
{
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
class Overlay
{
  public:
    void Erase();
    void Reset();
    void State(int);
};
struct OverlayPanel
{
    char pad[0x139];
    Overlay *items[36];
    int selected, state;
    void Clear();
};
void OverlayPanel::Clear()
{
    struct
    {
        int old, ink;
        Shade magenta;
        Canvas *c;
    } f;
    if (selected >= 0)
    {
        f.c = graphicsWinMan->BeginPaint(0);
        f.ink = f.c->Color(&f.magenta, 255, 0, 255)->value;
        f.c->ink = f.ink;
        Field();
        f.old = f.c->blend;
        f.c->blend = 1;
        f.c->Mode(f.c->pen, -1);
        Field();
        f.c->Mode(0, -1);
        items[selected]->Erase();
        items[selected]->Reset();
        items[selected]->State(0);
        graphicsWinMan->EndPaint();
        selected = -1;
        state = 0;
    }
    return;
}
#endif
