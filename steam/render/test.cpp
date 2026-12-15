#include "gpu.h"
#include <filesystem>
#include <fstream>
#include <cstdio>
using namespace native;
void softwarePresentationTest()
{
    Gpu gpu;
    gpu.allowMSAA = gpu.anisotropic = true;
    gpu.init(nullptr, 3840, 2160, true);
    require(gpu.software && gpu.samples == 1 && !gpu.allowMSAA && !gpu.anisotropic &&
            !gpu.anisoRepeat && !gpu.anisoClamp, "software hardware-only settings");
    require(gpu.sceneW == 1920 && gpu.sceneH == 1080 && gpu.scaledScene && gpu.width == 3840 &&
            gpu.height == 2160, "4K software world budget");
    gpu.clientW = 3840;
    gpu.clientH = 2160;
    gpu.draw({0, 0, 1067, 600});
    // With a black world, sparse overlays must produce exactly the same
    // output as a complete UI pass, including fractional bilinear edges.
    const unsigned w = 1067, h = 600;
    std::vector<Pixel> hud(w * h);
    for (auto i : {0u, w * h - 1, w * 297 + 553, w * 297 + 554, w * h})
    {
        std::fill(hud.begin(), hud.end(), 0);
        if (i < hud.size())
            hud[i] = 0x80503010;
        gpu.compose(hud.data(), w, h, true);
        auto sparse = gpu.readback();
        gpu.compose(hud.data(), w, h, false);
        require(sparse == gpu.readback(), "sparse UI edges or stale cursor");
    }
    // New room draws must restore the full viewport after a clipped overlay.
    Image image;
    image.w = image.h = 16;
    image.indices.assign(256, 1);
    image.palette[1] = 0x336699;
    gpu.upload(0, image);
    Vertex quad[] = {{0, 0, .5f, 1, ~0u, 0, 0, 0}, {800, 0, .5f, 1, ~0u, 0, 1, 0},
                     {800, 600, .5f, 1, ~0u, 0, 1, 1}, {0, 600, .5f, 1, ~0u, 0, 0, 1}};
    gpu.triangles(quad, 4, 0);
    gpu.draw({0, 0, 800, 600});
    gpu.compose(nullptr, 0, 0, true);
    auto frame = gpu.readback();
    auto line = frame.data() + 1080 * 3840;
    require(line[400] == 0xff000000 && line[500] == 0xff336699 &&
            line[3340] == 0xff336699 && line[3440] == 0xff000000, "scaled 4:3 world matte");
    puts("4K WARP scene, overlay edges, cursor clearing and matte passed");
}
void filterTest()
{
    Gpu gpu;
    gpu.init(nullptr, 1440, 810, true);
    require(!gpu.cubicMovies && !gpu.expandMovieRange, "WARP defaults");
    MovieFit movie{true, false};
    std::vector<Pixel> frame(800 * 600), film(720 * 480);
    for (unsigned y = MovieFit::top; y < MovieFit::top + MovieFit::lines; y++)
    {
        auto row = film.data() + 720 * y;
        std::fill_n(row, 360, 0xff101010);
        std::fill_n(row + 360, 360, 0xffebebeb);
    }
    std::fill_n(frame.data() + 800 * 550, 800 * 20, 0xff101010);
    for (bool cubic : {false, true})
        for (bool expand : {false, true})
        {
            gpu.cubicMovies = cubic;
            gpu.expandMovieRange = expand;
            gpu.compose(frame.data(), 800, 600, false, &movie, film.data());
            auto output = gpu.readback();
            auto row = output.data() + 405 * 1440;
            require(row[0] == (expand ? 0xff000000 : 0xff101010) && row[1439] == (expand ? 0xffffffff : 0xffebebeb),
                    "FMV levels");
            require(row[718] == row[0] && row[721] == row[1439], "FMV anti-ringing");
            // Quarter pixel across a step. Catmull-Rom gives 13/64, bilinear gives 1/4.
            float weight = cubic ? 13.f / 64.f : 0.25f;
            int expected = int(0.5f + (expand ? 255 * weight : 16 + 219 * weight));
            require(std::abs(int(row[719] & 255) - expected) <= 1, "FMV interpolation");
            require(output[756 * 1440 + 720] == 0xff101010, "caption range");
        }
    puts("FMV bicubic weights, anti-ringing, optional levels and linear fallback passed");
}
void movieTest(unsigned width, unsigned height, unsigned left, unsigned top)
{
    Gpu gpu;
    gpu.init(nullptr, width, height, true);
    gpu.cubicMovies = true;
    std::vector<Pixel> frame(800 * 600), film(720 * 480);
    constexpr Pixel picture = 0xff40a250, caption = 0xfff1f3e8;
    for (unsigned y = MovieFit::top; y < MovieFit::top + MovieFit::lines; y++)
        std::fill_n(film.data() + y * 720, 720, picture);
    MovieFit movie{true, false};

    require(!movie.full, "unexpected full frame");
    gpu.compose(frame.data(), 800, 600, false, &movie, film.data());
    auto pixels = gpu.readback();
    for (unsigned y = 0; y < height; y++)
        for (unsigned x = 0; x < width; x++)
        {
            const bool inside = x >= left && x < width - left && y >= top && y < height - top;
            require(pixels[y * width + x] == (inside ? picture : 0xff000000), "FMV fit and edges");
        }
    std::vector<Pixel> strip(640 * 80);
    for (int y = 10; y < 70; ++y)
        std::fill_n(strip.data() + y * 640 + 30, 580, caption);
    gpu.compose(frame.data(), 800, 600, false, &movie, film.data(), false, nullptr, false, false, false, strip.data());
    auto text = gpu.readback();
    for (int x : {-288, 288})
        for (int y : {412, 467})
            require(text[(height*y/480)*width + width/2 + x*int(height)/480] == caption, "640 caption fit");
    require(text[(height*405/480)*width + width/2] != caption, "caption top");
    if (width == 1600)
    {
        std::fill_n(frame.data() + 800 * 550, 800 * 20, caption);
        gpu.compose(frame.data(), 800, 600, false, &movie, film.data());
        require(gpu.readback()[840 * width + 800] == caption, "caption missing");
        frame[800 * 459 + 400] = caption;
        gpu.compose(frame.data(), 800, 600, false, &movie, film.data());
        require(gpu.readback()[450 * 1600 + 10] == picture, "FMV framing changed in clip");
        movie.full = true; // Tutorial always uses the full frame.
        gpu.compose(frame.data(), 800, 600, false, &movie, film.data());
        auto full = gpu.readback();
        require(full[450 * width + 199] == 0xff000000 && full[450 * width + 200] == picture, "full-frame fit");
        movie.active = false;
        gpu.compose(frame.data(), 800, 600, false, &movie, film.data());
        require(gpu.readback()[450 * width + 210] == 0xff000000, "restore menus");
    }
}
void panelTest(unsigned width)
{
    Gpu g;
    g.init(nullptr, width, 900, true);
    auto screen = Screen::forMonitor(width, 900, 600);
    auto w = screen.w;
    g.draw({0, 0, float(w), 600});
    std::vector<Pixel> canvas(w * 600);
    for (auto sampler : {g.clamp.Get(), g.repeat.Get()})
    {
        D3D11_SAMPLER_DESC settings{};
        sampler->GetDesc(&settings);
        require(settings.Filter == D3D11_FILTER_MIN_MAG_MIP_LINEAR && settings.MaxLOD > 1, "trilinear sampler");
    }
    for (unsigned step : {12u, 66u, 120u, 180u, 120u, 66u, 12u})
    {
        std::fill(canvas.begin(), canvas.end(), 0);
        for (unsigned y = 180; y < 420; ++y)
        {
            auto line = canvas.data() + w * y;
            std::fill_n(line, step, 0xff115577);
            std::fill_n(line + w - step, step, 0xff775511);
        }
        for (unsigned y = 0; y < 80; ++y)
            std::fill_n(canvas.data() + y * w + screen.center(520), 520, 0xff778899);
        g.compose(canvas.data(), w, 600, true, nullptr, nullptr, true);
        auto output = g.readback();
        auto line = output.data() + 450 * width;
        auto top = output.data() + 50 * width;
        // Half-texel transitions at one edge may affect one sample.
        require(line[0] == 0xff115577 && line[width - 1] == 0xff775511 && line[step * 3 / 2 - 2] == 0xff115577 &&
                    line[step * 3 / 2 + 1] != 0xff115577 && line[width - step * 3 / 2 + 1] == 0xff775511 &&
                    line[width - step * 3 / 2 - 2] != 0xff775511,
                "animated edge widths");
        // Fractional scale and odd canvas widths can put an edge between samples.
        unsigned left = width, right = 0;
        for (unsigned x = 0; x < width; ++x)
            if ((top[x] & 255) >= 77)
            {
                left = std::min(left, x);
                right = x;
            }
        require(std::abs(int(right - left + 1) - 780) <= 1 && std::abs(int(left + right + 1) - int(width)) <= 2,
                "centered top menu size");
    }
    printf("uniform panel sweep %ux900 passed\n", width);
}
static void dictionaryTest()
{
    // 9-bit codes, least significant bit first. Exercise dictionary reset,
    // the self-referential next code and invalid streams.
    auto packet = [](std::initializer_list<unsigned> codes) {
        Bytes bytes((9 * codes.size() + 7) / 8);
        size_t bit = 0;
        for (unsigned code : codes)
            for (unsigned j = 0; j < 9; ++j, ++bit)
                bytes[bit / 8] |= uint8_t(((code >> j) & 1) << (bit % 8));
        return bytes;
    };
    auto valid = packet({256, 65, 258, 256, 66, 257});
    require(expand(valid.data(), valid.size(), 4) == Bytes{65, 65, 65, 66}, "dictionary reset");
    for (auto bad : {packet({256, 258, 257}), packet({65, 260, 257}), packet({65, 66}), packet({65, 258, 257})})
    {
        try { expand(bad.data(), bad.size(), 2); }
        catch (const std::runtime_error &) { continue; }
        throw std::runtime_error("invalid dictionary stream accepted");
    }
}
// Walk every H2O packet in the retail animated texture archives. The
// palette can change independently of the pixel indices during playback.
struct AnimationInventory
{
    unsigned clips = 0, frames = 0, changes = 0, masked = 0, maskedFrames = 0;
    Image sheep;
    void check(const Map &map, std::filesystem::path path)
    {
        std::ifstream f(path.replace_extension(".ATM"), std::ios::binary);
        if (!f) return;
        Map archive;
        archive.data = Bytes(std::istreambuf_iterator<char>(f), {});
        auto &data = archive.data;
        auto read = [&](size_t i) { return archive.read(i); };
        require(read(0) == data.size(), "ATM size");
        for (unsigned j = 0; j < read(4); ++j)
        {
            size_t record = read(8) + j * 464;
            auto slot = read(record + 44);
            auto image = map.texture(slot);
            require(image.keyed == bool(read(record + 20) & 1), "MAP/ATM flags");
            auto start = read(record + 56);
            require(read(start) == 0x024f3248, "H2O animation");
            ++clips;
            masked += image.keyed;
            size_t pos = start + 64;
            for (unsigned frame = 0; frame < read(start + 12); ++frame)
            {
                unsigned header = read(pos), flags = header >> 24;
                pos += 4;
                size_t end = pos + (header & 0xffffff);
                require(end <= data.size(), "H2O packet");
                if (flags & 64) pos += 4 + read(pos);
                if (flags & 1)
                {
                    ++changes;
                    size_t limit = pos + 4 + read(pos);
                    require(limit <= end && pos + 6 <= limit, "palette packet");
                    unsigned runs = read(pos + 4) & 65535;
                    pos += 6;
                    for (unsigned k = 0; k < runs; ++k)
                    {
                        require(pos + 2 <= limit, "palette run");
                        unsigned first = data[pos++], n = data[pos++];
                        if (!n) n = 256;
                        require(first + n <= 256 && pos + 3*n <= limit, "palette bounds");
                        for (unsigned i = 0; i < n; ++i, pos += 3)
                            image.palette[first+i] = (Pixel(data[pos]) << 18) |
                                (Pixel(data[pos+1]) << 10) | (Pixel(data[pos+2]) << 2);
                    }
                }
                pos = end;
                ++frames;
                maskedFrames += image.keyed;
                // Probe all possible indices, including entries unused by the first frame.
                Image probe;
                probe.keyed = image.keyed;
                probe.palette = image.palette;
                for (unsigned i = 0; i < 256; ++i) probe.indices.push_back(uint8_t(i));
                auto pixels = probe.rgba();
                unsigned holes = 0;
                for (unsigned i = 0; i < 256; ++i)
                {
                    bool hole = image.keyed && image.palette[i] == 0xfc00fc;
                    require(pixels[i] == (hole ? 0 : (image.palette[i] | 0xff000000)), "animated transparency");
                    holes += hole;
                }
                require(!image.keyed || holes, "missing animation key");
            }
            if (path.stem() == "R06" && slot == 127) sheep = image;
        }
    }
};
int main(int argc, char **argv)
try
{
    require(argc >= 2, "DATA path");
    dictionaryTest();
    Map map;
    AnimationInventory animations;
    unsigned rooms = 0, total = 0, decoded = 0;
    for (auto &dir : std::filesystem::directory_iterator(argv[1]))
    {
        auto path = dir.path() / (dir.path().filename().string() + ".MAP");
        std::ifstream f(path, std::ios::binary);
        if (!f)
            continue;
        map.load(Bytes(std::istreambuf_iterator<char>(f), {}));
        for (unsigned i = 0; i < map.records; i++)
        {
            map.decode(i);
            ++decoded;
        }
        animations.check(map, path);
        total += map.slots;
        ++rooms;
    }
    printf("%u animations %u frames %u palette packets %u masked clips %u masked frames\n",
           animations.clips, animations.frames, animations.changes, animations.masked, animations.maskedFrames);
    require(animations.clips == 41 && animations.frames == 2381 && animations.changes == 177 &&
            animations.masked == 17 && animations.maskedFrames == 947, "animation inventory");
    printf("%u rooms %u slots %u decoded\n", rooms, total, decoded);
    require(rooms == 31 && total == 3575 && decoded == 10629, "inventory");
    std::ifstream f(std::filesystem::path(argv[1]) / "R01/R01.MAP", std::ios::binary);
    map.load(Bytes(std::istreambuf_iterator<char>(f), {}));
    Gpu gpu;
    gpu.init(nullptr, 1600, 900, argc > 2);
    printf("feature %x, %ux MSAA\n", gpu.level, gpu.samples);
    if (!gpu.software)
    {
        D3D11_SAMPLER_DESC sampler{};
        gpu.anisoRepeat->GetDesc(&sampler);
        require(sampler.Filter == D3D11_FILTER_ANISOTROPIC && sampler.MaxAnisotropy == 8 &&
                gpu.sceneW == gpu.width && gpu.sceneH == gpu.height, "native hardware rendering");
    }
    for (unsigned j = 0; j < map.slots; j++)
    {
        gpu.upload(j, map.texture(j));
        float x = float(j % 12) * 132, y = float(j / 12) * 90;
        Vertex quad[] = {{x, y, .5f, 1, ~0u, 0, 0, 0},
                         {x + 130, y, .5f, 1, ~0u, 0, 1, 0},
                         {x + 130, y + 88, .5f, 1, ~0u, 0, 1, 1},
                         {x, y + 88, .5f, 1, ~0u, 0, 0, 1}};
        gpu.triangles(quad, 4, j);
    }
    gpu.draw({0, 0, 1600, 900});
    gpu.compose(nullptr, 0, 0, true);
    auto pixels = gpu.readback();
    require(std::count_if(pixels.begin(), pixels.end(), [](Pixel c) { return (c & 0xffffff) != 0; }) > 500000,
            "scene readback");
    // Change gamma without drawing a new room. The existing frame must
    // brighten just like the menus and movie plane, exactly once.
    gpu.gammaPower = .5f;
    gpu.compose(nullptr, 0, 0, true);
    auto brighter = gpu.readback();
    unsigned midtones = 0;
    for (size_t i = 0; i < pixels.size(); i += 13)
    {
        auto value = pixels[i] & 255;
        if (value < 16 || value > 220)
            continue;
        require(std::abs(int(brighter[i] & 255) - int(std::lround(std::sqrt(value / 255.f) * 255))) <= 1, "room gamma");
        ++midtones;
    }
    require(midtones > 500, "room midtones");
    std::vector<Pixel> plane(800 * 600, 0xff404040u), movieFrame(720 * 480, 0xff404040u);
    MovieFit clip{true, false};
    for (bool movie : {false, true})
    {
        if (movie)
            std::fill(plane.begin(), plane.end(), 0);
        gpu.compose(plane.data(), 800, 600, false, movie ? &clip : nullptr, movie ? movieFrame.data() : nullptr);
        auto output = gpu.readback();
        require(std::abs(int(output[450 * 1600 + 800] & 255) - 128) <= 1, "interface or movie gamma");
        if (!movie)
            require(output[450 * 1600] == 0xff000000, "preserve black side matte");
    }
    gpu.gammaPower = 1;
    gpu.compose(nullptr, 0, 0, true);
    require(gpu.readback() == pixels, "neutral gamma matches original pixels");
    puts("whole frame gamma on room, interface, movie and neutral reset passed");
    std::ofstream rgb("build/test.ppm", std::ios::binary);
    rgb << "P6\n1600 900\n255\n";
    for (auto c : pixels)
        rgb.write((char *)&c, 3);
    std::vector<Pixel> hud(800 * 600, 0xff167ccb);
    auto result = pixels;
    std::fill(hud.begin(), hud.end(), 0x80202020u);
    gpu.compose(hud.data(), 800, 600, true);
    result = gpu.readback();
    auto samplePixel = 450 * 1600 + 800;
    for (int shift : {0, 8, 16})
    {
        int expected = 32 + int((pixels[samplePixel] >> shift) & 255) * 127 / 255;
        require(std::abs(int((result[samplePixel] >> shift) & 255) - expected) <= 1, "world alpha");
    }
    puts("R01 textures, proportional overlay and premultiplied alpha passed");
    Image im{};
    im.w = im.h = 16;
    im.indices.resize(256, 1);
    im.palette[1] = 0x112233;
    im.palette[2] = 0x449966;
    gpu.stream.clear();
    gpu.batches.clear();
    Vertex q[] = {{0, 0, .5f, 1, ~0u, 0, 0, 0},
                  {1600, 0, .5f, 1, ~0u, 0, 1, 0},
                  {1600, 900, .5f, 1, ~0u, 0, 1, 1},
                  {0, 900, .5f, 1, ~0u, 0, 0, 1}};
    gpu.upload(0, im);

    auto verify = [&](Pixel expected) {
        gpu.triangles(q, 4, 0);
        gpu.draw({0, 0, 1600, 900});
        gpu.compose(nullptr, 0, 0, true);
        require(gpu.readback()[450 * 1600 + 800] == (expected | 0xff000000u), "animated color");
    };
    verify(0x112233);
    im.indices.assign(256, 2);
    gpu.refresh(0, im);
    verify(0x449966);
    im.palette[2] = 0x774435;
    gpu.refresh(0, im);
    verify(0x774435);
    puts("animated indices + palette passed");
    // Magnify a texel boundary. Point sampling must return the original
    // palette entries even if an old profile still requested anisotropy.
    for (unsigned i = 0; i < im.indices.size(); ++i)
        im.indices[i] = i % 16 < 8 ? 1 : 2;
    gpu.trilinear = false;
    gpu.anisotropic = true;
    for (bool cutout : {false, true})
    {
        im.keyed = cutout;
        gpu.upload(0, im);
        gpu.triangles(q, 4, 0);
        gpu.draw({0, 0, 1600, 900});
        gpu.compose(nullptr, 0, 0, true);
        auto edge = gpu.readback();
        require(edge[450 * 1600 + 775] == 0xff112233 && edge[450 * 1600 + 825] == 0xff774435,
                "nearest-neighbor texture edge");
    }
    puts("nearest-neighbor repeat and cutout edges passed");
    // Reproduce the lab palette change on the live texture, including
    // mip generation and both point and filtered sampling.
    auto &animal = animations.sheep;
    require(animal.keyed && animal.palette[0] == 0xfc00fc, "lab palette");
    auto original = animal;
    original.palette[0] = 0xff00ff;
    gpu.upload(0, original);
    gpu.refresh(0, animal);
    for (bool filtered : {false, true})
    {
        gpu.trilinear = filtered;
        gpu.triangles(q, 4, 0);
        gpu.draw({0, 0, 1600, 900});
        gpu.compose(nullptr, 0, 0, true);
        auto frame = gpu.readback();
        require(frame[30*1600+40] == 0xff000000 && (frame[180*1600+500] & 0xffffff),
                "lab animated material lost mask or foreground");
    }
    puts("lab animated mask and foreground passed");
    Image key;
    key.keyed = true;
    key.indices = {0, 95, 3};
    key.palette[0] = 0xabcdef;
    key.palette[95] = 0xff00ff;
    require(key.rgba() == std::vector<Pixel>{0xffabcdef, 0, 0xff000000}, "palette key by color");
    key.indices = {0, 1, 2, 3};
    key.palette[0] = 0x55fc00fc;
    key.palette[1] = 0xf700f7;
    key.palette[2] = 0xff08ff;
    key.palette[3] = 0x00ff00;
    require(key.rgba() == std::vector<Pixel>{0, 0xfff700f7, 0xffff08ff, 0xff00ff00}, "preserve adjacent colors");
    key.keyed = false;
    require(key.rgba()[0] == 0xfffc00fc, "opaque magenta");
    softwarePresentationTest();
    filterTest();
    for (unsigned w : {1200u, 1600u, 2100u})
        panelTest(w);
    movieTest(1600, 900, 0, 0);
    movieTest(1280, 960, 0, 120);
    movieTest(2100, 900, 250, 0);
    puts("FMV 16:9, 4:3, 21:9, captions, matte and menu restore passed");
    return 0;
}
catch (HRESULT hr)
{
    printf("HRESULT %08lx\n", hr);
    return 1;
}
catch (std::exception &e)
{
    puts(e.what());
    return 1;
}
