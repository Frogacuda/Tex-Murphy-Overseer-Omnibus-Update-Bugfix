#pragma pack(1)
#if RETAIL_ROUTINE == 0x4b4f30

extern "C" unsigned packRgb555(unsigned rgb)
{
    __asm {
        push eax
        mov eax,rgb
        shr eax,3
        shl al,3
        shl ax,3
        shr eax,5
        shr ax,1
        mov rgb,eax
        pop eax
    }
    return rgb;
}

#endif

#if RETAIL_ROUTINE == 0x4b4f60

extern "C" unsigned packRgb565(unsigned rgb)
{
    __asm {
        push eax
        mov eax,rgb
        shr eax,3
        shl al,2
        shl ax,3
        shr eax,5
        mov rgb,eax
        pop eax
    }
    return rgb;
}

#endif

#if RETAIL_ROUTINE == 0x4b4f90

extern "C" unsigned reverseRgb24(unsigned rgb)
{
    __asm {
        push eax
        mov eax,rgb
        ror ax,8
        ror eax,16
        ror ax,8
        shr eax,8
        mov rgb,eax
        pop eax
    }
    return rgb;
}

#endif

#if RETAIL_ROUTINE == 0x4b81d0

extern "C" unsigned readPackedBit(const unsigned* bits, unsigned index)
{
    __asm {
        mov eax,bits
        mov edx,index
        bt dword ptr [eax],edx
        rcr eax,1
        shr eax,31
        mov index,eax
    }
    return index;
}

#endif

#if RETAIL_ROUTINE == 0x4e9a80
struct BitReader { unsigned shiftPairLeft(unsigned value, unsigned other, unsigned count); };
unsigned BitReader::shiftPairLeft(unsigned value, unsigned other, unsigned count)
{
    __asm {
        push eax
        push edx
        push ecx
        mov eax,value
        mov edx,other
        mov ecx,count
        shld eax,edx,cl
        mov value,eax
        pop ecx
        pop edx
        pop eax
    }
    return value;
}
#endif

#if RETAIL_ROUTINE == 0x4e9ab0
struct BitReader { unsigned shiftPairRight(unsigned value, unsigned other, unsigned count); };
unsigned BitReader::shiftPairRight(unsigned value, unsigned other, unsigned count)
{
    __asm {
        push eax
        push edx
        push ecx
        mov eax,value
        mov edx,other
        mov ecx,count
        shrd eax,edx,cl
        mov value,eax
        pop ecx
        pop edx
        pop eax
    }
    return value;
}
#endif

#if RETAIL_ROUTINE == 0x50c84f
extern "C" void submitRasterSpanKernel();
extern "C" void submitRasterSpan(unsigned p1, unsigned p2, unsigned p3, unsigned p4, unsigned p5, unsigned p6)
{
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        push esi
        push edi
        mov eax,p1
        mov ebx,p3
        mov ecx,p4
        mov edx,p2
        mov esi,p5
        mov edi,p6
        call submitRasterSpanKernel
        pop edi
        pop esi
        pop edx
        pop ecx
        pop ebx
        pop eax
    }
    return;
}

#endif

#if RETAIL_ROUTINE == 0x50c882
extern "C" void submitRasterSpanWithModeKernel();
extern "C" unsigned spanMode;
extern "C" void submitRasterSpanWithMode(unsigned p1, unsigned p2, unsigned p3, unsigned p4, unsigned p5, unsigned p6, unsigned p7)
{
    spanMode = p7;
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        push esi
        push edi
        mov eax,p1
        mov ebx,p3
        mov ecx,p4
        mov edx,p2
        mov esi,p5
        mov edi,p6
        call submitRasterSpanWithModeKernel
        pop edi
        pop esi
        pop edx
        pop ecx
        pop ebx
        pop eax
    }
    return;
}

#endif

#if RETAIL_ROUTINE == 0x493271
struct PuzzleState106 { unsigned char data[106]; };
struct Puzzle106 {
    char prefix[0x1b5];
    PuzzleState106* storage;
    char gap[912];
    PuzzleState106 current;
    void beginLoad();
    void loadJigsawState();
};
void Puzzle106::loadJigsawState()
{
    beginLoad();
    current = *storage;
}
#endif

#if RETAIL_ROUTINE == 0x4932aa
struct PuzzleState106 { unsigned char data[106]; };
struct Puzzle106 {
    char prefix[0x1b5];
    PuzzleState106* storage;
    char gap[912];
    PuzzleState106 current;
    void beginSave();
    void saveJigsawState();
};
void Puzzle106::saveJigsawState()
{
    beginSave();
    *storage = current;
}
#endif

#if RETAIL_ROUTINE == 0x474b2f
struct PuzzleState6 { unsigned char data[6]; };
struct Puzzle6 {
    char prefix[0x1b5];
    PuzzleState6* storage;
    char gap[802];
    PuzzleState6 current;
    void beginLoad();
    void loadPuzzleState();
};
void Puzzle6::loadPuzzleState()
{
    beginLoad();
    current = *storage;
}
#endif

#if RETAIL_ROUTINE == 0x474b6b
struct PuzzleState6 { unsigned char data[6]; };
struct Puzzle6 {
    char prefix[0x1b5];
    PuzzleState6* storage;
    char gap[802];
    PuzzleState6 current;
    void beginSave();
    void savePuzzleState();
};
void Puzzle6::savePuzzleState()
{
    beginSave();
    *storage = current;
}
#endif
