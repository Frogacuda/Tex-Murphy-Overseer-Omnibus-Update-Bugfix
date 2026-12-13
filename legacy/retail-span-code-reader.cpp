#pragma pack(1)
#if RETAIL_ROUTINE == 0x50d393
extern "C" unsigned spanInputEnd;
extern "C" unsigned spanBitCount;
extern "C" unsigned spanPendingBits;

// This register-based video kernel is called by the raster assembly wrappers.
extern "C" __declspec(naked) void decodeSpanCodes()
{
    __asm {
        push ebx
        push edx
        push ebp
        add ecx,esi
        mov dword ptr [spanInputEnd],ecx
        lodsd
        mov ebp,20h
        mov edx,eax
    readCode:
        xor eax,eax
        mov ecx,dword ptr [spanBitCount]
        mov ebx,dword ptr [spanPendingBits]
        cmp ebp,ecx
        jg short shiftCode
        sub ecx,ebp
        xchg ecx,ebp
        shld eax,edx,cl
        xchg ecx,ebp
        mov edx,dword ptr [esi]
        add esi,4
        mov ebp,20h
    shiftCode:
        shld eax,edx,cl
        shl edx,cl
        sub ebp,ecx
        je reloadBits
    decodeNextBit:
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je reloadBits
        cmp eax,dword ptr [ebx+4]
        jle writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je short reloadBits
        cmp eax,dword ptr [ebx+4]
        jle short writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je short reloadBits
        cmp eax,dword ptr [ebx+4]
        jle short writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je short reloadBits
        cmp eax,dword ptr [ebx+4]
        jle short writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je short reloadBits
        cmp eax,dword ptr [ebx+4]
        jle short writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je short reloadBits
        cmp eax,dword ptr [ebx+4]
        jle short writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je short reloadBits
        cmp eax,dword ptr [ebx+4]
        jle short writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        je short reloadBits
        cmp eax,dword ptr [ebx+4]
        jle short writeCode
        add ebx,0Ch
        shl edx,1
        rcl eax,1
        dec ebp
        jne decodeNextBit
    reloadBits:
        mov edx,dword ptr [esi]
        add esi,4
        mov ebp,20h
        jmp decodeNextBit
    writeCode:
        sub eax,dword ptr [ebx]
        mov ecx,dword ptr [ebx+8]
        mov ax,word ptr [ecx+eax*2]
        stosw
        cmp esi,dword ptr [spanInputEnd]
        jle readCode
        pop ebp
        pop edx
        pop ebx
        ret
    }
}
#endif
