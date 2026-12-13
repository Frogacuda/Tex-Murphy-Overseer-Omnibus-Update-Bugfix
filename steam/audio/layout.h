#pragma once
#include <atomic>
namespace overseer
{
// Shared by the menu and audio worker. The worker alone owns waveOut handles.
inline std::atomic<bool> requestSurround{false};
constexpr unsigned surroundMask(unsigned channels, unsigned mask)
{
    if (channels < 6) return 0;
    // Front L/R, center, LFE, then either side L/R or back L/R.
    if ((mask & 0x60f) == 0x60f) return 0x60f;
    return (mask & 0x3f) == 0x3f ? 0x3f : 0;
}
}
