// Lifetime helpers for three objects constructed during retail startup.
extern "C" int atexit(void (*cleanup)());

struct StartupObject558D00 {
    void Construct();
    void Destroy();
};
extern "C" StartupObject558D00 object558D00;

extern "C" void Construct558D00()
{
    object558D00.Construct();
}

extern "C" void Destroy558D00()
{
    object558D00.Destroy();
}

extern "C" void RegisterCleanup558D00()
{
    atexit(Destroy558D00);
}

extern "C" void Initialize558D00()
{
    Construct558D00();
    RegisterCleanup558D00();
}

struct StartupObject558EC8 {
    void Construct(int, int, int, int, int, int, int, int);
    void Destroy();
};
extern "C" StartupObject558EC8 object558EC8;

extern "C" void Construct558EC8()
{
    object558EC8.Construct(0, 0, 0, 0, 0, -1, -1, 0);
}

extern "C" void Destroy558EC8()
{
    object558EC8.Destroy();
}

extern "C" void RegisterCleanup558EC8()
{
    atexit(Destroy558EC8);
}

extern "C" void Initialize558EC8()
{
    Construct558EC8();
    RegisterCleanup558EC8();
}

struct StartupObject55B718 {
    StartupObject55B718();
    ~StartupObject55B718();
    void Reset();
};
extern "C" StartupObject55B718 object55B718;

extern "C" void Construct55B718()
{
    object55B718.StartupObject55B718::StartupObject55B718();
}

extern "C" void Destroy55B718()
{
    object55B718.StartupObject55B718::~StartupObject55B718();
}

extern "C" void RegisterCleanup55B718()
{
    atexit(Destroy55B718);
}

extern "C" void Initialize55B718()
{
    Construct55B718();
    RegisterCleanup55B718();
}

StartupObject55B718::StartupObject55B718() { Reset(); }
StartupObject55B718::~StartupObject55B718() {}
