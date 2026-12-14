// Initialize the modern C++ runtime before entering the recovered game's CRT.
#define WIN32_LEAN_AND_MEAN
#include "startup.h"
int WINAPI WinMain(_In_ HINSTANCE module, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
    if (!startup::checkCompatibility())
        return 0;
    auto entry=reinterpret_cast<int (__cdecl *)()>(reinterpret_cast<unsigned char *>(module)+0x11b2d0);
    return entry();
}
