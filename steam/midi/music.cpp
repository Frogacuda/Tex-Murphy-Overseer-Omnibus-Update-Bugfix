// Private x86 adapter for Overseer's own music calls. No legacy library is loaded.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#include <process.h>
#include <mutex>
#include <chrono>
#include <cstdio>
#include "score.h"
#include "devices.h"
#include "recorded.h"
static_assert(sizeof(void *) == 4);
using namespace score;
using Clock = std::chrono::steady_clock;
using Trigger = int(__cdecl *)(unsigned, unsigned, unsigned);
namespace
{
std::mutex gate;
HMIDIOUT port = nullptr;
HANDLE worker = nullptr, wake = nullptr;
bool quit = false, playing = false, paused = false, inactive = false;
unsigned level = 100, vol[16], failures = 0;
size_t cursor = 0;
Clock::time_point epoch, freeze;
Trigger trigger = nullptr;
Song song;
recorded::Stream stream;
bool preferRecording = false;
void log(const char *what, unsigned value)
{
    char path[MAX_PATH];
    DWORD n = GetEnvironmentVariableA("OVERSEER_MIDI_LOG", path, sizeof(path));
    if (!n || n >= sizeof(path))
        return;
    FILE *f = nullptr;
    if (!fopen_s(&f, path, "a"))
    {
        fprintf(f, "%llu %s %u\n", GetTickCount64(), what, value);
        fclose(f);
    }
}
void send(unsigned msg)
{
    if (port && midiOutShortMsg(port, msg) != MMSYSERR_NOERROR)
        ++failures;
}
void volume(unsigned ch)
{
    send(0x7b0 | ch | (((vol[ch] * level + 63) / 127) << 16));
}
void silence()
{
    if (port)
        for (unsigned ch = 0; ch < 16; ++ch)
        {
            send(0x40b0 | ch);
            send(0x78b0 | ch);
        }
}
void reset()
{
    if (port)
        midiOutReset(port);
    for (unsigned ch = 0; ch < 16; ++ch)
    {
        vol[ch] = 100;
        send(0x79b0 | ch);
        send(0xc0 | ch);
        volume(ch);
    }
}
void event(unsigned msg)
{
    if (msg & 0x1000000)
    {
        if (trigger)
            trigger(1, 1, msg & 127);
        return;
    }
    unsigned ch = msg & 15;
    if ((msg & 0xfff0) == 0x7b0)
    {
        vol[ch] = msg >> 16;
        volume(ch);
    }
    else
    {
        send(msg);
        if ((msg & 0xfff0) == 0x79b0)
            volume(ch);
    }
}
void stop()
{
    stream.close();
    playing = paused = false;
    cursor = 0;
    silence();
    if (wake)
        SetEvent(wake);
}
bool open(bool fallback = false)
{
    if (port)
        return true;
    auto list = outputs::enumerate(!fallback);
    int selected = outputs::choose(list, outputs::preference().c_str());
    if (selected < 0)
        return true; // Keep song timing and triggers running silently.
    UINT device = list[selected].port;
    if (device == outputs::recordedPort)
    {
        preferRecording = true;
        return true;
    }
    MMRESULT rc = midiOutOpen(&port, device, 0, 0, CALLBACK_NULL);
    if (rc && device != MIDI_MAPPER)
    {
        device = MIDI_MAPPER;
        rc = midiOutOpen(&port, device, 0, 0, CALLBACK_NULL);
    }
    log("midiOutOpen", rc);
    if (rc)
    {
        port = nullptr;
        return true;
    }
    log("device", device);
    return true;
}
void closePort()
{
    stop();
    preferRecording = false;
    if (port)
    {
        midiOutReset(port);
        midiOutClose(port);
        port = nullptr;
    }
}
// A failed stream resumes on a real MIDI device at the current score
// position. Do not replay triggers that the game already processed.
void restoreControllers()
{
    for (size_t i = 0; i < cursor; ++i)
    {
        unsigned m = song.events[i].msg;
        if (m < 0x1000000 && (m & 0xf0) >= 0xb0) event(m);
    }
}
using Tick = std::chrono::duration<int64_t, std::ratio<1, ticksPerSecond>>;
auto offset(unsigned ticks)
{
    return std::chrono::duration_cast<Clock::duration>(Tick(ticks));
}
void fallbackAt(unsigned frame)
{
    log("recording fallback", frame);
    stream.close();
    open(true);
    reset();
    restoreControllers();
    epoch = ((paused || inactive) ? freeze : Clock::now()) - offset(frame / recorded::perTick);
}
unsigned __stdcall run(void *)
{
    for (;;)
    {
        DWORD delay = INFINITE;
        {
            std::lock_guard<std::mutex> lock(gate);
            if (quit)
                return 0;
            if (playing && !paused && !inactive)
            {
                if (stream && !stream.pump(level))
                    fallbackAt(stream.position());
                while (cursor < song.events.size())
                {
                    auto e = song.events[cursor];
                    if (stream)
                    {
                        if (e.tick * recorded::perTick > stream.position())
                        {
                            delay = stream.pending() ? 5 : 30; // waveOut signals completed blocks.
                            break;
                        }
                        ++cursor;
                        if (e.msg & 0x1000000) event(e.msg);
                        continue;
                    }
                    auto left = epoch + offset(e.tick) - Clock::now();
                    if (left > Clock::duration::zero())
                    {
                        delay = DWORD(std::chrono::ceil<std::chrono::milliseconds>(left).count());
                        break;
                    }
                    ++cursor;
                    event(e.msg);
                }
                if (cursor == song.events.size())
                    stop();
            }
        }
        WaitForSingleObject(wake, delay);
    }
}
// The game's song descriptor supplies a pointer without a size. Restrict
// reads to the known unpacked lengths identified by the last track offset.
unsigned extent(const Byte *data)
{
    if (!data || memcmp(data, "HMI-MIDISONG061595", 18))
        return 0;
    Reader r{data, 228, 370};
    unsigned n = r.word();
    r.pos = 232;
    if (n < 15 || n > 19 || r.dword() != 370)
        return 0;
    r.pos = 370 + (n - 1) * 4;
    r.end = 370 + n * 4;
    unsigned last = r.dword();
    struct Record
    {
        unsigned tracks, last, length;
    };
    constexpr Record catalog[] = {{18, 26462, 28621}, {17, 8625, 9568},   {15, 14800, 15790}, {17, 15729, 17321},
                                  {16, 27967, 29496}, {17, 24688, 26835}, {19, 21092, 22281}, {19, 20569, 21758}};
    for (auto row : catalog)
        if (row.last == last && row.tracks == n)
            return row.length;
    return 0;
}
} // namespace
#define API extern "C" unsigned __stdcall
#define LOCK std::lock_guard<std::mutex> lock(gate)
API TIMERInitSystem(unsigned)
{
    return 0;
}
API TIMERUnInitSystem()
{
    return 0;
}
extern "C" const char *__stdcall GetErrorString(unsigned)
{
    return "Unable to initialize the Overseer music score.";
}
API MIDIInitSystem(unsigned, unsigned)
{
    return 0;
}
API MIDIDetectInit(unsigned, unsigned)
{
    return 0;
}
API MIDIDetectFindFirst(Byte *d)
{
    if (!d)
        return 1;
    memset(d, 0, 110);
    d[0] = 1;
    // The game has a fixed-size discovery table. The options dialog lists all
    // ports independently and stores the selected name before driver restart.
    auto list = outputs::enumerate();
    int selected = outputs::choose(list, outputs::preference().c_str());
    strcpy_s(reinterpret_cast<char *>(d + 16), 80,
             selected < 0 ? "No MIDI device available" : list[selected].name.c_str());
    return 0;
}
API MIDIDetectFindNext(void *)
{
    return 1;
}
API MIDIDetectUnInit()
{
    return 0;
}
API MIDIInitDriver(void *, unsigned short *handle)
{
    LOCK;
    if (!handle || worker || !open())
        return 1;
    quit = false;
    wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (wake)
        worker = (HANDLE)_beginthreadex(nullptr, 0, run, nullptr, 0, nullptr);
    if (!worker)
    {
        closePort();
        if (wake)
            CloseHandle(wake);
        wake = nullptr;
        return 1;
    }
    *handle = 1;
    return 0;
}
API MIDIUnInitDriver(unsigned)
{
    {
        LOCK;
        if (!worker)
            return 0;
        quit = true;
        SetEvent(wake);
    }
    WaitForSingleObject(worker, INFINITE);
    LOCK;
    CloseHandle(worker);
    worker = nullptr;
    closePort();
    stream.release();
    CloseHandle(wake);
    wake = nullptr;
    song = Song{};
    trigger = nullptr;
    log("output errors", failures);
    return 0;
}
API MIDIUnInitSystem()
{
    return MIDIUnInitDriver(1);
}
API MIDIResetDriver(unsigned)
{
    LOCK;
    stop();
    return 0;
}
API MIDISetActiveWindow(unsigned, unsigned)
{
    return 0;
}
API MIDISetMasterVolume(unsigned short v)
{
    LOCK;
    level = std::min(127u, unsigned(v));
    for (unsigned i = 0; i < 16; i++)
        volume(i);
    return 0;
}
API MIDIInitSong(const Byte **desc, unsigned short *handle)
{
    LOCK;
    stop();
    trigger = nullptr;
    try
    {
        unsigned n = desc ? extent(*desc) : 0;
        log("song bytes", n);
        if (!n || !handle)
            throw "unknown";
        song.parse(*desc, n);
        if (preferRecording && !song.events.empty()) stream.prepare(song.events.back().tick);
        *handle = 1;
        return 0;
    }
    catch (...)
    {
        song = Song{};
        return 1;
    }
}
API MIDIUnInitSong(unsigned)
{
    LOCK;
    stop();
    trigger = nullptr;
    song = Song{};
    return 0;
}
API MIDIRegisterTriggerFunction(unsigned, Trigger f)
{
    LOCK;
    trigger = f;
    return 0;
}
API MIDIStartSong(unsigned)
{
    LOCK;
    if (!worker || song.events.empty())
        return 1;
    if (preferRecording)
    {
        closePort();
        preferRecording = true;
        unsigned ticks = song.events.back().tick;
        if (stream.start(ticks, wake))
            log("recorded ticks", ticks);
        else
        {
            log("recording fallback", ticks);
            open(true);
        }
    }
    reset();
    cursor = 0;
    playing = true;
    paused = false;
    epoch = Clock::now();
    if (inactive)
        freeze = epoch;
    SetEvent(wake);
    log("start", song.notes);
    return 0;
}
API MIDIStopSong(unsigned)
{
    LOCK;
    stop();
    return 0;
}
API MIDIStopAllSongs()
{
    return MIDIStopSong(1);
}
API MIDISongDone(unsigned)
{
    LOCK;
    return !playing;
}
API MIDIResetSong(unsigned, void *)
{
    return MIDIStopSong(1);
}
// A script pause and a background window may overlap. Keep the device
// and score loaded and move the epoch once for the entire suspended span.
void setPause(bool script, bool background)
{
    bool wasFrozen = paused || inactive;
    paused = script;
    inactive = background;
    if (!playing || wasFrozen == (paused || inactive))
        return;
    stream.pause(paused || inactive);
    if (wasFrozen)
    {
        epoch += Clock::now() - freeze;
        log("resume", unsigned(cursor));
    }
    else
    {
        freeze = Clock::now();
        silence();
        log("pause", unsigned(cursor));
    }
    SetEvent(wake);
}
extern "C" void __cdecl MIDIWindowActive(int active)
{
    LOCK;
    setPause(paused, !active);
}
API MIDIPauseSong(unsigned, unsigned)
{
    LOCK;
    if (playing)
        setPause(true, inactive);
    return 0;
}
API MIDIResumeSong(unsigned)
{
    LOCK;
    setPause(false, inactive);
    return 0;
}
API MIDIBranchToSongID(unsigned, Byte id)
{
    LOCK;
    if (!playing || id >= 128 || song.markers[id] < 0)
        return 1;
    unsigned tick = song.markers[id];
    silence();
    // Advance past earlier events without replaying their callbacks.
    cursor = 0;
    while (cursor < song.events.size() && song.events[cursor].tick < tick)
        ++cursor;
    if (stream)
    {
        if (!stream.branch(tick)) fallbackAt(tick * recorded::perTick);
    }
    else restoreControllers();
    epoch = ((paused || inactive) ? freeze : Clock::now()) - offset(tick);
    SetEvent(wake);
    log("branch", id);
    return 0;
}
API MIDIReleaseDrivers()
{
    LOCK;
    closePort();
    return 0;
}
API MIDIAcquireDrivers()
{
    LOCK;
    return open() ? 0 : 1;
}
