#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>
namespace score
{
using Byte = uint8_t;
// Overseer's fixed-rate HMI files store the playback clock at offset 0xd4.
constexpr unsigned ticksPerSecond = 120;
struct Reader
{
    const Byte *data;
    size_t pos, end;
    unsigned get()
    {
        if (pos >= end)
            throw "truncated";
        return data[pos++];
    }
    unsigned word()
    {
        unsigned x = get();
        return x + (get() << 8);
    }
    unsigned dword()
    {
        unsigned x = word();
        return x + (word() << 16);
    }
    unsigned delta()
    {
        unsigned v = 0;
        for (int i = 0; i < 4; i++)
        {
            unsigned b = get();
            v = v * 128 + (b & 127);
            if (b < 128)
                return v;
        }
        throw "bad delta";
    }
    void skip(unsigned n)
    {
        if (n > end - pos)
            throw "bad length";
        pos += n;
    }
};
struct Event
{
    unsigned tick, msg;
};
struct Song
{
    std::vector<Event> events;
    std::array<int, 128> markers;
    unsigned notes = 0, triggers = 0;
    void parse(const Byte *b, size_t len)
    {
        markers.fill(-1);
        events.clear();
        notes = triggers = 0;
        if (len < 370 || memcmp(b, "HMI-MIDISONG061595", 18))
            throw "signature";
        Reader header{b, 210, len};
        if (header.word() != 240 || header.word() != ticksPerSecond)
            throw "clock";
        header.pos = 228;
        auto tracks = header.word();
        header.pos = 232;
        auto table = header.dword();
        if (!tracks || tracks > 32 || table > len - tracks * 4)
            throw "tracks";
        for (unsigned i = 0; i < tracks; i++)
        {
            Reader offsets{b, table + i * 4, len};
            size_t start = offsets.dword(), end = i + 1 < tracks ? offsets.dword() : len;
            if (end > len || end < 100 || start > end - 100 || memcmp(b + start, "HMI-MIDITRACK", 13))
                throw "track";
            Reader r{b, start + 87, end};
            unsigned off = r.dword();
            if (off >= end - start)
                throw "track data";
            r.pos = start + off;
            unsigned tick = 0, status = 0;
            for (;;)
            {
                tick += r.delta();
                if (tick > 1000000)
                    throw "duration";
                unsigned x = r.get();
                if (x == 255)
                {
                    if (r.get() != 47 || r.get() != 0)
                        throw "meta";
                    break;
                }
                if (x == 254)
                {
                    if (r.get() != 16)
                        throw "marker";
                    unsigned id = r.word();
                    if (id < 128 || id > 255)
                        throw "id";
                    int &at = markers[id - 128];
                    if (at < 0)
                        at = tick;
                    else if (abs(at - int(tick)) > 1)
                        throw "marker timing";
                    r.skip(r.get() + 4);
                    continue;
                }
                if (x >= 128)
                {
                    status = x;
                    x = r.get();
                }
                if (status < 128 || status >= 240 || x > 127)
                    throw "status";
                unsigned kind = status >> 4, y = (kind == 12 || kind == 13) ? 0 : r.get();
                if (y > 127)
                    throw "value";
                if (kind == 11 && x == 105)
                    continue;
                if (kind == 11 && x == 119)
                {
                    triggers++;
                    events.push_back({tick, 0x1000000 | y});
                    continue;
                }
                events.push_back({tick, status | (x << 8) | (y << 16)});
                if (kind == 9)
                {
                    unsigned length = r.delta();
                    if (length > 100000)
                        throw "note";
                    events.push_back({tick + length, (status - 16) | (x << 8)});
                    notes++;
                }
            }
        }
        std::stable_sort(events.begin(), events.end(), [](Event a, Event b) { return a.tick < b.tick; });
        if (!notes || !triggers || markers[0] != 0)
            throw "incomplete";
    }
};
} // namespace score
