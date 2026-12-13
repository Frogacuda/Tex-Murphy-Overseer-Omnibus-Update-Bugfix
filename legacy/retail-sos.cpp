// The DVD loader resolves these SOS exports by name. Parameter widths and
// stack cleanup follow the forwarding routines in OVERSEER.EXE. VC4.2 widens
// stack loads when forwarding small arguments in C++. The assembly forms
// retain the original byte and word loads and return the driver result in EAX.

extern "C" { unsigned long (__stdcall *resolveDIGIStreamGetSampleHandle)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStreamGetSampleHandle(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamGetSampleHandle
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIInitSystem)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIInitSystem(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIInitSystem
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIUnInitSystem)(); }
extern "C" unsigned long __stdcall sosDIGIUnInitSystem()
{
    return resolveDIGIUnInitSystem();
}

extern "C" { unsigned long (__stdcall *resolveDIGIInitDriver)(unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIInitDriver(unsigned long arg1, unsigned long arg2)
{
    return resolveDIGIInitDriver(arg1, arg2);
}

extern "C" { unsigned long (__stdcall *resolveDIGIUnInitDriver)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIUnInitDriver(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIUnInitDriver
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveTIMERInitSystem)(unsigned short); }
extern "C" unsigned long __stdcall sosTIMERInitSystem(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveTIMERInitSystem
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveTIMERUnInitSystem)(); }
extern "C" unsigned long __stdcall sosTIMERUnInitSystem()
{
    return resolveTIMERUnInitSystem();
}

extern "C" { unsigned long (__stdcall *resolveTIMERRegisterEvent)(unsigned short, unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosTIMERRegisterEvent(unsigned short arg1, unsigned long arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveTIMERRegisterEvent
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveTIMERAlterEventRate)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosTIMERAlterEventRate(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveTIMERAlterEventRate
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveTIMERRemoveEvent)(unsigned short); }
extern "C" unsigned long __stdcall sosTIMERRemoveEvent(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveTIMERRemoveEvent
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveTIMERGetEventRate)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosTIMERGetEventRate(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveTIMERGetEventRate
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveTIMERResumeEvent)(unsigned short); }
extern "C" unsigned long __stdcall sosTIMERResumeEvent(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveTIMERResumeEvent
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveTIMERPauseEvent)(unsigned short); }
extern "C" unsigned long __stdcall sosTIMERPauseEvent(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveTIMERPauseEvent
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIUserService)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIUserService(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIUserService
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISetBufferSkip)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGISetBufferSkip(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISetBufferSkip
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIPauseOutput)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIPauseOutput(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIPauseOutput
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIResumeOutput)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIResumeOutput(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIResumeOutput
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISetActiveWindow)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosDIGISetActiveWindow(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISetActiveWindow
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveGetErrorString)(unsigned long); }
extern "C" unsigned long __stdcall sosGetErrorString(unsigned long arg1)
{
    return resolveGetErrorString(arg1);
}

extern "C" { unsigned long (__stdcall *resolveDIGIDetectInit)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIDetectInit(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIDetectInit
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIDetectUnInit)(); }
extern "C" unsigned long __stdcall sosDIGIDetectUnInit()
{
    return resolveDIGIDetectUnInit();
}

extern "C" { unsigned long (__stdcall *resolveDIGIDetectFindFirst)(unsigned long); }
extern "C" unsigned long __stdcall sosDIGIDetectFindFirst(unsigned long arg1)
{
    return resolveDIGIDetectFindFirst(arg1);
}

extern "C" { unsigned long (__stdcall *resolveDIGIDetectFindNext)(unsigned long); }
extern "C" unsigned long __stdcall sosDIGIDetectFindNext(unsigned long arg1)
{
    return resolveDIGIDetectFindNext(arg1);
}

extern "C" { unsigned long (__stdcall *resolveDIGIAcquireDriver)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIAcquireDriver(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIAcquireDriver
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIReleaseDriver)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIReleaseDriver(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIReleaseDriver
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamAcquire)(unsigned short, unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIStreamAcquire(unsigned short arg1, unsigned long arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamAcquire
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamRelease)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStreamRelease(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamRelease
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamPrepareBuffer)(unsigned short, unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIStreamPrepareBuffer(unsigned short arg1, unsigned short arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamPrepareBuffer
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamUnPrepareBuffer)(unsigned short, unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIStreamUnPrepareBuffer(unsigned short arg1, unsigned short arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamUnPrepareBuffer
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamAddBuffer)(unsigned short, unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIStreamAddBuffer(unsigned short arg1, unsigned short arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamAddBuffer
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamStart)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStreamStart(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamStart
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamStop)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStreamStop(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamStop
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamPause)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStreamPause(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamPause
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStreamResume)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStreamResume(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStreamResume
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetDMAPosition)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetDMAPosition(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetDMAPosition
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISetSampleVolume)(unsigned short, unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosDIGISetSampleVolume(unsigned short arg1, unsigned short arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISetSampleVolume
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetSampleVolume)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetSampleVolume(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetSampleVolume
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetBytesProcessed)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetBytesProcessed(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetBytesProcessed
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetLoopCount)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetLoopCount(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetLoopCount
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISetLoopCount)(unsigned short, unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGISetLoopCount(unsigned short arg1, unsigned short arg2, unsigned short arg3)
{
    __asm {
        mov ax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISetLoopCount
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISetPanLocation)(unsigned short, unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGISetPanLocation(unsigned short arg1, unsigned short arg2, unsigned short arg3)
{
    __asm {
        mov ax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISetPanLocation
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetPanLocation)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetPanLocation(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetPanLocation
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISetSampleRate)(unsigned short, unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGISetSampleRate(unsigned short arg1, unsigned short arg2, unsigned short arg3)
{
    __asm {
        mov ax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISetSampleRate
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetSampleRate)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetSampleRate(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetSampleRate
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetPanSpeed)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetPanSpeed(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetPanSpeed
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetSampleID)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetSampleID(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetSampleID
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetSampleHandle)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetSampleHandle(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetSampleHandle
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISamplesPlaying)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGISamplesPlaying(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISamplesPlaying
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGISampleDone)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGISampleDone(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGISampleDone
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStartSample)(unsigned short, unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosDIGIStartSample(unsigned short arg1, unsigned long arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStartSample
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStopSample)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStopSample(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStopSample
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIStopAllSamples)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIStopAllSamples(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIStopAllSamples
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIBranchToSongID)(unsigned short, unsigned char); }
extern "C" unsigned long __stdcall sosMIDIBranchToSongID(unsigned short arg1, unsigned char arg2)
{
    __asm {
        mov al, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIBranchToSongID
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIBranchToTrackID)(unsigned short, unsigned short, unsigned char); }
extern "C" unsigned long __stdcall sosMIDIBranchToTrackID(unsigned short arg1, unsigned short arg2, unsigned char arg3)
{
    __asm {
        mov al, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIBranchToTrackID
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIRegisterLoopFunction)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIRegisterLoopFunction(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIRegisterLoopFunction
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIRegisterBranchFunction)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIRegisterBranchFunction(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIRegisterBranchFunction
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIRegisterTriggerFunction)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIRegisterTriggerFunction(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIRegisterTriggerFunction
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISetDriverVolume)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosMIDISetDriverVolume(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISetDriverVolume
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIProcessEvent)(unsigned long, unsigned long, unsigned short, unsigned short, unsigned short, unsigned short, unsigned char); }
extern "C" unsigned long __stdcall sosMIDIProcessEvent(unsigned long arg1, unsigned long arg2, unsigned short arg3, unsigned short arg4, unsigned short arg5, unsigned short arg6, unsigned char arg7)
{
    __asm {
        mov al, arg7
        push eax
        mov ax, arg6
        push eax
        mov ax, arg5
        push eax
        mov ax, arg4
        push eax
        mov ax, arg3
        push eax
        mov eax, arg2
        push eax
        mov eax, arg1
        push eax
        call dword ptr resolveMIDIProcessEvent
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIMuteSong)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIMuteSong(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIMuteSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIUnMuteSong)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIUnMuteSong(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIUnMuteSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIPauseSong)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosMIDIPauseSong(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIPauseSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIResumeSong)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIResumeSong(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIResumeSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIStartSong)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIStartSong(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIStartSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIStopSong)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIStopSong(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIStopSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIStopAllSongs)(); }
extern "C" unsigned long __stdcall sosMIDIStopAllSongs()
{
    return resolveMIDIStopAllSongs();
}

extern "C" { unsigned long (__stdcall *resolveMIDISongDone)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDISongDone(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISongDone
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISendMIDIData)(unsigned short, unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosMIDISendMIDIData(unsigned short arg1, unsigned long arg2, unsigned long arg3)
{
    __asm {
        mov eax, arg3
        push eax
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISendMIDIData
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIInitSong)(unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIInitSong(unsigned long arg1, unsigned long arg2)
{
    return resolveMIDIInitSong(arg1, arg2);
}

extern "C" { unsigned long (__stdcall *resolveMIDIUnInitSong)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIUnInitSong(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIUnInitSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIResetSong)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIResetSong(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIResetSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISongAlterTempo)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosMIDISongAlterTempo(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISongAlterTempo
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISetSongVolume)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosMIDISetSongVolume(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISetSongVolume
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIGetSongVolume)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIGetSongVolume(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIGetSongVolume
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIFadeSong)(unsigned short, unsigned short, unsigned short, unsigned short, unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosMIDIFadeSong(unsigned short arg1, unsigned short arg2, unsigned short arg3, unsigned short arg4, unsigned short arg5, unsigned short arg6)
{
    __asm {
        mov ax, arg6
        push eax
        mov ax, arg5
        push eax
        mov ax, arg4
        push eax
        mov ax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIFadeSong
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISetMasterVolume)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDISetMasterVolume(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISetMasterVolume
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISetInsData)(unsigned short, unsigned long, unsigned short); }
extern "C" unsigned long __stdcall sosMIDISetInsData(unsigned short arg1, unsigned long arg2, unsigned short arg3)
{
    __asm {
        mov ax, arg3
        push eax
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISetInsData
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISendMIDIEvent)(unsigned short, unsigned short, unsigned short, unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosMIDISendMIDIEvent(unsigned short arg1, unsigned short arg2, unsigned short arg3, unsigned short arg4, unsigned short arg5)
{
    __asm {
        mov ax, arg5
        push eax
        mov ax, arg4
        push eax
        mov ax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISendMIDIEvent
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIInitSystem)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIInitSystem(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIInitSystem
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIUnInitSystem)(); }
extern "C" unsigned long __stdcall sosMIDIUnInitSystem()
{
    return resolveMIDIUnInitSystem();
}

extern "C" { unsigned long (__stdcall *resolveMIDIUnInitDriver)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIUnInitDriver(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIUnInitDriver
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIResetDriver)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIResetDriver(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIResetDriver
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDISetActiveWindow)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosMIDISetActiveWindow(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISetActiveWindow
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIDetectUnInit)(); }
extern "C" unsigned long __stdcall sosMIDIDetectUnInit()
{
    return resolveMIDIDetectUnInit();
}

extern "C" { unsigned long (__stdcall *resolveMIDIDetectFindFirst)(unsigned long); }
extern "C" unsigned long __stdcall sosMIDIDetectFindFirst(unsigned long arg1)
{
    return resolveMIDIDetectFindFirst(arg1);
}

extern "C" { unsigned long (__stdcall *resolveMIDIDetectFindNext)(unsigned long); }
extern "C" unsigned long __stdcall sosMIDIDetectFindNext(unsigned long arg1)
{
    return resolveMIDIDetectFindNext(arg1);
}

extern "C" { unsigned long (__stdcall *resolveMIDIGetSongNotesOn)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIGetSongNotesOn(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIGetSongNotesOn
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIGetSongLocation)(unsigned short, unsigned long, unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIGetSongLocation(unsigned short arg1, unsigned long arg2, unsigned long arg3, unsigned long arg4)
{
    __asm {
        mov eax, arg4
        push eax
        mov eax, arg3
        push eax
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIGetSongLocation
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIGetTrackLocation)(unsigned short, unsigned short, unsigned long, unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosMIDIGetTrackLocation(unsigned short arg1, unsigned short arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5)
{
    __asm {
        mov eax, arg5
        push eax
        mov eax, arg4
        push eax
        mov eax, arg3
        push eax
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIGetTrackLocation
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDICalculateLocation)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long); }
extern "C" unsigned long __stdcall sosMIDICalculateLocation(unsigned long arg1, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5)
{
    return resolveMIDICalculateLocation(arg1, arg2, arg3, arg4, arg5);
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetSamplePointer)(unsigned short, unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetSamplePointer(unsigned short arg1, unsigned short arg2)
{
    __asm {
        mov ax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetSamplePointer
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveDIGIGetDriverPointer)(unsigned short); }
extern "C" unsigned long __stdcall sosDIGIGetDriverPointer(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveDIGIGetDriverPointer
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIReleaseDrivers)(); }
extern "C" unsigned long __stdcall sosMIDIReleaseDrivers()
{
    return resolveMIDIReleaseDrivers();
}

extern "C" { unsigned long (__stdcall *resolveMIDIAcquireDrivers)(); }
extern "C" unsigned long __stdcall sosMIDIAcquireDrivers()
{
    return resolveMIDIAcquireDrivers();
}

extern "C" { unsigned long (__stdcall *resolveMIDISetDigitalPatchFile)(unsigned short, unsigned long); }
extern "C" unsigned long __stdcall sosMIDISetDigitalPatchFile(unsigned short arg1, unsigned long arg2)
{
    __asm {
        mov eax, arg2
        push eax
        mov ax, arg1
        push eax
        call dword ptr resolveMIDISetDigitalPatchFile
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIReleaseDigitalPatchFile)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIReleaseDigitalPatchFile(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIReleaseDigitalPatchFile
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIFlushDigitalPatches)(unsigned short); }
extern "C" unsigned long __stdcall sosMIDIFlushDigitalPatches(unsigned short arg1)
{
    __asm {
        mov ax, arg1
        push eax
        call dword ptr resolveMIDIFlushDigitalPatches
        jmp resultReady
    resultReady:
    }
}

extern "C" { unsigned long (__stdcall *resolveMIDIInitDriver)(unsigned short* driver, unsigned long configuration); }
extern "C" unsigned long __stdcall sosMIDIInitDriver(unsigned short* driver, unsigned long configuration)
{
    *driver = 1;
    return resolveMIDIInitDriver(driver, configuration);
}

extern "C" { unsigned long (__stdcall *resolveMIDIDetectInit)(unsigned short mode, unsigned long configuration); }
extern "C" unsigned long __stdcall sosMIDIDetectInit(unsigned short mode, unsigned long configuration)
{
    mode = 1;
    __asm {
        mov eax, configuration
        push eax
        mov ax, mode
        push eax
        call dword ptr resolveMIDIDetectInit
        jmp resultReady
    resultReady:
    }
}

// The slot address and the 32-byte name form one loader-table entry.
struct SosBinding { void* slot; char name[32]; };
extern "C" SosBinding sosBindings[] = {
    { &resolveDIGIStreamGetSampleHandle, "sosDIGIStreamGetSampleHandle" },
    { &resolveDIGIInitSystem, "sosDIGIInitSystem" },
    { &resolveDIGIUnInitSystem, "sosDIGIUnInitSystem" },
    { &resolveDIGIInitDriver, "sosDIGIInitDriver" },
    { &resolveDIGIUnInitDriver, "sosDIGIUnInitDriver" },
    { &resolveTIMERInitSystem, "sosTIMERInitSystem" },
    { &resolveTIMERUnInitSystem, "sosTIMERUnInitSystem" },
    { &resolveTIMERRegisterEvent, "sosTIMERRegisterEvent" },
    { &resolveTIMERAlterEventRate, "sosTIMERAlterEventRate" },
    { &resolveTIMERRemoveEvent, "sosTIMERRemoveEvent" },
    { &resolveTIMERGetEventRate, "sosTIMERGetEventRate" },
    { &resolveTIMERResumeEvent, "sosTIMERResumeEvent" },
    { &resolveTIMERPauseEvent, "sosTIMERPauseEvent" },
    { &resolveDIGIUserService, "sosDIGIUserService" },
    { &resolveDIGISetBufferSkip, "sosDIGISetBufferSkip" },
    { &resolveDIGIPauseOutput, "sosDIGIPauseOutput" },
    { &resolveDIGIResumeOutput, "sosDIGIResumeOutput" },
    { &resolveDIGISetActiveWindow, "sosDIGISetActiveWindow" },
    { &resolveGetErrorString, "sosGetErrorString" },
    { &resolveDIGIDetectInit, "sosDIGIDetectInit" },
    { &resolveDIGIDetectUnInit, "sosDIGIDetectUnInit" },
    { &resolveDIGIDetectFindFirst, "sosDIGIDetectFindFirst" },
    { &resolveDIGIDetectFindNext, "sosDIGIDetectFindNext" },
    { &resolveDIGIAcquireDriver, "sosDIGIAcquireDriver" },
    { &resolveDIGIReleaseDriver, "sosDIGIReleaseDriver" },
    { &resolveDIGIStreamAcquire, "sosDIGIStreamAcquire" },
    { &resolveDIGIStreamRelease, "sosDIGIStreamRelease" },
    { &resolveDIGIStreamPrepareBuffer, "sosDIGIStreamPrepareBuffer" },
    { &resolveDIGIStreamUnPrepareBuffer, "sosDIGIStreamUnPrepareBuffer" },
    { &resolveDIGIStreamAddBuffer, "sosDIGIStreamAddBuffer" },
    { &resolveDIGIStreamStart, "sosDIGIStreamStart" },
    { &resolveDIGIStreamStop, "sosDIGIStreamStop" },
    { &resolveDIGIStreamPause, "sosDIGIStreamPause" },
    { &resolveDIGIStreamResume, "sosDIGIStreamResume" },
    { &resolveDIGIGetDMAPosition, "sosDIGIGetDMAPosition" },
    { &resolveDIGISetSampleVolume, "sosDIGISetSampleVolume" },
    { &resolveDIGIGetSampleVolume, "sosDIGIGetSampleVolume" },
    { &resolveDIGIGetBytesProcessed, "sosDIGIGetBytesProcessed" },
    { &resolveDIGIGetLoopCount, "sosDIGIGetLoopCount" },
    { &resolveDIGISetLoopCount, "sosDIGISetLoopCount" },
    { &resolveDIGISetPanLocation, "sosDIGISetPanLocation" },
    { &resolveDIGIGetPanLocation, "sosDIGIGetPanLocation" },
    { &resolveDIGISetSampleRate, "sosDIGISetSampleRate" },
    { &resolveDIGIGetSampleRate, "sosDIGIGetSampleRate" },
    { &resolveDIGIGetPanSpeed, "sosDIGIGetPanSpeed" },
    { &resolveDIGIGetSampleID, "sosDIGIGetSampleID" },
    { &resolveDIGIGetSampleHandle, "sosDIGIGetSampleHandle" },
    { &resolveDIGISamplesPlaying, "sosDIGISamplesPlaying" },
    { &resolveDIGISampleDone, "sosDIGISampleDone" },
    { &resolveDIGIStartSample, "sosDIGIStartSample" },
    { &resolveDIGIStopSample, "sosDIGIStopSample" },
    { &resolveDIGIStopAllSamples, "sosDIGIStopAllSamples" },
    { &resolveMIDIBranchToSongID, "sosMIDIBranchToSongID" },
    { &resolveMIDIBranchToTrackID, "sosMIDIBranchToTrackID" },
    { &resolveMIDIRegisterLoopFunction, "sosMIDIRegisterLoopFunction" },
    { &resolveMIDIRegisterBranchFunction, "sosMIDIRegisterBranchFunction" },
    { &resolveMIDIRegisterTriggerFunction, "sosMIDIRegisterTriggerFunction" },
    { &resolveMIDISetDriverVolume, "sosMIDISetDriverVolume" },
    { &resolveMIDIProcessEvent, "sosMIDIProcessEvent" },
    { &resolveMIDIMuteSong, "sosMIDIMuteSong" },
    { &resolveMIDIUnMuteSong, "sosMIDIUnMuteSong" },
    { &resolveMIDIPauseSong, "sosMIDIPauseSong" },
    { &resolveMIDIResumeSong, "sosMIDIResumeSong" },
    { &resolveMIDIStartSong, "sosMIDIStartSong" },
    { &resolveMIDIStopSong, "sosMIDIStopSong" },
    { &resolveMIDIStopAllSongs, "sosMIDIStopAllSongs" },
    { &resolveMIDISongDone, "sosMIDISongDone" },
    { &resolveMIDISendMIDIData, "sosMIDISendMIDIData" },
    { &resolveMIDIInitSong, "sosMIDIInitSong" },
    { &resolveMIDIUnInitSong, "sosMIDIUnInitSong" },
    { &resolveMIDIResetSong, "sosMIDIResetSong" },
    { &resolveMIDISongAlterTempo, "sosMIDISongAlterTempo" },
    { &resolveMIDISetSongVolume, "sosMIDISetSongVolume" },
    { &resolveMIDIGetSongVolume, "sosMIDIGetSongVolume" },
    { &resolveMIDIFadeSong, "sosMIDIFadeSong" },
    { &resolveMIDISetMasterVolume, "sosMIDISetMasterVolume" },
    { &resolveMIDISetInsData, "sosMIDISetInsData" },
    { &resolveMIDISendMIDIEvent, "sosMIDISendMIDIEvent" },
    { &resolveMIDIInitSystem, "sosMIDIInitSystem" },
    { &resolveMIDIUnInitSystem, "sosMIDIUnInitSystem" },
    { &resolveMIDIInitDriver, "sosMIDIInitDriver" },
    { &resolveMIDIUnInitDriver, "sosMIDIUnInitDriver" },
    { &resolveMIDIResetDriver, "sosMIDIResetDriver" },
    { &resolveMIDISetActiveWindow, "sosMIDISetActiveWindow" },
    { &resolveMIDIDetectInit, "sosMIDIDetectInit" },
    { &resolveMIDIDetectUnInit, "sosMIDIDetectUnInit" },
    { &resolveMIDIDetectFindFirst, "sosMIDIDetectFindFirst" },
    { &resolveMIDIDetectFindNext, "sosMIDIDetectFindNext" },
    { &resolveMIDIGetSongNotesOn, "sosMIDIGetSongNotesOn" },
    { &resolveMIDIGetSongLocation, "sosMIDIGetSongLocation" },
    { &resolveMIDIGetTrackLocation, "sosMIDIGetTrackLocation" },
    { &resolveMIDICalculateLocation, "sosMIDICalculateLocation" },
    { &resolveDIGIGetSamplePointer, "sosDIGIGetSamplePointer" },
    { &resolveDIGIGetDriverPointer, "sosDIGIGetDriverPointer" },
    { &resolveMIDIReleaseDrivers, "sosMIDIReleaseDrivers" },
    { &resolveMIDIAcquireDrivers, "sosMIDIAcquireDrivers" },
    { &resolveMIDISetDigitalPatchFile, "sosMIDISetDigitalPatchFile" },
    { &resolveMIDIReleaseDigitalPatchFile, "sosMIDIReleaseDigitalPatchFile" },
    { &resolveMIDIFlushDigitalPatches, "sosMIDIFlushDigitalPatches" },
    { 0, "" }
};
