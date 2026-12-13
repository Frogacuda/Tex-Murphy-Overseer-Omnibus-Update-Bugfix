#pragma pack(1)
#if RETAIL_ROUTINE == 0x4b5eac
extern "C" unsigned char* rasterWriteCursor;
extern "C" unsigned char prepareSpanFragment[];
extern "C" unsigned char* rasterSetupEnd;
extern "C" unsigned char prepareBlendFragment[];
extern "C" unsigned char* rasterBlendEnd;
extern "C" unsigned char preparePairsFragment[];
extern "C" unsigned char* rasterLoopStart;
extern "C" unsigned char prepareDepthFragment[];
extern "C" unsigned char readDepthFragment[];
extern "C" unsigned char skipDepthFragment[];
extern "C" unsigned char advanceDepthFragment[];
extern "C" unsigned rasterDispatch550b48[];
extern "C" unsigned rasterDispatch550b4c[];
extern "C" unsigned char rasterFormatVariant;
extern "C" unsigned rasterDispatch5507d4[];
extern "C" unsigned rasterDispatch550948[];
extern "C" unsigned rasterDispatch55094c[];
extern "C" unsigned rasterDispatch550b64[];
extern "C" unsigned rasterDispatch550b68[];
extern "C" unsigned rasterDispatch5507f4[];
extern "C" unsigned rasterDispatch550830[];
extern "C" unsigned rasterDispatch550834[];
extern "C" unsigned char finishModeFragment[];
extern "C" unsigned char finishColorFragment[];
extern "C" unsigned char finishDepthFragment[];
extern "C" unsigned char advanceModeFragment[];
extern "C" unsigned char advanceColorFragment[];
extern "C" unsigned char advancePixelFragment[];
extern "C" unsigned char finishBlendFragment[];
extern "C" unsigned char finishSpanFragment[];
extern "C" unsigned char* lastRasterKernel;
// EAX holds the raster mode. Copy the selected raster fragments, resolve their branch
// displacements, align the next write position, and return the completed span loop.
extern "C" __declspec(naked) void BuildSpanRasterKernel(){
    __asm {
        pushad 
        push es
        mov bx,ds
        // Unprefixed MOV ES,BX, as in BuildRasterKernel.
        _emit 0x8e
        _emit 0xc3
        mov edi,dword ptr rasterWriteCursor
        mov edx,eax
        shr edx,0Bh
        test eax,400h
        je short stage5EFC
        test eax,7
        je short stage5EFC
        mov esi,offset prepareSpanFragment
        mov ecx,51h
        rep movsb
        mov dword ptr rasterSetupEnd,edi
        mov esi,offset prepareBlendFragment
        mov ecx,9
        rep movsb
        mov dword ptr rasterBlendEnd,edi
        mov esi,offset preparePairsFragment
        mov ecx,66h
        rep movsb
    stage5EFC:
        mov dword ptr rasterLoopStart,edi
        push edi
        test eax,500h
        je short stage5F36
        mov esi,offset prepareDepthFragment
        mov ecx,5
        rep movsb
        test eax,100h
        je short stage5F36
        mov esi,offset readDepthFragment
        mov ecx,9
        rep movsb
        push edi
        mov esi,offset skipDepthFragment
        mov ecx,3
        rep movsb
    stage5F36:
        mov ebx,eax
        and ebx,7
        dec ebx
        test eax,400h
        je short stage5F68
        test eax,7
        je short stage5F68
        mov esi,offset advanceDepthFragment
        mov ecx,0Dh
        rep movsb
        mov esi,dword ptr rasterDispatch550b48[ebx*4]
        mov ecx,dword ptr rasterDispatch550b4c[ebx*4]
        sub ecx,esi
        rep movsb
    stage5F68:
        cmp ebx,edx
        je short stage5F8B
        push edx
        cmp dl,6
        jne short stage5F78
        add dl,byte ptr rasterFormatVariant
    stage5F78:
        mov edx,dword ptr rasterDispatch5507d4[edx*4]
        mov esi,dword ptr [edx+ebx*4]
        mov ecx,dword ptr [edx+ebx*4+4]
        sub ecx,esi
        rep movsb
        pop edx
    stage5F8B:
        test eax,8
        je short stage5FAB
        test eax,7
        je short stage5FAB
        mov esi,dword ptr rasterDispatch550948[edx*4]
        mov ecx,dword ptr rasterDispatch55094c[edx*4]
        sub ecx,esi
        rep movsb
    stage5FAB:
        test eax,200h
        je short stage5FDC
        cmp dl,6
        jne short stage5FBD
        add dl,byte ptr rasterFormatVariant
    stage5FBD:
        mov esi,dword ptr rasterDispatch550b64[edx*4]
        mov ecx,dword ptr rasterDispatch550b68[edx*4]
        sub ecx,esi
        push ecx
        rep movsb
        pop ecx
        cmp dl,6
        jb short stage5FDC
        sub dl,byte ptr rasterFormatVariant
    stage5FDC:
        push ebx
        push edx
        push ecx
        mov ebx,eax
        shr ebx,4
        and ebx,0Fh
        cmp dl,6
        jne short stage5FF2
        add dl,byte ptr rasterFormatVariant
    stage5FF2:
        mov edx,dword ptr rasterDispatch5507f4[edx*4]
        mov esi,dword ptr [edx+ebx*4]
        mov ecx,dword ptr [edx+ebx*4+4]
        sub ecx,esi
        push ecx
        rep movsb
        pop ecx
        pop edx
        add ecx,edx
        pop edx
        pop ebx
        test eax,8
        je short stage6023
        test eax,7
        je short stage6023
        push edx
        lea edx,[ecx+4]
        neg edx
        mov dword ptr [edi+edx],ecx
        pop edx
    stage6023:
        test eax,100h
        je short stage6032
        pop esi
        mov ecx,edi
        sub ecx,esi
        mov dword ptr [esi-4],ecx
    stage6032:
        mov esi,dword ptr rasterDispatch550830[edx*4]
        mov ecx,dword ptr rasterDispatch550834[edx*4]
        sub ecx,esi
        rep movsb
        test eax,100h
        je short stage6057
        mov esi,offset finishModeFragment
        mov ecx,3
        rep movsb
    stage6057:
        test eax,500h
        je short stage606A
        mov esi,offset finishColorFragment
        mov ecx,5
        rep movsb
    stage606A:
        test eax,400h
        je short stage6084
        test eax,7
        je short stage6084
        mov esi,offset finishDepthFragment
        mov ecx,16h
        rep movsb
    stage6084:
        test eax,200h
        je short stage6097
        mov esi,offset advanceModeFragment
        mov ecx,6
        rep movsb
    stage6097:
        add edi,3
        pop ecx
        sub ecx,edi
        cmp ecx,0FFFFFF80h
        jl short stage60AF
        mov byte ptr [edi-3],49h
        mov byte ptr [edi-2],75h
        mov byte ptr [edi-1],cl
        jmp short stage60C1
    stage60AF:
        sub ecx,4
        mov byte ptr [edi-3],49h
        mov word ptr [edi-2],850Fh
        mov dword ptr [edi],ecx
        add edi,4
    stage60C1:
        test eax,400h
        je short stage6111
        test eax,7
        je short stage6111
        mov esi,offset advanceColorFragment
        mov ecx,0Ch
        rep movsb
        mov ecx,44h
        mov dword ptr [edi-4],ecx
        mov esi,offset advancePixelFragment
        mov ecx,36h
        rep movsb
        mov ecx,dword ptr rasterSetupEnd
        sub ecx,edi
        mov dword ptr [edi-4],ecx
        mov esi,offset finishBlendFragment
        mov ecx,0Eh
        rep movsb
        mov ecx,dword ptr rasterSetupEnd
        sub ecx,edi
        mov dword ptr [edi-4],ecx
    stage6111:
        mov byte ptr [edi],0C3h
        inc edi
        test eax,400h
        je short stage6147
        test eax,7
        je short stage6147
        mov ecx,edi
        mov esi,dword ptr rasterBlendEnd
        sub ecx,esi
        mov dword ptr [esi-4],ecx
        mov esi,offset finishSpanFragment
        mov ecx,79h
        rep movsb
        mov ecx,dword ptr rasterLoopStart
        sub ecx,edi
        mov dword ptr [edi-4],ecx
    stage6147:
        add edi,4
        and edi,0FFFFFFFCh
        mov eax,dword ptr rasterWriteCursor
        mov dword ptr lastRasterKernel,eax
        mov dword ptr rasterWriteCursor,edi
        pop es
        popad 
        mov eax,dword ptr lastRasterKernel
        ret 
    }
}
#endif
