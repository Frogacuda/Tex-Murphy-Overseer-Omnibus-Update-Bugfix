#pragma once
#include <windows.h>
#include <cwchar>

namespace startup
{
// A launcher can pass a list of layers to its child process. Match only
// complete layer names. A setting on another executable is irrelevant.
inline bool legacyWindows(const OSVERSIONINFOA &os, const wchar_t *layers)
{
    if (os.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS && os.dwMajorVersion == 4)
        return true;
    while (layers && *layers)
    {
        layers += std::wcsspn(layers, L" \t\r\n");
        auto length = std::wcscspn(layers, L" \t\r\n");
        if (length == 5 && (!_wcsnicmp(layers, L"WIN95", length) || !_wcsnicmp(layers, L"WIN98", length)))
            return true;
        layers += length;
    }
    return false;
}

inline bool confirm(const OSVERSIONINFOA &os, const wchar_t *layers)
{
    if (!legacyWindows(os, layers))
        return true;

    constexpr auto message =
        L"Windows 95/98 compatibility mode can cause crashes or interfere with video and sound.\n\n"
        L"Choose No to exit. In the game folder, right-click the executable you launched and select "
        L"Properties > Compatibility. Clear \"Run this program in compatibility mode for\" and select Apply. "
        L"If the option is locked, check \"Change settings for all users\".\n\n"
        L"If Steam or GOG restores the setting, try launching the Omnibus Fix executable directly "
        L"from the game folder.\n\nContinue anyway?";
    return MessageBoxW(nullptr, message, L"Tex Murphy: Overseer - Compatibility mode",
                       MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2 | MB_SETFOREGROUND) == IDYES;
}

inline bool checkCompatibility()
{
    // We want the version Windows presents to this game, including version
    // emulation. A host OS feature test would answer a different question.
    OSVERSIONINFOA os{};
    os.dwOSVersionInfoSize = sizeof(os);
#pragma warning(push)
#pragma warning(disable : 4996)
    GetVersionExA(&os);
#pragma warning(pop)
    wchar_t layers[1024]{};
    if (GetEnvironmentVariableW(L"__COMPAT_LAYER", layers, 1024) >= 1024)
        layers[0] = 0;
    return confirm(os, layers);
}
} // namespace startup
