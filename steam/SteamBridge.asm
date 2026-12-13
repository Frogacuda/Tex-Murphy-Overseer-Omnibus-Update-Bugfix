; Steam OVERSEER.EXE, SHA-256 5635781f506e953b06df0e28aad2c810bb02d2d64470a158614cbed927e43cfc
; Addressed fragments for comparison only. Each site continues in its
; original caller. The individually assembled fragments are not an EXE.
.386
.model flat
option casemap:none

TexClose EQU 005F3128h
TexSize EQU 005F312Ch
TexInit EQU 005F3130h
TexPlaying EQU 005F3134h
TexPause EQU 005F3138h
TexRun EQU 005F313Ch
TexDirectDraw EQU 005F3144h
TexPrimary EQU 005F3148h
TexVolume EQU 005F314Ch
TexWindow EQU 005F3150h
TexRepaint EQU 005F3158h
DisplayObject EQU 00564F14h

.code
site MACRO id
 PUBLIC id
 id LABEL NEAR
ENDM
padding MACRO count
 REPT count
  nop
 ENDM
ENDM

site VA00436254
 lea eax,[ebp-14h]             ; output RECT
 push eax
 padding 23
 call DWORD PTR ds:[TexSize]

site VA00436A90
 padding 26
 call DWORD PTR ds:[TexRun]

site VA00436B3D
 padding 26
 call DWORD PTR ds:[TexPause]

site VA00436BF3
 padding 26
 call DWORD PTR ds:[TexRun]    ; resume

site VA00437267
 lea eax,[ebp-10h]
 push eax
 padding 23
 call DWORD PTR ds:[TexPlaying]

site VA004378E8
 padding 3
 push eax                     ; raw volume
 padding 23
 call DWORD PTR ds:[TexVolume]

; Suppressed MCI commands report success in eax.
site VA00437CBA
 xor eax,eax
 padding 31
site VA00437D6B
 xor eax,eax
 padding 31
site VA00437DB6
 push ecx                     ; saved RECT argument for SetWindow
 xor eax,eax
 padding 30
site VA00437E1F
 push eax                     ; selected window
 padding 26
 call DWORD PTR ds:[TexWindow]

site VA0043838E
 jmp NEAR PTR $+(00529F51h-0043838Eh)
 padding 19
site VA0043840D
 padding 20
 call DWORD PTR ds:[TexClose]

; SmackDDSurfaceType result test falls through unconditionally.
site VA0046EEE6
 padding 6

site VA004BC1B6
 jmp NEAR PTR $+(00529F84h-004BC1B6h)

site VA004E7D00
 jmp SHORT $+36h
site VA004E7D13
 jmp SHORT $+23h
 padding 33
site VA004E7D95
 mov eax,[ebp-10h]
 mov eax,[eax]
 push eax
 call DWORD PTR ds:[TexRepaint] ; despite the name, destroys the window
 padding 29

; Added code resides in the last raw sector of .text past VirtualSize.
site VA00529F51
 mov eax,DWORD PTR ds:[DisplayObject]
 mov eax,[eax+8]
 push eax
 call DWORD PTR ds:[TexDirectDraw]
 mov eax,DWORD PTR ds:[DisplayObject]
 mov eax,[eax+0Ch]
 push eax
 call DWORD PTR ds:[TexPrimary]
 mov eax,[ebp+10h]
 push eax
 xor eax,eax
 inc eax
 mov [ebp-50h],eax            ; placeholder MCI device ID
 call DWORD PTR ds:[TexInit]
 jmp NEAR PTR $+(004383A6h-00529F7Fh)

site VA00529F84
 mov eax,DWORD PTR ds:[0055E4ECh]
 cmp eax,0055C518h
 jne keepOriginal
 mov eax,00529F96h
keepOriginal:
 ret

site VA00529F96
nextPixel:
 mov eax,[esi]
 and eax,00FCFCFCh
 cmp eax,[ebp+0D0h]
 je transparent
 mov eax,[esi]
 mov [edi],eax
transparent:
 add edi,4
 mov eax,[ebp+0DCh]
 add ebx,[ebp+0D8h]
 adc eax,0
 lea esi,[esi+eax*4]
 dec ecx
 jnz nextPixel
 ret
site EndFragments
END
