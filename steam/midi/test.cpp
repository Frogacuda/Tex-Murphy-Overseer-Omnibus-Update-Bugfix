#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include "score.h"
#include <cstdio>
#include <filesystem>
using namespace score;
#define CHECK(x)                                                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(x))                                                                                                      \
        {                                                                                                              \
            printf("Failed line %d %s\n", __LINE__, #x);                                                               \
            return 1;                                                                                                  \
        }                                                                                                              \
    } while (0)
std::atomic<unsigned> triggers{0};
int __cdecl callback(unsigned, unsigned, unsigned value)
{
    if (value <= 2)
        triggers++;
    return 1;
}
extern "C"
{
    unsigned __stdcall MIDIInitDriver(void *, unsigned short *);
    unsigned __stdcall MIDIUnInitDriver(unsigned);
    unsigned __stdcall MIDIInitSong(const Byte **, unsigned short *);
    unsigned __stdcall MIDIUnInitSong(unsigned);
    unsigned __stdcall MIDISetMasterVolume(unsigned short);
    unsigned __stdcall MIDIStartSong(unsigned);
    unsigned __stdcall MIDISongDone(unsigned);
    unsigned __stdcall MIDIRegisterTriggerFunction(unsigned, decltype(&callback));
    unsigned __stdcall MIDIBranchToSongID(unsigned, Byte);
    unsigned __stdcall MIDIPauseSong(unsigned, unsigned);
    unsigned __stdcall MIDIResumeSong(unsigned);
    unsigned __stdcall MIDIReleaseDrivers();
    unsigned __stdcall MIDIAcquireDrivers();
}
int main(int argc, char **argv)
{
    int count = 0;
    bool device = argc == 2 && !strcmp(argv[1], "--device");
#define METHOD(name, ...) auto name = MIDI##name
    METHOD(InitDriver, void *, unsigned short *);
    METHOD(UnInitDriver, unsigned);
    METHOD(InitSong, const Byte **, unsigned short *);
    METHOD(UnInitSong, unsigned);
    METHOD(SetMasterVolume, unsigned short);
    METHOD(StartSong, unsigned);
    METHOD(SongDone, unsigned);
    METHOD(RegisterTriggerFunction, unsigned, decltype(&callback));
    METHOD(BranchToSongID, unsigned, Byte);
    METHOD(PauseSong, unsigned, unsigned);
    METHOD(ResumeSong, unsigned);
    METHOD(ReleaseDrivers);
    METHOD(AcquireDrivers);

    unsigned short driver = 0, id = 0;
    if (device)
    {
        CHECK(!InitDriver(nullptr, &driver));
        CHECK(!SetMasterVolume(16));
    }
    for (auto &f : std::filesystem::directory_iterator("build/scores"))
    {
        if (f.path().extension() != ".HMI")
            continue;
        FILE *fp = nullptr;
        fopen_s(&fp, f.path().string().c_str(), "rb");
        CHECK(fp);
        std::vector<Byte> data(65536);
        data.resize(fread(data.data(), 1, data.size(), fp));
        fclose(fp);
        Song song;
        printf("%s ", f.path().filename().string().c_str());
        try
        {
            song.parse(data.data(), data.size());
            count++;
            printf("%u notes %u triggers %u ticks\n", song.notes, song.triggers, song.events.back().tick);
        }
        catch (const char *e)
        {
            printf("failed %s after %u notes\n", e, song.notes);
            return 1;
        }
        auto start = static_cast<const Byte *>(data.data());
        CHECK(!InitSong(&start, &id));
        if (device && f.path().stem() == "PITHEME1")
        {
            CHECK(!RegisterTriggerFunction(id, callback));
            CHECK(!StartSong(id) && !SongDone(id));
            Sleep(1300);
            CHECK(triggers > 0);
            CHECK(!PauseSong(id, 1));
            unsigned frozen = triggers.load();
            Sleep(600);
            CHECK(frozen == triggers);
            CHECK(!ResumeSong(id));
            CHECK(!BranchToSongID(id, 1));
            Sleep(1100);
            CHECK(triggers > frozen);
            CHECK(BranchToSongID(id, 127) != 0);
            printf("PASS %u triggers, pause, resume, branch\n", triggers.load());
        }
        CHECK(!UnInitSong(id) && SongDone(id));
    }
    if (device)
    {
        CHECK(!ReleaseDrivers() && !AcquireDrivers());
        CHECK(!UnInitDriver(driver));
    }
    CHECK(!GetModuleHandleW(L"sos9505.dll"));

    return count == 8 ? 0 : 1;
}
