#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "mixer.h"
#include "layout.h"
#include <windows.h>
#include <mmsystem.h>
#include <mmreg.h>
#include <mutex>

namespace overseer
{
inline void notify(void *handle)
{
    SetEvent(handle);
}
void trace(const char *fmt, ...);
struct Output
{
    std::mutex lock;
    Mixer mixer;
    bool allocated[profiles * voiceCount]{};
    bool start();
    ~Output();

  private:
    static constexpr unsigned maxFrames = 480;
    unsigned frames = maxFrames;
    struct Page
    {
        WAVEHDR header{};
        float pcm[maxFrames * 6]{};
        int16_t fallback[maxFrames * 6]{};
    };
    struct Stream
    {
        Page pages[6]{};
        bool floating = false;
        unsigned channels = 2;
        HWAVEOUT wave = nullptr;
        bool open(HANDLE event, unsigned rate, unsigned mask);
        void close(bool drain);
    };
    Stream streams[2];
    unsigned active = 0, mask = 0;
    bool requested = false;
    HANDLE stop = nullptr, available = nullptr, thread = nullptr;
    static DWORD WINAPI pump(void *);
};
} // namespace overseer
