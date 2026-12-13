// EAX points to 256 packed three-byte palette entries. The converters
// overwrite them in place and preserve the caller's general registers.

extern "C" void PackPalette555() {
    __asm {
        pushad
        mov esi,eax
        mov edi,eax
        mov ecx,256
    convert:
        lodsd
        shr eax,3
        shl al,3
        shl ax,3
        shr eax,6
        and eax,7fffh
        stosw
        dec esi
        loop convert
        popad
    }
}

extern "C" void PackReversedPalette555() {
    __asm {
        pushad
        mov esi,eax
        mov edi,eax
        mov ecx,256
    convert:
        lodsd
        ror ax,8
        ror eax,16
        ror ax,8
        ror eax,8
        shr eax,3
        shl al,3
        shl ax,3
        shr eax,6
        and eax,7fffh
        stosw
        dec esi
        loop convert
        popad
    }
}

extern "C" void PackPalette565() {
    __asm {
        pushad
        mov esi,eax
        mov edi,eax
        mov ecx,256
    convert:
        lodsd
        shr eax,3
        shl al,2
        shl ax,3
        shr eax,5
        stosw
        dec esi
        loop convert
        popad
    }
}

extern "C" void PackReversedPalette565() {
    __asm {
        pushad
        mov esi,eax
        mov edi,eax
        mov ecx,256
    convert:
        lodsd
        ror ax,8
        ror eax,16
        ror ax,8
        ror eax,8
        shr eax,3
        shl al,2
        shl ax,3
        shr eax,5
        stosw
        dec esi
        loop convert
        popad
    }
}

extern "C" void SwapPaletteRedBlue() {
    __asm {
        pushad
        mov esi,eax
        mov ecx,256
    convert:
        mov al,[esi]
        xchg al,[esi+2]
        mov [esi],al
        add esi,3
        loop convert
        popad
    }
}
