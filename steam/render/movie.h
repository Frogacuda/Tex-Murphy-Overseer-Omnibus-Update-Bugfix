#pragma once
#include <cstdint>
#include <memory>
#include <string>
namespace dvd
{
constexpr int rate = 180000, field = 3003;
// Keep source timestamps in 180 kHz units, advance 60 fields per wall second.
constexpr int wallRate = field * 60;
static_assert(wallRate * 1000 == rate * 1001);
struct Picture
{
    int64_t pts;
    bool progressive, top;
    int repeat;
    int fields() const
    {
        return 2 + repeat;
    }
    // -1 selects the intact progressive frame. Repeats extend its hold time.
    int parity(int index) const
    {
        return progressive ? -1 : ((top ? 0 : 1) ^ (index & 1));
    }
};
// Translate an already decoded, full-range notebook photo to the active
// player's presentation colors. Frames returned by draw() already match.
uint32_t gradeStill(uint32_t rgba);
struct Stream
{
    struct Impl;
    std::unique_ptr<Impl> p;
    Stream();
    ~Stream();
    void open(const std::string &path);
    void run();
    void pause();
    void volume(int gain);
    void seek(int64_t time);
    bool tick();
    bool draw(uint32_t *pixels, unsigned pitch);
    int mode() const;
    int64_t now() const;
};
} // namespace dvd
