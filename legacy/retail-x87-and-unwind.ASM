; Reconstructed from the US retail executable. Each selected entry uses its original x86 register convention.
.386
.387
.model flat
option casemap:none
assume fs:nothing

IFDEF BUILD_globalUnwind
; Preserve the caller registers across RtlUnwind and re-enter at the local continuation.
EXTERN rtlUnwindThunk:BYTE
.code
PUBLIC globalUnwind
globalUnwind PROC
    push ebp
    mov ebp,esp
    push ebx
    push esi
    push edi
    push ebp
    push 0
    push 0
    push offset block_18
    push dword ptr [ebp+8]
    call near ptr rtlUnwindThunk
block_18:
    pop ebp
    pop edi
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret
globalUnwind ENDP
ENDIF

IFDEF BUILD_abnormalTermination
; Inspect the active x86 exception registration and compare its unwind level.
EXTERN unwindHandler:BYTE
.code
PUBLIC abnormalTermination
abnormalTermination PROC
    xor eax,eax
    mov ecx,dword ptr fs:[00000000h]
    cmp dword ptr [ecx+4],offset unwindHandler
    jne short block_22
    mov edx,dword ptr [ecx+0Ch]
    mov edx,dword ptr [edx+0Ch]
    cmp dword ptr [ecx+8],edx
    jne short block_22
    mov eax,1
block_22:
    ret
abnormalTermination ENDP
ENDIF

IFDEF BUILD_notifyDebuggerFrame
; Publish the caller frame and unwind state to the runtime debugger record.
EXTERN unwindDebugRecord:BYTE
.code
PUBLIC notifyDebuggerFrame
notifyDebuggerFrame PROC
    push ebx
    push ecx
    mov ebx,offset unwindDebugRecord
    mov ecx,dword ptr [ebp+8]
    mov dword ptr [ebx+8],ecx
    mov dword ptr [ebx+4],eax
    mov dword ptr [ebx+0Ch],ebp
    pop ecx
    pop ebx
    ret 4
notifyDebuggerFrame ENDP
ENDIF

IFDEF BUILD_resumeExceptionContinuation
; Restore the saved exception stack, frame and continuation address.

.code
PUBLIC resumeExceptionContinuation
resumeExceptionContinuation PROC
    push ebp
    mov eax,dword ptr [esp+0Ch]
    mov ebp,esp
    add eax,0Ch
    sub esp,4
    mov dword ptr [ebp-4],eax
    push ebx
    mov ebx,dword ptr fs:[00000000h]
    mov eax,dword ptr [ebx]
    mov dword ptr fs:[00000000h],eax
    mov eax,dword ptr [ebp+8]
    mov ebx,dword ptr [ebp+0Ch]
    mov esp,dword ptr [ebx-4]
    mov ebp,dword ptr [ebp-4]
    jmp eax
resumeExceptionContinuation ENDP
ENDIF

IFDEF BUILD_floatToLongLong
; Temporarily select truncate-to-zero and return the ST(0) integer conversion in EDX:EAX.

.code
PUBLIC floatToLongLong
floatToLongLong PROC
    push ebp
    mov ebp,esp
    add esp,0FFFFFFF4h
    wait
    fnstcw word ptr [ebp-2]
    wait
    mov ax,word ptr [ebp-2]
    or ah,0Ch
    mov word ptr [ebp-4],ax
    fldcw word ptr [ebp-4]
    fistp qword ptr [ebp-0Ch]
    fldcw word ptr [ebp-2]
    mov eax,dword ptr [ebp-0Ch]
    mov edx,dword ptr [ebp-8]
    leave
    ret
floatToLongLong ENDP
ENDIF

IFDEF BUILD_dispatchIntrinsicPair
; Classify the two x87 arguments, saving the original pair when the legacy math handler is enabled.
EXTERN legacyMathMode:BYTE
EXTERN classifyMathOperandPair:BYTE
EXTERN mathResultPending:BYTE
EXTERN finishMathResult:BYTE
.code
PUBLIC dispatchIntrinsicPair
dispatchIntrinsicPair PROC
    push ebp
    mov ebp,esp
    add esp,0FFFFFD60h
    push ebx
    wait
    fnstcw word ptr [ebp-164]
    wait
    cmp dword ptr [legacyMathMode],0
    je short block_2f
block_1b:
    call near ptr classifyMathOperandPair
    mov byte ptr [mathResultPending],1
    call near ptr finishMathResult
    pop ebx
    leave
    ret
block_2f:
    fxch st(1)
    fst qword ptr [ebp-134]
    fxch st(1)
    fst qword ptr [ebp-7Eh]
    jmp short block_1b
dispatchIntrinsicPair ENDP
ENDIF

IFDEF BUILD_dispatchIntrinsicSingle
; Classify ST(0), preserving its argument for the legacy math handler when required.
EXTERN legacyMathMode:BYTE
EXTERN classifySingleMathOperand:BYTE
EXTERN mathResultPending:BYTE
EXTERN finishMathResult:BYTE
.code
PUBLIC dispatchIntrinsicSingle
dispatchIntrinsicSingle PROC
    push ebp
    mov ebp,esp
    add esp,0FFFFFD60h
    push ebx
    wait
    fnstcw word ptr [ebp-164]
    cmp dword ptr [legacyMathMode],0
    je short block_2e
block_1a:
    call near ptr classifySingleMathOperand
    mov byte ptr [mathResultPending],1
    call near ptr finishMathResult
    pop ebx
    leave
    ret
block_2e:
    fst qword ptr [ebp-134]
    jmp short block_1a
dispatchIntrinsicSingle ENDP
ENDIF

IFDEF BUILD_dispatchCdeclPair
; Load the two stack doubles into the x87 dispatcher and finalize the result.
EXTERN loadMathDouble:BYTE
EXTERN classifyMathOperandPair:BYTE
EXTERN finishCdeclMathResult:BYTE
.code
PUBLIC dispatchCdeclPair
dispatchCdeclPair PROC
    push ebp
    mov ebp,esp
    add esp,0FFFFFD60h
    push ebx
    push dword ptr [ebp+0Ch]
    push dword ptr [ebp+8]
    call near ptr loadMathDouble
    add esp,8
    push dword ptr [ebp+14h]
    push dword ptr [ebp+10h]
    call near ptr loadMathDouble
    add esp,8
    wait
    fnstcw word ptr [ebp-164]
    call near ptr classifyMathOperandPair
    call near ptr finishCdeclMathResult
    pop ebx
    leave
    ret
dispatchCdeclPair ENDP
ENDIF

IFDEF BUILD_dispatchCdeclSingle
; Load the stack double and finalize a one-argument math result.
EXTERN loadMathDouble:BYTE
EXTERN classifySingleMathOperand:BYTE
EXTERN finishCdeclMathResult:BYTE
.code
PUBLIC dispatchCdeclSingle
dispatchCdeclSingle PROC
    push ebp
    mov ebp,esp
    add esp,0FFFFFD60h
    push ebx
    push dword ptr [ebp+0Ch]
    push dword ptr [ebp+8]
    call near ptr loadMathDouble
    add esp,8
    wait
    fnstcw word ptr [ebp-164]
    call near ptr classifySingleMathOperand
    call near ptr finishCdeclMathResult
    pop ebx
    leave
    ret
dispatchCdeclSingle ENDP
ENDIF

IFDEF BUILD_loadMathDouble
; Expand non-finite IEEE doubles into extended precision without losing their payload.

.code
PUBLIC loadMathDouble
loadMathDouble PROC
    push ebp
    mov ebp,esp
    add esp,0FFFFFFF4h
    push ebx
    mov ax,word ptr [ebp+0Eh]
    mov bx,ax
    and ax,7FF0h
    cmp ax,7FF0h
    jne short block_36
    or bx,7FFFh
    mov word ptr [ebp-2],bx
    mov eax,dword ptr [ebp+0Ch]
    mov ebx,dword ptr [ebp+8]
    shld eax,ebx,0Bh
    mov dword ptr [ebp-6],eax
    mov dword ptr [ebp-0Ah],ebx
    fld tbyte ptr [ebp-0Ah]
    jmp short block_39
block_36:
    fld qword ptr [ebp+8]
block_39:
    pop ebx
    leave
    ret
loadMathDouble ENDP
ENDIF

IFDEF BUILD_unwindMathFrame
; Run local unwinding with the math exception record as the active frame.
EXTERN localUnwind:BYTE
.code
PUBLIC unwindMathFrame
unwindMathFrame PROC
    push ebp
    mov ecx,dword ptr [esp+8]
    mov ebp,dword ptr [ecx]
    mov eax,dword ptr [ecx+1Ch]
    push eax
    mov eax,dword ptr [ecx+18h]
    push eax
    call near ptr localUnwind
    add esp,8
    pop ebp
    ret 4
unwindMathFrame ENDP
ENDIF

IFDEF BUILD_prepareInverseTrig
; Compute the square-root term used by inverse sine and cosine, taking the domain-error path when negative.
EXTERN binaryMathDomainError:BYTE
.code
PUBLIC prepareInverseTrig
prepareInverseTrig PROC
    fabs
    fld st(0)
    fld st(0)
    fld1
    fsubrp st(1),st
    fxch st(1)
    fld1
    faddp st(1),st
    fmulp st(1),st
    ftst
    wait
    fnstsw word ptr [ebp-160]
    wait
    test byte ptr [ebp-159],1
    jne short block_2a
    xor ch,ch
    fsqrt
    ret
block_2a:
    pop eax
    jmp near ptr binaryMathDomainError
prepareInverseTrig ENDP
ENDIF

IFDEF BUILD_acosZero
; Replace the zero argument with the extended-precision pi-over-two constant.
EXTERN extendedHalfPi:BYTE
.code
PUBLIC acosZero
acosZero PROC
    fstp st(0)
    fld tbyte ptr [extendedHalfPi]
    ret
acosZero ENDP
ENDIF

IFDEF BUILD_classifySingleMathOperand
; Use the x87 status classification to select the unary operation handler.
EXTERN classificationOffsets:BYTE
.code
PUBLIC classifySingleMathOperand
classifySingleMathOperand PROC
    cmp byte ptr [edx+0Eh],5
    jne short block_17
    mov bx,word ptr [ebp-164]
    or bh,2
    and bh,0FEh
    mov bl,3Fh
    jmp short block_1b
block_17:
    mov bx,133Fh
block_1b:
    mov word ptr [ebp-162],bx
    fldcw word ptr [ebp-162]
    mov ebx,offset classificationOffsets
    fxam
    mov dword ptr [ebp-148],edx
    wait
    fnstsw word ptr [ebp-160]
    mov byte ptr [ebp-144],0
    wait
    mov cl,byte ptr [ebp-159]
    shl cl,1
    sar cl,1
    rol cl,1
    mov al,cl
    and al,0Fh
    xlat
    movsx eax,al
    and ecx,404h
    mov ebx,edx
    add ebx,eax
    add ebx,10h
    jmp dword ptr [ebx]
classifySingleMathOperand ENDP
ENDIF

IFDEF BUILD_classifyMathOperandPair
; Combine the two x87 classifications and jump through the binary operation descriptor.
EXTERN classificationOffsets:BYTE
.code
PUBLIC classifyMathOperandPair
classifyMathOperandPair PROC
    cmp byte ptr [edx+0Eh],5
    jne short block_17
    mov bx,word ptr [ebp-164]
    or bh,2
    and bh,0FEh
    mov bl,3Fh
    jmp short block_1b
block_17:
    mov bx,133Fh
block_1b:
    mov word ptr [ebp-162],bx
    fldcw word ptr [ebp-162]
    mov ebx,offset classificationOffsets
    fxam
    mov dword ptr [ebp-148],edx
    wait
    fnstsw word ptr [ebp-160]
    mov byte ptr [ebp-144],0
    fxch st(1)
    mov cl,byte ptr [ebp-159]
    fxam
    wait
    fnstsw word ptr [ebp-160]
    fxch st(1)
    mov ch,byte ptr [ebp-159]
    shl ch,1
    sar ch,1
    rol ch,1
    mov al,ch
    and al,0Fh
    xlat
    mov ah,al
    shl cl,1
    sar cl,1
    rol cl,1
    mov al,cl
    and al,0Fh
    xlat
    shl ah,1
    shl ah,1
    or al,ah
    movsx eax,al
    and ecx,404h
    mov ebx,edx
    add ebx,eax
    add ebx,10h
    jmp dword ptr [ebx]
classifyMathOperandPair ENDP
ENDIF

IFDEF BUILD_binaryMathDomainError
; Remove both operands, load the indefinite result, and mark a domain error.
EXTERN indefiniteResult:BYTE
.code
PUBLIC binaryMathDomainError
binaryMathDomainError PROC
    fstp st(0)
    fstp st(0)
    fld tbyte ptr [indefiniteResult]
    cmp byte ptr [ebp-144],0
    jg short block_1a
    mov byte ptr [ebp-144],1
block_1a:
    or cl,cl
    ret
binaryMathDomainError ENDP
ENDIF

IFDEF BUILD_applyMathSign
; Restore the sign indicated by CL.

.code
PUBLIC applyMathSign
applyMathSign PROC
    or cl,cl
    je short block_6
    fchs
block_6:
    ret
applyMathSign ENDP
ENDIF

IFDEF BUILD_classifyIntegerParity
; Classify ST(0) as a noninteger, an odd integer or an even integer.
EXTERN oneHalf:BYTE
.code
PUBLIC classifyIntegerParity
classifyIntegerParity PROC
    fld st(0)
    frndint
    fcomp st(1)
    wait
    fnstsw ax
    sahf
    jne short block_26
    fld st(0)
    fmul qword ptr [oneHalf]
    fld st(0)
    frndint
    fcompp
    wait
    fnstsw ax
    sahf
    je short block_2d
    mov eax,1
block_25:
    ret
block_26:
    mov eax,0
    jmp short block_25
block_2d:
    mov eax,2
    jmp short block_25
classifyIntegerParity ENDP
ENDIF

IFDEF BUILD_localUnwind
; Restore the exception chain while running termination handlers down to the target try level.
EXTERN unwindHandler:BYTE
EXTERN notifyDebuggerFrame:BYTE
.code
PUBLIC localUnwind
localUnwind PROC
    push ebx
    push esi
    push edi
    mov eax,dword ptr [esp+10h]
    push eax
    push 0FFFFFFFEh
    push offset unwindHandler
    push dword ptr fs:[00000000h]
    mov dword ptr fs:[00000000h],esp
block_1d:
    mov eax,dword ptr [esp+20h]
    mov ebx,dword ptr [eax+8]
    mov esi,dword ptr [eax+0Ch]
    cmp esi,0FFFFFFFFh
    je short block_5a
    cmp esi,dword ptr [esp+24h]
    je short block_5a
    lea esi,[esi+esi*2]
    mov ecx,dword ptr [ebx+esi*4]
    mov dword ptr [esp+8],ecx
    mov dword ptr [eax+0Ch],ecx
    cmp dword ptr [ebx+esi*4+4],0
    jne short block_58
    push 101h
    mov eax,dword ptr [ebx+esi*4+8]
    call near ptr notifyDebuggerFrame
    call dword ptr [ebx+esi*4+8]
block_58:
    jmp short block_1d
block_5a:
    pop dword ptr fs:[00000000h]
    add esp,0Ch
    pop edi
    pop esi
    pop ebx
    ret
localUnwind ENDP
ENDIF

IFDEF BUILD_cxxFrameHandler
; Forward the x86 frame descriptor from EAX to the C++ exception handler.
EXTERN runtimeAddress511450:BYTE
.code
PUBLIC cxxFrameHandler
cxxFrameHandler PROC
    push ebp
    mov ebp,esp
    sub esp,8
    push ebx
    push esi
    push edi
    cld
    mov dword ptr [ebp-8],eax
    push 0
    mov eax,dword ptr [ebp-8]
    push 0
    mov ecx,dword ptr [ebp+14h]
    push 0
    mov edx,dword ptr [ebp+10h]
    push eax
    push ecx
    push edx
    mov eax,dword ptr [ebp+0Ch]
    push eax
    mov ecx,dword ptr [ebp+8]
    push ecx
    call near ptr runtimeAddress511450
    add esp,20h
    mov dword ptr [ebp-4],eax
    pop edi
    pop esi
    pop ebx
    mov eax,dword ptr [ebp-4]
    mov esp,ebp
    pop ebp
    ret
cxxFrameHandler ENDP
ENDIF

IFDEF BUILD_callSettingFrame
; Transfer to the requested handler with the parent frame in EBP and report the unwind state.
EXTERN runtimeAddress50e135:BYTE
.code
PUBLIC callSettingFrame
callSettingFrame PROC
    push ebp
    mov ebp,esp
    sub esp,4
    push ebx
    push ecx
    mov eax,dword ptr [ebp+0Ch]
    add eax,0Ch
    mov dword ptr [ebp-4],eax
    mov eax,dword ptr [ebp+8]
    push ebp
    push dword ptr [ebp+10h]
    mov ecx,dword ptr [ebp+10h]
    mov ebp,dword ptr [ebp-4]
    call near ptr runtimeAddress50e135
    call eax
    mov ebx,ebp
    pop ebp
    mov ecx,dword ptr [ebp+10h]
    push ebp
    mov ebp,ebx
    cmp ecx,100h
    jne short block_3b
    mov ecx,2
block_3b:
    push ecx
    call near ptr runtimeAddress50e135
    pop ebp
    pop ecx
    pop ebx
    leave
    ret 0Ch
callSettingFrame ENDP
ENDIF

IFDEF BUILD_finalizeX87Result
; Apply the runtime error policy and restore the caller x87 control word.
EXTERN runtimeAddress555f18:BYTE
EXTERN runtimeAddress58bc00:BYTE
EXTERN runtimeAddress58bc06:BYTE
EXTERN runtimeAddress524668:BYTE
EXTERN runtimeAddress524658:BYTE
EXTERN runtimeAddress524678:BYTE
EXTERN runtimeAddress524660:BYTE
EXTERN runtimeAddress524650:BYTE
EXTERN runtimeAddress524670:BYTE
EXTERN mathResultPending:BYTE
EXTERN runtimeAddress519700:BYTE
.code
PUBLIC finalizeX87Result
finalizeX87Result PROC
    cmp dword ptr [runtimeAddress555f18],0
    jne short block_55
    fst qword ptr [runtimeAddress58bc00]
    mov al,byte ptr [ebp-144]
    or al,al
    je short block_33
    cmp al,0FFh
    je short block_5d
    cmp al,0FEh
    je short block_5d
    or al,al
    je short block_55
    movsx eax,al
    mov dword ptr [ebp-142],eax
    jmp near ptr block_ce
block_33:
    mov ax,word ptr [ebp-164]
    and ax,20h
    jne short block_55
    wait
    fnstsw ax
    and ax,20h
    je short block_55
    mov dword ptr [ebp-142],8
    jmp short block_ce
block_55:
    fldcw word ptr [ebp-164]
    wait
    ret
block_5d:
    mov ax,word ptr [runtimeAddress58bc06]
    and ax,7FF0h
    or ax,ax
    je short block_74
    cmp ax,7FF0h
    je short block_a2
    jmp short block_33
block_74:
    mov dword ptr [ebp-142],4
    fld qword ptr [runtimeAddress524668]
    fxch st(1)
    fscale
    fstp st(1)
    fld st(0)
    fabs
    fcomp qword ptr [runtimeAddress524658]
    wait
    fnstsw ax
    sahf
    jae short block_ce
    fmul qword ptr [runtimeAddress524678]
    jmp short block_ce
block_a2:
    mov dword ptr [ebp-142],3
    fld qword ptr [runtimeAddress524660]
    fxch st(1)
    fscale
    fstp st(1)
    fld st(0)
    fabs
    fcomp qword ptr [runtimeAddress524650]
    wait
    fnstsw ax
    sahf
    jbe short block_ce
    fmul qword ptr [runtimeAddress524670]
block_ce:
    push esi
    push edi
    mov ebx,dword ptr [ebp-148]
    inc ebx
    mov dword ptr [ebp-138],ebx
    cmp byte ptr [mathResultPending],0
    jne short block_100
    cld
    lea esi,[ebp+8]
    lea edi,[ebp-134]
    movs dword ptr es:[edi],dword ptr [esi]
    movs dword ptr es:[edi],dword ptr [esi]
    cmp byte ptr [ebx+0Ch],1
    je short block_100
    lea esi,[ebp+10h]
    lea edi,[ebp-7Eh]
    movs dword ptr es:[edi],dword ptr [esi]
    movs dword ptr es:[edi],dword ptr [esi]
block_100:
    fstp qword ptr [ebp-76h]
    lea eax,[ebp-142]
    lea ebx,[ebp-164]
    push ebx
    push eax
    mov ebx,dword ptr [ebp-148]
    mov al,byte ptr [ebx+0Eh]
    movsx eax,al
    push eax
    call near ptr runtimeAddress519700
    add esp,0Ch
    pop edi
    pop esi
    fld qword ptr [ebp-76h]
    jmp near ptr block_55
finalizeX87Result ENDP
ENDIF

IFDEF BUILD_exceptHandler3
; Walk the Win32 x86 scope table, evaluate filters, and run local unwinding before transferring to a selected handler.
EXTERN runtimeAddress50e068:BYTE
EXTERN localUnwind:BYTE
EXTERN runtimeAddress50e13e:BYTE
.code
PUBLIC exceptHandler3
exceptHandler3 PROC
    push ebp
    mov ebp,esp
    sub esp,8
    push ebx
    push esi
    push edi
    push ebp
    cld
    mov ebx,dword ptr [ebp+0Ch]
    mov eax,dword ptr [ebp+8]
    test dword ptr [eax+4],6
    jne near ptr block_a0
    mov dword ptr [ebp-8],eax
    mov eax,dword ptr [ebp+10h]
    mov dword ptr [ebp-4],eax
    lea eax,[ebp-8]
    mov dword ptr [ebx-4],eax
    mov esi,dword ptr [ebx+0Ch]
    mov edi,dword ptr [ebx+8]
block_33:
    cmp esi,0FFFFFFFFh
    je short block_99
    lea ecx,[esi+esi*2]
    cmp dword ptr [edi+ecx*4+4],0
    je short block_87
    push esi
    push ebp
    lea ebp,[ebx+10h]
    call dword ptr [edi+ecx*4+4]
    pop ebp
    pop esi
    mov ebx,dword ptr [ebp+0Ch]
    or eax,eax
    je short block_87
    js short block_92
    mov edi,dword ptr [ebx+8]
    push ebx
    call near ptr runtimeAddress50e068
    add esp,4
    lea ebp,[ebx+10h]
    push esi
    push ebx
    call near ptr localUnwind
    add esp,8
    lea ecx,[esi+esi*2]
    push 1
    mov eax,dword ptr [edi+ecx*4+8]
    call near ptr runtimeAddress50e13e
    mov eax,dword ptr [edi+ecx*4]
    mov dword ptr [ebx+0Ch],eax
    call dword ptr [edi+ecx*4+8]
block_87:
    mov edi,dword ptr [ebx+8]
    lea ecx,[esi+esi*2]
    mov esi,dword ptr [edi+ecx*4]
    jmp short block_33
block_92:
    mov eax,0
    jmp short block_b5
block_99:
    mov eax,1
    jmp short block_b5
block_a0:
    push ebp
    lea ebp,[ebx+10h]
    push 0FFFFFFFFh
    push ebx
    call near ptr localUnwind
    add esp,8
    pop ebp
    mov eax,1
block_b5:
    pop ebp
    pop edi
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret
exceptHandler3 ENDP
ENDIF

IFDEF BUILD_unwindCollisionHandler
; Return ExceptionCollidedUnwind and publish the establisher frame when the OS is already unwinding.

.code
PUBLIC unwindCollisionHandler
unwindCollisionHandler PROC
    mov ecx,dword ptr [esp+4]
    test dword ptr [ecx+4],6
    mov eax,1
    je short block_21
    mov eax,dword ptr [esp+8]
    mov edx,dword ptr [esp+10h]
    mov dword ptr [edx],eax
    mov eax,3
block_21:
    ret
unwindCollisionHandler ENDP
ENDIF

IFDEF BUILD_catchGuardHandler
; Pass the active nested C++ catch frame and its runtime descriptor to the common frame handler.
EXTERN runtimeAddress511450:BYTE
.code
PUBLIC catchGuardHandler
catchGuardHandler PROC
    cld
    mov ecx,dword ptr [esp+8]
    push 0
    push ecx
    mov eax,dword ptr [ecx+10h]
    push eax
    mov edx,dword ptr [ecx+8]
    mov eax,dword ptr [esp+18h]
    push edx
    push 0
    mov ecx,dword ptr [ecx+0Ch]
    mov edx,dword ptr [esp+18h]
    push eax
    push ecx
    push edx
    call near ptr runtimeAddress511450
    add esp,20h
    ret
catchGuardHandler ENDP
ENDIF

IFDEF BUILD_atan2Finite
; Compute atan2 with FPATAN and restore the quadrant from the saved operand signs.

.code
PUBLIC atan2Finite
atan2Finite PROC
    mov byte ptr [ebp-144],0FEh
    fabs
    fxch st(1)
    fabs
    fxch st(1)
    fpatan
    or cl,cl
    je short block_19
    fldpi
    fsubrp st(1),st
block_19:
    or ch,ch
    je short block_1f
    fchs
block_1f:
    ret
atan2Finite ENDP
ENDIF

IFDEF BUILD_classifyUnaryNaN
; Distinguish a quiet extended NaN from a signaling NaN using the significand quiet bit.
EXTERN runtimeAddress5575d4:BYTE
.code
PUBLIC classifyUnaryNaN
classifyUnaryNaN PROC
    fstp tbyte ptr [ebp-158]
    fld tbyte ptr [ebp-158]
    test byte ptr [ebp-151],40h
    je short block_1d
    mov byte ptr [ebp-144],7
    ret
block_1d:
    mov byte ptr [ebp-144],1
    fadd qword ptr [runtimeAddress5575d4]
    ret
classifyUnaryNaN ENDP
ENDIF

IFDEF BUILD_propagateBinaryNaN
; Move the NaN operand into position, classify it, and combine the operands to propagate the NaN.

.code
PUBLIC propagateBinaryNaN
propagateBinaryNaN PROC
    fxch st(1)
    fstp tbyte ptr [ebp-158]
    fld tbyte ptr [ebp-158]
    test byte ptr [ebp-151],40h
    je short block_20
    mov byte ptr [ebp-144],7
    jmp short block_27
block_20:
    mov byte ptr [ebp-144],1
block_27:
    faddp st(1),st
    ret
propagateBinaryNaN ENDP
ENDIF

IFDEF BUILD_propagateTwoNaNs
; Check the quiet bits of both extended operands, update the error state, and propagate their result.

.code
PUBLIC propagateTwoNaNs
propagateTwoNaNs PROC
    fstp tbyte ptr [ebp-158]
    fld tbyte ptr [ebp-158]
    test byte ptr [ebp-151],40h
    je short block_35
    fxch st(1)
    fstp tbyte ptr [ebp-158]
    fld tbyte ptr [ebp-158]
    test byte ptr [ebp-151],40h
    je short block_35
    mov byte ptr [ebp-144],7
    jmp short block_3c
block_35:
    mov byte ptr [ebp-144],1
block_3c:
    faddp st(1),st
    ret
propagateTwoNaNs ENDP
ENDIF

IFDEF BUILD_atan2SignedAxis
; Choose signed pi or signed zero for a coordinate-axis result.
EXTERN runtimeAddress519636:BYTE
.code
PUBLIC atan2SignedAxis
atan2SignedAxis PROC
    fstp st(0)
    or cl,cl
    je short block_11
    fstp st(0)
    fldpi
    or ch,ch
    je short block_10
    fchs
block_10:
    ret
block_11:
    jmp near ptr runtimeAddress519636
atan2SignedAxis ENDP
ENDIF

IFDEF BUILD_atanInfinite
; Return pi over two with the appropriate sign for an infinite arctangent argument.
EXTERN runtimeAddress515e7c:BYTE
EXTERN runtimeAddress5196f3:BYTE
.code
PUBLIC atanInfinite
atanInfinite PROC
    call near ptr runtimeAddress515e7c
    jmp near ptr runtimeAddress5196f3
atanInfinite ENDP
ENDIF

IFDEF BUILD_cosineOfZero
; Replace either signed zero in ST(0) with one for the cosine dispatcher.

.code
PUBLIC cosineOfZero
cosineOfZero PROC
    fstp st(0)
    fld1
    ret
cosineOfZero ENDP
ENDIF


IFDEF BUILD_exponentialFinite
; Convert e^x to base two, evaluate the fractional power, then apply the integer scale and sign.
EXTERN reducePowerOfTwo:BYTE
EXTERN pentiumDivisionWorkaround:BYTE
EXTERN adjustedReverseDivide:BYTE
EXTERN returnScaledResult:BYTE
.code
PUBLIC exponentialFinite
exponentialFinite PROC
    mov byte ptr [ebp-144],0FEh
    xor ch,ch
    fldl2e
    fmulp st(1),st
    call near ptr reducePowerOfTwo
    fld1
    faddp st(1),st
    test byte ptr [ebp-159],1
    je short scaleResult
    fld1
    cmp dword ptr [pentiumDivisionWorkaround],1
    je short adjustDivide
    fdivrp st(1),st
    jmp short scaleResult
adjustDivide:
    call near ptr adjustedReverseDivide
scaleResult:
    test dl,40h
    jne short restoreSign
    fscale
restoreSign:
    or ch,ch
    je short returnResult
    fchs
returnResult:
    jmp near ptr returnScaledResult
exponentialFinite ENDP
ENDIF

IFDEF BUILD_logarithmZero
; Report the logarithmic pole and replace a zero argument with negative infinity.
EXTERN negativeInfinity:BYTE
.code
PUBLIC logarithmZero
logarithmZero PROC
    mov byte ptr [ebp-144],2
    fstp st(0)
    fld tbyte ptr [negativeInfinity]
    ret
logarithmZero ENDP
ENDIF

IFDEF BUILD_powerZeroBase
; Classify the exponent parity and choose signed zero or a pole result for a zero base.
EXTERN classifyIntegerParity:BYTE
EXTERN positiveInfinity:BYTE
.code
PUBLIC powerZeroBase
powerZeroBase PROC
    call near ptr classifyIntegerParity
    fstp st(0)
    fstp st(0)
    or cl,cl
    jne short negativeExponent
    fldz
    cmp eax,1
    jne short returnResult
    or ch,ch
    je short returnResult
    fchs
returnResult:
    ret
negativeExponent:
    mov byte ptr [ebp-144],2
    fld tbyte ptr [positiveInfinity]
    cmp eax,1
    jne short returnResult
    or ch,ch
    je short returnResult
    fchs
    jmp short returnResult
powerZeroBase ENDP
ENDIF

IFDEF BUILD_tangentFinite
; Evaluate FPTAN and remove the extra one it pushes. On incomplete range reduction, enter the shared error path.
EXTERN mathDomainResult:BYTE
.code
PUBLIC tangentFinite
tangentFinite PROC
    fptan
    wait
    fnstsw ax
    fstp st(0)
    sahf
    jp short block_b
    ret
block_b:
    mov byte ptr [ebp-144],5
    jmp near ptr mathDomainResult
tangentFinite ENDP
ENDIF

IFDEF BUILD_unwindNestedFrames
; Save the active exception registration across RtlUnwind, clear the unwinding flag, and reinstall the saved registration.
EXTERN rtlUnwindThunk:BYTE
.code
PUBLIC unwindNestedFrames
unwindNestedFrames PROC
    push ebp
    mov ebp,esp
    sub esp,8
    push ebx
    push esi
    push edi
    mov eax,dword ptr fs:[00000000h]
    mov dword ptr [ebp-8],eax
    mov dword ptr [ebp-4],offset unwindContinuation
    push 0
    mov eax,dword ptr [ebp+0Ch]
    push eax
    mov eax,dword ptr [ebp-4]
    push eax
    mov eax,dword ptr [ebp+8]
    push eax
    call near ptr rtlUnwindThunk
unwindContinuation:
    mov eax,dword ptr [ebp+0Ch]
    and dword ptr [eax+4],0FFFFFFFDh
    mov eax,dword ptr fs:[00000000h]
    mov ebx,dword ptr [ebp-8]
    mov dword ptr [ebx],eax
    mov dword ptr fs:[00000000h],ebx
    jmp near ptr done
done:
    pop edi
    pop esi
    pop ebx
    leave
    ret 8
unwindNestedFrames ENDP
ENDIF

IFDEF BUILD_invokeTranslator
; Install a guarded exception translator, dispatch it and restore the x86 exception chain.
EXTERN translatorFrameGuard:BYTE
EXTERN translatorCallback:BYTE
.code
PUBLIC invokeTranslator
invokeTranslator PROC
    push ebp
    mov ebp,esp
    sub esp,34h
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-28h],0
    mov dword ptr [ebp-24h],offset translatorFrameGuard
    mov eax,dword ptr [ebp+18h]
    mov dword ptr [ebp-20h],eax
    mov eax,dword ptr [ebp+0Ch]
    mov dword ptr [ebp-1Ch],eax
    mov eax,dword ptr [ebp+1Ch]
    mov dword ptr [ebp-18h],eax
    mov eax,dword ptr [ebp+20h]
    mov dword ptr [ebp-14h],eax
    mov dword ptr [ebp-10h],0
    mov dword ptr [ebp-0Ch],0
    mov dword ptr [ebp-8],0
    mov dword ptr [ebp-4],0
    mov dword ptr [ebp-10h],offset block_97
    mov dword ptr [ebp-0Ch],esp
    mov dword ptr [ebp-8],ebp
    mov eax,dword ptr fs:[00000000h]
    mov dword ptr [ebp-28h],eax
    lea eax,[ebp-28h]
    mov dword ptr fs:[00000000h],eax
    mov dword ptr [ebp-34h],1
    mov eax,dword ptr [ebp+8]
    mov dword ptr [ebp-30h],eax
    mov eax,dword ptr [ebp+10h]
    mov dword ptr [ebp-2Ch],eax
    lea eax,[ebp-30h]
    push eax
    mov eax,dword ptr [ebp+8]
    mov eax,dword ptr [eax]
    push eax
    call dword ptr [translatorCallback]
    add esp,8
    mov dword ptr [ebp-34h],0
block_97:
    cmp dword ptr [ebp-4],0
    je near ptr block_bb
    mov ebx,dword ptr fs:[00000000h]
    mov eax,dword ptr [ebx]
    mov ebx,dword ptr [ebp-28h]
    mov dword ptr [ebx],eax
    mov dword ptr fs:[00000000h],ebx
    jmp near ptr block_c4
block_bb:
    mov eax,dword ptr [ebp-28h]
    mov dword ptr fs:[00000000h],eax
block_c4:
    mov eax,dword ptr [ebp-34h]
    jmp near ptr block_cc
block_cc:
    pop edi
    pop esi
    pop ebx
    leave
    ret
invokeTranslator ENDP
ENDIF

IFDEF BUILD_translatorFrameGuard
; Handle the translator unwind flag and resume with the guarded stack and frame.
EXTERN frameHandler:BYTE
EXTERN nestedUnwind:BYTE
.code
PUBLIC translatorFrameGuard
translatorFrameGuard PROC
    push ebp
    mov ebp,esp
    push ebx
    push esi
    cld
    mov esi,dword ptr [ebp+8]
    test byte ptr [esi+4],66h
    je short block_22
    mov eax,dword ptr [ebp+0Ch]
    pop esi
    pop ebx
    pop ebp
    mov dword ptr [eax+24h],1
    mov eax,1
    ret
block_22:
    push 1
    mov eax,dword ptr [ebp+0Ch]
    mov ecx,dword ptr [eax+14h]
    mov edx,dword ptr [eax+10h]
    push ecx
    push edx
    mov ecx,dword ptr [eax+8]
    mov edx,dword ptr [ebp+10h]
    push ecx
    push 0
    push edx
    mov ecx,dword ptr [eax+0Ch]
    push ecx
    push esi
    call near ptr frameHandler
    add esp,20h
    mov ecx,dword ptr [ebp+0Ch]
    cmp dword ptr [ecx+24h],0
    jne short block_56
    push esi
    push ecx
    call near ptr nestedUnwind
block_56:
    mov ebx,dword ptr [ebp+0Ch]
    mov esp,dword ptr [ebx+1Ch]
    mov ebp,dword ptr [ebx+20h]
    jmp dword ptr [ebx+18h]
translatorFrameGuard ENDP
ENDIF

IFDEF BUILD_destroyVector
; Walk the array backwards, invoking each destructor with ECX pointing at its element.
EXTERN runtimeAddress524470:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress5106e0:BYTE
.code
PUBLIC destroyVector
destroyVector PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress524470
    push offset exceptionHandler3
    push eax
    xor eax,eax
    mov dword ptr fs:[00000000h],esp
    mov ecx,dword ptr [ebp+10h]
    imul ecx,dword ptr [ebp+0Ch]
    sub esp,0Ch
    add dword ptr [ebp+8],ecx
    mov dword ptr [ebp-1Ch],eax
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-4],eax
    dec dword ptr [ebp+10h]
    js short block_4b
block_3a:
    mov eax,dword ptr [ebp+0Ch]
    sub dword ptr [ebp+8],eax
    mov ecx,dword ptr [ebp+8]
    call dword ptr [ebp+14h]
    dec dword ptr [ebp+10h]
    jns short block_3a
block_4b:
    mov dword ptr [ebp-1Ch],1
    mov dword ptr [ebp-4],0FFFFFFFFh
    call near ptr runtimeAddress5106e0
    mov eax,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],eax
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret 10h
destroyVector ENDP
ENDIF

IFDEF BUILD_unwindVector
; Invoke remaining element destructors while unwinding a partially constructed array.
EXTERN runtimeAddress524480:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress510780:BYTE
.code
PUBLIC unwindVector
unwindVector PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress524480
    push offset exceptionHandler3
    push eax
    mov dword ptr fs:[00000000h],esp
    sub esp,8
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-18h],esp
    mov dword ptr [ebp-4],0
    mov ebx,dword ptr [ebp+10h]
    dec ebx
    mov dword ptr [ebp+10h],ebx
    js short block_5e
    mov esi,dword ptr [ebp+8]
    mov edi,dword ptr [ebp+0Ch]
block_3c:
    sub esi,edi
    mov dword ptr [ebp+8],esi
    mov ecx,esi
    call dword ptr [ebp+14h]
    dec ebx
    mov dword ptr [ebp+10h],ebx
    jns short block_3c
    jmp short block_5e
    mov eax,dword ptr [ebp-14h]
    push eax
    call near ptr runtimeAddress510780
    add esp,4
    ret
    mov esp,dword ptr [ebp-18h]
block_5e:
    mov dword ptr [ebp-4],0FFFFFFFFh
    mov eax,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],eax
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret 10h
unwindVector ENDP
ENDIF

IFDEF BUILD_constructVector
; Advance the element pointer after each successful constructor and track progress for cleanup.
EXTERN runtimeAddress5244a8:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress511220:BYTE
.code
PUBLIC constructVector
constructVector PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress5244a8
    push offset exceptionHandler3
    push eax
    xor eax,eax
    mov dword ptr fs:[00000000h],esp
    sub esp,10h
    mov dword ptr [ebp-20h],eax
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-4],eax
    mov dword ptr [ebp-1Ch],eax
    mov esi,dword ptr [ebp+10h]
    cmp esi,eax
    jle short block_4b
    mov edi,dword ptr [ebp+14h]
block_38:
    mov ecx,dword ptr [ebp+8]
    call edi
    mov eax,dword ptr [ebp+0Ch]
    add dword ptr [ebp+8],eax
    inc dword ptr [ebp-1Ch]
    cmp esi,dword ptr [ebp-1Ch]
    jg short block_38
block_4b:
    mov dword ptr [ebp-20h],1
    mov dword ptr [ebp-4],0FFFFFFFFh
    call near ptr runtimeAddress511220
    mov eax,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],eax
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret 14h
constructVector ENDP
ENDIF

IFDEF BUILD_unwindToState
; Walk the exception state map, running handlers in the parent frame.
EXTERN runtimeAddress5244b8:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN inconsistentRuntime:BYTE
EXTERN parentFrameCall:BYTE
EXTERN runtimeAddress511a00:BYTE
.code
PUBLIC unwindToState
unwindToState PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress5244b8
    push offset exceptionHandler3
    push eax
    mov eax,dword ptr [ebp+8]
    mov dword ptr fs:[00000000h],esp
    add eax,8
    sub esp,14h
    mov ecx,dword ptr [eax]
    mov dword ptr [ebp-20h],eax
    mov dword ptr [ebp-1Ch],ecx
    push ebx
    cmp ecx,dword ptr [ebp+14h]
    push esi
    push edi
    mov dword ptr [ebp-18h],esp
    je short block_a9
block_39:
    cmp dword ptr [ebp-1Ch],0FFFFFFFFh
    jle short block_4a
    mov eax,dword ptr [ebp+10h]
    mov ecx,dword ptr [ebp-1Ch]
    cmp dword ptr [eax+4],ecx
    jg short block_4f
block_4a:
    call near ptr inconsistentRuntime
block_4f:
    mov dword ptr [ebp-4],0
    mov eax,dword ptr [ebp+10h]
    mov eax,dword ptr [eax+8]
    mov ecx,dword ptr [ebp-1Ch]
    mov eax,dword ptr [eax+ecx*8+4]
    mov dword ptr [ebp-24h],eax
    test eax,eax
    je short block_8e
    push 103h
    mov eax,dword ptr [ebp+8]
    push eax
    mov eax,dword ptr [ebp-24h]
    push eax
    call near ptr parentFrameCall
    jmp short block_8e
    mov eax,dword ptr [ebp-14h]
    push eax
    call near ptr runtimeAddress511a00
    add esp,4
    ret
    mov esp,dword ptr [ebp-18h]
block_8e:
    mov dword ptr [ebp-4],0FFFFFFFFh
    mov eax,dword ptr [ebp+10h]
    mov ecx,dword ptr [ebp-1Ch]
    mov edx,dword ptr [eax+8]
    mov eax,dword ptr [edx+ecx*8]
    mov dword ptr [ebp-1Ch],eax
    cmp eax,dword ptr [ebp+14h]
    jne short block_39
block_a9:
    mov eax,dword ptr [ebp+14h]
    cmp dword ptr [ebp-1Ch],eax
    je short block_b6
    call near ptr inconsistentRuntime
block_b6:
    mov eax,dword ptr [ebp-1Ch]
    mov ecx,dword ptr [ebp-20h]
    pop edi
    pop esi
    pop ebx
    mov dword ptr [ecx],eax
    mov eax,dword ptr [ebp-10h]
    mov esp,ebp
    mov dword ptr fs:[00000000h],eax
    pop ebp
    ret
unwindToState ENDP
ENDIF

IFDEF BUILD_invokeCatch
; Run the catch handler and restore the prior exception context on return.
EXTERN runtimeAddress5244c8:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress555f9c:BYTE
EXTERN runtimeAddress555fa0:BYTE
EXTERN runtimeAddress50e270:BYTE
EXTERN runtimeAddress511bd0:BYTE
EXTERN localUnwind:BYTE
EXTERN abnormalTermination:BYTE
EXTERN destroyException:BYTE
.code
PUBLIC invokeCatch
invokeCatch PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress5244c8
    push offset exceptionHandler3
    push eax
    mov edx,dword ptr [ebp+18h]
    mov dword ptr fs:[00000000h],esp
    sub esp,20h
    mov ecx,dword ptr [ebp+0Ch]
    mov dword ptr [ebp-1Ch],edx
    push ebx
    push esi
    push edi
    lea eax,[ecx-4]
    mov dword ptr [ebp-18h],esp
    mov dword ptr [ebp-20h],eax
    mov esi,dword ptr [eax]
    mov eax,dword ptr [runtimeAddress555f9c]
    mov dword ptr [ebp-2Ch],esi
    mov dword ptr [ebp-28h],eax
    mov esi,dword ptr [runtimeAddress555fa0]
    mov eax,dword ptr [ebp+8]
    mov dword ptr [ebp-24h],esi
    mov dword ptr [runtimeAddress555f9c],eax
    mov esi,dword ptr [ebp+10h]
    mov dword ptr [runtimeAddress555fa0],esi
    xor esi,esi
    mov dword ptr [ebp-4],1
    mov eax,dword ptr [ebp+20h]
    push eax
    mov eax,dword ptr [ebp+1Ch]
    push eax
    push edx
    mov eax,dword ptr [ebp+14h]
    push eax
    push ecx
    call near ptr runtimeAddress50e270
    add esp,14h
    mov dword ptr [ebp-1Ch],eax
    mov dword ptr [ebp-4],0FFFFFFFFh
    call block_c5
    mov eax,dword ptr [ebp-1Ch]
block_8d:
    mov ecx,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],ecx
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret
    mov eax,dword ptr [ebp-14h]
    push eax
    call near ptr runtimeAddress511bd0
    add esp,4
    ret
    mov esp,dword ptr [ebp-18h]
    xor esi,esi
    mov dword ptr [ebp-1Ch],esi
    push 0FFFFFFFFh
    lea eax,[ebp-10h]
    push eax
    call near ptr localUnwind
    add esp,8
    mov eax,esi
    jmp short block_8d
block_c5:
    mov eax,dword ptr [ebp-2Ch]
    mov ecx,dword ptr [ebp-20h]
    mov dword ptr [ecx],eax
    mov eax,dword ptr [ebp-28h]
    mov dword ptr [runtimeAddress555f9c],eax
    mov eax,dword ptr [ebp-24h]
    mov dword ptr [runtimeAddress555fa0],eax
    mov eax,dword ptr [ebp+8]
    cmp dword ptr [eax],0E06D7363h
    jne short block_10f
    cmp dword ptr [eax+10h],3
    jne short block_10f
    cmp dword ptr [eax+14h],19930520h
    jne short block_10f
    cmp dword ptr [ebp-1Ch],0
    je short block_10f
    call near ptr abnormalTermination
    push eax
    mov eax,dword ptr [ebp+8]
    push eax
    call near ptr destroyException
    add esp,8
block_10f:
    ret
invokeCatch ENDP
ENDIF

IFDEF BUILD_buildCatch
; Bind or copy the exception object according to the catch type and pointer adjustments.
EXTERN runtimeAddress5244e0:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress5174f0:BYTE
EXTERN runtimeAddress517510:BYTE
EXTERN runtimeAddress511e80:BYTE
EXTERN copyMemory:BYTE
EXTERN runtimeAddress517530:BYTE
EXTERN runtimeAddress50e1c0:BYTE
EXTERN runtimeAddress50e1b0:BYTE
EXTERN inconsistentRuntime:BYTE
EXTERN terminateRuntime:BYTE
.code
PUBLIC buildCatch
buildCatch PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress5244e0
    push offset exceptionHandler3
    push eax
    mov edx,dword ptr [ebp+10h]
    mov dword ptr fs:[00000000h],esp
    mov eax,dword ptr [edx+4]
    sub esp,8
    test eax,eax
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-18h],esp
    je near ptr block_1ee
    cmp byte ptr [eax+8],0
    je near ptr block_1ee
    mov eax,dword ptr [edx+8]
    test eax,eax
    je near ptr block_1ee
    mov ecx,dword ptr [ebp+0Ch]
    lea esi,[eax+ecx+0Ch]
    mov dword ptr [ebp-4],0
    test byte ptr [edx],8
    je short block_a4
    mov ebx,dword ptr [ebp+8]
    push 1
    mov eax,dword ptr [ebx+18h]
    push eax
    call near ptr runtimeAddress5174f0
    add esp,8
    test eax,eax
    je near ptr block_1d2
    push 1
    push esi
    call near ptr runtimeAddress517510
    add esp,8
    test eax,eax
    je near ptr block_1d2
    mov eax,dword ptr [ebx+18h]
    mov dword ptr [esi],eax
    mov edi,dword ptr [ebp+14h]
    add edi,8
    push edi
    push eax
    call near ptr runtimeAddress511e80
    add esp,8
    mov dword ptr [esi],eax
    jmp near ptr block_1e7
block_a4:
    mov edi,dword ptr [ebp+14h]
    test byte ptr [edi],1
    je short block_111
    mov ebx,dword ptr [ebp+8]
    push 1
    mov eax,dword ptr [ebx+18h]
    push eax
    call near ptr runtimeAddress5174f0
    add esp,8
    test eax,eax
    je near ptr block_1d2
    push 1
    push esi
    call near ptr runtimeAddress517510
    add esp,8
    test eax,eax
    je near ptr block_1d2
    mov eax,dword ptr [edi+14h]
    push eax
    mov eax,dword ptr [ebx+18h]
    push eax
    push esi
    call near ptr copyMemory
    add esp,0Ch
    cmp dword ptr [edi+14h],4
    jne near ptr block_1e7
    mov eax,dword ptr [esi]
    test eax,eax
    je near ptr block_1e7
    add edi,8
    push edi
    push eax
    call near ptr runtimeAddress511e80
    add esp,8
    mov dword ptr [esi],eax
    jmp near ptr block_1e7
block_111:
    cmp dword ptr [edi+18h],0
    mov ebx,dword ptr [ebp+8]
    push 1
    mov eax,dword ptr [ebx+18h]
    push eax
    jne short block_166
    call near ptr runtimeAddress5174f0
    add esp,8
    test eax,eax
    je near ptr block_1d2
    push 1
    push esi
    call near ptr runtimeAddress517510
    add esp,8
    test eax,eax
    je near ptr block_1d2
    mov eax,dword ptr [edi+14h]
    push eax
    add edi,8
    push edi
    mov eax,dword ptr [ebx+18h]
    push eax
    call near ptr runtimeAddress511e80
    add esp,8
    push eax
    push esi
    call near ptr copyMemory
    add esp,0Ch
    jmp near ptr block_1e7
block_166:
    call near ptr runtimeAddress5174f0
    add esp,8
    test eax,eax
    je short block_1d2
    push 1
    push esi
    call near ptr runtimeAddress517510
    add esp,8
    test eax,eax
    je short block_1d2
    mov eax,dword ptr [edi+18h]
    push eax
    call near ptr runtimeAddress517530
    add esp,4
    test eax,eax
    je short block_1d2
    test byte ptr [edi],4
    je short block_1b5
    push 1
    lea eax,[edi+8]
    push eax
    mov eax,dword ptr [ebx+18h]
    push eax
    call near ptr runtimeAddress511e80
    add esp,8
    push eax
    mov eax,dword ptr [edi+18h]
    push eax
    push esi
    call near ptr runtimeAddress50e1c0
    jmp short block_1e7
block_1b5:
    lea eax,[edi+8]
    push eax
    mov eax,dword ptr [ebx+18h]
    push eax
    call near ptr runtimeAddress511e80
    add esp,8
    push eax
    mov eax,dword ptr [edi+18h]
    push eax
    push esi
    call near ptr runtimeAddress50e1b0
    jmp short block_1e7
block_1d2:
    call near ptr inconsistentRuntime
    jmp short block_1e7
    mov eax,1
    ret
    mov esp,dword ptr [ebp-18h]
    call near ptr terminateRuntime
block_1e7:
    mov dword ptr [ebp-4],0FFFFFFFFh
block_1ee:
    mov eax,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],eax
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret
buildCatch ENDP
ENDIF

IFDEF BUILD_destroyException
; Call the destructor recorded for the exception and handle nested failures.
EXTERN runtimeAddress5244f0:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress50e1a0:BYTE
EXTERN terminateRuntime:BYTE
.code
PUBLIC destroyException
destroyException PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress5244f0
    push offset exceptionHandler3
    push eax
    mov ecx,dword ptr [ebp+8]
    mov dword ptr fs:[00000000h],esp
    sub esp,8
    test ecx,ecx
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-18h],esp
    je short block_61
    mov eax,dword ptr [ecx+1Ch]
    mov eax,dword ptr [eax+4]
    test eax,eax
    je short block_61
    mov dword ptr [ebp-4],0
    push eax
    mov eax,dword ptr [ecx+18h]
    push eax
    call near ptr runtimeAddress50e1a0
    jmp short block_5a
    cmp byte ptr [ebp+0Ch],1
    sbb eax,eax
    inc eax
    ret
    mov esp,dword ptr [ebp-18h]
    call near ptr terminateRuntime
block_5a:
    mov dword ptr [ebp-4],0FFFFFFFFh
block_61:
    mov eax,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],eax
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret
destroyException ENDP
ENDIF

IFDEF BUILD_terminateRuntime
; Invoke the termination handler under an exception guard and abort.
EXTERN runtimeAddress524500:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress555fb4:BYTE
EXTERN runtimeAddress511f6d:BYTE
.code
PUBLIC terminateRuntime
terminateRuntime PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress524500
    push offset exceptionHandler3
    push eax
    mov dword ptr fs:[00000000h],esp
    sub esp,8
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-18h],esp
    mov dword ptr [ebp-4],0
    mov eax,dword ptr [runtimeAddress555fb4]
    test eax,eax
    je short block_51
    mov dword ptr [ebp-4],1
    call eax
    jmp short block_4a
    mov eax,1
    ret
    mov esp,dword ptr [ebp-18h]
block_4a:
    mov dword ptr [ebp-4],0
block_51:
    mov dword ptr [ebp-4],0FFFFFFFFh
    call near ptr runtimeAddress511f6d
    mov eax,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],eax
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret
terminateRuntime ENDP
ENDIF

IFDEF BUILD_inconsistentRuntime
; Invoke the inconsistency handler under an exception guard and terminate.
EXTERN runtimeAddress524518:BYTE
EXTERN exceptionHandler3:BYTE
EXTERN runtimeAddress555fbc:BYTE
EXTERN runtimeAddress511fed:BYTE
.code
PUBLIC inconsistentRuntime
inconsistentRuntime PROC
    mov eax,dword ptr fs:[00000000h]
    push ebp
    mov ebp,esp
    push 0FFFFFFFFh
    push offset runtimeAddress524518
    push offset exceptionHandler3
    push eax
    mov dword ptr fs:[00000000h],esp
    sub esp,8
    push ebx
    push esi
    push edi
    mov dword ptr [ebp-18h],esp
    mov dword ptr [ebp-4],0
    mov eax,dword ptr [runtimeAddress555fbc]
    test eax,eax
    je short block_51
    mov dword ptr [ebp-4],1
    call eax
    jmp short block_4a
    mov eax,1
    ret
    mov esp,dword ptr [ebp-18h]
block_4a:
    mov dword ptr [ebp-4],0
block_51:
    mov dword ptr [ebp-4],0FFFFFFFFh
    call near ptr runtimeAddress511fed
    mov eax,dword ptr [ebp-10h]
    pop edi
    mov dword ptr fs:[00000000h],eax
    pop esi
    pop ebx
    mov esp,ebp
    pop ebp
    ret
inconsistentRuntime ENDP
ENDIF

END
