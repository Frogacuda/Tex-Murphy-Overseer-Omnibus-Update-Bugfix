#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#include <chrono>
#include <cstdio>
#include <cmath>
#include "devices.h"
#include "score.h"

// Synchronous test sink. Keep the exact samples handed to Windows.
static std::vector<short> captured;
static MMRESULT sink(HWAVEOUT, WAVEHDR *h, UINT)
{
    if (h->dwBufferLength != 960 * 2 * sizeof(short)) return MMSYSERR_INVALPARAM;
    const auto samples = reinterpret_cast<const short *>(h->lpData);
    captured.insert(captured.end(), samples, samples + h->dwBufferLength / sizeof(short));
    h->dwFlags |= WHDR_DONE;
    return MMSYSERR_NOERROR;
}
#define waveOutWrite sink
#include "recorded.h"
#undef waveOutWrite
#define VERIFY(expr) do { if (!(expr)) { printf("Failure line %d: %s\n", __LINE__, #expr); return 1; } } while (0)

int main()
{
    using namespace recorded;
    HANDLE wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    Stream track;
    for (auto &cue : outputs::catalog)
    {
        auto file = outputs::folder() + cue.file;
        drflac *f = drflac_open_file_w(file.c_str(), nullptr);
        VERIFY(f);
        std::vector<short> reference(2 * size_t(f->totalPCMFrameCount));
        VERIFY(drflac_read_pcm_frames_s16(f, f->totalPCMFrameCount, reference.data()) == f->totalPCMFrameCount);
        drflac_close(f);
        captured.clear();
        auto start = GetTickCount64();
        VERIFY(track.start(cue.ticks, wake));
        do {
            VERIFY(track.pump(127));
            if (track.pending()) Sleep(1);
            VERIFY(GetTickCount64() - start < 10000);
        } while (track.pending());
        auto ms = GetTickCount64() - start;
        static_assert(frames == 960, "20 ms stereo blocks at 48 kHz");
        constexpr unsigned queuedFrames = 4 * frames;
        VERIFY(captured.size() == 2 * queuedFrames);
        HANDLE exclusive = CreateFileW(file.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        VERIFY(exclusive != INVALID_HANDLE_VALUE);
        // Branch in the middle of a phrase while the FLAC is locked.
        VERIFY(track.branch(480));
        for (int i = 0; i < 18; ++i) VERIFY(track.pump(127));
        auto from = 480 * perTick + unsigned(captured.size()/2) - queuedFrames;
        auto to = 1200 * perTick;
        captured.clear();
        VERIFY(track.branch(1200));
        for (int i = 0; i < 14; ++i) VERIFY(track.pump(127));
        constexpr unsigned fadeFrames = 12000; // 250 ms at 48 kHz
        VERIFY(captured.size() > 2 * fadeFrames);
        for (unsigned i = 0; i < captured.size()/2; ++i)
        {
            double x = std::min(1., double(i)/(fadeFrames - 1)), w = x*x*(3 - 2*x);
            for (unsigned ch : {0u, 1u})
            {
                double expected = reference[2*(from+i)+ch]*(1-w) + reference[2*(to+i)+ch]*w;
                VERIFY(std::abs(expected - captured[2*i+ch]) < 1.1);
                if (i >= fadeFrames)
                    VERIFY(captured[2*i+ch] == reference[2*(to+i)+ch]);
            }
        }
        // Interrupt an in-progress transition. Its next sample must be
        // exactly the same whether or not the second jump occurs.
        VERIFY(track.branch(800));
        VERIFY(track.pump(127));
        VERIFY(track.branch(900));
        VERIFY(track.pump(127));
        auto last = captured;
        VERIFY(track.start(cue.ticks, wake) && !track.pending());
        captured.clear();
        VERIFY(track.branch(1200));
        for (int i = 0; i < 14; ++i) VERIFY(track.pump(127));
        VERIFY(track.branch(800));
        VERIFY(track.pump(127) && track.pump(127));
        constexpr unsigned boundary = 15 * queuedFrames * 2;
        VERIFY(last.size() > boundary + 1 && captured.size() > boundary + 1);
        VERIFY(last[boundary] == captured[boundary]);
        VERIFY(last[boundary+1] == captured[boundary+1]);
        VERIFY(track.branch(cue.ticks));
        for (int i = 0; i < 14; ++i) VERIFY(track.pump(127));
        CloseHandle(exclusive);
        printf("%ls %zu bytes %llu ms, 4 x 20 ms queue, overlap, rapid branch, cached restart and tail passed\n",
               cue.file, reference.size()*2, ms);
    }
    track.release();
    CloseHandle(wake);
}
