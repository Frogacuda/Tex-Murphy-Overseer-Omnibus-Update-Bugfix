#pragma once
#include <cstdint>
#include <stdexcept>
#include <vector>
namespace disc {
using Byte = uint8_t;
inline void require(bool ok, const char *msg) {
  if (!ok)
    throw std::runtime_error(msg);
}
struct Track {
  std::vector<Byte> data;
  void add(const Byte *p, size_t n) { data.insert(data.end(), p, p + n); }
};
// The supplied DVD tracks have a common zero origin and continuous cadence.
// Count source fields and AC-3 samples rather than rounding individual PES
// stamps.
struct Reader {
  Track video, audio;
  void pack(const Byte *b) {
    size_t at = 14 + (b[13] & 7);
    while (at + 6 <= 2048 && b[at] == 0 && b[at + 1] == 0 && b[at + 2] == 1) {
      const Byte *p = b + at;
      size_t len = 6 + 256 * p[4] + p[5];
      at += len;
      require(at <= 2048, "PES length");
      if (p[3] != 0xe0 && p[3] != 0xbd)
        continue;
      require(len >= 9, "PES size");
      size_t skip = 9 + p[8];
      require(skip <= len, "PES header");
      if (p[3] == 0xe0)
        video.add(p + skip, len - skip);
      else if (skip + 4 <= len && p[skip] == 0x80)
        audio.add(p + skip + 4, len - skip - 4);
    }
  }
};
} // namespace disc
