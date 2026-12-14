#pragma once
#include <vector>
#include <memory>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <stdexcept>
#include <array>

namespace native
{
using Pixel = uint32_t;
using Bytes = std::vector<uint8_t>;
inline void require(bool ok, const char *message)
{
    if (!ok)
        throw std::runtime_error(message);
}
// MAP and sprite palettes can expand the same six-bit key to either
// FC00FC or FF00FF. Compare at source precision, ignoring XRGB padding.
inline bool matchesPaletteKey(Pixel pixel, Pixel key)
{
    return ((pixel ^ key) & 0xfcfcfcu) == 0;
}
struct Image
{
    unsigned w = 0, h = 0;
    bool keyed = false;
    Bytes indices;
    std::array<Pixel, 256> palette{};
    std::vector<Pixel> rgba() const
    {
        std::vector<Pixel> result;
        result.reserve(indices.size());
        for (auto index : indices)
            result.push_back(keyed && matchesPaletteKey(palette[index], 0xff00ffu) ? 0 : palette[index] | 0xff000000u);
        return result;
    }
};
// MAP packets use little-endian LZW codes from 9 through 13 bits.
inline Bytes expand(const uint8_t *src, size_t size, size_t expected)
{
    struct Dictionary
    {
        uint16_t prefix[8192];
        uint8_t suffix[8192], stack[8192];
    };
    auto dictionary = std::make_unique<Dictionary>();
    auto &[prefix, suffix, stack] = *dictionary;
    unsigned width = 9, next = 258, first = 0, old = 0;
    bool have = false;
    Bytes out;
    out.reserve(expected);
    uint64_t bit = 0;
    while (bit + width <= uint64_t(size) * 8)
    {
        size_t j = size_t(bit / 8);
        unsigned bits = src[j];
        if (j + 1 < size)
            bits |= unsigned(src[j + 1]) << 8;
        if (j + 2 < size)
            bits |= unsigned(src[j + 2]) << 16;
        unsigned code = (bits >> (bit % 8)) & ((1u << width) - 1);
        bit += width;
        if (code == 256)
        {
            width = 9;
            next = 258;
            have = false;
            continue;
        }
        if (code == 257)
        {
            require(out.size() == expected, "short texture");
            return out;
        }
        require(code < next || (code == next && have), "invalid dictionary code");
        unsigned k = code, n = 0;
        if (k == next)
        {
            stack[n++] = uint8_t(first);
            k = old;
        }
        while (k >= 258)
        {
            if (k >= next || k >= 8192 || n >= 8191)
                throw std::runtime_error("broken LZW chain");
            stack[n++] = suffix[k];
            k = prefix[k];
        }
        first = k;
        require(out.size() + n + 1 <= expected, "long texture");
        out.push_back(uint8_t(k));
        for (unsigned i = 0; i < n; ++i)
            out.push_back(stack[n - i - 1]);
        if (have && next < 8192)
        {
            prefix[next] = uint16_t(old);
            suffix[next++] = uint8_t(first);
            if (next == (1u << width) && width < 13)
                width++;
        }
        old = code;
        have = true;
    }
    throw std::runtime_error("missing end code");
}
struct Map
{
    Bytes data;
    unsigned slots = 0, records = 0, images = 0, groups = 0, lengths = 0;
    unsigned read(size_t pos) const
    {
        require(pos <= data.size() && data.size() - pos >= 4, "MAP offset");
        unsigned v;
        memcpy(&v, data.data() + pos, 4);
        return v;
    }
    void load(Bytes bytes)
    {
        data = std::move(bytes);
        require(data.size() >= 32 && read(0) == data.size(), "MAP size");
        slots = read(4);
        records = read(8);
        images = read(12);
        groups = read(16);
        lengths = read(24);
        require(slots <= 256 && records <= slots * 3 && images + 36ull * records == groups &&
                    groups + 20ull * slots == read(20) && read(20) + 8ull * slots == lengths &&
                    lengths + 4ull * records == data.size(),
                "MAP tables");
    }
    Image decode(unsigned i) const
    {
        require(i < records, "image index");
        auto p = images + 36 * i;
        Image im;
        im.w = read(p);
        im.h = read(p + 4);
        im.keyed = (read(p + 20) & 1) != 0;
        unsigned pal = read(p + 28), src = read(p + 32), size = read(lengths + i * 4);
        require(im.w && im.h && im.w <= 512 && im.h <= 512 && read(p + 8) == 8 && pal + 1024ull == src &&
                    uint64_t(src) + size <= images,
                "image bounds");
        for (unsigned j = 0; j < 256; j++)
            im.palette[j] = read(pal + j * 4) & 0xffffff;
        im.indices = expand(data.data() + src, size, im.w * im.h);
        return im;
    }
    Image texture(unsigned slot) const
    {
        require(slot < slots, "material index");
        return decode(read(groups + slot * 20 + 8));
    }
};
} // namespace native
