// Included by the x86 client adapter. Configuration dialogs are destroyed
// on tab changes. Keep their draft until the shared OK or Cancel handler.
namespace
{
struct MonitorChoice
{
    std::wstring key;
    std::string name;
    RECT bounds, work;
    std::vector<std::pair<unsigned, unsigned>> modes;
};
std::vector<MonitorChoice> monitors;
BOOL CALLBACK collectMonitor(HMONITOR handle, HDC, LPRECT, LPARAM)
{
    MONITORINFOEXW info{};
    info.cbSize = sizeof info;
    if (!GetMonitorInfoW(handle, &info))
        return TRUE;
    DISPLAY_DEVICEW panel{};
    panel.cb = sizeof panel;
    EnumDisplayDevicesW(info.szDevice, 0, &panel, 0);
    char name[128]{};
    WideCharToMultiByte(CP_ACP, 0, panel.DeviceString, -1, name, sizeof name, nullptr, nullptr);
    auto r = info.rcMonitor;
    MonitorChoice m{info.szDevice, name, r, info.rcWork, {{unsigned(r.right - r.left), unsigned(r.bottom - r.top)}}};
    DEVMODEW mode{};
    mode.dmSize = sizeof mode;
    for (DWORD i = 0; EnumDisplaySettingsW(info.szDevice, i, &mode); ++i)
    {
        if (mode.dmBitsPerPel != 32 || mode.dmPelsWidth < 640 || mode.dmPelsHeight < 480 ||
            (mode.dmDisplayFlags & DM_INTERLACED))
            continue;
        std::pair<unsigned, unsigned> size{mode.dmPelsWidth, mode.dmPelsHeight};
        if (std::find(m.modes.begin(), m.modes.end(), size) == m.modes.end())
            m.modes.push_back(size);
    }
    std::sort(m.modes.begin() + 1, m.modes.end(), std::greater<>());
    if (info.dwFlags & MONITORINFOF_PRIMARY)
        monitors.insert(monitors.begin(), m);
    else
        monitors.push_back(m);
    return TRUE;
}
void refreshMonitors()
{
    auto old = std::move(monitors);
    monitors.clear();
    EnumDisplayMonitors(nullptr, nullptr, collectMonitor, 0);
    if (monitors.empty())
        monitors = std::move(old);
}
struct Presentation
{
    bool trilinear = true, msaa = true, cubic = true, expand = false, aniso = true, warp = false, classic = false;
    bool surround = false;
    int gamma = 50, mode = 2; // 0 window, 1 exclusive, 2 borderless
    std::wstring monitor;
    unsigned width = 0, height = 0;
    static Presentation defaults(bool software)
    {
        Presentation p;
        p.aniso = p.msaa = p.cubic = !software;
        p.warp = software;
        return p;
    }
    int screen() const
    {
        for (int i = 0; i < int(monitors.size()); ++i)
            if (monitors[i].key == monitor)
                return i;
        return 0;
    }
    const MonitorChoice &panel() const
    {
        return monitors[screen()];
    }
    int resolution() const
    {
        auto &sizes = panel().modes;
        for (int i = 0; i < int(sizes.size()); ++i)
            if (sizes[i].first == width && sizes[i].second == height)
                return i;
        return 0;
    }
    auto size() const
    {
        return panel().modes[resolution()];
    }
    void apply(Gpu &gpu) const
    {
        gpu.trilinear = trilinear;
        gpu.anisotropic = !gpu.software && trilinear && aniso;
        gpu.cubicMovies = cubic;
        gpu.expandMovieRange = expand;
        gpu.gammaPower = std::exp2((50 - gamma) / 50.f);
    }
    bool resetNeeded(const Presentation &p) const
    {
        return monitor != p.monitor || width != p.width || height != p.height || mode != p.mode || warp != p.warp ||
               msaa != p.msaa;
    }
};
struct Preference
{
    int control;
    const wchar_t *key;
    bool Presentation::*field;
};
constexpr Preference preferences[] = {
    {0, L"Surround", &Presentation::surround},
    {2771, L"Trilinear", &Presentation::trilinear}, {2772, L"MSAA", &Presentation::msaa},
    {2773, L"Anisotropy", &Presentation::aniso},
    {0, L"Bicubic", &Presentation::cubic},          {0, L"ExpandRange", &Presentation::expand},
    {0, L"Software", &Presentation::warp},          {0, L"Classic", &Presentation::classic}};
struct MenuSettings
{
    wchar_t file[MAX_PATH]{};
    Presentation saved, draft;
    std::string midi;
    bool explicitCubic = false;
    int number(const wchar_t *key, int fallback) const
    {
        return *file ? int(GetPrivateProfileIntW(L"Presentation", key, fallback, file)) : fallback;
    }
    void load(Presentation fallback)
    {
        saved = fallback;
        for (auto &p : preferences)
        {
            auto v = number(p.key, 2);
            if (v == 0 || v == 1)
                saved.*p.field = v != 0;
        }
        if (!saved.trilinear)
            saved.aniso = false;
        explicitCubic = number(L"Bicubic", 2) != 2;
        saved.gamma = std::clamp(number(L"Gamma", 50), 0, 100);
        saved.mode = std::clamp(number(L"Mode", 2), 0, 2);
        saved.width = number(L"Width", 0);
        saved.height = number(L"Height", 0);
        wchar_t key[64]{};
        if (*file)
            GetPrivateProfileStringW(L"Presentation", L"Monitor", L"", key, 64, file);
        saved.monitor = key;
        if (!monitors.empty() && !saved.monitor.empty() && saved.monitor != saved.panel().key)
        {
            saved.mode = 2;
            saved.monitor.clear();
            saved.width = saved.height = 0;
        }
        draft = saved;
    }
    void start()
    {
        wcscpy_s(file, settings::path().c_str());
        refreshMonitors();
        require(!monitors.empty(), "display enumeration");
        load(Presentation{});
    }
    void finish(bool accept, Gpu &gpu)
    {
        if (accept)
        {
            auto write = [&](const wchar_t *key, std::wstring value) {
                if (!*file || !WritePrivateProfileStringW(L"Presentation", key, value.c_str(), file))
                    report("Cannot save presentation setting %ls", key);
            };
            for (auto &p : preferences)
                write(p.key, draft.*p.field ? L"1" : L"0");
            write(L"Gamma", std::to_wstring(draft.gamma));
            write(L"Mode", std::to_wstring(draft.mode));
            write(L"Width", std::to_wstring(draft.width));
            write(L"Height", std::to_wstring(draft.height));
            write(L"Monitor", draft.monitor);
            saved = draft;
        }
        saved.apply(gpu);
        draft = saved;
    }
};
MenuSettings menu;
P config()
{
    return *game<P *>(0x53e850);
}
P item(P dialog, int id)
{
    return game<P(__thiscall *)(P, int)>(0x4c4845)(dialog, id);
}
void checkedItem(P dialog, int id, bool value, bool radio = false)
{
    if (auto c = item(dialog, id))
        game<void(__thiscall *)(P, int)>(radio ? 0x4d619c : 0x4d7992)(c, value);
}
void disable(P c)
{
    if (c)
        game<void(__thiscall *)(P)>(0x4c1102)(c);
}
void fillCombo(P box, const std::vector<std::string> &names, int index)
{
    if (!box)
        return;
    game<int(__thiscall *)(P)>(0x4e092f)(box);
    for (auto &name : names)
        game<int(__thiscall *)(P, const char *, int)>(0x4e07cb)(box, name.c_str(), 0);
    game<int(__thiscall *)(P, int)>(0x4e078d)(box, index);
    // The original combo styling helper pops its own argument (ret 4).
    game<void(__stdcall *)(P)>(0x416124)(box);
}
void basicValues(P dialog)
{
    auto &p = menu.draft;
    checkedItem(dialog, 2090, at<int>(config(), 0x169) != 0);
    checkedItem(dialog, 2091, at<int>(config(), 0x16d) != 0);
    checkedItem(dialog, 2415, p.classic, true);
    checkedItem(dialog, 2416, !p.classic, true);
    for (int i = 0; i < 3; i++)
    {
        checkedItem(dialog, 2400 + i, at<int>(config(), 0x175) == i, true);
        checkedItem(dialog, 2411 - i, i == p.mode, true);
    }
    std::vector<std::string> modes;
    for (auto [w, h] : p.panel().modes)
        modes.push_back(std::to_string(w) + " x " + std::to_string(h));
    fillCombo(item(dialog, 2900), modes, p.resolution());
}
// Keep the hardware choices so switching back restores them. The effective
// state is enforced in the renderer even when a saved profile requests both.
void hardwareOptions(P dialog)
{
    const auto &p = menu.draft;
    for (int id : {2772, 2773})
    {
        checkedItem(dialog, id, !p.warp && (id == 2772 ? p.msaa : p.aniso));
        if (auto control = item(dialog, id))
            game<void(__thiscall *)(P)>(p.warp ? 0x4c1102 : 0x4c1081)(control);
    }
}
void advancedValues(P dialog)
{
    for (auto &p : preferences)
        if (p.control && p.control < 2900)
            checkedItem(dialog, p.control, menu.draft.*p.field);
    hardwareOptions(dialog);
    checkedItem(dialog, 2767, menu.draft.warp, true);
    checkedItem(dialog, 2768, !menu.draft.warp, true);
    checkedItem(dialog, 2400, !menu.draft.surround, true);
    checkedItem(dialog, 2401, menu.draft.surround, true);
}
void place(Display &d, Gpu &gpu, const Presentation &p)
{
    auto &monitor = p.panel();
    RECT r = monitor.bounds;
    DWORD style = WS_POPUP;
    if (!p.mode)
    {
        style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
        RECT frame{};
        AdjustWindowRect(&frame, style, FALSE);
        auto work = monitor.work;
        LONG extraX = frame.right - frame.left, extraY = frame.bottom - frame.top;
        auto area = fit(std::max(1L, work.right - work.left - extraX), std::max(1L, work.bottom - work.top - extraY),
                        gpu.width, gpu.height);
        LONG w = std::min(LONG(gpu.width), LONG(area.w)) + extraX,
             h = std::min(LONG(gpu.height), LONG(area.h)) + extraY;
        LONG x = (work.left + work.right - w) / 2, y = (work.top + work.bottom - h) / 2;
        r = {x, y, x + w, y + h};
    }
    SetWindowLongPtrA(d.window, GWL_STYLE, style | WS_VISIBLE);
    require(!!SetWindowPos(d.window, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top,
                           SWP_FRAMECHANGED | SWP_SHOWWINDOW),
            "window");
    gpu.connect(d.window, p.mode == 1);
    GetClientRect(d.window, &r);
    gpu.clientW = std::max(1L, r.right);
    gpu.clientH = std::max(1L, r.bottom);
    // DXGI may finish changing the client after the last WM_SIZE.
    // This also covers rejected settings and automatic rollback.
    d.applyClip();
    p.apply(gpu);
}
void prepare(Gpu &gpu, Presentation &p)
{
    auto [w, h] = p.size();
    gpu.allowMSAA = !p.warp && p.msaa;
    gpu.init(nullptr, w, h, p.warp);
    if (gpu.software)
    {
        p.warp = true;
        if (!menu.explicitCubic)
            p.cubic = false;
    }
    gpu.disconnect();
}
bool confirmMode()
{
    alignas(8) unsigned char box[0x118]{};
    game<P(__thiscall *)(P, const char *, const char *, unsigned)>(0x4e6060)(
        box, "Keep these display settings? The previous display returns in 15 seconds unless you choose OK.", "Display",
        1);
    game<void(__thiscall *)(P, int)>(0x4e66d7)(box, 15);
    int answer = game<int(__thiscall *)(P)>(0x4e62dd)(box);
    game<void(__thiscall *)(P)>(0x4e61f8)(box);
    return answer == 1;
}
bool tryDisplay(Display &d)
{
    if (!menu.draft.resetNeeded(menu.saved))
        return true;
    bool hadScene = d.hasScene;
    Gpu next;
    try
    {
        prepare(next, menu.draft);
        for (unsigned slot = 0; slot < d.images.size(); slot++)
            if (d.gpu.textures[slot])
                next.upload(slot, d.images[slot]);
    }
    catch (...)
    {
        return false;
    }
    d.busy = true;
    d.gpu.disconnect();
    std::swap(next, d.gpu);
    d.hasScene = false;
    try
    {
        place(d, d.gpu, menu.draft);
        d.busy = false;
        if (confirmMode())
            return true;
    }
    catch (...)
    {
        report("display change failed");
    }
    d.busy = true;
    d.gpu.disconnect();
    std::swap(next, d.gpu);
    d.hasScene = hadScene;
    try
    {
        place(d, d.gpu, menu.saved);
    }
    catch (...)
    {
        d.gpu.disconnect();
        menu.saved.mode = 2;
        menu.saved.monitor.clear();
        place(d, d.gpu, menu.saved);
    }
    d.busy = false;
    return false;
}
void startDisplay(Display &d)
{
    menu.start();
    overseer::requestSurround.store(menu.saved.surround);
    try
    {
        prepare(d.gpu, menu.saved);
        place(d, d.gpu, menu.saved);
    }
    catch (...)
    {
        d.gpu.disconnect();
        d.gpu = Gpu{};
        bool surround = menu.saved.surround;
        menu.saved = Presentation{};
        menu.saved.surround = surround;
        prepare(d.gpu, menu.saved);
        place(d, d.gpu, menu.saved);
    }
    menu.draft = menu.saved;
    auto screen =
        Screen::forMonitor(menu.saved.classic ? 800 : d.gpu.clientW, menu.saved.classic ? 600 : d.gpu.clientH, 600);
    d.w = screen.w;
}
P sliderArt[4]{};
void sliderImages()
{
    auto depth = at<int>(at<P>(*game<P *>(0x53e83c), 0x1c), 0x10);
    for (int i = 0; i < 4; i++)
    {
        if (sliderArt[i])
            continue;
        // The Steam archive lookup (004A06F9) calls _strupr in place.
        // Both arguments to the resource constructor must be writable.
        char archive[] = "graphics.ls";
        char name[16];
        sprintf_s(name, "cfga%02d.gif", i + 1);
        alignas(8) unsigned char file[0x30]{};
        game<P(__thiscall *)(P, char *, char *, int)>(0x4dac7b)(file, archive, name, 0);
        sliderArt[i] = game<P(__thiscall *)(P, int, int)>(0x4dbb56)(file, 2, depth);
        game<void(__thiscall *)(P)>(0x4db11d)(file);
    }
}
void videoValues(P dialog)
{
    auto &p = menu.draft;
    std::vector<std::string> names;
    for (auto &m : monitors)
        names.push_back(std::to_string(names.size() + 1) + "  " + (m.name.empty() ? "Monitor" : m.name));
    fillCombo(item(dialog, 2115), names, p.screen());
    if (auto slider = item(dialog, 2600))
        game<void(__thiscall *)(P, int)>(0x4dc6e8)(slider, 100 - p.gamma);
    if (display)
        p.apply(display->gpu);
}
void audioValues(P dialog)
{
    auto list = at<P>(dialog, 0x159);
    if (!list)
        return;
    auto devices = outputs::enumerate();
    int choice = outputs::choose(devices, menu.midi.c_str());
    game<int(__thiscall *)(P, int)>(0x4e551d)(list, 1);
    auto add = game<int(__thiscall *)(P, const char *, int)>(0x4e4a26);
    if (choice < 0)
    {
        add(list, "No MIDI device available", 0);
        disable(list);
        disable(at<P>(dialog, 0x155));
        disable(item(dialog, 2304));
    }
    else
    {
        for (auto &device : devices)
            add(list, device.name.c_str(), 0);
        game<int(__thiscall *)(P, int)>(0x4e48bd)(list, choice);
    }
}
} // namespace
// The legacy OK handler reused the already muted effects gain for MIDI,
// and only checked master mute when starting individual sound cues.
int midiLevel(P settings)
{
    if (at<int>(settings, 0x105) || at<int>(settings, 0x85))
        return 0;
    return (std::clamp(at<int>(settings, 0x101), 0, 100) * std::clamp(at<int>(settings, 0x81), 0, 100) * 127 + 5000) /
           10000;
}
extern "C" void __cdecl MusicLevel(int)
{
    if (*game<unsigned short *>(0x53a88c))
        game<void(__stdcall *)(int)>(0x49e4f3)(midiLevel(config()));
}
// The narration slot is reset on each attachment. Puzzle and interface
// callers start it directly, while room scripts can replace this default
// with their authored cue level. The mixer applies master gain separately.
float voiceLevel(P settings)
{
    return std::clamp(at<int>(settings, 0x2d), 0, 100) / 100.f;
}
void applyVoiceLevel(P mixer, P settings)
{
    game<void(__thiscall *)(P, int, float)>(0x4f2cee)(mixer, 10, voiceLevel(settings));
}
METHOD AttachNarration(P mixer, void *, P sample)
{
    int slot = game<int(__thiscall *)(P, P)>(0x4f21de)(mixer, sample);
    if (slot == 10)
        applyVoiceLevel(mixer, config());
    return slot;
}
METHOD SoundLevel(P mixer, void *, float gain)
{
    P settings = config();
    game<void(__thiscall *)(P, float)>(0x4f2b1f)(mixer, at<int>(settings, 0x105) ? 0.f : gain);
    applyVoiceLevel(mixer, settings);
    return 0;
}
METHOD LoadOptions(P settings, void *, int defaults)
{
    game<void(__thiscall *)(P, int)>(0x46985b)(settings, defaults);
    at<int>(settings, 0x1cc) = 0; // Local DVD assets regardless of legacy VIDTYPE.
    at<int>(settings, 0x191) = 3;
    at<int>(settings, 0x195) = 1;
    at<int>(settings, 0x199) = 100;
    at<int>(settings, 0x1a1) = 1;
    at<int>(settings, 0x17d) = 0;
    at<int>(settings, 0x171) = 0;
    return 0;
}
METHOD AudioInit(P dialog)
{
    game<void(__thiscall *)(P)>(0x499407)(dialog);
    audioValues(dialog);
    return 0;
}
METHOD AudioCommand(P dialog, void *, P sender, int event)
{
    auto id = at<int>(sender, 0x24);
    game<void(__thiscall *)(P, P, int)>(0x499d51)(dialog, sender, event);
    if (id == 2502 && event == 500)
        menu.midi = reinterpret_cast<char *>(config() + 0x89);
    if (id == 2048)
    {
        menu.midi.clear();
        at<int>(at<P>(dialog, 0x10d), 0x70) = 1;
        audioValues(dialog);
    }
    return 0;
}
METHOD InfoInit(P dialog)
{
    auto canvas = at<P>(*game<P *>(0x53e83c), 0x1c);
    int w = 1 + abs(at<int>(dialog, 0x1c) - at<int>(dialog, 0x14));
    int h = 1 + abs(at<int>(dialog, 0x20) - at<int>(dialog, 0x18));
    auto move = at<void(__thiscall *)(P, int, int)>(at<P>(dialog, 0), 0xbc);
    move(dialog, (at<int>(canvas, 8) - w) / 2, (at<int>(canvas, 12) - h) / 2);
    return 0;
}
METHOD VideoInit(P dialog)
{
    InfoInit(dialog);
    sliderImages();
    if (auto slider = item(dialog, 2600))
    {
        game<void(__thiscall *)(P, int, int, int)>(0x4dc510)(slider, 0, 109, 10);
        if (sliderArt[0] && sliderArt[1] && sliderArt[2] && sliderArt[3])
            game<void(__thiscall *)(P, P, int, P, int, P, int, P, int)>(0x4df464)(
                slider, sliderArt[1], 2, sliderArt[2], -13, sliderArt[3], 2, sliderArt[0], 0);
    }
    videoValues(dialog);
    return 0;
}
METHOD VideoCommand(P dialog, void *, P sender, int event)
{
    auto &p = menu.draft;
    switch (at<int>(sender, 0x24))
    {
    case 2600:
        p.gamma = std::clamp(100 - at<int>(sender, 200), 0, 100);
        if (display)
            p.apply(display->gpu);
        break;
    case 2115:
        if (event == 700)
        {
            int index = game<int(__thiscall *)(P)>(0x4e0769)(sender);
            if (index >= 0 && index < int(monitors.size()) && index != p.screen())
            {
                p.monitor = monitors[index].key;
                p.width = p.height = 0;
            }
        }
        break;
    case 2048:
        p.gamma = 50;
        p.monitor.clear();
        p.width = p.height = 0;
        videoValues(dialog);
        break;
    default:
        game<void(__thiscall *)(P, P, int)>(0x41635b)(dialog, sender, event);
    }
    return 0;
}
METHOD BasicCommand(P dialog, void *, P sender, int event)
{
    int id = at<int>(sender, 0x24);
    auto &p = menu.draft;
    if (id == 2415 || id == 2416)
        p.classic = id == 2415;
    else if (id >= 2409 && id <= 2411)
        p.mode = 2411 - id;
    else if (id == 2900)
    {
        int sel = game<int(__thiscall *)(P)>(0x4e0769)(sender);
        if (event == 700 && sel >= 0 && sel < int(p.panel().modes.size()))
        {
            p.width = sel ? p.panel().modes[sel].first : 0;
            p.height = sel ? p.panel().modes[sel].second : 0;
        }
    }
    else
        game<void(__thiscall *)(P, P, int)>(0x47c9b4)(dialog, sender, event);
    return 0;
}
static int menuHelp(P dialog, const char *text)
{
    game<int(__thiscall *)(P, const char *, const char *, unsigned)>(0x4c0d51)(dialog, text, "Preferences", 2);
    return 0;
}
METHOD AdvancedHelp(P dialog)
{
    return menuHelp(dialog, "Antialias and Anisotropy require hardware rendering. Turn Trilinear off "
                            "for nearest-neighbor textures. 5.1 falls back to stereo on stereo devices.");
}
METHOD MoviesHelp(P dialog)
{
    return menuHelp(dialog, "Brightness adjusts the entire game. The midpoint is neutral. OK saves your changes and "
                            "Cancel restores them. Changing monitors resets resolution to native.");
}
METHOD BasicHelp(P dialog)
{
    return menuHelp(dialog, "Aspect ratio applies on restart. Borderless uses the desktop and scales the selected "
                            "resolution to fit. Movies always fit the display.");
}
METHOD AudioHelp(P dialog)
{
    return menuHelp(dialog, outputs::hasRecordings()
        ? "Mute both silences effects, voices and movies. Select HQ Remastered or a Windows MIDI output for music."
        : "Mute both silences effects, voices and movies. Select a Windows MIDI output for music. If none is available, music stays silent.");
}
// Toggle and edit the two layouts in the existing Keyboard dialog.
// The retail options controller owns a 20-byte draft across tab changes.
// Keep its profile storage dedicated to Classic, including saves on exit.
namespace controls
{
using Keys = std::array<unsigned char,20>;
constexpr Keys defaults{'W','S',VK_PRIOR,'X',VK_CONTROL,'Q','E','A','D',
                         VK_HOME,'R',VK_END,VK_SHIFT,'C',VK_CAPITAL,'Z','P',VK_SPACE};
constexpr size_t movementToggle = 17;
// The retail editor reserves a hidden caption row. Use it only in the
// Modern editor and preserve the underlying caption binding.
constexpr size_t toggleRow = 13;
Keys editorKeys(Keys keys)
{
    std::swap(keys[toggleRow], keys[movementToggle]);
    return keys;
}
struct Layout
{
    Keys keys = defaults;
    bool modern = false;
};
Layout read(const wchar_t *file)
{
    Layout result;
    if (!file || !*file) return result;
    result.modern = GetPrivateProfileIntW(L"Controls", L"Modern", 0, file) != 0;
    Keys saved{};
    if (GetPrivateProfileStructW(L"Controls", L"ModernKeys", saved.data(), sizeof saved, file))
    {
        result.keys = saved;
        // Older layouts left the spare slot empty. Keep an explicit
        // assignment of Space to another action intact.
        if (!saved[movementToggle] && std::find(saved.begin(), saved.end(), VK_SPACE) == saved.end())
            result.keys[movementToggle] = VK_SPACE;
    }
    return result;
}
bool write(const Layout &layout, const wchar_t *file)
{
    Keys keys = layout.keys;
    return file && *file && WritePrivateProfileStructW(L"Controls",L"ModernKeys",keys.data(),sizeof keys,file)
        && WritePrivateProfileStringW(L"Controls",L"Modern",layout.modern ? L"1" : L"0",file);
}
Layout &current()
{
    static Layout layout = read(settings::path().c_str());
    return layout;
}
struct Editor
{
    Layout draft;
    Keys classic{};
    void begin(P owner)
    {
        draft = current();
        memcpy(classic.data(),owner+0x4c,classic.size());
        if (draft.modern) memcpy(owner+0x4c,editorKeys(draft.keys).data(),draft.keys.size());
    }
    void exchange(P owner)
    {
        if (draft.modern)
        {
            memcpy(draft.keys.data(),owner+0x4c,draft.keys.size());
            draft.keys = editorKeys(draft.keys);
            memcpy(owner+0x4c,classic.data(),classic.size());
        }
        else
        {
            memcpy(classic.data(),owner+0x4c,classic.size());
            memcpy(owner+0x4c,editorKeys(draft.keys).data(),draft.keys.size());
        }
        draft.modern = !draft.modern;
    }
    void finish(P owner, bool cancel)
    {
        if (cancel) return;
        if (draft.modern)
        {
            memcpy(draft.keys.data(),owner+0x4c,draft.keys.size());
            draft.keys = editorKeys(draft.keys);
            memcpy(owner+0x4c,classic.data(),classic.size());
        }
        if (current().keys != draft.keys || current().modern != draft.modern)
        {
            current() = draft;
            if (!write(draft,settings::path().c_str())) report("Unable to save controls");
        }
    }
};
Editor editor;
void labels(P dialog)
{
    auto label = [&](int id, const char *text) {
        if (P c = item(dialog,id))
            at<void(__thiscall *)(P,const char *,int)>(at<P>(c,0),0xc8)(c,text,0);
    };
    label(2901, editor.draft.modern ? "Modern" : "Classic");
    label(2902, editor.draft.modern ? "Crouch" : "Down");
}
}
METHOD KeysInit(P dialog)
{
    if (controls::editor.draft.modern)
        for (int id : {2903, 2090})
            if (P c = item(dialog, id))
            {
                game<void(__thiscall *)(P)>(0x4c1020)(c); // MakeUnhidden
                game<void(__thiscall *)(P)>(0x4c1081)(c); // Enable
            }
    game<void(__thiscall *)(P)>(0x45999b)(dialog);
    controls::labels(dialog);
    return 0;
}
METHOD KeysCommand(P dialog, void *, P sender, int event)
{
    int id=at<int>(sender,0x24);
    auto &editor=controls::editor;
    if (id==2901 || (id==2048 && editor.draft.modern))
    {
        P owner=at<P>(dialog,0x101);
        if (id==2901 && game<bool(__thiscall *)(P)>(0x459b49)(dialog)) return 0;

        if (id==2901) editor.exchange(owner);
        else memcpy(owner+0x4c,controls::editorKeys(controls::defaults).data(),controls::defaults.size());
        // Reopen this tab so transparent text gets a fresh background.
        at<int>(owner,0x24)=at<int>(owner,0x20);
        game<void(__thiscall *)(P,int)>(0x4c2390)(dialog,0);
        return 0;
    }
    game<void(__thiscall *)(P,P,int)>(0x459d51)(dialog,sender,event);
    return 0;
}
METHOD KeysHelp(P dialog)
{
    return menuHelp(dialog,"Click Classic or Modern to switch layouts. Click a binding and press a key. "
        "Defaults resets this layout. In Modern, right-click or Movement Toggle switches mouse look. "
        "Arrow keys also move unless reassigned. Crouch toggles standing height.");
}
METHOD MenuSession(P owner)
{
    menu.draft = menu.saved;
    menu.midi = outputs::preference();
    refreshMonitors();
    controls::editor.begin(owner);
    game<void(__thiscall *)(P)>(0x44462f)(owner);
    if (display)
        menu.saved.apply(display->gpu);
    for (auto &image : sliderArt)
        if (image)
        {
            at<void(__thiscall *)(P, int)>(at<P>(image, 0), 0x20)(image, 1);
            image = nullptr;
        }
    menu.draft = menu.saved;
    return 0;
}
METHOD MenuFinish(P owner, void *, int cancel)
{
    if (!cancel && display)
    {
        if (!tryDisplay(*display))
        {
            menu.draft = menu.saved;
            menuHelp(at<P>(*game<P *>(0x53e83c), 4), "The previous display settings have been restored.");
        }
        auto &p = menu.draft;
        if (p.classic != menu.saved.classic)
            menuHelp(at<P>(*game<P *>(0x53e83c), 4), "Restart Overseer to apply the new aspect ratio.");
        if (at<int>(owner, 0x70) && !outputs::save(menu.midi.c_str()))
            report("MIDI choice could not be saved");
        at<int>(config(), 0x191) = 3;
        at<int>(config(), 0x195) = 1;
        at<int>(config(), 0x199) = 100;
        at<int>(config(), 0x1a1) = 1;
        at<int>(config(), 0x17d) = 0;
    }
    if (!cancel && at<int>(config(), 0x85))
        at<int>(owner, 0x70) = 0;
    controls::editor.finish(owner,cancel!=0);
    game<void(__thiscall *)(P, int)>(0x444153)(owner, cancel);
    if (display)
    {
        menu.finish(cancel == 0, display->gpu);
        if (!cancel) overseer::requestSurround.store(menu.saved.surround);
    }
    return 0;
}
METHOD BasicInit(P dialog)
{
    InfoInit(dialog);
    basicValues(dialog);
    return 0;
}
METHOD BasicDefaults(P dialog)
{
    auto defaults = *game<P *>(0x53e854);
    for (unsigned offset : {0x169u, 0x16du, 0x175u})
    {
        auto value = at<int>(defaults, offset);
        if (value >= 0 && value <= (offset == 0x175 ? 2 : 1))
            at<int>(config(), offset) = value;
    }
    menu.draft.classic = false;
    menu.draft.mode = 2;
    menu.draft.width = menu.draft.height = 0;
    basicValues(dialog);
    return 0;
}
METHOD AdvancedInit(P dialog)
{
    InfoInit(dialog);
    advancedValues(dialog);
    return 0;
}
METHOD AdvancedCommand(P dialog, void *, P sender, int)
{
    int id = at<int>(sender, 0x24);
    auto &p = menu.draft;
    if (id == 1 || id == 2 || id == 2777)
    {
        if (id != 2777)
            MenuFinish(at<P>(dialog, 0x101), nullptr, id == 2);
        game<void(__thiscall *)(P, int)>(0x4c2390)(dialog, 0);
    }
    else if (id == 9)
        AdvancedHelp(dialog);
    else if (id == 2048)
    {
        p.trilinear = p.aniso = p.msaa = true;
        p.warp = false;
        p.surround = false;
        advancedValues(dialog);
    }
    else if (id == 2400 || id == 2401)
    {
        p.surround = id == 2401;
        checkedItem(dialog, 2400, !p.surround, true);
        checkedItem(dialog, 2401, p.surround, true);
    }
    else if (id == 2767 || id == 2768)
    {
        p.warp = id == 2767;
        hardwareOptions(dialog);
    }
    else
    {
        if (p.warp && (id == 2772 || id == 2773))
        {
            hardwareOptions(dialog);
            return 0;
        }
        for (auto &pref : preferences)
            if (pref.control && pref.control == id)
                p.*pref.field = sender[0x84] != 0;
        if (id == 2773 && p.aniso)
        {
            p.trilinear = true;
            checkedItem(dialog, 2771, true);
        }
        if (id == 2771 && !p.trilinear)
        {
            p.aniso = false;
            checkedItem(dialog, 2773, false);
        }
    }
    return 0;
}
