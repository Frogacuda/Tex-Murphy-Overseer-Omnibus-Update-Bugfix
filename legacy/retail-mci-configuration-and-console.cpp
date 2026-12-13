#pragma pack(1)
#if RETAIL_ROUTINE == 0x428658
struct Device
{
    char header[64];
    int type;
    char name[48];
};
struct PlaybackOptions
{
    char hdr[0x184];
    int type;
    char name[32];
    int selection;
};
extern "C"
{
    extern PlaybackOptions *playbackOptions;
    extern char mciDatabase[], dvdDevice[];
    Device *LoadDevices(char *, int *);
    int ChooseDevice(Device *, int);
    char *strncpy(char *, const char *, unsigned);
    void ReleaseDevices(void *);
}
inline void EndField()
{
    return;
}
extern "C"
{
    extern Device *mciDevices;
    extern int mciCount;
    extern char mciDefaultName428658[], mciListFile[];
}
struct MciStrings
{
    char *Get(int, char *, int);
};
struct MciCombo
{
    void Add(char *, int);
    void Select(int);
};
extern "C" MciStrings *strings;
extern "C" void SetMciSelection(int index)
{
    struct
    {
        PlaybackOptions *deviceName;
        char *name;
        PlaybackOptions *defaultName, *indexOption, *typeOption;
        int type;
        PlaybackOptions *defaultIndex, *defaultType;
        int selected;
    } f;
    if (!mciDevices)
        return;
    if (index <= 0)
    {
        f.defaultType = playbackOptions;
        f.defaultType->type = 0;
        EndField();
        f.defaultName = playbackOptions;
        strncpy(f.defaultName->name, mciDefaultName428658, 32);
        f.defaultName->name[31] = 0;
        EndField();
        f.defaultIndex = playbackOptions;
        f.defaultIndex->selection = -1;
        EndField();
    }
    else
    {
        f.selected = index - 1;
        f.type = mciDevices[f.selected].type;
        f.typeOption = playbackOptions;
        f.typeOption->type = f.type;
        EndField();
        f.name = mciDevices[f.selected].name;
        f.deviceName = playbackOptions;
        strncpy(f.deviceName->name, f.name, 32);
        f.deviceName->name[31] = 0;
        EndField();
        f.indexOption = playbackOptions;
        f.indexOption->selection = f.selected;
        EndField();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x428411
struct Device
{
    char header[64];
    int type;
    char name[48];
};
struct PlaybackOptions
{
    char hdr[0x184];
    int type;
    char name[32];
    int selection;
};
extern "C"
{
    extern PlaybackOptions *playbackOptions;
    extern char mciDatabase[], dvdDevice[];
    Device *LoadDevices(char *, int *);
    int ChooseDevice(Device *, int);
    char *strncpy(char *, const char *, unsigned);
    void ReleaseDevices(void *);
}
inline void EndField()
{
    return;
}
extern "C"
{
    extern Device *mciDevices;
    extern int mciCount;
    extern char mciDefaultName428411[], mciListFile[];
}
struct MciStrings
{
    char *Get(int, char *, int);
};
struct MciCombo
{
    void Add(char *, int);
    void Select(int);
};
extern "C" MciStrings *strings;
extern "C" int FillMciList(MciCombo *combo)
{
    struct
    {
        PlaybackOptions *deviceName;
        char *name;
        PlaybackOptions *defaultName, *indexOption, *typeOption;
        int type;
        PlaybackOptions *defaultIndex, *defaultType;
        char label[80];
        int i, selected;
    } f;
    mciDevices = LoadDevices(mciListFile, &mciCount);
    if (!mciDevices)
        return -1;
    f.selected = playbackOptions->selection;
    EndField();
    if (f.selected <= -2)
    {
        f.selected = ChooseDevice(mciDevices, mciCount);
        if (f.selected < 0)
        {
            f.selected = -1;
            f.defaultType = playbackOptions;
            f.defaultType->type = 0;
            EndField();
            f.defaultName = playbackOptions;
            strncpy(f.defaultName->name, mciDefaultName428411, 32);
            f.defaultName->name[31] = 0;
            EndField();
            f.defaultIndex = playbackOptions;
            f.defaultIndex->selection = f.selected;
            EndField();
        }
        else
        {
            f.type = mciDevices[f.selected].type;
            f.typeOption = playbackOptions;
            f.typeOption->type = f.type;
            EndField();
            f.name = mciDevices[f.selected].name;
            f.deviceName = playbackOptions;
            strncpy(f.deviceName->name, f.name, 32);
            f.deviceName->name[31] = 0;
            EndField();
            f.indexOption = playbackOptions;
            f.indexOption->selection = f.selected;
            EndField();
        }
    }
    strings->Get(0x3e96, f.label, 80);
    combo->Add(f.label, 0);
    for (f.i = 0; f.i < mciCount; ++f.i)
        combo->Add(mciDevices[f.i].header, 0);
    combo->Select(f.selected + 1);
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x447e44
struct MovieHeader
{
    char prefix[10];
    unsigned short count;
};
struct MovieTrack
{
    char data[35];
    MovieHeader *info;
    void Step(int);
    int Position();
};
struct MouseState
{
    void Hold(int);
    void Release();
};
struct VideoSurface
{
    char p[8];
    int width, height;
    int Width()
    {
        return width;
    }
    int Height()
    {
        return height;
    }
    void Draw(int, int, void *);
};
struct ScreenManager
{
    char pre[0x1c];
    VideoSurface *screen;
    char reserved[0xb4];
    MouseState *mouse;
    VideoSurface *Begin(void *);
    void End();
};
extern "C" ScreenManager *cursorMgr;
extern "C" int Magnitude(int);
inline void ReadField()
{
    return;
}
struct Stamp
{
    void Show(int);
    void Position(int);
};
struct MovieView
{
    char pad[20];
    int left, top, right, bottom;
    char space[0x165];
    MovieTrack *movie;
    void *picture;
    char gap[8];
    Stamp stamp;
    int Width()
    {
        return Magnitude(right - left) + 1;
    }
    int Height()
    {
        return Magnitude(bottom - top) + 1;
    }
    void Restore();
};
void MovieView::Restore()
{
    struct
    {
        VideoSurface *s;
        int i, count;
    } f;
    if (movie)
    {
        cursorMgr->mouse->Hold(1);
        ReadField();
        f.count = movie->info->count;
        ReadField();
        for (f.i = 1; (f.count * 1) >= f.i; ++f.i)
            movie->Step(0);
        cursorMgr->mouse->Release();
        stamp.Position(movie->Position());
    }
    else if (picture)
    {
        f.s = cursorMgr->Begin(0);
        ReadField();
        ReadField();
        ReadField();
        ReadField();
        f.s->Draw((cursorMgr->screen->Width() - Width()) / 2, (cursorMgr->screen->Height() - Height()) / 2, picture);
        cursorMgr->End();
        stamp.Show(0);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x42878c
struct MciFile;
struct MciRecord
{
    char label[64];
    int type;
    char name[16], description[32];
};
extern "C"
{
    MciFile *fopen(const char *, const char *);
    char *fgets(char *, int, MciFile *);
    int fclose(MciFile *);
    int _strnicmp(const char *, const char *, unsigned);
    int atoi(const char *);
    int isdigit(int);
    int ReadMciNumber(char *);
    void *AllocateRecords(unsigned);
    void *memset(void *, int, unsigned);
    extern char mciReadMode[], mciNumberKey[];
}
#pragma intrinsic(memset)
inline void FinishRecord()
{
    return;
}
extern "C" MciRecord *ReadMciDatabase(char *path, int *count)
{
    struct
    {
        MciFile *file;
        char *read;
        MciRecord *records;
        int capacity;
        char line[256];
        char *write;
        int index;
    } f;
    f.capacity = 0;
    f.index = 0;
    f.records = 0;
    f.index = 0;
    f.file = fopen(path, mciReadMode);
    if (f.file)
    {
        while (fgets(f.line, 255, f.file))
        {
            if (!_strnicmp(mciNumberKey, f.line, 6))
            {
                if (!f.records)
                {
                    f.capacity = atoi(f.line + 7);
                    if (f.capacity > 0 && f.capacity < 5000)
                    {
                        f.records = (MciRecord *)AllocateRecords(f.capacity * sizeof(MciRecord));
                        if (f.records)
                            memset(f.records, 0, f.capacity * sizeof(MciRecord));
                    }
                }
            }
            else if (f.line[0] == 34)
            {
                if (f.records && f.index < f.capacity)
                {
                    f.read = f.line + 1;
                    f.write = f.records[f.index].label;
                    for (; *f.read != 34 && *f.read != 10 && *f.read != 13; ++f.read, ++f.write)
                        *f.write = *f.read;
                    while (!isdigit(*f.read) && *f.read != 10 && *f.read != 13)
                        ++f.read;
                    f.records[f.index].type = ReadMciNumber(f.read);
                    while (*f.read != 34)
                    {
                        if (*f.read == 10 && *f.read == 13)
                            goto nextLine;
                        ++f.read;
                    }
                    ++f.read;
                    f.write = f.records[f.index].name;
                    for (; *f.read != 34 && *f.read != 10 && *f.read != 13; ++f.read, ++f.write)
                        *f.write = *f.read;
                    ++f.read;
                    while (*f.read != 34)
                    {
                        if (*f.read == 10 && *f.read == 13)
                            goto nextLine;
                        ++f.read;
                    }
                    ++f.read;
                    f.write = f.records[f.index].description;
                    for (; *f.read != 34 && *f.read != 10 && *f.read != 13; ++f.read, ++f.write)
                        *f.write = *f.read;
                    ++f.index;
                }
            nextLine:;
            }
            else
            {
            }
        }
        fclose(f.file);
        *count = f.index;
        return f.records;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x428bb5
extern "C" int isspace(int);
extern "C" int atoi(const char *);
extern "C" int ParseMciNumber(const char *p)
{
    struct
    {
        int done, value;
    } f;
    f.value = 0;
    f.done = 0;
    while (isspace(*p))
        ++p;
    if (*p == 48 && (p[1] == 120 || p[1] == 88))
    {
        p += 2;
        while (!f.done)
        {
            switch (*p)
            {
            case 48:
            case 49:
            case 50:
            case 51:
            case 52:
            case 53:
            case 54:
            case 55:
            case 56:
            case 57:
                f.value = (*p - 48) + (f.value << 4);
                break;
            case 65:
            case 66:
            case 67:
            case 68:
            case 69:
            case 70:
                f.value = (*p - 65) + (f.value << 4) + 10;
                break;
            case 97:
            case 98:
            case 99:
            case 100:
            case 101:
            case 102:
                f.value = (*p - 97) + (f.value << 4) + 10;
                break;
            default:
                f.done = 1;
                break;
            }
            ++p;
        }
    }
    else
        f.value = atoi(p);
    return f.value;
}
#endif

#if RETAIL_ROUTINE == 0x407b66
struct Console;
struct GameTask
{
    void Start(Console *, int);
};
struct MenuAudio
{
    void End(int);
};
struct MenuScript
{
    char data[0x98d];
    int entry;
    int Entry()
    {
        return entry;
    }
    void Clear()
    {
        entry = -1;
        return;
    }
};
struct ControlEvent
{
    char pad[36];
    int id;
    int Id()
    {
        return id;
    }
};
extern "C"
{
    extern GameTask *gameTask;
    extern MenuAudio *pageAudio;
    extern MenuScript *script;
    void ConsoleOption2(Console *);
    void ConsoleOption3(Console *);
    void RunTask(int);
    void OpenNetwork();
}
inline void ReadField()
{
    return;
}
struct Console
{
    char pad[0x90];
    int mode;
    int Alternate()
    {
        return mode == 6 ? 1 : 0;
    }
    void Suspend(int);
    void Resume(int, int);
    void OnChoice(ControlEvent *, int);
    void Option0();
    void Option1();
    void Option4();
    void Option5();
    void Option7();
    void Option8();
};
void Console::OnChoice(ControlEvent *event, int value)
{
    pageAudio->End(script->Entry());
    script->Clear();
    switch (event->Id())
    {
    case 8:
        Option8();
        break;
    case 0:
        Option0();
        break;
    case 1:
        Option1();
        break;
    case 2:
        Suspend(1);
        ReadField();
        ConsoleOption2(this);
        if (Alternate())
            Resume(1, 1);
        break;
    case 3:
        Suspend(1);
        ReadField();
        ConsoleOption3(this);
        if (Alternate())
            Resume(1, 1);
        break;
    case 4:
        Option4();
        break;
    case 5:
        Option5();
        break;
    case 6:
        Suspend(1);
        gameTask->Start(this, 30);
        RunTask(0);
        if (Alternate())
            Resume(1, 1);
        break;
    case 7:
        Option7();
        break;
    case 9:
        Suspend(1);
        OpenNetwork();
        break;
    }
    return;
}
#endif
