#include "window-layout.h"

#pragma pack(1)
struct GameFlagArray {
    unsigned char prefix[0x1ba6];
    unsigned words[1];
    int contains(int index);
    void set(int index);
};
int GameFlagArray::contains(int index)
{
    if (words[index / 32] & (1 << (index % 32))) return 1;
    return 0;
}
void GameFlagArray::set(int index)
{
    words[index / 32] |= 1 << (index % 32);
}

extern "C" __declspec(dllimport) unsigned __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);
extern "C" unsigned char readProfileInt(const char* section, const char* key, int fallback, unsigned* out, const char* file)
{
    *out = GetPrivateProfileIntA(section, key, fallback, file);
    if (*out == fallback) return 0;
    else return 1;
}

extern "C" unsigned short* findWord(unsigned short* start, unsigned short value, unsigned count)
{
    // The retail scan explicitly preserves ECX and EDI around REPNE SCASW.
    __asm {
        push ecx
        push edi
        movzx eax, value
        mov edi, start
        mov ecx, count
        cld
        repne scasw
        jne missing
        lea eax, [edi-2]
        jmp short done
    missing:
        xor eax, eax
    done:
        mov start, eax
        pop edi
        pop ecx
    }
    return start;
}

class CommandDialog4139F5 : public Dialog {
    virtual void OnCommand(Window*, int);
};
void CommandDialog4139F5::OnCommand(Window* control, int command)
{
    int id = control->GetID();
    switch (id) {
        case 1:
        case 2:
            if (command == 100) EndDialog(0);
            break;
    }
}


extern "C" void halfPixel(unsigned short* destination, const unsigned short* source)
{
    struct { unsigned short pixel, pad0, eighthMask, pad1, quarterMask, pad2; } channels;
    channels.pixel = *source;
    channels.pixel &= 0xf7de;
    channels.quarterMask = channels.pixel & 0xe79c;
    channels.eighthMask = channels.pixel & 0xc718;
    channels.pixel = channels.pixel / 2;
    *destination = channels.pixel;
}

extern "C" {
    extern int rasterLast, rasterCount, rasterPitch, rasterDoublePitch;
    extern int rasterNextPitch, rasterSource, rasterCurrent;
}
extern "C" void updateRasterDimensions()
{
    rasterCount = rasterLast + 1;
    rasterDoublePitch = rasterPitch * 2;
    rasterNextPitch = rasterPitch + 2;
    rasterCurrent = rasterSource;
}
