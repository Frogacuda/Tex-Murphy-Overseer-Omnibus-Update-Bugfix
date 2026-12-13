#include "movie.cpp"
#include <fstream>
#include <sstream>
#include <map>
using namespace dvd;
static void audit(const std::string &root, const char *csv, bool all)
{
    std::ifstream list(csv);
    std::string line;
    ensure(bool(std::getline(list, line)), "audit file");
    int clips = 0;
    int64_t frames = 0;
    int failures = 0;
    std::map<int, int> channels;
    while (std::getline(list, line))
    {
        std::istringstream ss(line);
        std::string file, temp;
        std::getline(ss, file, ',');
        for (int i = 0; i < 3; i++)
            std::getline(ss, temp, ',');
        int expected[5];
        for (int &v : expected)
        {
            std::getline(ss, temp, ',');
            v = std::stoi(temp);
        }
        try
        {
            Stream::Impl d;
            d.init(root + "/" + file);
            channels[d.audio ? d.audio->ch_layout.nb_channels : 0]++;
            int counts[5] = {};
            Tick previous = -1, end = -1;
            int jumps = 0;
            while (!d.eof)
            {
                d.read();
                d.buffers.clear();
                while (!d.pictures.empty())
                {
                    auto &pic = d.pictures.front();
                    auto m = pic.meta;
                    ++counts[0];
                    ++counts[m.top ? 1 : 2];
                    counts[3] += m.repeat;
                    counts[4] += m.progressive;
                    if (previous >= 0 && std::abs(m.pts - end) > 2)
                        jumps++;
                    ensure(m.pts >= previous, "backwards PTS");
                    previous = m.pts;
                    end = m.pts + m.fields() * field;
                    if (counts[0] <= 2)
                    {
                        for (int i = 0; i < m.fields(); i++)
                        {
                            int row = m.parity(i);
                            Stream::Impl::convert(*pic.frame, row, d.rgb.data());
                            ensure(d.rgb.front() >> 24 == 255, "render");
                        }
                    }
                    d.pictures.pop_front();
                }
                if (!all && counts[0] >= 4)
                    break;
            }
            ensure(counts[0], "no pictures");
            frames += counts[0];
            if (all && !std::equal(counts, counts + 5, expected))
            {
                printf("%s got %d %d %d %d %d expected %d %d %d %d %d\n", file.c_str(), counts[0], counts[1], counts[2],
                       counts[3], counts[4], expected[0], expected[1], expected[2], expected[3], expected[4]);
                failures++;
            }
            if (jumps)
                printf("%s timestamp gaps %d\n", file.c_str(), jumps);
            ++clips;
        }
        catch (const std::exception &e)
        {
            printf("ERROR %s %s\n", file.c_str(), e.what());
            failures++;
        }
        if (clips % 50 == 0)
        {
            printf("progress %d\n", clips);
            fflush(stdout);
        }
    }
    for (auto c : channels)
        printf("%d channel: %d clips\n", c.first, c.second);
    printf("clips %d pictures %lld failures %d\n", clips, frames, failures);
    ensure(!failures && clips, "audit failed");
}
static void verifyFields()
{
    Picture top{0, false, true, 0}, bottom{0, false, false, 0}, progressive{0, true, true, 1};
    ensure(top.parity(0) == 0 && top.parity(1) == 1 && bottom.parity(0) == 1 && bottom.parity(1) == 0, "field order");
    ensure(progressive.fields() == 3 && progressive.parity(0) == -1 && progressive.parity(2) == -1,
           "repeat progressive");
    Frame f{av_frame_alloc()};
    ensure(bool(f), "frame");
    f->format = AV_PIX_FMT_YUV420P;
    f->width = 720;
    f->height = 480;
    checked(av_frame_get_buffer(f.get(), 32));
    for (int y = 0; y < 480; y++)
        memset(f->data[0] + y * f->linesize[0], y % 2 ? 235 : 16, 720);
    for (int c : {1, 2})
        for (int y = 0; y < 240; y++)
            memset(f->data[c] + y * f->linesize[c], 128, 360);
    std::vector<uint32_t> rgb(720 * 480);
    for (int row : {0, 1, -1})
    {
        Stream::Impl::convert(*f, row, rgb.data());
        for (int y = 0; y < 480; y++)
            ensure(rgb[y * 720] == ((row < 0 ? y % 2 : row) ? 0xffffffff : 0xff000000), "opposite-field contamination");
    }
    puts("top/bottom, progressive, repeat and edge interpolation passed");
}
// Exercise the same decode, gap padding and resampling path without opening
// speakers. The test device accepts or rejects six lanes before conversion.
static void verifyMovieAudio(const std::string &path, bool nativeSix)
{
    int64_t reference = -1;
    std::vector<int16_t> stereo;
    for (int mode : {0, 1, 2})
    {
        Stream::Impl d;
        d.init(path);
        ensure(d.audio && d.audio->ch_layout.nb_channels == (nativeSix ? 6 : 2), "source channels");
        overseer::requestSurround.store(mode != 0);
        if (mode == 0) d.openSix = [](HWAVEOUT &) -> bool { throw std::runtime_error("unexpected 5.1"); };
        if (mode == 1) d.openSix = [](HWAVEOUT &) { return false; };
        if (mode == 2) d.openSix = [](HWAVEOUT &) { return true; };
        // Demux every packet but skip picture decoding in this audio-only audit.
        d.vi = -2;
        int lanes = mode == 2 ? 6 : 2;
        size_t frames = 0;
        bool audible[6]{};
        while (!d.eof)
        {
            d.read();
            for (auto &b : d.buffers)
            {
                ensure(b.pcm.size() % lanes == 0, "partial PCM frame");
                if (mode == 0)
                    stereo.insert(stereo.end(), b.pcm.begin(), b.pcm.end());
                else
                {
                    ensure((frames + b.pcm.size()/lanes)*2 <= stereo.size(), "extra audio");
                    for (size_t j = 0; j < b.pcm.size(); ++j)
                    {
                        size_t lane = j % lanes;
                        if (b.pcm[j]) audible[lane] = true;
                        if (mode == 1 || !nativeSix)
                        {
                            int expected = lane < 2 ? stereo[(frames+j/lanes)*2+lane] : 0;
                            ensure(b.pcm[j] == expected, "stereo or fallback sample changed");
                        }
                    }
                }
                frames += b.pcm.size()/lanes;
            }
            d.buffers.clear();
        }
        ensure(d.channels == lanes && d.samples > 0 && size_t(d.samples) == frames, "audio size");
        if (mode == 0) reference = d.soundEnd();
        ensure(d.soundEnd() == reference && frames*2 == stereo.size(), "audio clock drift");
        if (mode == 2 && nativeSix)
            for (bool active : audible) ensure(active, "silent surround lane");
        if (mode == 2) printf("%s %zu frames passed\n", path.c_str(), frames);
    }
    overseer::requestSurround.store(false);
}
static void verifyLanes()
{
    for (unsigned mask : {0x3fu, 0x60fu})
    {
        auto fmt = overseer::waveFormat(48000, mask);
        ensure(fmt.Format.nChannels == 6 && fmt.Format.nBlockAlign == 12 && fmt.dwChannelMask == mask &&
                   fmt.Format.nAvgBytesPerSec == 576000, "5.1 device format");
    }
    overseer::requestSurround.store(true);
    Stream::Impl d;
    d.openSix = [](HWAVEOUT &) { return true; };
    auto f = d.scratch.get();
    f->format = AV_SAMPLE_FMT_FLTP;
    f->sample_rate = 48000;
    f->ch_layout = AVChannelLayout AV_CHANNEL_LAYOUT_5POINT1;
    f->nb_samples = 1536;
    checked(av_frame_get_buffer(f, 0));
    for (int c = 0; c < 6; ++c)
        std::fill_n(reinterpret_cast<float *>(f->data[c]), 1536, (c+1)/16.f);
    f->best_effort_timestamp = AV_NOPTS_VALUE;
    d.sound();
    ensure(d.samples > 1000, "missing PCM");
    for (int c = 0; c < 6; ++c)
        ensure(std::abs(d.buffers.front().pcm[600+c] - (c+1)*2048) <= 1, "5.1 channel order or attenuation");
    d.padTo(d.soundEnd()+wallRate/10);
    ensure(d.buffers.back().pcm.size() == 4800*6, "5.1 padding");
    overseer::requestSurround.store(false);
}
int main(int argc, char **argv)
try
{
    av_log_set_level(AV_LOG_ERROR);
    verifyFields();
    verifyLanes();
    if (argc >= 4 && std::string(argv[1]) == "--audio")
    {
        verifyMovieAudio(argv[2], false);
        for (int i = 3; i < argc; ++i) verifyMovieAudio(argv[i], true);
        printf("Movie routing, fallback and clocks passed for stereo and %d surround clips\n", argc-3);
        return 0;
    }
    ensure(60 * field == wallRate && av_rescale(48048, 48000, 48048) == 48000, "60 Hz cadence");
    if (argc == 2)
    {
        Stream m;
        m.open(argv[1]);
        m.volume(0);
        m.run();
        int frames = 0;
        while (m.mode() == 0x20e && m.now() < rate * 4)
        {
            if (m.tick())
                frames++;
            Sleep(2);
        }
        m.pause();
        Tick t = m.now();
        Sleep(80);
        ensure(!m.tick() && m.now() == t, "pause");
        m.seek(rate * 2);
        m.run();
        while (m.mode() == 0x20e && m.now() < rate * 3)
        {
            m.tick();
            Sleep(2);
        }
        printf("updated %d fields, pause and seek passed\n", frames);
        ensure(frames > 180, "field delivery");
        return 0;
    }
    ensure(argc >= 3, "movie_test game-root audit.csv [all]");
    audit(argv[1], argv[2], argc > 3);
    return 0;
}
catch (const std::exception &e)
{
    puts(e.what());
    return 1;
}
