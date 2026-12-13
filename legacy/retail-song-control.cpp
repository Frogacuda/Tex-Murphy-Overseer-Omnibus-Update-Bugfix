extern "C" {
extern unsigned short audioActive, songHandle, midiDriver;
extern int lastAudioResult, songNumber;
extern unsigned long songResetData;
extern unsigned char songLoaded, songLoop, songPosition;
unsigned long __stdcall sosMIDIPauseSong(unsigned short,unsigned short);
unsigned long __stdcall sosMIDIResumeSong(unsigned short);
unsigned long __stdcall sosMIDIStartSong(unsigned short);
unsigned long __stdcall sosMIDIStopSong(unsigned short);
unsigned long __stdcall sosMIDIUnInitSong(unsigned short);
unsigned long __stdcall sosMIDIResetSong(unsigned short,unsigned long);
unsigned long __stdcall sosMIDISongDone(unsigned short);
void LoadSongNumber(int);
struct AudioRecord { unsigned char data[80]; };
extern AudioRecord audioRecords[];
AudioRecord* AudioRecordAt(int index) { return &audioRecords[index]; }
int AudioResult() { return lastAudioResult; }
unsigned short MidiDriverHandle() { return midiDriver; }
void PauseSong() { if (audioActive) sosMIDIPauseSong(songHandle,1); return; }
void ResumeSong() { if (audioActive) sosMIDIResumeSong(songHandle); return; }
void StartSong() {
    if (audioActive) {
        sosMIDIStartSong(songHandle);
        songLoop = 0;
        songPosition = 0;
    }
    return;
}
void ReleaseSong() {
    if (audioActive) {
        sosMIDIStopSong(songHandle);
        sosMIDIUnInitSong(songHandle);
        songLoaded = 0;
    }
    return;
}
void ResetSong() { if (audioActive) sosMIDIResetSong(songHandle,songResetData); return; }
void ReloadSong() { if (audioActive) LoadSongNumber(songNumber); return; }
int SongFinished() {
    if (audioActive) {
        if (sosMIDISongDone(songHandle)) return 1;
        else return 0;
    } else return 0;
}
extern unsigned char pendingAcquire, restartAfterAcquire, branchId, branchCount, pendingBranch;
unsigned long __stdcall sosMIDIAcquireDrivers();
unsigned long __stdcall sosMIDIBranchToSongID(unsigned short,unsigned char);
void ReacquireMidi() {
    if (audioActive && pendingAcquire && !sosMIDIAcquireDrivers()) {
        if (restartAfterAcquire) {
            LoadSongNumber(songNumber);
            StartSong();
            restartAfterAcquire = 0;
        }
        pendingAcquire = 0;
    }
    return;
}
void ApplySongBranch() {
    if (songLoaded) {
        sosMIDIBranchToSongID(songHandle,branchId);
        songLoop = branchCount = 0;
        songPosition = branchId;
        pendingBranch = 0;
    }
    return;
}
}
