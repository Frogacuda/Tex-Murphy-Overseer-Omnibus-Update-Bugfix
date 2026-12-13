#pragma pack(1)
#if RETAIL_ROUTINE == 0x51c370
extern "C" {extern void *rasterPixels,*rasterVertices; extern float rasterSampleBias;}
extern "C" __declspec(naked) void SetRasterBuffers(void*vertices,void*pixels) {
 __asm {
        push ebp
        mov ebp,esp
        push edi
        push esi
        push ebx
        mov eax,pixels
        mov rasterPixels,eax
        mov eax,vertices
        mov rasterVertices,eax
        pop ebx
        pop esi
        pop edi
        leave
        ret
}
}
#endif

#if RETAIL_ROUTINE == 0x51c38b
extern "C" {extern void *rasterPixels,*rasterVertices; extern float rasterSampleBias;}
extern "C" __declspec(naked) void SetRasterDestination(void*pixels) {
 __asm {
        push ebp
        mov ebp,esp
        mov eax,pixels
        mov rasterPixels,eax
        leave
        ret
}
}
#endif

#if RETAIL_ROUTINE == 0x51e900
extern "C" {extern void *rasterPixels,*rasterVertices; extern float rasterSampleBias;}
extern "C" __declspec(naked) void FillRasterRect16(void*base,int x,int y,int width,int height,int pitch,unsigned short color) {
 __asm {
        push ebp
        mov ebp,esp
        push edi
        push esi
        push ebx
        mov ax,color
        shl eax,16
        mov ax,color
        mov ebx,y
        mov ecx,x
        imul ebx,pitch
        shl ecx,1
        mov edi,ebx
        add edi,ecx
        add edi,base
        mov ecx,height
        row:
        mov ebx,edi
        xor esi,esi
        // Align to a pixel pair before the doubleword fill loop.
        shr ebx,2
        mov edx,width
        mov ebx,0
        jnc alignedPixels
        mov [edi],ax
        dec edx
        inc ebx
        alignedPixels:
        shr edx,1
        rcl esi,1
        pairLoop:
        mov [edi+ebx*2],eax
        dec edx
        lea ebx,[ebx+2]
        jnz pairLoop
        test esi,esi
        jz nextRow
        mov [edi+ebx*2],ax
        nextRow:
        add edi,pitch
        dec ecx
        jnz row
        pop ebx
        pop esi
        pop edi
        leave
        ret
}
}
#endif

#if RETAIL_ROUTINE == 0x51e960
extern "C" {extern void *rasterPixels,*rasterVertices; extern float rasterSampleBias;}
extern "C" __declspec(naked) void SnapRasterVertices(float*vertices,int count) {
 __asm {
        push ebp
        mov ebp,esp
        add esp,-28
        push edi
        push esi
        push ebx
        // Round the scanline upwards, then restore the incoming x87 environment.
        fnstcw word ptr [ebp-2]
        mov ax,[ebp-2]
        and ax,0f3ffh
        or ax,0800h
        mov [ebp-4],ax
        fldcw word ptr [ebp-4]
        mov ecx,count
        mov esi,vertices
        vertex:
        fld dword ptr [esi+4]
        fsub rasterSampleBias
        fld dword ptr [esi]
        fsub rasterSampleBias
        fxch st(1)
        fst dword ptr [esi+4]
        fistp dword ptr [esi+20]
        fstp dword ptr [esi]
        add esi,32
        dec ecx
        jnz vertex
        fldcw word ptr [ebp-2]
        pop ebx
        pop esi
        pop edi
        leave
        ret
}
}
#endif

#if RETAIL_ROUTINE == 0x51c398
extern "C" unsigned short rasterOriginalCW,rasterTruncateCW;
extern "C" __declspec(naked) void BeginRasterTruncation() {
 __asm {
        wait
        fnstcw rasterOriginalCW
        mov ax,rasterOriginalCW
        and ax,0fcffh
        or ax,0c00h
        mov rasterTruncateCW,ax
        fldcw rasterTruncateCW
        ret
}
}
#endif

#if RETAIL_ROUTINE == 0x51c3ba
extern "C" unsigned short rasterOriginalCW,rasterTruncateCW;
extern "C" __declspec(naked) void RestoreRasterRounding() {
 __asm {
        fldcw rasterOriginalCW
        ret
}
}
#endif

#if RETAIL_ROUTINE == 0x51e9b0

extern "C" __declspec(naked) void TransformAndClipPoints(float*outVertices,const float*points,int count,const float*viewMatrix,const float*clipPlanes) {
 __asm {
        push ebp
        mov ebp,esp
        push edi
        push esi
        push ebx
        mov esi,points
        mov ecx,outVertices
        nextPoint:
        mov edx,viewMatrix
        // Subtract the camera origin before transforming to view space.
        fld dword ptr [esi+0]
        fsub dword ptr [edx+48]
        fld dword ptr [esi+4]
        fsub dword ptr [edx+52]
        fld dword ptr [esi+8]
        fsub dword ptr [edx+56]
        fld dword ptr [edx+0]
        fmul st,st(3)
        fld dword ptr [edx+4]
        fmul st,st(3)
        fld dword ptr [edx+8]
        fmul st,st(3)
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        fld dword ptr [edx+16]
        fmul st,st(4)
        fld dword ptr [edx+20]
        fmul st,st(4)
        fld dword ptr [edx+24]
        fmul st,st(4)
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        fld dword ptr [edx+32]
        fmul st,st(5)
        fld dword ptr [edx+36]
        fmul st,st(5)
        fld dword ptr [edx+40]
        fmul st,st(5)
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        ffree st(3)
        ffree st(4)
        ffree st(5)
        // Store the distance to each clip plane and accumulate five outcode bits.
        mov edx,clipPlanes
        fld st(2)
        fmul dword ptr [edx+0]
        fld st(2)
        fmul dword ptr [edx+4]
        fld st(2)
        fmul dword ptr [edx+8]
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        fst dword ptr [ecx+24]
        fcomp dword ptr [edx+12]
        fnstsw ax
        and eax,100h
        sar eax,8
        mov ebx,eax
        add edx,16
        fld st(2)
        fmul dword ptr [edx+0]
        fld st(2)
        fmul dword ptr [edx+4]
        fld st(2)
        fmul dword ptr [edx+8]
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        fst dword ptr [ecx+28]
        fcomp dword ptr [edx+12]
        fnstsw ax
        and eax,100h
        sar eax,7
        or ebx,eax
        add edx,16
        fld st(2)
        fmul dword ptr [edx+0]
        fld st(2)
        fmul dword ptr [edx+4]
        fld st(2)
        fmul dword ptr [edx+8]
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        fst dword ptr [ecx+32]
        fcomp dword ptr [edx+12]
        fnstsw ax
        and eax,100h
        sar eax,6
        or ebx,eax
        add edx,16
        fld st(2)
        fmul dword ptr [edx+0]
        fld st(2)
        fmul dword ptr [edx+4]
        fld st(2)
        fmul dword ptr [edx+8]
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        fst dword ptr [ecx+36]
        fcomp dword ptr [edx+12]
        fnstsw ax
        and eax,100h
        sar eax,5
        or ebx,eax
        add edx,16
        fld st(2)
        fmul dword ptr [edx+0]
        fld st(2)
        fmul dword ptr [edx+4]
        fld st(2)
        fmul dword ptr [edx+8]
        fxch st(1)
        faddp st(2),st
        faddp st(1),st
        fst dword ptr [ecx+40]
        fcomp dword ptr [edx+12]
        fnstsw ax
        and eax,100h
        sar eax,4
        or eax,ebx
        mov dword ptr [ecx+44],eax
        fstp dword ptr [ecx+8]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx]
        dec count
        jz finished
        add esi,12
        add ecx,48
        jmp nextPoint
        finished:
        pop ebx
        pop esi
        pop edi
        leave
        ret
}
}
#endif

#if RETAIL_ROUTINE == 0x51c340
// The retail runtime scans for the terminator with SCASB, then swaps bytes inward.
extern "C" __declspec(naked) char *ReverseStringInPlace(char *text) {
    __asm {
        push ebp
        mov ebp,esp
        push edi
        push esi
        mov edi,text
        mov edx,edi
        mov esi,edi
        xor eax,eax
        or ecx,-1
        repne scasb
        cmp ecx,-2
        je short finished
        dec edi
        dec edi
    exchangePair:
        cmp esi,edi
        jae short finished
        mov ah,[esi]
        mov al,[edi]
        mov [esi],al
        mov [edi],ah
        inc esi
        dec edi
        jmp short exchangePair
    finished:
        mov eax,edx
        pop esi
        pop edi
        leave
        ret
    }
}
#endif
