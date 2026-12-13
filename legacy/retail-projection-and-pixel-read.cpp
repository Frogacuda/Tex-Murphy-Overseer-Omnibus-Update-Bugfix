#pragma pack(1)
#if RETAIL_ROUTINE == 0x508901
extern "C"
{
    double sin(double);
    double cos(double);
    extern const float projectionOne, projectionTwo;
}
#pragma intrinsic(sin, cos)
inline void Field()
{
    return;
}
struct Matrix4
{
    float v[16];
    Matrix4();
    void Compose(Matrix4 *);
    Matrix4 *Project(float, float, float);
};
Matrix4 *Matrix4::Project(float angle, float nearPlane, float farPlane)
{
    float delta;
    struct
    {
        float scale, s, c;
    } g1;
    Matrix4 m;
    Field();
    Field();
    g1.c = (float)cos(angle / projectionTwo);
    Field();
    Field();
    g1.s = (float)sin(angle / projectionTwo);
    Field();
    g1.scale = projectionOne / nearPlane;
    delta = g1.scale - projectionOne / farPlane;
    m.v[0] = m.v[5] = delta * g1.c;
    m.v[10] = g1.s * g1.scale;
    m.v[14] = -g1.s;
    m.v[11] = g1.s * delta;
    m.v[15] = 0;
    Compose(&m);
    return this;
}
#endif

#if RETAIL_ROUTINE == 0x49e71f
struct Pixel
{
    unsigned value;
};
struct ColorColor
{
    int value;
};
class PixelSurface
{
  public:
    virtual void r0();
    virtual Pixel Read(int, int);
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual ColorColor Decode(Pixel);
    char pad[20];
    int xoff, yoff, l, t, r, b;
    char gap[20];
    void *bits;
    int Contains(int x, int y)
    {
        return (l <= x && r >= x && t <= y && b >= y) ? 1 : 0;
    }
    ColorColor ReadColor(int, int);
};
ColorColor PixelSurface::ReadColor(int x, int y)
{
    x += xoff;
    y += yoff;
    if (bits && Contains(x, y))
        return Decode(Read(x, y));
    ColorColor bad = {-1};
    return bad;
}
#endif
