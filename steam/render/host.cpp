// Initialize the modern C++ runtime before entering the recovered game's CRT.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
int WINAPI WinMain(HINSTANCE module,HINSTANCE,LPSTR,int)
{
    auto entry=reinterpret_cast<int (__cdecl *)()>(reinterpret_cast<unsigned char *>(module)+0x11b2d0);
    return entry();
}
