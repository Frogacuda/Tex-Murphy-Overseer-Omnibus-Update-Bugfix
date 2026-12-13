// The retail builder takes the packed mode in EAX and the color depth in EDX.
// EAX returns the start of the emitted loop. Adjacent table entries bound each instruction span.
extern "C" {
    extern unsigned char* rasterWriteCursor;
    extern unsigned char* lastRasterKernel;
    extern unsigned char* rasterSkipEnd;
    extern unsigned char* rasterSpanEnd;
    extern unsigned char rasterFormatVariant;
    extern unsigned char* rasterSourceSetup[];
    extern unsigned char** rasterSourceByFormat[];
    extern unsigned char* rasterSkipByFormat[];
    extern unsigned char** rasterModesByFormat[];
    extern unsigned char* rasterAdvanceByFormat[];
    extern unsigned char* rasterSourceFinish[];
    extern unsigned char rasterSpanSetupLong[];
    extern unsigned char rasterSpanSetupDefault[];
    extern unsigned char rasterSpanSetupAlternate[];
    extern unsigned char rasterModeSuffix[];
    extern unsigned char rasterSpanSuffix[];
    extern unsigned char rasterSpanAdvance[];
}

// VC4.2 shortens the conditional branches in this assembly unit with /Og.
#pragma optimize("g", on)
extern "C" __declspec(naked) void __cdecl BuildRasterKernel()
{
    __asm {
        pushad
        push es
        mov bx, ds
        // MOV ES,BX. The VC4.2 inline assembler prefixes the mnemonic with 66h.
        // Retail uses the unprefixed segment-register transfer (8E /r).
        _emit 0x8e
        _emit 0xc3
        mov edi, dword ptr rasterWriteCursor
        cmp edx, 10h
        jl short formatIndex
        add edx, 8
        cmp edx, 20h
        jl short formatIndex
        add edx, 8
    formatIndex:
        inc edx
        shr edx, 3
        mov ebx, eax
        and ebx, 7
        je short sourceReady
        dec ebx
        mov esi, dword ptr [rasterSourceSetup + ebx*4]
        mov ecx, dword ptr [rasterSourceSetup + ebx*4 + 4]
        sub ecx, esi
        rep movsb
        push edx
        cmp dl, 6
        jne short sourceFormatReady
        add dl, byte ptr rasterFormatVariant
    sourceFormatReady:
        mov edx, dword ptr [rasterSourceByFormat + edx*4]
        mov esi, dword ptr [edx+ebx*4]
        mov ecx, dword ptr [edx+ebx*4+4]
        sub ecx, esi
        rep movsb
        pop edx
    sourceReady:
        test eax, 8
        je short skipReady
        test eax, 7
        je short skipReady
        mov esi, dword ptr [rasterSkipByFormat + edx*4]
        mov ecx, dword ptr [rasterSkipByFormat + edx*4 + 4]
        sub ecx, esi
        rep movsb
        mov dword ptr rasterSkipEnd, edi
    skipReady:
        test eax, 100h
        je short appendRasterMode
        test eax, 800h
        jne short alternateSpan
        test eax, 1000h
        je short defaultSpan
        mov esi, offset rasterSpanSetupLong
        mov ecx, 16h
        jmp short copySpanSetup
    defaultSpan:
        mov esi, offset rasterSpanSetupDefault
        mov ecx, 10h
        jmp short copySpanSetup
    alternateSpan:
        mov esi, offset rasterSpanSetupAlternate
        mov ecx, 10h
    copySpanSetup:
        rep movsb
        mov dword ptr rasterSpanEnd, edi
    appendRasterMode:
        push ebx
        push edx
        mov ebx, eax
        shr ebx, 4
        and ebx, 0Fh
        cmp dl, 6
        jne short modeFormatReady
        add dl, byte ptr rasterFormatVariant
    modeFormatReady:
        mov edx, dword ptr [rasterModesByFormat + edx*4]
        mov esi, dword ptr [edx+ebx*4]
        mov ecx, dword ptr [edx+ebx*4+4]
        sub ecx, esi
        rep movsb
        pop edx
        pop ebx
        push eax
        and eax, 600h
        cmp eax, 600h
        pop eax
        jne short modeReady
        mov esi, offset rasterModeSuffix
        mov ecx, 3
        rep movsb
    modeReady:
        test eax, 100h
        je short spanPatched
        push edx
        mov edx, edi
        sub edx, dword ptr rasterSpanEnd
        mov ecx, edx
        neg edx
        mov dword ptr [edi+edx-4], ecx
        pop edx
        mov esi, offset rasterSpanSuffix
        mov ecx, 1
        rep movsb
    spanPatched:
        test eax, 8
        je short skipPatched
        test eax, 7
        je short skipPatched
        push edx
        mov edx, edi
        sub edx, dword ptr rasterSkipEnd
        mov ecx, edx
        neg edx
        mov dword ptr [edi+edx-4], ecx
        pop edx
    skipPatched:
        test eax, 100h
        je short appendAdvance
        mov esi, offset rasterSpanAdvance
        mov ecx, 3
        rep movsb
    appendAdvance:
        mov esi, dword ptr [rasterAdvanceByFormat + edx*4]
        mov ecx, dword ptr [rasterAdvanceByFormat + edx*4 + 4]
        sub ecx, esi
        rep movsb
        test eax, 7
        je short writeLoop
        mov esi, dword ptr [rasterSourceFinish + ebx*4]
        mov ecx, dword ptr [rasterSourceFinish + ebx*4 + 4]
        sub ecx, esi
        rep movsb
    writeLoop:
        // Emit DEC ECX followed by a short or near JNZ back to the first instruction.
        mov byte ptr [edi], 49h
        mov byte ptr [edi+1], 75h
        add edi, 3
        mov ecx, dword ptr rasterWriteCursor
        sub ecx, edi
        cmp ecx, 0FFFFFF80h
        jl short longLoop
        mov byte ptr [edi-1], cl
        jmp short finishKernel
    longLoop:
        sub ecx, 4
        mov word ptr [edi-2], 850Fh
        mov dword ptr [edi], ecx
        add edi, 4
    finishKernel:
        // Append RET and advance the shared write cursor to a four-byte boundary.
        mov byte ptr [edi], 0C3h
        add edi, 4
        and edi, 0FFFFFFFCh
        mov eax, dword ptr rasterWriteCursor
        mov dword ptr lastRasterKernel, eax
        mov dword ptr rasterWriteCursor, edi
        pop es
        popad
        mov eax, dword ptr lastRasterKernel
        ret
    }
}
#pragma optimize("", on)
