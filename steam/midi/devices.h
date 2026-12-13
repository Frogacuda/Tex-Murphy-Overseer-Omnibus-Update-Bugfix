#pragma once
#include <string>
#include <vector>
namespace outputs
{
struct Device
{
    UINT port;
    std::string name;
};
using Devices = std::vector<Device>;
inline Devices enumerate()
{
    Devices out;
    auto n = midiOutGetNumDevs();
    for (UINT i = 0; i < n; ++i)
    {
        MIDIOUTCAPSA caps{};
        if (midiOutGetDevCapsA(i, &caps, sizeof caps))
            continue;
        std::string name = caps.szPname;
        for (auto &d : out)
            if (d.name == name)
                name = std::string(caps.szPname) + " (" + std::to_string(i + 1) + ")";
        out.push_back({i, name});
    }
    return out;
}
inline int choose(const Devices &list, const char *name)
{
    int fallback = list.empty() ? -1 : 0;
    for (int i = 0; i < int(list.size()); i++)
    {
        if (!_stricmp(list[i].name.c_str(), name))
            return i;
        if (!_stricmp(list[i].name.c_str(), "Microsoft GS Wavetable Synth"))
            fallback = i;
    }
    return fallback;
}
inline std::wstring path()
{
    wchar_t dir[MAX_PATH]{};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH);
    return n && n + 40 < MAX_PATH ? std::wstring(dir) + L"\\Overseer-Presentation.ini" : L"";
}
inline std::string preference()
{
    wchar_t wide[80]{};
    char name[160]{};
    auto file = path();
    if (!file.empty())
        GetPrivateProfileStringW(L"Audio", L"MIDI", L"", wide, 80, file.c_str());
    WideCharToMultiByte(CP_ACP, 0, wide, -1, name, sizeof name, nullptr, nullptr);
    return name;
}
inline bool save(const char *name)
{
    wchar_t wide[80]{};
    auto file = path();
    return !file.empty() && MultiByteToWideChar(CP_ACP, 0, name, -1, wide, 80) &&
           WritePrivateProfileStringW(L"Audio", L"MIDI", wide, file.c_str());
}
} // namespace outputs
