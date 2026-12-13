// Rectangle bounds installed by the retail startup initializers.
struct StartupRegion {
    int left, top, right, bottom;
    void Set(int x1, int y1, int x2, int y2, int normalize)
#include "retail-rect-constructor.inl"
};

extern "C" StartupRegion Region557BD8;
extern "C" void SetRegion557BD8()
{
    Region557BD8.Set(390, 270, 431, 429, 1);
    return;
}

extern "C" void InitializeRegion557BD8()
{
    SetRegion557BD8();
    return;
}

extern "C" StartupRegion Region557BC8;
extern "C" void SetRegion557BC8()
{
    Region557BC8.Set(568, 270, 610, 429, 1);
    return;
}

extern "C" void InitializeRegion557BC8()
{
    SetRegion557BC8();
    return;
}

extern "C" StartupRegion Region558690;
extern "C" void SetRegion558690()
{
    Region558690.Set(0, 0, 42, 15, 1);
    return;
}

extern "C" void InitializeRegion558690()
{
    SetRegion558690();
    return;
}

extern "C" StartupRegion Region5586A0;
extern "C" void SetRegion5586A0()
{
    Region5586A0.Set(0, 0, 139, 138, 1);
    return;
}

extern "C" void InitializeRegion5586A0()
{
    SetRegion5586A0();
    return;
}

extern "C" StartupRegion Region558DC0;
extern "C" void SetRegion558DC0()
{
    Region558DC0.Set(89, 83, 549, 392, 1);
    return;
}

extern "C" void InitializeRegion558DC0()
{
    SetRegion558DC0();
    return;
}

extern "C" StartupRegion Region55B2E0;
extern "C" void SetRegion55B2E0()
{
    Region55B2E0.Set(117, 18, 172, 54, 1);
    return;
}

extern "C" void InitializeRegion55B2E0()
{
    SetRegion55B2E0();
    return;
}

extern "C" StartupRegion Region55B2D0;
extern "C" void SetRegion55B2D0()
{
    Region55B2D0.Set(145, 22, 215, 69, 1);
    return;
}

extern "C" void InitializeRegion55B2D0()
{
    SetRegion55B2D0();
    return;
}

extern "C" StartupRegion Region55D728;
extern "C" void SetRegion55D728()
{
    Region55D728.Set(0, 0, 328, 199, 1);
    return;
}

extern "C" void InitializeRegion55D728()
{
    SetRegion55D728();
    return;
}

struct StartupPoint {
    int x, y;
    void Set(int left, int top) { x = left; y = top; }
};

extern "C" StartupPoint Point55B2C0;
extern "C" void SetPoint55B2C0()
{
    Point55B2C0.Set(144, 35);
}

extern "C" void InitializePoint55B2C0()
{
    SetPoint55B2C0();
}

extern "C" StartupPoint Point55B2F8;
extern "C" void SetPoint55B2F8()
{
    Point55B2F8.Set(27, 20);
}

extern "C" void InitializePoint55B2F8()
{
    SetPoint55B2F8();
}

extern "C" StartupPoint Point55B2C8;
extern "C" void SetPoint55B2C8()
{
    Point55B2C8.Set(179, 45);
}

extern "C" void InitializePoint55B2C8()
{
    SetPoint55B2C8();
}

extern "C" StartupPoint Point55B2F0;
extern "C" void SetPoint55B2F0()
{
    Point55B2F0.Set(48, 45);
}

extern "C" void InitializePoint55B2F0()
{
    SetPoint55B2F0();
}
