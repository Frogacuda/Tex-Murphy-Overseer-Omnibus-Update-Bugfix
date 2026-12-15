// Recovered client fields shared with dialogue, skip and subtitle code.
// Playback has one clock and one presenter. No device or window negotiation.
// The restaurant reel's DVD captions use a different timebase from the
// movie. Map each spoken onset (including deliberate clears) to its original
// cue so the game keeps its own translations, colours and line wrapping.
struct DialogueCue { int movieMs, trackMs; };
constexpr DialogueCue restaurant[] = {
    {0,1}, {5700,5341}, {6660,6142}, {7600,7077}, {17300,16158}, {20700,19096},
    {28600,26708}, {31300,28978}, {33700,30714}, {37000,34186}, {49650,45136},
    {51400,46471}, {52100,47673}, {53400,48742},
    // French cue 14 starts at 54347, English and German at 52347.
    // Both fall before the shared next cue at 54484.
    {57000,54347}, {59800,54484},
    {66000,60360}, {67500,62897}, {73100,66235}, {77500,70909}, {80300,73714},
    {89400,81325}, {95800,87068}, {99800,90940}, {102900,93745}, {113600,103359},
    {116200,105763}, {118000,107232}, {120350,109502}, {123600,112440},
    {134500,122322}, {137200,124993}, {142000,128732}, {144700,131670},
    {147200,133940}, {153550,139549}, {156250,141685}, {163550,148229},
    {165650,150232}, {171400,155307}, {174950,158511}, {179400,162651},
    {203100,184018}, {209950,190428}, {215600,195369}, {219550,199108},
    {221900,200977}, {243050,220341}, {244800,221275}, {246350,222744},
    {250550,227285}, {263400,238903}, {266800,242241}, {270700,245580},
    {274600,248918}, {286050,259201}, {294750,267080}, {295650,267747}
};
constexpr int restaurantTime(int ms)
{
    int result = 0;
    for (const auto &cue : restaurant)
    {
        if (ms < cue.movieMs)
            break;
        result = cue.trackMs;
    }
    return result;
}
// Cue times were authored against elapsed milliseconds at the game's
// playback speed. Convert the absolute player position once, including
// the configured DVD offset. Never accumulate rounded field durations.
int captionTime(int64_t position, float scale, int delay, bool restaurantReel)
{
    int ms = int(position * 1000 / dvd::wallRate);
    if (restaurantReel)
        return restaurantTime(ms);
    return int(std::max<int64_t>(0, int64_t(ms) - delay) * double(scale));
}

template<class Draw>
bool advanceCaptions(P sequence, int time, Draw draw)
{
    auto &last = at<int>(sequence, 0x88);
    auto &current = at<P>(sequence, 0x94);
    auto &index = at<int>(sequence, 0x9c);
    if (time == last) return false;
    P previous = current;
    if (time < last)
    {
        // The original selector only scans forward. Restart its search
        // without releasing the loaded text or the caption surface.
        last = index = -1;
        current = nullptr;
    }
    else if (current && index >= 0)
    {
        // Avoid a WinMan paint transaction on every movie wake. Records
        // are variable length and their second word is the cue timestamp.
        if (index + 1 >= at<int>(sequence, 0x98) ||
            time < at<int>(current + at<int>(current, 0), 4))
            return false;
    }
    draw(sequence, time);
    return previous != current;
}

// Match only a complete DVD filename. All languages share the movie clock.
float captionRate(const char *file, float fallback)
{
    if (!file) return fallback;
    if (!_stricmp(file,"C14.020") || !_stricmp(file,"C24.000")) return 0.91f;
    if (!_stricmp(file,"C11.026") || !_stricmp(file,"C06.008")) return 0.99f;
    // The edit ends after cue 57. The remaining dialogue is absent.
    if (!_stricmp(file,"C47.032")) return 1.287f;
    return fallback;
}

bool Display::syncCaptions()
{
    if (!movieDialog || !player || menu || still || inactive || changingFocus ||
        player->mode() != 0x20e || at<int>(movieDialog, 0x27a))
        return false;
    P sequence = movieDialog + 0x105;
    P settings = *game<P *>(0x53e850);
    if (!settings || !at<int>(settings, 0x169) || !at<int>(sequence, 0) ||
        !at<P>(sequence, 0x90) || at<int>(sequence, 0x98) <= 0)
        return false;
    const auto path = reinterpret_cast<const char *>(sequence + 8);
    const auto len = strnlen(path, 128);
    const char *file = len >= 7 && len < 128 &&
        (len == 7 || path[len - 8] == '\\' || path[len - 8] == '/') ? path + len - 7 : nullptr;
    bool special = file && !_stricmp(file, "C41.000") && at<int>(sequence, 0x98) == int(std::size(restaurant));
    int delay = (at<unsigned char>(settings, 0x1d4) & 2) ? at<int>(settings, 0x20c) : 0;
    int time = captionTime(player->now(), captionRate(file, at<float>(movieDialog, 0x29a)), delay, special);
    drawingCaptions = true;
    bool changed = advanceCaptions(sequence, time, [&](P seq, int t) {
        subtitles.clear();
        game<void(__thiscall *)(P, int)>(0x48e66e)(seq, t);
    });
    drawingCaptions = false;
    if (changed)
        report("DVD caption movie=%lld track=%d index=%d", player->now()*1000/dvd::wallRate,
               time, at<int>(sequence, 0x9c));
    return changed;
}

// The dialog owns the caption sequence. It is valid only for the
// duration of the modal call, including its original time-zero paint.
METHOD MovieDialog(P dialog)
{
    auto owner = display.get();
    P previous = owner ? owner->movieDialog : nullptr;
    SubtitleLayer previousText;
    if (owner)
    {
        std::swap(previousText, owner->subtitles);
        owner->movieDialog = dialog;
    }
    int result = game<int(__thiscall *)(P)>(0x4c33d8)(dialog);
    if (owner && display.get() == owner)
    {
        owner->movieDialog = previous;
        std::swap(previousText, owner->subtitles);
    }
    return result;
}
METHOD ClipOpen(P c, void *, int type, char *path, HWND owner, int x, int y, int w, int h, int options, int flags)
{
    if (!path || strnlen(path, 128) >= 128)
        return 0;
    memmove(c, path, strlen(path) + 1);
    at<int>(c, 0x84) = type ? type : 6;
    at<HWND>(c, 0x92) = owner;
    at<RECT>(c, 0x96) = {x, y, w < 0 ? 720 : w, h < 0 ? 480 : h};
    at<RECT>(c, 0xa6) = {0, 0, 720, 480};
    at<int>(c, 0xb6) = 1;
    at<int>(c, 0xce) = 0;
    at<int>(c, 0xd2) = options;
    at<int>(c, 0xd6) = flags;
    auto error = MovieOpen(reinterpret_cast<char *>(c));
    at<int>(c, 0x80) = error;
    at<int>(c, 0x88) = at<short>(c, 0x8c) = error ? 0 : 1;
    return !error;
}
METHOD ClipReopen(P c)
{
    auto r = at<RECT>(c, 0x96);
    return ClipOpen(c, nullptr, at<int>(c, 0x84), reinterpret_cast<char *>(c), at<HWND>(c, 0x92), r.left, r.top,
                    r.right, r.bottom, at<int>(c, 0xd2), at<int>(c, 0xd6));
}
METHOD ClipClose(P c)
{
    bool open = at<short>(c, 0x8c) != 0;
    if (open)
        MovieClose();
    at<int>(c, 0x88) = at<int>(c, 0xba) = at<short>(c, 0x8c) = 0;
    return open;
}
METHOD ClipRun(P c, void *, int)
{
    auto error = MovieRun();
    at<int>(c, 0x80) = error;
    if (!error)
        at<int>(c, 0x88) = 2;
    return !error;
}
METHOD ClipPause(P c, void *, int)
{
    auto error = MoviePause();
    at<int>(c, 0x80) = error;
    if (!error)
        at<int>(c, 0x88) = 3;
    return !error;
}
METHOD ClipDone(P c)
{
    LONG mode = 0;
    at<int>(c, 0x80) = MoviePoll(&mode);
    return mode == 0x20d;
}
METHOD ClipVolume(P c, void *, int level)
{
    at<int>(c, 0x80) = MovieVolume(level);
    return !at<int>(c, 0x80);
}
METHOD ClipWindow(P c, void *, int)
{
    at<int>(c, 0xba) = 1;
    return 1;
}
METHOD ClipRect(P c, void *, int x, int y, int w, int h)
{
    at<RECT>(c, 0x96) = {x, y, w, h};
    return 1;
}
METHOD ClipFrame(P, void *, int)
{
    return display && display->player ? int(display->player->now() / 6006) : -1;
}
METHOD ClipTime(P, void *, int)
{
    return display && display->player ? int(display->player->now() / 180) : -1;
}
METHOD ClipPlayAt(P c, void *, unsigned time, int notify)
{
    if (MovieSeek(time, 1))
        return 0;
    return ClipRun(c, nullptr, notify);
}
METHOD MediaSetup(P state)
{
    // The Steam depot contains local DVD streams only.
    at<int>(state, 0) = 1;
    at<int>(state, 4) = 0;
    at<int>(state, 0x10) = 1;
    at<int>(state, 0x14) = 1;
    at<int>(state, 0x18) = 0;
    return int(state);
}
METHOD Ready(P)
{
    return 1;
}
METHOD PlayerSurface(P, void *, int)
{
    return 0;
}

METHOD RasterCreate(P r, void *, P video, int)
{
    memset(r, 0, 0x3084);
    at<P>(r, 0) = game<P>(0x52f2c0);
    at<P>(r, 0x164) = video;
    at<unsigned>(r, 0x307c) = at<unsigned>(r, 0x3080) = 512;
    return int(r);
}
METHOD RasterDestroy(P r)
{
    ClearMaps(r);
    return 0;
}
struct TriangleRun
{
    unsigned handle, count;
};
METHOD DrawRuns(P, void *, const Vertex *v, int, const TriangleRun *runs, int, int, int count)
{
    if (!display || count < 0 || count > 50000)
        return E_INVALIDARG;
    auto &d = *display;
    auto &g = d.gpu;
    g.stream.clear();
    g.batches.clear();
    unsigned remaining = 50000;
    for (int i = 0; i < count; i++)
    {
        auto run = runs[i];
        if (run.count > remaining || run.handle >= 256)
            return E_INVALIDARG;
        remaining -= run.count;
        for (unsigned j = 0; j < run.count; j++, v += 3)
            g.triangles(v, 3, run.handle);
    }
    g.draw(d.camera);
    return 0;
}
// WinMan builds its UI blitters in a scratch buffer under its own lock.
// Publish each finished blitter on an immutable page for the lifetime
// of the game's scan cache. Data and canvas pixels remain non-executable.
extern "C" P __cdecl FinishCanvasScan()
{
    auto start = *game<P *>(0x55e4ec);
    auto end = *game<P *>(0x55e4e8);
    if (start == game<P>(0x55c518))
        return game<P>(0x529f96);
    if (start < game<P>(0x55c4e8) || end <= start || end > game<P>(0x55e4e8))
        std::terminate();
    auto size = end - start;
    auto code = static_cast<P>(VirtualAlloc(nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!code)
        std::terminate();
    memcpy(code, start, size);
    DWORD old;
    if (!VirtualProtect(code, size, PAGE_EXECUTE_READ, &old) || !FlushInstructionCache(GetCurrentProcess(), code, size))
        std::terminate();
    return code;
}
