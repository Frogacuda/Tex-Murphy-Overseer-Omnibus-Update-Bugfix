// The sound decoder uses register arguments internally. These adapters preserve
// the registers saved by the retail code and expose ordinary C stack arguments.
extern "C" {
void DecodeAudioRegisters();     // EAX compressed data, EDX destination
void ReadPackedRegisters();      // ESI source, EBX coding channel
void ConfigurePackedRegisters(); // EAX width, EBX coding channel

int DecodeSceneBlock(unsigned char* input, short* output) {
    int bytes;
    __asm {
        push eax
        push edx
        mov eax,input
        mov edx,output
        call DecodeAudioRegisters
        mov bytes,eax
        pop edx
        pop eax
    }
    return bytes;
}
int ReadPackedAudioValue(unsigned char* input,int channel) {
    int value;
    __asm {
        push esi
        push ebx
        push eax
        push ecx
        mov esi,input
        mov ebx,channel
        call ReadPackedRegisters
        mov value,eax
        pop ecx
        pop eax
        pop ebx
        pop esi
    }
    return value;
}
void ConfigurePackedAudioValue(int width,int channel) {
    // Retail loads the channel after the call and immediately restores EBX.
    __asm {
        push eax
        push ebx
        mov eax,width
        call ConfigurePackedRegisters
        mov ebx,channel
        pop ebx
        pop eax
    }
    return;
}
}
extern "C" {
extern int packedEscape, packedBitOffset;
extern unsigned channelWidth[], valueMask[], extendMask[], signMask[], magnitudeMask[];

#pragma optimize("gt", on)
__declspec(naked) void ReadPackedRegisters() {
    __asm {
        mov packedEscape,0
        mov eax,packedBitOffset
        mov ecx,eax
        and ecx,7
        shr eax,3
        mov eax,[esi+eax]
        shr eax,cl
        and eax,valueMask[ebx*4]
        test signMask[ebx*4],eax
        je short advance
        test magnitudeMask[ebx*4],eax
        sete byte ptr packedEscape
        or eax,extendMask[ebx*4]
    advance:
        mov ecx,channelWidth[ebx*4]
        add packedBitOffset,ecx
        ret
    }
}

__declspec(naked) void ConfigurePackedRegisters() {
    __asm {
        mov channelWidth[ebx*4],eax
        mov ecx,eax
        dec ecx
        mov eax,1
        shl eax,cl
        mov signMask[ebx*4],eax
        dec eax
        mov magnitudeMask[ebx*4],eax
        inc ecx
        xor eax,eax
    buildMask:
        stc
        rcl eax,1
        loop buildMask
        mov valueMask[ebx*4],eax
        not eax
        mov extendMask[ebx*4],eax
        ret
    }
}
}

#pragma optimize("", off)
struct SceneAudioRecord {
    unsigned first;
    unsigned second;
    SceneAudioRecord();
    ~SceneAudioRecord();
};

SceneAudioRecord::SceneAudioRecord() {
    first = 0;
    second = 0;
}

SceneAudioRecord::~SceneAudioRecord() {}
