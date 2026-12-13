extern "C" {
extern unsigned short audioActive, songHandle;
extern unsigned char pendingAcquire, restartAfterAcquire, songLoop, branchCount, pendingBranch, pendingLoop;
extern unsigned char* songBuffer;
unsigned long __stdcall sosMIDISongDone(unsigned short);
unsigned long __stdcall sosMIDIUnInitSong(unsigned short);
unsigned long __stdcall sosMIDIReleaseDrivers();
void ReleaseSong();
void ReleaseMidiDrivers() {
    if (audioActive && !pendingAcquire) {
        if (!sosMIDISongDone(songHandle)) {
            ReleaseSong();
            restartAfterAcquire = 1;
        }
        sosMIDIUnInitSong(songHandle);
        sosMIDIReleaseDrivers();
        if (songBuffer) {
            delete [] songBuffer;
            songBuffer = 0;
        }
        pendingAcquire = 1;
    }
    return;
}
unsigned short MidiBranchCallback(unsigned short, unsigned short, unsigned char event) {
    if ((songLoop && !event) || (branchCount && event == 2))
        pendingBranch = 1;
    if (event == 1) pendingLoop = 1;
    return 1;
}
__declspec(dllimport) unsigned __stdcall SetTimer(void*, unsigned, unsigned, void*);
__declspec(dllimport) int __stdcall KillTimer(void*, unsigned);
int AudioTimerDialog(void* window, unsigned message, unsigned, long) {
    switch (message) {
    case 0x110: SetTimer(window, 1, 1, 0); break;
    case 2: KillTimer(window, 1); break;
    }
    return 0;
}
}
extern "C" {
extern unsigned char songLoaded, songPosition, branchId, branchGroup, useSavedBranch, enabledBranches[][10];
unsigned long __stdcall sosMIDIBranchToSongID(unsigned short,unsigned char);
int __cdecl rand();
void AdvanceSongBranch() {
    if (songLoaded && !sosMIDISongDone(songHandle)) {
        switch (songPosition % 10) {
        case 8:
        case 9:
            ReleaseSong();
            break;
        default:
            if (useSavedBranch) {
                useSavedBranch = 0;
                songPosition = branchId;
                sosMIDIBranchToSongID(songHandle,songPosition);
            } else {
                do {
                    songPosition = rand() % 10;
                } while (!songPosition || songPosition > 7 || enabledBranches[branchGroup][songPosition] != 1);
            }
            songPosition += branchGroup * 10;
            sosMIDIBranchToSongID(songHandle,songPosition);
            break;
        }
        songLoop = 0;
        pendingLoop = 0;
    }
    return;
}
}
