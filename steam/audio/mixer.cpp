#include "mixer.h"
#include <algorithm>
#include <cmath>
#if defined(__SSE2__) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2) || defined(_M_X64)
#include <emmintrin.h>
#define MIXER_SSE2 1
#endif

namespace overseer
{
namespace
{
float dot(Vec a, Vec b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
Vec cross(Vec a, Vec b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
Vec unit(Vec a, Vec fallback)
{
    float d = std::sqrt(dot(a, a));
    if (!std::isfinite(d) || d < 1e-6f)
        return fallback;
    return {a.x / d, a.y / d, a.z / d};
}
float safe(float v, float fallback)
{
    return std::isfinite(v) ? v : fallback;
}
float level(float x)
{
    return std::clamp(safe(x, 0), 0.f, 1.f);
}
// Assume the emitter sits at a focus of a rotational ellipsoid.
float radius(float back, float front, float cosine)
{
    if (back <= 0 || front <= 0)
        return std::max(0.f, std::max(back, front));
    return 2.f * back * front / (front * (1.f - cosine) + back * (1.f + cosine));
}
} // namespace
float distanceGain(const Model &m, float distance, float cosine)
{
    if (!std::isfinite(distance))
        return 0;
    cosine = std::clamp(safe(cosine, 0), -1.f, 1.f);
    float inner = radius(m.nearBack, m.nearFront, cosine);
    // Extend the audible range without moving the ambient boundary or
    // changing panning, rear filtering or the game's stored emitter model.
    constexpr float rangeScale = 1.30f;
    float outer = rangeScale * radius(m.farBack, m.farFront, cosine);
    // Continue past the expanded outer radius with a smooth envelope.
    auto tail = [distance](float start, float end) {
        if (distance <= end)
            return 1.f;
        float t = level(2.f * (distance - end) / (end - start));
        return (1.f - t) * (1.f - t) * (1.f + 2.f * t);
    };
    if (m.nearBack == 0 || m.farBack == 0)
    {
        float ref = inner > 0 ? inner : 1.f;
        float gain = ref / std::max(distance, ref);
        return outer > ref ? gain * tail(ref, outer) : gain;
    }
    if (distance <= inner)
        return 1;
    if (outer <= inner)
        return 0;
    return tail(inner, outer) * std::pow(10.f, -(distance - inner) / (outer - inner));
}
namespace
{
struct Gains
{
    float left, right, delay, damping;
    std::array<float, 5> speakers{};
    float bass = 0;
};
Gains gains(const Source &s, const Listener &listener, bool surround)
{
    const auto &m = s.model;
    float gain = level(m.gain);
    float pan = 0, shade = 0;
    Gains result{};
    if (s.spatial)
    {
        auto a = s.position, b = listener.position;
        Vec delta{a.x - b.x, a.y - b.y, a.z - b.z};
        float distance = std::sqrt(dot(delta, delta));
        Vec axis = unit(delta, {});
        Vec forward = unit(listener.forward, {0, 0, 1});
        Vec right = unit(cross(listener.up, forward), {1, 0, 0});
        float cosine = s.directional ? -dot(axis, unit(s.direction, {})) : 0;
        float inner = radius(m.nearBack, m.nearFront, cosine);
        float outer = radius(m.farBack, m.farFront, cosine);
        gain *= distanceGain(m, distance, cosine);
        float spread = level((distance - inner) / std::max(.01f, (outer - inner) * .12f));
        pan = std::clamp(dot(axis, right) * spread, -1.f, 1.f);
        if (surround)
        {
            // Equal-power panning between adjacent speakers at 0, +/-30 and +/-110 degrees.
            // Collapse to the front center inside the emitter's inner radius.
            float x = dot(axis, right), z = dot(axis, forward);
            float degrees = std::atan2(std::abs(x), z) * 57.2957795f;
            float focus = spread * std::min(1.f, std::sqrt(x*x + z*z));
            unsigned front = x < 0 ? 0 : 1, rear = x < 0 ? 3 : 4;
            auto pair = [&](unsigned a, unsigned b, float u) {
                float angle = u * 1.570796327f;
                result.speakers[a] = std::cos(angle);
                result.speakers[b] = std::sin(angle);
            };
            if (degrees <= 30) pair(2, front, degrees / 30);
            else if (degrees <= 110) pair(front, rear, (degrees - 30) / 80);
            else pair(rear, x < 0 ? 4 : 3, (degrees - 110) / 140);
            result.bass = .82f * gain;
            float power = 0;
            for (float &g : result.speakers) g *= focus;
            result.speakers[2] += 1 - focus;
            for (float g : result.speakers) power += g*g;
            float scale = result.bass / std::sqrt(power);
            for (float &g : result.speakers) g *= scale;
            return result;
        }
        float elevation = dot(axis, unit(cross(forward, right), {0, 1, 0}));
        shade = level(-dot(forward, axis) + 0.35f * std::max(0.f, -elevation)) * spread;
    }
    if (surround)
    {
        result.speakers[2] = .82f * gain;
        return result;
    }
    // Equal-power stereo, a short far-ear delay, and a darker rear hemisphere.
    float amplitude = 0.82f * gain;
    return {amplitude * std::sqrt(0.5f - 0.44f * pan), amplitude * std::sqrt(0.5f + 0.44f * pan), 26 * pan,
            1 - 0.7f * shade};
}
float limit(float x)
{
    float a = std::abs(x);
    if (a > 0.82f)
        a = 0.82f + 0.18f * std::tanh((a - 0.82f) / 0.18f);
    return std::copysign(a, x);
}
} // namespace
namespace
{
constexpr unsigned phases = 320, taps = 32; // 48000 / 22050 = 320 / 147
struct Kernel
{
    float weights[phases][taps]{};
    Kernel()
    {
        constexpr double pi = 3.141592653589793;
        for (unsigned p = 0; p < phases; ++p)
        {
            double sum = 0;
            for (unsigned k = 0; k < taps; ++k)
            {
                double x = double(k) - 15. - double(p) / phases;
                double w = .42 + .5 * std::cos(pi * x / 16) + .08 * std::cos(pi * x / 8);
                double f = x == 0 ? 1 : std::sin(pi * x) / (pi * x);
                weights[p][k] = float(w * f);
                sum += w * f;
            }
            for (auto &a : weights[p])
                a /= float(sum);
        }
    }
};
const Kernel &kernel()
{
    static const Kernel bank;
    return bank;
}
constexpr unsigned baseLengths[] = {1151, 1429, 1747, 2017};
} // namespace
Mixer::Mixer(unsigned requested)
{
    configureRate(requested);
}
// Set the output rate before the audio worker starts.
void Mixer::configureRate(unsigned requested)
{
    hz = requested == 44100 ? 44100 : outputRate;
    for (unsigned i = 0; i < 4; i++)
        lengths[i] = (baseLengths[i] * hz + outputRate / 2) / outputRate;
    (void)kernel();
}
float Voice::sample() const
{
    int index = int(cursor / phases);
    const auto &b = queue[0];
    const unsigned phase = cursor % phases;
    if (!phase)
        return float(b.samples[index]) / 32768.f;
    const auto &row = kernel().weights[phase];
    // Only a window crossing a block edge needs history or lookahead.
    int16_t edge[taps];
    const int16_t *src;
    if (index >= 15 && unsigned(index) + 16 < b.frames)
        src = b.samples + index - 15;
    else
    {
        for (int k = 0; k < int(taps); ++k)
        {
            int j = index + k - 15;
            if (j < 0)
                edge[k] = int16_t(previous[16 + j]);
            else if (size_t(j) < b.frames)
                edge[k] = b.samples[j];
            else if (count > 1 && size_t(j) - b.frames < queue[1].frames)
                edge[k] = queue[1].samples[j - b.frames];
            else
                edge[k] = 0;
        }
        src = edge;
    }
#ifdef MIXER_SSE2
    __m128 lo = _mm_setzero_ps(), hi = lo;
    for (unsigned k = 0; k < taps; k += 8)
    {
        auto words = _mm_loadu_si128(reinterpret_cast<const __m128i *>(src + k));
        auto sign = _mm_srai_epi16(words, 15);
        lo = _mm_add_ps(lo, _mm_mul_ps(_mm_cvtepi32_ps(_mm_unpacklo_epi16(words, sign)), _mm_loadu_ps(row + k)));
        hi = _mm_add_ps(hi, _mm_mul_ps(_mm_cvtepi32_ps(_mm_unpackhi_epi16(words, sign)), _mm_loadu_ps(row + k + 4)));
    }
    float lane[4];
    _mm_storeu_ps(lane, _mm_add_ps(lo, hi));
    float sum = lane[0] + lane[1] + lane[2] + lane[3];
#else
    float sum = 0;
    for (unsigned k = 0; k < taps; ++k)
        sum += src[k] * row[k];
#endif
    return sum / 32768.f;
}
bool Voice::submit(Block b)
{
    if (!b.samples || !b.frames || b.frames > 4096 || count == queue.size())
        return false;
    queue[count++] = b;
    return true;
}
void Voice::pop(Complete done)
{
    void *token = queue[0].token;
    // Keep enough history before releasing the caller's memory.
    auto &b = queue[0];
    for (size_t i = 0; i < 16; ++i)
    {
        size_t j = i + b.frames;
        previous[i] = j < 16 ? previous[j] : float(b.samples[j - 16]);
    }
    queue[0] = queue[1];
    queue[1] = {};
    --count;
    if (!count)
    {
        cursor = 0;
        previous.fill(0);
    }
    if (done && token)
        done(token);
}
void Voice::flush(Complete done)
{
    while (count)
    {
        queue[0].frames = 0;
        pop(done);
    }
    history.fill(0);
    filtered = 0;
    cold = true;
}
void Mixer::setRoom(float seconds, float intensity)
{
    clearRoom();
    seconds = std::clamp(safe(seconds, 0), 0.f, 3.f);
    roomMix = seconds > 0 ? level(intensity) : 0;
    for (unsigned i = 0; i < 4; ++i)
        paths[i].feedback = roomMix ? std::pow(.001f, lengths[i] / (seconds * hz)) : 0;
}
void Mixer::clearRoom()
{
    bass1 = bass2 = 0;
    for (auto &p : paths)
    {
        p.data.fill(0);
        p.filtered = 0;
        p.position = 0;
    }
}
void Mixer::render(float *output, size_t frames, Complete done, bool surround)
{
    if (surround != multichannel)
    {
        multichannel = surround;
        bass1 = bass2 = 0;
        for (auto &v : voices)
        {
            v.cold = true;
            v.history.fill(0);
            v.filtered = 0;
        }
    }
    const float bassPole = surround ? 1 - std::exp(-628.31853f / hz) : 0;
    constexpr size_t chunk = 256;
    while (frames)
    {
        const size_t n = std::min(chunk, frames);
        float left[chunk] = {}, right[chunk] = {}, send[chunk] = {};
        float center[chunk], sl[chunk], sr[chunk], bass[chunk];
        if (surround)
            for (auto buf : {center, sl, sr, bass}) std::fill_n(buf, n, 0.f);
        if (!connected)
        {
            std::fill_n(output, (surround ? 6 : 2) * frames, 0.f);
            return;
        }
        for (auto &v : voices)
        {
            if (!v.count)
                continue;
            v.clockRate = hz;
            auto target = gains(v.source, listener, surround);
            target.delay *= float(hz) / outputRate;
            if (v.cold)
            {
                v.speakers = target.speakers;
                v.left = target.left;
                v.right = target.right;
                v.lag = target.delay;
                v.cold = false;
            }
            for (size_t i = 0; i < n && v.count; ++i)
            {
                const Block &b = v.queue[0];
                float x = v.muted ? 0 : v.sample();
                if (surround)
                {
                    auto &g = v.speakers;
                    for (unsigned j = 0; j < g.size(); ++j)
                        g[j] += .012f * (target.speakers[j] - g[j]);
                    left[i] += x*g[0];
                    right[i] += x*g[1];
                    center[i] += x*g[2];
                    sl[i] += x*g[3];
                    sr[i] += x*g[4];
                    bass[i] += x * target.bass;
                    send[i] += .65f * x * target.bass;
                }
                else
                {
                    v.filtered += target.damping * (x - v.filtered);
                    v.left += 0.012f * (target.left - v.left);
                    v.right += 0.012f * (target.right - v.right);
                    v.lag += 0.01f * (target.delay - v.lag);
                    v.history[v.head++ % 32] = v.filtered;
                    unsigned delay = static_cast<unsigned>(std::abs(v.lag) + 0.5f);
                    float distant = v.history[(v.head - 1 - delay) % 32];
                    if (!v.muted)
                    {
                        float a = v.left * (v.lag > 0 ? distant : v.filtered);
                        float c = v.right * (v.lag < 0 ? distant : v.filtered);
                        left[i] += a;
                        right[i] += c;
                        if (v.source.spatial)
                            send[i] += 0.5f * (a + c);
                    }
                }
                ++v.played;
                v.cursor += hz == 44100 ? 160 : 147;
                if (v.cursor >= phases * b.frames)
                {
                    v.cursor -= phases * b.frames;
                    v.pop(done);
                }
            }
        }
        for (size_t i = 0; i < n; i++)
        {
            if (roomMix > 0)
            {
                // Orthogonal feedback mixer with damped, unequal delay paths.
                float y[4], halfSum = 0;
                for (unsigned k = 0; k < 4; ++k)
                {
                    auto &p = paths[k];
                    p.filtered += .65f * (p.data[p.position] - p.filtered);
                    if (std::abs(p.filtered) < 1e-15f)
                        p.filtered = 0;
                    y[k] = p.filtered;
                    halfSum += .5f * y[k];
                }
                for (unsigned k = 0; k < 4; ++k)
                {
                    auto &p = paths[k];
                    p.data[p.position] = send[i] + p.feedback * (halfSum - y[k]);
                    p.position = (p.position + 1) % lengths[k];
                }
                left[i] += roomMix * .5f * (y[0] + y[1] - y[2] - y[3]);
                right[i] += roomMix * .5f * (y[0] - y[1] + y[2] - y[3]);
                if (surround)
                {
                    sl[i] += roomMix * .5f * (y[0] - y[1] - y[2] + y[3]);
                    sr[i] += roomMix * halfSum;
                }
            }
            *output++ = limit(left[i]);
            *output++ = limit(right[i]);
            if (surround)
            {
                // Restrained two-pole 100 Hz effects send. Keep full-range mains.
                bass1 += bassPole * (bass[i] - bass1);
                bass2 += bassPole * (bass1 - bass2);
                if (std::abs(bass2) < 1.e-16f && std::abs(bass1) < 1.e-16f) bass1 = bass2 = 0;
                *output++ = limit(center[i]);
                *output++ = limit(.25f * bass2);
                *output++ = limit(sl[i]);
                *output++ = limit(sr[i]);
            }
        }
        frames -= n;
    }
}
} // namespace overseer
