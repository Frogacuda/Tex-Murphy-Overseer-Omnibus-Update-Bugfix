// Exercise the x86 adapter with in-memory client records and a real MAP handle.
#include "game.cpp"
#include "startup.h"
#include <filesystem>
#include <fstream>
void slideTest(const std::filesystem::path &data)
{
    std::ifstream graphics(data.parent_path() / "GRAPHIC8.LS", std::ios::binary);
    require(bool(graphics), "high resolution graphics archive");
    Display d;
    d.gpu.init(nullptr, 1920, 1080, true);
    auto screen = Screen::forMonitor(1920, 1080, 600);
    d.w = screen.w;
    d.h = screen.h;
    require(d.w == 1067 && d.h == 600, "native logical dimensions");
    for (bool right : {false, true})
    {
        graphics.seekg(right ? 385862 : 569872);
        char header[10]{};
        graphics.read(header, sizeof(header));
        require(!memcmp(header, "GIF8", 4), "native panel header");
        int width = at<unsigned short>(header, 6), height = at<unsigned short>(header, 8);
        require(width == 400 && height == 600, "high resolution panel dimensions");
        for (unsigned visible : {20u, 200u, 400u, 200u, 20u})
        {
            d.layer.assign(d.w * d.h, 0);
            for (unsigned y = 0; y < d.h; ++y)
                std::fill_n(d.layer.data() + d.w * y + (right ? d.w - visible : 0), visible, 0x117733);
            d.composite();
            auto pixels = d.gpu.readback();
            auto line = pixels.data() + 540 * 1920;
            auto pixel = [&](int x) { return line[right ? 1919 - x : x]; };
            int edge = int(visible * 1080.f / d.h);
            require(pixel(0) == 0xff337711 && pixel(edge - 2) == 0xff337711 && pixel(edge + 2) == 0xff000000,
                    "slide extent");
            if (visible == 20)
                require(pixel(241) == 0xff000000, "duplicate at 4:3 boundary");
        }
    }
    // A travel line crosses the destination preview and extends onto
    // the held picture. Transparent space must preserve both layers.
    d.held.assign(720*480,0xff221133);
    d.heldFit={true,false};
    unsigned char voice[40]{};
    auto position=[&](int x,int y,int width,int height){
        at<int>(voice,0x14)=x; at<int>(voice,0x18)=y;
        at<int>(voice,0x1c)=x+width-1; at<int>(voice,0x20)=y+height-1;
        require(d.narration.begin(voice,d.w,d.h),"caption geometry");
    };
    position(208,500,580,100);
    require(d.narration.docked,"bottom voice alignment");
    d.narration.ink.assign(640*80,0);
    for (int y=10;y<20;++y)
        std::fill_n(d.narration.ink.data()+640*y+40,560,0xff00ff00);
    auto travel=[&]{
        d.layer.assign(d.w*d.h,transparent);
        for (unsigned y=0;y<d.h;++y)
            std::fill_n(d.layer.data()+d.w*y,400,0x117733);
        d.composite();
        return d.gpu.readback();
    };
    auto pixels=travel();
    require(pixels[930*1920+500]==0xff00ff00 && pixels[930*1920+1000]==0xff00ff00 &&
            pixels[990*1920+500]==0xff337711 && pixels[990*1920+1000]==0xff221133,
            "travel narration over panel and still");
    d.narration.clear();
    pixels=travel();
    require(pixels[930*1920+500]==0xff337711 && pixels[930*1920+1000]==0xff221133,
            "travel narration removal");
    puts("Travel voice over panel and held movie passed");
    d.held.clear();
    d.menu=true;
    d.backdrop.assign(640*480,0xff441133);
    for (auto box : {RECT{163,380,743,460}, RECT{273,5,793,110}, RECT{0,524,1067,600}})
    {
        position(box.left,box.top,box.right-box.left,box.bottom-box.top);
        require(!d.narration.docked,"positioned speech window");
        std::vector<Pixel> page(d.w*d.h,0x114488);
        int x=box.left+8,y=box.top+6;
        d.narration.line([&](int j){return page.data()+j*d.w;},[&]{
            for (int j=y;j<y+10;++j) std::fill_n(page.data()+j*d.w+x,90,0xff00);
        },x,y);
        require(page==std::vector<Pixel>(d.w*d.h,0x114488),"speech paint preserves artwork");
        auto render=[&]{
            d.layer.assign(d.w*d.h,transparent);
            d.composite();
            return d.gpu.readback();
        };
        auto output=render();
        int cx=std::max(20,x+32), cy=y+5;
        auto sample=[&](int a,int b){return output[(b*1080/600)*1920+a*1920/d.w];};
        require(sample(cx,cy)==0xff00ff00 && sample(box.left+200,cy)==0xff441133,
                "transparent speech above title artwork");
        require(d.narration.remove(voice),"speech clear");
        output=render();
        require(sample(cx,cy)!=0xff00ff00,"no stale speech");
    }
    puts("Research, room and full-width speech windows passed");
    puts("GRAPHIC8 panels and single widescreen surface passed");
}
void profileTest()
{
    wchar_t dir[MAX_PATH]{}, tmp[MAX_PATH]{};
    require(GetTempPathW(MAX_PATH, dir) && GetTempFileNameW(dir, L"ovt", 0, tmp) &&
            DeleteFileW(tmp) && CreateDirectoryW(tmp, nullptr), "isolated profile");
    const std::wstring root(tmp);
    auto legacy = root + L"\\Tex.ini", checker = root + L"\\Sentry.ini", old = root + L"\\Overseer-Presentation.ini";
    std::ofstream(std::filesystem::path(legacy)) << "[SYSTEM]\nMasterVolume=77\n[MIDI]\nVolume=62\n";
    std::ofstream(std::filesystem::path(checker)) << "[Sentry]\nCheckerLevel=2\n";
    std::ofstream(std::filesystem::path(old)) << "[Presentation]\nGamma=113\n[Audio]\nMIDI=Test port\n";
    auto file = settings::prepare(root, root);
    require(!file.empty() && SetEnvironmentVariableW(L"LOCALAPPDATA", tmp) && settings::path() == file, "profile path");
    {
        using namespace controls;
        unsigned char owner[128]{};
        owner[0x4c]='T';
        Editor e;
        e.begin(owner);
        require(!e.draft.modern, "classic by default");
        e.exchange(owner);
        require(owner[0x4c]=='W', "modern forward");
        require(owner[0x4c + toggleRow]==VK_SPACE, "Modern movement toggle default");
        owner[0x4c + toggleRow]='V';
        owner[0x4c]='B';
        e.exchange(owner);
        require(owner[0x4c]=='T', "independent classic key");
        e.exchange(owner);
        e.finish(owner,false);
        auto saved=read(file.c_str());
        require(saved.keys[movementToggle]=='V' && saved.keys[toggleRow]=='C', "toggle remap preserves caption");
        require(saved.modern && saved.keys[0]=='B' && owner[0x4c]=='T',"save separate layouts");
        e.begin(owner);
        e.exchange(owner);
        e.finish(owner,true);
        require(current().modern && read(file.c_str()).modern,"cancel scheme");
        current()=Layout{};
        auto keys=defaults;
        keys[9]=VK_LEFT;
        arrows(keys,[](int){return true;});
        require(keys[0]==VK_UP && keys[1]==VK_DOWN && keys[7]=='A' && keys[8]==VK_RIGHT,"arrow precedence");
        for(unsigned ms : {8u,16u,33u,100u})
        {
            alignas(float) unsigned char scene[0x980]{};
            Motion m;
            const float floorY=ms==8 ? -10.f : ms==33 ? 12.f : 0.f;
            at<float>(scene,0x940)=floorY;
            at<float>(scene,0x92c)=at<float>(scene,0x944)=floorY+6;
            at<float>(scene,0x93c)=floorY+8;
            at<float>(scene,0x978)=10;
            for(int i=0;i<2;++i)
            {
                for(unsigned elapsed=0;elapsed<700;elapsed+=ms)
                {
                    m.height(scene,ms,elapsed<400,false);
                    at<float>(scene,0x92c)+=at<float>(scene,0x964)*ms*.001f;
                    at<float>(scene,0x964)=0;
                }
                require(std::abs(at<float>(scene,0x92c)-(floorY+(i?6.f:1.8f)))<.001f,"crouch target");
            }
            look(scene,ms,100,-50);
            require(std::abs(at<float>(scene,0x960)*ms*.001f+8.4f)<.001f &&
                    std::abs(at<float>(scene,0x95c)*ms*.001f-4.2f)<.001f,"relative look");
        }
        puts("Control schemes, arrow aliases, crouch and relative look passed");
    }
    char name[32]{};
    require(SettingsExist(nullptr, nullptr, 0) != HFILE_ERROR &&
            ProfileNumber("SYSTEM", "MasterVolume", 0, "C:\\Game\\TEX.INI") == 77 &&
            ProfileNumber("MIDI", "Volume", 0, "tex.ini") == 62 &&
            ProfileNumber("Sentry", "CheckerLevel", 0, "SENTRY.INI") == 2 &&
            GetPrivateProfileIntW(L"Presentation", L"Gamma", 0, file.c_str()) == 113 &&
            outputs::preference() == "Test port", "import legacy, checker and modern sections");
    require(ProfileWrite("SYSTEM", "MasterVolume", "40", "Tex.ini") && outputs::save("Other port") &&
            settings::prepare(root, root) == file &&
            ProfileString("SYSTEM", "MasterVolume", "", name, sizeof name, "Tex.ini") == 2 &&
            !strcmp(name, "40") && outputs::preference() == "Other port" &&
            GetPrivateProfileIntW(L"SYSTEM", L"MasterVolume", 0, legacy.c_str()) == 77, "restart preserves edits");
    for (const auto &p : {legacy, checker, old, file})
        require(DeleteFileW(p.c_str()), "remove test profile");
    require(settings::prepare(root, root) == file && SettingsExist(nullptr, nullptr, 0) == HFILE_ERROR,
            "empty profile uses factory settings");
    require(DeleteFileW(file.c_str()) && RemoveDirectoryW((root + L"\\Overseer").c_str()) &&
            RemoveDirectoryW(tmp), "remove profile fixture");
    puts("Profile migration, restart and factory defaults passed");
}
void preferenceTest()
{
    unsigned char settings[512]{};
    at<int>(settings, 0x101) = 100;
    at<int>(settings, 0x81) = 100;
    at<int>(settings, 0x21) = 1;
    require(midiLevel(settings) == 127, "effects mute isolated");
    at<int>(settings, 0x105) = 1;
    require(midiLevel(settings) == 0, "master mute");
    at<int>(settings, 0x105) = 0;
    at<int>(settings, 0x85) = 1;
    require(midiLevel(settings) == 0, "MIDI mute");
    at<int>(settings, 0x1d) = 90;
    at<int>(settings, 0x101) = 50;
    at<int>(settings, 0x2d) = 25;
    require(voiceLevel(settings) == .25f, "narration independent of effects and master");
    at<int>(settings, 0x2d) = 0;
    require(voiceLevel(settings) == 0.f, "silent narration");
    at<int>(settings, 0x2d) = 100;
    require(voiceLevel(settings) == 1.f, "full narration");
    MenuSettings m;
    wchar_t dir[MAX_PATH]{};
    require(GetTempPathW(MAX_PATH, dir) && GetTempFileNameW(dir, L"ovp", 0, m.file), "settings test path");
    m.load(Presentation::defaults(false));
    require(!m.saved.surround && !m.saved.classic && m.saved.mode == 2 && !m.saved.width && !m.saved.height && !m.saved.warp &&
                m.saved.trilinear && m.saved.aniso && m.saved.msaa,
            "fresh hardware profile");
    m.load(Presentation::defaults(true));
    Gpu gpu;
    gpu.allowMSAA = gpu.anisotropic = true;
    gpu.init(nullptr, 128, 128, true);
    Presentation{}.apply(gpu);
    require(!gpu.allowMSAA && !gpu.anisotropic && !gpu.anisoClamp && !gpu.anisoRepeat, "WARP hardware options");
    m.saved.apply(gpu);
    require(gpu.samples == 1 && gpu.software && m.saved.trilinear && !m.saved.cubic && !m.saved.expand,
            "software defaults");
    m.draft = {false, false, true, true};
    m.draft.surround = true;
    m.finish(false, gpu);
    require(!m.draft.surround && !m.draft.msaa && m.draft.trilinear && !gpu.expandMovieRange, "settings cancel");
    m.draft = {false, false, true, true};
    m.draft.surround = true;
    m.draft.gamma = 75;
    m.draft.classic = true;
    m.draft.mode = 0;
    m.draft.aniso = false;
    m.finish(true, gpu);
    require(!gpu.trilinear && gpu.cubicMovies && gpu.expandMovieRange, "settings apply");
    m.load(Presentation::defaults(true));
    require(m.saved.gamma == 75 && m.saved.classic && !m.saved.aniso && m.saved.mode == 0 && gpu.gammaPower < 1,
            "gamma and aspect persistence");
    require(m.saved.surround && !m.saved.msaa && !m.saved.trilinear && m.saved.cubic && m.saved.expand, "settings reload");
    m.draft = Presentation::defaults(true);
    m.finish(true, gpu);
    m.load(Presentation::defaults(true));
    require(!m.saved.surround && !m.saved.msaa && m.saved.trilinear && !m.saved.cubic && !m.saved.expand, "settings defaults");
    D3D11_SAMPLER_DESC desc;
    gpu.pointClamp->GetDesc(&desc);
    require(desc.Filter == D3D11_FILTER_MIN_MAG_MIP_POINT && desc.AddressU == D3D11_TEXTURE_ADDRESS_CLAMP,
            "point cutout");
    gpu.pointRepeat->GetDesc(&desc);
    require(desc.Filter == D3D11_FILTER_MIN_MAG_MIP_POINT && desc.AddressU == D3D11_TEXTURE_ADDRESS_WRAP, "point wrap");
    require(!gpu.anisotropic && gpu.samples == 1, "WARP after settings reload");
    gpu.clientW = 1920;
    gpu.clientH = 1080;
    auto view = gpu.output(800, 600);
    require(abs(view.x - 16) < 0.01 && abs(view.w - 96) < 0.01, "classic 4:3 side mattes");
    auto film = gpu.output(16, 9);
    require(abs(film.w - 128) < 0.01 && abs(film.h - 128) < 0.01, "cinematic display fit");
    outputs::Devices list = {{3, "External"}, {5, "Microsoft GS Wavetable Synth"}};
    require(outputs::choose(list, "External") == 0 && outputs::choose(list, "Removed") == 1 &&
                outputs::choose({}, "") == -1,
            "MIDI fallback");
    refreshMonitors();
    require(!monitors.empty() && !monitors.front().modes.empty(), "monitor modes");
    printf("settings, display fit, GPU filters, %zu screens, %zu MIDI outputs passed\n", monitors.size(),
           outputs::enumerate().size());
    require(DeleteFileW(m.file) != 0, "settings cleanup");
}
void sceneClockTest()
{
    using namespace scene_clock;
    std::array<Key, 2501> keys{};
    keys.back().seconds = 1;
    Data d{};
    d.count = int(keys.size());
    d.keys = keys.data();
    constexpr Tick start = 9876543210123456LL;
    for (unsigned length : {200000u, 100000u})
    {
        Track t{};
        t.data = &d;
        t.end = d.count;
        t.retime(length, start);
        t.play(-1, start);
        for (unsigned m = 0; m < length; ++m)
        {
            t.update(start + m * ms);
            require(t.frame == int(m * 2501 / length) && d.frame == t.frame, "patrol phase");
        }
        Tick span = length * ms;
        for (int i = 1; i <= d.count; ++i)
        {
            Tick boundary = start + span + (i * span + d.count - 1) / d.count;
            t.update(boundary - 1);
            require(t.frame == i - 1, "early key transition");
            t.update(boundary);
            require(t.frame == i % d.count, "missed key transition");
        }
        t.update(start + 27 * span + 1200 * ms);
        require(t.epoch == start + 27 * span && t.frame == int(1200 * 2501 / length), "loop remainder");
        for (int fps : {15, 30, 60, 120, 144, 240})
        {
            Track cycle{};
            cycle.end = d.count;
            cycle.data = &d;
            cycle.retime(length, start);
            cycle.play(-1, start);
            int ticks = fps * int(length / 1000);
            for (int i = 0; i <= ticks * 2; ++i)
            {
                const Tick elapsed = Tick(i) * 1000000000 / fps;
                cycle.update(start + elapsed);
                require(cycle.frame == int((elapsed % span) * d.count / span), "cadence-dependent phase");
            }
        }
    }
    d.count = 4;
    keys[1].seconds = 0.125f;
    keys[2].seconds = 0.75f;
    keys[3].seconds = 1;
    Track a{};
    a.end = d.count;
    a.data = &d;
    a.play(2, start);
    a.update(start + 749 * ms);
    require(a.frame == 1 && a.running, "authored hold");
    a.update(start + 750 * ms);
    require(a.frame == 2 && !a.running, "one-shot stop");
    a.retime(1000, start + 750 * ms);
    a.play(1, start + 750 * ms);
    a.update(start + 1100 * ms);
    require(a.frame == 3 && a.running && a.chain, "chained final interval");
    a.update(start + 1350 * ms);
    require(a.frame == 0 && a.running && !a.chain, "chain wrap");
    a.update(start + 1500 * ms);
    require(a.frame == 1 && !a.running, "chain destination");
    a.play(3, start + 1500 * ms);
    a.update(start + 2000 * ms);
    require(!a.running && !a.frame && !d.frame, "one-shot return to rest");
    a.play(-1, start + 2000 * ms);
    a.retime(2000, start + 2375 * ms);
    a.update(start + 2625 * ms);
    require(a.frame == 2 && a.running && keys[1].seconds == 0.125f, "live duration change");
    a.running = 0;
    a.play(-1, start + 10000 * ms);
    a.update(start + 10001 * ms);
    require(a.frame == 2 && d.frame == 2, "resume current key");
    puts("Scene clock tests passed");
}
static void testWindowClock()
{
    using window_clock::Slot;
    Slot s{};
    unsigned char owner[0x200b]{};
    for (DWORD period : {52u,55u,100u,108u,250u,400u,500u,1000u,3000u})
        for (DWORD step : {8u,10u,16u,33u})
        {
            DWORD start=0xffffffe0u;
            s.start(owner,1,period,start,true);
            unsigned calls=0;
            for (DWORD t=0;t<=60000;t+=step)
            {
                if (s.due(start+t)) ++calls;
                require(calls==t/period && !s.due(start+t),"no early, missed or duplicate timer ticks");
            }
        }
    s.start(owner,0,100,0,true);
    s.pause(Slot::manual,true,40);
    s.pause(Slot::inactive,true,60);
    s.pause(Slot::manual,false,500);
    require(!s.due(1200),"overlapping pauses");
    s.pause(Slot::inactive,false,1300);
    require(!s.due(1359) && s.due(1360),"resume exact remainder");
    require(s.due(5000) && !s.due(5001) && s.due(5100),"no catch-up burst");
    s.start(owner,0,100,0,true);
    unsigned remaining=300;
    for (DWORD t=0;t<30000;t+=10)
        if (s.due(t)) --remaining;
    require(remaining==1 && s.due(30000),"circuit 30-second stage");

    DWORD fraction=0;
    auto &last=at<DWORD>(owner,0x2002);
    auto &count=at<int>(owner,0x1c17);
    auto &a=at<unsigned short>(owner,0x14f);
    auto &b=at<unsigned short>(owner,0x14f+62);
    owner[0x18f]=owner[0x18f+31]=1;
    count=2; a=1; b=5;
    last=0xffffffc0u;
    script_clock::advance(owner,35,fraction);
    require(a==1 && fraction==99,"event clock rollover");
    script_clock::advance(owner,36,fraction);
    require(!a && !owner[0x18f] && count==1 && b==4 && !fraction,"expire exactly at zero");
    script_clock::advance(owner,287,fraction);
    require(b==2 && fraction==51,"retain partial decisecond");
    at<int>(owner,0x2006)=1;
    script_clock::advance(owner,9000,fraction);
    require(b==2 && !fraction,"reset prior scene time");
    script_clock::advance(owner,9200,fraction);
    require(!b && !count && !owner[0x18f+31],"last timer expires");
    puts("Window timer phase, pause, circuit countdown and script boundaries passed");
}
static void testPacing()
{
    GameplayPacer p;
    p.configure(0);
    require(p.period==16666667, "missing refresh falls back to 60 Hz");
    for (unsigned hz : {60u,75u,120u,144u,240u})
    {
        p.configure(hz);
        require(p.paintInterval()>0 && p.paintInterval()*2<=p.period, "UI keeps up with refresh");
        const auto start=GameplayPacer::now();
        require(!p.remaining(start), "first frame is immediate");
        p.advance(start);
        require(p.remaining(start+p.period)==0, "no extra wait after vblank");
        require(p.remaining(start+1000000)==p.period-1000000, "render work counts toward frame");
        p.advance(start+p.period+100000);
        require(p.next==start+2*p.period, "small jitter does not drift");
        auto late=start+3000000000LL;
        p.advance(late);
        require(p.remaining(late)==p.period, "no catch-up burst after stall");
        p.configure(hz);
        auto t=GameplayPacer::now();
        for (unsigned i=0; i<=hz/5; ++i) p.pace(nullptr);
        auto elapsed=GameplayPacer::now()-t;
        require(elapsed>=190000000, "unblocked gameplay update limit");
        printf("Gameplay pacing %u Hz, %u intervals in %.2f ms\n",hz,hz/5,elapsed/1e6);
    }
    MSG message{};
    PeekMessageA(&message,nullptr,0,0,PM_NOREMOVE);
    PostThreadMessageA(GetCurrentThreadId(),WM_APP+42,0,0);
    require(PuzzleMessage(&message,GetTickCount()+250), "queued puzzle message");
    require(PeekMessageA(&message,nullptr,WM_APP+42,WM_APP+42,PM_REMOVE), "preserve puzzle input");
}
static void testWalkContact()
{
    using walking::Vec;
    int calls = 0;
    // Center of the player may travel in x <= 0, z <= 1. Return the
    // movement up to the first wall and let the caller sweep the slide.
    auto sweep = [&](Vec p, Vec step, Vec &slide) {
        ++calls;
        slide = {};
        float tx = step.x > 0 ? -p.x / step.x : 2;
        float tz = step.z > 0 ? (1 - p.z) / step.z : 2;
        float t = std::min({1.f, tx, tz});
        if (t < 1)
        {
            if (tx <= tz) slide.z = step.z * (1 - t);
            else slide.x = step.x * (1 - t);
        }
        return Vec{step.x * t, step.y * t, step.z * t};
    };
    Vec slide{};
    auto open = walking::advance({-3,0,0}, {1,0,.2f}, slide, sweep);
    require(calls == 1 && open.x == 1 && open.z == .2f, "unobstructed walk");
    for (unsigned hz : {30u,60u,120u,144u,240u})
    for (float lateral : {.24f, 2.f})
    {
        Vec pos{-.055f,0,0};
        for (unsigned i = 0; i < hz; ++i)
        {
            unsigned ms = (i+1)*1000/hz - i*1000/hz;
            auto delta = walking::advance(pos, {ms*.001f,0,lateral*ms*.001f}, slide, sweep);
            pos.x += delta.x;
            pos.z += delta.z;
            if (slide.x || slide.z)
            {
                Vec unused{};
                auto second = sweep(pos, slide, unused);
                pos.x += second.x;
                pos.z += second.z;
            }
            require(pos.x <= .00001f && pos.z <= 1.00001f, "wall penetration");
        }
        require(std::abs(pos.x) < .00001f && std::abs(pos.z - std::min(lateral,1.f)) < .00001f,
                "wall slide and corner stop");
    }
    calls = 0;
    walking::advance({0,0,0}, {4,0,2.f}, slide, sweep);
    require(calls <= 129, "bounded collision work");
    puts("Open movement, slow wall sliding, corners and stalled frames passed");
}
static void testWheelPitch()
{
    Display d;
    auto up = MAKEWPARAM(0, WHEEL_DELTA), down = MAKEWPARAM(0, -WHEEL_DELTA);
    require(!d.wheel(up), "wheel outside room");
    d.hasScene = d.roomUI = true;
    require(d.wheel(up) && d.wheelDegrees == 4, "wheel up");
    require(d.wheel(down) && d.wheelDegrees == 0, "wheel down");
    for (int i = 0; i < 4; ++i)
        d.wheel(MAKEWPARAM(0, WHEEL_DELTA / 4));
    require(d.wheelDegrees == 4, "precision wheel");
    for (bool *blocked : {&d.inactive, &d.menu, &d.examine, &d.movie.active})
    {
        *blocked = true;
        require(!d.wheel(up) && d.wheelDegrees == 4, "wheel blocked");
        *blocked = false;
    }
    unsigned char scene[0xa00]{};
    auto &pitch = at<float>(scene, 0x938);
    auto &speed = at<float>(scene, 0x95c);
    auto &center = at<int>(scene, 0x948);
    auto tick = [](P s, unsigned ms) {
        at<float>(s, 0x938) += at<float>(s, 0x95c) * (ms / 1000.f);
    };
    auto &scale = at<float>(scene, 0x970);
    for (float preset : {30.f, 45.f, 90.f})
    for (unsigned ms : {8u, 16u, 33u, 100u})
    {
        scale = preset;
        speed = 0;
        pitch = -12;
        d.wheelDegrees = 0;
        for (int i = 0; i < 3; ++i)
            d.wheel(up);
        pitchStep(scene, 0, d.wheelDegrees, tick);
        require(pitch == -12 && d.wheelDegrees == 12, "zero-time wheel");
        for (unsigned i = 1; i <= 60; ++i)
        {
            pitchStep(scene, ms, d.wheelDegrees, tick);
            float expected = -12 + std::min(12.f, preset * ms * i / 1000.f);
            require(std::abs(pitch - expected) < .001f && !speed, "wheel follows keyboard rate");
        }
        require(!d.wheelDegrees, "wheel target reached");
        pitch = 0;
        speed = 45;
        d.wheel(down);
        pitchStep(scene, ms, d.wheelDegrees, tick);
        require(std::abs(pitch - 45 * ms / 1000.f) < .001f && speed == 45 && !d.wheelDegrees,
                "keyboard takes over");
        pitch = 0;
        center = 1;
        d.wheel(down);
        pitchStep(scene, ms, d.wheelDegrees, tick);
        require(!center && !speed && std::abs(pitch + std::min(4.f, preset * ms / 1000.f)) < .001f,
                "cancel auto center");
        d.wheel(up);
        pitchStep(scene, ms, d.wheelDegrees, tick);
        require(std::abs(pitch) < .001f && std::abs(d.wheelDegrees) < .001f, "reverse mid-motion");
        for (int sign : {-1, 1})
        {
            pitch = sign * 89.f;
            d.wheelDegrees = sign * 16.f;
            for (int i = 0; i < 6; ++i)
                pitchStep(scene, ms, d.wheelDegrees, tick);
            require(std::abs(pitch - sign * 90.f) < .001f && !speed && std::abs(d.wheelDegrees) < .001f,
                    "pitch limit clears excess travel");
        }
    }
    puts("Wheel pitch speed, target, reversal, limits and keyboard takeover passed");
}
int main(int argc, char **argv)
try
{
    require(argc == 2, "DATA path");
    // A focus jump must never move the player into the matte or draw one
    // frame per pixel. Check the two directions and an intermediate win.
    for (int target : {-32000, 32000, 400})
    {
        int x = target < 0 ? 600 : 20, y = target == 400 ? 180 : 400;
        int steps = 0, draws = 0;
        brain::travel(x, y, target, y,
            [](int dx, int, int *dir, int *side) { *dir = dx < 0 ? 6 : 2; *side = 1; },
            [&](int dir) { x += dir == 2 ? 1 : -1; return true; },
            [&](int px, int py) { require(brain::inside(px, py), "brain bounds"); ++steps; },
            [&](int, int) { ++draws; });
        require(draws == 1 && steps > 100 && x == (target < 0 ? 15 : target == 400 ? 216 : 624),
                "brain jump and completion");
    }
    {
        int x = 230, y = 20, attempts = 0;
        int blocked = brain::travel(x, y, x, 32000,
            [](int, int, int *dir, int *side) { *dir = 4; *side = -1; },
            [&](int) { ++attempts; return false; },
            [](int, int) { require(false, "blocked trail"); },
            [](int, int) { require(false, "blocked draw"); });
        require(attempts == 5 && blocked == 444 && y == 20, "brain blocked vessel");
    }

    {
        // Exercise a packed sequence with varying record lengths. The
        // callback stands in for the original forward-only text renderer.
        unsigned char seq[0xb8]{}, records[96]{};
        P rows[] = {records, records+24, records+56};
        int starts[] = {1,1000,2000};
        at<int>(seq,0x98)=3;
        at<int>(seq,0x9c)=at<int>(seq,0x88)=-1;
        at<int>(rows[0],0)=24;
        at<int>(rows[1],0)=32;
        for (int i=0;i<3;++i) at<int>(rows[i],4)=starts[i];
        int calls=0;
        auto draw=[&](P sequence,int ms) {
            ++calls;
            auto &index=at<int>(sequence,0x9c);
            require(ms>=at<int>(sequence,0x88),"forward-only caption selector");
            if (index==-1) require(!at<P>(sequence,0x94),"reset caption pointer");
            while (index<2 && starts[index+1]<=ms) ++index;
            if (index>=0) at<P>(sequence,0x94)=rows[index];
            at<int>(sequence,0x88)=ms;
        };
        require(advanceCaptions(seq,1,draw),"first caption");
        require(!advanceCaptions(seq,999,draw) && calls==1,"no extra caption paints");
        require(advanceCaptions(seq,2300,draw) && at<int>(seq,0x9c)==2,"catch up after stall");
        require(!advanceCaptions(seq,2300,draw) && !advanceCaptions(seq,5000,draw) && calls==2,
                "paused and final caption");
        require(advanceCaptions(seq,1000,draw) && at<int>(seq,0x9c)==1,"seek to earlier line");
        require(advanceCaptions(seq,1,draw) && at<int>(seq,0x9c)==0,"replay");
        require(captionTime(dvd::wallRate,0.93f,0,false)==930 &&
                captionTime(dvd::wallRate,0.5f,200,false)==400 &&
                captionTime(0,0.93f,100,false)==0,"DVD multiplier and offset");
        require(captionRate("C14.020",0.99f)==0.91f && captionRate("c24.000",0.99f)==0.91f &&
                captionRate("C11.026",0.93f)==0.99f && captionRate("C06.008",0.93f)==0.99f &&
                captionRate("C14.021",0.93f)==0.93f, "reviewed caption rates");
        int cut=captionTime(dvd::wallRate*2696LL/10-1,captionRate("C47.032",1.30f),0,false);
        require(cut>=345868 && cut<349874,"C47 ends on cue 57");
        display=std::make_unique<Display>();
        display->movieDialog=seq;
        auto &sub=display->subtitles;
        unsigned char canvas[128]{};
        at<int>(canvas,8)=1067;
        at<int>(canvas,12)=600;
        auto &page=display->primary;
        page.resize(1067*600);
        for (unsigned i=0;i<page.size();++i) page[i]=i+1;
        const auto panel=page;
        auto row=[&](int y){return page.data()+1067*y;};
        for (int y : {500,515,530,545})
            sub.paint(row,[&]{std::fill_n(row(y)+80,580,0xffffff);});
        require(page==panel,"subtitle paint restores UI");
        for (int y : {10,25,40,55})
            require(sub.ink[y*640+30]==0xffffffff && sub.ink[y*640+609]==0xffffffff &&
                    sub.ink[y*640+610]==0xb0000000,"four subtitle rows and outlines");
        SubtitleClear(canvas,nullptr,0,500,1000,600);
        require(sub.ink.empty() && page==panel,"subtitle erase preserves travel panels");
        SubtitleClear(canvas,nullptr,0,500,1000,600);
        require(page==panel,"repeat clear during location switch");
        display.reset();
        for (const auto &cue:restaurant)
        {
            int64_t ticks=(int64_t(cue.movieMs)*dvd::wallRate+999)/1000;
            require(captionTime(ticks,0.91f,0,true)==cue.trackMs,"movie clock restaurant onset");
            if (ticks) require(captionTime(ticks-1,0.91f,0,true)<cue.trackMs,"restaurant boundary");
        }
        puts("Video-clock caption thresholds, stall, seek and replay passed");
    }
    // Check each caption transition against the original DVD trailer.
    std::ifstream reel(std::filesystem::path(argv[1]) / "C41/C41.000", std::ios::binary);
    auto number = [&]() {
        int value;
        require(bool(reel.read(reinterpret_cast<char *>(&value), 4)), "restaurant trailer");
        return value;
    };
    reel.seekg(-12, std::ios::end);
    int trailer = number();
    for (int language = 0; language < 3; ++language)
    {
        reel.seekg(-trailer + 32 + 16 * language, std::ios::end);
        int offset = number();
        require(number() == int(std::size(restaurant)), "restaurant cue count");
        reel.seekg(-trailer + offset, std::ios::end);
        int prior = 0;
        for (auto cue : restaurant)
        {
            int bytes = number();
            int start = number();
            require(bytes > 20 && prior < start && start <= cue.trackMs, "restaurant cue timestamp");
            require(restaurantTime(cue.movieMs - 1) == prior && restaurantTime(cue.movieMs) == cue.trackMs,
                    "restaurant transition");
            prior = cue.trackMs;
            reel.seekg(bytes - 8, std::ios::cur);
        }
    }
    require(restaurantTime(300900) == 267747 && restaurantTime(17400) == 16158, "last line and replay");

    OSVERSIONINFOA os{};
    os.dwPlatformId = VER_PLATFORM_WIN32_NT;
    os.dwMajorVersion = 10;
    require(!startup::legacyWindows(os, nullptr) &&
            !startup::legacyWindows(os, L"~ RUNASADMIN WINXPSP3 DISABLETHEMES  ") &&
            !startup::legacyWindows(os, L"WIN950 XWIN98"), "unrelated compatibility settings");
    require(startup::legacyWindows(os, L"~ WIN95 RUNASADMIN") &&
            startup::legacyWindows(os, L"\twin98 "), "launcher compatibility flags");
    os.dwPlatformId = VER_PLATFORM_WIN32_WINDOWS;
    os.dwMajorVersion = 4;
    require(startup::legacyWindows(os, nullptr), "Windows 95 version emulation");
    ArchiveRecord archive{};
    archive.references = 2;
    require(finishArchive(nullptr, &archive, false) == 0 && archive.references == 1, "shared archive close");
    memset(archive.directory, 'x', sizeof(archive.directory));
    require(finishArchive(nullptr, &archive, false) == -1, "unterminated archive path");
    puts("Compatibility mode and archive lifetime checks passed");

    {
        unsigned char state[0x200b]{};
        require(!hasSaveScene(state), "death reset must not overwrite autosave");
        state[0x100] = 18;
        state[0x2000] = 42;
        auto reset = [](P p, int) {
            memset(p + 0x100, 0, 0x1f00);
            p[0x1c9] = 1;
            return 0;
        };
        require(readScene(state, 1, reset) == -1 && readScene(state, 3, reset) == -1 &&
                state[0x100] == 18, "discard reset checkpoint");
        auto conversation = [](P p, int flags) {
            p[0x100] = 0;
            p[0x103] = 19;
            p[0x105] = 1;
            return flags == 3 ? 0 : -1;
        };
        require(!readScene(state, 1, conversation) && state[0x100] == 18, "probe is non-destructive");
        require(!readScene(state, 3, conversation) && state[0x103] == 19 && state[0x2000] == 42,
                "restore dialogue before room entry");
        require(readScene(state, 3, [](P p, int) { p[0x103] = 3; return -1; }) == -1 &&
                state[0x103] == 19, "failed read preserves active game");
        require(!readScene(state, 3, [](P p, int) { p[0x105] = 0; p[0x100] = 9; return 0; }) &&
                state[0x100] == 9, "restore room");
        puts("death reset, resume probe and transactional scene load passed");
    }
    sceneClockTest();
    profileTest();
    preferenceTest();
    std::array<unsigned char, 0x1ad0> videoState{};
    auto video = videoState.data();
    require(CanvasMode(video, nullptr, 8) == E_UNEXPECTED, "canvas initialization guard");
    at<HWND>(video, 0) = HWND_MESSAGE;
    constexpr unsigned exclusive = 0x11;
    for (int width : {640, 800, 1067, 1400})
    {
        std::array<unsigned char, 16> canvas{};
        at<int>(canvas.data(), 8) = width;
        at<int>(canvas.data(), 12) = width == 640 ? 480 : 600;
        ExamineLayout(video, canvas.data());
        int x = at<int>(video, 0x272), y = at<int>(video, 0x276);
        require(x >= 0 && abs(width - 640 - 2 * x) <= 1 && y == (width == 640 ? 0 : 60), "centered examination");
    }
    for (int pass = 0; pass < 3; pass++)
    {
        require(CanvasMode(video, nullptr, exclusive) == S_OK && at<unsigned>(video, 0x1ac6) == exclusive &&
                    !at<int>(video, 0x34),
                "room load keeps logical flags");
        require(CanvasActivate(video, nullptr, exclusive, HWND_TOPMOST) == S_OK && at<HWND>(video, 0) == HWND_MESSAGE,
                "activation preserves owner");
        require(CanvasMode(video, nullptr, 8) == S_OK && at<unsigned>(video, 0x1ac6) == 8, "movie transition");
    }
    {
        auto instance=std::make_unique<Display>();
        auto &view=*instance;
        view.w=1000;
        view.h=600;
        require(!view.wantsClip(),"no client lock at startup");
        view.setCursorClip({0,0,999,599});
        for (POINT size : {POINT{1280,768}, POINT{2560,1440}, POINT{1280,768}})
        {
            view.gpu.clientW=size.x;
            view.gpu.clientH=size.y;
            RECT client{0,0,size.x,size.y};
            auto physical=view.clientLimits(client);
            require(view.wantsClip() && EqualRect(&client,&physical),"full client follows mode and rollback");
            auto edge=view.logical({size.x-1,size.y-1});
            require(edge.x==999 && edge.y==599,"far edge reachable after mode change");
        }
        view.setCursorClip({200,150,800,450});
        view.gpu.clientW=2560;
        view.gpu.clientH=1440;
        auto lock=view.clientLimits({0,0,2560,1440});
        require(lock.left==560 && lock.right==2000 && lock.top==360 && lock.bottom==1080,
                "puzzle bounds rescale independently");
        puts("Windowed, fullscreen, rollback and puzzle cursor bounds passed");
    }
    // Borderless uses desktop pixels even when the back buffer is smaller.
    // Check every legal coordinate independently on both axes.
    for (unsigned width : {800u, 1067u, 1400u})
    {
        Display v;
        v.w = width;
        v.h = 600;
        v.gpu.width = 1280;
        v.gpu.height = 720;
        for (POINT size : {POINT{640,480}, POINT{1024,768}, POINT{1280,720}, POINT{1366,768},
                           POINT{1600,900}, POINT{1920,1080}, POINT{2560,1440}, POINT{3440,1440}, POINT{3840,2160}})
        {
            v.gpu.clientW = size.x;
            v.gpu.clientH = size.y;
            for (RECT clip : {RECT{0,0,LONG(width)-1,599}, RECT{37,51,639,433},
                              RECT{LONG(width/2)-305,75,LONG(width/2)+305,525}, RECT{303,159,303,159}})
            {
                v.setCursorClip(clip);
                auto saved = v.cursorClip;
                v.changingFocus = true;
                v.setCursorClip({0,0,LONG(width)-1,599});
                v.changingFocus = false;
                require(EqualRect(&saved, &v.cursorClip), "capture lost on activation");
                if (clip.left == 303)
                    require(saved.right == 304 && saved.bottom == 160, "flash lock");
                if (!clip.left)
                    require(!saved.right, "release capture");
                for (int i = 0; i < std::max(size.x, size.y); ++i)
                {
                    POINT pixel{i % size.x, i % size.y};
                    auto p = v.logical(pixel);
                    auto q = v.logical(v.physical(p));
                    if (p.x != q.x || p.y != q.y)
                        printf("width %u client %ldx%ld clip %ld pixel %ld,%ld input %ld,%ld read %ld,%ld\n",
                               width, size.x, size.y, clip.left, pixel.x, pixel.y, p.x, p.y, q.x, q.y);
                    require(p.x == q.x && p.y == q.y, "repeated mouse warp drift");
                }
                if (v.bounds().w < width || v.bounds().h < 600)
                    continue;
                RECT area = saved.right ? saved : RECT{0,0,LONG(width),600};
                for (int i = 0; i < int(width); ++i)
                {
                    POINT p{area.left + i % (area.right-area.left), area.top + i % (area.bottom-area.top)};
                    auto q = v.logical(v.physical(p));
                    require(q.x == p.x && q.y == p.y, "puzzle collision warp drift");
                }
            }
        }
    }
    puts("Shared cursor warps, focus, release and flash lock passed");
    for (unsigned width : {800u, 1280u, 1400u})
    {
        Display view;
        view.gpu.init(nullptr, width, 600, true);
        view.w = width;
        view.h = 600;
        unsigned margin = (width - 800) / 2;
        view.primary.resize(width * 600);
        view.back.assign(width * 600, transparent);
        Pixel *alias = view.primary.data();
        view.publish();
        require(alias == view.primary.data() && *alias == transparent, "stable WinMan storage");
        LONG left = LONG(width / 2) - 305;
        view.cursorClip = {left, 75, left + 610, 525};
        auto before = view.logical({-1000, -1000}), after = view.logical({9000, 9000});
        require(before.x == left && before.y == 75 && after.x == left + 609 && after.y == 524,
                "brain capture after focus change");
        view.cursorClip = {};
        view.backdrop.assign(640 * 480, 0xff337711);
        for (bool animation : {false, true})
        {
            view.examine = animation;
            view.layer.assign(width * 600, transparent);
            if (animation)
            {
                for (unsigned y = 60; y < 540; y++)
                    std::fill_n(view.layer.data() + y * width + (width - 640) / 2, 640, 0x117733);
                auto mid = view.logical({LONG(width / 2), 300});
                require(abs(mid.x - int(width / 2)) <= 1 && mid.y == 300, "examination input");
            }
            else if (margin)
                view.layer[width * 300] = 0xabcdef;
            view.composite();
            auto pixels = view.gpu.readback();
            for (unsigned row : {0u, 300u, 599u})
            {
                auto line = pixels.data() + row * width;
                require(line[margin] == 0xff337711 && line[width - margin - 1] == 0xff337711, "full height artwork");
                const Pixel matte = animation ? 0xff101010 : 0xff07050b;
                if (margin)
                    require(line[margin - 1] == matte && line[width - margin] == matte, "centered matte");
            }
            if (margin && !animation)
                require(pixels[width * 300] == 0xffefcdab, "title edge controls");
        }
        view.examine = false;
        view.puzzle = true;
        view.layer.assign(width * 600, 0xff00ff);
        for (unsigned y = 0; y < 480; ++y)
            std::fill_n(view.layer.data() + y * width, 640, 0x117733);
        view.composite();
        auto puzzle = view.gpu.readback();
        for (unsigned row : {0u, 300u, 599u})
        {
            auto line = puzzle.data() + row * width;
            require(line[margin] == 0xff337711 && line[width-margin-1] == 0xff337711, "full height puzzle");
            if (margin)
                require(line[margin-1] == 0xff000000 && line[width-margin] == 0xff000000, "puzzle matte");
        }
        for (POINT cell : {POINT{0,0}, POINT{320,240}, POINT{639,479}})
        {
            auto hit = view.logical(view.physical(cell));
            require(hit.x == cell.x && hit.y == cell.y, "puzzle cursor round trip");
        }
        view.setCursorClip({15,15,625,465});
        auto edge = view.logical({9000,9000});
        require(edge.x == 624 && edge.y == 464, "scaled puzzle clip");

        // A script may speak after the dialog closes and before the room
        // redraws. Its captions have full canvas coordinates again.
        view.puzzle = false;
        std::fill(view.primary.begin(), view.primary.end(), 0xff00ff);
        for (unsigned y = 0; y < 480; ++y)
            std::fill_n(view.primary.data() + y * width, 640, 0x117733);
        view.retainArtwork([&](unsigned y) { return view.primary.data() + y * width; }, 0, 0, true);
        view.layer = view.primary;
        view.composite();
        require(view.gpu.readback() == puzzle, "puzzle framing stable at script handoff");
        view.layer = view.primary;
        view.layer[width * 10 + width / 2] = 0xabcdef;
        view.composite();
        auto narration = view.gpu.readback();
        require(narration[width * 10 + width / 2] == 0xffefcdab, "caption above puzzle");
        std::fill(view.primary.begin(), view.primary.end(), 0x123456);
        view.retainArtwork([&](unsigned y) { return view.primary.data() + y * width; }, 0, 0, true);
        view.layer = view.primary;
        view.composite();
        require(view.gpu.readback()[width * 300 + width / 2] == 0xff563412, "new puzzle replaces previous artwork");
        view.publish();
        require(!view.heldPuzzle && view.backdrop.empty(), "next frame releases puzzle");
    }
    puts("native canvas, title, puzzle and item animation fit and matte passed");
    {
        // Simulate distinct room frames, idle redraws, movement, clipping and drop.
        DWORD started = PanelClock();
        require(LONG(PanelWait(started + 10) - started) >= 9, "panel step deadline");
        constexpr Pixel key = 0xfc00fc;
        Pixel colors[3] = {key, 0x112233, 0x546789};
        alignas(4) unsigned char indices[] = {0, 1, 0, 2, 1, 2, 0, 0};
        Pixel sprite[2][3] = {{key, 0x112233, key}, {0x546789, 0x112233, 0x546789}};
        // The cursor sheet can use full RGB magenta over a six-bit inventory key.
        // Preserve both the underlying item and the clear edge of the UI layer.
        for (bool indexed : {false, true})
        {
            Pixel sheet[] = {0, 0xffff00ff, 0x55fc00fc, 0xff00fb, 0xfdfcfb};
            alignas(4) unsigned char ids[] = {0, 1, 2, 3, 4};
            Pixel row[] = {0xff336699, 0, 0, 0};
            DragOverlay::blit(row, 4, 1, 0, 0, 4, 1, key, [&](int) {
                return DragOverlay::SpriteRow{indexed ? reinterpret_cast<Pixel *>(ids) : sheet,
                                              indexed ? sheet : nullptr, 1};
            });
            require(row[0] == 0xff336699 && !row[1] && row[2] == rgba(sheet[3], false) &&
                        row[3] == rgba(sheet[4], false),
                    "drag cursor mask, adjacent color and hotspot");
        }
        for (int pass = 0; pass < 6; pass++)
        {
            Pixel background = 0xff100000 + pass;
            std::vector<Pixel> frame(8 * 4, background);
            int left = pass < 2 ? 1 : pass == 2 ? 5 : pass == 3 ? -1 : 7;
            if (pass < 5)
                DragOverlay::blit(frame.data(), 8, 4, left, 1, 3, 2, key, [&](int j) {
                    return DragOverlay::SpriteRow{reinterpret_cast<Pixel *>(indices), colors, 3 * j};
                });
            for (int y = 0; y < 4; y++)
                for (int x = 0; x < 8; x++)
                {
                    Pixel expected = background;
                    if (pass < 5 && y >= 1 && y <= 2 && x >= left && x < left + 3)
                    {
                        auto p = sprite[y - 1][x - left];
                        if (p != key)
                            expected = rgba(p, false);
                    }
                    require(frame[y * 8 + x] == expected, "drag overlay persistence and key");
                }
        }
    }
    slideTest(argv[1]);
    auto path = std::filesystem::path(argv[1]) / "R01/R01.MAP";
    Bytes record(0xb0), slots(256 * 20), camera(0x400), raster(0x3100);
    auto file = _lopen(path.string().c_str(), OF_READ | OF_SHARE_DENY_NONE);
    require(file != HFILE_ERROR, "open");
    at<HFILE>(record.data(), 0) = file;
    at<P>(record.data(), 0xa4) = slots.data();
    _llseek(file, 11, FILE_BEGIN);
    testWindowClock();
    testPacing();
    testWalkContact();
    testWheelPitch();
    display = std::make_unique<Display>();
    auto &d = *display;
    d.w = Screen::forMonitor(1600, 900, 600).w;
    d.h = 600;
    d.gpu.init(nullptr, 1600, 900, true);
    check(Init(raster.data()));
    require(at<unsigned>(raster.data(), 0x3078) == 0, "square-only UV conversion");
    int x0, y0, width, height;
    ViewSize(nullptr, nullptr, &x0, &y0, &width, &height);
    require(width == 1067 && height == 600 && x0 == 0 && y0 == 0, "room viewport");
    Camera(camera.data(), nullptr, float(width), float(height), 0, 0, 1.309f);
    require(d.camera.x == 0 && d.camera.w == 1067 && d.camera.h == 600 &&
                std::abs(at<float>(camera.data(), 0x3d4) - 1.312f) < .005f,
            "widescreen camera");
    for (int x = 0; x < width; x++)
    {
        auto p = d.physical({x, 300});
        require(d.logical(p).x == x && std::abs(p.x - x * 1600.f / width) <= 1.f,
                "uniform room coordinates");
    }
    require(retention(0x2a2a19, 0xe9e9d8) == 191 && covered(transparent, 0x2a2a19, 191) == 0x402a2a19,
            "native coverage");
    require((covered(0x402a2a19, 0, 191) >> 24) == 112, "overlap");
    constexpr Pixel oval = 0x422a2a19, key = 0xfc00fc;
    for (Pixel ink : {0x01585858u, 0x0d585858u, 0x5a585858u})
        require(spritePixel(oval, ink, true, key) == 0xff585858, "FLC XRGB padding must not fade ink");
    require(spritePixel(oval, oval, true, key) == oval && spritePixel(oval, 0xffff00ff, true, key) == oval &&
                spritePixel(transparent, 0x55fc00fc, true, key) == transparent &&
                spritePixel(oval, 0xff00ff, false, key) == 0xffff00ff,
            "FLC skips and palette key");
    Pixel shaded = 0;
    SpriteShadow(&shaded, &oval);
    require(shaded == 0xa115150c && spriteOver(transparent, 0xffffff, 128) == 0x80808080,
            "premultiplied FLC shadow and edge");
    std::array<unsigned char, 1024> anim{};
    at<unsigned>(anim.data(), 0x3e0) = 8;
    anim[0xa8 + 3] = 255;
    SpriteEdge(anim.data(), 4, &shaded, 1, &oval);
    require(shaded == 0xa115158c, "FLC edge uses saved oval coverage");
    std::array<unsigned char, 256> nativeState{};
    Pixel row[] = {transparent, 0x404040, transparent}, *result = nullptr;
    auto half = [&]() {
        ++at<int>(nativeState.data(), 0xe4);
        for (auto &p : row)
            p = ((p & 0xfefefe) >> 1) + 0x101010;
        result = row + 3;
        return &result;
    };
    blendSpan(nativeState.data(), row, 3, d.span.data(), d.light.data(), half);
    require(row[0] == 0x80101010 && row[1] == 0x303030 && row[2] == row[0] && result == row + 3 &&
                at<int>(nativeState.data(), 0xe4) == 1,
            "canvas scanline coverage + converter state");
    blendSpan(nativeState.data(), row, 3, d.span.data(), d.light.data(), half);
    require((row[0] >> 24) == 192 && row[1] == 0x282828, "two overlapping washes");
    d.roomUI = false;
    auto center = d.logical({800, 450});
    require(center.x == 533 && center.y == 300, "center");
    auto corner = d.physical({1067, 600});
    require(corner.x == 1600 && corner.y == 900, "corner");
    for (unsigned i = 0; i < 111; ++i)
    {
        unsigned handle = ~0u;
        check(Register(nullptr, nullptr, record.data(), i, &handle));
        require(handle == i && _llseek(file, 0, FILE_CURRENT) == 11, "handle or cursor");
    }
    _lclose(file);
    int pitch = 0;
    auto p = reinterpret_cast<P>(Indices(nullptr, nullptr, 1, &pitch));
    require(p && pitch == int(d.images[1].w), "lock");
    memset(p, 1, d.images[1].indices.size());
    Pixel palette[] = {0, 0x563412, 0x918273};
    check(Palette(nullptr, nullptr, 1, palette, 3));
    Vertex v[] = {{0, 0, .5f, 1, ~0u, 0, 0, 0},
                  {1067, 0, .5f, 1, ~0u, 0, 1, 0},
                  {1067, 600, .5f, 1, ~0u, 0, 1, 1},
                  {0, 600, .5f, 1, ~0u, 0, 0, 1}};
    short face[] = {0, 0, 0, 1};
    const short *faces[] = {face};
    int zero = 0, n = 4;
    for (int i = 1; i <= 2; i++)
    {
        memset(p, i, d.images[1].indices.size());
        check(Refresh(nullptr, nullptr, 1));
        check(Draw(nullptr, nullptr, v, &zero, &n, faces, 1));
        d.gpu.compose(nullptr, 0, 0, true);
        auto pixels = d.gpu.readback();
        for (auto x : {10, 800, 1590})
            require(pixels[450 * 1600 + x] == (palette[i] | 0xff000000u), "adapter color");
    }
    auto &leaf = d.images[28];
    require(leaf.w == 128 && leaf.h == 256 && leaf.keyed, "R01 portrait cutout");
    d.gpu.triangles(v, 4, 28);
    require(d.gpu.batches.back().bounded, "cutout edge clamp");
    d.gpu.stream.clear();
    d.gpu.batches.clear();
    require(Register(nullptr, nullptr, nullptr, 256, nullptr) == E_INVALIDARG, "material bounds");
    ClearMaps(nullptr);
    ClearMaps(nullptr);
    require(!d.gpu.textures[1] && d.images[1].indices.empty(), "release");
    // Also exercise the 4:3 monitor layout.
    d.w = 800;
    d.layer.resize(800 * 600);
    auto clip = (std::filesystem::path(argv[1]) / "C56/C56.000").string();
    require(MovieOpen(clip.data()) == 0, "movie open");
    MovieVolume(0);
    require(MovieRun() == 0, "movie run");
    LONG mode = 0;
    unsigned frames = 0;
    ULONGLONG start = GetTickCount64();
    while (GetTickCount64() - start < 1100)
    {
        if (d.player->tick())
        {
            require(d.player->draw(d.layer.data() + 40, 800), "field read");
            frames++;
        }
        Sleep(2);
    }
    require(frames >= 30, "movie timing");
    MoviePause();
    MoviePoll(&mode);
    require(mode == 0x211, "movie pause");

    d.gpu.cubicMovies = true;
    d.captureFilm();
    auto saved = d.layer;
    std::fill(d.layer.begin(), d.layer.end(), 0);
    d.composite();
    auto pixels = d.gpu.readback();
    require(std::count_if(pixels.begin(), pixels.end(), [](Pixel p) { return (p & 0xffffff) > 0; }) > 10000,
            "movie pixels");
    // Independent notebook and video inputs for the same three-tone
    // test card. A missing or repeated range conversion must not pass.
    auto photo = d.held;
    for (size_t i=0; i<photo.size(); ++i)
        photo[i] = i%720<240 ? 0x101010 : i%720<480 ? 0x838383 : 0xeeeeee;
    for (unsigned client : {1200u, 1600u})
    {
        d.gpu.clientW = client;
        d.gpu.clientH = 900;
        d.w = Screen::forMonitor(client, 900, 600).w;
        d.resetBackdrop();
        d.captureFilm();
        require(d.held.size() == photo.size(), "paused movie dimensions");
        for (size_t i=0; i<d.held.size(); ++i)
            d.held[i] = i%720<240 ? 0xff000000 : i%720<480 ? 0xff7d7d7d : 0xffffffff;
        d.gpu.gammaPower = client==1200 ? 1.f : .8f;
        d.layer.assign(d.w * d.h, transparent);
        d.composite();
        auto reference = d.gpu.readback();
        d.menu = true;
        d.holdStill([&](int y) { return photo.data() + 720 * y; });
        require(!d.menu && d.still, "notebook owns picture");
        d.layer.assign(d.w * d.h, transparent);
        d.composite();
        require(reference == d.gpu.readback(), "notebook matches DVD fit");
        d.layer.assign(d.w * d.h, transparent);
        for (unsigned y = 400; y < 500; y++)
            std::fill_n(d.layer.data() + d.w * y + d.w - 110, 100, 0x335577);
        d.composite();
        auto notebook = d.gpu.readback();
        auto overlay=notebook[675 * 1600 + 1510];
        for (int shift : {0,8,16})
        {
            int original=(0xff775533u>>shift)&255;
            int expected=int(std::round(255*std::pow(original/255.,d.gpu.gammaPower)));
            require(std::abs(int((overlay>>shift)&255)-expected)<=1,"notebook overlay gamma");
        }
        require((overlay>>24)==255 &&
                    std::equal(reference.begin(), reference.begin() + 590 * 1600, notebook.begin()),
                "notebook overlay at right");
    }
    d.gpu.gammaPower = 1.f;
    d.gpu.clientW = d.gpu.clientH = 0;
    d.w = 800;
    d.layer.resize(d.w * d.h);
    d.resetBackdrop();
    puts("notebook 4:3 and adaptive widescreen DVD framing passed");
    MovieClose();
    MoviePoll(&mode);
    require(mode == 0x20d && !d.movie.active && !d.player, "movie close");
    for (unsigned y = 0; y < 480; ++y)
        require(std::equal(saved.data() + y * 800 + 40, saved.data() + y * 800 + 760, d.held.data() + y * 720),
                "retained picture");
    std::fill(d.layer.begin(), d.layer.end(), 0);
    std::fill_n(d.layer.data() + 800 * 300, 800 * 20, 0x335577);
    d.composite();
    auto over = d.gpu.readback();
    require(over[460 * 1600 + 800] == 0xff775533 && over[460 * 1600 + 100] == pixels[460 * 1600 + 100],
            "full prompt over held film");
    require(d.layer[299 * 800 + 20] == 0xb0000000, "text matte");
    d.primary.assign(d.w * d.h, transparent);
    d.primary[800 * 300 + 400] = 0x335577;
    auto overlay = d.primary;
    auto alias = d.primary.data();
    d.layer = d.primary;
    d.composite();
    auto conversation = d.gpu.readback();
    std::vector<Pixel> savedMenu, nested;
    require(d.enterFilmMenu(savedMenu) && !d.enterFilmMenu(nested), "nested film menu");
    d.primary[800 * 240 + 400] = 0x112233;
    d.layer = d.primary;
    d.composite();
    auto matte = d.gpu.readback();
    require(matte[450 * 1600 + 10] == 0xff000000 && matte[450 * 1600 + 800] == 0xff000000, "black menu matte");
    d.leaveFilmMenu(savedMenu);
    require(!d.menu && alias == d.primary.data() && d.primary == overlay, "restore choice overlay in place");
    d.layer = d.primary;
    d.composite();
    require(d.gpu.readback() == conversation, "cancel restores complete conversation");
    require(d.enterFilmMenu(savedMenu), "reopen menu");
    d.resetBackdrop();
    d.leaveFilmMenu(savedMenu);
    require(d.primary != overlay, "scene change discards old conversation");
    require(!MovieOpen(clip.data()), "open before skip");
    MovieClose();
    require(!d.held.empty(), "close before sample");
    printf("DVD C56.000 %u fields, D3D11 readback, mode and close passed\n", frames);
    // Drive a short clip to natural completion using the same coalesced
    // multimedia messages as the live player, without a visible window.
    auto hwnd =
        CreateWindowExA(0, "STATIC", "", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, GetModuleHandle(nullptr), nullptr);
    require(hwnd != nullptr, "message window");
    auto dialogue = (std::filesystem::path(argv[1]) / "C01/C01.000").string();
    require(MovieOpen(dialogue.data()) == 0, "dialogue open");
    MovieVolume(0);
    d.window = hwnd;
    require(!MovieRun() && d.pulse.timer, "movie wake timer");
    require(d.suppressIdleCommand(SC_SCREENSAVE, hwnd) &&
            d.suppressIdleCommand(SC_SCREENSAVE | 1, hwnd) &&
            !d.suppressIdleCommand(SC_SCREENSAVE, nullptr) &&
            !d.suppressIdleCommand(SC_CLOSE, hwnd) &&
            !d.suppressIdleCommand(SC_MONITORPOWER, hwnd), "foreground movie idle commands");
    d.inactive = true;
    require(!d.suppressIdleCommand(SC_SCREENSAVE, hwnd), "inactive movie");
    d.inactive = false;
    for (bool *blocked : {&d.menu, &d.examine, &d.still, &d.changingFocus})
    {
        *blocked = true;
        require(!d.suppressIdleCommand(SC_SCREENSAVE, hwnd), "obscured playback");
        *blocked = false;
    }
    MoviePause();
    require(!d.suppressIdleCommand(SC_SCREENSAVE, hwnd), "paused movie");
    auto frozen=captionTime(d.player->now(),0.93f,0,false);
    Sleep(120);
    d.pump();
    require(captionTime(d.player->now(),0.93f,0,false)==frozen,"caption clock frozen during pause");
    require(!MovieRun() && d.suppressIdleCommand(SC_SCREENSAVE, hwnd), "resumed movie");
    require(captionTime(d.player->now(),0.93f,0,false)<frozen+100,"resume excludes pause duration");
    LARGE_INTEGER hz{}, at{}, prev{};
    QueryPerformanceFrequency(&hz);
    std::vector<double> gaps;
    auto startTime = GetTickCount64();
    while (d.player->mode() == 0x20e && GetTickCount64() - startTime < 8000)
    {
        MSG msg;
        if (!PeekMessage(&msg, hwnd, movieWake, movieWake, PM_REMOVE))
        {
            Sleep(1);
            continue;
        }
        InterlockedExchange(&d.pulse.pending, 0);
        if (d.player->tick())
        {
            QueryPerformanceCounter(&at);
            if (prev.QuadPart)
                gaps.push_back(1000. * (at.QuadPart - prev.QuadPart) / hz.QuadPart);
            prev = at;
        }
    }
    MoviePoll(&mode);
    require(mode == 0x20d && !d.pulse.timer && !d.held.empty(), "natural end hold");
    require(!d.suppressIdleCommand(SC_SCREENSAVE, hwnd), "idle during dialogue hold");
    puts("Movie idle handling passed for foreground, background, pause, resume and end hold");
    MovieClose();
    d.window = nullptr;
    DestroyWindow(hwnd);
    std::fill(d.layer.begin(), d.layer.end(), 0xff000000);
    d.composite();
    auto dialogFrame = d.gpu.readback();
    require(!d.held.empty(), "dialogue hold after close");
    auto lit = std::count_if(dialogFrame.begin(), dialogFrame.end(), [](Pixel c) { return (c & 0xf0f0f0u) != 0; });
    require(lit > 10000, "black dialogue frame");
    printf("C01 final picture %u lit pixels\n", unsigned(lit));
    require(gaps.size() > 200, "movie updates");
    double ms = 0;
    for (double g : gaps)
        ms += g;
    std::sort(gaps.begin(), gaps.end());
    printf("C01.000: %u updates, %.2f fps, median %.2f ms, p95 %.2f ms, maximum %.2f ms, end hold passed\n",
           unsigned(gaps.size() + 1), 1000. * gaps.size() / ms, gaps[gaps.size() / 2], gaps[gaps.size() * 95 / 100],
           gaps.back());
    detach();
    puts("adapter R01 registration, camera, input, palette, animation, draw and teardown passed");
    return 0;
}
catch (std::exception &e)
{
    puts(e.what());
    return 1;
}
catch (HRESULT hr)
{
    printf("HRESULT %08lx\n", hr);
    return 1;
}
