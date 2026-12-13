#pragma pack(1)
#if RETAIL_ROUTINE == 0x50d370
extern "C" unsigned short vesaWindowIndex;
extern "C" unsigned vesaWindowOffsets;
extern "C" unsigned vesaWindowNumber;

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void selectVesaWindow()
{
    __asm {
        push eax
        push ebx
        push edx
        movzx ebx,word ptr [vesaWindowIndex]
        mov edx,dword ptr [vesaWindowOffsets]
        mov edx,dword ptr [edx+ebx*4]
        mov ebx,dword ptr [vesaWindowNumber]
        mov ax,4F05h
        int 10h
        pop edx
        pop ebx
        pop eax
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50d53a
extern "C" unsigned blockRowsLeft;
extern "C" unsigned blocksPerRow;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned vesaWindowOffsets;
extern "C" unsigned savedRasterPitch;
extern "C" unsigned blockRasterPitch;
extern "C" unsigned rasterState;
extern "C" unsigned short vesaWindowIndex;
extern "C" void selectVesaWindow();
extern "C" void skipIndexedBlocks();
extern "C" void fillIndexedBlocks();
extern "C" void drawIndexedPairBlocks();
extern "C" void drawIndexedQuadBlocks();

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void decodeIndexedBlocks()
{
    __asm {
        push ebp
        mov dword ptr [blockRowsLeft],ebx
        mov dword ptr [blocksPerRow],edx
        mov dword ptr [blocksLeftInRow],edx
        mov dword ptr [vesaWindowOffsets],ecx
        mov dword ptr [savedRasterPitch],esi
        mov dword ptr [blockRasterPitch],esi
        mov esi,eax
        xor ebx,ebx
        mov dword ptr [rasterState],ebx
        or ecx,ecx
        je short block50d579
        mov word ptr [vesaWindowIndex],bx
        call selectVesaWindow
    block50d579:
        lodsw
        cmp ax,6000h
        jb short block50d588
        call skipIndexedBlocks
        jmp short block50d5ad
    block50d588:
        cmp ax,4000h
        jae short block50d595
        call fillIndexedBlocks
        jmp short block50d5ad
    block50d595:
        cmp ax,5000h
        jae short block50d5a2
        call drawIndexedPairBlocks
        jmp short block50d5ad
    block50d5a2:
        cmp ax,6000h
        jae short block50d5b6
        call drawIndexedQuadBlocks
    block50d5ad:
        cmp dword ptr [blockRowsLeft],0
        jg short block50d579
    block50d5b6:
        mov dword ptr [vesaWindowOffsets],0
        pop ebp
        movzx eax,word ptr [vesaWindowIndex]
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50d5c9
extern "C" unsigned blockRowsLeft;
extern "C" unsigned blocksPerRow;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blockRasterPitch;

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void nextIndexedBlockRow()
{
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        push ebp
        dec dword ptr [blockRowsLeft]
        mov ecx,dword ptr [blocksPerRow]
        mov dword ptr [blocksLeftInRow],ecx
        mov ebp,dword ptr [blockRasterPitch]
        sub ebp,ecx
        shl ebp,2
        add edi,ebp
        pop ebp
        pop edx
        pop ecx
        pop ebx
        pop eax
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50d5f3
extern "C" unsigned blockRasterPitch;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blocksInRun;
extern "C" void nextIndexedBlockRow();

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void skipIndexedBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ax
        and ecx,0FFFh
        inc ecx
        mov ebp,dword ptr [blockRasterPitch]
    block50d606:
        cmp ecx,dword ptr [blocksLeftInRow]
        mov dword ptr [blocksInRun],ecx
        jge short block50d623
        sub dword ptr [blocksLeftInRow],ecx
        shl ecx,2
        add edi,ecx
        pop edx
        pop ecx
        pop ebx
        ret
    block50d623:
        mov ebx,dword ptr [blocksLeftInRow]
        shl ebx,2
        add edi,ebx
        call nextIndexedBlockRow
        shr ebx,2
        sub ecx,ebx
        jg short block50d606
        pop edx
        pop ecx
        pop ebx
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50d63e
extern "C" unsigned blocksInRun;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blockRasterPitch;
extern "C" void nextIndexedBlockRow();

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void fillIndexedBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ah
        cmp ecx,3Bh
        jl short block50d657
        sub ecx,3Bh
        mov ebx,80h
        shl ebx,cl
        mov ecx,ebx
        jmp short block50d658
    block50d657:
        inc ecx
    block50d658:
        mov dword ptr [blocksInRun],ecx
    block50d65e:
        cmp ecx,dword ptr [blocksLeftInRow]
        jl short block50d66c
        mov ecx,dword ptr [blocksLeftInRow]
    block50d66c:
        mov ebp,dword ptr [blockRasterPitch]
        shr ebp,2
        sub ebp,ecx
        shl ebp,2
        mov ah,al
        mov bx,ax
        shl eax,10h
        mov ax,bx
        mov ebx,ecx
        rep stosd
        add edi,ebp
        mov ecx,ebx
        rep stosd
        add edi,ebp
        mov ecx,ebx
        rep stosd
        add edi,ebp
        mov ecx,ebx
        rep stosd
        mov ebp,dword ptr [blockRasterPitch]
        lea ebp,[ebp+ebp*2]
        sub edi,ebp
        sub dword ptr [blocksLeftInRow],ebx
        jne short block50d6b4
        call nextIndexedBlockRow
    block50d6b4:
        sub dword ptr [blocksInRun],ebx
        mov ecx,dword ptr [blocksInRun]
        jne short block50d65e
        pop edx
        pop ecx
        pop ebx
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50daa5
extern "C" unsigned blockRowsLeft;
extern "C" unsigned blocksPerRow;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned vesaWindowOffsets;
extern "C" unsigned savedRasterPitch;
extern "C" unsigned blockRasterPitch;
extern "C" unsigned rasterState;
extern "C" unsigned short vesaWindowIndex;
extern "C" void selectVesaWindow();
extern "C" void skipColorBlocks();
extern "C" void fillColorBlocks();
extern "C" void drawColorPairBlocks();
extern "C" void drawColorQuadBlocks();

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void decodeColorBlocks()
{
    __asm {
        push ebp
        mov dword ptr [blockRowsLeft],ebx
        mov dword ptr [blocksPerRow],edx
        mov dword ptr [blocksLeftInRow],edx
        mov dword ptr [vesaWindowOffsets],ecx
        mov dword ptr [savedRasterPitch],esi
        mov dword ptr [blockRasterPitch],esi
        mov esi,eax
        xor ebx,ebx
        mov dword ptr [rasterState],ebx
        or ecx,ecx
        je short block50dae4
        mov word ptr [vesaWindowIndex],bx
        call selectVesaWindow
    block50dae4:
        lodsw
        cmp ax,6000h
        jb short block50daf3
        call skipColorBlocks
        jmp short block50db18
    block50daf3:
        cmp ax,4000h
        jae short block50db00
        call fillColorBlocks
        jmp short block50db18
    block50db00:
        cmp ax,5000h
        jae short block50db0d
        call drawColorPairBlocks
        jmp short block50db18
    block50db0d:
        cmp ax,6000h
        jae short block50db21
        call drawColorQuadBlocks
    block50db18:
        cmp dword ptr [blockRowsLeft],0
        jg short block50dae4
    block50db21:
        mov dword ptr [vesaWindowOffsets],0
        pop ebp
        movzx eax,word ptr [vesaWindowIndex]
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50db34
extern "C" unsigned blockRowsLeft;
extern "C" unsigned blocksPerRow;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blockRasterPitch;

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void nextColorBlockRow()
{
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        push ebp
        dec dword ptr [blockRowsLeft]
        mov ecx,dword ptr [blocksPerRow]
        mov dword ptr [blocksLeftInRow],ecx
        mov ebp,dword ptr [blockRasterPitch]
        sub ebp,ecx
        shl ebp,3
        add edi,ebp
        pop ebp
        pop edx
        pop ecx
        pop ebx
        pop eax
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50db5e
extern "C" unsigned blockRasterPitch;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blocksInRun;
extern "C" void nextColorBlockRow();

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void skipColorBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ax
        and ecx,0FFFh
        inc ecx
        mov ebp,dword ptr [blockRasterPitch]
    block50db71:
        cmp ecx,dword ptr [blocksLeftInRow]
        mov dword ptr [blocksInRun],ecx
        jge short block50db8e
        sub dword ptr [blocksLeftInRow],ecx
        shl ecx,3
        add edi,ecx
        pop edx
        pop ecx
        pop ebx
        ret
    block50db8e:
        mov ebx,dword ptr [blocksLeftInRow]
        shl ebx,3
        add edi,ebx
        call nextColorBlockRow
        shr ebx,3
        sub ecx,ebx
        jg short block50db71
        pop edx
        pop ecx
        pop ebx
        ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x50dba9
extern "C" unsigned rasterColorTable;
extern "C" unsigned blocksInRun;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blockRasterPitch;
extern "C" void nextColorBlockRow();

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void fillColorBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ah
        movzx eax,al
        shl eax,1
        add eax,dword ptr [rasterColorTable]
        mov ax,word ptr [eax]
        cmp ecx,3Bh
        jl short block50dbd0
        sub ecx,3Bh
        mov ebx,80h
        shl ebx,cl
        mov ecx,ebx
        jmp short block50dbd1
    block50dbd0:
        inc ecx
    block50dbd1:
        mov dword ptr [blocksInRun],ecx
    block50dbd7:
        cmp ecx,dword ptr [blocksLeftInRow]
        jl short block50dbe5
        mov ecx,dword ptr [blocksLeftInRow]
    block50dbe5:
        mov ebp,dword ptr [blockRasterPitch]
        shr ebp,2
        sub ebp,ecx
        shl ebp,2
        mov bx,ax
        shl eax,10h
        mov ax,bx
        shl ecx,1
        mov ebx,ecx
        rep stosd
        lea edi,[edi+ebp*2]
        mov ecx,ebx
        rep stosd
        lea edi,[edi+ebp*2]
        mov ecx,ebx
        rep stosd
        lea edi,[edi+ebp*2]
        mov ecx,ebx
        rep stosd
        mov ebp,dword ptr [blockRasterPitch]
        lea ebp,[ebp+ebp*2]
        shl ebp,1
        sub edi,ebp
        shr ebx,1
        sub dword ptr [blocksLeftInRow],ebx
        jne short block50dc34
        call nextColorBlockRow
    block50dc34:
        sub dword ptr [blocksInRun],ebx
        mov ecx,dword ptr [blocksInRun]
        jne short block50dbd7
        pop edx
        pop ecx
        pop ebx
        ret
    }
}
#endif

