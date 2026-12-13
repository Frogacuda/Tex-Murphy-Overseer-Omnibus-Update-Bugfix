#pragma pack(1)
#if RETAIL_ROUTINE == 0x4b8380
struct Bgr { unsigned char blue,green,red; };
union Pixel { unsigned value; unsigned char channels[4]; };
struct MaskSurface { char prefix[0x90]; Pixel pixel; Pixel fromColor(Bgr); Pixel fromRgb(int,int,int); };
Pixel MaskSurface::fromRgb(int red,int green,int blue)
{
    pixel.value=0;
    if(red > 77 && green > 153 && blue > 26) pixel.channels[0]=1;
    else pixel.channels[0]=0;
    return pixel;
}
#endif

#if RETAIL_ROUTINE == 0x4b8300
struct Bgr { unsigned char blue,green,red; };
union Pixel { unsigned value; unsigned char channels[4]; };
struct MaskSurface { char prefix[0x90]; Pixel pixel; Pixel fromColor(Bgr); Pixel fromRgb(int,int,int); };
Pixel MaskSurface::fromColor(Bgr color)
{
    pixel.value=0;
    if(color.red > 77 && color.green > 153 && color.blue > 26) pixel.channels[0]=1;
    else pixel.channels[0]=0;
    return pixel;
}
#endif

#if RETAIL_ROUTINE == 0x41ee60
extern "C" __declspec(dllimport) int __stdcall SetKeyboardState(unsigned char*);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
extern "C" void clearKeyboard(unsigned flags)
{
    if (!(flags&1)) { unsigned char state[256]; memset(state,0,sizeof(state)); SetKeyboardState(state); }
    if (!(flags&2)) { for(int key=0;key<256;++key) GetAsyncKeyState(key); }
}
#endif
