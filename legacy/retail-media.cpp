// Recovery of the retail WinMM movie-device code from the DVD executable.
// Provisional class and member names reflect observed behavior and offsets.
// Full-width masks preserve operand selection in the original MSVC x86 output.
#include "window-layout.h"
#include "retail-display.h"

extern "C" {
    __declspec(dllimport) unsigned long __stdcall mciSendCommandA(
        unsigned int device, unsigned int message, unsigned long flags, unsigned long parameters);
    __declspec(dllimport) int __stdcall mciGetErrorStringA(
        unsigned long error, char* buffer, unsigned int length);

    __declspec(dllimport) void __stdcall OutputDebugStringA(const char* description);
    __declspec(dllimport) int __cdecl wsprintfA(char* buffer, const char* format, ...);
    int __cdecl toupper(int value);
    int __cdecl strcmp(const char* left, const char* right);
    char* __cdecl strcat(char* destination, const char* source);
    void __cdecl _splitpath(const char* path, char* drive, char* directory, char* name, char* extension);
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    void* __cdecl memset(void* target, int value, unsigned int count);
    unsigned int __cdecl strlen(const char* value);
    char* __cdecl strcpy(char* target, const char* source);
    int __cdecl _stricmp(const char* left, const char* right);
}
#pragma intrinsic(strlen, strcpy, memset, strcmp, strcat)

enum MediaType {
    UnknownMedia = 0, AviMedia = 2, MpegMedia = 3, MdiMedia = 4,
    WaveMedia = 5, VobMedia = 6, CdAudioMedia = 7
};

enum MciMessage {
    OpenDevice = 0x803, CloseDevice = 0x804, PlayDevice = 0x806,
    SeekDevice = 0x807, StopDevice = 0x808, PauseDevice = 0x809, SetDevice = 0x80D,
    SystemInfo = 0x810, ReadStatus = 0x814, SetWindow = 0x841, PutRectangle = 0x842, WhereRectangle = 0x843,
    FreezeVideo = 0x844, UnfreezeVideo = 0x845, ResumeDevice = 0x855, SetAudio = 0x873
};

enum MciFlag {
    Notify = 0x1, Wait = 0x2, From = 0x4, To = 0x8, SeekToStart = 0x100,
    OpenElement = 0x200, OpenType = 0x2000,
    SystemInfoQuantity = 0x100, SystemInfoName = 0x400,
    OpenWindowStyle = 0x10000, OpenParentWindow = 0x20000,
    StatusItem = 0x100, StatusNominal = 0x20000,
    Rectangle = 0x10000, PutSource = 0x20000, PutDestination = 0x40000,
    PutVideo = 0x100000, PutWindow = 0x200000, WindowHandle = 0x10000,
    SetAudioItem = 0x800000, SetAudioValue = 0x1000000
};

enum DigitalVideoItem {
    VolumeItem = 0x4002, StatusWindow = 0x4001, StatusVolume = 0x4019,
    StatusLength = 1, StatusPosition = 2, StatusMode = 4, PlayingMode = 0x20D
};

enum ClipState { Closed = 0, Stopped = 1, Playing = 2, Paused = 3 };
enum TimeFormat { Milliseconds = 0, Frames = 3, SetTimeFormat = 0x400 };
struct MediaRect {
    long left, top, right, bottom;
    long Left() { return left; }
    long Top() { return top; }
    void SetRight(long value) { right = value; }
    void SetBottom(long value) { bottom = value; }
    static void SetRight(MediaRect& value, long right) { value.right = right; }
    static void SetBottom(MediaRect& value, long bottom) { value.bottom = bottom; }
};
struct WindowParameters { unsigned long callback; void* window; unsigned int show; const char* title; };
struct SeekParameters { unsigned long callback, position; };
struct PlayParameters { unsigned long callback, from, to; };
struct SetParameters { unsigned long callback, timeFormat, audio; };
struct ModeParameters { unsigned long callback, result, item, track; };
struct SystemInfoParameters {
    unsigned long callback;
    void* result;
    unsigned long size;
    unsigned long number;
    unsigned int deviceType;
};
struct PutParameters { unsigned long callback; MediaRect rectangle; };
struct StatusParameters {
    unsigned long callback, result, item, track;
    void* drive;
    unsigned long reference;
};
struct SetAudioParameters {
    unsigned long callback, item, value, over;
    char* algorithm;
    char* quality;
};

char extensionAvi[] = ".AVI";
char extensionMpg[] = ".MPG";
char extensionWav[] = ".WAV";
char extensionMdi[] = ".MDI";
char extensionVob[] = ".VOB";
char extensionCda[] = ".CDA";

int __cdecl MediaTypeFromPath(const char* name)
{
    int result = UnknownMedia;
    if (name) {
        const char* extension = strlen(name) - 4 + name;
        while (*extension != '.' && *extension) {
            ++extension;
        }
        if (*extension == '.') {
            if (!_stricmp(extension, extensionAvi)) {
                result = AviMedia;
            } else if (!_stricmp(extension, extensionMpg)) {
                result = MpegMedia;
            } else if (!_stricmp(extension, extensionWav)) {
                result = WaveMedia;
            } else if (!_stricmp(extension, extensionMdi)) {
                result = MdiMedia;
            } else if (!_stricmp(extension, extensionVob)) {
                result = VobMedia;
            } else if (!_stricmp(extension, extensionCda)) {
                result = CdAudioMedia;
            }
        }
    }
    return result;
}

int __cdecl CloseMciDevice(unsigned short device)
{
    unsigned long callback;
    if (device) {
        mciSendCommandA(device, CloseDevice, 0, (unsigned long)&callback);
    }
    return 1;
}

#pragma pack(push, 1)
class MciClip {
    char path[0x80];
    unsigned long lastError;
    int type;
    int active;
    unsigned short device;
    long durationMilliseconds;
    long durationFrames;
    void* window;
    MediaRect destinationArea;
    MediaRect videoArea;
    int digitalVideo;
    int windowConfigured;
    MediaRect cachedRectangle;
    int rectangleCached;
    int compactPlayback;
    unsigned long enumerationIndex;
    unsigned long enumerationCount;
    char alternatePath[0x40];
    int alternatePathOption;

    int IsDigitalVideo() { return digitalVideo; }
    void SetDigitalVideo(int value) { digitalVideo = value; }
    int IsActive() { return active ? 1 : 0; }
    int IsPlayingState() { return active == Playing ? 1 : 0; }
    int IsPausedState() { return active == Paused ? 1 : 0; }
    int IsStoppedState() { return active == Stopped ? 1 : 0; }
    int CanSeek() { return (active == Stopped || active == Paused) ? 1 : 0; }

public:
    MciClip(int requestedType, const char* name, void* owner, long left, long top, long right, long bottom, int compact);
    ~MciClip();
    int Play(unsigned long callback);
    int Close();
    int PutDestinationRect(long left, long top, long right, long bottom);
    int PutWindowRect(long left, long top, long right, long bottom);
    unsigned long GetVolume(int nominal);
    int SetVolume(unsigned long volume);
    unsigned long GetLastError();
    int GetErrorText(char* buffer, unsigned int length);
    int FormatStartPosition(char* buffer, long position);
    int FormatEndPosition(char* buffer, long position);
    int FormatPlaybackRange(char* buffer, long start, long end);
    void GetVideoDimensions(long* width, long* height);
    void Freeze();
    void Unfreeze();
    int CacheRectangle(MediaRect rectangle);
    int GetCachedRectangle(MediaRect* rectangle);
    int CacheRectangle(long left, long top, long right, long bottom);
    void CenterCachedRectangle();
    int SetAlternatePath(const char* name, int option);
    int SetupMciSurface(void* surface, int option);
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
    int StepFrames(long delta);
    int StepTime(long delta);
    int Reopen();
    int HasDevice(const char* name);
    int FirstDigitalVideoDevice(char* name);
    int NextDigitalVideoDevice(char* name);
    int Open(int requestedType, const char* name, void* owner, long left, long top, long right, long bottom, int compact);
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

int MciClip::FormatStartPosition(char* buffer, long position)
{
    if (buffer) {
        if (IsActive()) {
            if (IsDigitalVideo()) {
                wsprintfA(buffer, startFrameFormat, position);
            } else {
                wsprintfA(buffer, startTimeFormat, position / 1000, position % 1000);
            }
            return 1;
        } else {
            strcpy(buffer, startPositionUnavailable);
        }
    }
    return 0;
}

int MciClip::FormatEndPosition(char* buffer, long position)
{
    if (buffer) {
        if (IsActive()) {
            if (position >= 0) {
                if (IsDigitalVideo()) {
                    wsprintfA(buffer, endFrameFormat, position);
                } else {
                    wsprintfA(buffer, endTimeFormat, position / 1000, position % 1000);
                }
            } else {
                strcpy(buffer, endPositionNegative);
            }
            return 1;
        } else {
            strcpy(buffer, endPositionUnavailable);
        }
    }
    return 0;
}

int MciClip::FormatPlaybackRange(char* buffer, long start, long end)
{
    if (buffer) {
        struct {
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
    if (IsActive()) {
        Close();
    }
}

int MciClip::Close()
{
    int closed = 0;
    if (device) {
        CloseMciDevice(device);
        closed = 1;
    }
    windowConfigured = 0;
    device = 0;
    durationMilliseconds = 0;
    durationFrames = 0;
    active = 0;
    return closed;
}

int MciClip::PutDestinationRect(long left, long top, long right, long bottom)
{
    if (IsDigitalVideo() && window) {
        PutParameters parameters;
        parameters.rectangle.left = left;
        parameters.rectangle.top = top;
        parameters.rectangle.right = right;
        parameters.rectangle.bottom = bottom;
        lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutDestination, (unsigned long)&parameters);
        if (!lastError) {
            return 1;
        }
    }
    return 0;
}

unsigned long MciClip::GetVolume(int nominal)
{
    if (IsDigitalVideo() && window) {
        struct {
            unsigned long flags;
            StatusParameters parameters;
        } request;
        request.flags = StatusItem;
        if (nominal) {
            request.flags |= StatusNominal;
        }
        request.parameters.item = StatusVolume;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.parameters);
        if (!lastError) {
            return request.parameters.result;
        }
    }
    return 0;
}

unsigned long MciClip::GetLastError()
{
    return lastError;
}

int MciClip::GetErrorText(char* buffer, unsigned int length)
{
    if (lastError) {
        return mciGetErrorStringA(lastError, buffer, (unsigned short)length);
    }
    return 0;
}

void MciClip::Freeze()
{
    if (device) {
        unsigned long callback;
        mciSendCommandA(device, FreezeVideo, 0, (unsigned long)&callback);
    }
}

void MciClip::Unfreeze()
{
    if (device) {
        unsigned long callback;
        mciSendCommandA(device, UnfreezeVideo, 0, (unsigned long)&callback);
    }
}



inline void SetSmackCaptionBounds(MediaRect& rectangle)
{
    if (0) {
        // The retail build leaves this branch empty.
    }
    rectangle.top = 0;
    rectangle.bottom = 400;
}

int MciClip::GetCachedRectangle(MediaRect* rectangle)
{
    if (IsDigitalVideo() && rectangleCached && rectangle) {
        *rectangle = cachedRectangle;
        return 1;
    }
    return 0;
}

inline void ClearResumeRectangle(MediaRect& rectangle)
{
    rectangle.left = rectangle.top = rectangle.right = rectangle.bottom = 0;
}

int MciClip::CacheRectangle(long left, long top, long right, long bottom)
{
    if (IsDigitalVideo()) {
        cachedRectangle.left = left;
        cachedRectangle.top = top;
        cachedRectangle.right = right;
        cachedRectangle.bottom = bottom;
        rectangleCached = 1;
    }
    return 0;
}

int MciClip::SetAlternatePath(const char* name, int option)
{
    if (name) {
        strcpy(alternatePath, name);
        alternatePathOption = option;
        return 1;
    }
    return 0;
}

#pragma pack(push, 1)
struct MediaDriverConfig {
    unsigned char unknown000[0x21];
    int muteMovieAudio;
    unsigned char unknown025[8];
    int movieVolume;
    unsigned char unknown031[0xD0];
    int movieVolumeScale;
    int muteMovieVolume;
    unsigned char unknown109[0xC];
    int decodeBeforeUnlock;
    unsigned char unknown119[0x6B];
    unsigned long dvdFlags;
    char dvdDeviceType[1];
    const char* DvdDeviceType() { return dvdDeviceType; }
    unsigned long DvdFlags() { return dvdFlags; }
    int DecodeBeforeUnlock() { return decodeBeforeUnlock; }
    int MuteMovieAudio() { return muteMovieAudio; }
    int MovieVolume() { return movieVolume; }
    int MovieVolumeScale() { return movieVolumeScale; }
    int MuteMovieVolume() { return muteMovieVolume; }
};
#pragma pack(pop)
extern MediaDriverConfig* mediaDriverConfig;

char deviceAvi[] = "avivideo";
char deviceMpeg[] = "mpegvideo";
char deviceMidi[] = "sequencer";
char deviceWave[] = "waveaudio";
char deviceDvd[] = "dvdvideo";
char deviceCd[] = "cdaudio";

struct OpenParameters {
    unsigned long callback;
    unsigned int device;
    const char* type;
    const char* element;
    const char* alias;
    unsigned long windowStyle;
    void* parentWindow;
};

unsigned short __cdecl OpenMciDevice(int type, void* parent, const char* element)
{
    struct {
        OpenParameters* dvd;
        unsigned long error;
        unsigned long flags;
        OpenParameters* parameters;
        unsigned long buffer[20];
        unsigned short device;
    } request;
    request.device = 0;
    request.flags = OpenType | OpenElement;
    memset(request.buffer, 0, sizeof(request.buffer));
    request.parameters = (OpenParameters*)request.buffer;
    request.parameters->element = element;

    switch (type) {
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
        if (!request.dvd->type[0]) {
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
    case 1: ; // Keep the explicit unsupported type in the VC4.2 jump table.
    default:
        return request.device;
    }

    request.error = mciSendCommandA(0, OpenDevice, request.flags | Wait, (unsigned long)request.buffer);
    if (!request.error) {
        request.device = (unsigned short)request.buffer[1];
    }
    return request.device;
}

struct SetSurfaceParameters {
    unsigned long callback, timeFormat, audio;
    void* surface;
    unsigned long unknown10;
};

char invalidSurfaceMessage[] = "invalid surface in SetupMCISurface\n";
char setSurfaceFailedMessage[] = "MCI_SET SURFACE failed\n";

int MciClip::SetupMciSurface(void* surface, int)
{
    if (!surface) {
        OutputDebugStringA(invalidSurfaceMessage);
        return 0;
    }
    SetSurfaceParameters parameters;
    parameters.surface = surface;
    lastError = mciSendCommandA(device, SetDevice, Wait | 0x10000UL, (unsigned long)&parameters);
    if (!lastError) {
        return 1;
    }
    OutputDebugStringA(setSurfaceFailedMessage);
    return 0;
}

void MciClip::ConfigureWindow(unsigned long)
{
    if (IsDigitalVideo() && window) {
        struct {
            WindowParameters placement;
            PutParameters put;
        } request;
        if (mediaDriverConfig->DvdFlags() & 1) {
            request.placement.window = 0;
        } else {
            request.placement.window = window;
        }
        lastError = mciSendCommandA(device, SetWindow, WindowHandle, (unsigned long)&request.placement);
        if (!lastError) {
            if (rectangleCached) {
                request.put.rectangle = cachedRectangle;
                if (mediaDriverConfig->DvdFlags() & 0x41) {
                    lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutVideo, (unsigned long)&request.put);
                } else {
                    lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutSource, (unsigned long)&request.put);
                }
            }
            request.put.rectangle = destinationArea;
            lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutDestination, (unsigned long)&request.put);
            if (!lastError) {
                if (mediaDriverConfig->DvdFlags() & 1) {
                    request.placement.window = 0;
                } else {
                    request.placement.window = window;
                }
                lastError = mciSendCommandA(device, SetWindow, WindowHandle, (unsigned long)&request.placement);
                windowConfigured = 1;
            }
        }
    }
}

int MciClip::Pause(unsigned long callback)
{
    if (!windowConfigured) {
        ConfigureWindow(callback);
    }
    if (IsPlayingState()) {
        struct {
            unsigned long flags, notification;
        } request;
        request.flags = Wait;
        if (callback) {
            request.notification = callback;
            request.flags = Notify;
        }
        lastError = mciSendCommandA(device, PauseDevice, request.flags, (unsigned long)&request.notification);
        if (!lastError) {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int MciClip::Resume(unsigned long callback)
{
    if (!windowConfigured) {
        ConfigureWindow(callback);
    }
    if (IsPausedState()) {
        struct {
            unsigned long flags, notification;
        } request;
        request.flags = 0;
        if (callback) {
            request.notification = callback;
            request.flags = Notify;
        }
        lastError = mciSendCommandA(device, ResumeDevice, request.flags, (unsigned long)&request.notification);
        if (!lastError) {
            active = Playing;
            return 1;
        }
    }
    return 0;
}

int MciClip::SeekToStartPosition(unsigned long callback)
{
    if (IsActive()) {
        if (!windowConfigured) {
            ConfigureWindow(callback);
        }
        struct {
            unsigned long flags;
            SeekParameters seek;
        } request;
        request.flags = SeekToStart;
        if (callback) {
            request.seek.callback = callback;
            request.flags |= Notify;
        }
        request.seek.position = 0;
        lastError = mciSendCommandA(device, SeekDevice, request.flags | Wait, (unsigned long)&request.seek);
        if (!lastError) {
            if (IsPlayingState()) {
                active = Paused;
            }
            return 1;
        }
    }
    return 0;
}



int MciClip::SeekToTime(unsigned long time, unsigned long callback)
{
    if (IsActive()) {
        if (!windowConfigured) {
            ConfigureWindow(callback);
        }
        struct {
            SetParameters format;
            unsigned long flags;
            SeekParameters seek;
        } request;

        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = To;
        if (callback) {
            request.seek.callback = callback;
            request.flags |= Notify;
        }
        request.seek.position = time;
        lastError = mciSendCommandA(device, SeekDevice, request.flags | Wait, (unsigned long)&request.seek);
        if (!lastError) {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int MciClip::PlayFromTime(unsigned long time, unsigned long callback)
{
    if (IsActive()) {
        if (!windowConfigured) {
            ConfigureWindow(callback);
        }
        struct {
            SetParameters format;
            unsigned long flags;
            PlayParameters play;
        } request;

        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = From;
        if (callback) {
            request.play.callback = callback;
            request.flags |= Notify;
        }
        request.play.from = time;
        lastError = mciSendCommandA(device, PlayDevice, request.flags | Wait, (unsigned long)&request.play);
        if (!lastError) {
            active = Playing;
            return 1;
        }
    }
    return 0;
}

int MciClip::Stop(unsigned long callback)
{
    if (IsActive() && IsDigitalVideo()) {
        struct {
            unsigned long flags, notification;
        } request;
        request.flags = Wait;
        if (callback) {
            request.notification = callback;
            request.flags |= Notify;
        }
        lastError = mciSendCommandA(device, StopDevice, request.flags, (unsigned long)&request.notification);
        if (!lastError) {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int MciClip::IsDevicePlaying()
{
    int playing = 0;
    if (IsActive()) {
        ModeParameters mode;
        mode.item = StatusMode;
        lastError = mciSendCommandA(device, ReadStatus, StatusItem, (unsigned long)&mode);
        if (!lastError && mode.result == PlayingMode) {
            playing = 1;
        }
    }
    return playing;
}

long MciClip::GetFramePosition(unsigned long callback)
{
    if (IsActive() && IsDigitalVideo()) {
        if (!windowConfigured) {
            ConfigureWindow(callback);
        }

        struct {
            SetParameters format;
            unsigned long flags;
            ModeParameters status;
        } request;
        request.format.timeFormat = Frames;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = StatusItem | Wait;
        if (callback) {
            request.status.callback = callback;
            request.flags |= Notify;
        }
        request.status.item = StatusPosition;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.status);
        if (!lastError) {
            return request.status.result;
        }
    }
    return -1;
}

long MciClip::GetTimePosition(unsigned long callback)
{
    if (IsActive()) {
        if (!windowConfigured) {
            ConfigureWindow(callback);
        }

        struct {
            SetParameters format;
            unsigned long flags;
            ModeParameters status;
        } request;
        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.flags = StatusItem | Wait;
        if (callback) {
            request.status.callback = callback;
            request.flags |= Notify;
        }
        request.status.item = StatusPosition;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.status);
        if (!lastError) {
            return request.status.result;
        }
    }
    return -1;
}

int MciClip::StepFrames(long delta)
{
    struct {
        long position;
        SetParameters format;
        unsigned long flags;
        ModeParameters status;
        int result;
    } request;
    request.result = 0;
    if (!windowConfigured) {
        ConfigureWindow(0);
    }
    if (IsPlayingState()) {
        Pause(0);
    }
    if (CanSeek()) {
        request.format.timeFormat = Frames;
        lastError = mciSendCommandA(device, SetDevice, Notify | Wait, (unsigned long)&request.format);
        request.flags = StatusItem;
        request.status.item = StatusPosition;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.status);
        if (!lastError) {
            request.position = (long)request.status.result + delta;
            if (request.position < 0) {
                request.position = 0;
            }
            if (durationFrames < request.position) {
                request.position = durationFrames;
            }
            if ((long)request.status.result != request.position) {
                SeekToFrame(request.position, 0);
            }
            request.result = 1;
        }
    }
    return request.result;
}

int MciClip::StepTime(long delta)
{
    struct {
        long position;
        SetParameters format;
        unsigned long flags;
        ModeParameters status;
        int result;
    } request;
    request.result = 0;
    if (!windowConfigured) {
        ConfigureWindow(0);
    }
    if (IsPlayingState()) {
        Pause(0);
    }
    if (CanSeek()) {
        request.format.timeFormat = Frames;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat, (unsigned long)&request.format);
        request.flags = StatusItem;
        request.status.item = StatusPosition;
        lastError = mciSendCommandA(device, ReadStatus, request.flags, (unsigned long)&request.status);
        if (!lastError) {
            request.position = (long)request.status.result + delta;
            if (request.position < 0) {
                request.position = 0;
            }
            if (durationMilliseconds < request.position) {
                request.position = durationMilliseconds;
            }
            if ((long)request.status.result != request.position) {
                SeekToTime(request.position, 0);
            }
            request.result = 1;
        }
    }
    return request.result;
}

int MciClip::Reopen()
{
    struct {
        PutParameters source;
        SetParameters format;
        ModeParameters status;
        unsigned short opened;
    } request;

    if (!type) {
        return 0;
    }
    request.opened = OpenMciDevice(type, window, path);
    if (request.opened) {
        device = request.opened;
        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.status.item = StatusLength;
        request.status.callback = 0;
        lastError = mciSendCommandA(device, ReadStatus, StatusItem, (unsigned long)&request.status);
        if (!lastError) {
            durationMilliseconds = request.status.result;
            if (IsDigitalVideo()) {
                request.format.timeFormat = Frames;
                lastError = mciSendCommandA(device, SetDevice, SetTimeFormat, (unsigned long)&request.format);
                request.status.item = StatusLength;
                request.status.callback = 0;
                lastError = mciSendCommandA(device, ReadStatus, StatusItem, (unsigned long)&request.status);
                if (lastError) {
                    Close();
                    return 0;
                }
                durationFrames = request.status.result;
                lastError = mciSendCommandA(device, WhereRectangle, PutSource, (unsigned long)&request.source);
                if (lastError) {
                    return 0;
                }
                videoArea = request.source.rectangle;
                if (destinationArea.right < 0 || destinationArea.bottom < 0) {
                    destinationArea.right = videoArea.right;
                    destinationArea.bottom = videoArea.bottom;
                }
            } else {
                durationFrames = -1;
            }
            active = Stopped;
            return 1;
        }
        Close();
    }
    return 0;
}

int MciClip::Open(int requestedType, const char* name, void* owner, long left, long top, long right, long bottom, int compact)
{
    struct {
        PutParameters source;
        SetParameters format;
        ModeParameters status;
        unsigned short opened;
    } request;
    window = owner;
    type = requestedType;
    strcpy(path, name);
    rectangleCached = 0;
    compactPlayback = compact;
    if (!type) {
        type = MediaTypeFromPath(path);
        if (!type) {
            return 0;
        }
    }

    request.opened = OpenMciDevice(type, window, path);
    if (request.opened) {
        device = request.opened;
        switch (type) {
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
        request.format.timeFormat = Milliseconds;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat | Wait, (unsigned long)&request.format);
        request.status.item = StatusLength;
        request.status.callback = 0;
        lastError = mciSendCommandA(device, ReadStatus, StatusItem, (unsigned long)&request.status);
        if (!lastError) {
            durationMilliseconds = request.status.result;
            if (IsDigitalVideo()) {
                request.format.timeFormat = Frames;
                lastError = mciSendCommandA(device, SetDevice, SetTimeFormat, (unsigned long)&request.format);
                request.status.item = StatusLength;
                request.status.callback = 0;
                lastError = mciSendCommandA(device, ReadStatus, StatusItem, (unsigned long)&request.status);
                if (lastError) {
                    Close();
                    return 0;
                }
                durationFrames = request.status.result;
                lastError = mciSendCommandA(device, WhereRectangle, PutSource, (unsigned long)&request.source);
                if (lastError) {
                    return 0;
                }
                videoArea = request.source.rectangle;
                if (destinationArea.right < 0 || destinationArea.bottom < 0) {
                    destinationArea.right = videoArea.right;
                    destinationArea.bottom = videoArea.bottom;
                }
            } else {
                durationFrames = -1;
            }
            active = Stopped;
            return 1;
        }
        Close();
    }
    return 0;
}

MciClip::MciClip(int requestedType, const char* name, void* owner, long left, long top, long right, long bottom, int compact)
{
    device = 0;
    durationMilliseconds = 0;
    durationFrames = 0;
    active = Closed;
    windowConfigured = 0;
    enumerationIndex = 0;
    enumerationCount = 0;
    if (name) {
        Open(requestedType, name, owner, left, top, right, bottom, compact);
    }
}

int MciClip::Play(unsigned long callback)
{
    struct {
        unsigned long flags;
        PlayParameters play;
        int result;
    } request;
    request.result = 0;
    if (!windowConfigured) {
        ConfigureWindow(callback);
    }
    if (IsPlayingState() || IsPausedState()) {
        request.flags = 0;
        if (callback) {
            request.play.callback = callback;
            request.flags = Notify;
        }
        lastError = mciSendCommandA(device, PlayDevice, request.flags, (unsigned long)&request.play);
        if (!lastError) {
            active = Playing;
            request.result = 1;
        }
    } else if (IsStoppedState()) {
        request.play.from = 0;
        request.flags = 0;
        if (callback) {
            request.play.callback = callback;
            request.flags = Notify;
        }
        lastError = mciSendCommandA(device, PlayDevice, request.flags, (unsigned long)&request.play);
        if (!lastError) {
            active = Playing;
            request.result = 1;
        }
    }
    return request.result;
}

int MciClip::HasDevice(const char* name)
{
    struct {
        unsigned long error;
        SystemInfoParameters info;
        unsigned long index;
        char name[128];
        unsigned long count;
        int found;
    } request;
    request.found = 0;
    if (name) {
        request.count = 0;
        request.info.callback = 0;
        request.info.result = &request.count;
        request.info.size = sizeof(request.count);
        request.info.number = 0;
        request.info.deviceType = (unsigned int)-1;
        request.error = mciSendCommandA((unsigned int)-1, SystemInfo, SystemInfoQuantity, (unsigned long)&request.info);
        if (!request.error) {
            for (request.index = 1; (request.index & ~0UL) <= request.count; ++request.index) {
                request.info.callback = 0;
                request.info.result = request.name;
                request.info.size = sizeof(request.name);
                request.info.number = request.index;
                request.info.deviceType = (unsigned int)-1;
                request.error = mciSendCommandA((unsigned int)-1, SystemInfo, SystemInfoName, (unsigned long)&request.info);
                if (!_stricmp(name, request.name)) {
                    request.found = 1;
                    break;
                }
            }
        }
    }
    return request.found;
}

int HasInstalledMciDevice(const char* name)
{
    struct {
        unsigned long error;
        SystemInfoParameters info;
        unsigned long index;
        char name[128];
        unsigned long count;
    } request;
    request.count = 0;
    request.info.callback = 0;
    request.info.result = &request.count;
    request.info.size = sizeof(request.count);
    request.info.number = 0;
    request.info.deviceType = (unsigned int)-1;
    request.error = mciSendCommandA((unsigned int)-1, SystemInfo, SystemInfoQuantity, (unsigned long)&request.info);
    if (!request.error) {
        for (request.index = 1; (request.index & ~0UL) <= request.count; ++request.index) {
            request.info.callback = 0;
            request.info.result = request.name;
            request.info.size = sizeof(request.name);
            request.info.number = request.index;
            request.info.deviceType = (unsigned int)-1;
            request.error = mciSendCommandA((unsigned int)-1, SystemInfo, SystemInfoName, (unsigned long)&request.info);
            if (!_stricmp(name, request.name)) {
                return 1;
            }
        }
    }
    return 0;
}

void MciClip::CenterCachedRectangle()
{
    if (IsDigitalVideo() && window) {
        int width;
        MediaRect rectangle;
        struct { int areaHeight; int height; int areaWidth; } layout;
        layout.areaWidth = videoArea.right - videoArea.left;
        layout.areaHeight = videoArea.bottom - videoArea.top;
        width = destinationArea.right;
        layout.height = destinationArea.bottom;

        if (compactPlayback) {
            rectangle.left = 10;
            rectangle.right = 700;
            if (layout.height >= layout.areaHeight) {
                rectangle.top = 0;
            } else {
                rectangle.top = (layout.areaHeight - layout.height) / 2;
            }
            rectangle.bottom = layout.height;
        } else {
            if ((width + 0) >= layout.areaWidth) {
                rectangle.left = 0;
            } else {
                rectangle.left = (layout.areaWidth - width) / 2;
            }
            rectangle.right = width;
            if (layout.height >= layout.areaHeight) {
                rectangle.top = 0;
            } else {
                rectangle.top = (layout.areaHeight - layout.height) / 2;
            }
            rectangle.bottom = layout.height;
        }
        CacheRectangle(rectangle);
    }
}



int MciClip::NextDigitalVideoDevice(char* name)
{
    struct {
        unsigned long error;
        SystemInfoParameters info;
        char name[128];
        int found;
    } request;
    request.found = 0;
    if (enumerationCount > 0 && enumerationIndex > 0) {
        for (; (enumerationIndex & ~0UL) <= enumerationCount; ++enumerationIndex) {
            request.info.callback = 0;
            request.info.result = request.name;
            request.info.size = sizeof(request.name);
            request.info.number = enumerationIndex;
            request.info.deviceType = (unsigned int)-1;
            request.error = mciSendCommandA((unsigned int)-1, SystemInfo, SystemInfoName, (unsigned long)&request.info);
            if (!request.error && request.info.deviceType == 0x208) {
                strcpy(name, request.name);
                request.found = 1;
                break;
            }
        }
    }
    if (!request.found) {
        enumerationIndex = 0;
        enumerationCount = 0;
    }
    return request.found;
}

// Smacker is a separate movie backend in the same retail executable.
struct SmackHandle {
    unsigned long version;
    unsigned long width;
    unsigned long height;
    unsigned long frames;
    unsigned char unknown010[0x364];
    unsigned long frame;
    unsigned char unknown378[8];
    unsigned long dirtyX, dirtyY, dirtyWidth, dirtyHeight;
};

extern "C" {
    __declspec(dllimport) void __stdcall SmackSoundUseDirectSound(void* directSound);
    __declspec(dllimport) SmackHandle* __stdcall SmackOpen(const char* path, unsigned long flags, int extraBuffer);
    __declspec(dllimport) void __stdcall SmackClose(SmackHandle* movie);
    __declspec(dllimport) void __stdcall SmackToBuffer(
        SmackHandle* movie, int x, int y, long pitch, unsigned long height, void* pixels, unsigned long flags);
    __declspec(dllimport) void __stdcall SmackDoFrame(SmackHandle* movie);
    __declspec(dllimport) int __stdcall SmackToBufferRect(SmackHandle* movie, int surfaceMode);
    __declspec(dllimport) void __stdcall SmackNextFrame(SmackHandle* movie);
    __declspec(dllimport) int __stdcall SmackWait(SmackHandle* movie);
    __declspec(dllimport) unsigned long __stdcall SmackDDSurfaceType(DirectDrawSurface* surface);
    __declspec(dllimport) void __stdcall SmackVolumePan(SmackHandle* movie, unsigned long tracks, int volume, int pan);
    __declspec(dllimport) int __stdcall SmackSoundOnOff(SmackHandle* movie, int enabled);
    __declspec(dllimport) void __stdcall SmackGoto(SmackHandle* movie, unsigned long frame);
}

extern unsigned long smackSurfaceType;

class SmackClip {
    char path[0x80];
    int unknown80;
    unsigned char unknown84[0x38];
    int horizontalOffset;
    int verticalOffset;
    unsigned long flags;
    int state;
    DirectDrawSurface* surface;
    SmackHandle* movie;

public:
    SmackClip(unsigned long flags);
    ~SmackClip();
    void Close();
    int Open(const char* name);
    int Reopen();
    int Play();
    void SetVolume(int percent);
    void DecodeFrame();
    SmackHandle* Handle() { return movie; }
    int IsPlaying() { return 2 == state; }
    int IsPaused() { return state == 3 ? 1 : 0; }
    int HasEnded() { return state == 4; }
    unsigned long FrameIndex() { return movie->frame; }
    long CurrentFrame()
    {
        if (movie) {
            return (long)movie->frame;
        }
        return 0;
    }
    void RestartAtFrame(unsigned long frame)
    {
        SmackSoundOnOff(movie, 0);
        SmackGoto(movie, frame);
        SmackSoundOnOff(movie, 1);
    }
    static void PauseClip(SmackClip* clip) { clip->state = 3; }
    void SetState(int value) { state = value; }
};

SmackClip::SmackClip(unsigned long openFlags)
{
    flags = openFlags;
    state = 0;
    movie = 0;
    unknown80 = 1;
    windowManager->GetDDVideo()->GetSurface(&surface);
    smackSurfaceType = SmackDDSurfaceType(surface);
    if (!smackSurfaceType) {
        surface = 0;
    }
    if (windowManager->Screen()->Width() == 800) {
        horizontalOffset = 80;
        verticalOffset = 120;
    } else {
        horizontalOffset = 0;
        verticalOffset = 60;
    }
}

SmackClip::~SmackClip()
{
    Close();
}



int SmackClip::Open(const char* name)
{
    if (name && surface && smackSurfaceType) {
        strcpy(path, name);
        SmackSoundUseDirectSound(0);
        movie = SmackOpen(path, flags | 0xFE040UL, -1);
        if (movie) {
            state = 1;
            return 1;
        }
    }
    return 0;
}

int SmackClip::Reopen()
{
    SmackSoundUseDirectSound(0);
    movie = SmackOpen(path, flags | 0xFE040UL, -1);
    if (movie) {
        state = 1;
        return 1;
    }
    return 0;
}

void SmackClip::DecodeFrame()
{
    if (smackSurfaceType) {
        SurfaceDescription description;
        description.size = sizeof(description);
        while (surface->vtable->lock(surface, 0, &description, 1, 0) == (long)0x887601C2UL) {
            if (surface->vtable->restore(surface)) {
                goto advance;
            }
        }

        SmackToBuffer(movie, horizontalOffset, verticalOffset, description.pitch,
                      movie->height, description.pixels, smackSurfaceType);
        if (mediaDriverConfig->DecodeBeforeUnlock()) {
            SmackDoFrame(movie);
            surface->vtable->unlock(surface, description.pixels);
        } else {
            surface->vtable->unlock(surface, description.pixels);
            SmackDoFrame(movie);
        }

    advance:
        if (SmackToBufferRect(movie, 2) && !movie->dirtyX && !movie->dirtyY &&
            movie->width == movie->dirtyWidth && (movie->height & ~0UL) == movie->dirtyHeight) {
            unknown80 = movie->frame + 1;
        }
        if (movie->frames - 1 > movie->frame) {
            SmackNextFrame(movie);
        } else {
            if (movie->frames - 1 == movie->frame) {
                SmackNextFrame(movie);
            }
            state = 4;
        }
    }
}

int MciClip::SeekToFrame(unsigned long frame, unsigned long callback)
{
    if (IsActive() && IsDigitalVideo()) {
        if (!windowConfigured) {
            ConfigureWindow(callback);
        }
        struct {
            SetParameters format;
            unsigned long flags;
            SeekParameters seek;
        } request;

        request.format.timeFormat = Frames;
        lastError = mciSendCommandA(device, SetDevice, SetTimeFormat, (unsigned long)&request.format);
        request.flags = To;
        if (callback) {
            request.seek.callback = callback;
            request.flags |= Notify;
        }
        request.seek.position = frame;
        lastError = mciSendCommandA(device, SeekDevice, request.flags | Wait, (unsigned long)&request.seek);
        if (!lastError) {
            active = Paused;
            return 1;
        }
    }
    return 0;
}

int SmackClip::Play()
{
    if (movie) {
        state = 2;
        return 1;
    }
    return 0;
}

int MciClip::GetPlaybackWindow()
{
    if (IsDigitalVideo() && device) {
        StatusParameters parameters;
        parameters.callback = 0;
        parameters.item = StatusWindow;
        lastError = mciSendCommandA(device, ReadStatus, StatusItem | Wait, (unsigned long)&parameters);
        return (unsigned short)parameters.result;
    }
    return 0;
}

void SmackClip::SetVolume(int percent)
{
    if (percent < 0 || percent > 100) {
        percent = 100;
    }
    struct {
        int volume;
        int maximum;
    } levels;
    levels.maximum = 0xBFFF;
    percent = levels.maximum * percent / 100;
    levels.volume = percent < 0 || percent >= (levels.maximum & -1) ? levels.maximum : percent;
    SmackVolumePan(movie, 0xFE000UL, levels.volume, 0x8000);
}

struct PlayerMessage {
    void* window;
    unsigned int message;
    unsigned int word;
    long parameter;
    unsigned long time;
    long mouseX, mouseY;
};

extern "C" {
    __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);
    __declspec(dllimport) void* __stdcall SetFocus(void* window);
    __declspec(dllimport) unsigned long __stdcall timeGetTime();
    __declspec(dllimport) int __stdcall PeekMessageA(
        PlayerMessage* message, void* window, unsigned int first, unsigned int last, unsigned int flags);
    __declspec(dllimport) int __stdcall TranslateMessage(const PlayerMessage* message);
    __declspec(dllimport) long __stdcall DispatchMessageA(const PlayerMessage* message);
}

extern unsigned char movieAbortKey;
inline unsigned char MovieAbortKey() { return movieAbortKey; }

extern unsigned long sequenceBackgroundColor;
extern const double sequenceFrameTime = 134.54;

extern "C" void* __cdecl memmove(void* destination, const void* source, unsigned int count);

struct MovieFooter {
    unsigned long contentBytes;
    unsigned long storedBytes;
    unsigned long kind;
    unsigned long signature;
};

struct MovieTrailerHeader {
    unsigned long signature;
    int textFormat;
    unsigned char reserved[24];
};

struct MovieTrailerEntry {
    long offset;
    int count;
    unsigned int bytes;
    unsigned long reserved;
};

struct LegacyFileInfo {
    unsigned char bytes[136];
};

extern "C" {
    __declspec(dllimport) int __stdcall OpenFile(const char* path, LegacyFileInfo* info, unsigned int mode);
    __declspec(dllimport) long __stdcall _llseek(int file, long offset, int origin);
    __declspec(dllimport) unsigned int __stdcall _lread(int file, void* buffer, unsigned int bytes);
    __declspec(dllimport) int __stdcall _lclose(int file);
}

int __cdecl FindMovieFooter(int file, unsigned long kind, MovieFooter* footer, int* skipped)
{
    if (file != -1 && footer && skipped) {
        *skipped = 0;
        long position = _llseek(file, -(long)sizeof(*footer), 2);
        while (_lread(file, footer, sizeof(*footer)) == sizeof(*footer)) {
            if (footer->signature == 0x544F4F46UL && footer->storedBytes > 0 &&
                !(footer->storedBytes & 511) && footer->storedBytes - sizeof(*footer) > footer->contentBytes) {
                if (footer->kind == kind) {
                    _llseek(file, 0 - footer->storedBytes, 1);
                    return 1;
                } else {
                    *skipped = 1;
                    _llseek(file, 0 - (footer->storedBytes + sizeof(*footer)), 1);
                }
            } else {
                _llseek(file, 0, 2);
                return 0;
            }
        }
    }
    return 0;
}

extern "C" int __cdecl ReadMovieText(const char* path, char** data, int* count, int index)
{
    struct {
        char* text;
        MovieTrailerEntry entry;
        MovieTrailerHeader header;
        long trailerStart;
        int textFormat;
        int skipped;
        int file;
        MovieFooter footer;
        LegacyFileInfo openInfo;
    } trailer;
    trailer.textFormat = 0;
    ++index;
    if (path && data && count) {
        *data = 0;
        *count = 0;
        trailer.file = OpenFile(path, &trailer.openInfo, 0x22);
        if (trailer.file != -1) {
            if (FindMovieFooter(trailer.file, 0x726C7454UL, &trailer.footer, &trailer.skipped)) {
                trailer.trailerStart = _llseek(trailer.file, 0, 1);
                _lread(trailer.file, &trailer.header, sizeof(trailer.header));
                _llseek(trailer.file, (index - 1) * (int)sizeof(trailer.entry), 1);
                _lread(trailer.file, &trailer.entry, sizeof(trailer.entry));
                _llseek(trailer.file, trailer.entry.offset + trailer.trailerStart, 0);
                trailer.text = new char[trailer.entry.bytes];
                if (trailer.text) {
                    if (_lread(trailer.file, trailer.text, trailer.entry.bytes) == trailer.entry.bytes) {
                        *data = trailer.text;
                        *count = trailer.entry.count;
                        trailer.textFormat = trailer.header.textFormat;
                    } else {
                        delete[] trailer.text;
                    }
                }
            }
            _lclose(trailer.file);
        }
    }
    return trailer.textFormat;
}

struct MovieTextRecord {
    int size;
    int firstTime;
    int lastTime;
    int color;
    int track;
    char text[1];
};

// Keep the ListBox declarations with the caption unit for the VC4.2 build.
#include "retail-listbox.h"

class CaptionWindowState {
    Window* window;
    int ownsWindow;

public:
    CaptionWindowState(ListBox* target);
    ~CaptionWindowState();
    void Erase();
    void AddLine(const char* text, int color);
};

#pragma pack(push, 1)
class MovieSequenceView {
    int active;
    char* entries;
    char sequencePath[0x80];
    int lastTime;
    int captionTrack;
    char* textBuffer;
    MovieTextRecord* currentRecord;
    int textCount;
    int recordIndex;
    ListBox* captionWindow;
    unsigned char incremental;
    void* textFont;
    int fieldA9;
    int fieldAD;
    unsigned long backgroundColor;

    int IsActive() { return active; }
    int Read(const char* path, int mediaType);

public:
    MovieSequenceView();
    ~MovieSequenceView();
    int Load(const char* path, int mediaType, ListBox* target, unsigned char flag,
             void* font, int itemHeight, int index);
    void Clear();
    int Begin(int time);
};
#pragma pack(pop)

typedef char MovieSequenceViewSize[(sizeof(MovieSequenceView) == 0xB5) ? 1 : -1];

MovieSequenceView::MovieSequenceView()
{
    active = 0;
    entries = 0;
    captionWindow = 0;
    incremental = 0;
    textFont = 0;
    captionTrack = 0;
    lastTime = -1;
    textBuffer = 0;
    currentRecord = 0;
    textCount = 0;
    recordIndex = -1;
    fieldA9 = 0;
    fieldAD = 0;
    backgroundColor = sequenceBackgroundColor;
}

MovieSequenceView::~MovieSequenceView()
{
    Clear();
}

int MovieSequenceView::Load(const char* path, int mediaType, ListBox* target, unsigned char flag,
                            void* font, int itemHeight, int index)
{
    active = 0;
    textFont = font;
    backgroundColor = sequenceBackgroundColor;
    lastTime = -1;
    currentRecord = 0;
    recordIndex = -1;
    captionTrack = index + 1;
    captionWindow = target;
    if (captionWindow)
        captionWindow->SetItemHeight(itemHeight);
    incremental = flag;
    if (!incremental) {
        // The retail branch has an empty body.
    }
    strcpy(sequencePath, path);
    active = Read(path, mediaType);
    return active;
}

int MovieSequenceView::Read(const char* path, int mediaType)
{
    int status = 0;
    Clear();
    status = ReadMovieText(path, &textBuffer, &textCount, 0);
    struct {
        MovieTextRecord* record;
        int recordIndex;
    } scan;
    scan.record = (MovieTextRecord*)textBuffer;
    for (scan.recordIndex = 0; scan.recordIndex < (textCount & ~0); ++scan.recordIndex) {
        struct {
            int length;
            int index;
            char* character;
        } line;
        line.length = strlen(scan.record->text);
        line.character = scan.record->text;
        for (line.index = 0; line.index < (line.length & ~0); ++line.index) {
            if (*line.character == '\n' || *line.character == '\t')
                *line.character = ' ';
            if (*line.character == '\r') {
                --line.length;
                memmove(line.character, line.character + 1, line.length - line.index);
                scan.record->text[line.length] = 0;
                --line.index;
                --line.character;
            }
            ++line.character;
        }
        scan.record = (MovieTextRecord*)((char*)scan.record + scan.record->size);
    }
    if (status == 10) {
        switch (mediaType) {
        case 3:
        case 6:
        case 8:
            scan.record = (MovieTextRecord*)textBuffer;
            for (scan.recordIndex = 0; scan.recordIndex < (textCount & ~0); ++scan.recordIndex) {
                double converted;
                if (scan.record->firstTime > 1)
                    scan.record->firstTime = (int)(converted = scan.record->firstTime * sequenceFrameTime);
                else
                    scan.record->firstTime = 1;
                if (scan.record->lastTime != -1)
                    scan.record->lastTime = (int)(converted = scan.record->lastTime * sequenceFrameTime);
                scan.record = (MovieTextRecord*)((char*)scan.record + scan.record->size);
            }
            break;
        default:
            break;
        }
    } else if (status == 11) {
        // Format 11 stores timestamps in their playback units.
    } else {
        textBuffer = 0;
        textCount = 0;
    }
    return status;
}

void MovieSequenceView::Clear()
{
    if (IsActive()) {
        if (entries)
            delete[] entries;
        if (textBuffer)
            delete[] textBuffer;
        entries = 0;
        textBuffer = 0;
        textCount = 0;
        currentRecord = 0;
        recordIndex = -1;
        lastTime = -1;
        active = 0;
    }
}

class MovieOverlay {
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;

public:
    virtual ~MovieOverlay();
};

#pragma pack(push, 1)
struct SmackOverlayRectangle : MediaRect {
    SmackOverlayRectangle() { left = top = right = bottom = 0; }
};

class SmackPlayerWindow : public Dialog {
    SmackClip* clip;
    MovieSequenceView sequence;
    char path[0x80];
    int finished;
    int allowIntroSkip;
    int unknown242;
    int unknown246;
    int lostFocus;
    unsigned long elapsedBeforePause;
    unsigned long playbackStart;
    float timingScale;
    float frameTimeScale;
    int pauseOverlayDirty;
    SmackOverlayRectangle pauseOverlayArea;
    int volume;
    MovieOverlay* pauseOverlay;
    int result;

public:
    SmackPlayerWindow();
    friend int __cdecl PlaySmackMovie(const char*, int, unsigned long, float, int, float);
    void PlayMovie(const char* filename, int captions, unsigned long openFlags,
                   float scale, int suppressCaptions, float frameScale);
    virtual ~SmackPlayerWindow();
    void RunPlayback();
    void SetPlaybackPaused(int paused);
    virtual void OnCancel();
    virtual void OnChar(int key);
    virtual void OnTimer(int timer);
    virtual void OnRefresh(int redraw);
    virtual void Paint();
    virtual void OnLoseAppFocus();
    virtual void OnAcquireAppFocus();
};
#pragma pack(pop)

SmackPlayerWindow::SmackPlayerWindow() : Dialog(1018, 0, 0)
{
    clip = 0;
    path[0] = 0;
    lostFocus = 0;
    elapsedBeforePause = 0;
    playbackStart = timeGetTime();
    pauseOverlay = 0;
    pauseOverlayDirty = 0;
    finished = 0;
    unknown242 = 0;
    allowIntroSkip = 0;
    unknown246 = 0;
    timingScale = 0.99f;
    frameTimeScale = 0;
    volume = 0;
    result = 0;
}

SmackPlayerWindow::~SmackPlayerWindow()
{
    if (clip)
        delete clip;
}

void SmackPlayerWindow::RunPlayback()
{
    finished = 0;
    result = 0;
    GetAsyncKeyState(MovieAbortKey());
    Move(-1, -1);
    Size(0, 0, 1);
    Hide(0);
    sequence.Begin(0);
    windowManager->SetTimer(0x50, 0x200, this);

    PlayerMessage message;
    for (;;) {
        if (PeekMessageA(&message, 0, 0, 0, 1)) {
            if (message.message == 0x12) {
                break;
            }
            TranslateMessage(&message);
            DispatchMessageA(&message);
        } else {
            if (finished) {
                break;
            } else if (!SmackWait(clip->Handle()) && clip->IsPlaying()) {
                clip->DecodeFrame();
                if (clip->HasEnded()) {
                    OnCancel();
                    break;
                }
            }
        }
    }
}

void SmackPlayerWindow::OnChar(int key)
{
    if (clip->IsPaused()) {
        SetPlaybackPaused(0);
    } else {
        switch (key) {
        case 13:
            OnCancel();
            result = 3;
            break;
        case 27:
            if (!(GetAsyncKeyState(17) & 0x8000)) {
                OnCancel();
                result = 2;
            }
            break;
        case 32:
            if (allowIntroSkip && clip->CurrentFrame() < 2001) {
                clip->RestartAtFrame(2001);
                elapsedBeforePause = 0x1FEFA;
                playbackStart = timeGetTime();
            } else {
                OnCancel();
                result = 2;
            }
            break;
        default:
            break;
        }
    }
}

extern unsigned long movieBackgroundColor;

void SmackPlayerWindow::SetPlaybackPaused(int paused)
{
    if (paused) {
        SmackSoundOnOff(clip->Handle(), 0);
        elapsedBeforePause += timeGetTime() - playbackStart;
        SmackClip::PauseClip(clip);
        pauseOverlayDirty = 1;
    } else {
        Canvas* canvas = windowManager->BeginPaint(0);
        canvas->SetRasterMode(0, -1);
        Canvas::Fill(canvas, 1);
        Canvas::SetColor(canvas, movieBackgroundColor);
        canvas->DrawRectangle(pauseOverlayArea);
        if (pauseOverlay) {
            windowManager->Screen()->BlitOverlay(pauseOverlayArea.Left(), pauseOverlayArea.Top(), pauseOverlay);
            delete pauseOverlay;
            pauseOverlay = 0;
        }
        windowManager->EndPaint();
        GetAsyncKeyState(MovieAbortKey());
        playbackStart = timeGetTime();
        clip->Play();
        SmackSoundOnOff(clip->Handle(), 1);
    }
}

class PlaybackModeView {
public:
    unsigned char unknown00[0x90];
    int mode;
};

class PlaybackSessionView {
public:
    unsigned char unknown00[0xA8];
    int restoring;
    PlaybackModeView* current;

    void ClearRestoring() { restoring = 0; }
    void LoadBackdrop(int index);
};

extern PlaybackSessionView* playbackSession;
extern unsigned char restrictMovieRestore;
extern MciClip globalMciClip;

inline unsigned char IsMovieRestoreRestricted() { return restrictMovieRestore; }

inline int MovieRestoreBlockedByMode()
{
    return playbackSession->current->mode == 5 || playbackSession->current->mode == 6;
}

int MciClip::CacheRectangle(MediaRect rectangle)
{
    if (IsDigitalVideo()) {
        cachedRectangle = rectangle;
        rectangleCached = 1;
    }
    return 0;
}

void SmackPlayerWindow::OnCancel()
{
    finished = 1;
    windowManager->KillTimer(0x200, this);
    EndDialog(0);
}

void SmackPlayerWindow::OnLoseAppFocus()
{
    lostFocus = 1;
    clip->SetState(3);
    clip->Close();
    elapsedBeforePause += timeGetTime() - playbackStart;
}

void SmackPlayerWindow::OnAcquireAppFocus()
{
    if ((!IsMovieRestoreRestricted() || !MovieRestoreBlockedByMode()) && clip->Reopen()) {
        playbackStart = timeGetTime();
        elapsedBeforePause = 0;
        clip->SetVolume(volume);
        clip->Play();
        playbackSession->ClearRestoring();
    } else {
        OnCancel();
        result = 3;
    }
    lostFocus = 0;
}

#pragma pack(push, 1)
class MciPlayerWindow : public Dialog {
    int mediaType;
    MovieSequenceView sequence;
    char path[0xC0];
    int finished;
    int unknown27E;
    int suspended;
    int unknown286;
    int halfWidth;
    unsigned long elapsedBeforePause;
    unsigned long playbackStart;
    int delayedRestart;
    float timingScale;
    float unknown29E;
    int playbackState;
    int introSkipped;
    long windowX;
    long windowY;
    long windowHeight;
    long windowWidth;
    int result;

public:
    MciPlayerWindow();
    void PlayMovie(int type, const char* filename, int captions, int compact,
                   float scale, int fullFrame, float option);
    friend int __cdecl PlayMciMovie(const char*, int, int, int, float, int, float);
    virtual ~MciPlayerWindow();
    void RunPlayback();
    virtual void OnCancel();
    virtual void OnChar(int key);
    virtual void OnTimer(int timer);
    virtual void Paint();
    virtual void OnLoseAppFocus();
    virtual void OnAcquireAppFocus();
};
#pragma pack(pop)

MciPlayerWindow::MciPlayerWindow() : Dialog(1018, 0, 0)
{
    result = 0;
    mediaType = 0;
    memset(path, 0, 0x80);
    memset(path + 0x80, 0, 0x40);
    finished = 0;
    unknown27E = 0;
    unknown286 = 0;
    suspended = 1;
    halfWidth = 0;
    delayedRestart = 0;
    elapsedBeforePause = 0;
    playbackStart = 0;
    playbackState = 0;
    introSkipped = 0;
}

MciPlayerWindow::~MciPlayerWindow()
{
}

void MciPlayerWindow::RunPlayback()
{
    finished = 0;
    sequence.Begin(0);
    Move(-1, -1);
    Size(0, 0, 1);
    windowManager->SetTimer(80, 0x200, this);
    Hide(0);
    result = 0;
}

void MciPlayerWindow::OnCancel()
{
    if (result == 1 && (mediaDriverConfig->DvdFlags() & 1)) {
        // The driver owns the display window in this state.
    } else {
        globalMciClip.Freeze();
        globalMciClip.Pause(0);
    }
    suspended = 1;
    finished = 1;
    windowManager->KillTimer(0x200, this);
    EndDialog(0);
}

void MciPlayerWindow::Paint()
{
}

void MciPlayerWindow::OnLoseAppFocus()
{
    suspended = 1;
    globalMciClip.Pause(0);
    globalMciClip.Close();
}

class MovieAudioView {
public:
    unsigned long MasterVolume();
};

extern MovieAudioView* movieAudio;
extern unsigned long movieBackgroundColor;
extern int mciPlaybackMode;

#include "retail-resource.h"

extern Resource32* movieResources;
extern AAFont* movieFont;
extern unsigned long movieTextColor;
float zeroMovieTime = 0.0f;

class MovieFocusGate {
public:
    unsigned char unknown00[0x10C];
    int active;
    int IsActive() { return active; }
};

class MovieDisplayState {
public:
    int PrepareForRestart();
    int CloseDvd(int redraw);
private:
    unsigned char unknown00[0x14];
    int deviceType;
};

extern MovieFocusGate* movieFocusGate;
extern MovieDisplayState* movieDisplayState;
char introMovieName[] = "C01.022";

template<int Width, int Top, int Bottom>
struct ResumeMessagePosition {
    static void Apply(MediaRect& rectangle, int& textWidth)
    {
        if (1) {
            if ((Width - textWidth) / 2 < textWidth + (Width - textWidth) / 2) {
                rectangle.left = (Width - textWidth) / 2;
                rectangle.right = textWidth + (Width - textWidth) / 2;
            } else {
                rectangle.left = textWidth + (Width - textWidth) / 2;
                rectangle.right = (Width - textWidth) / 2;
            }
            if (Top < Bottom) {
                rectangle.top = Top;
                rectangle.bottom = Bottom;
            } else {
                rectangle.top = Bottom;
                rectangle.bottom = Top;
            }
        } else {
            rectangle.left = (Width - textWidth) / 2;
            rectangle.right = textWidth + (Width - textWidth) / 2;
            rectangle.top = Top;
            rectangle.bottom = Bottom;
        }
    }
};

int AAFont::PairWidth(unsigned char character, unsigned char following)
{
    int width = 0;
    if (character) {
        width += data->glyphs[character].width;
        if (following) {
            width += data->glyphs[character].rightSpacing;
            width += data->glyphs[following].leftSpacing;
        }
    }
    return width;
}

inline int MciPlaybackIsPaused()
{
    return mciPlaybackMode == 3 ? 1 : 0;
}

inline int MciPlaybackIsPlaying()
{
    return mciPlaybackMode == 2 ? 1 : 0;
}

inline void SetMovieBackground(MediaRect& rectangle)
{
    if (0 < 800) {
        rectangle.left = 0;
        rectangle.right = 800;
    } else {
        rectangle.left = 800;
        rectangle.right = 0;
    }
    if (0 < 600) {
        rectangle.top = 0;
        rectangle.bottom = 600;
    } else {
        rectangle.top = 600;
        rectangle.bottom = 0;
    }
    if (0) {
        rectangle.left = 0;
        rectangle.right = 800;
        rectangle.top = 0;
        rectangle.bottom = 600;
    }
}

void MciPlayerWindow::OnChar(int key)
{
    struct {
        char label[256];
        MediaRect rectangle;
        Canvas* canvas;
        int paused;
    } paint;
    paint.paused = MciPlaybackIsPaused();
    GetAsyncKeyState(32);
    GetAsyncKeyState(13);
    GetAsyncKeyState(27);
    if (paint.paused) {
        if (playbackState) {
            return;
        }
        if ((unsigned char)(MovieAbortKey() % 0x10000U) != toupper(key)) {
            ClearResumeRectangle(paint.rectangle);
            movieResources->GetString(0xC98, paint.label, sizeof(paint.label));
            int width = movieFont->TextWidth(paint.label);
            paint.canvas = windowManager->BeginPaint(0);
            Canvas::SetColor(paint.canvas, movieBackgroundColor);
            Canvas::Fill(paint.canvas, 1);
            if (windowManager->Screen()->Width() == 800) {
                ResumeMessagePosition<800, 160, 180>::Apply(paint.rectangle, width);
            } else {
                ResumeMessagePosition<640, 100, 120>::Apply(paint.rectangle, width);
            }
            paint.canvas->DrawRectangle(paint.rectangle.left, paint.rectangle.top,
                paint.rectangle.right, paint.rectangle.bottom);
            windowManager->EndPaint();
            globalMciClip.Unfreeze();
            globalMciClip.Play(0);
            playbackStart = timeGetTime();
        }
    } else if (key == -5) {
        globalMciClip.Freeze();
        globalMciClip.Pause(0);
        playbackState = 3;
        elapsedBeforePause += timeGetTime() - playbackStart;
    }
}

void MciPlayerWindow::OnTimer(int timer)
{
    struct {
        MediaRect background;
        unsigned long flags;
        char name[16];
        char extension[8];
        long reportedTime;
        int scaledTime;
        unsigned long now;
        int advanceSequence;
        int time;
        int width;
        char label[256];
        Canvas* pauseCanvas;
        Canvas* restartCanvas;
    } scratch;
    PenPosition shadow800;
    PenPosition previous800;
    if (timer == 0x200 && !suspended) {
        struct {
            unsigned long foreground640, foreground800, pauseColor, restartColor;
        } colors;
        PenPosition shadow640;
        PenPosition previous640;
        suspended = 1;
        if (delayedRestart) {
            if (!movieFocusGate->IsActive()) {
                --delayedRestart;
                if (!delayedRestart) {
                    movieDisplayState->PrepareForRestart();
                    scratch.restartCanvas = windowManager->BeginPaint(0);
                    colors.restartColor = movieBackgroundColor;
                    Canvas::SetColorFromReference(scratch.restartCanvas, colors.restartColor);
                    Canvas::Fill(scratch.restartCanvas, 1);
                    SetMovieBackground(scratch.background);
                    scratch.restartCanvas->DrawRectangle(scratch.background.left, scratch.background.top, scratch.background.right, scratch.background.bottom);
                    windowManager->EndPaint();
                    globalMciClip.ConfigureWindow(0);
                    globalMciClip.SeekToStartPosition(0);
                    globalMciClip.Play(0);
                    elapsedBeforePause = 0;
                    playbackStart = timeGetTime();
                }
            }
        } else if (playbackState > 0) {
            movieResources->GetString(0xC98, scratch.label, sizeof(scratch.label));
            scratch.width = movieFont->TextWidth(scratch.label);
            scratch.pauseCanvas = windowManager->BeginPaint(0);
            colors.pauseColor = movieBackgroundColor;
            Canvas::SetColorFromReference(scratch.pauseCanvas, colors.pauseColor);
            Canvas::Fill(scratch.pauseCanvas, 1);
            if (windowManager->Screen()->Width() == 800) {
                MoveMoviePen<800, 1, 161>::ApplyInto(scratch.pauseCanvas, scratch.width, shadow800);
                movieFont->Draw(scratch.pauseCanvas, scratch.label, 0);
                colors.foreground800 = movieTextColor;
                Canvas::SetColorFromReference(scratch.pauseCanvas, colors.foreground800);
                MoveMoviePen<800, 0, 160>::ApplyInto(scratch.pauseCanvas, scratch.width, previous800);
                movieFont->Draw(scratch.pauseCanvas, scratch.label, 0);
            } else {
                MoveMoviePen<640, 1, 101>::ApplyInto(scratch.pauseCanvas, scratch.width, shadow640);
                movieFont->Draw(scratch.pauseCanvas, scratch.label, 0);
                MoveMoviePen<640, 0, 100>::ApplyInto(scratch.pauseCanvas, scratch.width, previous640);
                colors.foreground640 = movieTextColor;
                Canvas::SetColorFromReference(scratch.pauseCanvas, colors.foreground640);
                movieFont->Draw(scratch.pauseCanvas, scratch.label, 0);
            }
            windowManager->EndPaint();
            --playbackState;
        } else if (!finished && (MciPlaybackIsPlaying() || MciPlaybackIsPaused())) {
            if (MciPlaybackIsPlaying()) {
                scratch.advanceSequence = 1;
                scratch.now = timeGetTime();
                elapsedBeforePause += scratch.now - playbackStart;
                playbackStart = scratch.now;
                scratch.time = (int)(elapsedBeforePause * timingScale);
                if (mediaDriverConfig->DvdFlags() & 2) {
                } else {
                    scratch.reportedTime = globalMciClip.GetTimePosition(0);
                    scratch.scaledTime = (int)(scratch.reportedTime * 4);
                    if (scratch.scaledTime) {
                        if (scratch.time + 250 < scratch.scaledTime) {
                            scratch.time = scratch.scaledTime;
                        } else if (scratch.time - 250 > scratch.scaledTime) {
                            scratch.time = scratch.scaledTime;
                        }
                    }
                }
                if (scratch.advanceSequence) {
                    sequence.Begin(scratch.time);
                }
            }
            if (globalMciClip.IsDevicePlaying()) {
                result = 1;
                OnCancel();
            } else if (GetAsyncKeyState(17) & 0x8000) {
                // Control suppresses the playback shortcuts for this timer tick.
            } else if (GetAsyncKeyState(27) & 0x8000) {
                OnCancel();
                result = 2;
            } else if (GetAsyncKeyState(32) & 0x8000) {
                _splitpath(path, 0, 0, scratch.name, scratch.extension);
                strcat(scratch.name, scratch.extension);
                if (!introSkipped && !strcmp(scratch.name, introMovieName)) {
                    introSkipped = 1;
                    scratch.flags = mediaDriverConfig->DvdFlags();
                    if (scratch.flags & 0x10) {
                        globalMciClip.Stop(0);
                        globalMciClip.PlayFromTime(0xA618, 0);
                        globalMciClip.Play(0);
                        Sleep(100);
                        playbackStart = timeGetTime();
                        elapsedBeforePause = 0x1FD38;
                        suspended = 0;
                        return;
                    } else if (scratch.flags & 8) {
                        if (globalMciClip.GetFramePosition(0) < 0x4C1) {
                            globalMciClip.Stop(0);
                            globalMciClip.PlayFromTime(0xA618, 0);
                            globalMciClip.Play(0);
                            Sleep(100);
                            playbackStart = timeGetTime();
                            elapsedBeforePause = 0x1FD38;
                            suspended = 0;
                            return;
                        }
                    } else if (scratch.flags & 4) {
                    } else {
                        if (globalMciClip.GetTimePosition(0) < 0xA618) {
                            globalMciClip.SeekToFrame(0x4F7, 0);
                            globalMciClip.Play(0);
                            Sleep(100);
                            playbackStart = timeGetTime();
                            elapsedBeforePause = 0x1FD38;
                            suspended = 0;
                            return;
                        }
                    }
                }
                OnCancel();
                result = 2;
            } else if (GetAsyncKeyState(13) & 0x8000) {
                OnCancel();
                result = 3;
            } else if (GetAsyncKeyState(MovieAbortKey()) & 0x8000) {
                OnChar(-5);
            }
        }
        suspended = 0;
    }
}

template<int Width, int Top>
struct SmackPauseGeometry {
    static void SetLeft(MediaRect& rectangle, int& textWidth)
    {
        rectangle.left = (Width - textWidth) / 2;
    }
    static void SetTop(MediaRect& rectangle)
    {
        rectangle.top = Top;
    }
    static void SetOrigin(MediaRect& rectangle, int& textWidth)
    {
        SetLeft(rectangle, textWidth);
        SetTop(rectangle);
    }
};

int MciClip::FirstDigitalVideoDevice(char* name)
{
    struct {
        unsigned long error;
        SystemInfoParameters info;
        char name[128];
        int found;
    } request;
    request.found = 0;
    if (name) {
        request.info.callback = 0;
        request.info.result = &enumerationCount;
        request.info.size = sizeof(enumerationCount);
        request.info.number = 0;
        request.info.deviceType = (unsigned int)-1;
        request.error = mciSendCommandA((unsigned int)-1, SystemInfo, SystemInfoQuantity, (unsigned long)&request.info);
        if (!request.error) {
            for (enumerationIndex = 1; (enumerationIndex & ~0UL) <= enumerationCount; ++enumerationIndex) {
                request.info.callback = 0;
                request.info.result = request.name;
                request.info.size = sizeof(request.name);
                request.info.number = enumerationIndex;
                request.info.deviceType = (unsigned int)-1;
                request.error = mciSendCommandA((unsigned int)-1, SystemInfo, SystemInfoName, (unsigned long)&request.info);
                if (!request.error && request.info.deviceType == 0x208) {
                    strcpy(name, request.name);
                    request.found = 1;
                    break;
                }
            }
        }
    }
    return request.found;
}

void SmackClip::Close()
{
    if (movie) {
        SmackClose(movie);
        movie = 0;
    }
}

inline unsigned long SetPauseBackground(Canvas*& canvas, unsigned long color)
{
    canvas->color = color;
    return color;
}

void SmackPlayerWindow::OnTimer(int timer)
{
    struct {
        int scaledFrame;
        unsigned long now;
        int advanceSequence;
        int time;
        int width;
        char label[256];
        Canvas* canvas;
    } scratch;
    if (timer == 0x200 && !lostFocus) {
        lostFocus = 1;
        if (clip) {
            if (clip->HasEnded()) {
                result = 1;
                lostFocus = 0;
                OnCancel();
                return;
            }
            if (clip->IsPlaying()) {
                if (GetAsyncKeyState(MovieAbortKey()) & 1) {
                    SetPlaybackPaused(1);
                }
            } else if (pauseOverlayDirty > 0) {
                movieResources->GetString(0xC98, scratch.label, sizeof(scratch.label));
                scratch.width = movieFont->TextWidth(scratch.label);
                scratch.canvas = windowManager->BeginPaint(0);
                SetPauseBackground(scratch.canvas, movieBackgroundColor);
                Canvas::Fill(scratch.canvas, 1);
                if (windowManager->Screen()->Width() == 800) {
                    SmackPauseGeometry<800, 160>::SetOrigin(pauseOverlayArea, scratch.width);
                    pauseOverlayArea.SetRight(pauseOverlayArea.left + scratch.width + 2);
                    pauseOverlayArea.SetBottom(movieFont->Height() + 163);
                    if (!pauseOverlay) {
                        pauseOverlay = windowManager->Screen()->CaptureOverlay(pauseOverlayArea);
                    }
                    MoveMoviePen<800, 1, 161>::Apply(scratch.canvas, scratch.width);
                    movieFont->Draw(scratch.canvas, scratch.label, 0);
                    Canvas::SetColor(scratch.canvas, movieTextColor);
                    MoveMoviePen<800, 0, 160>::Apply(scratch.canvas, scratch.width);
                    movieFont->Draw(scratch.canvas, scratch.label, 0);
                } else {
                    SmackPauseGeometry<640, 100>::SetOrigin(pauseOverlayArea, scratch.width);
                    pauseOverlayArea.SetRight(pauseOverlayArea.left + scratch.width + 2);
                    pauseOverlayArea.SetBottom(movieFont->Height() + 103);
                    if (!pauseOverlay) {
                        pauseOverlay = windowManager->Screen()->CaptureOverlay(pauseOverlayArea);
                    }
                    MoveMoviePen<640, 1, 101>::Apply(scratch.canvas, scratch.width);
                    movieFont->Draw(scratch.canvas, scratch.label, 0);
                    MoveMoviePen<640, 0, 100>::Apply(scratch.canvas, scratch.width);
                    Canvas::SetColor(scratch.canvas, movieTextColor);
                    movieFont->Draw(scratch.canvas, scratch.label, 0);
                }
                windowManager->EndPaint();
                --pauseOverlayDirty;
            }
            if (clip->IsPlaying()) {
                scratch.advanceSequence = 1;
                scratch.now = timeGetTime();
                elapsedBeforePause += scratch.now - playbackStart;
                playbackStart = scratch.now;
                scratch.time = (int)(elapsedBeforePause * timingScale);
                if (frameTimeScale != zeroMovieTime) {
                    scratch.scaledFrame = (int)(clip->FrameIndex() * frameTimeScale);
                    if (scratch.time + 250 < scratch.scaledFrame) {
                        scratch.time = scratch.scaledFrame;
                    } else if (scratch.time - 250 > scratch.scaledFrame) {
                        scratch.time = scratch.scaledFrame;
                    }
                }
                if (scratch.advanceSequence) {
                    sequence.Begin(scratch.time);
                }
            }
        }
        lostFocus = 0;
    }
}

int MciClip::PutWindowRect(long left, long top, long right, long bottom)
{
    if (IsDigitalVideo() && window) {
        PutParameters parameters;
        parameters.rectangle.left = left;
        parameters.rectangle.top = top;
        parameters.rectangle.right = right;
        parameters.rectangle.bottom = bottom;
        lastError = mciSendCommandA(device, PutRectangle, Rectangle | PutWindow, (unsigned long)&parameters);
        if (!lastError) {
            return 1;
        }
    }
    return 0;
}

void SmackPlayerWindow::OnRefresh(int redraw)
{
    if (redraw) {
        struct {
            MediaRect background;
            Canvas* canvas;
        } paint;
        SetMovieBackground(paint.background);
        paint.canvas = windowManager->BeginPaint(0);
        paint.canvas->SetRasterMode(0, -1);
        Canvas::Fill(paint.canvas, 1);
        Canvas::SetColor(paint.canvas, movieBackgroundColor);
        paint.canvas->DrawRectangle(paint.background.left, paint.background.top,
            paint.background.right, paint.background.bottom);
        windowManager->EndPaint();
    }
}

int MciClip::SetVolume(unsigned long volume)
{
    if (IsDigitalVideo() && window) {
        SetAudioParameters parameters;
        parameters.callback = 0;
        parameters.item = VolumeItem;
        parameters.value = volume;
        lastError = mciSendCommandA(device, SetAudio, SetAudioItem | SetAudioValue, (unsigned long)&parameters);
        if (!lastError) {
            return 1;
        }
    }
    return 0;
}

void MciPlayerWindow::OnAcquireAppFocus()
{
    if ((!IsMovieRestoreRestricted() || !MovieRestoreBlockedByMode()) && globalMciClip.Reopen()) {
        struct {
            MediaRect background;
            Canvas* canvas;
            DirectDrawSurface* surface;
            unsigned long volume;
        } request;
        globalMciClip.CenterCachedRectangle();
        if (mediaDriverConfig->DvdFlags() & 0x8000) {
            windowManager->GetDDVideo()->GetSurface(&request.surface);
            globalMciClip.SetupMciSurface(request.surface, 0);
        } else if (mediaDriverConfig->DvdFlags() & 1) {
            globalMciClip.PutWindowRect(windowX, windowY, windowWidth, windowHeight);
        }

        if (mediaDriverConfig->MuteMovieVolume() || mediaDriverConfig->MuteMovieAudio()) {
            request.volume = 0;
        } else {
            request.volume = mediaDriverConfig->MovieVolume() * mediaDriverConfig->MovieVolumeScale() / 10;
        }
        if (movieAudio) {
            request.volume = movieAudio->MasterVolume() * request.volume / 100;
        }
        globalMciClip.SetVolume(request.volume);
        GetAsyncKeyState(MovieAbortKey());

        SetMovieBackground(request.background);

        request.canvas = windowManager->BeginPaint(0);
        Canvas::SetColor(request.canvas, movieBackgroundColor);
        Canvas::Fill(request.canvas, 1);
        request.canvas->DrawRectangle(request.background.left, request.background.top, request.background.right, request.background.bottom);
        windowManager->EndPaint();
        playbackSession->ClearRestoring();
        delayedRestart = 30;
    } else {
        OnCancel();
        result = 3;
    }
    suspended = 0;
}

extern void* gameWindow;
char smackIntroMovieName[] = "C01.022";

inline int SmackCaptionsEnabled(const int& captions) { return captions; }



inline void FinishMovieSequence(MovieSequenceView& sequence)
{
    sequence.Clear();
}

void SmackPlayerWindow::PlayMovie(const char* filename, int captions, unsigned long openFlags,
                                  float scale, int suppressCaptions, float frameScale)
{
    struct PlaybackSetup {
        MediaRect background;
        Canvas* canvas;
        MediaRect captionArea;
        char name[16];
        char extension[8];
        int captionHeight;
    } setup;
    strcpy(path, filename);
    _splitpath(path, 0, 0, setup.name, setup.extension);
    strcat(setup.name, setup.extension);
    if (!strcmp(setup.name, smackIntroMovieName))
        allowIntroSkip = 1;
    else
        allowIntroSkip = 0;
    timingScale = scale;
    frameTimeScale = frameScale;
    clip = new SmackClip(openFlags);
    setup.captionHeight = 480;
    if (!suppressCaptions && captions) {
        if (sequence.Load(path, 8, 0, 0, windowManager->GetDlgFont(), windowManager->GetDlgFont()->Height() + 2, 0))
            setup.captionHeight = 400;
    }
    if (clip->Open(path)) {
        if (mediaDriverConfig->MuteMovieVolume() || mediaDriverConfig->MuteMovieAudio()) {
            volume = 0;
        } else {
            volume = mediaDriverConfig->MovieVolume() * mediaDriverConfig->MovieVolumeScale() / 100;
        }
        if (movieAudio) {
            volume = (int)movieAudio->MasterVolume() * volume / 100;
        }
        clip->SetVolume(volume);

        if (SmackCaptionsEnabled(captions))
            SetSmackCaptionBounds(setup.captionArea);
        playbackStart = timeGetTime();
        clip->Play();

        SetMovieBackground(setup.background);
        setup.canvas = windowManager->BeginPaint(0);
        setup.canvas->SetRasterMode(0, -1);
        Canvas::Fill(setup.canvas, 1);
        Canvas::SetColor(setup.canvas, movieBackgroundColor);
        setup.canvas->DrawRectangle(setup.background.left, setup.background.top,
                                    setup.background.right, setup.background.bottom);
        windowManager->EndPaint();
        DoModal();
        clip->Close();
        FinishMovieSequence(sequence);
    }
    return;
}

void MciPlayerWindow::PlayMovie(int type, const char* filename, int captions, int compact,
                                float scale, int fullFrame, float option)
{
    struct PlaybackSetup {
        AAFont* font;
        unsigned long color;
        MediaRect background;
        Canvas* canvas;
        DirectDrawSurface* surface;
        unsigned long volume;
        void* owner;
    } setup;
    setup.owner = gameWindow;
    if (mediaDriverConfig->DvdFlags() & 0x20)
        compact = 1;

    if (windowManager->Screen()->Width() == 640)
        halfWidth = 1;
    else
        halfWidth = 0;
    strcpy(path, filename);
    mediaType = type;
    timingScale = scale;
    unknown29E = option;
    if (captions) {
        setup.font = windowManager->GetDlgFont();
        sequence.Load(path, type, 0, 0, windowManager->GetDlgFont(), setup.font->Height() + 2, 0);
    }
    if (halfWidth) {
        if (fullFrame) {
            windowX = 0;
            windowY = 0;
            windowWidth = 640;
            windowHeight = 480;
        } else if (mediaDriverConfig->DvdFlags() & 1) {
            windowX = 0;
            windowY = 48;
            windowWidth = 640;
            windowHeight = 356;
        } else {
            windowX = 0;
            windowY = 60;
            windowWidth = 640;
            windowHeight = 345;
        }
    } else {
        if (fullFrame) {
            windowX = 40;
            windowY = 60;
            windowWidth = 720;
            windowHeight = 480;
        } else if (mediaDriverConfig->DvdFlags() & 1) {
            windowX = 40;
            windowY = 60;
            windowWidth = 720;
            windowHeight = 400;
        } else {
            windowX = 40;
            windowY = 140;
            windowWidth = 720;
            windowHeight = 320;
        }
    }

    if (globalMciClip.Open(mediaType, path, setup.owner, windowX, windowY, windowWidth, windowHeight, compact)) {
        if (mediaDriverConfig->DvdFlags() & 0x8000) {
            windowManager->GetDDVideo()->GetSurface(&setup.surface);
            globalMciClip.SetupMciSurface(setup.surface, 0);
        }
        globalMciClip.CenterCachedRectangle();
        if (mediaDriverConfig->DvdFlags() & 0x801)
            globalMciClip.PutWindowRect(windowX, windowY, windowWidth, windowHeight);
        if (mediaDriverConfig->DvdFlags() & 0x400)
            globalMciClip.PutDestinationRect(windowX, windowY, windowWidth, windowHeight);

        if (mediaDriverConfig->MuteMovieVolume() || mediaDriverConfig->MuteMovieAudio())
            setup.volume = 0;
        else
            setup.volume = mediaDriverConfig->MovieVolume() * mediaDriverConfig->MovieVolumeScale() / 10;
        if (movieAudio)
            setup.volume = movieAudio->MasterVolume() * setup.volume / 100;
        globalMciClip.SetVolume(setup.volume);
        GetAsyncKeyState(MovieAbortKey());

        SetMovieBackground(setup.background);
        setup.canvas = windowManager->BeginPaint(0);
        setup.color = movieBackgroundColor;
        Canvas::SetColorFromReference(setup.canvas, setup.color);
        Canvas::Fill(setup.canvas, 1);
        setup.canvas->DrawRectangle(setup.background.left, setup.background.top,
                                    setup.background.right, setup.background.bottom);
        windowManager->EndPaint();

        ::SetFocus(gameWindow);
        globalMciClip.Play(0);
        elapsedBeforePause = 0;
        playbackStart = timeGetTime();
        suspended = 0;
        DoModal();
        suspended = 1;
        if (!(mediaDriverConfig->DvdFlags() & 1) || (mediaDriverConfig->DvdFlags() & 0x80))
            globalMciClip.Close();
    }
    FinishMovieSequence(sequence);
}

int __cdecl PlayMciMovie(const char* filename, int type, int captions, int compact,
                         float scale, int fullFrame, float option)
{
    int interrupted = 0;
    {
        MciPlayerWindow player;
        player.PlayMovie(type, filename, captions, compact, scale, fullFrame, option);
        if (player.result == 3)
            interrupted = 1;
        return interrupted;
    }
}

int __cdecl PlaySmackMovie(const char* filename, int captions, unsigned long openFlags,
                          float scale, int suppressCaptions, float frameScale)
{
    int interrupted = 0;
    SmackPlayerWindow* player = new SmackPlayerWindow;
    GetAsyncKeyState(MovieAbortKey());
    GetAsyncKeyState(0x11);
    if (player) {
        player->PlayMovie(filename, captions, openFlags, scale, suppressCaptions, frameScale);
        if (player->result == 3)
            interrupted = 1;
        delete player;
    }
    return interrupted;
}

int __cdecl CloseDvdMovie(int redraw)
{
    int closed = 0;
    if ((mediaDriverConfig->DvdFlags() & 1) && !(mediaDriverConfig->DvdFlags() & 0x80)) {
        closed = globalMciClip.Close();
        windowManager->SetFocus(0);
        if (closed && redraw) {
            playbackSession->LoadBackdrop(0);
            ((Window*)playbackSession)->OnRefresh(1);
        }
    }
    return closed;
}

CaptionWindowState::CaptionWindowState(ListBox* target)
{
    window = target;
    if (window)
        Window::WriteStyle(window, Window::ReadStyle(window) | 0x4000);
    ownsWindow = 0;
}

void MciClip::GetVideoDimensions(long* width, long* height)
{
    *width = videoArea.right;
    *height = videoArea.bottom;
}

void CaptionWindowState::Erase()
{
    if (!window)
        return;
    ((ListBox*)window)->Reset(1);
}

CaptionWindowState::~CaptionWindowState()
{
    if (ownsWindow && window) {
        window->Hide(1);
        delete window;
    }
}

class BitmapFontView {
    unsigned char unknown00[0x218];
    unsigned char widths[256];

public:
    int GlyphWidth(unsigned char character);
};

extern "C" char* __cdecl WrapMovieCaption(char* text, int width, unsigned char mode, char* line,
                                         int* renderedWidth, AAFont* font, unsigned char antialias)
{
    if (!text) {
        if (line)
            *line = 0;
        return 0;
    }
    if (!line)
        return text + strlen(text);

    struct CaptionBreak {
        BitmapFontView* bitmap;
        AAFont* antialiased;
        unsigned char character;
        char* lineBreak;
        short breakWidth;
        char* textBreak;
    } state;
    state.bitmap = (BitmapFontView*)font;
    state.antialiased = font;
    state.breakWidth = 0;
    *renderedWidth = 0;
    while (*renderedWidth <= width) {
        state.character = *text++;
        if (state.character == '\n') {
            if (mode & 2)
                state.character = ' ';
            else
                break;
        }
        if (state.character == ' ') {
            state.breakWidth = (short)*renderedWidth;
            state.textBreak = text;
            state.lineBreak = line;
        } else if (!state.character) {
            --text;
            break;
        } else if (state.character == '\r') {
            if (mode & 2)
                continue;
            else
                break;
        }

        *line++ = state.character;
        if (!antialias)
            *renderedWidth += state.bitmap->GlyphWidth(state.character);
        else
            *renderedWidth = *renderedWidth + static_cast<unsigned int>(state.antialiased->PairWidth(state.character, *text));
    }

    if (*renderedWidth > width) {
        if (state.breakWidth) {
            text = state.textBreak;
            line = state.lineBreak;
            *renderedWidth = state.breakWidth;
        } else {
            if (!antialias)
                *renderedWidth -= state.bitmap->GlyphWidth(state.character);
            else
                *renderedWidth = *renderedWidth - static_cast<unsigned int>(state.antialiased->PairWidth(state.character, *text));
            --text;
            --line;
            if (mode & 1) {
                while (1) {
                    state.character = *text++;
                    if (!state.character) {
                        --text;
                        break;
                    }
                    if (state.character == '\r')
                        break;
                    if (state.character == '\n')
                        break;
                }
            }
        }
    }

    *line = 0;
    return text;
}

struct CaptionColor {
    unsigned long value;
};

class CaptionPalette {
    unsigned long unknown00;
    CaptionColor colors[70];

public:
    CaptionColor GetColor(int index);
};

extern CaptionPalette* captionPalette;
extern int captionDebugLevel;
extern unsigned long captionDebugColor;
int captionX[2][2] = { {15, 80}, {465, 580} };
int captionY[2][16] = {
    {440, 0, 0, 0, 430, 450, 0, 0, 420, 440, 460, 0, 420, 435, 450, 465},
    {520, 0, 0, 0, 510, 530, 0, 0, 500, 520, 540, 0, 500, 515, 530, 545}
};

template<int Width, int Top, int Bottom>
struct CaptionBounds {
    static void Set(MediaRect& area)
    {
        if (0 < Width) {
            area.left = 0;
            area.right = Width;
        } else {
            area.left = Width;
            area.right = 0;
        }
        if (Top < Bottom) {
            area.top = Top;
            area.bottom = Bottom;
        } else {
            area.top = Bottom;
            area.bottom = Top;
        }
        if (0) {
            area.left = 0;
            area.right = Width;
            area.top = Top;
            area.bottom = Bottom;
        }
    }
};



CaptionColor CaptionPalette::GetColor(int index)
{
    if (index < 70)
        return colors[index];
    return colors[0];
}

void Canvas::DrawText(char* text, int style)
{
    if (!font)
        return;
    font->DrawText(this, text, style);
}

int BitmapFontView::GlyphWidth(unsigned char character)
{
    if (character)
        return widths[character];
    return 0;
}

int AAFont::TextWidth(char* text)
{
    int width = 0;
    if (!text)
        return 0;
    while (*text) {
        width += data->glyphs[(unsigned char)*text].width;
        if (text[1])
            width += data->glyphs[(unsigned char)*text].rightSpacing;
        ++text;
        if (*text)
            width += data->glyphs[(unsigned char)*text].leftSpacing;
    }
    return width;
}

extern int captionWindowBorder;

int ListBox::GetUsableWidth()
{
    Rect area = WindowRect();
    return area.Width() - 2 * captionWindowBorder - 2;
}

void CaptionWindowState::AddLine(const char* text, int color)
{
    if (!window)
        return;

    struct {
        unsigned int length;
        char line[256];
        int lastSpace;
        int available;
        AAFont* font;
        int measured;
    } wrap;
    wrap.available = ((ListBox*)window)->GetUsableWidth() - 2 * captionWindowBorder;
    wrap.measured = 0;
    wrap.length = 0;
    wrap.font = windowManager->Screen()->GetMovieFont();
    wrap.lastSpace = 0;
    wrap.length = 0;
    wrap.measured = 0;
    while (*text) {
        while ((wrap.measured & ~0) <= wrap.available && *text) {
            if (*text == ' ')
                wrap.lastSpace = wrap.length;
            if (*text == '\t') {
                wrap.lastSpace = wrap.length + 4;
                wrap.line[wrap.length++] = ' ';
                wrap.line[wrap.length++] = ' ';
                wrap.line[wrap.length++] = ' ';
                wrap.line[wrap.length++] = ' ';
                wrap.line[wrap.length] = ' ';
                wrap.line[wrap.length + 1] = 0;
                wrap.measured += wrap.font->TextWidth(wrap.line);
            } else if (*text == '\n') {
                ++text;
                if (*text == '\r')
                    ++text;
                break;
            } else if (*text == '\r') {
                ++text;
                if (*text == '\n')
                    ++text;
                break;
            } else {
                wrap.line[wrap.length] = *text;
                wrap.line[wrap.length + 1] = 0;
                wrap.measured = wrap.font->TextWidth(wrap.line);
            }

            if ((wrap.measured & ~0) > wrap.available) {
                if (((int)wrap.length & ~0) == wrap.lastSpace) {
                    while (*text == ' ') {
                        ++text;
                        if (wrap.length < 255) {
                            ++wrap.length;
                            wrap.line[wrap.length] = ' ';
                        }
                    }
                    break;
                } else if (wrap.lastSpace) {
                    while (((int)wrap.length & ~0) > wrap.lastSpace) {
                        --text;
                        --wrap.length;
                    }
                    ++text;
                    ++wrap.length;
                    break;
                } else {
                    --wrap.length;
                    --text;
                    break;
                }
            }
            ++wrap.length;
            ++text;
        }
        wrap.line[wrap.length] = 0;
        ((ListBox*)window)->AddItem(wrap.line, color);
        wrap.length = 0;
        wrap.measured = 0;
        wrap.lastSpace = 0;
    }
}
extern DDVideo* primaryDisplay;
extern "C" void __cdecl RebaseCanvasPointers(void* replacement, void* previous);

inline void* PrimaryPixels(DDVideo* display) { return display->primaryPixels; }
inline void* SurfacePixels(Canvas* canvas) { return canvas->surfacePixels; }

void SmackPlayerWindow::Paint()
{
}

int MovieDisplayState::PrepareForRestart()
{
    struct {
        MediaRect background;
        Canvas* canvas;
    } paint;
    paint.canvas = windowManager->BeginPaint(0);
    Canvas::SetColor(paint.canvas, movieBackgroundColor);
    Canvas::Fill(paint.canvas, 1);
    SetMovieBackground(paint.background);
    paint.canvas->DrawRectangle(paint.background.left, paint.background.top,
        paint.background.right, paint.background.bottom);
    windowManager->EndPaint();
    primaryDisplay->FlipToGdi(1);
    RebaseCanvasPointers(PrimaryPixels(primaryDisplay), SurfacePixels(windowManager->Screen()));
    return 1;
}

int MovieSequenceView::Begin(int time)
{

    struct CaptionSelection {
        MovieTextRecord* record;
        int lineIndex;
        MovieTextRecord* previous;
        int selected;
        int previousIndex;
        int layout;
        MediaRect bounds;
        Canvas* screen;
        int changed;
    } selection;
    selection.changed = 0;
    if (IsActive()) {
        CaptionWindowState overlay(captionWindow);
        ClearResumeRectangle(selection.bounds);
        if (windowManager->Screen()->Width() == 640) {
            CaptionBounds<640, 420, 480>::Set(selection.bounds);
            selection.layout = 0;
        } else {
            CaptionBounds<720, 500, 600>::Set(selection.bounds);
            selection.layout = 1;
        }

        if (lastTime > time) {
            return 0;
        } else if (recordIndex == -1) {
            selection.selected = 0;
            selection.record = (MovieTextRecord*)textBuffer;
        } else {
            selection.selected = recordIndex;
            selection.record = currentRecord;
        }

        selection.screen = windowManager->StartPaint(0);
        selection.previous = selection.record;
        selection.previousIndex = selection.selected;
        for (; selection.selected < textCount; ++selection.selected) {
            if (this[0].captionTrack == selection.record->track) {
                if (selection.record->firstTime > time) {
                    selection.record = selection.previous;
                    selection.selected = selection.previousIndex;
                    break;
                }
                selection.previous = selection.record;
                selection.previousIndex = selection.selected;
            }
            selection.record = (MovieTextRecord*)((char*)selection.record + selection.record->size);
        }
        if (selection.selected >= textCount) {
            selection.record = selection.previous;
            selection.selected = selection.previousIndex;
        }

        if (currentRecord != selection.record) {
            selection.changed = 1;
            int first;
            if (!incremental) {
                if (captionWindow) {
                    overlay.Erase();
                } else {
                    Canvas::Fill(selection.screen, 1);
                    Canvas::SetColor(selection.screen, movieBackgroundColor);
                    selection.screen->DrawRectangle(selection.bounds.left, selection.bounds.top, selection.bounds.right, selection.bounds.bottom);
                }
                first = selection.selected;
            } else if (selection.selected == -1 || recordIndex > selection.selected) {
                if (captionWindow) {
                    overlay.Erase();
                } else {
                    Canvas::Fill(selection.screen, 1);
                    Canvas::SetColor(selection.screen, movieBackgroundColor);
                    selection.screen->DrawRectangle(selection.bounds.left, selection.bounds.top, selection.bounds.right, selection.bounds.bottom);
                }
                first = 0;
            } else {
                first = recordIndex + 1;
            }

            for (; selection.selected >= first; ++first) {
                if (this[0].captionTrack == selection.record->track) {
                    if (captionWindow) {
                        overlay.AddLine(selection.record->text, selection.record->color);
                    } else {
                        struct {
                            char lines[4][128];
                            char* line;
                            AAFont* savedFont;
                        } text;
                        text.savedFont = Canvas::GetMovieFont(selection.screen);
                        {
                            struct {
                                int lineCount;
                                AAFont* font;
                                int renderedWidth;
                            } caption;
                            caption.font = movieFont;
                            text.line = selection.record->text;
                            caption.lineCount = 0;
                            Canvas::SetMovieFont(selection.screen, caption.font);
                            Canvas::SetColor(selection.screen, captionPalette->GetColor(selection.record->color).value);
                            while (*text.line && caption.lineCount != 4) {
                                text.line = WrapMovieCaption(text.line, 580, 3, text.lines[caption.lineCount],
                                                        &caption.renderedWidth, caption.font, 1);
                                ++caption.lineCount;
                            }
                            for (selection.lineIndex = 0; (caption.lineCount & ~0) > selection.lineIndex; ++selection.lineIndex) {
                                Canvas::MovePen(selection.screen, captionX[0][selection.layout],
                                                captionY[selection.layout][(caption.lineCount - 1) * 4 + selection.lineIndex]);
                                selection.screen->DrawText(text.lines[selection.lineIndex], 0);
                            }
                            if (captionDebugLevel >= 3) {
                                Canvas::SetColor(selection.screen, captionDebugColor);
                                Canvas::MovePen(selection.screen, 10, 465);
                                selection.screen->DrawText(sequencePath, 0);
                            }
                            Canvas::SetMovieFont(selection.screen, text.savedFont);
                        }
                    }
                }
                selection.previous = selection.record;
                selection.record = (MovieTextRecord*)((char*)selection.record + selection.record->size);
            }
            if (captionWindow)
                captionWindow->Paint();
            recordIndex = selection.selected;
            currentRecord = selection.previous;
        }
        lastTime = time;
        windowManager->StopPaint();
    }
    return selection.changed;
}

int MovieDisplayState::CloseDvd(int redraw)
{
    if (deviceType == 1) {
        return CloseDvdMovie(redraw);
    }
    return 0;
}
