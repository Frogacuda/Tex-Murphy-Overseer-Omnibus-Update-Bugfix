#include "output.h"
#include <algorithm>
#include "wave_layout.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>

namespace overseer
{
void trace(const char *fmt, ...)
{
    wchar_t file[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"OVERSEER_AUDIO_LOG", file, MAX_PATH);
    if (!n || n >= MAX_PATH)
        return;
    FILE *f = nullptr;
    if (_wfopen_s(&f, file, L"a") || !f)
        return;
    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);
    fputc('\n', f);
    fclose(f);
}
bool Output::Stream::open(HANDLE event, unsigned rate, unsigned mask)
{
    channels = mask ? 6 : 2;
    for (bool useFloat : {false, true})
    {
        floating = useFloat;
        auto format = waveFormat(rate, mask, floating);
        auto &fmt = format.Format;
        HWAVEOUT handle = nullptr;
        if (waveOutOpen(&handle, WAVE_MAPPER, &fmt, DWORD_PTR(event), 0, CALLBACK_EVENT)) continue;
        wave = handle;
        for (auto &p : pages)
        {
            p.header = {};
            p.header.lpData = floating ? reinterpret_cast<char *>(p.pcm) : reinterpret_cast<char *>(p.fallback);
            p.header.dwBufferLength = (rate / 100) * fmt.nBlockAlign;
            if (waveOutPrepareHeader(wave, &p.header, sizeof(WAVEHDR)))
            {
                close(false);
                break;
            }
        }
        if (wave)
        {
            trace("device %u channels mask=%x %u Hz %u bit", channels, mask, rate, fmt.wBitsPerSample);
            return true;
        }
    }
    return false;
}
void Output::Stream::close(bool drain)
{
    if (!wave) return;
    if (drain)
    {
        auto start = GetTickCount64();
        while (GetTickCount64() - start < 150 && std::any_of(std::begin(pages), std::end(pages),
               [](const Page &p) { return (p.header.dwFlags & WHDR_INQUEUE) != 0; }))
            Sleep(1);
    }
    waveOutReset(wave);
    for (auto &p : pages)
        if (p.header.dwFlags & WHDR_PREPARED)
            waveOutUnprepareHeader(wave, &p.header, sizeof(WAVEHDR));
    waveOutClose(wave);
    wave = nullptr;
}
bool Output::start()
{
    if (thread)
        return true;
    if (!stop) stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!available) available = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    if (!stop || !available)
        return false;
    wchar_t value[32]{};
    auto option = [&](const wchar_t *key, int fallback, int hi) {
        auto n = GetEnvironmentVariableW(key, value, 32);
        if (!n || n >= 32)
            return fallback;
        wchar_t *end = nullptr;
        auto v = wcstol(value, &end, 10);
        return *end || v < 0 || v > hi ? fallback : int(v);
    };
    int decay = option(L"OVERSEER_ROOM_MS", 500, 3000);
    int wet = option(L"OVERSEER_ROOM_PERCENT", 20, 100);
    unsigned native = endpointRate(mask);
    unsigned preferred = option(L"OVERSEER_AUDIO_RATE", 0, 48000);
    if (preferred != 44100 && preferred != 48000)
        preferred = native == 44100 ? 44100 : 48000;
    trace("endpoint=%u room %d ms %d percent", native, decay, wet);
    requested = requestSurround.load();
    unsigned rate = 0;
    for (unsigned layout : {requested ? mask : 0u, 0u})
    {
        for (unsigned hz : {preferred, preferred == 44100 ? 48000u : 44100u})
            if (streams[active].open(available, hz, layout))
            {
                rate = hz;
                break;
            }
        if (rate || !layout) break;
    }
    if (!rate) return false;
    if (requested && streams[active].channels == 2) trace("5.1 unavailable, using stereo");
    frames = rate / 100;
    mixer.configureRate(rate);
    mixer.setRoom(decay * .001f, wet * .01f);
    thread = CreateThread(nullptr, 0, pump, this, 0, nullptr);
    if (thread) SetEvent(available);
    else streams[active].close(false);
    return thread != nullptr;
}
DWORD WINAPI Output::pump(void *ptr)
{
    auto &out = *static_cast<Output *>(ptr);
    HANDLE events[] = {out.stop, out.available};
    unsigned index = 0;
    bool reported = false;
    while (WaitForMultipleObjects(2, events, FALSE, INFINITE) == WAIT_OBJECT_0 + 1)
    {
        const bool want = requestSurround.load();
        if (want != out.requested)
        {
            out.requested = want;
            unsigned next = 1 - out.active;
            if (want && !out.mask)
                trace("5.1 unavailable, using stereo");
            else if (want != (out.streams[out.active].channels == 6))
            {
                // Prepare the new device first. Keep queued voices and the resampling clock.
                if (out.streams[next].open(out.available, out.mixer.rate(), want ? out.mask : 0))
                {
                    out.streams[out.active].close(true);
                    out.active = next;
                    index = 0;
                    reported = false;
                }
                else trace("layout change failed, retaining current device");
            }
        }
        auto &stream = out.streams[out.active];
        for (size_t pageIndex = 0; pageIndex < std::size(stream.pages); ++pageIndex)
        {
            auto &page = stream.pages[index];
            if (page.header.dwFlags & WHDR_INQUEUE)
                break;
            {
                std::lock_guard<std::mutex> guard(out.lock);
                out.mixer.render(page.pcm, out.frames, notify, stream.channels == 6);
            }
            if (!stream.floating)
                for (unsigned i = 0; i < stream.channels * out.frames; ++i)
                    page.fallback[i] = int16_t(page.pcm[i] * 32767.f + std::copysign(.5f, page.pcm[i]));
            auto rc = waveOutWrite(stream.wave, &page.header, sizeof(WAVEHDR));
            if (rc)
            {
                trace("waveOutWrite error %u", rc);
                return rc;
            }
            if (!reported &&
                std::any_of(std::begin(page.pcm), page.pcm + stream.channels * out.frames, [](float x) { return x != 0; }))
            {
                trace("first non-silent block submitted (%u channels)", stream.channels);
                reported = true;
            }
            index = (index + 1) % std::size(stream.pages);
        }
    }
    return 0;
}
Output::~Output()
{
    if (thread)
    {
        SetEvent(stop);
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    streams[active].close(false);
    if (stop)
        CloseHandle(stop);
    if (available)
        CloseHandle(available);
    trace("device closed");
}
} // namespace overseer
