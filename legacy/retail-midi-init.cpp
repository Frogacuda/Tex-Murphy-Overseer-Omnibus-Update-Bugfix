extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" int __cdecl strcmp(const char*, const char*);
#pragma intrinsic(strcpy,strcmp)
#pragma pack(push, 1)
struct MidiDeviceInfo {
    unsigned short type;
    unsigned char unknown02[14];
    char name[94];
};
#pragma pack(pop)
struct MidiPreferences { unsigned char unknown00[0x89]; char name[80]; char* Name() { return name; } };
extern "C" {
extern MidiPreferences* midiPreferences;
extern MidiDeviceInfo selectedMidiDevice;
extern char audioRecords[][80];
extern unsigned short audioActive, midiDriver;
extern int lastAudioResult;
int LoadSosLibrary();
unsigned long __stdcall sosMIDIDetectInit(unsigned short, unsigned long);
unsigned long __stdcall sosMIDIDetectUnInit();
unsigned long __stdcall sosMIDIDetectFindFirst(MidiDeviceInfo*);
unsigned long __stdcall sosMIDIDetectFindNext(MidiDeviceInfo*);
unsigned long __stdcall sosTIMERInitSystem(unsigned short);
unsigned long __stdcall sosMIDIInitSystem(unsigned short,unsigned long);
unsigned long __stdcall sosMIDIInitDriver(MidiDeviceInfo*,unsigned short*);
int InitializeMidi() {
    struct { MidiDeviceInfo device; char pad[2]; MidiDeviceInfo first; int index, found; } state;
    state.found = 0;
    if (!audioActive) {
        LoadSosLibrary();
        lastAudioResult = sosMIDIDetectInit(1,0);
        if (lastAudioResult) return 1;
        lastAudioResult = sosMIDIDetectFindFirst(&state.device);
        if (lastAudioResult) {
            sosMIDIDetectUnInit();
            return 1;
        }
        state.first = state.device;
        state.index = 0;
        do {
            if (!strcmp(midiPreferences->Name(), state.device.name)) {
                selectedMidiDevice = state.device;
                state.found = 1;
            }
            strcpy(audioRecords[state.index],state.device.name);
            ++state.index;
            lastAudioResult = sosMIDIDetectFindNext(&state.device);
        } while (!lastAudioResult);
        audioRecords[state.index][0] = 0;
        if (!state.found) selectedMidiDevice = state.first;
        lastAudioResult = sosMIDIDetectUnInit();
        if (lastAudioResult) return 1;
        lastAudioResult = sosTIMERInitSystem(0);
        if (lastAudioResult && (((unsigned long)lastAudioResult >> 16) & 0xffff) != 1)
            return 1;
        sosMIDIInitSystem(0,0);
        selectedMidiDevice.type = 1;
        lastAudioResult = sosMIDIInitDriver(&selectedMidiDevice,&midiDriver);
        if (lastAudioResult) {
            audioActive = 0;
            return 1;
        } else audioActive = 1;
    }
    return 0;
}
}
