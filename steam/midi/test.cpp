#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include "dr_flac.h"
#include "devices.h"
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
extern "C" void __cdecl MIDIWindowActive(int);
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
    if (argc == 2 && (!strcmp(argv[1], "--hq-list") || !strcmp(argv[1], "--midi-list")))
    {
        const bool hq = !strcmp(argv[1], "--hq-list");
        auto list = outputs::enumerate();
        const auto midi = outputs::enumerate(false);
        CHECK(list.size() == midi.size() + unsigned(hq));
        if (hq)
        {
            CHECK(list.front().port == outputs::recordedPort && list.front().name == "HQ Remastered");
            CHECK(outputs::choose(list, "") == 0);
        }
        for (size_t i = 0; i < midi.size(); ++i)
        {
            CHECK(list[i + hq].port == midi[i].port && list[i + hq].name == midi[i].name);
            CHECK(outputs::choose(list, midi[i].name.c_str()) == int(i + hq));
        }
        printf("PASS %s, %u MIDI ports\n", argv[1], unsigned(midi.size()));
        return 0;
    }
    int count = 0;
    bool recordings = argc == 2 && !strcmp(argv[1], "--recordings");
    bool device = recordings || (argc == 2 && !strcmp(argv[1], "--device"));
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
        if (recordings)
        {
            auto path = outputs::folder() + f.path().stem().wstring() + L".flac";
            auto dec = drflac_open_file_w(path.c_str(), nullptr);
            CHECK(dec && dec->sampleRate == 48000 && dec->channels == 2 && dec->bitsPerSample == 16);
            CHECK(dec->totalPCMFrameCount == song.events.back().tick * 400 + 96000);
            std::vector<short> reference(size_t(dec->totalPCMFrameCount) * 2);
            CHECK(drflac_read_pcm_frames_s16(dec, dec->totalPCMFrameCount, reference.data()) == dec->totalPCMFrameCount);
            CHECK(!StartSong(id));
            Sleep(65);
            CHECK(!SongDone(id));
            CHECK(!PauseSong(id, 1));
            unsigned tested = 0;
            for (int marker = 127; marker >= 0; --marker)
            {
                int t = song.markers[marker];
                if (t < 0) continue;
                short audio[960]{};
                CHECK(drflac_seek_to_pcm_frame(dec, t * 400));
                CHECK(drflac_read_pcm_frames_s16(dec, 480, audio) == 480);
                CHECK(!memcmp(audio, reference.data() + t * 800, sizeof audio));
                CHECK(!BranchToSongID(id, Byte(marker)));
                ++tested;
            }
            drflac_close(dec);
            CHECK(!ResumeSong(id));
            Sleep(100);
            CHECK(!SongDone(id));
            printf("PASS %u marker seeks\n", tested);
        }
        if (device && f.path().stem() == "PITHEME1")
        {
            CHECK(!RegisterTriggerFunction(id, callback));
            CHECK(!StartSong(id) && !SongDone(id));
            Sleep(1300);
            CHECK(triggers == 0); // first PITheme1 trigger is tick 238, just under two seconds
            Sleep(950);
            CHECK(triggers > 0);
            CHECK(!PauseSong(id, 1));
            unsigned frozen = triggers.load();
            MIDIWindowActive(0);
            CHECK(!ResumeSong(id));
            Sleep(1200);
            MIDIWindowActive(1);
            CHECK(frozen == triggers);
            CHECK(!ResumeSong(id));
            CHECK(!BranchToSongID(id, 1));
            Sleep(1400);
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
