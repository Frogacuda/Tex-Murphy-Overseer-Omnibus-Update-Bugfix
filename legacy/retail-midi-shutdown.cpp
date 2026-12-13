extern "C" {
extern unsigned short audioActive, midiDriver;
extern int lastAudioResult;
extern unsigned char* songBuffer;
unsigned long __stdcall sosMIDIStopAllSongs();
unsigned long __stdcall sosMIDISetActiveWindow(unsigned short,void*);
unsigned long __stdcall sosMIDIResetDriver(unsigned short);
unsigned long __stdcall sosMIDIUnInitDriver(unsigned short);
unsigned long __stdcall sosTIMERUnInitSystem();
unsigned long __stdcall sosMIDIUnInitSystem();
int UnloadSosLibrary();
unsigned long __stdcall sosMIDISetMasterVolume(short);
extern const float midiVolumeScale;
void SetMidiVolumePercent(short percent) {
    if (audioActive) {
        percent = (short)(percent * midiVolumeScale);
        sosMIDISetMasterVolume(percent);
    }
    return;
}
int ShutDownMidi() {
    if (audioActive) {
        audioActive = 0;
        sosMIDIStopAllSongs();
        sosMIDISetActiveWindow(midiDriver,0);
        sosMIDIResetDriver(midiDriver);
        lastAudioResult = sosMIDIUnInitDriver(midiDriver);
        if (lastAudioResult) return 1;
        sosTIMERUnInitSystem();
        sosMIDIUnInitSystem();
        UnloadSosLibrary();
        if (songBuffer) {
            delete [] songBuffer;
            songBuffer = 0;
        }
    }
    return 0;
}
}
