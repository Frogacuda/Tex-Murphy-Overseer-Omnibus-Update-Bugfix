; Perspective texture mapper for indexed textures and a 16-bit framebuffer.
; Four entry points select the edge convention and transparent-index behavior.
.386
.387
.model flat
option casemap:none
EXTERN rasterVertices:BYTE
EXTERN texturePalette:BYTE
EXTERN texturePixels:BYTE
EXTERN texturePitch:BYTE
EXTERN blockScale:BYTE
EXTERN blockDeltaW:BYTE
EXTERN blockDeltaU:BYTE
EXTERN blockDeltaV:BYTE
EXTERN spanOriginW:BYTE
EXTERN spanOriginU:BYTE
EXTERN spanOriginV:BYTE
EXTERN destinationPitch:BYTE
EXTERN rasterPixels:BYTE
EXTERN destinationRow:BYTE
EXTERN edgeRoundingBias:BYTE
EXTERN spanLeft:BYTE
EXTERN spanRight:BYTE
EXTERN spanWidth:BYTE
EXTERN spanBlocks:BYTE
EXTERN spanDeltaV:BYTE
EXTERN spanDeltaU:BYTE
EXTERN spanRemainder:BYTE
EXTERN texcoordScale:BYTE
EXTERN textureU:BYTE
EXTERN textureV:BYTE
EXTERN texstepScale:BYTE
EXTERN stepU:BYTE
EXTERN stepV:BYTE
EXTERN vStepFraction:BYTE
EXTERN uStepFraction:BYTE
EXTERN texelCarrySteps:BYTE
EXTERN texelRowStep:BYTE
EXTERN tailScale:BYTE
IFDEF BUILD_DrawOpaqueTextureSpans
rasterProc TEXTEQU <DrawOpaqueTextureSpans>
alternateMode = 0
maskedMode = 0
ENDIF
IFDEF BUILD_DrawMaskedTextureSpans
rasterProc TEXTEQU <DrawMaskedTextureSpans>
alternateMode = 0
maskedMode = 1
ENDIF
IFDEF BUILD_DrawOpaqueTextureSpansAlternate
rasterProc TEXTEQU <DrawOpaqueTextureSpansAlternate>
alternateMode = 1
maskedMode = 0
ENDIF
IFDEF BUILD_DrawMaskedTextureSpansAlternate
rasterProc TEXTEQU <DrawMaskedTextureSpansAlternate>
alternateMode = 1
maskedMode = 1
ENDIF
.code
PUBLIC rasterProc
rasterProc PROC
    push ebp
    mov ebp,esp
    push edi
    push esi
    push ebx
    mov ebx,dword ptr [ebp+8]
    mov eax,dword ptr [ebx+40h]
    shl eax,5
    add eax,dword ptr [rasterVertices]
    mov edx,dword ptr [eax+4]
    mov ecx,dword ptr [eax]
    mov dword ptr [texturePalette],edx
    mov dword ptr [texturePixels],ecx
    mov edx,dword ptr [eax+8]
    mov dword ptr [texturePitch],edx
    fld dword ptr [ebx]
    fmul dword ptr [blockScale]
    fld dword ptr [ebx+14h]
    fmul dword ptr [blockScale]
    fld dword ptr [ebx+18h]
    fmul dword ptr [blockScale]
    fxch st(2)
    fstp dword ptr [blockDeltaW]
    fstp dword ptr [blockDeltaU]
    fstp dword ptr [blockDeltaV]
    mov eax,dword ptr [ebx]
    mov ecx,dword ptr [ebx+14h]
    mov edx,dword ptr [ebx+18h]
    mov dword ptr [spanOriginW],eax
    mov dword ptr [spanOriginU],ecx
    mov dword ptr [spanOriginV],edx
    mov eax,dword ptr [ebx+1Ch]
    imul eax,dword ptr [destinationPitch]
    add eax,dword ptr [rasterPixels]
    mov dword ptr [destinationRow],eax
IF alternateMode
    mov eax,dword ptr [ebx+1Ch]
    test eax,1
    je short spanBranch1
    mov ecx,1
    jmp near ptr spanBranch2
spanBranch1:
ELSE
IF maskedMode
spanBranch39:
ELSE
spanBranch8:
ENDIF
ENDIF
    mov ebx,dword ptr [ebp+8]
    fld dword ptr [ebx+8]
    mov eax,dword ptr [ebx+8]
    and eax,80000000h
    shr eax,1Dh
    fadd dword ptr [eax+edgeRoundingBias]
    fistp dword ptr [spanLeft]
    fild dword ptr [spanLeft]
    fsub dword ptr [ebx+8]
    fld dword ptr [ebx+0Ch]
    mov eax,dword ptr [ebx+0Ch]
    and eax,80000000h
    shr eax,1Dh
    fadd dword ptr [eax+edgeRoundingBias]
    fistp dword ptr [spanRight]
    mov eax,dword ptr [spanRight]
    sub eax,dword ptr [spanLeft]
IF alternateMode
    jle near ptr spanBranch3
ELSE
    jle near ptr spanBranch1
ENDIF
    mov dword ptr [spanWidth],eax
    fld st(0)
    fmul dword ptr [spanOriginW]
    fld st(1)
    fmul dword ptr [spanOriginU]
    fxch st(2)
    fmul dword ptr [spanOriginV]
    fxch st(1)
    fadd dword ptr [ebx+4]
    fxch st(2)
    fadd dword ptr [ebx+24h]
    fxch st(1)
    fadd dword ptr [ebx+28h]
    fxch st(2)
    fld1
    fdiv st,st(1)
    mov ecx,dword ptr [spanWidth]
    mov edx,dword ptr [spanWidth]
    shr ecx,4
    and edx,0Fh
IF alternateMode
    jne short spanBranch4
ELSE
    jne short spanBranch2
ENDIF
    mov edx,dword ptr [spanBlocks]
    dec ecx
IF alternateMode
spanBranch4:
ELSE
spanBranch2:
ENDIF
    mov dword ptr [spanDeltaV],edx
    dec edx
    mov dword ptr [spanDeltaU],ecx
    mov dword ptr [spanRemainder],edx
    mov eax,dword ptr [spanLeft]
    mov edi,dword ptr [destinationRow]
    shl eax,1
    add edi,eax
    fld st(0)
    fmul st,st(4)
    fxch st(1)
    fmul st,st(3)
    fstp st(5)
    fstp st(5)
IF alternateMode
IF maskedMode
spanBranch22:
ELSE
spanBranch6:
ENDIF
ELSE
IF maskedMode
spanBranch20:
ELSE
spanBranch4:
ENDIF
ENDIF
    dec dword ptr [spanDeltaU]
IF alternateMode
    jl near ptr spanBranch5
ELSE
    jl near ptr spanBranch3
ENDIF
    fadd dword ptr [blockDeltaW]
    fxch st(1)
    fadd dword ptr [blockDeltaU]
    fxch st(2)
    fadd dword ptr [blockDeltaV]
    fld1
    fdiv st,st(2)
    fld st(0)
    fmul st,st(2)
    fxch st(1)
    fmul st,st(4)
    fld st(5)
    fmul dword ptr [texcoordScale]
    fistp dword ptr [textureU]
    fld st(6)
    fmul dword ptr [texcoordScale]
    fistp dword ptr [textureV]
    fsubr st(5),st
    fxch st(1)
    fsubr st(6),st
    fxch st(6)
    fmul dword ptr [texstepScale]
    fistp dword ptr [stepU]
    fxch st(4)
    fmul dword ptr [texstepScale]
    fistp dword ptr [stepV]
    mov eax,dword ptr [stepU]
    mov ebx,eax
    sar eax,10h
    shl ebx,10h
    mov dword ptr [vStepFraction],ebx
    mov ebx,dword ptr [stepV]
    mov ecx,ebx
    sar ebx,10h
    shl ecx,10h
    mov dword ptr [uStepFraction],ecx
    imul eax,dword ptr [texturePitch]
    add eax,ebx
    mov dword ptr [texelCarrySteps],eax
    add eax,dword ptr [texturePitch]
    mov dword ptr [texelRowStep],eax
    mov esi,dword ptr [textureU]
    mov eax,dword ptr [textureV]
    mov ebx,esi
    mov ecx,eax
    sar eax,10h
    mov edx,dword ptr [texturePalette]
    sar esi,10h
    imul eax,dword ptr [texturePitch]
    shl ebx,10h
    add esi,eax
    shl ecx,10h
    add esi,dword ptr [texturePixels]
    mov al,byte ptr [edi]
    push ebp
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch6
ELSE
    je short spanBranch4
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF alternateMode
spanBranch6:
ELSE
spanBranch4:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
    sbb ebp,ebp
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode
    mov eax,0
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch7
ELSE
    je short spanBranch5
ENDIF
ENDIF
    mov eax,dword ptr [edx+eax*2]
IF maskedMode
    mov word ptr [edi+2],ax
IF alternateMode
spanBranch7:
ELSE
spanBranch5:
ENDIF
ELSE
    mov word ptr [edi],ax
    mov eax,0
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+2],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch8
ELSE
    je short spanBranch6
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+4],ax
IF alternateMode
spanBranch8:
ELSE
spanBranch6:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+4],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch9
ELSE
    je short spanBranch7
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+6],ax
IF alternateMode
spanBranch9:
ELSE
spanBranch7:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+6],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch10
ELSE
    je short spanBranch8
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+8],ax
IF alternateMode
spanBranch10:
ELSE
spanBranch8:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+8],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch11
ELSE
    je short spanBranch9
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+0Ah],ax
IF alternateMode
spanBranch11:
ELSE
spanBranch9:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+0Ah],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch12
ELSE
    je short spanBranch10
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+0Ch],ax
IF alternateMode
spanBranch12:
ELSE
spanBranch10:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+0Ch],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch13
ELSE
    je short spanBranch11
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+0Eh],ax
IF alternateMode
spanBranch13:
ELSE
spanBranch11:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+0Eh],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch14
ELSE
    je short spanBranch12
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+10h],ax
IF alternateMode
spanBranch14:
ELSE
spanBranch12:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+10h],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch15
ELSE
    je short spanBranch13
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+12h],ax
IF alternateMode
spanBranch15:
ELSE
spanBranch13:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+12h],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch16
ELSE
    je short spanBranch14
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+14h],ax
IF alternateMode
spanBranch16:
ELSE
spanBranch14:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+14h],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch17
ELSE
    je short spanBranch15
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+16h],ax
IF alternateMode
spanBranch17:
ELSE
spanBranch15:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+16h],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch18
ELSE
    je short spanBranch16
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+18h],ax
IF alternateMode
spanBranch18:
ELSE
spanBranch16:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+18h],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch19
ELSE
    je short spanBranch17
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+1Ah],ax
IF alternateMode
spanBranch19:
ELSE
spanBranch17:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+1Ah],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch20
ELSE
    je short spanBranch18
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+1Ch],ax
IF alternateMode
spanBranch20:
ELSE
spanBranch18:
ENDIF
ENDIF
    add ecx,dword ptr [vStepFraction]
IF maskedMode EQ 0
    mov al,byte ptr [esi]
ENDIF
    sbb ebp,ebp
    add ebx,dword ptr [uStepFraction]
IF maskedMode EQ 0
    mov eax,dword ptr [edx+eax*2]
ENDIF
    adc esi,dword ptr [ebp*4+texelCarrySteps]
IF maskedMode EQ 0
    mov word ptr [edi+1Ch],ax
ENDIF
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch21
ELSE
    je short spanBranch19
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi+1Eh],ax
IF maskedMode
IF alternateMode
spanBranch21:
ELSE
spanBranch19:
ENDIF
ENDIF
    pop ebp
    fxch st(2)
    fxch st(1)
    add edi,20h
IF alternateMode
IF maskedMode
    jmp near ptr spanBranch22
ELSE
    jmp near ptr spanBranch6
ENDIF
spanBranch5:
ELSE
IF maskedMode
    jmp near ptr spanBranch20
ELSE
    jmp near ptr spanBranch4
ENDIF
spanBranch3:
ENDIF
    mov eax,dword ptr [spanRemainder]
    test eax,eax
IF alternateMode
IF maskedMode
    je near ptr spanBranch23
ELSE
    je near ptr spanBranch7
ENDIF
ELSE
IF maskedMode
    je near ptr spanBranch21
ELSE
    je near ptr spanBranch5
ENDIF
ENDIF
    fxch st(1)
    fxch st(2)
    fild dword ptr [spanRemainder]
    fld st(0)
    fld st(0)
    fmul dword ptr [spanOriginW]
    fxch st(1)
    fmul dword ptr [spanOriginU]
    fxch st(2)
    fmul dword ptr [spanOriginV]
    fxch st(2)
    faddp st(5),st
    faddp st(3),st
    faddp st(1),st
    fld1
    fdiv st,st(2)
    fld st(0)
    fmul st,st(2)
    fxch st(1)
    fmul st,st(4)
    fld st(5)
    fmul dword ptr [texcoordScale]
    fistp dword ptr [textureU]
    fld st(6)
    fmul dword ptr [texcoordScale]
    fistp dword ptr [textureV]
    mov ecx,dword ptr [spanDeltaV]
    dec ecx
    fsubr st(5),st
    fxch st(1)
    fsubr st(6),st
    fxch st(6)
    fmul dword ptr [ecx*4+tailScale]
    fmul dword ptr [texcoordScale]
    fistp dword ptr [stepU]
    fxch st(4)
    fmul dword ptr [ecx*4+tailScale]
    fmul dword ptr [texcoordScale]
    fistp dword ptr [stepV]
    mov eax,dword ptr [stepU]
    mov ebx,eax
    sar eax,10h
    shl ebx,10h
    mov dword ptr [vStepFraction],ebx
    mov ebx,dword ptr [stepV]
    mov ecx,ebx
    sar ebx,10h
    shl ecx,10h
    mov dword ptr [uStepFraction],ecx
    imul eax,dword ptr [texturePitch]
    add eax,ebx
    mov dword ptr [texelCarrySteps],eax
    add eax,dword ptr [texturePitch]
    mov dword ptr [texelRowStep],eax
    mov esi,dword ptr [textureU]
    mov eax,dword ptr [textureV]
    mov ebx,esi
    mov ecx,eax
    sar eax,10h
    mov edx,dword ptr [texturePalette]
    sar esi,10h
    imul eax,dword ptr [texturePitch]
    shl ebx,10h
    add esi,eax
    shl ecx,10h
    add esi,dword ptr [texturePixels]
    mov al,byte ptr [edi]
    mov eax,dword ptr [spanDeltaV]
    jmp dword ptr [eax*4+pixelTailTable]
drawLast16:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch24
ELSE
    je short spanBranch22
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch24:
ELSE
spanBranch22:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast15:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch25
ELSE
    je short spanBranch23
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch25:
ELSE
spanBranch23:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast14:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch26
ELSE
    je short spanBranch24
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch26:
ELSE
spanBranch24:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast13:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch27
ELSE
    je short spanBranch25
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch27:
ELSE
spanBranch25:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast12:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch28
ELSE
    je short spanBranch26
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch28:
ELSE
spanBranch26:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast11:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch29
ELSE
    je short spanBranch27
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch29:
ELSE
spanBranch27:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast10:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch30
ELSE
    je short spanBranch28
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch30:
ELSE
spanBranch28:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast9:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch31
ELSE
    je short spanBranch29
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch31:
ELSE
spanBranch29:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast8:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch32
ELSE
    je short spanBranch30
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch32:
ELSE
spanBranch30:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast7:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch33
ELSE
    je short spanBranch31
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch33:
ELSE
spanBranch31:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast6:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch34
ELSE
    je short spanBranch32
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch34:
ELSE
spanBranch32:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast5:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch35
ELSE
    je short spanBranch33
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch35:
ELSE
spanBranch33:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast4:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch36
ELSE
    je short spanBranch34
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch36:
ELSE
spanBranch34:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast3:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch37
ELSE
    je short spanBranch35
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch37:
ELSE
spanBranch35:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast2:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch38
ELSE
    je short spanBranch36
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF maskedMode
IF alternateMode
spanBranch38:
ELSE
spanBranch36:
ENDIF
ENDIF
    add edi,2
    add ecx,dword ptr [vStepFraction]
    sbb eax,eax
    add ebx,dword ptr [uStepFraction]
    adc esi,dword ptr [eax*4+texelCarrySteps]
drawLast1:
    mov eax,0
IF maskedMode
    add al,byte ptr [esi]
IF alternateMode
    je short spanBranch3
ELSE
    je short spanBranch1
ENDIF
ELSE
    mov al,byte ptr [esi]
ENDIF
    mov eax,dword ptr [edx+eax*2]
    mov word ptr [edi],ax
IF alternateMode
spanBranch3:
ELSE
spanBranch1:
ENDIF
    ffree st(0)
    ffree st(1)
    ffree st(2)
    ffree st(3)
    ffree st(4)
    ffree st(5)
    ffree st(6)
    ffree st(7)
IF alternateMode
    mov ecx,2
spanBranch2:
ENDIF
    mov eax,dword ptr [destinationPitch]
    add dword ptr [destinationRow],eax
    mov ebx,dword ptr [ebp+8]
    mov eax,dword ptr [ebx+3Ch]
    dec eax
IF alternateMode
IF maskedMode
    jle near ptr spanBranch39
ELSE
    jle near ptr spanBranch8
ENDIF
ELSE
IF maskedMode
    jle near ptr spanBranch37
ELSE
    jle near ptr spanBranch6
ENDIF
ENDIF
    mov dword ptr [ebx+3Ch],eax
    fld dword ptr [ebx+0Ch]
    fadd dword ptr [ebx+20h]
    fstp dword ptr [ebx+0Ch]
IF alternateMode
IF maskedMode
spanBranch42:
ELSE
spanBranch11:
ENDIF
ELSE
IF maskedMode
spanBranch41:
ELSE
spanBranch10:
ENDIF
ENDIF
    mov eax,dword ptr [ebx+38h]
    dec eax
IF alternateMode
IF maskedMode
    jle short spanBranch40
ELSE
    jle short spanBranch9
ENDIF
ELSE
IF maskedMode
    jle short spanBranch38
ELSE
    jle short spanBranch7
ENDIF
ENDIF
    mov dword ptr [ebx+38h],eax
    fld dword ptr [ebx+8]
    fadd dword ptr [ebx+10h]
    fld dword ptr [ebx+4]
    fadd dword ptr [ebx+2Ch]
    fld dword ptr [ebx+24h]
    fadd dword ptr [ebx+30h]
    fld dword ptr [ebx+28h]
    fadd dword ptr [ebx+34h]
    fxch st(1)
    fstp dword ptr [ebx+24h]
    fstp dword ptr [ebx+28h]
    fstp dword ptr [ebx+4]
    fstp dword ptr [ebx+8]
IF alternateMode
    dec ecx
IF maskedMode
    je near ptr spanBranch1
    jmp short spanBranch2
spanBranch40:
ELSE
    jne short spanBranch2
    jmp near ptr spanBranch1
spanBranch9:
ENDIF
ELSE
IF maskedMode
    jmp near ptr spanBranch39
spanBranch38:
ELSE
    jmp near ptr spanBranch8
spanBranch7:
ENDIF
ENDIF
    mov eax,dword ptr [ebx+48h]
    test eax,eax
IF alternateMode
IF maskedMode
    je short spanBranch41
ELSE
    je short spanBranch10
ENDIF
    mov edx,eax
    mov eax,dword ptr [edx+4]
ELSE
IF maskedMode
    je short spanBranch40
ELSE
    je short spanBranch9
ENDIF
    mov ecx,eax
    mov eax,dword ptr [ecx+4]
ENDIF
    mov dword ptr [ebx+8],eax
IF alternateMode
    mov eax,dword ptr [edx+14h]
ELSE
    mov eax,dword ptr [ecx+14h]
ENDIF
    mov dword ptr [ebx+4],eax
IF alternateMode
    mov eax,dword ptr [edx+1Ch]
ELSE
    mov eax,dword ptr [ecx+1Ch]
ENDIF
    mov dword ptr [ebx+24h],eax
IF alternateMode
    mov eax,dword ptr [edx+24h]
ELSE
    mov eax,dword ptr [ecx+24h]
ENDIF
    mov dword ptr [ebx+28h],eax
IF alternateMode
    mov eax,dword ptr [edx+10h]
ELSE
    mov eax,dword ptr [ecx+10h]
ENDIF
    mov dword ptr [ebx+38h],eax
IF alternateMode
    mov eax,dword ptr [edx+8]
ELSE
    mov eax,dword ptr [ecx+8]
ENDIF
    mov dword ptr [ebx+10h],eax
IF alternateMode
    mov eax,dword ptr [edx+18h]
ELSE
    mov eax,dword ptr [ecx+18h]
ENDIF
    mov dword ptr [ebx+2Ch],eax
IF alternateMode
    mov eax,dword ptr [edx+20h]
ELSE
    mov eax,dword ptr [ecx+20h]
ENDIF
    mov dword ptr [ebx+30h],eax
IF alternateMode
    mov eax,dword ptr [edx+28h]
ELSE
    mov eax,dword ptr [ecx+28h]
ENDIF
    mov dword ptr [ebx+34h],eax
IF alternateMode
    mov eax,dword ptr [edx]
ELSE
    mov eax,dword ptr [ecx]
ENDIF
    mov dword ptr [ebx+48h],eax
IF alternateMode
    dec ecx
IF maskedMode
    je near ptr spanBranch1
    jmp near ptr spanBranch2
spanBranch39:
ELSE
    jne near ptr spanBranch2
    jmp near ptr spanBranch1
spanBranch8:
ENDIF
ELSE
IF maskedMode
    jmp near ptr spanBranch39
spanBranch37:
ELSE
    jmp near ptr spanBranch8
spanBranch6:
ENDIF
ENDIF
    mov eax,dword ptr [ebx+4Ch]
    test eax,eax
IF alternateMode
IF maskedMode
    je short spanBranch41
ELSE
    je short spanBranch10
ENDIF
    mov edx,eax
    mov eax,dword ptr [edx+4]
ELSE
IF maskedMode
    je short spanBranch40
ELSE
    je short spanBranch9
ENDIF
    mov ecx,eax
    mov eax,dword ptr [ecx+4]
ENDIF
    mov dword ptr [ebx+0Ch],eax
IF alternateMode
    mov eax,dword ptr [edx+8]
ELSE
    mov eax,dword ptr [ecx+8]
ENDIF
    mov dword ptr [ebx+20h],eax
IF alternateMode
    mov eax,dword ptr [edx+10h]
ELSE
    mov eax,dword ptr [ecx+10h]
ENDIF
    mov dword ptr [ebx+3Ch],eax
IF alternateMode
    mov eax,dword ptr [edx]
ELSE
    mov eax,dword ptr [ecx]
ENDIF
    mov dword ptr [ebx+4Ch],eax
IF alternateMode
IF maskedMode
    jmp near ptr spanBranch42
spanBranch41:
ELSE
    jmp near ptr spanBranch11
spanBranch10:
ENDIF
ELSE
IF maskedMode
    jmp near ptr spanBranch41
spanBranch40:
ELSE
    jmp near ptr spanBranch10
spanBranch9:
ENDIF
ENDIF
    ffree st(0)
    ffree st(1)
    ffree st(2)
    ffree st(3)
    ffree st(4)
    ffree st(5)
    ffree st(6)
    ffree st(7)
    pop ebx
    pop esi
    pop edi
    leave
    ret
IF alternateMode
IF maskedMode
spanBranch23:
ELSE
spanBranch7:
ENDIF
ELSE
IF maskedMode
spanBranch21:
ELSE
spanBranch5:
ENDIF
ENDIF
    fxch st(3)
    fld st(4)
    fistp dword ptr [textureV]
    fistp dword ptr [textureU]
    mov esi,dword ptr [texturePalette]
    mov ebx,dword ptr [textureU]
    mov eax,dword ptr [textureV]
    imul eax,dword ptr [texturePitch]
    add ebx,eax
    add ebx,dword ptr [texturePixels]
    xor eax,eax
IF maskedMode
    add al,byte ptr [ebx]
IF alternateMode
    je short spanBranch43
ELSE
    je short spanBranch42
ENDIF
ELSE
    mov al,byte ptr [ebx]
ENDIF
    mov ax,word ptr [esi+eax*2]
    mov word ptr [edi],ax
IF alternateMode
IF maskedMode
spanBranch43:
ENDIF
    jmp near ptr spanBranch3
ELSE
IF maskedMode
spanBranch42:
ENDIF
    jmp near ptr spanBranch1
ENDIF
; Select a fall-through pixel loop for the final partial block.
pixelTailTable DD 0, offset drawLast1, offset drawLast2, offset drawLast3, offset drawLast4, offset drawLast5, offset drawLast6, offset drawLast7, offset drawLast8, offset drawLast9, offset drawLast10, offset drawLast11, offset drawLast12, offset drawLast13, offset drawLast14, offset drawLast15, offset drawLast16
rasterProc ENDP
END
