#pragma pack(1)
#if RETAIL_ROUTINE == 0x4574a4
typedef unsigned char Byte;
extern "C" Byte drives[256];
struct MediaSelector
{
    Byte fields[80];
    void Init()
    {
        fields[0] = 0;
        return;
    }
    Byte Select(Byte);
};
struct GameManager
{
    int done;
    char gap[0x94];
    int cancel;
    void Stop()
    {
        cancel = 1;
        done = 1;
        return;
    }
};
extern "C"
{
    extern GameManager *cursorMgr;
    extern int quitGame;
    extern char examPath[];
    char MountDrive(Byte, int);
    char *DrivePath(Byte);
    int __cdecl sprintf(char *, const char *, ...);
    char *__cdecl strcpy(char *, const char *);
    int ExamFile(int, Byte, char *);
}
#pragma intrinsic(strcpy)
inline void Quit()
{
    quitGame = 1;
    cursorMgr->Stop();
    return;
}
inline void ReadField()
{
    return;
}
extern "C" int ExamFile(int id, Byte requested, char *path)
{
    struct
    {
        GameManager *manager;
        int response;
        Byte drive;
        char pad[3];
        MediaSelector selector;
        char root[8];
    } f;
    f.selector.Init();
    f.root[0] = 0;
    f.drive = f.selector.Select(requested);
    if (!(drives[0] & f.drive))
    {
        f.root[0] = MountDrive(f.drive, 0);
        if (!f.root[0])
        {
            f.response = 6;
            if (f.response == 6)
            {
                ReadField();
                quitGame = 1;
                f.manager = cursorMgr;
                f.manager->cancel = 1;
                f.manager->done = 1;
                ReadField();
                return 0;
            }
        }
        f.root[1] = 58;
        f.root[2] = 92;
        f.root[3] = 0;
    }
    else
        strcpy(f.root, DrivePath(f.drive));
    sprintf(path, examPath, f.root, id);
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x458254
typedef unsigned char Byte;
struct MovieState
{
    char data[20];
    int value;
    int Mode()
    {
        return value;
    }
};
struct MediaManager
{
    int done;
    char pad[0x94];
    int cancel;
};
extern "C"
{
    extern MovieState *movieState;
    extern Byte diskMasks[], availableDrives;
    extern int quitGame;
    extern MediaManager *cursorMgr;
    char MountDrive(Byte, int);
    char *DrivePath(Byte);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
}
#pragma intrinsic(strcpy, strcat)
inline void ReadField()
{
    return;
}
struct MediaSelector
{
    char root[80];
    Byte Select(Byte);
    int DataPath(int);
};
int MediaSelector::DataPath(int index)
{
    struct
    {
        MediaManager *manager;
        int response;
        Byte drive;
        char p[3];
        Byte mask;
        char pad[3];
    } f;
    if (movieState->Mode() == 3)
        f.mask = diskMasks[index * 31];
    else if (movieState->Mode() == 0)
        f.mask = 31;
    else
        f.mask = 1;
    f.drive = Select(f.mask);
    if (!(availableDrives & f.drive))
    {
        root[0] = MountDrive(f.drive, 0);
        if (!root[0])
        {
            f.response = 6;
            if (f.response == 6)
            {
                ReadField();
                quitGame = 1;
                f.manager = cursorMgr;
                f.manager->cancel = 1;
                f.manager->done = 1;
                ReadField();
                return 0;
            }
        }
        root[1] = 58;
        root[2] = 92;
        root[3] = 0;
    }
    else
        strcpy(root, DrivePath(f.drive));
    strcat(root, "DATA\\");
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x495d77
extern "C"
{
    unsigned strlen(const char *);
    void *CopyCaption(void *, const void *, unsigned);
}
#pragma intrinsic(strlen)
struct CaptionRecord
{
    int size;
    char data[16];
    char text[1];
};
struct CaptionFile
{
    char header[0x117];
    int count;
    int unused;
    CaptionRecord *records;
    void Normalize();
};
void CaptionFile::Normalize()
{
    struct
    {
        CaptionRecord *record;
        char *text;
        int length, line, i;
    } f;
    f.record = records;
    for (f.line = 0; f.line < count; ++f.line)
    {
        f.text = f.record->text;
        f.length = strlen(f.text);
        for (f.i = 0; f.i < f.length; ++f.i)
        {
            if (*f.text == 10 || *f.text == 9)
                *f.text = 32;
            if (*f.text == 13)
            {
                --f.length;
                CopyCaption(f.text, f.text + 1, f.length - f.i);
                f.record->text[f.length] = 0;
                --f.i;
                --f.text;
            }
            ++f.text;
        }
        f.record = (CaptionRecord *)((char *)f.record + f.record->size);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x495a97
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
struct CaptionAudio
{
    int State(int);
};
extern "C" CaptionAudio *captionAudio;
struct CaptionCue
{
    int size;
    unsigned time;
    int reserved, style, extra;
    char text[1];
};
struct CaptionButton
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
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void SetText(char *, int);
    char header[0x103];
    int busy, style;
    unsigned start;
    int index, count;
    CaptionCue *cue, *base;
    int sound;
    void Stop();
    void Timer(int);
};
void CaptionButton::Timer(int id)
{
    if (!busy && id == 0x154)
    {
        busy = 1;
        if (cue)
        {
            if (timeGetTime() - start >= cue->time)
            {
                style = cue->style;
                SetText(cue->text, 0);
                ++index;
                if (index < count)
                    cue = (CaptionCue *)((char *)cue + cue->size);
                else
                    cue = 0;
            }
        }
        if (sound >= 0)
        {
            int s = captionAudio->State(sound);
            if (s == 0 || s == 3)
                Stop();
        }
        busy = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4589b7
extern "C" int Magnitude(int);
inline void ReadField()
{
    return;
}
struct Control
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
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void Move(int, int);
    virtual void slot48();
    virtual void slot49();
    virtual void Text(char *, int);
    virtual void slot51();
    virtual void slot52();
    virtual void Hide();
    char pad[16];
    int left, top, right, bottom;
    int Width()
    {
        return Magnitude(right - left) + 1;
    }
    int Right()
    {
        return right;
    }
    int Left()
    {
        return left;
    }
    int Top()
    {
        return top;
    }
    void Disable();
};
struct MediaDialog : Control
{
    char data[0xdd];
    char label[128];
    int cancelVisible;
    Control *GetItem(int);
    void Setup();
};
void MediaDialog::Setup()
{
    GetItem(0x834)->Text(label, 0);
    if (!cancelVisible)
    {
        struct
        {
            Control *ctrl;
            int edge;
        } f;
        f.ctrl = GetItem(2);
        ReadField();
        f.edge = f.ctrl->right;
        ReadField();
        f.ctrl->Hide();
        f.ctrl->Disable();
        f.ctrl = GetItem(0xaca);
        ReadField();
        ReadField();
        f.ctrl->Move(f.edge - f.ctrl->Width() + 1, f.ctrl->Top());
        f.ctrl = GetItem(0x835);
        ReadField();
        ReadField();
        ReadField();
        ReadField();
        f.ctrl->Move(Left() + (Width() - f.ctrl->Width()) / 2, f.ctrl->Top());
    }
    return;
}
#endif
