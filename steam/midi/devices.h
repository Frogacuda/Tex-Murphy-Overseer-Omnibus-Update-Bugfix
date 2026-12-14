#pragma once
#include <mmsystem.h>
#include "../settings.h"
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
constexpr UINT recordedPort = UINT(-2);
inline std::wstring folder()
{
    wchar_t path[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return {};
    auto slash = wcsrchr(path, L'\\');
    if (!slash) return {};
    return std::wstring(path, slash + 1) + L"DATA\\HQMUSIC\\";
}
struct Cue { unsigned ticks; const wchar_t *file; };
constexpr Cue catalog[] = {{41371,L"ALCATRAZ.flac"},{12126,L"ANASAZI.flac"},{16319,L"BAKSRCH.flac"},
    {20022,L"GIDEON.flac"},{39865,L"LABSRCH.flac"},{44185,L"LAWORDER.flac"},
    {22080,L"PITHEME1.flac"},{28042,L"PITHEME2.flac"}};

inline bool hasRecordings()
{
    const auto dir = folder();
    if (dir.empty()) return false;
    // Partial installs still work. Missing cues use the normal MIDI path.
    for (const auto &cue : catalog)
    {
        WIN32_FILE_ATTRIBUTE_DATA info{};
        if (GetFileAttributesExW((dir + cue.file).c_str(), GetFileExInfoStandard, &info) &&
            !(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && info.nFileSizeLow >= 42)
            return true;
    }
    return false;
}
inline Devices enumerate(bool recordings = true)
{
    Devices out;
    if (recordings && hasRecordings())
        out.push_back({recordedPort, "HQ Remastered"});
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
        if (list.front().port != recordedPort && !_stricmp(list[i].name.c_str(), "Microsoft GS Wavetable Synth"))
            fallback = i;
    }
    return fallback;
}
inline std::string preference()
{
    wchar_t wide[80]{};
    char name[160]{};
    const auto &file = settings::path();
    if (!file.empty())
        GetPrivateProfileStringW(L"Audio", L"MIDI", L"", wide, 80, file.c_str());
    WideCharToMultiByte(CP_ACP, 0, wide, -1, name, sizeof name, nullptr, nullptr);
    return name;
}
inline bool save(const char *name)
{
    wchar_t wide[80]{};
    const auto &file = settings::path();
    return !file.empty() && MultiByteToWideChar(CP_ACP, 0, name, -1, wide, 80) &&
           WritePrivateProfileStringW(L"Audio", L"MIDI", wide, file.c_str());
}
} // namespace outputs
