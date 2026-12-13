extern "C" unsigned long __stdcall AVIFileRelease(void* file);

extern "C" int abs(int);
#include "retail-movie-events.h"
struct AviBounds {
    int left, top, right, bottom;
    int Left() { return left; }
    int Top() { return top; }
    int Width() { return abs(right - left) + 1; }
    int Height() { return abs(bottom - top) + 1; }
    int Right() { return right; }
    int Bottom() { return bottom; }
    void Right(int v) { right = v; }
    void Bottom(int v) { bottom = v; }
    void Left(int v) { left = v; }
    void Top(int v) { top = v; }
    void moveTo(int x, int y) {
        int w = Width();
        int h = Height();
        Left(x); Top(y); Right(x + w - 1); Bottom(y + h - 1);
    }
    AviBounds(AviFrameRect r) { left = r.left; right = r.right; top = r.top; bottom = r.bottom; }
    AviBounds() { left = top = right = bottom = 0; }
};

struct AviFlags {
    int unknown00;
    unsigned char flags;
    void clearLowBit() { flags &= 0xfe; }
};

struct AviWaveHeader {
    void* data;
    long length;
    unsigned recorded, user, flags, loops;
    AviWaveHeader* next;
    unsigned reserved;
};

struct RetailAviPlayback {
    int unknown00;
    unsigned signature;
    int unknown08;
    void* file;
    void* streams[20];
    void* videoStream;
    void* audioStream;
    int unknown68;
    void* frameDecoder;
    void* drawDib;
    int streamCount;
    int state78;
    int state7c;
    int frameNumber;
    int unknown84;
    AviBounds bounds;
    AviFrameRect sourceRect;
    AviWaveHeader* waveHeaders[16];
    unsigned preparedCount;
    unsigned nextHeader;
    long firstSample;
    int sampleSize;
    long sampleLength;
    int startTime;
    long nextSample;
    unsigned queuedAudioBuffers;

    void* waveOut;

    RetailAviPlayback(int owner);
    int initialize(const char* path, int option);
    void drawFrame(void* dc);
    int openStreams();
    int openFile(const char* path);
    int fillAudioQueue();
    int openAudioOutput();
    int startAudio();
    int stopAudio();
    void clearState78();
    int closeStreams();
    ~RetailAviPlayback();
    int releaseFile();
};

void RetailAviPlayback::clearState78()
{
    state78 = 0;
}

extern "C" void __stdcall AviWaveCallback(void*, unsigned message, void* instance,
                                          unsigned long, unsigned long)
{
    RetailAviPlayback* playback = (RetailAviPlayback*)instance;
    if (message == 0x3bd) // WOM_DONE
        --playback->queuedAudioBuffers;
}

int RetailAviPlayback::releaseFile()
{
    closeStreams();
    AVIFileRelease(file);
    return 1;
}

extern "C" long __stdcall AVIFileOpenA(void** file, const char* path, unsigned mode, void* handler);
extern "C" long __stdcall AVIStreamEndStreaming(void* stream);
extern "C" __declspec(dllimport) unsigned __stdcall waveOutReset(void* output);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* text);

int RetailAviPlayback::openFile(const char* path)
{
    long status = AVIFileOpenA(&file, path, 0, 0);
    if (status != 0) {
        OutputDebugStringA("AVI::Could not open specified AVI\n");
        return 0;
    }
    return 1;
}

int RetailAviPlayback::stopAudio()
{
    unsigned status;
    if (waveOut)
        status = waveOutReset(waveOut);
    AVIStreamEndStreaming(audioStream);
    return 1;
}

extern "C" {
    __declspec(dllimport) unsigned __stdcall waveOutUnprepareHeader(void*, void*, unsigned);
    __declspec(dllimport) unsigned __stdcall waveOutClose(void*);
    __declspec(dllimport) void* __stdcall GlobalHandle(const void*);
    __declspec(dllimport) int __stdcall GlobalUnlock(void*);
    __declspec(dllimport) void* __stdcall GlobalFree(void*);
    long __stdcall AVIStreamGetFrameClose(void*);
    unsigned long __stdcall AVIStreamRelease(void*);
    int __stdcall DrawDibClose(void*);
    void __stdcall AVIFileExit();
    extern int aviShutdownFlag;
}

int RetailAviPlayback::closeStreams()
{
    if (state78)
        stopAudio();
    while (preparedCount > 0) {
        --preparedCount;
        waveOutUnprepareHeader(waveOut, waveHeaders[preparedCount], 32);
        GlobalUnlock(GlobalHandle(waveHeaders[preparedCount]));
        GlobalFree(GlobalHandle(waveHeaders[preparedCount]));
        waveHeaders[preparedCount] = 0;
    }
    unsigned result = waveOutClose(waveOut);
    waveOut = 0;
    if (frameDecoder)
        AVIStreamGetFrameClose(frameDecoder);
    for (int i = 0; i < streamCount; ++i) {
        AVIStreamRelease(streams[i]);
        streams[i] = 0;
    }
    streamCount = 0;
    return 1;
}

RetailAviPlayback::~RetailAviPlayback()
{
    if (state78)
        aviShutdownFlag = 1;
    if (signature == 0x1976babe) {
        releaseFile();
        if (drawDib)
            DrawDibClose(drawDib);
    }
    AVIFileExit();
}


extern "C" void __stdcall AVIFileInit();
extern "C" AviFlags* aviFlags;

RetailAviPlayback::RetailAviPlayback(int owner)
{
    signature = 0;
    unknown00 = owner;
    for (int i = 0; i < 20; ++i)
        streams[i] = 0;
    frameDecoder = 0;
    file = 0;
    videoStream = 0;
    audioStream = 0;
    drawDib = 0;
    streamCount = 0;
    state78 = 0;
    state7c = 0;
    waveOut = 0;
    preparedCount = 0;
    AVIFileInit();
    aviFlags->clearLowBit();
    aviShutdownFlag = 0;
    return;
}

int RetailAviPlayback::initialize(const char* path, int option)
{
    signature = 0x1976babe;
    unknown08 = option;
    if (openFile(path)) {
        if (!openStreams()) {
            signature = 0;
            releaseFile();
        }
    } else {
        signature = 0;
    }
    if (signature == 0x1976babe)
        return 1;
    return 0;
}

struct AviWindowState {
    char unknown00[0x98];
    int pending;
};
extern "C" AviWindowState* aviWindowState;
extern "C" void dispatchAviEvent(int);
inline void dispatchPendingAviEvent() { dispatchAviEvent(-1); return; }

struct AviEventCheck {
    int ready();
};
int AviEventCheck::ready()
{
    dispatchPendingAviEvent();
    if (aviWindowState->pending)
        return 0;
    return 1;
}

extern "C" void* __stdcall AVIStreamGetFrame(void*, int);
extern "C" int __stdcall DrawDibDraw(void*, void*, int, int, int, int,
                                      void*, void*, int, int, int, int, unsigned);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(int, void*);
void RetailAviPlayback::drawFrame(void* dc)
{
    void* frame;
    int release = 0;
    if (!dc)
        return;
    frame = AVIStreamGetFrame(frameDecoder, frameNumber);
    DrawDibDraw(drawDib, dc, bounds.Left(), bounds.Top(), bounds.Width(), bounds.Height(),
                frame, 0, 0, 0, -1, -1, 0);
    if (release)
        ReleaseDC(unknown00, dc);
    return;
}

extern "C" long __stdcall AVIStreamRead(void*, long, long, void*, long, long*, long*);
extern "C" __declspec(dllimport) unsigned __stdcall waveOutWrite(void*, void*, unsigned);

int RetailAviPlayback::fillAudioQueue()
{
    long samplesRemaining;
    long samples;
    unsigned status;
    while (queuedAudioBuffers < preparedCount) {
        samplesRemaining = sampleLength - nextSample;
        if (samplesRemaining > 0x4000)
            samplesRemaining = 0x4000;
        if (AVIStreamRead(audioStream, nextSample, -1, waveHeaders[nextHeader]->data,
                          0x4000, &waveHeaders[nextHeader]->length, &samples))
            break;
        status = waveOutWrite(waveOut, waveHeaders[nextHeader], 32);
        nextSample += samples;
        ++queuedAudioBuffers;
        ++nextHeader;
        if (nextHeader >= preparedCount)
            nextHeader = 0;
    }
    return 1;
}

struct AviStreamInfo {
    unsigned type;
    unsigned fields[7];
    unsigned length;
    unsigned extra[3];
    unsigned sampleSize;
    AviFrameRect rect;
    char name[72];
};
extern "C" {
    long __stdcall AVIStreamInfoA(void*, AviStreamInfo*, long);
    long __stdcall AVIStreamReadFormat(void*, long, void*, long*);
    __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned, unsigned);
    __declspec(dllimport) void* __stdcall GlobalLock(void*);
    __declspec(dllimport) unsigned __stdcall waveOutOpen(void**, unsigned, void*, void*, void*, unsigned);
    __declspec(dllimport) unsigned __stdcall waveOutPrepareHeader(void*, void*, unsigned);
}
extern "C" {
    long __stdcall AVIStreamStart(void*);
    long __stdcall AVIStreamLength(void*);
    long __stdcall AVIStreamTimeToSample(void*, long);
    long __stdcall AVIStreamBeginStreaming(void*, long, long, long);
    __declspec(dllimport) unsigned __stdcall waveOutPause(void*);
    __declspec(dllimport) unsigned __stdcall waveOutRestart(void*);
    __declspec(dllimport) unsigned long __stdcall timeGetTime();
}

int RetailAviPlayback::startAudio()
{
    nextHeader = 0;
    queuedAudioBuffers = 0;
    sampleLength = AVIStreamLength(audioStream);
    firstSample = AVIStreamStart(audioStream);
    if (!waveOut && !openAudioOutput())
        return 0;
    waveOutPause(waveOut);
    nextSample = AVIStreamTimeToSample(audioStream, startTime);
    AVIStreamBeginStreaming(audioStream, nextSample, firstSample + sampleLength, 1000);
    fillAudioQueue();
    state7c = timeGetTime() - startTime;
    waveOutRestart(waveOut);
    return 1;
}

int RetailAviPlayback::openAudioOutput()
{
    AviStreamInfo asi;
    long size;
    void* format;
    unsigned status;
    if (!audioStream)
        return 0;
    AVIStreamInfoA(audioStream, &asi, sizeof asi);
    sampleSize = asi.sampleSize;
    if (sampleSize < 0)
        return 0;
    AVIStreamReadFormat(audioStream, 0, 0, &size);
    format = GlobalLock(GlobalAlloc(0x42, size));
    if (!format)
        return 0;
    AVIStreamReadFormat(audioStream, 0, format, &size);
    status = waveOutOpen(&waveOut, -1, format, (void*)AviWaveCallback, this, 0x30000);
    if (status)
        return 0;
    for (preparedCount = 0; preparedCount < 16; ++preparedCount) {
        waveHeaders[preparedCount] = (AviWaveHeader*)GlobalLock(GlobalAlloc(0x2002, 0x4020));
        if (!waveHeaders[preparedCount])
            break;
        waveHeaders[preparedCount]->flags = 1;
        waveHeaders[preparedCount]->data = waveHeaders[preparedCount] + 1;
        waveHeaders[preparedCount]->length = 0x4000;
        if (!waveOutPrepareHeader(waveOut, waveHeaders[preparedCount], sizeof(AviWaveHeader)))
            continue;
        GlobalUnlock(GlobalHandle(waveHeaders[preparedCount]));
        GlobalFree(GlobalHandle(waveHeaders[preparedCount]));
        break;
    }
    if (preparedCount < 2) {
        stopAudio();
        return 0;
    }
    queuedAudioBuffers = 0;
    nextHeader = 0;
    return 1;
}

extern "C" void* memset(void*, int, unsigned);
#pragma intrinsic(memset)
struct AviBitmapInfo {
    unsigned size;
    int width, height;
    unsigned short planes, bits;
    unsigned compression, imageSize;
    int xResolution, yResolution;
    unsigned used, important;
};
extern "C" {
    long __stdcall AVIFileGetStream(void*, void**, unsigned, long);
    void* __stdcall AVIStreamGetFrameOpen(void*, AviBitmapInfo*);
    void* __stdcall DrawDibOpen();
}
int RetailAviPlayback::openStreams()
{
    long result;
    int x, y;
    frameNumber = 0;
    startTime = 0;
    for (streamCount = 0; streamCount < 20; ++streamCount) {
        result = AVIFileGetStream(file, &streams[streamCount], 0, streamCount);
        if (result)
            break;
    }
    if (!streamCount)
        return 0;
    {
        struct { int stream; AviStreamInfo streamHeader; } selection;
        for (selection.stream = 0; selection.stream < streamCount; ++selection.stream) {
            AVIStreamInfoA(streams[selection.stream], &selection.streamHeader, sizeof selection.streamHeader);
            if (selection.streamHeader.type == 0x73646976 && !videoStream) {
                videoStream = streams[selection.stream];
                sourceRect = selection.streamHeader.rect;
                bounds = AviBounds(selection.streamHeader.rect);
                bounds.Right(bounds.Right() - 1);
                bounds.Bottom(bounds.Bottom() - 1);
                x = 320 - sourceRect.right / 2;
                y = 240 - sourceRect.bottom / 2;
                bounds.moveTo(x, y);
                AviBitmapInfo bitmap;
                memset(&bitmap, 0, sizeof bitmap);
                unknown84 = selection.streamHeader.length;
                bitmap.size = sizeof bitmap;
                bitmap.width = sourceRect.right - sourceRect.left;
                bitmap.height = sourceRect.bottom - sourceRect.top;
                bitmap.planes = 1;
                bitmap.bits = 16;
                bitmap.compression = 0;
                bitmap.imageSize = bitmap.width * bitmap.height * 2;
                frameDecoder = AVIStreamGetFrameOpen(videoStream, &bitmap);
                drawDib = DrawDibOpen();
            } else if (selection.streamHeader.type == 0x73647561 && !audioStream) {
                audioStream = streams[selection.stream];
            }
        }
    }
    return 1;
}

#include "retail-display.h"
class CursorPresentation {
public:
    void SuspendDrawing(int);
    void ResumeDrawing();
};
struct AviMovieWindow {
    char unknown00[0x20];
    DDVideo* video;
    char unknown24[0x74];
    int pending;
    char unknown9c[0x38];
    CursorPresentation* cursor;
    DDVideo* getVideo() { return video; }
};
struct AviMoviePlayback : RetailAviPlayback {
    int play(int hideCursor);
};

extern "C" AviMovieEvents* aviMovieEvents;
extern "C" AviMovieWindow* aviMovieWindow;
extern "C" {
    __declspec(dllimport) int __cdecl wsprintfA(char*, const char*, ...);
    __declspec(dllimport) int __stdcall TextOutA(void*, int, int, const char*, int);
    unsigned strlen(const char*);
}
#pragma intrinsic(strlen)
int AviMoviePlayback::play(int hideCursor)
{
    struct {
        long endFrame;
        int unknown;
        void* dc;
        long result;
        long currentFrame;
        DirectDrawSurface* surface;
        int skipped;
        unsigned elapsed;
    } playback;
    if (signature != 0x1976babe)
        return 0;
    playback.skipped = 0;
    if (audioStream && !startAudio())
        return 0;
    playback.endFrame = AVIStreamLength(videoStream) + AVIStreamStart(videoStream);
    aviMovieWindow->getVideo()->GetSurface(&playback.surface);
    if (hideCursor)
        aviMovieWindow->cursor->SuspendDrawing(1);
    playback.result = playback.surface->vtable->getDC(playback.surface, &playback.dc);
    if (playback.result)
        return 0;
    playback.unknown = 0;
    state78 = 1;
    AVIStreamBeginStreaming(videoStream, frameNumber, playback.endFrame, 1000);
    aviMovieEvents->setFrame(0);
    aviMovieEvents->update();
    while (frameNumber < playback.endFrame && ((AviEventCheck*)this)->ready() && state78) {
        if (aviShutdownFlag) {
            playback.surface->vtable->releaseDC(playback.surface, playback.dc);
            aviMovieWindow->cursor->ResumeDrawing();
            return 0;
        }
        playback.elapsed = timeGetTime() - state7c;
        playback.currentFrame = AVIStreamTimeToSample(videoStream, playback.elapsed);
        if (frameNumber != playback.currentFrame) {
            if (playback.currentFrame - frameNumber > 1)
                playback.skipped += playback.currentFrame - frameNumber - 1;
            frameNumber = playback.currentFrame;
            drawFrame(playback.dc);
            startTime = playback.elapsed;
        }
        fillAudioQueue();
        aviMovieEvents->setFrame(frameNumber);
        aviMovieEvents->update();
    }
    if (frameNumber >= playback.endFrame) {
        char message[256];
        wsprintfA(message, "Skipped %d frames", playback.skipped);
        TextOutA(playback.dc, 0, 0, message, strlen(message));
    }
    playback.surface->vtable->releaseDC(playback.surface, playback.dc);
    if (hideCursor)
        aviMovieWindow->cursor->ResumeDrawing();
    if (aviShutdownFlag)
        return 0;
    AVIStreamEndStreaming(videoStream);
    ReleaseDC(unknown00, playback.dc);
    state78 = 0;
    if (audioStream)
        stopAudio();
    return 1;
}
