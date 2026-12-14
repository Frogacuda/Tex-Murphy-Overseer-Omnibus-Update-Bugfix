#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace overseer
{
constexpr int sourceRate = 22050, outputRate = 48000;
constexpr int voiceCount = 11, profiles = 2;
struct Vec
{
    float x = 0, y = 0, z = 0;
};
struct Listener
{
    Vec position{}, forward{0, 0, 1}, up{0, 1, 0};
};
struct Model
{
    float nearBack = 1, nearFront = 1, farBack = 100, farFront = 100, gain = 1;
};
struct Source
{
    Vec position{}, direction{0, 0, 1};
    Model model{};
    bool spatial = false, directional = false;
};
// Direct-path amplitude relative to the source level. cosine = +1 in front.
float distanceGain(const Model &, float distance, float cosine);
struct Block
{
    const int16_t *samples = nullptr;
    size_t frames = 0;
    void *token = nullptr;
};
using Complete = void (*)(void *);
struct Voice
{
    Source source;
    bool muted = false;
    double seconds() const
    {
        return double(played) / clockRate;
    }
    size_t pending() const
    {
        return count;
    }
    bool owns(void *token) const
    {
        for (size_t i = 0; i < count; ++i)
            if (queue[i].token == token)
                return true;
        return false;
    }
    bool submit(Block);
    void flush(Complete);

  private:
    friend struct Mixer;
    std::array<Block, 2> queue{};
    size_t count = 0;
    unsigned cursor = 0;
    unsigned clockRate = outputRate;
    std::array<float, 16> previous{};
    float sample() const;
    uint64_t played = 0;
    std::array<float, 32> history{};
    unsigned head = 0;
    float left = 0, right = 0, lag = 0, filtered = 0;
    std::array<float, 5> speakers{};
    bool cold = true;
    void pop(Complete);
};
struct Mixer
{
    Listener listener;
    std::array<Voice, voiceCount * profiles> voices{};
    bool connected = true;
    explicit Mixer(unsigned hz = outputRate);
    unsigned rate() const
    {
        return hz;
    }
    void setRoom(float seconds, float intensity);
    // One serialized owner. Completion callbacks only signal consumers.
    // Interleaved L/R or L/R/C/LFE/SL/SR (rear pair on back-speaker devices).
    void render(float *output, size_t frames, Complete, bool surround = false);
    void clearRoom();

  private:
    friend struct Output;
    void configureRate(unsigned requested);
    unsigned hz;
    unsigned lengths[4]{};
    float roomMix = 0, bass1 = 0, bass2 = 0;
    bool multichannel = false;
    struct Path
    {
        std::array<float, 2017> data{};
        unsigned position = 0;
        float filtered = 0, feedback = 0;
    };
    std::array<Path, 4> paths{};
};
} // namespace overseer
