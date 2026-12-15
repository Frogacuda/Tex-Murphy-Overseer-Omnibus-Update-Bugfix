#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include "../audio/wave_layout.h"
#include "audio-v2/decoder/AC3Decoder.h"
#include "disc.h"
#include "movie.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <condition_variable>
#include <thread>
#include <mutex>
#include <atomic>
#include <mmsystem.h>
#include <stdexcept>
#include <vector>
#include <windows.h>

#include "api.inc"
#include <array>
#include <chrono>
#include <emmintrin.h>
#include <fstream>
#include <sstream>
using disc::require;
using namespace std;
using Timer = std::chrono::steady_clock;
double us(Timer::time_point start) {
  return std::chrono::duration<double, std::micro>(Timer::now() - start)
      .count();
}
struct Decoder : Codec {
  Decoder(unsigned cores) : Codec(IV_YUV_420P, cores) {
    createCodec();
    require(mCodec, "MPEG-2 initialization failed");
    setArchitecture(ARCH_X86_GENERIC);
    setCores();
    mWidth = 720;
    mHeight = 480;
    allocFrame();
    if (mOutBufHandle.u4_num_bufs != 3 || !mOutBufHandle.pu1_bufs[0] ||
        !mOutBufHandle.pu1_bufs[1] || !mOutBufHandle.pu1_bufs[2]) {
      freeFrame();
      deleteCodec();
      throw bad_alloc();
    }
    setParams(IVD_DECODE_FRAME);
  }
  ~Decoder() {
    freeFrame();
    deleteCodec();
  }
  void flush() {
    ivd_ctl_flush_ip_t a{};
    ivd_ctl_flush_op_t b{};
    a.u4_size = sizeof(a);
    b.u4_size = sizeof(b);
    a.e_cmd = IVD_CMD_VIDEO_CTL;
    a.e_sub_cmd = IVD_CMD_CTL_FLUSH;
    ivd_api_function(mCodec, &a, &b);
  }
  ivd_video_decode_op_t output{};
  int feed(void *data, unsigned bytes, unsigned id) {
    ivd_video_decode_ip_t in{};
    in.u4_size = sizeof(in);
    in.e_cmd = IVD_CMD_VIDEO_DECODE;
    in.u4_ts = id;
    in.pv_stream_buffer = data;
    in.u4_num_Bytes = bytes;
    in.s_out_buffer = mOutBufHandle;
    output = {};
    output.u4_size = sizeof(output);
    return ivd_api_function(mCodec, &in, &output);
  }
};

unsigned crc(const unsigned char *p, int n) {
  static const auto table = []() {
    array<unsigned, 256> t{};
    for (unsigned i = 0; i < 256; i++) {
      unsigned r = i << 8;
      for (int j = 0; j < 8; j++)
        r = ((r << 1) ^ ((r & 32768) ? 0x8005 : 0)) & 65535;
      t[i] = r;
    }
    return t;
  }();
  unsigned r = 0;
  while (n--)
    r = ((r << 8) & 65535) ^ table[(r >> 8) ^ *p++];
  return r;
}

namespace dvd {
using Tick = int64_t;
static Tick rescale(Tick x, Tick n, Tick d) {
  return x / d * n + (x % d * n + (x < 0 ? -d / 2 : d / 2)) / d;
}
static void ensure(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}
static Tick clockTime() {
  LARGE_INTEGER counter, hz;
  QueryPerformanceCounter(&counter);
  QueryPerformanceFrequency(&hz);
  return rescale(counter.QuadPart, wallRate, hz.QuadPart);
}

struct Planes {
  int grade = 0;
  uint8_t pixels[518400];
  uint8_t *data[3] = {pixels, pixels + 345600, pixels + 432000};
  int linesize[3] = {720, 360, 360};
};
using Frame = unique_ptr<Planes>;
constexpr int movieGrade = 2;
static double shadowReduction(double x, int grade) {
  return grade == 1   ? .168 * x * (1 - x) * (1 - x)
         : grade == 2 ? .34 * x * (1 - x) * (1 - x) * (1 - x)
                      : 0;
}

struct Filter {
  // Correct SD luma before field reconstruction. Keep nominal black and white
  // fixed.
  bool deblock = false;
  int shadows = 0;
  // Adjust luma at conversion precision. Both curves are monotone with
  // fixed endpoints. Preserve sub-black, super-white and the DVD matrix.
  static int light(int y, int grade) {
    static const auto lut = []() {
      array<array<int, 256>, 3> values{};
      for (int i = 0; i < 3; i++)
        for (int j = 0; j < 256; j++) {
          double x = clamp((j - 16) / 219., 0., 1.);
          double lift = shadowReduction(x, i);
          values[i][j] = 128 + int(round(298 * ((j - 16) - 219 * lift)));
        }
      return values;
    }();
    return lut[grade][y];
  }
  static void seam(uint8_t *p, int stride) {
    int a = p[-2 * stride], b = p[-stride], c = p[0], d = p[stride];
    int jump = c - b, mag = abs(jump);
    if (mag < 2 || mag > 15 || abs(a - b) + abs(c - d) > min(6, mag))
      return;
    int residual = 2 * jump - (b - a) - (d - c);
    int shift = clamp((abs(residual) + 3) / 6, 0, 4) * (jump < 0 ? -1 : 1);
    if (shift * jump <= 0 || 2 * abs(shift) > mag)
      return;
    p[-stride] = uint8_t(b + shift);
    p[0] = uint8_t(c - shift);
    p[-2 * stride] = uint8_t(clamp(a + shift / 2, 0, 255));
    p[stride] = uint8_t(clamp(d - shift / 2, 0, 255));
  }
  void apply(Planes &f, bool progressive) {
    auto y = f.pixels;
    if (deblock) {
      for (int j = 0; j < 480; j++)
        for (int i = 8; i < 720; i += 8)
          seam(y + j * 720 + i, 1);
      int step = progressive ? 1 : 2;
      for (int j = 8; j < 480; j += 8)
        for (int i = 0; i < 720 * step; i++)
          seam(y + j * 720 + i, 720 * step);
    }
    f.grade = clamp(shadows, 0, 2);
  }
};
uint32_t gradeStill(uint32_t rgba) {
  // STILLS.LS contains JPEGs made from studio-range video. The JPEG
  // loader converts the matrix to RGB but leaves the levels compressed.
  // Across the eight notebook shots, matching DVD backgrounds also
  // measure about three luma codes darker than their JPEG counterparts.
  constexpr int stillLift = 3;
  int r = rgba & 255, g = (rgba >> 8) & 255, b = (rgba >> 16) & 255;
  int y = (299 * r + 587 * g + 114 * b + 500) / 1000;
  int light = Filter::light(max(0, y - stillLift), movieGrade);
  // Expand the chroma residual separately (255/224 in 8.8 fixed point).
  auto channel = [=](int c) {
    return uint32_t(clamp((light + (c - y) * 291) >> 8, 0, 255));
  };
  return (rgba & 0xff000000u) | channel(r) | (channel(g) << 8) |
         (channel(b) << 16);
}

struct RateConverter {
  // One output every 1001/1000 source samples, 24-tap windowed sinc.
  float history[6][24]{};
  Tick in = 0, out = 0;
  static const auto &weights() {
    static const auto w = []() {
      array<array<float, 24>, 1000> table{};
      for (int i = 0; i < 1000; i++) {
        double sum = 0;
        for (int j = 0; j < 24; j++) {
          double x = (j - 11 - i * .001) * 3.141592653589793;
          sum += table[i][j] =
              float((x ? sin(x) / x : 1) * (.5 + .5 * cos(x / 12)));
        }
        for (auto &v : table[i])
          v /= float(sum);
      }
      return table;
    }();
    return w;
  }
  void add(const float *v, int ch, vector<int16_t> &pcm, Tick trim,
           Tick limit = INT64_MAX) {
    for (int c = 0; c < ch; c++)
      history[c][in % 24] = v[c];
    ++in;
    if (out >= limit || out * 1001 / 1000 + 12 >= in)
      return;
    Tick k = out++;
    if (k < trim)
      return;
    auto &w = weights()[k % 1000];
    int start = int(in % 24);
    for (int c = 0; c < ch; c++) {
      float s = 0;
      for (int j = 0; j < 24; j++)
        s += w[j] * history[c][(start + j) % 24];
      pcm.push_back(int16_t(clamp(lroundf(s * 32768), -32768L, 32767L)));
    }
  }
};
struct Shot {
  Picture meta;
  Frame frame;
};
struct AudioBlock {
  WAVEHDR hdr{};
  std::vector<int16_t> pcm;
};

// The standard DVD clock has 90000 ticks per second. Use double that
// resolution so a 60000/1001 Hz field always occupies exactly 3003 ticks.
struct Stream::Impl {

  string path;
  unique_ptr<FILE, decltype(&fclose)> file{nullptr, fclose};
  disc::Reader reader;
  unsigned sector = 0, serial = 0, repairs = 0;
  size_t scan = 0, marker = SIZE_MAX;
  Decoder decoder{1};
  unique_ptr<ac3::AC3Decoder> ac = make_unique<ac3::AC3Decoder>();
  Picture meta[32]{};
  Filter filter{true, movieGrade}; // DVD playback: deblocking and deeper shadows.
  RateConverter rateConv;
  Tick sourceSamples = 0;
  float last[6]{};
  bool gap = false, started = false;
  int damaged = 0, sourceChannels = 0;
  Tick skipped = 0, trim = 0;
  int channels =
      2; // PCM samples per frame. All timeline arithmetic counts frames.
  static bool openSurround(HWAVEOUT &handle) {
    unsigned mask = 0;
    overseer::endpointRate(mask);
    if (!mask)
      return false;
    auto fmt = overseer::waveFormat(48000, mask);
    HWAVEOUT device = nullptr;
    if (waveOutOpen(&device, WAVE_MAPPER, &fmt.Format, 0, 0, CALLBACK_NULL))
      return false;
    handle = device;
    return true;
  }
  bool (*openSix)(HWAVEOUT &) = openSurround;

  std::deque<Shot> pictures;
  std::deque<AudioBlock> buffers;
  HWAVEOUT wave = nullptr;
  bool eof = false;
  int state = 0x20d, gain = 1000;
  Tick origin = 0, videoEnd = 0, audioStart = 0, base = 0, position = 0,
       offset = 0;
  int64_t samples = 0;
  Tick shown = -1;
  int parity = -2;
  Tick lastField = -1, lastSync = 0;
  std::vector<uint32_t> previous;
  std::vector<uint32_t> rgb;
  // After priming, only the decoder touches the file, codecs and staging
  // queues. Submitted wave headers never leave the presentation thread.
  deque<Shot> display;
  deque<AudioBlock> sound;
  mutex gate;
  condition_variable wake;
  thread worker;
  atomic<bool> stopping{false};
  enum class Phase { idle, requested, decoding, ready };
  Phase phase = Phase::idle;
  exception_ptr failure;
  Tick target = 0;
  size_t queuedVideo = 0, queuedAudio = 0;
  bool drained = false;
  Tick lastPictureEnd = 0;

  ~Impl() {
    if (worker.joinable()) {
      {
        lock_guard<mutex> lock(gate);
        stopping = true;
      }
      wake.notify_one();
      worker.join();
    }
    clearSound();
    if (wave)
      waveOutClose(wave);
  }
  void clearSound() {
    if (wave)
      waveOutReset(wave);
    for (auto &block : sound)
      if (wave && (block.hdr.dwFlags & WHDR_PREPARED))
        waveOutUnprepareHeader(wave, &block.hdr, sizeof(WAVEHDR));
    sound.clear();
  }

  void init(const string &name) {
    path = name;
    FILE *f = nullptr;
    fopen_s(&f, path.c_str(), "rb");
    file.reset(f);
    ensure(f, "open movie");
    rgb.resize(345600);
    previous.resize(345600);
    ac->reset();
    trim = rescale(offset, 48000, wallRate);
    audioStart = offset;
    channels = overseer::requestSurround.load() && openSix(wave) ? 6 : 2;
  }
  Tick soundEnd() const {
    return audioStart + rescale(samples, wallRate, 48000);
  }
  void collect() {
    if (!decoder.output.u4_output_present)
      return;
    ensure(decoder.output.u4_pic_wd == 720 && decoder.output.u4_pic_ht == 480,
           "unexpected DVD dimensions");
    auto m = meta[decoder.output.u4_ts % 32];
    m.pts = videoEnd;
    videoEnd += field * m.fields();
    if (videoEnd <= offset)
      return;
    auto f = make_unique<Planes>();
    for (int i = 0; i < 3; i++)
      memcpy(f->data[i], decoder.mOutBufHandle.pu1_bufs[i], i ? 86400 : 345600);
    filter.apply(*f, m.progressive);
    pictures.push_back({m, move(f)});
  }
  void packet(size_t size) {
    auto &v = reader.video.data;
    ensure(marker + 6 <= size, "picture header");
    bool intra = ((v[marker + 5] >> 3) & 7) == 1;
    size_t ext = marker + 4;
    for (; ext + 9 <= size; ++ext) {
      auto p = v.data() + ext;
      if (!p[0] && !p[1] && p[2] == 1 && p[3] == 181 && (p[4] >> 4) == 8)
        break;
    }
    ensure(ext + 9 <= size, "field flags");
    auto q = v.data() + ext;
    Picture m{0, bool(q[8] >> 7), bool(q[7] >> 7), (q[7] >> 1) & 1};
    // Seek by counting coded fields up to an earlier I picture, then decode
    // through the open GOP so both reference pictures are available.
    if (!started && intra && skipped + 2 * rate >= offset) {
      started = true;
      videoEnd = skipped;
    }
    if (!started)
      skipped += field * m.fields();
    else {
      meta[serial % 32] = m;
      size_t old = v.size();
      v.resize(old + 64);
      ensure(!decoder.feed(v.data(), unsigned(size), serial++),
             "decode picture");
      collect();
      v.resize(old);
    }
    v.erase(v.begin(), v.begin() + size);
    marker = SIZE_MAX;
    scan = 0;
  }
  void videoPackets() {
    auto &v = reader.video.data;
    while (scan + 4 <= v.size()) {
      if (!v[scan] && !v[scan + 1] && v[scan + 2] == 1) {
        int code = v[scan + 3];
        if (marker != SIZE_MAX && (!code || code == 179 || code == 184)) {
          packet(scan);
          continue;
        }
        if (!code)
          marker = scan;
      }
      ++scan;
    }
    ensure(v.size() < 1024 * 1024, "oversize picture");
  }
  static void route(float *dst, const float *src, int inputs, int outputs) {
    // AC-3 L,C,R,SL,SR,LFE to Windows L,R,C,LFE,SL,SR.
    if (inputs == 2) {
      dst[0] = src[0];
      dst[1] = src[1];
      return;
    }
    if (outputs == 6) {
      const int map[] = {0, 2, 1, 5, 3, 4};
      for (int c = 0; c < 6; c++)
        dst[c] = src[map[c]];
    } else {
      constexpr float k = .70710678f;
      dst[0] = (src[0] + k * (src[1] + src[3])) / (1 + 2 * k);
      dst[1] = (src[2] + k * (src[1] + src[4])) / (1 + 2 * k);
    }
  }
  void enqueue(vector<int16_t> &pcm) {
    if (pcm.empty())
      return;
    samples += pcm.size() / channels;
    buffers.emplace_back();
    buffers.back().pcm = move(pcm);
  }
  void audioPackets() {
    auto &v = reader.audio.data;
    while (v.size() >= 7) {
      ac3::AC3FrameHeader h{};
      ensure(ac3::ac3ParseSyncInfo(v.data(), int(v.size()), h) &&
                 h.sampleRate == 48000,
             "audio sync");
      int n = h.frameSizeBytes;
      ensure(n >= 8, "audio length");
      if (v.size() < n)
        return;
      // Preserve AC-3 overlap and dither state during seeks. The resampler
      // discards output before trim.
      float pcm[6][1536], *planes[6];
      bool ok = !crc(v.data() + 2, n - 2) && ac->parseHeader(v.data(), n) == n;
      for (int k = 0; ok && k < 6; k++) {
        for (int c = 0; c < 6; c++)
          planes[c] = pcm[c] + k * 256;
        ok = ac->decodeBlock(planes);
      }
      if (ok) {
        sourceChannels = ac->channelCount();
        ensure(sourceChannels == 2 || sourceChannels == 6, "audio channels");
      } else {
        ac->reset();
        damaged++;
      }
      vector<int16_t> block;
      block.reserve(channels * 1536);
      for (int j = 0; j < 1536; j++) {
        float x[6]{}, y[6]{};
        if (ok) {
          for (int c = 0; c < sourceChannels; c++)
            x[c] = pcm[c][j];
          route(y, x, sourceChannels, channels);
        }
        for (int c = 0; c < channels; c++) {
          if (j < 240 && gap)
            y[c] *= float(j) / 240;
          if (j < 240 && !ok)
            y[c] = last[c] * (1.f - float(j) / 240);
          if (j == 1535)
            last[c] = y[c];
        }
        rateConv.add(y, channels, block, trim);
      }
      enqueue(block);
      gap = !ok;
      v.erase(v.begin(), v.begin() + n);
    }
  }
  void read() {
    uint8_t b[2048];
    auto got = fread(b, 1, 2048, file.get());
    if (!got || (got >= 4 && !memcmp(b, "Scpt", 4))) {
      ensure(!ferror(file.get()) && reader.audio.data.empty(),
             "truncated movie");
      if (marker != SIZE_MAX)
        packet(reader.video.data.size());
      if (started) {
        decoder.flush();
        for (int j = 0; j < 4; j++) {
          decoder.feed(nullptr, 0, 0);
          if (!decoder.output.u4_output_present)
            break;
          collect();
        }
      }
      vector<int16_t> tail;
      float zero[6]{};
      sourceSamples =
          rateConv.in; // Exclude the zero padding used to drain the filter.
      auto limit = rescale(sourceSamples, 1000, 1001);
      while (rateConv.out < limit)
        rateConv.add(zero, channels, tail, trim, limit);
      enqueue(tail);
      eof = true;
      return;
    }
    ensure(got == 2048, "short pack");

    if (!memcmp(b, "\1\xba", 2)) {
      // Two displaced DVD packs are identifiable by name, sector and bytes.
      auto name = path.c_str() + (path.find_last_of("/\\") + 1);
      int n = 0;
      if (sector == 377 && !_stricmp(name, "C08.037") && b[110] == 139 &&
          b[111] == 81)
        n = 110;
      if (sector == 11728 && !_stricmp(name, "C22.000") && b[2] == 241 &&
          b[3] == 87)
        n = 2;
      if (n) {
        memmove(b + 2, b, n);
        b[0] = b[1] = 0;
        ++repairs;
      }
    }
    require(!memcmp(b, "\0\0\1\xba", 4), "pack code");
    reader.pack(b);
    sector++;

    videoPackets();
    audioPackets();
  }
  bool needsData(Tick at, size_t videoCount, size_t audioCount) const {
    return !eof && videoCount < 40 && audioCount < 80 &&
           (videoEnd < at + rate / 5 || soundEnd() < at + rate / 4);
  }
  void fill() {
    while (!stopping && needsData(target, queuedVideo + pictures.size(),
                                  queuedAudio + buffers.size()))
      read();
  }
  void prime() {
    target = position;
    fill();
    display.swap(pictures);
    sound.swap(buffers);
    drained = eof;
    lastPictureEnd = videoEnd;
  }
  void decodeAhead() {
    unique_lock<mutex> lock(gate);
    for (;;) {
      wake.wait(lock, [&] { return stopping || phase == Phase::requested; });
      if (stopping) return;
      phase = Phase::decoding;
      lock.unlock();
      try {
        fill();
      } catch (...) {
        lock.lock();
        failure = current_exception();
        return;
      }
      lock.lock();
      phase = Phase::ready;
    }
  }
  void replenish() {
    if (drained) return;
    unique_lock<mutex> lock(gate);
    if (failure) rethrow_exception(failure);
    if (phase == Phase::ready) {
      while (!pictures.empty()) {
        display.push_back(move(pictures.front()));
        pictures.pop_front();
      }
      while (!buffers.empty()) {
        sound.push_back(move(buffers.front()));
        buffers.pop_front();
      }
      drained = eof;
      lastPictureEnd = videoEnd;
      phase = Phase::idle;
    }
    // Never wait on disk reads or decoding. A late batch leaves the
    // current picture and already queued audio available for playback.
    if (phase == Phase::idle && needsData(position, display.size(), sound.size())) {
      target = position;
      queuedVideo = display.size();
      queuedAudio = sound.size();
      phase = Phase::requested;
      lock.unlock();
      wake.notify_one();
    }
  }
  void output() {
    while (!sound.empty() && (sound.front().hdr.dwFlags & WHDR_DONE)) {
      auto &h = sound.front().hdr;
      if (waveOutUnprepareHeader(wave, &h, sizeof(h)))
        break;
      sound.pop_front();
    }
    if (sound.empty() || position < audioStart)
      return;
    if (!wave) {
      ensure(channels == 2, "movie channel negotiation");
      auto fmt = overseer::waveFormat(48000, 0);
      ensure(waveOutOpen(&wave, WAVE_MAPPER, &fmt.Format, 0, 0,
                         CALLBACK_NULL) == MMSYSERR_NOERROR,
             "movie audio output");
    }
    for (auto &block : sound) {
      auto &h = block.hdr;
      if (h.dwFlags & WHDR_PREPARED)
        continue;
      h.lpData = (LPSTR)block.pcm.data();
      h.dwBufferLength = DWORD(block.pcm.size() * sizeof(int16_t));
      for (auto &v : block.pcm)
        v = int16_t(v * gain / 1000);
      ensure(!waveOutPrepareHeader(wave, &h, sizeof(h)) &&
                 !waveOutWrite(wave, &h, sizeof(h)),
             "movie audio queue");
    }
  }
  void advance() {
    Tick current = clockTime();
    Tick next = current - base;
    if (wave && !sound.empty() && current - lastSync >= wallRate / 10) {
      lastSync = current;
      MMTIME at{};
      at.wType = TIME_SAMPLES;
      if (!waveOutGetPosition(wave, &at, sizeof(at)) &&
          at.wType == TIME_SAMPLES) {
        Tick soundClock = audioStart + rescale(at.u.sample, wallRate, 48000);
        // Smooth device position reports quantized to sound.
        Tick error = soundClock - next;
        // Do not chase sub-field jitter or change speed with polling frequency.
        Tick adjust = std::abs(error) > field
                          ? std::clamp<Tick>(error / 8, -180, 180)
                          : 0;
        base -= adjust;
        next += adjust;
      }
    }
    position = std::max(position, next);
  }
  bool step() {
    if (state != 0x20e)
      return false;
    advance();
    replenish();
    output();
    while (display.size() > 1 && display[1].meta.pts <= position)
      display.pop_front();
    if (drained && position >= lastPictureEnd && sound.empty()) {
      state = 0x20d;
      return false;
    }
    if (display.empty() || position < display.front().meta.pts)
      return false;
    auto &m = display.front().meta;
    int index = int(std::min<Tick>((position - m.pts) / field, m.fields() - 1));
    int row = m.parity(index);
    if (shown == m.pts && parity == row)
      return false;
    Tick stamp = m.pts + index * field;
    bool blend = row >= 0 && parity >= 0 && parity != row &&
                 std::abs(stamp - lastField - field) <= 2;
    lastField = stamp;
    shown = m.pts;
    parity = row;
    convert(*display.front().frame, row, rgb.data());
    // A fixed two-field filter reduces alternating row shimmer. The history
    // holds the unmixed field, so no trail accumulates across frames.
    if (blend) {
      for (size_t i = 0; i < rgb.size(); ++i) {
        uint32_t a = rgb[i], b = previous[i];
        previous[i] = a;
        constexpr uint32_t rb = 0xff00ff, g = 0xff00;
        rgb[i] = 0xff000000u |
                 ((((a & rb) * 3 + (b & rb) + 0x20002) >> 2) & rb) |
                 ((((a & g) * 3 + (b & g) + 0x200) >> 2) & g);
      }
    } else if (row >= 0)
      previous = rgb;
    return true;
  }
  // YUV420P DVD chroma rows are interleaved by field too. Reconstruct missing
  // scanlines using neighbors from the same field, including at the edges.
  static void convert(const Planes &f, int row, uint32_t *dst) {
    for (int y = 0; y < 480; y++) {
      int a = y, b = y;
      if (row >= 0 && (y & 1) != row) {
        a = std::max(row, y - 1);
        b = std::min(478 + row, y + 1);
      }
      auto ca = row < 0 ? a / 2 : (a / 4) * 2 + row,
           cb = row < 0 ? b / 2 : (b / 4) * 2 + row;
      auto ya = f.data[0] + a * f.linesize[0],
           yb = f.data[0] + b * f.linesize[0];
      auto ua = f.data[1] + ca * f.linesize[1],
           ub = f.data[1] + cb * f.linesize[1];
      auto va = f.data[2] + ca * f.linesize[2],
           vb = f.data[2] + cb * f.linesize[2];
      for (int x = 0; x < 720; x += 2) {
        int u = ((ua[x / 2] + ub[x / 2] + 1) >> 1) - 128;
        int v = ((va[x / 2] + vb[x / 2] + 1) >> 1) - 128;
        for (int j = x; j < x + 2; ++j) {
          int l = Filter::light((ya[j] + yb[j] + 1) >> 1, f.grade);
          auto sat = [](int n) { return uint32_t(std::clamp(n >> 8, 0, 255)); };
          *dst++ = 0xff000000u | sat(l + 409 * v) |
                   (sat(l - 100 * u - 208 * v) << 8) | (sat(l + 516 * u) << 16);
        }
      }
    }
  }
};
Stream::Stream() = default;
Stream::~Stream() = default;
void Stream::open(const std::string &path) {
  auto fresh = std::make_unique<Impl>();
  fresh->init(path);
  fresh->prime();
  ensure(!fresh->display.empty(), "no decoded picture");
  p = std::move(fresh);
}
void Stream::run() {
  ensure(bool(p), "movie not open");
  if (p->state == 0x20e)
    return;
  p->base = clockTime() - p->position;
  if (!p->drained && !p->worker.joinable())
    p->worker = thread(&Impl::decodeAhead, p.get());
  p->lastSync = clockTime();
  p->state = 0x20e;
  if (p->wave)
    waveOutRestart(p->wave);
  p->output();
  p->base = clockTime() - p->position;
}
void Stream::pause() {
  if (!p || p->state != 0x20e)
    return;
  p->advance();
  if (p->wave)
    waveOutPause(p->wave);
  p->state = 0x211;
}
void Stream::volume(int gain) {
  if (p)
    p->gain = std::clamp(gain, 0, 1000);
}
void Stream::seek(int64_t time) {
  ensure(p && time >= 0, "seek");
  bool resume = p->state == 0x20e;
  pause();
  try {
    auto fresh = std::make_unique<Impl>();
    fresh->position = fresh->offset = time;
    fresh->filter = p->filter;
    fresh->gain = p->gain;
    fresh->openSix = p->openSix;
    fresh->init(p->path);
    fresh->prime();
    ensure(!fresh->display.empty(), "seek past end");
    p = std::move(fresh);
  } catch (...) {
    if (resume)
      run();
    throw;
  }
  if (resume)
    run();
}
bool Stream::tick() { return p && p->step(); }
bool Stream::draw(uint32_t *pixels, unsigned pitch) {
  if (!p || p->shown < 0 || pitch < 720)
    return false;
  for (unsigned i = 0; i < 480; i++)
    memcpy(pixels + i * pitch, p->rgb.data() + i * 720, 720 * 4);
  return true;
}
int Stream::mode() const { return p ? p->state : 0x20d; }
int64_t Stream::now() const { return p ? p->position : 0; }
} // namespace dvd
