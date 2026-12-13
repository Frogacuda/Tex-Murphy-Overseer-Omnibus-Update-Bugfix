// Recovered client fields shared with dialogue, skip and subtitle code.
// Playback has one clock and one presenter. No device or window negotiation.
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
