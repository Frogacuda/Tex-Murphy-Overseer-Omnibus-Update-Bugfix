#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include "movie.h"
#include "../audio/wave_layout.h"
#include <algorithm>
#include <deque>
#include <vector>
#include <stdexcept>
#include <cstdio>
#include <cmath>
extern "C"
{
#include <libavformat/avformat.h>
#include <libavutil/frame.h>
#include <libavcodec/avcodec.h>
#include <libavcodec/ac3_parser.h>
#include <libswresample/swresample.h>
}

namespace dvd
{
using Tick = int64_t;
static constexpr AVRational scale{1, rate};
static void checked(int code)
{
    if (code < 0)
    {
        char message[160]{};
        av_strerror(code, message, sizeof(message));
        throw std::runtime_error(message);
    }
}
static void ensure(bool ok, const char *message)
{
    if (!ok)
        throw std::runtime_error(message);
}
static Tick clockTime()
{
    LARGE_INTEGER counter, hz;
    QueryPerformanceCounter(&counter);
    QueryPerformanceFrequency(&hz);
    return av_rescale(counter.QuadPart, wallRate, hz.QuadPart);
}
struct Release
{
    void operator()(AVFrame *f) const
    {
        av_frame_free(&f);
    }
};
using Frame = std::unique_ptr<AVFrame, Release>;
struct Shot
{
    Picture meta;
    Frame frame;
};
struct AudioBlock
{
    WAVEHDR hdr{};
    std::vector<int16_t> pcm;
};

// The standard DVD clock has 90000 ticks per second. Use double that
// resolution so a 60000/1001 Hz field always occupies exactly 3003 ticks.
struct Stream::Impl
{
    AVFormatContext *input = nullptr;
    AVCodecContext *video = nullptr, *audio = nullptr;
    AVPacket *packet = av_packet_alloc();
    Frame scratch{av_frame_alloc()};
    SwrContext *mix = nullptr;
    int channels = 2; // PCM samples per frame. All timeline arithmetic counts frames.
    static bool openSurround(HWAVEOUT &handle)
    {
        unsigned mask = 0;
        overseer::endpointRate(mask);
        if (!mask) return false;
        auto fmt = overseer::waveFormat(48000, mask);
        HWAVEOUT device = nullptr;
        if (waveOutOpen(&device, WAVE_MAPPER, &fmt.Format, 0, 0, CALLBACK_NULL)) return false;
        handle = device;
        return true;
    }
    bool (*openSix)(HWAVEOUT &) = openSurround;
    int vi = -1, ai = -1;
    std::deque<Shot> pictures;
    std::deque<AudioBlock> buffers;
    HWAVEOUT wave = nullptr;
    bool eof = false;
    int state = 0x20d, gain = 1000;
    Tick origin = 0, videoEnd = 0, audioStart = 0, base = 0, position = 0, offset = 0;
    int64_t samples = 0;
    Tick shown = -1;
    int parity = -2;
    Tick lastField = -1, lastSync = 0;
    std::vector<uint32_t> previous;
    std::vector<uint32_t> rgb;
    ~Impl()
    {
        clearSound();
        if (wave)
            waveOutClose(wave);
        swr_free(&mix);
        av_packet_free(&packet);
        avcodec_free_context(&video);
        avcodec_free_context(&audio);
        avformat_close_input(&input);
    }
    void clearSound()
    {
        if (wave)
            waveOutReset(wave);
        for (auto &block : buffers)
            if (wave && (block.hdr.dwFlags & WHDR_PREPARED))
                waveOutUnprepareHeader(wave, &block.hdr, sizeof(WAVEHDR));
        buffers.clear();
    }
    void initCodec(int idx, AVCodecContext *&ctx)
    {
        auto par = input->streams[idx]->codecpar;
        auto codec = avcodec_find_decoder(par->codec_id);
        ensure(codec, "unsupported DVD codec");
        ctx = avcodec_alloc_context3(codec);
        if (!ctx) throw std::bad_alloc();
        checked(avcodec_parameters_to_context(ctx, par));
        ctx->thread_count = 1;
        ctx->pkt_timebase = input->streams[idx]->time_base;
        checked(avcodec_open2(ctx, codec, nullptr));
    }
    void init(const std::string &path)
    {
        ensure(packet && scratch, "decoder memory");
        auto format = av_find_input_format("mpeg");
        ensure(format, "missing MPEG-PS");
        input = avformat_alloc_context();
        if (!input) throw std::bad_alloc();
        input->probesize = 1024 * 1024;
        input->max_analyze_duration = 1500000;
        input->video_codec_id = AV_CODEC_ID_MPEG2VIDEO;
        checked(avformat_open_input(&input, path.c_str(), format, nullptr));
        checked(avformat_find_stream_info(input, nullptr));
        vi = av_find_best_stream(input, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
        checked(vi);
        ai = av_find_best_stream(input, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);
        initCodec(vi, video);
        ensure(video->codec_id == AV_CODEC_ID_MPEG2VIDEO && video->width == 720 && video->height == 480,
               "DVD dimensions");
        if (ai >= 0)
            initCodec(ai, audio);
        if (input->start_time != AV_NOPTS_VALUE)
            origin = av_rescale(input->start_time, rate, AV_TIME_BASE);
        rgb.resize(720 * 480);
        previous.resize(rgb.size());
    }
    Tick pts(int idx, Tick prediction)
    {
        auto ts = scratch->best_effort_timestamp;
        if (ts == AV_NOPTS_VALUE)
            return prediction;
        return av_rescale_q(ts, input->streams[idx]->time_base, scale) - origin;
    }
    void picture()
    {
        auto f = scratch.get();
        ensure(f->width == 720 && f->height == 480 && f->format == AV_PIX_FMT_YUV420P, "unexpected movie picture");
        Picture m{pts(vi, videoEnd), !(f->flags & AV_FRAME_FLAG_INTERLACED),
                  bool(f->flags & AV_FRAME_FLAG_TOP_FIELD_FIRST), f->repeat_pict};
        ensure(m.repeat >= 0 && m.repeat <= 4, "invalid repeat");
        // MPEG may omit timestamps on B pictures. Ignore one-tick rounding.
        if (videoEnd && std::abs(m.pts - videoEnd) <= 1)
            m.pts = videoEnd;
        videoEnd = m.pts + field * m.fields();
        if (videoEnd <= offset)
            return;
        Frame copy{av_frame_clone(f)};
        ensure(bool(copy), "video frame memory");
        pictures.push_back({m, std::move(copy)});
    }
    Tick soundEnd() const
    {
        return audioStart + av_rescale(samples, wallRate, 48000);
    }
    void padTo(Tick stamp)
    {
        if (!samples || stamp <= soundEnd())
            return;
        auto n = av_rescale(stamp - soundEnd(), 48000, wallRate);
        if (n <= 1)
            return;
        ensure(n <= 48000, "invalid DVD audio discontinuity");
        buffers.emplace_back();
        buffers.back().pcm.resize(size_t(n) * channels, 0);
        samples += n;
    }
    void sound()
    {
        auto f = scratch.get();
        if (!mix)
        {
            ensure(f->sample_rate == 48000, "expected 48 kHz DVD audio");
            // Negotiate before conversion, including after a seek. Both Windows
            // masks use FL FR FC LFE followed by the single surround pair.
            channels = overseer::requestSurround.load() && openSix(wave) ? 6 : 2;
            AVChannelLayout layout = AV_CHANNEL_LAYOUT_STEREO;
            if (channels == 6) layout = AVChannelLayout AV_CHANNEL_LAYOUT_5POINT1;
            checked(swr_alloc_set_opts2(&mix, &layout, AV_SAMPLE_FMT_S16, 48000, &f->ch_layout,
                                        (AVSampleFormat)f->format, 48048, 0, nullptr));
            if (channels == 6)
            {
                // The DVD has stereo and 5.1(side) only. Route each source lane
                // once. A stereo clip must leave center, LFE and surrounds silent.
                const int inputs = f->ch_layout.nb_channels;
                ensure(inputs == 2 || inputs == 6, "unexpected DVD speaker layout");
                double matrix[6][6]{};
                for (int i = 0; i < inputs; ++i) matrix[i][i] = 1;
                checked(swr_set_matrix(mix, &matrix[0][0], 6));
            }
            checked(swr_init(mix));
        }
        // The resampler keeps a few samples for its filter. Account for them
        // in timestamps so packet boundaries never trigger false silence.
        Tick delay = swr_get_delay(mix, wallRate);
        Tick stamp = pts(ai, soundEnd() + delay) - delay;
        int capacity = swr_get_out_samples(mix, f->nb_samples);
        checked(capacity);
        std::vector<int16_t> out(channels * capacity);
        auto outputData = reinterpret_cast<uint8_t *>(out.data());
        int count = swr_convert(mix, &outputData, capacity, (const uint8_t **)f->extended_data, f->nb_samples);
        checked(count);
        if (!samples)
            audioStart = std::max(stamp, offset);
        padTo(stamp);
        auto trim = std::clamp<Tick>(av_rescale(soundEnd() - stamp, 48000, wallRate), 0, count);
        if (trim >= count)
            return;
        out.resize(channels * count);
        if (trim)
            out.erase(out.begin(), out.begin() + channels * int(trim));
        samples += count - trim;
        buffers.emplace_back();
        buffers.back().pcm = std::move(out);
    }
    void decode(AVCodecContext *codec, AVPacket *pkt)
    {
        int rc = avcodec_send_packet(codec, pkt);
        uint8_t bsid = 0;
        uint16_t frameBytes = 0;
        // A displaced private-stream pack on the retail DVD (C08.037) joins
        // two AC-3 frames into a short packet. Preserve the next timestamp.
        if (rc < 0 && pkt && codec == audio && codec->codec_id == AV_CODEC_ID_AC3 && rc != AVERROR(ENOMEM) &&
            rc != AVERROR(EAGAIN) && pkt->duration > 0 &&
            (av_ac3_parse_header(pkt->data, pkt->size, &bsid, &frameBytes) < 0 || frameBytes != pkt->size))
        {
            padTo(soundEnd() + av_rescale_q(pkt->duration, input->streams[ai]->time_base, scale));
            return;
        }
        if (rc == AVERROR_INVALIDDATA && pkt && codec == audio)
            return;
        checked(rc);
        while (true)
        {
            rc = avcodec_receive_frame(codec, scratch.get());
            if (rc == AVERROR(EAGAIN) || rc == AVERROR_EOF)
                break;
            checked(rc);
            if (codec == video)
                picture();
            else
                sound();
            av_frame_unref(scratch.get());
        }
    }
    void read()
    {
        int rc = av_read_frame(input, packet);
        if (rc == AVERROR_EOF)
        {
            decode(video, nullptr);
            if (audio)
                decode(audio, nullptr);
            if (mix)
            {
                std::vector<int16_t> tail(256 * channels);
                auto dst = reinterpret_cast<uint8_t *>(tail.data());
                int n = swr_convert(mix, &dst, 256, nullptr, 0);
                checked(n);
                if (n > 0 && samples)
                {
                    tail.resize(n * channels);
                    samples += n;
                    buffers.emplace_back();
                    buffers.back().pcm = std::move(tail);
                }
            }
            eof = true;
            return;
        }
        checked(rc);
        if (packet->stream_index == vi)
            decode(video, packet);
        else if (packet->stream_index == ai && audio)
            decode(audio, packet);
        av_packet_unref(packet);
    }
    void fill()
    {
        while (!eof && pictures.size() < 40 && buffers.size() < 80 &&
               (videoEnd < position + rate / 5 || (audio && soundEnd() < position + rate / 4)))
            read();
    }
    void output()
    {
        while (!buffers.empty() && (buffers.front().hdr.dwFlags & WHDR_DONE))
        {
            auto &h = buffers.front().hdr;
            if (waveOutUnprepareHeader(wave, &h, sizeof(h)))
                break;
            buffers.pop_front();
        }
        if (buffers.empty() || position < audioStart)
            return;
        if (!wave)
        {
            ensure(channels == 2, "movie channel negotiation");
            auto fmt = overseer::waveFormat(48000, 0);
            ensure(waveOutOpen(&wave, WAVE_MAPPER, &fmt.Format, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR,
                   "movie audio output");
        }
        for (auto &block : buffers)
        {
            auto &h = block.hdr;
            if (h.dwFlags & WHDR_PREPARED)
                continue;
            h.lpData = (LPSTR)block.pcm.data();
            h.dwBufferLength = DWORD(block.pcm.size() * sizeof(int16_t));
            for (auto &v : block.pcm)
                v = int16_t(v * gain / 1000);
            ensure(!waveOutPrepareHeader(wave, &h, sizeof(h)) && !waveOutWrite(wave, &h, sizeof(h)),
                   "movie audio queue");
        }
    }
    void advance()
    {
        Tick current = clockTime();
        Tick next = current - base;
        if (wave && !buffers.empty() && current - lastSync >= wallRate / 10)
        {
            lastSync = current;
            MMTIME at{};
            at.wType = TIME_SAMPLES;
            if (!waveOutGetPosition(wave, &at, sizeof(at)) && at.wType == TIME_SAMPLES)
            {
                Tick soundClock = audioStart + av_rescale(at.u.sample, wallRate, 48000);
                // Smooth device position reports quantized to buffers.
                Tick error = soundClock - next;
                // Do not chase sub-field jitter or change speed with polling frequency.
                Tick adjust = std::abs(error) > field ? std::clamp<Tick>(error / 8, -180, 180) : 0;
                base -= adjust;
                next += adjust;
            }
        }
        position = std::max(position, next);
    }
    bool step()
    {
        if (state != 0x20e)
            return false;
        advance();
        fill();
        output();
        while (pictures.size() > 1 && pictures[1].meta.pts <= position)
            pictures.pop_front();
        if (eof && position >= videoEnd && buffers.empty())
        {
            state = 0x20d;
            return false;
        }
        if (pictures.empty() || position < pictures.front().meta.pts)
            return false;
        auto &m = pictures.front().meta;
        int index = int(std::min<Tick>((position - m.pts) / field, m.fields() - 1));
        int row = m.parity(index);
        if (shown == m.pts && parity == row)
            return false;
        Tick stamp = m.pts + index * field;
        bool blend = row >= 0 && parity >= 0 && parity != row && std::abs(stamp - lastField - field) <= 2;
        lastField = stamp;
        shown = m.pts;
        parity = row;
        convert(*pictures.front().frame, row, rgb.data());
        // A fixed two-field filter reduces alternating row shimmer. The history
        // holds the unmixed field, so no trail accumulates across frames.
        if (blend)
        {
            for (size_t i = 0; i < rgb.size(); ++i)
            {
                uint32_t a = rgb[i], b = previous[i];
                previous[i] = a;
                constexpr uint32_t rb = 0xff00ff, g = 0xff00;
                rgb[i] = 0xff000000u | ((((a & rb) * 3 + (b & rb) + 0x20002) >> 2) & rb) |
                         ((((a & g) * 3 + (b & g) + 0x200) >> 2) & g);
            }
        }
        else if (row >= 0)
            previous = rgb;
        return true;
    }
    // YUV420P DVD chroma rows are interleaved by field too. Reconstruct missing
    // scanlines using neighbors from the same field, including at the edges.
    static void convert(const AVFrame &f, int row, uint32_t *dst)
    {
        for (int y = 0; y < 480; y++)
        {
            int a = y, b = y;
            if (row >= 0 && (y & 1) != row)
            {
                a = std::max(row, y - 1);
                b = std::min(478 + row, y + 1);
            }
            auto ca = row < 0 ? a / 2 : (a / 4) * 2 + row, cb = row < 0 ? b / 2 : (b / 4) * 2 + row;
            auto ya = f.data[0] + a * f.linesize[0], yb = f.data[0] + b * f.linesize[0];
            auto ua = f.data[1] + ca * f.linesize[1], ub = f.data[1] + cb * f.linesize[1];
            auto va = f.data[2] + ca * f.linesize[2], vb = f.data[2] + cb * f.linesize[2];
            for (int x = 0; x < 720; x += 2)
            {
                int u = ((ua[x / 2] + ub[x / 2] + 1) >> 1) - 128;
                int v = ((va[x / 2] + vb[x / 2] + 1) >> 1) - 128;
                for (int j = x; j < x + 2; ++j)
                {
                    int l = 298 * (((ya[j] + yb[j] + 1) >> 1) - 16) + 128;
                    auto sat = [](int n) { return uint32_t(std::clamp(n >> 8, 0, 255)); };
                    *dst++ =
                        0xff000000u | sat(l + 409 * v) | (sat(l - 100 * u - 208 * v) << 8) | (sat(l + 516 * u) << 16);
                }
            }
        }
    }
};
Stream::Stream() = default;
Stream::~Stream() = default;
void Stream::open(const std::string &path)
{
    auto fresh = std::make_unique<Impl>();
    fresh->init(path);
    fresh->fill();
    ensure(!fresh->pictures.empty(), "no decoded picture");
    p = std::move(fresh);
}
void Stream::run()
{
    ensure(bool(p), "movie not open");
    if (p->state == 0x20e)
        return;
    p->base = clockTime() - p->position;
    p->lastSync = clockTime();
    p->state = 0x20e;
    if (p->wave)
        waveOutRestart(p->wave);
    p->output();
    p->base = clockTime() - p->position;
}
void Stream::pause()
{
    if (!p || p->state != 0x20e)
        return;
    p->advance();
    if (p->wave)
        waveOutPause(p->wave);
    p->state = 0x211;
}
void Stream::volume(int gain)
{
    if (p)
        p->gain = std::clamp(gain, 0, 1000);
}
void Stream::seek(int64_t time)
{
    ensure(p && time >= 0, "seek");
    bool resume = p->state == 0x20e;
    pause();
    checked(av_seek_frame(p->input, p->vi, av_rescale_q(time + p->origin, scale, p->input->streams[p->vi]->time_base),
                          AVSEEK_FLAG_BACKWARD));
    p->clearSound();
    if (p->wave)
    {
        waveOutClose(p->wave);
        p->wave = nullptr;
    }
    p->pictures.clear();
    avcodec_flush_buffers(p->video);
    if (p->audio)
        avcodec_flush_buffers(p->audio);
    swr_free(&p->mix);
    p->eof = false;
    p->samples = 0;
    p->shown = -1;
    p->parity = -2;
    p->lastField = -1;
    p->position = p->offset = p->audioStart = p->videoEnd = time;
    p->fill();
    if (resume)
        run();
}
bool Stream::tick()
{
    return p && p->step();
}
bool Stream::draw(uint32_t *pixels, unsigned pitch)
{
    if (!p || p->shown < 0 || pitch < 720)
        return false;
    for (unsigned i = 0; i < 480; i++)
        memcpy(pixels + i * pitch, p->rgb.data() + i * 720, 720 * 4);
    return true;
}
int Stream::mode() const
{
    return p ? p->state : 0x20d;
}
int64_t Stream::now() const
{
    return p ? p->position : 0;
}
} // namespace dvd
