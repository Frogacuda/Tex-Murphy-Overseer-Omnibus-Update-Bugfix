#include "contracts.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace overseer;
#define CHECK(x)                                                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(x))                                                                                                      \
        {                                                                                                              \
            std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #x);                                                \
            std::exit(1);                                                                                              \
        }                                                                                                              \
    } while (0)
static int order = 0;
static void finish(void *token)
{
    *static_cast<int *>(token) = ++order;
}
static std::array<int16_t, 4096> signal{};
static void testRefill()
{
    // Two slots are primed. Finishing the penultimate packet must not
    // discard the last one or signal a slot still owned by the mixer.
    int remaining = 2;
    CHECK(nextPacket(1, 2, false, 2, remaining, true) == PacketAction::refill);
    CHECK(nextPacket(2, 2, false, 2, remaining, true) == PacketAction::repeat && remaining == 1);
    CHECK(nextPacket(2, 2, false, 2, remaining, true) == PacketAction::drain && remaining == 1);
    CHECK(nextPacket(2, 2, false, 2, remaining, false) == PacketAction::finish && !remaining);
    CHECK(nextPacket(1, 1, false, -1, remaining, false) == PacketAction::repeat);
    CHECK(nextPacket(1, 1, true, -1, remaining, true) == PacketAction::drain);
    CHECK(nextPacket(1, 1, true, -1, remaining, false) == PacketAction::finish);
    Mixer m;
    m.connected = true;
    auto &voice = m.voices[1];
    int tokens[2]{};
    float out[128]{};
    for (int i = 0; i < 2; ++i)
        CHECK(voice.submit({signal.data(), 512, &tokens[i]}));
    int wraps = 0;
    while (wraps < 100)
    {
        m.render(out, 64, finish);
        for (auto &token : tokens)
            if (token)
            {
                CHECK(!voice.owns(&token) && voice.pending() == 1);
                CHECK(nextPacket(1, 1, false, -1, remaining, true) == PacketAction::repeat);
                token = 0;
                CHECK(voice.submit({signal.data(), 512, &token}));
                ++wraps;
            }
    }
    voice.flush(nullptr);
    CHECK(!tokens[0] && !tokens[1] && !voice.pending());
    puts("PASS finite loops, single blocks, narration drain and 100 continuous refills");
}
static void testMixer()
{
    Model example{5, 10, 10, 25, 1};
    for (float cosine : {-1.f, 0.f, 1.f})
    {
        float a = cosine < 0 ? 5.f : cosine > 0 ? 10.f : 100.f / 15;
        float b = cosine < 0 ? 13.f : cosine > 0 ? 32.5f : 650.f / 35;
        CHECK(distanceGain(example, a, cosine) == 1);
        CHECK(std::abs(distanceGain(example, (a + b) / 2, cosine) - .31622777f) < .00001f);
        CHECK(std::abs(distanceGain(example, b, cosine) - .1f) < .00001f);
        float last = .1f;
        for (int step = 1; step <= 100; ++step)
        {
            float gain = distanceGain(example, b + (b - a) * step / 200.f, cosine);
            CHECK(gain >= 0 && gain <= last && last - gain < .003f);
            last = gain;
        }
        CHECK(last < 1e-9f);
        CHECK(distanceGain(example, 2 * b, cosine) == 0);
    }
    CHECK(distanceGain({0, 1, 0, 0, 1}, 2, 1) == .5f);
    Model room{10, 10, 40, 40, 1};
    CHECK(distanceGain(room, 10, 1) == 1);
    CHECK(std::abs(distanceGain(room, 31, 1) - .31622777f) < .00001f);
    CHECK(std::abs(distanceGain(room, 52, 1) - .1f) < .00001f);
    CHECK(distanceGain(room, 55, 1) > .07f && distanceGain(room, 73, 1) == 0);
    Model inverse{0, 10, 0, 40, 1};
    CHECK(distanceGain(inverse, 40, 1) == .25f && distanceGain(inverse, 41, 1) > .23f);
    CHECK(distanceGain(inverse, 55, 1) > .16f && distanceGain(inverse, 73, 1) == 0);
    Mixer mixer{};
    Voice &v = mixer.voices[0];
    int a = 0, b = 0;
    CHECK(!v.submit({nullptr, 1, &a}));
    CHECK(!v.submit({signal.data(), 4097, &a}));
    CHECK(v.submit({signal.data(), 5, &a}));
    CHECK(v.submit({signal.data() + 5, 3, &b}));
    CHECK(!v.submit({signal.data(), 2, &b}));
    float stereo[1024]{};
    mixer.connected = false;
    mixer.render(stereo, 256, finish);
    CHECK(v.seconds() == 0 && v.pending() == 2);
    mixer.connected = true;
    mixer.render(stereo, 10, finish);
    CHECK(!a && !b);
    mixer.render(stereo, 1, finish);
    CHECK(a == 1 && !b);
    mixer.render(stereo, 7, finish);
    CHECK(b == 2 && !v.pending());
    CHECK(std::abs(v.seconds() - 18. / outputRate) < 1.e-9);
    CHECK(v.submit({signal.data(), 4096, &a}) && v.submit({signal.data(), 4096, &b}));
    v.flush(finish);
    v.flush(finish);
    CHECK(a == 3 && b == 4 && order == 4);
    mixer.render(stereo, 256, finish);
    for (int i = 0; i < 512; ++i)
        CHECK(stereo[i] == 0);
    auto hear = [&](Vec p, Vec facing = Vec{0, 0, 1}, float gain = 1.f) {
        v.flush(finish);
        v.source = {p, facing, {1, 1, 6, 14, gain}, true, true};
        CHECK(v.submit({signal.data(), 4096, nullptr}));
        mixer.render(stereo, 512, finish);
        double l = 0, r = 0;
        for (int i = 0; i < 512; i++)
        {
            l += std::abs(stereo[2 * i]);
            r += std::abs(stereo[2 * i + 1]);
        }
        return std::pair<double, double>{l, r};
    };
    auto center = hear({0, 0, 0});
    CHECK(center.first == center.second && center.first > 0);
    auto right = hear({4, 0, 0});
    CHECK(right.second > 2 * right.first);
    auto left = hear({-4, 0, 0});
    CHECK(left.first == right.second && left.second == right.first);
    mixer.listener.forward = {0, 0, -1};
    CHECK(hear({4, 0, 0}).first == left.first);
    mixer.listener.forward = {0, 0, 1};
    CHECK(hear({0, 0, 4}).first < hear({0, 0, 2}).first);
    CHECK(hear({0, 0, 8}).first > 0);
    CHECK(hear({0, 0, 8.5f}).first > 0);
    CHECK(hear({0, 0, 11.21f}).first == 0);
    CHECK(hear({0, 0, 8}, {0, 0, -1}).first > 0);
    CHECK(hear({0, 0, 2}, {0, 0, 1}, 0).first == 0);
    v.muted = true;
    CHECK(hear({0, 0, 0}).first == 0);
    v.flush(finish);
    v = Voice{};
    std::array<int16_t, 128> loud{};
    loud.fill(32767);
    for (int i = 0; i < voiceCount; ++i)
        CHECK(mixer.voices[i * 2].submit({loud.data(), 128, nullptr}));
    mixer.render(stereo, 256, finish);
    for (int i = 0; i < 512; ++i)
        CHECK(stereo[i] > .99f && stereo[i] <= 1.f);
    mixer.setRoom(.5f, .2f);
    CHECK(hear({0, 0, 0}).first > 0);
    v.flush(finish);
    mixer.render(stereo, 512, finish);
    mixer.render(stereo, 512, finish);
    bool tail = false;
    for (auto x : stereo)
        tail |= x != 0;
    CHECK(tail);
    mixer.clearRoom();
    mixer.render(stereo, 512, finish);
    for (float value : stereo)
        CHECK(value == 0);
    v = Voice{};
    CHECK(v.submit({signal.data(), 4096, nullptr}));
    for (int i = 0; i < 20; i++)
        mixer.render(stereo, 512, finish);
    for (float value : stereo)
        CHECK(value == 0);
    mixer.setRoom(0, 0);
    std::array<int16_t, 4096> sine;
    for (unsigned i = 0; i < sine.size(); ++i)
        sine[i] = int16_t(16000 * std::sin(6.283185307179586 * 8000 * i / sourceRate));
    CHECK(v.submit({sine.data(), 4096, nullptr}));
    std::vector<float> result(18000);
    mixer.render(result.data(), 9000, finish);
    auto amplitude = [&](int hz) {
        double x = 0, y = 0;
        for (int i = 480; i < 8160; ++i)
        {
            double angle = 6.283185307179586 * hz * i / outputRate;
            x += result[2 * i] * std::cos(angle);
            y += result[2 * i] * std::sin(angle);
        }
        return std::hypot(x, y) / 3840;
    };
    CHECK(amplitude(8000) > .27 && amplitude(14050) < .0002);
    printf("PASS distance endpoints, angle, dry bypass, 8 kHz amplitude %.6f, image %.8f\n", amplitude(8000),
           amplitude(14050));
    puts("PASS queue, flush, clock, spatial cues, gain, mute, 11 voices, limiter, optional room");
}
template <typename T> static T *create(HRESULT (WINAPI *construct)(void **))
{
    T *p = nullptr;
    CHECK(construct(reinterpret_cast<void **>(&p)) == S_OK);
    return p;
}
static void testDevice(const char *room)
{
    CHECK(SUCCEEDED(CoInitialize(nullptr)));
    requestSurround.store(true);
    auto engine = create<Environment>(CreateMixer);
    IUnknown *context = nullptr;
    CHECK(engine->QueryInterface(IID_IUnknown, (void **)&context) == S_OK);
    auto ear = create<Receiver>(CreateListener);
    DWORD spec[4] = {16, 0, 0, 0};
    CHECK(ear->open(spec, context) == S_OK);
    PCMWAVEFORMAT format = {{1, 1, 22050, 44100, 2}, 16};
    Stream desc{20, 15, 0, &format, 0};
    Emitter *voices[22]{};
    for (int i = 0; i < 22; i++)
    {
        voices[i] = create<Emitter>(CreateVoice);
        desc.flags = (i & 1) ? 1 : 15;
        CHECK(voices[i]->open(&desc, context) == S_OK);
    }
    DWORD env[5] = {20, 3, 0, 0, 0};
    CHECK(engine->configure(env) == S_OK);
    auto e = voices[0];
    requestSurround.store(false);
    CHECK(ear->disconnect() == S_OK);
    HANDLE first = CreateEvent(nullptr, FALSE, FALSE, nullptr), second = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    Clip block{40, 0, 8192, signal.data(), first, {}};
    CHECK(e->submit(&block) == S_OK);
    block.signal = second;
    block.bytes = 200;
    CHECK(e->submit(&block) == S_OK);
    CHECK(WaitForSingleObject(first, 40) == WAIT_TIMEOUT);
    CHECK(ear->connect() == S_OK);
    CHECK(WaitForSingleObject(first, 2000) == WAIT_OBJECT_0);
    CHECK(WaitForSingleObject(second, 2000) == WAIT_OBJECT_0);
    Position pos{24, 0, 0, 0, 0, 0};
    CHECK(e->status(&pos) == S_OK);
    CHECK(std::abs(pos.seconds - 4196.f / sourceRate) < 1.f / outputRate);
    // Exercise the real device clock with two alternating game-sized buffers.
    std::array<int16_t, 4096> silence{};
    for (auto &s : signal)
        s /= 16;
    for (int streams : {1, 11})
    {
        requestSurround.store(streams == 1);
        Sleep(200);

        HANDLE events[2] = {first, second};
        constexpr int blocks = 16;
        LARGE_INTEGER freq, start{}, end;
        QueryPerformanceFrequency(&freq);
        auto queue = [&](int n) {
            block.bytes = 8192;
            for (int i = streams - 1; i >= 0; --i)
            {
                block.signal = i == 0 ? events[n % 2] : nullptr;
                // The extended stream is flat. Stress it alongside ten positional voices.
                block.pcm = i ? silence.data() : signal.data();
                CHECK(voices[i ? 2 * i - 1 : 20]->submit(&block) == S_OK);
            }
        };
        CHECK(ear->disconnect() == S_OK);
        queue(0);
        queue(1);
        CHECK(ear->connect() == S_OK);
        for (int n = 0; n < blocks; ++n)
        {
            CHECK(WaitForSingleObject(events[n % 2], 2000) == WAIT_OBJECT_0);
            if (!n)
                QueryPerformanceCounter(&start);
            if (n + 2 < blocks)
                queue(n + 2);
        }
        QueryPerformanceCounter(&end);
        double elapsed = double(end.QuadPart - start.QuadPart) / freq.QuadPart;
        double expected = double(blocks - 1) * 4096 / sourceRate;
        printf("%d streams: %.3f seconds wall vs %.3f audio\n", streams, elapsed, expected);
        CHECK(std::abs(elapsed - expected) < .08);
    }
    block.signal = second;
    block.bytes = 200;
    CHECK(ear->disconnect() == S_OK);
    CHECK(e->submit(&block) == S_OK && e->flush() == S_OK);
    CHECK(WaitForSingleObject(second, 0) == WAIT_TIMEOUT);
    CHECK(e->flush() == S_OK && WaitForSingleObject(second, 0) == WAIT_TIMEOUT);
    block.bytes = 3;
    CHECK(e->submit(&block) == E_INVALIDARG);
    if (room)
    {
        std::vector<int16_t> data(500000);
        FILE *file = nullptr;
        CHECK(fopen_s(&file, room, "rb") == 0);
        size_t count = fread(data.data(), 2, data.size(), file);
        CHECK(feof(file) && count > 8192);
        fclose(file);
        for (auto &x : data)
            x /= 12;
        auto *speech = voices[20];
        Position before{24};
        CHECK(speech->status(&before) == S_OK);
        size_t sent = 0;
        auto feed = [&](HANDLE event) {
            size_t n = std::min<size_t>(4096, count - sent);
            Clip packet{40, 0, DWORD(n * 2), data.data() + sent, event, {}};
            CHECK(speech->submit(&packet) == S_OK);
            sent += n;
        };
        feed(first);
        feed(second);
        LARGE_INTEGER begin, now, hz;
        QueryPerformanceFrequency(&hz);
        QueryPerformanceCounter(&begin);
        CHECK(ear->connect() == S_OK);
        for (size_t i = 0;; ++i)
        {
            auto event = i % 2 ? second : first;
            CHECK(WaitForSingleObject(event, 2000) == WAIT_OBJECT_0);
            if (sent < count)
                feed(event);
            else
            {
                CHECK(speech->status(&pos) == S_OK);
                if (!pos.state)
                    break;
            }
        }
        // Submitted packets still belong to the mixer until they finish.
        CHECK(speech->flush() == S_OK);
        QueryPerformanceCounter(&now);
        CHECK(speech->status(&pos) == S_OK);
        double wall = double(now.QuadPart - begin.QuadPart) / hz.QuadPart;
        double mixed = pos.seconds - before.seconds;
        printf("R01.000: %.4fs wall, %.4fs mixed of %.4fs, %.4fs flushed\n", wall, mixed, double(count) / sourceRate,
               double(count) / sourceRate - mixed);
        CHECK(std::abs(wall - mixed) < .08);
        CHECK(std::abs(mixed - double(count) / sourceRate) < .0001);
        Sleep(100);
    }
    CloseHandle(first);
    CloseHandle(second);
    for (auto v : voices)
        v->Release();
    ear->Release();
    context->Release();
    engine->Release();
    CoUninitialize();
    puts("PASS local activation, 22 emitters, output, pause, completion, status, teardown");
}
// Feed actual client PCM to the portable mixer. Refill two alternating slots.
static void testCue(const char *path, unsigned rate)
{
    FILE *input = nullptr;
    CHECK(fopen_s(&input, path, "rb") == 0);
    std::vector<int16_t> samples(1000000);
    auto count = fread(samples.data(), sizeof(int16_t), samples.size(), input);
    CHECK(feof(input) && count > 8192);
    fclose(input);
    auto mix = [&](int chunk, int side = 0, bool room = false, float distance = 1.f, size_t block = 4096) {
        Mixer mixer(rate);
        auto &voice = mixer.voices[0];
        if (room)
            mixer.setRoom(.5f, .2f);
        if (side || room || distance != 1.f)
            voice.source = {{float(side) * 3, 0, distance}, {0, 0, -1}, {1, 1, 14, 14, .9f}, true, true};
        size_t pos = 0, out = 0;
        int marks[2]{}, queued = 0;
        order = 0;
        size_t frames = size_t((uint64_t(count) * rate + sourceRate - 1) / sourceRate);
        std::vector<float> pcm(2 * frames);
        while (out < frames)
        {
            while (pos < count && voice.pending() < 2)
            {
                size_t n = std::min<size_t>(block, count - pos);
                int slot = queued % 2;
                if (queued >= 2)
                    CHECK(marks[slot] == queued - 1);
                marks[slot] = 0;
                CHECK(voice.submit({samples.data() + pos, n, &marks[slot]}));
                pos += n;
                ++queued;
            }
            size_t n = std::min<size_t>(chunk, frames - out);
            mixer.render(pcm.data() + out * 2, n, finish);
            out += n;
        }
        CHECK(order == queued && voice.pending() == 0);
        CHECK(std::abs(voice.seconds() - double(count) / sourceRate) < 1.01 / rate);
        if (room)
        {
            pcm.resize(2 * frames + rate);
            mixer.render(pcm.data() + 2 * frames, rate / 2, finish);
        }
        double energy = 0;
        for (size_t i = 0; i < pcm.size(); i += 2)
        {
            if (!side && !room)
                CHECK(pcm[i] == pcm[i + 1]);
            energy += std::abs(pcm[i]);
        }
        CHECK(energy > 0);
        return pcm;
    };
    auto center = mix(256);
    CHECK(center == mix(197));
    CHECK(center == mix(173, 0, false, 1.f, 997));
    auto dry = mix(256, 0, false, 1.01f), wet = mix(256, 0, true, 1.01f), mid = mix(256, 0, false, 9.6f),
         edge = mix(256, 0, false, 18.2f);
    CHECK(wet == mix(197, 0, true, 1.01f));
    CHECK(!std::equal(dry.begin(), dry.end(), wet.begin()));
    auto left = mix(256, -1), right = mix(256, 1);
    for (size_t i = 0; i < left.size(); i += 2)
    {
        CHECK(left[i] == right[i + 1] && left[i + 1] == right[i]);
    }
    // Local audition file only. Uses the player's own cue.
    std::vector<float> demo;
    for (auto *clip : {&dry, &wet, &left, &right, &dry, &mid, &edge})
    {
        demo.insert(demo.end(), clip->begin(), clip->end());
        demo.resize(demo.size() + outputRate / 2);
    }
    if (rate == 44100)
    {
        puts("PASS 44100 Hz cue and timestamps");
        return;
    }
    FILE *wav = nullptr;
    CHECK(fopen_s(&wav, "build/cue-review.wav", "wb") == 0);
    auto tag = [&](const char *p) { CHECK(fwrite(p, 1, 4, wav) == 4); };
    auto word = [&](uint32_t n) { CHECK(fwrite(&n, 4, 1, wav) == 1); };
    uint32_t bytes = uint32_t(demo.size() * 4);
    tag("RIFF");
    word(50 + bytes);
    tag("WAVE");
    tag("fmt ");
    word(18);
    word(0x20003);
    word(outputRate);
    word(8 * outputRate);
    word(0x200008);
    uint16_t extra = 0;
    CHECK(fwrite(&extra, 2, 1, wav) == 1);
    tag("fact");
    word(4);
    word(uint32_t(demo.size() / 2));
    tag("data");
    word(bytes);
    CHECK(fwrite(demo.data(), 1, bytes, wav) == bytes);
    CHECK(fclose(wav) == 0);
    printf("PASS game cue, %zu mono samples, identical stereo across render sizes\n", count);
}
static void benchmark(int rate)
{
    for (int count : {0, 1, 11})
    {
        Mixer m(rate);
        m.setRoom(.5f, .2f);
        float page[960];
        LARGE_INTEGER hz, begin, end;
        QueryPerformanceFrequency(&hz);
        QueryPerformanceCounter(&begin);
        double checksum = 0;
        for (int j = 0; j < 1000; ++j)
        {
            for (int i = 0; i < count; ++i)
            {
                auto &v = m.voices[i];
                v.source.spatial = i != 0;
                v.source.position = {float(i), 0, 2};
                while (v.pending() < 2)
                    CHECK(v.submit({signal.data(), 4096, nullptr}));
            }
            m.render(page, rate / 100, nullptr);
            checksum += std::abs(page[8]);
        }
        QueryPerformanceCounter(&end);
        CHECK(count == 0 || checksum > 0);
        printf("%d Hz %2d voices: %.3f%% one core (10 s offline)\n", rate, count,
               10. * double(end.QuadPart - begin.QuadPart) / hz.QuadPart);
    }
}
static void testSurround(unsigned rate)
{
    CHECK(!requestSurround.load());
    CHECK(surroundMask(2, 3) == 0 && surroundMask(6, 0) == 0);
    CHECK(surroundMask(6, 0x3f) == 0x3f && surroundMask(6, 0x60f) == 0x60f);
    CHECK(surroundMask(8, 0x63f) == 0x60f);
    auto measure = [&](Vec position, bool spatial, Vec forward = {0,0,1}, float frequency = 1000.f) {
        Mixer m(rate);
        m.setRoom(0, 0);
        m.listener.forward = forward;
        auto &v = m.voices[0];
        v.source.spatial = spatial;
        v.source.position = position;
        int16_t cue[2048];
        for (int i=0; i<2048; ++i)
            cue[i] = int16_t(16000 * std::sin(6.283185307 * frequency * i / sourceRate));
        CHECK(v.submit({cue, 2048, nullptr}));
        float samples[6*2048];
        m.render(samples, 2048, nullptr, true);
        std::array<double, 6> power{};
        for (int i=512; i<2048; ++i)
            for (int j=0; j<6; ++j)
            {
                float x = samples[i*6+j];
                CHECK(std::isfinite(x) && std::abs(x)<=1);
                power[j] += x*x;
            }
        return power;
    };
    // Compare channel energy for centered narration in both output layouts.
    auto narrationPower = [&](float level, bool surround) {
        Mixer m(rate);
        m.setRoom(0, 0);
        auto &v = m.voices[0];
        v.source.spatial = false;
        v.source.model.gain = level;
        int16_t cue[2048];
        for (int i = 0; i < 2048; ++i)
            cue[i] = int16_t(16000 * std::sin(6.283185307 * 1000 * i / sourceRate));
        CHECK(v.submit({cue, 2048, nullptr}));
        float samples[6 * 2048]{};
        m.render(samples, 2048, nullptr, surround);
        double power = 0;
        for (float x : samples)
            power += x * x;
        return power;
    };
    for (bool surround : {false, true})
    {
        double full = narrationPower(1.f, surround);
        CHECK(full > 1 && narrationPower(0.f, surround) == 0);
        CHECK(std::abs(narrationPower(.25f, surround) / full - .0625) < .0001);
    }
    auto voice = measure({20,0,-20},false);
    CHECK(voice[2]>1 && voice[0]+voice[1]+voice[3]+voice[4]+voice[5]==0);
    auto front = measure({0,0,20},true);
    CHECK(front[2]>1 && front[0]+front[1]+front[4]+front[5]<1.e-6);
    auto left = measure({-10,0,17.32f},true);
    auto right = measure({10,0,17.32f},true);
    CHECK(left[0]>1 && left[1]==0 && right[1]>1 && right[0]==0);
    auto rear = measure({0,0,-20},true);
    CHECK(rear[4]>1 && std::abs(rear[4]-rear[5])<.001 && rear[2]<.001);
    auto rl = measure({-20,0,-7},true);
    auto rr = measure({20,0,-7},true);
    CHECK(rl[4]>100*rl[5] && rr[5]>100*rr[4]);
    auto turned = measure({0,0,20}, true, {0,0,-1});
    CHECK(turned[4]>1 && turned[5]>1 && turned[2]<.001);
    auto bass = measure({0,0,20}, true, {0,0,1}, 50);
    CHECK(bass[3]>.01 && bass[3]>1000*front[3]);
    Mixer m(rate);
    auto &v = m.voices[0];
    int token=0;
    CHECK(v.submit({signal.data(),4096,&token}));
    float block[6*256]{};
    m.render(block,256,finish);
    m.render(block,256,finish,true);
    m.render(block,256,finish);
    CHECK(std::abs(v.seconds()-768./rate)<1.e-8 && !token);
    while(v.pending()) m.render(block,256,finish,true);
    CHECK(token);
    m.connected=false;
    std::fill_n(block,6*256,1.f);
    m.render(block,256,finish,true);
    for(float x:block) CHECK(x==0);
    printf("PASS %u Hz 5.1 routing, rotation, LFE, layout change and silence\n",rate);
}
int main(int argc, char **argv)
{
    for (size_t i = 0; i < signal.size(); ++i)
        signal[i] = int16_t(1200 * std::sin(i * 0.12) * std::sin(i * 3.14159265 / 4096));
    testMixer();
    testRefill();
    testSurround(44100);
    testSurround(48000);
    if (argc == 2 && !strcmp(argv[1], "--bench"))
    {
        benchmark(44100);
        benchmark(48000);
    }
    if (argc == 3 && !strcmp(argv[1], "--cue"))
    {
        testCue(argv[2], 44100);
        testCue(argv[2], 48000);
    }
    if (argc >= 2 && !strcmp(argv[1], "--device"))
        testDevice(argc == 3 ? argv[2] : nullptr);
}
