// Steam build 478885. Adapter for the game's DDVideo and rasterizer methods.
#include "gpu.h"
#include "movie.h"

#include <cmath>
#include <chrono>
#include <cstdio>
#include <cstdarg>
#include <memory>
#include <windowsx.h>
#include <mmsystem.h>
#include "../midi/devices.h"
#include "../audio/layout.h"
#include <functional>
using namespace native;
static_assert(sizeof(void *) == 4);
namespace
{
using P = unsigned char *;
template <class T> T &at(void *p, unsigned offset)
{
    return *reinterpret_cast<T *>(static_cast<P>(p) + offset);
}
template <class T> T game(unsigned address)
{
    return reinterpret_cast<T>(reinterpret_cast<P>(GetModuleHandleW(nullptr)) + address - 0x400000);
}
void report(const char *fmt, ...)
{
    char file[MAX_PATH];
    auto n = GetEnvironmentVariableA("OVERSEER_RENDER_LOG", file, MAX_PATH);
    if (!n || n >= MAX_PATH)
        return;
    FILE *f = nullptr;
    if (fopen_s(&f, file, "a"))
        return;
    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);
    fputc('\n', f);
    fclose(f);
}
constexpr Pixel transparent = 0x00111012;
// The multimedia callback only queues work. Coalesce wakes if the window
// thread falls behind. The decoder refills its own queues independently.
static const UINT movieWake = RegisterWindowMessageA("Overseer.OVLive.MovieWake");
struct MovieWake
{
    HWND hwnd = nullptr;
    UINT timer = 0;
    volatile LONG pending = 0;
    static void CALLBACK wake(UINT, UINT, DWORD_PTR cookie, DWORD_PTR, DWORD_PTR)
    {
        auto self = reinterpret_cast<MovieWake *>(cookie);
        if (!InterlockedExchange(&self->pending, 1) && !PostMessageA(self->hwnd, movieWake, 0, 0))
            InterlockedExchange(&self->pending, 0);
    }
    void start(HWND window)
    {
        if (timer || !window || !movieWake)
            return;
        hwnd = window;
        if (timeBeginPeriod(1) != TIMERR_NOERROR)
            return;
        timer = timeSetEvent(2, 1, wake, reinterpret_cast<DWORD_PTR>(this),
                             TIME_PERIODIC | TIME_CALLBACK_FUNCTION | TIME_KILL_SYNCHRONOUS);
        if (!timer)
            timeEndPeriod(1);
    }
    void stop()
    {
        if (timer)
        {
            timeKillEvent(timer);
            timer = 0;
            timeEndPeriod(1);
        }
        InterlockedExchange(&pending, 0);
    }
    ~MovieWake()
    {
        stop();
    }
};
// RGB32 canvas pixels normally carry zero or FF in the unused byte. Preserve
// the destination contribution of translucent fills in that byte so even a
// game-side save-under / restore round trip retains coverage.
Pixel rgba(Pixel pixel, bool coverage)
{
    auto c = pixel & 0xffffffu;
    unsigned alpha = pixel >> 24;
    if (!coverage || !alpha)
        alpha = 255;
    return (alpha << 24) | (c & 0xff00) | (c >> 16) | ((c & 255) << 16);
}
unsigned retention(Pixel black, Pixel white)
{
    int sum = 0;
    for (int i = 0; i < 24; i += 8)
        sum += int((white >> i) & 255) - int((black >> i) & 255);
    return unsigned(std::clamp((sum + 1) / 3, 0, 255));
}
Pixel covered(Pixel old, Pixel rgb, unsigned keep)
{
    if (keep == 255)
        return old;
    const unsigned prior = old == transparent ? 0 : ((old >> 24) ? old >> 24 : 255);
    unsigned alpha = 255 - ((255 - prior) * keep + 127) / 255;
    return (rgb & 0xffffff) | (alpha == 255 ? 0 : alpha << 24);
}
// Recover source-over coverage from the native result on two backgrounds.
// Opaque destination pixels are identical in both passes. For the others,
// the RGB difference measures how much of the scene is still visible.
template <class Run> Pixel **blendSpan(P canvas, Pixel *dst, unsigned count, Pixel *old, Pixel *light, Run run)
{
    bool partial = false;
    for (unsigned i = 0; i < count; ++i)
    {
        old[i] = dst[i];
        if (dst[i] == transparent || ((dst[i] >> 24) != 0 && (dst[i] >> 24) != 255))
            partial = true;
    }
    if (!partial)
        return run();
    auto a = at<unsigned>(canvas, 0xa8), e = at<unsigned>(canvas, 0xe4), f = at<unsigned>(canvas, 0xec);
    for (unsigned i = 0; i < count; ++i)
        if (old[i] == transparent || (old[i] >> 24))
            dst[i] = 0xffffff;
    run();
    at<unsigned>(canvas, 0xa8) = a;
    at<unsigned>(canvas, 0xe4) = e;
    at<unsigned>(canvas, 0xec) = f;
    for (unsigned i = 0; i < count; ++i)
    {
        light[i] = dst[i];
        dst[i] = old[i] == transparent ? 0 : old[i] & 0xffffff;
    }
    auto ret = run();
    for (unsigned i = 0; i < count; ++i)
    {
        if (old[i] == transparent)
            dst[i] = covered(old[i], dst[i], retention(dst[i], light[i]));
        else if ((old[i] >> 24) != 0 && (old[i] >> 24) != 255)
        {
            // The dark pass already included prior premultiplied RGB.
            // Normalize the difference by the remaining distance to white.
            unsigned delta = 0, range = 0;
            for (int k = 0; k < 24; k += 8)
            {
                range += 255 - ((old[i] >> k) & 255);
                delta += std::max(0, int((light[i] >> k) & 255) - int((dst[i] >> k) & 255));
            }
            dst[i] = covered(old[i], dst[i], range ? std::min(255u, (255 * delta + range / 2) / range) : 0);
        }
    }
    return ret;
}
using CanvasAddress = Pixel **(__thiscall *)(P, Pixel **, int, int);
Pixel *canvasRow(P canvas, int y)
{
    Pixel *row = nullptr;
    at<CanvasAddress>(at<P>(canvas, 0), 4)(canvas, &row, 0, y);
    return row;
}

struct DragOverlay
{
    P item = nullptr;
    int x = 0, y = 0;

    // The original inventory and software pointer share a magenta key.
    // Copy their visible texels only into the frame being presented.
    template <class Row>
    static void blit(Pixel *out, int width, int height, int left, int top, int w, int h, Pixel key, Row row)
    {
        int first = std::max(0, -left), end = std::min(w, width - left);
        if (first >= end)
            return;
        for (int j = std::max(0, -top); j < std::min(h, height - top); ++j)
        {
            auto src = row(j);
            auto dst = out + (j + top) * width + (left + first);
            for (int i = first; i < end; i++)
                if (!matchesPaletteKey(src[i], key))
                    dst[i - first] = rgba(src[i], false);
        }
    }
    struct SpriteRow
    {
        Pixel *pixels;
        Pixel *palette;
        int offset;
        Pixel operator[](int x) const
        {
            return palette ? palette[reinterpret_cast<P>(pixels)[offset + x]] : pixels[offset + x];
        }
    };
    static void sprite(Pixel *out, int width, int height, int x, int y, P source, int offset, int w, int h, Pixel key)
    {
        int depth = at<int>(source, 16);
        Pixel *palette = depth == 8 ? at<Pixel *>(source, 0x94) : nullptr;
        if (depth != 32 && !palette)
            return;
        blit(out, width, height, x, y, w, h, key,
             [&](int j) { return SpriteRow{canvasRow(source, j), palette, offset}; });
    }
    void draw(Pixel *out, int width, int height) const
    {
        if (!item)
            return;
        const Pixel key = *game<Pixel *>(0x56721c);
        sprite(out, width, height, x, y, item, 0, at<int>(item, 8), at<int>(item, 12), key);

        // Redraw only the active pointer frame over the item, including its hotspot.
        P manager = *game<P *>(0x53e83c);
        P cursor = manager ? at<P>(manager, 0xd4) : nullptr;
        if (!cursor || at<int>(cursor, 0x38) != 0x82 || at<int>(cursor, 0x34) <= 0 || !at<int>(cursor, 0x5c) ||
            !at<int>(cursor, 0x180))
            return;
        P sheet = at<P>(cursor, 0x44);
        if (!sheet)
            return;
        int w = at<int>(cursor, 0x50), h = at<int>(cursor, 0x54);
        int frame = std::abs(at<int>(cursor, 0x170));
        if (w <= 0 || h <= 0 || frame >= at<int>(sheet, 8) / w || h > at<int>(sheet, 12))
            return;
        int cx = at<int>(cursor, 0x184) - at<int>(cursor, 0x48);
        int cy = at<int>(cursor, 0x188) - at<int>(cursor, 0x4c);
        sprite(out, width, height, cx, cy, sheet, frame * w, w, h, key);
    }
};
#include "pacing.inl"
// The 800x600 profile wraps DVD text to 580 pixels at x=80,
// with up to four rows starting at y=500..545. Let the game paint
// those glyphs on black, then restore the underlying interactive UI.
struct SubtitleLayer
{
    std::vector<Pixel> saved, ink;
    void clear() { ink.clear(); }

    template<class Row, class Draw>
    void paint(Row row, Draw draw, int left=50, int top=490, int width=640, int height=80)
    {
        saved.resize(width * height);
        ink.resize(width * height);
        std::vector<Pixel *> lines(height);
        for (int y = 0; y < height; ++y)
        {
            auto p = lines[y] = row(top + y) + left;
            std::copy_n(p, width, saved.data() + y * width);
            std::fill_n(p, width, 0u);
        }
        draw();
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                auto c = lines[y][x];
                if (!(c & 0xffffff)) continue;
                int i = y * width + x;
                ink[i] = rgba(c, false);
                auto edge = [&](int j) { if (!ink[j]) ink[j] = 0xb0000000u; };
                if (x) edge(i - 1);
                if (x + 1 < width) edge(i + 1);
                if (y) edge(i - width);
                if (y + 1 < height) edge(i + width);
            }
            std::copy_n(saved.data() + y * width, width, lines[y]);
        }
    }
};
// Positions come from the caption window, including the notebook and
// puzzle layouts. Only bottom-docked lines use the larger DVD type scale.
struct VoiceLayer : SubtitleLayer
{
    P owner = nullptr;
    int x = 0, y = 0, width = 0, height = 0;
    bool docked = false;
    bool begin(P window, int w, int h)
    {
        clear();
        owner = nullptr;
        int l=at<int>(window,0x14), t=at<int>(window,0x18);
        int r=at<int>(window,0x1c), b=at<int>(window,0x20);
        if (l<0 || t<0 || l>=w || t>=h || r<=l || b<=t) return false;
        owner=window;
        x=l; y=t;
        width=std::min(w-1,r)-l+1;
        height=std::min(h-1,b)-t+1;
        docked=b>=h-1 && width<=600 && h>=570 && w>=690;
        return true;
    }
    bool remove(P window)
    {
        if (owner != window) return false;
        owner=nullptr;
        clear();
        return true;
    }
    template<class Row, class Draw>
    void line(Row row, Draw draw, int &penX, int &penY)
    {
        if (!docked)
            return paint(row, draw, x, y, width, height);
        int oldX=penX, oldY=penY;
        int index=(oldY-y-6)/20;
        penX=80;
        penY=500+std::clamp(index,0,3)*15;
        paint(row,draw);
        penX=oldX;
        penY=oldY;
    }
    VoicePlane plane() const
    {
        if (!owner || ink.empty()) return {};
        return {ink.data(),x,y,docked?640:width,docked?80:height,docked};
    }
};
struct Display
{
    SubtitleLayer subtitles;
    VoiceLayer narration;
    GameplayPacer pacer;
    DragOverlay drag;
    Gpu gpu;
    ~Display()
    {
        gpu.disconnect();
    }
    MovieFit movie;
    std::unique_ptr<dvd::Stream> player;
    HWND window = nullptr;
    unsigned w = 0, h = 0;
    P video = nullptr;
    // WinMan keeps aliases to the pixels and builds row tables once.
    // Never swap or resize either canvas while it is published.
    std::vector<Pixel> primary, back;
    void publish()
    {
        if (heldPuzzle) resetBackdrop();
        std::copy(back.begin(), back.end(), primary.begin());
    }
    Map map;
    std::array<Image, 256> images;
    std::vector<Pixel> layer;
    Rect camera{};
    bool inFrame = false, hasScene = false, busy = false;
    RECT cursorClip{}; // Optional puzzle bounds, independent of OS focus.
    // An empty logical rectangle can still mean Windows is confining the
    // pointer to the client. Recompute that physical clip after mode changes.
    bool clipClient = false;
    bool wantsClip() const { return clipClient || cursorClip.right; }
    RECT clientLimits(RECT client) const;
    BOOL applyClip() const;
    bool inactive = false, focusApplied = true, changingFocus = false;
    unsigned flips = 0;
    ULONGLONG last = 0;
    WNDPROC original = nullptr;
    std::vector<Pixel> backdrop;
    bool heldPuzzle = false;
    bool examine = false, puzzle = false;
    unsigned inputWidth() const { return puzzle ? 640 : w; }
    unsigned inputHeight() const { return puzzle ? 480 : h; }
    Rect bounds() const
    {
        auto width = gpu.clientW ? gpu.clientW : gpu.width;
        auto height = gpu.clientH ? gpu.clientH : gpu.height;
        if (!examine || puzzle)
            return fit(width, height, inputWidth(), inputHeight());
        auto r = fit(width, height, 640, 480);
        float scale = r.h / 480;
        return {r.x - ((w - 640) / 2) * scale, r.y - ((h - 480) / 2) * scale, w * scale, h * scale};
    }
    bool roomUI = false, immediate = false;
    float wheelDegrees = 0;
    bool roomInput() const
    {
        return hasScene && roomUI && !inactive && !changingFocus && !menu && !examine && !puzzle &&
               backdrop.empty() && !movie.active && held.empty();
    }
    bool wheel(WPARAM wp)
    {
        if (!roomInput())
            return false;
        // Keep fractional deltas from precision wheels and touchpads.
        wheelDegrees += GET_WHEEL_DELTA_WPARAM(wp) * (4.f / WHEEL_DELTA);
        return true;
    }
    Screen screen() const
    {
        return {w, h};
    }
    bool menu = false;
    void resetBackdrop()
    {
        heldPuzzle = false;
        backdrop.clear();
        gpu.titleView.Reset();
        gpu.titleImage.Reset();
        still = false;
        menu = false;
    }
    // Script narration can outlive the modal window. Retain the artwork
    // at its native size and leave the full-width surface for new overlays.
    template<class Row> void retainArtwork(Row row, unsigned x, unsigned y, bool fromPuzzle)
    {
        resetBackdrop();
        heldPuzzle = fromPuzzle;
        menu = !fromPuzzle;
        backdrop.resize(640 * 480);
        for (unsigned line = 0; line < h; ++line)
        {
            auto pixels = row(line);
            if (line >= y && line < y + 480)
                std::transform(pixels + x, pixels + x + 640, backdrop.begin() + (line - y) * 640,
                               [](Pixel p) { return p == transparent ? 0u : rgba(p, false); });
            std::fill_n(pixels, w, transparent);
        }
    }
    // WinMan keeps row pointers into primary. Isolate the dialog pixels
    // in place and leave the decoder and its last picture untouched.
    bool enterFilmMenu(std::vector<Pixel> &saved)
    {
        if (menu || puzzle || examine || !backdrop.empty() || primary.empty() ||
            (!movie.active && held.empty()))
            return false;
        saved = primary;
        menu = true;
        std::fill(primary.begin(), primary.end(), transparent);
        return true;
    }
    void leaveFilmMenu(const std::vector<Pixel> &saved)
    {
        // A new scene or movie owns its own surface after resetBackdrop.
        if (!menu || !backdrop.empty() || saved.size() != primary.size())
            return;
        std::copy(saved.begin(), saved.end(), primary.begin());
        menu = false;
    }
    // Snap to a physical pixel inside the requested logical cell. Rounding
    // the cell edge down made a collision warp feed back as another move.
    static LONG cellEdge(LONG cell, float origin, float span, unsigned count)
    {
        return LONG(std::ceil(double(origin) + double(cell) * span / count));
    }
    void setCursorClip(RECT r)
    {
        clipClient = true;
        // WinMan restores a cached screen rectangle on activation, even
        // when a puzzle had called ClipTo directly. Keep the live capture.
        if (r.left <= 0 && r.top <= 0 && r.right >= LONG(inputWidth()) - 1 && r.bottom >= LONG(inputHeight()) - 1)
        {
            if (!changingFocus)
                cursorClip = {};
            return;
        }
        // FlashBoard uses equal endpoints to hold the pointer still.
        r.left = std::clamp(r.left, 0L, LONG(inputWidth()) - 1);
        r.top = std::clamp(r.top, 0L, LONG(inputHeight()) - 1);
        r.right = std::clamp(r.right, r.left + 1, LONG(inputWidth()));
        r.bottom = std::clamp(r.bottom, r.top + 1, LONG(inputHeight()));
        cursorClip = r;
    }
    POINT logical(POINT p) const
    {
        auto r = bounds();
        RECT clip = cursorClip.right ? cursorClip : RECT{0, 0, LONG(inputWidth()), LONG(inputHeight())};
        // Apply the same limits to queued events and polling.
        return {std::clamp(LONG((double(p.x) - r.x) * inputWidth() / r.w), clip.left, clip.right - 1),
                std::clamp(LONG((double(p.y) - r.y) * inputHeight() / r.h), clip.top, clip.bottom - 1)};
    }
    POINT physical(POINT p) const
    {
        auto r = bounds();
        // If a downscaled first cell contains no pixel, use its outer
        // neighbour. The logical clamp maps that pixel back to the edge.
        auto axis = [](LONG value, LONG lower, float origin, float span, unsigned count) {
            LONG first = cellEdge(value, origin, span, count);
            if (value == lower && first == cellEdge(value + 1, origin, span, count))
                --first;
            return first;
        };
        return {axis(p.x, cursorClip.left, r.x, r.w, inputWidth()), axis(p.y, cursorClip.top, r.y, r.h, inputHeight())};
    }
    std::array<Pixel, 4096> span{}, light{};
    GameplayPacer::Tick lastPaint = 0;
    bool cursorDirty = false;
    // Coalesce high-rate input without waiting for the periodic redraw
    // or blocking the message pump on a second vertical blank.
    void paintUI(bool moved = false)
    {
        if (inactive || changingFocus || !window || inFrame || busy ||
            (movie.active && !menu && (!player || player->mode() == 0x20e)))
            return;
        cursorDirty |= moved;
        pacer.ensure(window);
        auto now = GameplayPacer::now();
        if (now - lastPaint < pacer.paintInterval())
            return;
        lastPaint = now;
        immediate = true;
        present(false);
        immediate = false;
    }
    MovieWake pulse;
    ULONGLONG nextIdleReset = 0;
    bool watchingMovie(HWND foreground) const
    {
        return window && window == foreground && !inactive && !changingFocus && !menu && !examine && !puzzle &&
               backdrop.empty() && !still && movie.active && player && player->mode() == 0x20e && !IsIconic(window);
    }
    bool suppressIdleCommand(WPARAM command, HWND foreground) const
    {
        return (command & 0xfff0) == SC_SCREENSAVE && watchingMovie(foreground);
    }
    void movieProgress()
    {
        // A periodic idle reset expires naturally on pause, skip, loss of
        // focus or a stalled decoder. Never change the system power plan.
        const auto now = GetTickCount64();
        if (now < nextIdleReset)
            return;
        if (watchingMovie(GetForegroundWindow()))
        {
            SetThreadExecutionState(ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED);
            nextIdleReset = now + 10000;
        }
    }
    std::vector<Pixel> held;
    MovieFit heldFit{};
    bool still = false;
    template <class Row> void holdStill(Row row)
    {
        resetBackdrop();
        held.resize(720 * 480);
        for (int y = 0; y < 480; y++)
        {
            auto pixels = row(y);
            for (int x = 0; x < 720; x++)
                held[y * 720 + x] = dvd::gradeStill(rgba(pixels[x], false));
        }
        heldFit = {true, false};
        still = true;
    }
    void captureFilm()
    {
        if (still || !movie.active || !player)
            return;
        const bool previous = !held.empty();
        held.resize(720 * 480);
        if (player->draw(held.data(), 720))
            heldFit = movie;
        else if (!previous)
            held.clear();
    }
    void retain()
    {
        pulse.stop();
        captureFilm();
        movie.active = false;
    }
    // The bridge owns the picture. A game paint, pause or close changes only
    // the UI plane until the next decoded image or a return to the room.
    void composite()
    {
        layer.resize(w * h);

        bool film = !puzzle && !examine && backdrop.empty() && !menu && !held.empty();
        bool holes = std::find(layer.begin(), layer.end(), transparent) != layer.end();
        roomUI = !puzzle && !examine && backdrop.empty() && hasScene && holes && !film && !movie.active && !menu;
        if (!roomUI) wheelDegrees = 0;
        for (unsigned i = 0; i < w * h; ++i)
        {
            auto pixel = layer[i];
            layer[i] = pixel == transparent ? 0 : rgba(pixel, roomUI || film);
        }
        if (film)
        {
            for (unsigned i = 0; i < w * h; ++i)
            {
                if (layer[i] != 0xff000000u)
                    continue;
                // Keep a soft dark outline around the game's own glyphs.
                bool outline = (i % w && (layer[i - 1] & 0xffffff)) || (i % w + 1 < w && (layer[i + 1] & 0xffffff)) ||
                               (i >= w && (layer[i - w] & 0xffffff)) || (i + w < w * h && (layer[i + w] & 0xffffff));
                layer[i] = outline ? 0xb0000000u : 0;
            }
        }
        if (!puzzle && !examine && !film)
            drag.draw(layer.data(), w, h);
        gpu.compose(layer.data(), w, h, roomUI, film ? &heldFit : nullptr, film ? held.data() : nullptr, immediate,
                    backdrop.empty() ? nullptr : backdrop.data(), examine, puzzle, heldPuzzle,
                    film && movieDialog && !subtitles.ink.empty() ? subtitles.ink.data() : nullptr,
                    narration.plane());
    }
    P movieDialog = nullptr;
    bool drawingCaptions = false;
    bool syncCaptions();
    void pump()
    {
        if (!player || busy || drawingCaptions || !movie.active)
            return;
        try
        {
            bool picture = player->tick();
            if (picture) movieProgress();
            if (syncCaptions() || picture)
                present(false);
            if (player && player->mode() == 0x20d)
                retain();
        }
        catch (const std::exception &e)
        {
            pulse.stop();
            report("DVD playback error: %s", e.what());
            movie.active = false;
            player.reset();
        }
    }
    void present(bool frame)
    {
        if (busy || inactive || changingFocus || primary.empty() || !window || IsIconic(window))
            return;
        busy = true;
        try
        {
            std::copy(primary.begin(), primary.end(), layer.begin());
            captureFilm();
            composite();
            if (frame && flips++ < 3)
                report("world flip %u overlay key %u", flips, roomUI);
            cursorDirty = false;
            last = GetTickCount64();
        }
        catch (HRESULT hr)
        {
            report("present %08lx", hr);
        }
        catch (...)
        {
            report("present exception");
        }
        busy = false;
    }
};
std::unique_ptr<Display> display;
#include "window_clock.inl"
// Match the active, busy and paused gates in MotionWindow::Poll.
bool controlKey(UINT, WPARAM, LPARAM, Display &);
bool motionEnabled()
{
    P root = *game<P *>(0x53e848);
    return root && *game<unsigned char *>(0x569630) && !at<int>(root, 0x80) &&
           !*game<unsigned char *>(0x567735);
}

extern "C" BOOL WINAPI Confine(const RECT *);
extern "C" void __cdecl MIDIWindowActive(int active);
// WM_ACTIVATEAPP can arrive inside Present or a display-mode change. The
// window manager owns pointer capture, but DXGI owns the presentation surface.
extern "C" void __cdecl WindowActive()
{
    auto d = display.get();
    if (!d || !d->window)
        return;
    bool active = *game<int *>(0x564efc) != 0;
    if (d->inactive == active)
    {
        window_clock::focus(active);
        // Keep the script clock on the same timeline as the window timers.
        // Retain its sub-tick phase while the game is in the background.
        if (active)
            at<DWORD>(game<P>(0x567630),0x2002)=GetTickCount();
        else
            ScriptClock(game<P>(0x567630));
    }
    d->inactive = !active;
    if (!active) d->wheelDegrees = 0;
    if (d->busy || d->changingFocus || active == d->focusApplied)
        return;
    P manager = *game<P *>(0x53e83c);
    if (!manager || !at<P>(manager, 4) || !at<P>(manager, 0xd4))
        return;
    d->changingFocus = true;
    d->focusApplied = active;
    MIDIWindowActive(active);
    P mixer = *game<P *>(0x53e9d0);
    if (!active)
    {
        if (*game<unsigned char *>(0x569630))
            game<void(__fastcall *)(P)>(0x491a41)(game<P>(0x567630));
        if (mixer)
            game<int(__fastcall *)(P)>(0x4f2a1c)(mixer);
        game<void(__thiscall *)(P)>(0x4c83f8)(manager);
    }
    else
    {
        *game<int *>(0x53b5fc) = 1;
        if (mixer)
            game<int(__fastcall *)(P)>(0x4f29c4)(mixer);
        game<void(__thiscall *)(P)>(0x4c84da)(manager);
    }
    if (display.get() == d)
    {
        if (d->wantsClip())
        {
            if (!active)
                ClipCursor(nullptr);
            else if (GetForegroundWindow() == d->window)
                d->applyClip();
        }
        d->changingFocus = false;
        d->last = 0;
    }
}
constexpr UINT_PTR refresh = 0x114d;
LRESULT CALLBACK route(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    auto d = display.get();
    if (!d || hwnd != d->window)
        return DefWindowProcW(hwnd, msg, wp, lp);
    auto original = d->original;
    if (msg == WM_ACTIVATEAPP || msg == WM_ACTIVATE || msg == WM_KILLFOCUS || msg == WM_SETFOCUS)
        report("window message %x active %d focus %d foreground %d", msg,
               msg == WM_ACTIVATEAPP || msg == WM_ACTIVATE ? int(LOWORD(wp)) : -1, GetFocus() == hwnd,
               GetForegroundWindow() == hwnd);
    if (msg == WM_MOVE || msg == WM_DISPLAYCHANGE || msg == WM_SETFOCUS || msg == WM_SIZE)
        d->pacer = {};
    // Exclusive mode can change the client extent after DXGI activation.
    // Keep rendering and input on the same current (non-minimized) size.
    if (msg == WM_SIZE || msg == WM_SETFOCUS || msg == WM_MOVE || msg == WM_DISPLAYCHANGE)
    {
        RECT client{};
        if (!IsIconic(hwnd) && GetClientRect(hwnd, &client) && client.right > 0 && client.bottom > 0)
        {
            d->gpu.clientW = client.right;
            d->gpu.clientH = client.bottom;
            if (d->wantsClip() && GetFocus() == hwnd)
                d->applyClip();
        }
    }
    if (msg == WM_SYSCOMMAND && d->suppressIdleCommand(wp, GetForegroundWindow()))
        return 0;
    if (movieWake && msg == movieWake)
    {
        InterlockedExchange(&d->pulse.pending, 0);
        d->pump();
        return 0;
    }
    if (msg == WM_TIMER && wp == refresh)
    {
        if (d->inactive == d->focusApplied)
            WindowActive();
        if (display.get() != d || !d->window || d->changingFocus)
            return 0;
        if (d->movie.active && d->player && d->player->mode() == 0x20e)
            d->pump();
        else if (d->cursorDirty)
            d->paintUI();
        else if (!d->inFrame && GetTickCount64() - d->last >= 14)
            d->present(false);
        return 0;
    }
    if ((msg == WM_KEYDOWN || msg == WM_KILLFOCUS) && controlKey(msg,wp,lp,*d))
        return 0;
    if (msg == WM_MOUSEWHEEL && d->roomInput() && motionEnabled() && d->wheel(wp))
        return 0;
    if (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST && msg != WM_MOUSEWHEEL && msg != WM_MOUSEHWHEEL)
    {
        auto p = d->logical({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
        lp = MAKELPARAM(p.x, p.y);
    }
    if (msg == WM_NCDESTROY)
    {
        d->pulse.stop();
        KillTimer(hwnd, refresh);
        SetWindowLongPtrA(hwnd, GWLP_WNDPROC, LONG_PTR(original));
        d->window = nullptr;
        // Release D3D resources while the window thread and driver are
        // still alive. Driver callbacks are unsafe during DLL teardown.
        d->gpu.disconnect();
        d->gpu = Gpu{};
    }
    auto result = CallWindowProcA(original, hwnd, msg, wp, lp);
    if (msg == WM_MOUSEMOVE && display.get() == d && !d->roomInput())
        d->paintUI(true);
    return result;
}
void detach()
{
    if (display && display->window)
    {
        auto &d = *display;
        KillTimer(d.window, refresh);
        if (d.original)
            SetWindowLongPtrA(d.window, GWLP_WNDPROC, LONG_PTR(d.original));
    }
    display.reset();
}
Bytes readMap(HFILE file)
{
    LONG saved = _llseek(file, 0, FILE_CURRENT);
    require(saved != -1, "map handle");
    LONG size = _llseek(file, 0, FILE_END);
    _llseek(file, saved, FILE_BEGIN);
    require(size > 32 && size < 64 * 1024 * 1024, "map length");
    Bytes content(size);
    _llseek(file, 0, FILE_BEGIN);
    auto n = _lread(file, content.data(), size);
    _llseek(file, saved, FILE_BEGIN);
    require(n == content.size(), "map read");
    return content;
}
} // namespace

#define METHOD extern "C" int __fastcall

// The death script resets the game before the enclosing room update returns.
// A dirty update must never replace the last playable save with title state.
namespace
{
bool hasSaveScene(P state)
{
    // A conversation can start before the player enters any room.
    return at<unsigned short>(state, state[0x105] ? 0x103 : 0x100) != 0;
}
template<class Read>
int readScene(P state, int flags, Read read)
{
    // Probe the payload too, since the original header check accepts a reset
    // game. Keep the live game intact on a failed read or a cancelled resume.
    unsigned char staged[0x200b];
    memcpy(staged, state, sizeof staged);
    int result = read(staged, flags | 2);
    state[0x200a] = staged[0x200a]; // Preserve the legacy version error flag.
    if (result != 0 || !hasSaveScene(staged))
        return -1;
    if (flags & 2)
    {
        memcpy(state + 0x100, staged + 0x100, 0x1f00);
        at<int>(state,0x2006)=1;
    }
    return 0;
}
}
METHOD ReadScene(P state, void *, char *name, P header, int flags)
{
    return readScene(state, flags, [&](P staged, int mode) {
        return game<int(__thiscall *)(P, char *, P, int)>(0x4917d6)(staged, name, header, mode);
    });
}
METHOD WriteScene(P state, void *, char *name, char *description)
{
    if (!hasSaveScene(state))
        return -1;
    return game<int(__thiscall *)(P, char *, char *)>(0x491a9a)(state, name, description);
}
// The original client builds ANSI filenames in fixed buffers. Redirect only
// its writable profiles at the API boundary, leaving Default.ini untouched.
static bool userProfile(LPCSTR file)
{
    if (!file)
        return false;
    const char *name = file;
    for (; *file; ++file)
        if (*file == '\\' || *file == '/')
            name = file + 1;
    return !_stricmp(name, "Tex.ini") || !_stricmp(name, "Sentry.ini");
}

static std::wstring profileText(LPCSTR text)
{
    if (!text)
        return {};
    int n = MultiByteToWideChar(CP_ACP, 0, text, -1, nullptr, 0);
    std::wstring value(n, 0);
    if (n)
        MultiByteToWideChar(CP_ACP, 0, text, -1, value.data(), n);
    return value;
}

extern "C" HFILE WINAPI SettingsExist(LPCSTR original, LPOFSTRUCT info, UINT flags)
{
    const auto &file = settings::path();
    if (file.empty())
        return OpenFile(original, info, flags);
    // A new profile may contain only Sentry and presentation settings.
    wchar_t section[8]{};
    return GetPrivateProfileSectionW(L"SYSTEM", section, 8, file.c_str()) ? 1 : HFILE_ERROR;
}

extern "C" UINT WINAPI ProfileNumber(LPCSTR section, LPCSTR key, INT fallback, LPCSTR file)
{
    if (!userProfile(file) || settings::path().empty())
        return GetPrivateProfileIntA(section, key, fallback, file);
    return GetPrivateProfileIntW(profileText(section).c_str(), profileText(key).c_str(), fallback,
                                 settings::path().c_str());
}

extern "C" DWORD WINAPI ProfileString(LPCSTR section, LPCSTR key, LPCSTR fallback, LPSTR out, DWORD size, LPCSTR file)
{
    if (!userProfile(file) || settings::path().empty())
        return GetPrivateProfileStringA(section, key, fallback, out, size, file);
    if (!out || !size)
        return 0;
    std::vector<wchar_t> value(size);
    DWORD n = GetPrivateProfileStringW(profileText(section).c_str(), profileText(key).c_str(),
                                       profileText(fallback).c_str(), value.data(), size, settings::path().c_str());
    int bytes = 0;
    while (n && !(bytes = WideCharToMultiByte(CP_ACP, 0, value.data(), n, out, size - 1, nullptr, nullptr)))
        --n;
    out[bytes] = 0;
    return bytes;
}

extern "C" BOOL WINAPI ProfileWrite(LPCSTR section, LPCSTR key, LPCSTR value, LPCSTR file)
{
    if (!userProfile(file))
        return WritePrivateProfileStringA(section, key, value, file);
    return !settings::path().empty() &&
           WritePrivateProfileStringW(section ? profileText(section).c_str() : nullptr,
                                      key ? profileText(key).c_str() : nullptr,
                                      value ? profileText(value).c_str() : nullptr, settings::path().c_str());
}

#include "preferences.inl"
#include "controls.inl"
// The outer loop drains messages, resumes pending scripts, then runs the
// room or the non-room scene. Pace once here even when nothing is drawn.
// Individual opcodes, input callbacks and movie wakes have no frame wait.
extern "C" int __cdecl GameplayPump(int limit)
{
    if (display) display->pacer.pace(display->window);
    return game<int(__cdecl *)(int)>(0x42ad8f)(limit);
}
static DWORD idleInterval()
{
    if (!display) return 16;
    display->pacer.ensure(display->window);
    return DWORD((display->pacer.period+999999)/1000000);
}
static void awaitInput(DWORD ms)
{
    if (ms) MsgWaitForMultipleObjectsEx(0,nullptr,ms,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
}
// The script reset transition allows two seconds for queued messages.
// Preserve the original filtered pump and wake immediately for input.
extern "C" void WINAPI ResetPump(DWORD elapsed)
{
    if (elapsed < 2000) awaitInput(std::min(idleInterval(),2000UL-elapsed));
    game<void(__cdecl *)()>(0x42aa45)();
}
// Dialog and panel loops drain the queue. Sleep only while it is empty,
// without delaying timers, movie wakes, paints or player input.
extern "C" int __fastcall DialogDispatch(P manager)
{
    if (!at<int>(manager,0x98) && !at<int>(manager,0) && !at<int>(manager,0xb0))
        awaitInput(idleInterval());
    return game<int(__thiscall *)(P)>(0x4c6d7e)(manager);
}
extern "C" void WINAPI PanelIdle(DWORD)
{
    awaitInput(idleInterval());
}
// Mode zero deliberately suppresses all puzzle interaction. Run only
// WinMan's sprite move, never MouseWindow or the dialog hover handler.
static void moveLockedCursor(const MSG &msg)
{
    auto d = display.get();
    if (!d || msg.message != WM_MOUSEMOVE || !d->window || msg.hwnd != d->window ||
        d->inactive || d->changingFocus || d->busy || d->inFrame)
        return;
    P manager = *game<P *>(0x53e83c);
    P cursor = manager ? at<P>(manager, 0xd4) : nullptr;
    if (!cursor || at<int>(cursor, 0x38) != 0x82 || at<int>(cursor, 0x34) <= 0)
        return;
    auto p = d->logical({GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)});
    game<void(__thiscall *)(P, int, int)>(0x4d3166)(cursor, p.x, p.y);
    if (display.get() == d)
        d->paintUI(true);
}
extern "C" BOOL WINAPI PuzzleRead(MSG *message, int mode)
{
    BOOL result = GetMessageA(message, nullptr, 0, 0);
    if (result > 0 && mode == 0)
        moveLockedCursor(*message);
    return result;
}
extern "C" BOOL WINAPI PuzzleMessage(MSG *message,DWORD deadline)
{
    LONG left=LONG(deadline-GetTickCount());
    if (left>=0) awaitInput(std::min(idleInterval(),DWORD(left)+1));
    return PeekMessageA(message,nullptr,0,0,PM_NOREMOVE);
}
// The shipped scan converter receives a hidden result pointer, two spans
// and ECX's pixel count on the stack. Preserve its original pointer result.
extern "C" Pixel **__fastcall Scan(P canvas, void *, Pixel **out, Pixel *src, Pixel *dst, unsigned count)
{
    auto nativeScan = game<Pixel **(__thiscall *)(P, Pixel **, Pixel *, Pixel *, unsigned)>(0x48d1d0);
    if (!display || !canvas || !dst || !count || count > 4096 || (unsigned(at<int>(canvas, 16)) + 1) / 8 != 4)
        return nativeScan(canvas, out, src, dst, count);
    auto &d = *display;

    auto mode = (at<unsigned short>(canvas, 0x5e) >> 4) & 15;
    // Parameterized canvas operations selected by 004A3D76.
    if ((mode != 5 && mode != 7 && mode != 10 && mode != 13 && mode != 14) ||
        !(d.inFrame || d.roomUI || d.movie.active || !d.held.empty()))
        return nativeScan(canvas, out, src, dst, count);
    return blendSpan(canvas, dst, count, d.span.data(), d.light.data(),
                     [&] { return nativeScan(canvas, out, src, dst, count); });
}
// FLC palette entries are XRGB. The spare byte is undefined even when
// the destination is a canvas that carries our premultiplied coverage.
// The native converter handles scaling and skips. Preserve skipped pixels
// and compare the color key using the six significant bits of each legacy palette channel.
Pixel spritePixel(Pixel before, Pixel after, bool keyed, Pixel key)
{
    if (before == after || (keyed && matchesPaletteKey(after, key)))
        return before;
    return after | 0xff000000u;
}
extern "C" Pixel **__fastcall SpriteScan(P canvas, void *edx, Pixel **out, Pixel *src, Pixel *dst, unsigned count)
{
    if (!display || !canvas || !dst || !count || count > display->span.size() || at<int>(canvas, 16) != 32 ||
        (at<unsigned short>(canvas, 0x5e) & 0xf0))
        return Scan(canvas, edx, out, src, dst, count);
    // 004A3FE0 selects 0 for a palette fill, 2 for indexed pixels
    // and 7 for a full RGB32 save-under restore. Leave restores intact.
    unsigned source = at<unsigned short>(canvas, 0x5e) & 7;
    if (source != 0 && source != 2)
        return Scan(canvas, edx, out, src, dst, count);
    auto old = display->span.data();
    std::copy_n(dst, count, old);
    auto ret =
        game<Pixel **(__thiscall *)(P, Pixel **, Pixel *, Pixel *, unsigned)>(0x48d1d0)(canvas, out, src, dst, count);
    bool keyed = (at<unsigned short>(canvas, 0x5e) & 8) != 0;
    Pixel key = at<Pixel>(canvas, 0xd4);
    for (unsigned i = 0; i < count; i++)
        dst[i] = spritePixel(old[i], dst[i], keyed, key);
    return ret;
}
// FLC shadow and antialias callbacks bypass Scan. Use the animation's
// saved background so repeated frames never accumulate opacity.
Pixel spriteOver(Pixel background, Pixel color, unsigned opacity)
{
    if (!opacity)
        return background;
    Pixel under = background == transparent ? 0 : background;
    Pixel rgb = 0;
    for (unsigned k = 0; k < 24; k += 8)
        rgb |= ((((color >> k) & 255) * opacity + ((under >> k) & 255) * (255 - opacity) + 127) / 255) << k;
    return covered(background, rgb, 255 - opacity);
}
extern "C" void __cdecl SpriteShadow(Pixel *dst, const Pixel *background)
{
    *dst = spriteOver(*background, 0, 128);
}
extern "C" void __cdecl SpriteEdge(P anim, unsigned char weight, Pixel *dst, unsigned char index,
                                   const Pixel *background)
{
    auto palette = anim + 0xa8 + 3 * index;
    Pixel color = palette[0] | (palette[1] << 8) | (palette[2] << 16);
    unsigned scale = std::max(1u, at<unsigned>(anim, 0x3e0));
    *dst = spriteOver(*background, color, (std::min<unsigned>(weight, scale) * 255 + scale / 2) / scale);
}
extern "C" void __fastcall Painted(P cursor, P)
{
    game<void(__fastcall *)(P)>(0x4d39c1)(cursor);
    if (!display)
        return;
    if (display->inFrame || display->busy || !display->window ||
        GetWindowThreadProcessId(display->window, nullptr) != GetCurrentThreadId())
        return;
    display->paintUI();
}
// Game viewport setup (00469796) feeds both the projection and the
// original polygon picker. There is no second widescreen mouse transform.
extern "C" void __fastcall ViewSize(P, void *, int *x, int *y, int *width, int *height)
{
    *x = *y = 0;
    *width = display ? int(display->w) : 800;
    *height = display ? int(display->h) : 600;
}
METHOD InventoryHit(P panel, void *, int x, int y)
{
    if (!display)
        return 0;
    auto state = at<int>(panel, 0x90);
    auto &d = *display;
    int extent = 223;
    return (state == 5 || state == 6) && x >= int(d.w) - extent && x < int(d.w) && y >= 0 && y < 136;
}
extern "C" P __fastcall Caption(P button, void *, int x, int y, int width, int height, P owner)
{
    if (display)
        x += display->screen().inset();
    return game<P(__thiscall *)(P, int, int, int, int, P)>(0x49a940)(button, x, y, width, height, owner);
}
extern "C" void __fastcall CaptionMove(P button, void *, int x, int y, int width, int height)
{
    if (display)
        x += display->screen().inset();
    game<void(__thiscall *)(P, int, int, int, int)>(0x49b8be)(button, x, y, width, height);
}
namespace walking
{
struct Vec
{
    float x, y, z;
};
static_assert(sizeof(Vec) == 12);

// A single long tangent can carry the player away from a rounded corner.
// Resample the requested direction as contact changes. Keep ordinary free
// movement on one sweep and leave floor, camera and input updates alone.
template<class Sweep>
Vec advance(Vec start, Vec delta, Vec &slide, Sweep sweep)
{
    Vec first = sweep(start, delta, slide);
    if (!slide.x && !slide.z)
        return first;

    // Limit each contact step to 1/25 of the 0.6-unit collision radius.
    // Cap work during stalls. Short moves use the caller's normal slide.
    const float steps = std::hypot(delta.x, delta.z) * 1000.f / 24.f;
    if (!(steps > 1))
        return first;
    const unsigned count = unsigned(std::min(64.f, std::ceil(steps)));
    const Vec step{delta.x / count, delta.y / count, delta.z / count};
    double x = 0, y = 0, z = 0;
    auto position = [&]() { return Vec{float(start.x + x), float(start.y + y), float(start.z + z)}; };
    for (unsigned i = 0; i < count; ++i)
    {
        Vec tangent{};
        Vec part = sweep(position(), step, tangent);
        x += part.x;
        y += part.y;
        z += part.z;
        if (tangent.x || tangent.z)
        {
            Vec unused{};
            part = sweep(position(), tangent, unused);
            x += part.x;
            y += part.y;
            z += part.z;
        }
    }
    slide = {}; // Both passes have already been applied for every substep.
    return {float(x), float(y), float(z)};
}
}
extern "C" walking::Vec *__fastcall WalkSweep(P plane, void *, walking::Vec *result, walking::Vec start,
                                             walking::Vec delta, walking::Vec *slide)
{
    using walking::Vec;
    auto move = game<Vec *(__thiscall *)(P, Vec *, Vec, Vec, Vec *)>(0x51086f);
    *result = walking::advance(start, delta, *slide, [&](Vec origin, Vec motion, Vec &tangent) {
        Vec out{};
        move(plane, &out, origin, motion, &tangent);
        return out;
    });
    return result;
}
template<class Tick>
void pitchStep(P scene, unsigned ms, float &remaining, Tick tick)
{
    if (!ms || !remaining)
    {
        tick(scene, ms);
        return;
    }
    auto &rate = at<float>(scene, 0x95c);
    auto &centering = at<int>(scene, 0x948);
    // Direct pitch input takes over without stacking velocities or
    // leaving a delayed wheel movement when the key is released.
    if (rate && !centering)
    {
        remaining = 0;
        tick(scene, ms);
        return;
    }
    // Use the same degrees per second as unmodified keyboard pitch.
    // Discard excess travel at either stop so reversal responds at once.
    const float speed = std::abs(at<float>(scene, 0x970));
    const float pitch = at<float>(scene, 0x938);
    remaining = std::clamp(remaining, -90.f - pitch, 90.f - pitch);
    const float seconds = ms / 1000.f;
    const float step = std::clamp(remaining, -speed * seconds, speed * seconds);
    remaining -= step;
    centering = 0;
    rate = step / seconds;
    tick(scene, ms);
    rate = 0;
}
extern "C" void __fastcall WheelTick(P scene, void *, unsigned ms)
{
    auto tick = game<void(__thiscall *)(P, unsigned)>(0x4f8614);
    auto d = display.get();
    if (d && controls::current().modern) controls::tick(scene,ms,*d);
    if (!d || !d->wheelDegrees)
        return tick(scene, ms);
    if (!d->roomInput() || !motionEnabled())
        d->wheelDegrees = 0;
    pitchStep(scene, ms, d->wheelDegrees, tick);
}
extern "C" void __fastcall LookCenter(P cursor, void *, int x, int y)
{
    if (display)
    {
        x = display->w / 2;
        y = display->h / 2;
        P root = *game<P *>(0x53e848);
        if (root)
        {
            at<int>(root, 0x90) = x;
            at<int>(root, 0x94) = y;
        }
    }
    game<void(__thiscall *)(P, int, int)>(0x4d2973)(cursor, x, y);
}
// The notebook substitutes a character JPEG for the preceding clip.
// Keep that authored pose on the DVD plane, independent of UI dimensions.

extern "C" void __fastcall NotebookStill(P dst, void *, int x, int y, int right, int bottom, P src, int sx, int sy,
                                         int sr, int sb)
{
    if (!display || !dst || !src || at<int>(src, 8) != 720 || at<int>(src, 12) != 480 || at<int>(src, 16) != 32 ||
        at<int>(dst, 16) != 32 || at<int>(dst, 8) != int(display->w) || at<int>(dst, 12) != int(display->h))
    {
        game<void(__thiscall *)(P, int, int, int, int, P, int, int, int, int)>(0x4a92cd)(dst, x, y, right, bottom, src,
                                                                                         sx, sy, sr, sb);
        return;
    }
    auto &d = *display;
    d.holdStill([&](int line) { return canvasRow(src, line); });
    // BeginPaint has locked the primary. Clear its previous backdrop
    // before Window::Show paints the notebook controls.
    for (unsigned line = 0; line < d.h; line++)
        std::fill_n(canvasRow(dst, line), d.w, transparent);
}
extern "C" void __fastcall Backdrop(P canvas, void *, int x, int y, int right, int bottom)
{
    if (display)
    {

        right = int(display->w) - 1;
        bottom = int(display->h) - 1;
    }
    game<void(__thiscall *)(P, int, int, int, int)>(0x4a4cfa)(canvas, x, y, right, bottom);
}
extern "C" void __fastcall TitleBackdrop(P canvas, void *, int x, int y, int right, int bottom)
{
    if (display)
    {
        display->resetBackdrop();
        display->menu = true;
    }
    Backdrop(canvas, nullptr, x, y, right, bottom);
}
// Preserve the original palette conversion, then separate just the title
// from the full-width UI. The compositor scales each layer exactly once.
extern "C" void __fastcall TitleArt(P dst, void *, int x, int y, P src, int l, int t, int r, int b)
{
    game<void(__thiscall *)(P, int, int, P, int, int, int, int)>(0x4a820e)(dst, x, y, src, l, t, r, b);
    if (!display || !src || at<int>(src, 8) != 640 || at<int>(src, 12) != 480 || x < 0 || y < 0 ||
        unsigned(x + 640) > display->w || unsigned(y + 480) > display->h || at<int>(dst, 16) != 32)
        return;
    auto &d = *display;
    d.retainArtwork([&](unsigned line) { return canvasRow(dst, line); }, x, y, false);
    report("title 640 x 480, independent backdrop");
}
// Run the module with the dimensions used by its native layout. Keep
// the backing allocation and row pitch intact. Score, captions and
// pointer limits then share the same coordinates as the puzzle art.
extern "C" void WINAPI PuzzleModule(P entry, int first, int second)
{
    using Module = void(__cdecl *)(int,int);
    auto run = at<Module>(entry, 0);
    // Four unused table entries point to the same empty routine.
    // They have no artwork and must leave the current frame alone.
    if (run == game<Module>(0x41424c))
        return run(first, second);
    auto d = display.get();
    P manager = *game<P *>(0x53e83c);
    P canvas = manager ? at<P>(manager, 0x1c) : nullptr;
    if (!d || !canvas || d->puzzle || d->w < 640 || d->h < 480)
        return run(first, second);
    const auto previousClip = d->cursorClip;
    const bool previousClient = d->clipClient;
    const int width = at<int>(canvas, 8), height = at<int>(canvas, 12);
    if (d->heldPuzzle) d->resetBackdrop();
    d->puzzle = true;
    d->cursorClip = {};
    at<int>(canvas, 8) = 640;
    at<int>(canvas, 12) = 480;
    run(first, second);
    if (display.get() == d)
    {
        // Remove the software cursor before taking the still. Redraw it
        // on the restored canvas so its save-under follows the new layout.
        P cursor = at<P>(manager, 0xd4);
        bool visible = cursor && at<int>(cursor, 0x38) == 0x82 && at<int>(cursor, 0x34) == 1;
        if (visible) game<void(__thiscall *)(P, int)>(0x4d4373)(cursor, 1);
        d->retainArtwork([&](unsigned line) { return d->primary.data() + line * d->w; }, 0, 0, true);
        at<int>(canvas, 8) = width;
        at<int>(canvas, 12) = height;
        d->puzzle = false;
        if (visible) game<void(__fastcall *)(P)>(0x4d39c1)(cursor);
        d->cursorClip = previousClip;
        d->clipClient = previousClient;
        if (d->wantsClip()) d->applyClip();
        else Confine(nullptr);
    }
}
// Only full menu pages take over a conversation. Choice boxes, subtitles
// and the pull-down panel remain overlays on the held picture.
METHOD FilmMenuModal(P dialog)
{
    auto d = display.get();
    auto run = game<int(__thiscall *)(P)>(0x4c33d8);
    if (!d || d->menu || (!d->movie.active && d->held.empty()))
        return run(dialog);

    P manager = *game<P *>(0x53e83c);
    P cursor = manager ? at<P>(manager, 0xd4) : nullptr;
    auto hide = [&] {
        if (!cursor || at<int>(cursor, 0x38) != 0x82 || at<int>(cursor, 0x34) != 1)
            return false;
        game<void(__thiscall *)(P, int)>(0x4d4373)(cursor, 1);
        return true;
    };
    auto show = [&] { game<void(__fastcall *)(P)>(0x4d39c1)(cursor); };
    std::vector<Pixel> saved;
    bool visible = hide();
    bool isolated = d->enterFilmMenu(saved);
    if (visible) show();
    int result = run(dialog);
    if (isolated && display.get() == d)
    {
        visible = hide();
        d->leaveFilmMenu(saved);
        if (visible) show();
        d->paintUI(true);
    }
    return result;
}
METHOD ExamineModal(P dialog)
{
    auto owner = display.get();
    bool previous = owner && owner->examine;
    if (owner)
        owner->examine = !at<int>(dialog, 0x25e) && at<int>(dialog, 0x26e);
    int result = game<int(__thiscall *)(P)>(0x4c33d8)(dialog);
    if (owner && display.get() == owner)
        owner->examine = previous;
    return result;
}
// The recovered Canvas constructors read dimensions, byte stride and depth
// from their stack-local descriptor. The two surfaces share the same layout.
using Pixels = std::vector<Pixel>;
extern "C" void WINAPI DescribeCanvas(Pixels *surface, P desc)
{
    auto &d = *display;
    at<unsigned>(desc, 8) = d.h;
    at<unsigned>(desc, 12) = d.w;
    at<unsigned>(desc, 16) = d.w * sizeof(Pixel);
    at<unsigned>(desc, 84) = 32;
    at<Pixel *>(desc, 36) = surface->data();
}
METHOD BeginCanvas(P canvas, void *, P)
{
    auto surface = at<Pixels *>(canvas, 0x7c);
    auto shared = at<unsigned *>(canvas, 4);
    if (surface && shared && shared[0])
    {
        if (!shared[1])
            at<Pixel *>(canvas, 0x44) = surface->data();
        ++shared[1];
    }
    return 1;
}
METHOD EndCanvas(P canvas, void *, P)
{
    auto shared = at<unsigned *>(canvas, 4);
    if (shared && shared[1])
        --shared[1];
    return 0;
}
METHOD BindCanvas(P v)
{
    if (!display || display->video != v)
        return E_FAIL;
    at<Pixels *>(v, 12) = &display->primary;
    at<Pixels *>(v, 20) = &display->back;
    at<Pixel *>(v, 0x1a9e) = display->primary.data();
    at<Pixel *>(v, 0x1aa2) = display->back.data();
    return S_OK;
}
METHOD ReleaseCanvas(P v)
{
    if (display && display->video == v)
    {
        auto window = display->window;
        if (window && IsWindow(window))
            DestroyWindow(window);
        detach();
    }
    at<P>(v, 12) = at<P>(v, 20) = at<P>(v, 0x1a9e) = at<P>(v, 0x1aa2) = nullptr;
    at<HWND>(v, 0) = nullptr;
    return 0;
}
METHOD Video(P v, void *, HWND window, void *, int, unsigned, unsigned mode)
{
    report("video start");
    detach();
    at<HWND>(v, 0) = window;
    at<unsigned>(v, 0x1ac6) = 8;
    at<unsigned>(v, 0x1ace) = mode;
    return 0;
}
extern "C" void __fastcall ExamineLayout(P dialog, P canvas)
{
    int x = (at<int>(canvas, 8) - 640) / 2, y = (at<int>(canvas, 12) - 480) / 2;
    at<int>(dialog, 0x272) = x;
    at<int>(dialog, 0x276) = y;
    report("examination origin %d,%d", x, y);
}
// The recovered panel loops set a 10 ms deadline before each step.
// Both use this monotonic clock and wait without spinning the game thread.
extern "C" DWORD WINAPI PanelClock()
{
    using namespace std::chrono;
    return DWORD(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}
extern "C" DWORD WINAPI PanelWait(DWORD deadline)
{
    DWORD now = PanelClock();
    LONG delay = LONG(deadline - now);
    if (delay <= 0)
        return now;
    struct Timer
    {
        HANDLE handle = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                               TIMER_MODIFY_STATE | SYNCHRONIZE);
        ~Timer()
        {
            if (handle)
                CloseHandle(handle);
        }
    };
    static Timer timer;
    LARGE_INTEGER due{};
    due.QuadPart = -10000LL * delay;
    if (timer.handle && SetWaitableTimer(timer.handle, &due, 0, nullptr, nullptr, FALSE))
        WaitForSingleObject(timer.handle, delay + 10);
    else
        Sleep(delay);
    return PanelClock();
}
// Retain the game's picking and drop coordinates. A move no longer erases
// the previous item or causes a nested paint between position updates.
extern "C" void __cdecl DragMove(int x, int y)
{
    if (!*game<int *>(0x53c7b8))
        return;
    *game<int *>(0x53c784) = x;
    *game<int *>(0x53c788) = y;
    x = std::min(std::max(0, x - *game<int *>(0x53c794)), *game<int *>(0x53c79c));
    y = std::min(std::max(0, y - *game<int *>(0x53c798)), *game<int *>(0x53c7a0));
    *game<int *>(0x53c7a8) = *game<int *>(0x53c77c) = x;
    *game<int *>(0x53c7ac) = *game<int *>(0x53c780) = y;
    if (display)
    {
        display->drag.x = x;
        display->drag.y = y;
    }
}
extern "C" void __cdecl DragShow()
{
    if (!*game<int *>(0x53c7b8))
        return;
    *game<int *>(0x53c778) = 1;
    if (display)
        display->drag = {*game<P *>(0x53c770), *game<int *>(0x53c7a8), *game<int *>(0x53c7ac)};
}
extern "C" void __cdecl DragEnd()
{
    if (display)
        display->drag = {};
    *game<int *>(0x53c778) = 0;
}
extern "C" unsigned __cdecl Caps(void *)
{
    *game<int *>(0x53ea04) = 1;
    return 3;
}
// The game checks these flags on transitions. DXGI owns the window.
METHOD CanvasMode(P v, void *, unsigned flags)
{
    if (!v || !at<HWND>(v, 0))
        return E_UNEXPECTED;
    at<unsigned>(v, 0x1ac6) = flags;
    at<int>(v, 0x34) = 0;
    return S_OK;
}
METHOD CanvasActivate(P v, void *, unsigned flags, HWND)
{
    return CanvasMode(v, nullptr, flags);
}
METHOD Mode(P v, void *, int w, int h, int, int, int)
{
    at<int>(v, 0x1aae) = w;
    at<int>(v, 0x1ab2) = h;
    at<int>(v, 0x1ab6) = 32;
    at<int>(v, 0x1aba) = at<int>(v, 0x1abe) = 0;
    return 0;
}
METHOD Primary(P v, void *, Pixels **out, unsigned flags)
try
{
    detach();
    auto d = std::make_unique<Display>();
    d->video = v;
    d->window = at<HWND>(v, 0);
    d->w = at<unsigned>(v, 0x1aae);
    d->h = at<unsigned>(v, 0x1ab2) = 600;
    require(d->w && d->w <= 4096 && d->h && d->h <= 4096, "canvas");
    startDisplay(*d);
    require(d->w <= 4096, "canvas aspect");
    at<unsigned>(v, 0x1aae) = d->w;
    *game<unsigned *>(0x5f4000) = d->w; // first word of .ovdata (link.cjs)
    d->camera = {0, 0, float(d->w), float(d->h)};
    d->layer.resize(d->w * d->h);
    d->held.reserve(720 * 480);

    report("native DVD player, bicubic %d", d->gpu.cubicMovies);
    d->primary.resize(d->w * d->h);
    d->back.resize(d->w * d->h);
    at<int>(v, 0x1aca) = 1;
    at<int>(v, 0x1ac2) = flags;
    at<int>(v, 0x1a7e) = 32;
    at<int>(v, 0x34) = 0;
    report("primary %u x %u desktop %u x %u MSAA %u", d->w, d->h, d->gpu.width, d->gpu.height, d->gpu.samples);
    display = std::move(d);
    BindCanvas(v);
    if (out)
        *out = &display->primary;
    display->original = (WNDPROC)SetWindowLongPtrA(display->window, GWLP_WNDPROC, LONG_PTR(route));
    SetTimer(display->window, refresh, 10, nullptr);
    return S_OK;
}
catch (HRESULT hr)
{
    report("primary failed %08lx", hr);
    return hr;
}
catch (...)
{
    report("primary exception");
    return E_FAIL;
}
METHOD Back(P v, void *, Pixels **out, unsigned)
{
    if (!display)
        return E_FAIL;
    if (FAILED(BindCanvas(v)))
        return E_FAIL;
    if (out)
        *out = &display->back;
    return 0;
}
METHOD Flip(P, void *, unsigned)
{
    if (!display)
        return E_FAIL;
    auto &d = *display;
    d.publish();

    d.inFrame = false;
    d.present(true);
    return S_OK;
}
extern "C" BOOL WINAPI GetPoint(POINT *p)
{
    if (!GetCursorPos(p))
        return FALSE;
    if (display && display->window)
    {
        ScreenToClient(display->window, p);
        *p = display->logical(*p);
    }
    return TRUE;
}
extern "C" BOOL WINAPI SetPoint(int x, int y)
{
    POINT p{x, y};
    if (display && display->window)
    {
        if (display->cursorClip.right && (display->inactive || GetForegroundWindow() != display->window))
            return FALSE;
        p = display->physical(p);
        RECT client{};
        if (!GetClientRect(display->window, &client) || !client.right || !client.bottom)
            return FALSE;
        p.x = std::clamp(p.x, 0L, client.right - 1);
        p.y = std::clamp(p.y, 0L, client.bottom - 1);
        ClientToScreen(display->window, &p);
    }
    return SetCursorPos(p.x, p.y);
}
extern "C" BOOL WINAPI Confine(const RECT *r)
{
    if (!display || !display->window || !display->w || !display->h)
        return ClipCursor(r);
    auto &d = *display;
    // Null temporarily releases Windows capture during task switching.
    if (!r)
    {
        if (!d.changingFocus) d.clipClient = false;
        return ClipCursor(nullptr);
    }
    d.setCursorClip(*r);
    if (r != &d.cursorClip && !d.changingFocus)
        report("Cursor limits %ld %ld %ld %ld client %u x %u", r->left, r->top, r->right, r->bottom,
               d.gpu.clientW, d.gpu.clientH);
    return d.applyClip();
}
RECT Display::clientLimits(RECT rect) const
{
    if (cursorClip.right)
    {
        auto c = cursorClip;
        auto a = physical({c.left, c.top}), b = physical({c.right, c.bottom});
        auto last = physical({c.right - 1, c.bottom - 1});
        b.x = std::max(b.x, last.x + 1);
        b.y = std::max(b.y, last.y + 1);
        // A downscaled window can collapse a one-cell lock to zero pixels.
        rect.left = std::clamp(a.x, 0L, rect.right - 1);
        rect.top = std::clamp(a.y, 0L, rect.bottom - 1);
        rect.right = std::clamp(b.x, rect.left + 1, rect.right);
        rect.bottom = std::clamp(b.y, rect.top + 1, rect.bottom);
    }
    return rect;
}
BOOL Display::applyClip() const
{
    if (!wantsClip() || inactive || GetForegroundWindow() != window || IsIconic(window))
        return TRUE;
    RECT rect{};
    if (!GetClientRect(window, &rect) || !rect.right || !rect.bottom)
        return FALSE;
    rect = clientLimits(rect);
    MapWindowPoints(window, nullptr, reinterpret_cast<POINT *>(&rect), 2);
    return ClipCursor(&rect);
}

// Project a wider frustum before the game's BSP clip and projection passes.
METHOD Camera(P cam, void *, float w, float h, float x, float y, float fov)
{
    if (display && w > 0 && h > 0)
    {
        auto &d = *display;
        // The original picks a different horizontal FOV at aspect >1.4.
        // Preserve the full-height room's vertical angle continuously.
        fov = d.screen().horizontalFov(1.0471975512f);
        d.camera = {x, y, w, h};
        report("camera %.1f %.1f %.1f %.1f fov %.4f", x, y, w, h, fov);
    }
    at<int>(cam, 0x3d0) = 1;
    at<float>(cam, 0x3d4) = fov;
    at<float>(cam, 0x3d8) = w;
    at<float>(cam, 0x3dc) = h;
    at<float>(cam, 0x3e0) = x;
    at<float>(cam, 0x3e4) = y;
    return 0;
}
METHOD Init(P r)
{
    if (!display)
        return E_FAIL;
    at<unsigned>(r, 4) = 0;
    at<unsigned>(r, 12) = 1;
    at<unsigned>(r, 0x1ac) = display->w;
    at<unsigned>(r, 0x1b0) = display->h;
    // Square-only devices trigger 0050B495, which rescales the world and object UVs.
    at<unsigned>(r, 0x3078) = 0;
    report("D3D11 raster initialized");
    return 0;
}
METHOD Noop(P)
{
    return 0;
}
METHOD Option(P, void *, int)
{
    return 0;
}
METHOD Filter(P, void *, int, int, int)
{
    return 0;
}
METHOD Bits(P)
{
    return 8;
}
METHOD Memory(P)
{
    return 96 * 1024 * 1024;
}
METHOD Budget(P, void *, int)
{
    return 96 * 1024 * 1024;
}
METHOD ClearMaps(P)
{
    if (display)
    {
        auto &d = *display;
        d.gpu.textures = {};
        // Release each image separately to avoid a 256 KiB stack temporary.
        for (auto &image : d.images)
            image = Image{};
        controls::motion.reset();
        d.map = Map{};
        d.hasScene = false;
        d.wheelDegrees = 0;
        d.inFrame = false;
    }
    return 0;
}
METHOD Register(P, void *, P source, unsigned slot, unsigned *handle)
try
{
    if (!display || !source || slot >= display->images.size())
        return E_INVALIDARG;
    auto &d = *display;
    if (!slot || d.map.data.empty())
    {
        d.map.load(readMap(at<HFILE>(source, 0)));
        at<unsigned>(source, 0x34) = 0;
        report("map slots %u records %u anim %u", d.map.slots, d.map.records, at<unsigned>(source, 0x68));
    }
    require(slot < d.map.slots, "bad slot");
    auto &image = d.images[slot];
    image = d.map.texture(slot);
    d.gpu.upload(slot, image);
    auto entries = at<P>(source, 0xa4);
    at<unsigned>(entries, 20 * slot + 4) = 0;
    if (handle)
        *handle = slot;
    if (slot + 1 == d.map.slots)
        report("uploaded %u materials", slot + 1);
    return 0;
}
catch (std::exception &e)
{
    report("slot %u %s", slot, e.what());
    return E_FAIL;
}
catch (HRESULT hr)
{
    report("slot %u %08lx", slot, hr);
    return hr;
}
METHOD Begin(P)
{
    if (!display)
        return E_FAIL;
    auto &d = *display;
    d.resetBackdrop();
    d.inFrame = true;
    std::fill(d.back.begin(), d.back.end(), transparent);
    return S_OK;
}
METHOD Draw(P, void *, const Vertex *v, const int *starts, const int *counts, const short *const *faces, int polys)
try
{
    auto &d = *display;
    auto &g = d.gpu;
    g.stream.clear();
    g.batches.clear();
    if (polys < 0 || polys > 50000)
        return E_INVALIDARG;
    for (int i = 0; i < polys; i++)
    {
        if (!faces[i] || starts[i] < 0 || counts[i] < 3)
            continue;
        g.triangles(v + starts[i], counts[i], unsigned(faces[i][3]));
    }
    if (d.flips < 3)
        report("polygons %d triangles %u draws %u", polys, unsigned(g.stream.size() / 3), unsigned(g.batches.size()));
    g.draw(d.camera);
    d.hasScene = true;
    return 0;
}
catch (HRESULT hr)
{
    report("world draw %08lx", hr);
    return hr;
}
catch (...)
{
    return E_FAIL;
}
METHOD Present(P)
{
    if (!display)
        return E_FAIL;
    auto &d = *display;
    d.publish();
    if (!d.movie.active)
        d.held.clear();
    return S_OK;
}
extern "C" void WINAPI AfterWorld()
{
    auto cursor = []() { return at<P>(*game<P *>(0x53e83c), 0xd4); };
    game<void(__fastcall *)(P)>(0x4d39c1)(cursor());
    if (display)
    {
        display->inFrame = false;
        display->present(true);
    }
    game<void(__fastcall *)(P)>(0x4d51a7)(cursor());
}
// In the indexed profile the game's animator writes byte indices between
// lock and unlock, and may change palette entries during the same update.
METHOD Indices(P, void *, unsigned slot, int *pitch)
{
    if (!display || slot >= 256 || !pitch)
        return 0;
    auto &im = display->images[slot];
    *pitch = im.w;
    return reinterpret_cast<int>(im.indices.data());
}
METHOD Refresh(P, void *, unsigned slot)
try
{
    if (!display || slot >= 256)
        return E_INVALIDARG;
    auto &d = *display;
    auto &im = d.images[slot];
    if (!im.w)
        return E_INVALIDARG;
    d.gpu.refresh(slot, im);
    return 0;
}
catch (...)
{
    return E_FAIL;
}
METHOD Palette(P, void *, unsigned slot, const Pixel *entries, unsigned n)
{
    if (!display || slot >= 256 || !entries || n > 256)
        return E_INVALIDARG;
    std::copy_n(entries, n, display->images[slot].palette.begin());
    return Refresh(nullptr, nullptr, slot);
}
METHOD Slot(P, void *, unsigned id)
{
    return id < 256 ? int(id) : -1;
}
METHOD Replace(P, void *, unsigned id, P data)
{
    if (!display || id >= 256 || !data)
        return E_INVALIDARG;
    auto &im = display->images[id];
    if (at<unsigned>(data, 0) != im.w || at<unsigned>(data, 4) != im.h)
        return E_INVALIDARG;
    auto indices = at<void *>(data, 32);
    if (!indices || !at<Pixel *>(data, 28) || im.indices.empty())
        return E_INVALIDARG;
    memmove(im.indices.data(), indices, im.indices.size());
    return Palette(nullptr, nullptr, id, at<Pixel *>(data, 28), 256);
}
// Native DVD player lifecycle.
extern "C" LONG WINAPI MovieClose()
{
    if (display)
    {
        display->retain();
        display->movie = {};
        display->player.reset();
    }
    return 0;
}
extern "C" LONG WINAPI MovieOpen(char *path)
try
{
    if (!display || !path || display->w < 720 || display->h < 480)
        return 1;
    MovieClose();
    auto &d = *display;
    const char *file = path;
    for (auto p = path; *p; p++)
        if (*p == '/' || *p == '\\')
            file = p + 1;
    d.movie.full = _stricmp(file, "TUTORIAL.VOB") == 0;
    auto player = std::make_unique<dvd::Stream>();
    player->open(path);
    d.player = std::move(player);
    report("DVD open %s", file);
    return 0;
}
catch (const std::exception &e)
{
    report("DVD open failed: %s", e.what());
    return 1;
}
extern "C" LONG WINAPI MovieRun()
try
{
    if (!display || !display->player)
        return 1;
    if (!display->movie.active || display->still)
    {
        display->roomUI = false;
        display->resetBackdrop();
        std::fill(display->primary.begin(), display->primary.end(), transparent);
    }
    display->player->run();
    display->pulse.start(display->window);
    display->movie.active = true;
    display->nextIdleReset = 0;
    display->movieProgress();
    display->player->tick();
    display->captureFilm();
    display->inFrame = false;
    return 0;
}
catch (const std::exception &e)
{
    report("DVD run failed: %s", e.what());
    MovieClose();
    return 1;
}
extern "C" LONG WINAPI MoviePause()
{
    if (display && display->player)
    {
        display->pulse.stop();
        display->player->pause();
    }
    return 0;
}
extern "C" LONG WINAPI MoviePoll(LONG *mode)
{
    if (!mode)
        return E_POINTER;
    if (display && display->movie.active)
        display->pump();
    *mode = display && display->player ? display->player->mode() : 0x20d;
    return 0;
}
extern "C" LONG WINAPI MovieVolume(long v)
{
    if (display && display->player)
        display->player->volume(v);
    return 0;
}
extern "C" LONG WINAPI MovieSeek(DWORD value, int format)
try
{
    if (!display || !display->player)
        return 1;
    int64_t t = format ? int64_t(value) * 180
                       : ((value & 255) * 60 + ((value >> 8) & 255)) * int64_t(dvd::rate) +
                             ((value >> 16) & 255) * int64_t(6006);
    display->player->seek(t);
    return 0;
}
catch (const std::exception &e)
{
    report("DVD seek failed: %s", e.what());
    return 1;
}
#include "archives.inl"
// Intercept the shared paragraph paint instead of identifying speakers
// by script call site. A blank record must remove the preceding glyphs.
extern "C" void __fastcall VoicePaint(P owner, void *, int flags)
{
    auto d = display.get();
    bool previous = d && d->narration.remove(owner);
    game<void(__thiscall *)(P,int)>(0x49ad95)(owner,flags);
    if (previous && display.get()==d && d->narration.ink.empty()) d->present(false);
}
extern "C" void __fastcall VoiceReset(P owner, void *, P text, int flags)
{
    auto d = display.get();
    bool previous = d && d->narration.remove(owner);
    at<void(__thiscall *)(P,P,int)>(at<P>(owner,0),0xc8)(owner,text,flags);
    if (previous && display.get()==d) d->present(false);
}
extern "C" void __fastcall VoiceBackground(P owner, void *, P canvas)
{
    if (display)
        display->narration.begin(owner,at<int>(canvas,8),at<int>(canvas,12));
}
extern "C" void __fastcall VoiceShadow(P canvas, void *, char *text, int flags)
{
    // The transparent plane generates the outline from glyph coverage.
    if (!display || !display->narration.owner)
        game<void(__thiscall *)(P,char *,int)>(0x4a75eb)(canvas,text,flags);
}
extern "C" void __fastcall VoiceText(P canvas, void *, char *text, int flags)
{
    auto draw = [&] { game<void(__thiscall *)(P,char *,int)>(0x4a75eb)(canvas,text,flags); };
    if (!display || !display->narration.owner) return draw();
    display->narration.line([&](int j) { return canvasRow(canvas,j); },draw,
                            at<int>(canvas,0x4c),at<int>(canvas,0x50));
}
// MovieSequenceView used to erase the entire bottom band before drawing
// a cue. During travel the panel can already be on that same canvas.
static bool separateSubtitles(P canvas)
{
    return display && display->movieDialog && at<int>(canvas, 8) >= 800 && at<int>(canvas, 12) == 600;
}
extern "C" void __fastcall SubtitleClear(P canvas, void *, int x, int y, int right, int bottom)
{
    if (separateSubtitles(canvas))
        return display->subtitles.clear();
    game<void(__thiscall *)(P, int, int, int, int)>(0x4a4cfa)(canvas, x, y, right, bottom);
}
extern "C" void __fastcall SubtitleLine(P canvas, void *, char *text, int flags)
{
    auto draw = [&] { game<void(__thiscall *)(P, char *, int)>(0x4a75eb)(canvas, text, flags); };
    auto d = display.get();
    if (!separateSubtitles(canvas) ||
        at<int>(canvas, 0x4c) != 80 || at<int>(canvas, 0x50) < 500 || at<int>(canvas, 0x50) > 545)
        return draw();
    d->subtitles.paint([&](int y) { return canvasRow(canvas, y); }, draw);
}
#include "runtime.inl"
// The puzzle is a 640x480 dialog. The original cursor rectangle uses
// exclusive right/bottom edges, inset by 15 logical pixels.
// Only service input, sent focus changes and paints during the synchronous
// voice. Dispatching thread timers here re-enters the unfinished dialog.
extern "C" DWORD WINAPI InstructionClock()
{
    MsgWaitForMultipleObjectsEx(0, nullptr, idleInterval(), QS_INPUT | QS_PAINT | QS_SENDMESSAGE,
                                MWMO_INPUTAVAILABLE);
    MSG msg{};
    for (int count = 0; count < 64 &&
         PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE | PM_QS_INPUT | PM_QS_PAINT | PM_QS_SENDMESSAGE); ++count)
    {
        if (msg.message == WM_QUIT)
        {
            PostQuitMessage(int(msg.wParam));
            break;
        }
        if (display && msg.hwnd == display->window &&
            ((msg.message >= WM_MOUSEFIRST && msg.message <= WM_MOUSELAST) ||
             (msg.message >= WM_KEYDOWN && msg.message <= WM_DEADCHAR)))
        {
            moveLockedCursor(msg);
            continue;
        }
        DispatchMessageA(&msg);
    }
    if (display && display->cursorDirty)
        display->paintUI();
    return GetTickCount();
}
namespace brain
{
constexpr int inset = 15, right = 640 - inset, bottom = 480 - inset;
constexpr bool inside(int x, int y)
{
    return x >= inset && x < right && y >= inset && y < bottom;
}

// The vessel map must see every pixel, including junctions and the goal.
// Rendering each intermediate pixel can block the message loop for seconds.
template<class Direction, class Step, class Record, class Draw>
int travel(int &x, int &y, int tx, int ty, Direction direction, Step step, Record record, Draw draw)
{
    tx = std::clamp(tx, inset, right - 1);
    ty = std::clamp(ty, inset, bottom - 1);
    const int limit = std::max(std::abs(tx - x), std::abs(ty - y));
    int moved = 0, blocked = 0;
    for (int i = 0; i < limit && (x != tx || y != ty); ++i)
    {
        int heading = 0, side = 1;
        direction(tx - x, ty - y, &heading, &side);
        bool accepted = false;
        for (int delta : {0, side, -side, 2 * side, -2 * side})
        {
            if (!step((heading + delta) & 7))
                continue;
            accepted = true;
            break;
        }
        if (!accepted)
        {
            // The same five directions would fail for the rest of this move.
            blocked = limit - i;
            break;
        }
        ++moved;
        record(x, y);
        // The legacy draw checks this rectangle and ends the modal dialog.
        if (x >= 216 && x <= 230 && y >= 176 && y <= 190)
            break;
    }
    if (moved)
        draw(x, y);
    return blocked;
}
}

extern "C" void __fastcall BrainMove(P dlg, void *, int *x, int *y, int *level, char *cell, int tx, int ty)
{
    if (!display || display->inactive || display->changingFocus || GetForegroundWindow() != display->window)
        return;
    auto dirs = game<POINT *>(0x53a680);
    auto direction = game<void(__thiscall *)(P, int, int, int *, int *)>(0x4134ea);
    auto enter = game<int(__thiscall *)(P, int, int, int *, char *)>(0x413135);
    auto record = game<void(__thiscall *)(P, int, int)>(0x4106b0);
    auto paint = game<void(__thiscall *)(P, int, int, int)>(0x4119f6);
    int startX = *x, startY = *y;
    int blocked = brain::travel(*x, *y, tx, ty,
        [&](int dx, int dy, int *heading, int *side) { direction(dlg, dx, dy, heading, side); },
        [&](int dir) {
            int nx = *x + dirs[dir].x, ny = *y + dirs[dir].y;
            if (!brain::inside(nx, ny) || !enter(dlg, nx, ny, level, cell))
                return false;
            *x = nx;
            *y = ny;
            return true;
        },
        [&](int px, int py) { record(dlg, px, py); },
        [&](int px, int py) {
            paint(dlg, px, py, 3);
            at<void(__thiscall *)(P)>(at<P>(dlg, 0), 0xf4)(dlg);
        });
    at<unsigned>(dlg, 0xb74) += blocked;
    if (std::abs(tx - startX) > 50 || std::abs(ty - startY) > 50)
        report("Brain move %d,%d to %d,%d reached %d,%d level %d", startX, startY, tx, ty, *x, *y, *level);
}

#include "scene_clock.inl"
