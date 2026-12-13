// Steam movie routines before the in-place edits modeled in SteamBridge.asm.
// Provisional class and member names reflect observed behavior and offsets.
// Full-width masks preserve operand selection in the original MSVC x86 output.

extern "C"
{
    __declspec(dllimport) unsigned long __stdcall mciSendCommandA(unsigned int device, unsigned int message,
                                                                  unsigned long flags, unsigned long parameters);
    __declspec(dllimport) int __stdcall mciGetErrorStringA(unsigned long error, char *buffer, unsigned int length);

    __declspec(dllimport) void __stdcall OutputDebugStringA(const char *description);
    __declspec(dllimport) int __cdecl wsprintfA(char *buffer, const char *format, ...);
    int __cdecl toupper(int value);
    int __cdecl strcmp(const char *left, const char *right);
    char *__cdecl strcat(char *destination, const char *source);
    void __cdecl _splitpath(const char *path, char *drive, char *directory, char *name, char *extension);
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    void *__cdecl memset(void *target, int value, unsigned int count);
    unsigned int __cdecl strlen(const char *value);
    char *__cdecl strcpy(char *target, const char *source);
    int __cdecl _stricmp(const char *left, const char *right);
}
#pragma intrinsic(strlen, strcpy, memset, strcmp, strcat)

enum MediaType
{
    UnknownMedia = 0,
    AviMedia = 2,
    MpegMedia = 3,
    MdiMedia = 4,
    WaveMedia = 5,
    VobMedia = 6,
    CdAudioMedia = 7
};

enum MciMessage
{
    OpenDevice = 0x803,
    CloseDevice = 0x804,
    PlayDevice = 0x806,
    SeekDevice = 0x807,
    StopDevice = 0x808,
    PauseDevice = 0x809,
    SetDevice = 0x80D,
    SystemInfo = 0x810,
    ReadStatus = 0x814,
    SetWindow = 0x841,
    PutRectangle = 0x842,
    WhereRectangle = 0x843,
    FreezeVideo = 0x844,
    UnfreezeVideo = 0x845,
    ResumeDevice = 0x855,
    SetAudio = 0x873
};

enum MciFlag
{
    Notify = 0x1,
    Wait = 0x2,
    From = 0x4,
    To = 0x8,
    SeekToStart = 0x100,
    OpenElement = 0x200,
    OpenType = 0x2000,
    SystemInfoQuantity = 0x100,
    SystemInfoName = 0x400,
    OpenWindowStyle = 0x10000,
    OpenParentWindow = 0x20000,
    StatusItem = 0x100,
    StatusNominal = 0x20000,
    Rectangle = 0x10000,
    PutSource = 0x20000,
    PutDestination = 0x40000,
    PutVideo = 0x100000,
    PutWindow = 0x200000,
    WindowHandle = 0x10000,
    SetAudioItem = 0x800000,
    SetAudioValue = 0x1000000
};

enum DigitalVideoItem
{
    VolumeItem = 0x4002,
    StatusWindow = 0x4001,
    StatusVolume = 0x4019,
    StatusLength = 1,
    StatusPosition = 2,
    StatusMode = 4,
    CompletionMode = 0x20D
};

enum ClipState
{
    Closed = 0,
    Stopped = 1,
    Playing = 2,
    Paused = 3
};
enum TimeFormat
{
    Milliseconds = 0,
    Frames = 3,
    Bytes = 8,
    SetTimeFormat = 0x400
};
struct MediaRect
{
    long left, top, right, bottom;
    long Left()
    {
        return left;
    }
    long Top()
    {
        return top;
    }
    void SetRight(long value)
    {
        right = value;
    }
    void SetBottom(long value)
    {
        bottom = value;
    }
    static void SetRight(MediaRect &value, long right)
    {
        value.right = right;
    }
    static void SetBottom(MediaRect &value, long bottom)
    {
        value.bottom = bottom;
    }
};
struct WindowParameters
{
    unsigned long callback;
    void *window;
    unsigned int show;
    const char *title;
};
struct SeekParameters
{
    unsigned long callback, position;
};
struct PlayParameters
{
    unsigned long callback, from, to;
};
struct SetParameters
{
    unsigned long callback, timeFormat, audio;
};
struct ModeParameters
{
    unsigned long callback, result, item, track;
};
struct SystemInfoParameters
{
    unsigned long callback;
    void *result;
    unsigned long size;
    unsigned long number;
    unsigned int deviceType;
};
struct PutParameters
{
    unsigned long callback;
    MediaRect rectangle;
};
struct StatusParameters
{
    unsigned long callback, result, item, track;
    void *drive;
    unsigned long reference;
};
struct SetAudioParameters
{
    unsigned long callback, item, value, over;
    char *algorithm;
    char *quality;
};

char extensionAvi[] = ".AVI";
char extensionMpg[] = ".MPG";
char extensionWav[] = ".WAV";
char extensionMdi[] = ".MDI";
char extensionVob[] = ".VOB";
char extensionCda[] = ".CDA";

int __cdecl MediaTypeFromPath(const char *name)
{
    int result = UnknownMedia;
    if (name)
    {
        const char *extension = strlen(name) - 4 + name;
        while (*extension != '.' && *extension)
        {
            ++extension;
        }
        if (*extension == '.')
        {
            if (!_stricmp(extension, extensionAvi))
            {
                result = AviMedia;
            }
            else if (!_stricmp(extension, extensionMpg))
            {
                result = MpegMedia;
            }
            else if (!_stricmp(extension, extensionWav))
            {
                result = WaveMedia;
            }
            else if (!_stricmp(extension, extensionMdi))
            {
                result = MdiMedia;
            }
            else if (!_stricmp(extension, extensionVob))
            {
                result = VobMedia;
            }
            else if (!_stricmp(extension, extensionCda))
            {
                result = CdAudioMedia;
            }
        }
    }
    return result;
}

int __cdecl CloseMciDevice(unsigned short device)
{
    unsigned long callback;
    if (device)
    {
        mciSendCommandA(device, CloseDevice, 0, (unsigned long)&callback);
    }
    return 1;
}

#pragma pack(push, 1)
class MciClip
{
    char path[0x80];
    unsigned long lastError;
    int type;
    int active;
    unsigned short device;
    int reserved8e;
    void *window;
    MediaRect destinationArea;
    MediaRect videoArea;
    int digitalVideo;
    int windowConfigured;
    MediaRect cachedRectangle;
    int rectangleCached;
    int compactPlayback, playbackOption;
    unsigned long enumerationIndex;
    unsigned long enumerationCount;
    char alternatePath[0x40];
    int alternatePathOption, playbackState;
    unsigned short OpenAlternate();
    void StopAlternate();
    void CloseAlternate();

    int IsDigitalVideo()
    {
        return digitalVideo;
    }
    void SetDigitalVideo(int value)
    {
        digitalVideo = value;
    }
    int IsActive()
    {
        return active ? 1 : 0;
    }
    int IsPlayingState()
    {
        return active == Playing ? 1 : 0;
    }
    int IsPausedState()
    {
        return active == Paused ? 1 : 0;
    }
    int IsStoppedState()
    {
        return active == Stopped ? 1 : 0;
    }
    int CanSeek()
    {
        return (active == Stopped || active == Paused) ? 1 : 0;
    }

  public:
    MciClip(int requestedType, const char *name, void *owner, long left, long top, long right, long bottom, int compact,
            int option);
    ~MciClip();
    int Play(unsigned long callback);
    int Close();
    int PutDestinationRect(long left, long top, long right, long bottom);
    int PutWindowRect(long left, long top, long right, long bottom);
    unsigned long GetVolume(int nominal);
    int SetVolume(unsigned long volume);
    unsigned long GetLastError();
    int GetErrorText(char *buffer, unsigned int length);
    int FormatStartPosition(char *buffer, long position);
    int FormatEndPosition(char *buffer, long position);
    int FormatPlaybackRange(char *buffer, long start, long end);
    void GetVideoDimensions(long *width, long *height);

    int CacheRectangle(MediaRect rectangle);
    int GetCachedRectangle(MediaRect *rectangle);
    int CacheRectangle(long left, long top, long right, long bottom);
    void CenterCachedRectangle();
    int SetAlternatePath(const char *name, int option);
    int SetupMciSurface(void *surface, int option);
    void ConfigureWindow(unsigned long callback);
    int Pause(unsigned long callback);
    int Resume(unsigned long callback);
    int SeekToStartPosition(unsigned long callback);
    int SeekToFrame(unsigned long frame, unsigned long callback);
    int SeekToTime(unsigned long time, unsigned long callback);
    int PlayFromTime(unsigned long time, unsigned long callback);
    int Stop(unsigned long callback);
    int IsDevicePlaying();
    long GetFramePosition(unsigned long callback);
    long GetTimePosition(unsigned long callback);
    int SeekToByte(unsigned long value, unsigned long callback);
    long GetBytePosition(unsigned long callback);
    int Reopen();
    int HasDevice(const char *name);
    int FirstDigitalVideoDevice(char *name);
    int NextDigitalVideoDevice(char *name);
    int Open(int requestedType, const char *name, void *owner, long left, long top, long right, long bottom,
             int compact, int option);
    int GetPlaybackWindow();
};
#pragma pack(pop)

char startFrameFormat[] = "Start: %d";
char startTimeFormat[] = "Start: %d.%03d";
char startPositionUnavailable[] = " ";
char endFrameFormat[] = "End: %d";
char endTimeFormat[] = "End: %d.%03d";
char endPositionNegative[] = " ";
char endPositionUnavailable[] = " ";
char rangeFormat[] = "%s  %s";

#pragma pack(push, 1)
struct MediaDriverConfig
{
    unsigned char unknown000[0x21];
    int muteMovieAudio;
    unsigned char unknown025[8];
    int movieVolume;
    unsigned char unknown031[0xD0];
    int movieVolumeScale;
    int muteMovieVolume;
    unsigned char unknown109[0xC];
    int decodeBeforeUnlock;
    unsigned char unknown119[0xBB];
    unsigned long dvdFlags;
    char dvdDeviceType[1];
    const char *DvdDeviceType()
    {
        return dvdDeviceType;
    }
    unsigned long DvdFlags()
    {
        return dvdFlags;
    }
    int DecodeBeforeUnlock()
    {
        return decodeBeforeUnlock;
    }
    int MuteMovieAudio()
    {
        return muteMovieAudio;
    }
    int MovieVolume()
    {
        return movieVolume;
    }
    int MovieVolumeScale()
    {
        return movieVolumeScale;
    }
    int MuteMovieVolume()
    {
        return muteMovieVolume;
    }
};
#pragma pack(pop)
extern MediaDriverConfig *mediaDriverConfig;

char deviceAvi[] = "avivideo";
char deviceMpeg[] = "mpegvideo";
char deviceMidi[] = "sequencer";
char deviceWave[] = "waveaudio";
char deviceDvd[] = "dvdvideo";
char deviceCd[] = "cdaudio";

struct OpenParameters
{
    unsigned long callback;
    unsigned int device;
    const char *type;
    const char *element;
    const char *alias;
    unsigned long windowStyle;
    void *parentWindow;
};

unsigned short __cdecl OpenMciDevice(int type, void *parent, const char *element)
{
    struct
    {
        char message[256];
        OpenParameters *dvd;
        unsigned long error;
        unsigned long flags;
        OpenParameters *parameters;
        unsigned long buffer[20];
        unsigned short device;
    } request;
    request.device = 0;
    request.flags = OpenType | OpenElement;
    memset(request.buffer, 0, sizeof(request.buffer));
    request.parameters = (OpenParameters *)request.buffer;
    request.parameters->element = element;

    switch (type)
    {
    case AviMedia:
        request.parameters->type = deviceAvi;
        break;
    case MpegMedia:
        request.parameters->type = deviceMpeg;
        break;
    case MdiMedia:
        request.parameters->type = deviceMidi;
        break;
    case WaveMedia:
        request.parameters->type = deviceWave;
        break;
    case VobMedia:
        request.dvd = request.parameters;
        request.dvd->type = mediaDriverConfig->DvdDeviceType();
        if (!request.dvd->type[0])
        {
            request.dvd->type = deviceDvd;
        }
        request.flags |= OpenParentWindow;
        request.dvd->parentWindow = parent;
        request.flags |= OpenWindowStyle;
        request.dvd->windowStyle = 0x40000000UL;
        break;
    case CdAudioMedia:
        request.parameters->type = deviceCd;
        break;
    case 1:; // Keep the explicit unsupported type in the VC4.2 jump table.
    default:
        return request.device;
    }

    request.error = mciSendCommandA(0, OpenDevice, request.flags | Wait, (unsigned long)request.buffer);
    if (!request.error)
    {
        request.device = (unsigned short)request.buffer[1];
    }
    else
    {
        request.message[0] = 0;
        mciGetErrorStringA(request.error, request.message, 256);
        OutputDebugStringA(request.message);
    }
    return request.device;
}
extern int playbackComplete;
extern unsigned long playbackWindow;
int MciClip::FormatStartPosition(char *buffer, long position)
{
    if (buffer)
    {
        if (IsActive())
        {
            if (IsDigitalVideo())
            {
                wsprintfA(buffer, startFrameFormat, position);
            }
            else
            {
                wsprintfA(buffer, startTimeFormat, position / 1000, position % 1000);
            }
            return 1;
        }
        else
        {
            strcpy(buffer, startPositionUnavailable);
        }
    }
    return 0;
}

int MciClip::FormatEndPosition(char *buffer, long position)
{
    if (buffer)
    {
        if (IsActive())
        {
            if (position >= 0)
            {
                if (IsDigitalVideo())
                {
                    wsprintfA(buffer, endFrameFormat, position);
                }
                else
                {
                    wsprintfA(buffer, endTimeFormat, position / 1000, position % 1000);
                }
            }
            else
            {
                strcpy(buffer, endPositionNegative);
            }
            return 1;
        }
        else
        {
            strcpy(buffer, endPositionUnavailable);
        }
    }
    return 0;
}

int MciClip::FormatPlaybackRange(char *buffer, long start, long end)
{
    if (buffer)
    {
        struct
        {
            char start[32];
            char end[32];
        } text;
        FormatStartPosition(text.start, start);
        FormatEndPosition(text.end, end);
        wsprintfA(buffer, rangeFormat, text.start, text.end);
        return 1;
    }
    return 0;
}

MciClip::~MciClip()
{
    if (IsActive())
    {
        Close();
    }
}

int MciClip::Close()
{
    int closed = 0;
    if (device)
    {
        CloseMciDevice(device);
        closed = 1;
    }
    if (mediaDriverConfig->DvdFlags() & 0x8000)
    {
        StopAlternate();
        CloseAlternate();
    }
    windowConfigured = 0;
    device = 0;
    active = 0;
    return closed;
}

int MciClip::PutDestinationRect(long left, long top, long right, long bottom)
{
    if (IsDigitalVideo() && window)
    {
        PutParameters parameters;
        parameters.rectangle.left = left;
        parameters.rectangle.top = top;
        parameters.rectangle.right = right;
        parameters.rectangle.bottom = bottom;
        lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutDestination, (unsigned long)&parameters);
        if (!lastError)
        {
            return 1;
        }
    }
    return 0;
}

unsigned long MciClip::GetVolume(int nominal)
{
    if (IsDigitalVideo() && window)
    {
        struct
        {
            unsigned long flags;
            StatusParameters parameters;
        } request;
        request.flags = StatusItem;
        if (nominal)
        {
            request.flags |= StatusNominal;
        }
        request.parameters.item = StatusVolume;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.parameters);
        if (!lastError)
        {
            return request.parameters.result;
        }
    }
    return 0;
}

unsigned long MciClip::GetLastError()
{
    return lastError;
}

int MciClip::GetErrorText(char *buffer, unsigned int length)
{
    if (lastError)
    {
        return mciGetErrorStringA(lastError, buffer, (unsigned short)length);
    }
    return 0;
}

inline void SetSmackCaptionBounds(MediaRect &rectangle)
{
    if (0)
    {
        // The retail build leaves this branch empty.
    }
    rectangle.top = 0;
    rectangle.bottom = 400;
}

int MciClip::GetCachedRectangle(MediaRect *rectangle)
{
    if (IsDigitalVideo() && rectangleCached && rectangle)
    {
        *rectangle = cachedRectangle;
        return 1;
    }
    return 0;
}

inline void ClearResumeRectangle(MediaRect &rectangle)
{
    rectangle.left = rectangle.top = rectangle.right = rectangle.bottom = 0;
}

int MciClip::CacheRectangle(long left, long top, long right, long bottom)
{
    if (IsDigitalVideo())
    {
        cachedRectangle.left = left;
        cachedRectangle.top = top;
        cachedRectangle.right = right;
        cachedRectangle.bottom = bottom;
        rectangleCached = 1;
    }
    return 0;
}

void MciClip::ConfigureWindow(unsigned long)
{
    if (IsDigitalVideo() && window)
    {
        if (mediaDriverConfig->DvdFlags() & 0x8000)
        {
            windowConfigured = 1;
            return;
        }
        struct
        {
            WindowParameters placement;
            PutParameters put;
        } request;
        if (mediaDriverConfig->DvdFlags() & 1)
        {
            request.placement.window = 0;
        }
        else
        {
            request.placement.window = window;
        }
        lastError = mciSendCommandA(device, SetWindow, WindowHandle, (unsigned long)&request.placement);
        if (!lastError)
        {
            if (rectangleCached)
            {
                request.put.rectangle = cachedRectangle;
                if (mediaDriverConfig->DvdFlags() & 0x41)
                {
                    lastError =
                        mciSendCommandA(device, PutRectangle, Rectangle | PutVideo, (unsigned long)&request.put);
                }
                else
                {
                    lastError =
                        mciSendCommandA(device, PutRectangle, Rectangle | PutSource, (unsigned long)&request.put);
                }
            }
            request.put.rectangle = destinationArea;
            lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutDestination, (unsigned long)&request.put);
            if (!lastError)
            {
                if (mediaDriverConfig->DvdFlags() & 1)
                {
                    request.placement.window = 0;
                }
                else
                {
                    request.placement.window = window;
                }
                lastError = mciSendCommandA(device, SetWindow, WindowHandle, (unsigned long)&request.placement);
                windowConfigured = 1;
            }
        }
    }
}

// The pre-edit flags slot is unused by the replacement TexPause call.
int MciClip::Pause(unsigned long callback)
{
    if (!windowConfigured)
    {
        ConfigureWindow(callback);
    }
    if (IsPlayingState())
    {
        struct
        {
            unsigned long flags, notification;
        } request;

        lastError = mciSendCommandA(device, PauseDevice, request.flags, (unsigned long)&request.notification);
        if (!lastError)
        {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int MciClip::Resume(unsigned long callback)
{
    if (!windowConfigured)
    {
        ConfigureWindow(callback);
    }
    if (IsPausedState())
    {
        struct
        {
            unsigned long flags, notification;
        } request;
        request.flags = 0;
        lastError = mciSendCommandA(device, ResumeDevice, request.flags, (unsigned long)&request.notification);
        if (!lastError)
        {
            active = Playing;
            return 1;
        }
    }
    return 0;
}

// DVD inventory name. The test is for MCI_MODE_STOP, consuming completion.
int MciClip::IsDevicePlaying()
{
    int playing = 0;
    if (IsActive())
    {
        if (mediaDriverConfig->DvdFlags() & 0x200)
        {
            if (playbackComplete)
            {
                playbackComplete = 0;
                playing = 1;
            }
            return playing;
        }
        ModeParameters mode;
        mode.item = StatusMode;
        lastError = mciSendCommandA(device, ReadStatus, StatusItem, (unsigned long)&mode);
        if (!lastError && mode.result == CompletionMode)
        {
            playing = 1;
        }
    }
    return playing;
}

int MciClip::Open(int requestedType, const char *name, void *owner, long left, long top, long right, long bottom,
                  int compact, int option)
{
    struct
    {
        PutParameters source;
        unsigned short opened;
    } request;
    window = owner;
    type = requestedType;
    strcpy(path, name);
    rectangleCached = 0;
    compactPlayback = compact;
    playbackOption = option;
    if (!type)
    {
        type = MediaTypeFromPath(path);
        if (!type)
        {
            return 0;
        }
    }

    if (mediaDriverConfig->DvdFlags() & 0x8000)
        request.opened = OpenAlternate();
    else
        request.opened = OpenMciDevice(type, window, path);
    if (request.opened)
    {
        device = request.opened;
        switch (type)
        {
        case 1:
            SetDigitalVideo(alternatePathOption);
            break;
        case AviMedia:
        case MpegMedia:
        case VobMedia:
            SetDigitalVideo(1);
            break;
        case MdiMedia:
        case WaveMedia:
        case CdAudioMedia:
            SetDigitalVideo(0);
            break;
        }
        destinationArea.left = left;
        destinationArea.top = top;
        destinationArea.right = right;
        destinationArea.bottom = bottom;
        if (IsDigitalVideo())
        {
            lastError = mciSendCommandA(device, WhereRectangle, PutSource, (unsigned long)&request.source);
            if (lastError)
            {
            }
            else
            {
                videoArea = request.source.rectangle;
                if (destinationArea.right < 0 || destinationArea.bottom < 0)
                {
                    destinationArea.right = videoArea.right;
                    destinationArea.bottom = videoArea.bottom;
                }
            }
        }
        active = Stopped;
        return 1;
    }
    return 0;
}
int MciClip::Reopen()
{
    struct
    {
        PutParameters source;
        unsigned short opened;
    } request;
    if (!type)
        return 0;
    if (mediaDriverConfig->DvdFlags() & 0x8000)
        request.opened = OpenAlternate();
    else
        request.opened = OpenMciDevice(type, window, path);
    if (request.opened)
    {
        device = request.opened;
        if (IsDigitalVideo())
        {
            lastError = mciSendCommandA(device, WhereRectangle, PutSource, (unsigned long)&request.source);
            if (lastError)
            {
            }
            else
            {
                videoArea = request.source.rectangle;
                if (destinationArea.right < 0 || destinationArea.bottom < 0)
                {
                    destinationArea.right = videoArea.right;
                    destinationArea.bottom = videoArea.bottom;
                }
            }
        }
        active = Stopped;
        return 1;
    }
    return 0;
}
MciClip::MciClip(int requestedType, const char *name, void *owner, long left, long top, long right, long bottom,
                 int compact, int option)
{
    device = 0;
    active = Closed;
    windowConfigured = 0;
    enumerationIndex = 0;
    enumerationCount = 0;
    playbackState = 0;
    if (name)
    {
        Open(requestedType, name, owner, left, top, right, bottom, compact, option);
    }
}

int MciClip::Play(unsigned long callback)
{
    struct
    {
        unsigned long flags;
        PlayParameters play;
        int result;
    } request;
    request.result = 0;
    if (mediaDriverConfig->DvdFlags() & 0x200)
        callback = playbackWindow;
    if (!windowConfigured)
    {
        ConfigureWindow(callback);
    }
    playbackComplete = 0;
    if (IsPlayingState() || IsPausedState() || IsStoppedState())
    {
        request.flags = 0;
        if (callback)
        {
            request.play.callback = callback;
            request.flags = Notify;
        }
        lastError = mciSendCommandA(device, PlayDevice, request.flags, (unsigned long)&request.play);
        if (!lastError)
        {
            active = Playing;
            request.result = 1;
        }
    }
    return request.result;
}

int MciClip::CacheRectangle(MediaRect rectangle)
{
    if (IsDigitalVideo())
    {
        cachedRectangle = rectangle;
        rectangleCached = 1;
    }
    return 0;
}

int MciClip::PutWindowRect(long left, long top, long right, long bottom)
{
    if (IsDigitalVideo() && window)
    {
        PutParameters parameters;
        parameters.rectangle.left = left;
        parameters.rectangle.top = top;
        parameters.rectangle.right = right;
        parameters.rectangle.bottom = bottom;
        lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutWindow, (unsigned long)&parameters);
        if (!lastError)
        {
            return 1;
        }
    }
    return 0;
}

int MciClip::SetVolume(unsigned long volume)
{
    if (IsDigitalVideo() && window)
    {
        SetAudioParameters parameters;
        parameters.callback = 0;
        parameters.item = VolumeItem;
        parameters.value = volume;
        lastError = mciSendCommandA(device, SetAudio, SetAudioItem | SetAudioValue, (unsigned long)&parameters);
        if (!lastError)
        {
            return 1;
        }
    }
    return 0;
}

void MciClip::GetVideoDimensions(long *width, long *height)
{
    *width = videoArea.right;
    *height = videoArea.bottom;
}

int MciClip::SeekToStartPosition(unsigned long callback)
{
    if (IsActive())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }
        struct
        {
            unsigned long flags;
            SeekParameters seek;
        } request;
        request.flags = SeekToStart;
        request.seek.position = 0;
        lastError = mciSendCommandA(device, SeekDevice, request.flags | Wait, (unsigned long)&request.seek);
        if (!lastError)
        {
            if (IsPlayingState())
            {
                active = Paused;
            }
            return 1;
        }
    }
    return 0;
}

int MciClip::SeekToTime(unsigned long time, unsigned long callback)
{
    if (IsActive())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }
        struct
        {
            SetParameters format;
            unsigned long flags;
            SeekParameters seek;
        } request;

        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = To;
        request.seek.position = time;
        lastError = mciSendCommandA(device, SeekDevice, request.flags | Wait, (unsigned long)&request.seek);
        if (!lastError)
        {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int MciClip::PlayFromTime(unsigned long time, unsigned long callback)
{
    if (IsActive())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }
        struct
        {
            SetParameters format;
            unsigned long flags;
            PlayParameters play;
        } request;

        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = From;
        if (callback)
        {
            request.play.callback = callback;
            request.flags |= Notify;
        }
        request.play.from = time;
        lastError = mciSendCommandA(device, PlayDevice, request.flags | Wait, (unsigned long)&request.play);
        if (!lastError)
        {
            active = Playing;
            return 1;
        }
    }
    return 0;
}

int MciClip::Stop(unsigned long callback)
{
    if (IsActive() && IsDigitalVideo())
    {
        struct
        {
            unsigned long flags, notification;
        } request;
        request.flags = Wait;
        lastError = mciSendCommandA(device, StopDevice, request.flags, (unsigned long)&request.notification);
        if (!lastError)
        {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int MciClip::SeekToFrame(unsigned long frame, unsigned long callback)
{
    if (IsActive() && IsDigitalVideo())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }
        struct
        {
            SetParameters format;
            unsigned long flags;
            SeekParameters seek;
        } request;

        request.format.timeFormat = Frames;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat, (unsigned long)&request.format);
        request.flags = To;
        request.seek.position = frame;
        lastError = mciSendCommandA(device, SeekDevice, request.flags | Wait, (unsigned long)&request.seek);
        if (!lastError)
        {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int MciClip::SeekToByte(unsigned long frame, unsigned long callback)
{
    if (IsActive() && IsDigitalVideo())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }
        struct
        {
            SetParameters format;
            unsigned long flags;
            SeekParameters seek;
        } request;

        request.format.timeFormat = Bytes;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat, (unsigned long)&request.format);
        request.flags = To;
        request.seek.position = frame;
        lastError = mciSendCommandA(device, SeekDevice, request.flags | Wait, (unsigned long)&request.seek);
        if (!lastError)
        {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

long MciClip::GetFramePosition(unsigned long callback)
{
    if (IsActive() && IsDigitalVideo())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }

        struct
        {
            SetParameters format;
            unsigned long flags;
            ModeParameters status;
        } request;
        request.format.timeFormat = Frames;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = StatusItem | Wait;
        request.status.item = StatusPosition;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.status);
        if (!lastError)
        {
            return request.status.result;
        }
    }
    return -1;
}

long MciClip::GetTimePosition(unsigned long callback)
{
    if (IsActive())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }

        struct
        {
            SetParameters format;
            unsigned long flags;
            ModeParameters status;
        } request;
        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = StatusItem | Wait;
        request.status.item = StatusPosition;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.status);
        if (!lastError)
        {
            return request.status.result;
        }
    }
    return -1;
}

long MciClip::GetBytePosition(unsigned long callback)
{
    if (IsActive())
    {
        if (!windowConfigured)
        {
            ConfigureWindow(callback);
        }

        struct
        {
            SetParameters format;
            unsigned long flags;
            ModeParameters status;
        } request;
        request.format.timeFormat = Bytes;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = StatusItem | Wait;
        request.status.item = StatusPosition;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.status);
        if (!lastError)
        {
            return request.status.result;
        }
    }
    return -1;
}
