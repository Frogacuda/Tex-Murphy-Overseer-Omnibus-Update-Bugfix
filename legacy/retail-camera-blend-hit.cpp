#pragma pack(1)
#if RETAIL_ROUTINE == 0x509ba5

extern "C"
{
    extern const float matrixOne;
    double sin(double);
    double cos(double);
}
#pragma intrinsic(sin, cos)
inline void Field()
{
    return;
}
struct Vec
{
    float x, y, z;
};
struct Keyframe
{
    float time;
    Vec pos, axis;
    float angle;
};
struct Transform
{
    float m[16];
    void Identity();
    void Compose(Transform *);
    void Translate(Vec *);
    void RotateY(float);
    void Scale(float, float, float);
};
class ScenePose
{
    char pad[144];
    int index;
    char gap[24];
    Keyframe *frames;

  public:
    void Pose(Transform *output);
};
void ScenePose::Pose(Transform *output)
{
    struct
    {
        float angle;
        Vec pos;
        float z, y, x, t, s, c;
        Vec axis;
        Transform m;
    } f;
    f.pos = frames[index].pos;
    f.axis = frames[index].axis;
    f.angle = frames[index].angle;
    output->Identity();
    f.m.Identity();
    Field();
    f.x = f.axis.x;
    f.y = f.axis.y;
    f.z = f.axis.z;
    Field();
    f.s = (float)sin(f.angle);
    Field();
    Field();
    f.c = (float)cos(f.angle);
    Field();

    f.m.m[0] = (f.t = matrixOne - f.c) * f.x * f.x + f.c;
    f.m.m[1] = f.y * f.t * (double)f.x + (f.z) * f.s;
    f.m.m[2] = f.t * ((const volatile float &)f.z) * (double)f.x - f.y * f.s;
    f.m.m[4] = f.y * f.t * (double)f.x - (f.z) * f.s;
    f.m.m[5] = f.y * f.y * f.t + f.c;
    f.m.m[6] = (f.t * (f.z) * f.y) + f.x * f.s;
    f.m.m[8] = f.t * ((const volatile float &)f.z) * (double)f.x + f.y * f.s;
    f.m.m[9] = (f.t * (f.z) * f.y) - f.x * f.s;
    f.m.m[10] = (f.z * f.z) * f.t + f.c;
    output->Compose(&f.m);
    output->Translate(&f.pos);
    output->RotateY(3.14159f);
    output->Scale(1.f, 1.f, -1.f);
    return;
}

#endif

#if RETAIL_ROUTINE == 0x508e1d
inline void Field()
{
    return;
}
extern "C" float reciprocalOne;
struct Vec3
{
    float x, y, z;
};
struct Vector4
{
    float x, y, z, w;
};
extern "C" Vec3 *ProjectPoint(Vec3 *out, const Vector4 *v, const float *m)
{
    Vector4 r;
    Field();
    r.x = (double)(m[0] * v->x) + (double)(v->z * ((const volatile float &)m[8])) +
          v->y * ((const volatile float &)m[4]) + m[12];
    r.y = (double)(v->y * m[5]) +
          ((double)(((const volatile float &)m[9]) * v->z) + (double)(v->x * ((const volatile float &)m[1]))) + m[13];
    r.z = v->y * ((const volatile float &)m[6]) +
          (((const volatile float &)v->z) * ((const volatile float &)m[10]) +
           (double)(v->x * ((const volatile float &)m[2]))) +
          m[14];
    r.w = (double)(v->y * ((const volatile float &)m[7])) + (m[3] * v->x + v->z * ((const volatile float &)m[11])) +
          m[15];
    r.w = reciprocalOne / r.w;
    r.x = r.w * r.x;
    r.y *= r.w;
    r.z *= r.w;
    *out = *(Vec3 *)&r;
    return out;
}
#endif

#if RETAIL_ROUTINE == 0x4eeb4c
struct TLVertex
{
    float x, y;
    char remain[24];
};
struct Scene
{
    char pad[0x3b4];
    TLVertex *vertices;
};
struct HitTester
{
    char pad[0x114];
    Scene *scene;
    int ContainsPoint(int, int, int, int);
};
int HitTester::ContainsPoint(int x, int y, int first, int count)
{ /* VC4.2 stack layout keeps these legacy names. previousY iterates vertices, index and currentX store the preceding
     vertex coordinates, previousX and rightOfPoint the incoming coordinates. */
    int crossings;
    float previousX;
    int previousY;
    int above;
    float index;
    float currentX;
    int currentY;
    int nextAbove;
    float rightOfPoint;
    crossings = 0;
    currentX = scene->vertices[first + count - 1].x;
    index = scene->vertices[first + count - 1].y;
    if (y <= index)
        currentY = 1;
    else
        currentY = 0;
    for (previousY = 0; (previousY - 0) < count; previousY++)
    {
        previousX = scene->vertices[first + (previousY - 0)].x;
        rightOfPoint = scene->vertices[first + (previousY - 0)].y;
        if (y <= rightOfPoint)
            above = 1;
        else
            above = 0;
        if ((above * 1) != currentY)
        {
            if (x <= currentX)
                nextAbove = 1;
            else
                nextAbove = 0;
            if ((x <= previousX) == nextAbove)
            {
                if (nextAbove)
                    crossings++;
            }
            else if (x <= (previousX - currentX) * (y - index) / (rightOfPoint - index) + currentX)
                crossings++;
        }
        if (crossings == 2)
            break;
        currentX = previousX;
        index = rightOfPoint;
        currentY = above;
    }
    return crossings & 1;
}
#endif

#if RETAIL_ROUTINE == 0x4811ce
typedef unsigned char Byte;
struct RGB
{
    Byte r, g, b;
};
union XRGB {
    struct
    {
        Byte unused, r, g, b;
    };
    unsigned long packed;
};
struct Palette
{
    char pad[168];
    RGB colors[256];
    char more[56];
    int levels;
};
extern "C" Byte *blendTable[];
extern "C" void BlendRGB(Palette *p, Byte weight, RGB *dest, Byte index, RGB *src)
{
    RGB out;
    Byte reverse;
    RGB baseColor;
    reverse = p->levels - weight;
    baseColor.b = p->colors[index].b;
    baseColor.g = p->colors[index].g;
    baseColor.r = p->colors[index].r;
    out.b = blendTable[reverse][(Byte)(src->b + 0)] + blendTable[weight][(Byte)(baseColor.b + 0)];
    out.g = blendTable[reverse][src->g] + blendTable[weight][baseColor.g];
    out.r = blendTable[reverse][src->r] + blendTable[weight][baseColor.r];
    *dest = out;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4812e0
typedef unsigned char Byte;
struct RGB
{
    Byte r, g, b;
};
union XRGB {
    struct
    {
        Byte unused, r, g, b;
    };
    unsigned long packed;
};
struct Palette
{
    char pad[168];
    RGB colors[256];
    char more[56];
    int levels;
};
extern "C" Byte *blendTable[];
extern "C" void BlendXRGB(Palette *p, Byte weight, XRGB *dest, Byte index, XRGB *src)
{
    XRGB out;
    Byte reverse;
    XRGB baseColor;
    reverse = p->levels - weight;
    baseColor.b = p->colors[index].b;
    baseColor.g = p->colors[index].g;
    baseColor.r = p->colors[index].r;
    out.b = blendTable[reverse][(Byte)(src->b + 0)] + blendTable[weight][(Byte)(baseColor.b + 0)];
    out.g = blendTable[reverse][(Byte)(src->g + 0)] + blendTable[weight][(Byte)(baseColor.g + 0)];
    out.r = blendTable[reverse][(Byte)(src->r + 0)] + blendTable[weight][baseColor.r];
    out.unused = 0;
    dest->packed = out.packed;
    return;
}
#endif
