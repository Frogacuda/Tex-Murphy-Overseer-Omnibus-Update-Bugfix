#pragma once
#include <string>
#include <vector>

namespace settings
{
// Build the entire profile beside its destination. Only the first process to
// publish it wins, even when two copies of the game start together.
inline bool importFile(const std::wstring &src, const wchar_t *dest, bool all)
{
    if (GetFileAttributesW(src.c_str()) == INVALID_FILE_ATTRIBUTES)
        return GetLastError() == ERROR_FILE_NOT_FOUND;
    HANDLE input = CreateFileW(src.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (input == INVALID_HANDLE_VALUE)
        return false;
    CloseHandle(input);
    constexpr DWORD cap = 32768;
    std::vector<wchar_t> names(cap), values(cap);
    if (GetPrivateProfileSectionNamesW(names.data(), cap, src.c_str()) >= cap - 2)
        return false;
    for (auto name = names.data(); *name; name += wcslen(name) + 1)
    {
        if (!all && _wcsicmp(name, L"Audio") && _wcsicmp(name, L"Presentation"))
            continue;
        DWORD n = GetPrivateProfileSectionW(name, values.data(), cap, src.c_str());
        if (n >= cap - 2 || (n && !WritePrivateProfileSectionW(name, values.data(), dest)))
            return false;
    }
    return true;
}

inline std::wstring prepare(const std::wstring &local, const std::wstring &game)
{
    const auto dir = local + L"\\Overseer";
    const auto file = dir + L"\\Tex.ini";
    if (file.size() >= MAX_PATH || (!CreateDirectoryW(dir.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS))
        return {};
    auto present = [&] {
        DWORD attrs = GetFileAttributesW(file.c_str());
        return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
    };
    if (present())
        return file;
    wchar_t tmp[MAX_PATH]{};
    if (!GetTempFileNameW(dir.c_str(), L"tex", 0, tmp))
        return {};
    HANDLE h = CreateFileW(tmp, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE)
    {
        // Win32 profile APIs use UTF-16 when a BOM is present.
        const wchar_t bom = 0xfeff;
        DWORD bytes = 0;
        bool ok = WriteFile(h, &bom, sizeof bom, &bytes, nullptr) && bytes == sizeof bom;
        CloseHandle(h);
        if (ok && importFile(game + L"\\Sentry.ini", tmp, true) &&
            importFile(game + L"\\Tex.ini", tmp, true) &&
            importFile(local + L"\\Overseer-Presentation.ini", tmp, false))
        {
            WritePrivateProfileStringW(nullptr, nullptr, nullptr, tmp);
            if (MoveFileExW(tmp, file.c_str(), MOVEFILE_WRITE_THROUGH))
                return file;
        }
    }
    DeleteFileW(tmp);
    return present() ? file : std::wstring{};
}

inline const std::wstring &path()
{
    static const std::wstring file = []() -> std::wstring {
        wchar_t local[MAX_PATH]{}, module[MAX_PATH]{};
        DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
        DWORD m = GetModuleFileNameW(nullptr, module, MAX_PATH);
        if (!n || n >= MAX_PATH || !m || m >= MAX_PATH)
            return {};
        auto end = wcsrchr(module, L'\\');
        if (!end)
            return {};
        *end = 0;
        return prepare(local, module);
    }();
    return file;
}
} // namespace settings
