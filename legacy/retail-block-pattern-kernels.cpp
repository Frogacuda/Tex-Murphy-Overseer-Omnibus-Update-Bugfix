#pragma pack(1)
#if RETAIL_ROUTINE == 0x50d6f8
extern "C" unsigned blockRasterPitch;
extern "C" unsigned blocksInRun;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blocksInChunk;
extern "C" void nextIndexedBlockRow();

// The low four bits select a pixel pattern. The pattern code returns through a register.
extern "C" __declspec(naked) void drawIndexedPairBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ax
        and ecx,0FFFh
        inc ecx
        mov ebp,dword ptr [blockRasterPitch]
        mov dword ptr [blocksInRun],ecx
    block50d711:
        cmp ecx,dword ptr [blocksLeftInRow]
        jl short block50d71f
        mov ecx,dword ptr [blocksLeftInRow]
    block50d71f:
        mov dword ptr [blocksInChunk],ecx
        sub dword ptr [blocksLeftInRow],ecx
        sub dword ptr [blocksInRun],ecx
    block50d731:
        lodsw
        movzx ebx,ax
        lodsw
        mov dx,ax
        shl edx,10h
        mov dx,ax
        mov ecx,offset pattern50d756
        shrd eax,ebx,1Ch
        and eax,0F0h
        add eax,offset pattern50d7e0
        jmp eax
    pattern50d756:
        mov dword ptr [edi],eax
        mov ecx,offset pattern50d76b
        mov eax,ebx
        and eax,0F0h
        add eax,offset pattern50d7e0
        jmp eax
    pattern50d76b:
        mov dword ptr [edi+ebp],eax
        add edi,ebp
        mov ecx,offset pattern50d785
        shld eax,ebx,1Ch
        and eax,0F0h
        add eax,offset pattern50d7e0
        jmp eax
    pattern50d785:
        mov dword ptr [edi+ebp],eax
        mov ecx,offset pattern50d79d
        shld eax,ebx,18h
        and eax,0F0h
        add eax,offset pattern50d7e0
        jmp eax
    pattern50d79d:
        mov dword ptr [edi+ebp*2],eax
        sub edi,ebp
        add edi,4
        dec dword ptr [blocksInChunk]
        jne short block50d731
        mov ebx,dword ptr [blocksLeftInRow]
        or ebx,ebx
        jne short block50d7c2
        call nextIndexedBlockRow
        mov ebp,dword ptr [blockRasterPitch]
    block50d7c2:
        mov ecx,dword ptr [blocksInRun]
        or ecx,ecx
        jne block50d711
        pop edx
        pop ecx
        pop ebx
        ret
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
    pattern50d7e0:
        mov eax,edx
        mov ah,dl
        rol eax,10h
        mov ah,dl
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        mov ah,dl
        rol eax,8
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        mov ah,dl
        ror eax,10h
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        ror ax,8
        rol eax,8
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        rol eax,8
        mov al,dl
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        ror eax,8
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        ror eax,8
        mov ax,dx
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        mov eax,edx
        mov al,dh
        rol eax,8
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        mov ah,dl
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        mov eax,edx
        ror ax,8
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        mov eax,edx
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        mov eax,edx
        mov al,dh
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        mov eax,edx
        ror ax,8
        ror eax,8
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        mov al,dh
        ror eax,8
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        mov al,dh
        rol eax,10h
        jmp ecx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        mov eax,edx
        mov al,dh
        rol eax,10h
        mov al,dh
        jmp ecx
    }
}
#endif

#if RETAIL_ROUTINE == 0x50d8db
extern "C" unsigned blockRasterPitch;
extern "C" unsigned blocksInRun;
extern "C" unsigned blocksLeftInRow;
extern "C" void nextIndexedBlockRow();

// The low four bits select a pixel pattern. The pattern code returns through a register.
extern "C" __declspec(naked) void drawIndexedQuadBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ax
        and ecx,0FFFh
        inc ecx
        mov ebp,dword ptr [blockRasterPitch]
        mov dword ptr [blocksInRun],ecx
    block50d8f4:
        cmp ecx,dword ptr [blocksLeftInRow]
        jl short block50d902
        mov ecx,dword ptr [blocksLeftInRow]
    block50d902:
        sub dword ptr [blocksLeftInRow],ecx
        sub dword ptr [blocksInRun],ecx
    block50d90e:
        lodsw
        movzx ebx,ax
        mov edx,offset pattern50d928
        shrd eax,ebx,1Ch
        and eax,0F0h
        add eax,offset pattern50d9b0
        jmp eax
    pattern50d928:
        add edi,ebp
        mov edx,offset pattern50d93d
        mov eax,ebx
        and eax,0F0h
        add eax,offset pattern50d9b0
        jmp eax
    pattern50d93d:
        add edi,ebp
        mov edx,offset pattern50d954
        shld eax,ebx,1Ch
        and eax,0F0h
        add eax,offset pattern50d9b0
        jmp eax
    pattern50d954:
        add edi,ebp
        mov edx,offset pattern50d96b
        shld eax,ebx,18h
        and eax,0F0h
        add eax,offset pattern50d9b0
        jmp eax
    pattern50d96b:
        sub edi,ebp
        sub edi,ebp
        sub edi,ebp
        add edi,4
        inc esi
        and esi,0FFFFFFFEh
        loop block50d90e
        mov ebx,dword ptr [blocksLeftInRow]
        or ebx,ebx
        jne short block50d98f
        call nextIndexedBlockRow
        mov ebp,dword ptr [blockRasterPitch]
    block50d98f:
        mov ecx,dword ptr [blocksInRun]
        or ecx,ecx
        jne block50d8f4
        pop edx
        pop ecx
        pop ebx
        ret
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
    pattern50d9b0:
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsb
        mov byte ptr [edi],al
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        lodsb
        mov byte ptr [edi+1],al
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsw
        mov word ptr [edi],ax
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        lodsb
        mov byte ptr [edi+2],al
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsw
        mov byte ptr [edi],al
        mov byte ptr [edi+2],ah
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        lodsw
        mov word ptr [edi+1],ax
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsw
        mov word ptr [edi],ax
        lodsb
        mov byte ptr [edi+2],al
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        lodsb
        mov byte ptr [edi+3],al
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsw
        mov byte ptr [edi],al
        mov byte ptr [edi+3],ah
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        lodsw
        mov byte ptr [edi+1],al
        mov byte ptr [edi+3],ah
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsw
        mov word ptr [edi],ax
        lodsb
        mov byte ptr [edi+3],al
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        lodsw
        mov word ptr [edi+2],ax
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsb
        mov byte ptr [edi],al
        lodsw
        mov word ptr [edi+2],ax
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        nop
        lodsw
        mov word ptr [edi+1],ax
        lodsb
        mov byte ptr [edi+3],al
        jmp edx
        xchg ebx,ebx
        xchg ebx,ebx
        lodsd
        mov dword ptr [edi],eax
        jmp edx
    }
}
#endif

#if RETAIL_ROUTINE == 0x50dc46
extern "C" unsigned blockRasterPitch;
extern "C" unsigned blocksInRun;
extern "C" unsigned blocksLeftInRow;
extern "C" unsigned blocksInChunk;
extern "C" unsigned rasterColorTable;
extern "C" void* colorPairPatterns[16];
extern "C" void nextColorBlockRow();

// The low four bits select a pixel pattern. The pattern code returns through a register.
extern "C" __declspec(naked) void drawColorPairBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ax
        and ecx,0FFFh
        inc ecx
        mov ebp,dword ptr [blockRasterPitch]
        shl ebp,1
        mov dword ptr [blocksInRun],ecx
    block50dc61:
        cmp ecx,dword ptr [blocksLeftInRow]
        jl short block50dc6f
        mov ecx,dword ptr [blocksLeftInRow]
    block50dc6f:
        mov dword ptr [blocksInChunk],ecx
        sub dword ptr [blocksLeftInRow],ecx
        sub dword ptr [blocksInRun],ecx
    block50dc81:
        lodsw
        movzx ebx,ax
        lodsw
        movzx ecx,ah
        shl ecx,1
        add ecx,dword ptr [rasterColorTable]
        mov dx,word ptr [ecx]
        movzx ecx,al
        shl edx,10h
        shl ecx,1
        add ecx,dword ptr [rasterColorTable]
        mov dx,word ptr [ecx]
        mov eax,edx
        mov ecx,offset pattern50dcba
        mov edx,ebx
        and edx,0Fh
        jmp dword ptr [colorPairPatterns][edx*4]
    pattern50dcba:
        add edi,ebp
        sub edi,8
        mov ecx,offset pattern50dcd3
        mov edx,ebx
        shr edx,4
        and edx,0Fh
        jmp dword ptr [colorPairPatterns][edx*4]
    pattern50dcd3:
        add edi,ebp
        sub edi,8
        mov ecx,offset pattern50dcec
        mov edx,ebx
        shr edx,8
        and edx,0Fh
        jmp dword ptr [colorPairPatterns][edx*4]
    pattern50dcec:
        add edi,ebp
        sub edi,8
        mov ecx,offset pattern50dd05
        mov edx,ebx
        shr edx,0Ch
        and edx,0Fh
        jmp dword ptr [colorPairPatterns][edx*4]
    pattern50dd05:
        sub edi,ebp
        sub edi,ebp
        sub edi,ebp
        dec dword ptr [blocksInChunk]
        jne block50dc81
        mov ebx,dword ptr [blocksLeftInRow]
        or ebx,ebx
        jne short block50dd2e
        call nextColorBlockRow
        mov ebp,dword ptr [blockRasterPitch]
        shl ebp,1
    block50dd2e:
        mov ecx,dword ptr [blocksInRun]
        or ecx,ecx
        jne block50dc61
        pop edx
        pop ecx
        pop ebx
        ret
        stosw
        stosw
        stosw
        stosw
        jmp ecx
        stosw
        stosw
        stosd
        jmp ecx
        stosw
        stosd
        stosw
        jmp ecx
        stosw
        stosd
        ror eax,10h
        stosw
        ror eax,10h
        jmp ecx
        stosd
        stosw
        stosw
        jmp ecx
        stosd
        stosd
        jmp ecx
        stosd
        ror eax,10h
        stosd
        ror eax,10h
        jmp ecx
        stosd
        ror eax,10h
        stosw
        stosw
        ror eax,10h
        jmp ecx
        ror eax,10h
        stosd
        ror eax,10h
        stosw
        stosw
        jmp ecx
        ror eax,10h
        stosd
        ror eax,10h
        stosd
        jmp ecx
        ror eax,10h
        stosd
        stosd
        ror eax,10h
        jmp ecx
        ror eax,10h
        stosd
        stosw
        stosw
        ror eax,10h
        jmp ecx
        ror eax,10h
        stosw
        stosd
        ror eax,10h
        stosw
        jmp ecx
        ror eax,10h
        stosw
        stosd
        stosw
        ror eax,10h
        jmp ecx
        ror eax,10h
        stosw
        stosw
        stosd
        ror eax,10h
        jmp ecx
        ror eax,10h
        stosw
        stosw
        stosw
        stosw
        ror eax,10h
        jmp ecx
    }
}
#endif

#if RETAIL_ROUTINE == 0x50ddec
extern "C" unsigned blockRasterPitch;
extern "C" unsigned blocksInRun;
extern "C" unsigned blocksLeftInRow;
extern "C" void* colorQuadPatterns[16];
extern "C" void nextColorBlockRow();
extern "C" unsigned rasterColorTable;

// The low four bits select a pixel pattern. The pattern code returns through a register.
extern "C" __declspec(naked) void drawColorQuadBlocks()
{
    __asm {
        push ebx
        push ecx
        push edx
        movzx ecx,ax
        and ecx,0FFFh
        inc ecx
        mov ebp,dword ptr [blockRasterPitch]
        shl ebp,1
        mov dword ptr [blocksInRun],ecx
    block50de07:
        cmp ecx,dword ptr [blocksLeftInRow]
        jl short block50de15
        mov ecx,dword ptr [blocksLeftInRow]
    block50de15:
        sub dword ptr [blocksLeftInRow],ecx
        sub dword ptr [blocksInRun],ecx
    block50de21:
        push ecx
        lodsw
        movzx ebx,ax
        xor eax,eax
        mov edx,offset pattern50de3a
        mov ecx,ebx
        and ecx,0Fh
        jmp dword ptr [colorQuadPatterns][ecx*4]
    pattern50de3a:
        add edi,ebp
        mov edx,offset pattern50de50
        mov ecx,ebx
        shr ecx,4
        and ecx,0Fh
        jmp dword ptr [colorQuadPatterns][ecx*4]
    pattern50de50:
        add edi,ebp
        mov edx,offset pattern50de66
        mov ecx,ebx
        shr ecx,8
        and ecx,0Fh
        jmp dword ptr [colorQuadPatterns][ecx*4]
    pattern50de66:
        add edi,ebp
        mov edx,offset pattern50de7c
        mov ecx,ebx
        shr ecx,0Ch
        and ecx,0Fh
        jmp dword ptr [colorQuadPatterns][ecx*4]
    pattern50de7c:
        sub edi,ebp
        sub edi,ebp
        sub edi,ebp
        add edi,8
        inc esi
        and esi,0FFFFFFFEh
        pop ecx
        loop block50de21
        mov ebx,dword ptr [blocksLeftInRow]
        or ebx,ebx
        jne short block50dea3
        call nextColorBlockRow
        mov ebp,dword ptr [blockRasterPitch]
        shl ebp,1
    block50dea3:
        mov ecx,dword ptr [blocksInRun]
        or ecx,ecx
        jne block50de07
        pop edx
        pop ecx
        pop ebx
        ret
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        pop ebx
        jmp edx
        lodsb
        push ebx
        mov ebx,dword ptr [rasterColorTable]
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+2],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+4],cx
        lodsb
        mov cx,word ptr [ebx+eax*2]
        mov word ptr [edi+6],cx
        pop ebx
        jmp edx
    }
}
#endif
