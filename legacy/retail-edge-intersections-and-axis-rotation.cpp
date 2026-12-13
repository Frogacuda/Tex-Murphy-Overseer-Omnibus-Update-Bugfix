#pragma pack(1)
#if RETAIL_ROUTINE == 0x5070f9
/* Compare the signs of the two oriented areas. The union exposes the sign bit of the VC4 float result. */
struct Segment
{
    float ax, ay, bx, by;
};
union Determinant {
    float value;
    unsigned bits;
};
extern "C" float noIntersection;
struct MeshEdge
{
    char pad[24];
    float ax, aHeight, ay, bx, bHeight, by;
    float Crossing(Segment *);
    float Intersect(Segment *);
};
float MeshEdge::Crossing(Segment *s)
{
    Determinant x1, y1, x2, y2, det1, det2, s1, s2;
    det2.value = s->ax - ax;
    det1.value = s->ay - ay;
    x2.value = s->bx - ax;
    s2.value = s->by - ay;
    x1.value = det2.value * s2.value - x2.value * det1.value;
    y1.bits = x1.bits & 0x80000000;
    det2.value = s->ax - bx;
    det1.value = s->ay - by;
    x2.value = s->bx - bx;
    s2.value = s->by - by;
    s1.value = det2.value * s2.value - x2.value * det1.value;
    y2.bits = s1.bits & 0x80000000;
    if (y1.bits != y2.bits)
        return s1.value;
    return noIntersection;
}
#endif

#if RETAIL_ROUTINE == 0x5071d3
/* Compare the signs of the two oriented areas. The union exposes the sign bit of the VC4 float result. */
struct Segment
{
    float ax, ay, bx, by;
};
union Determinant {
    float value;
    unsigned bits;
};
extern "C" float noIntersection;
struct MeshEdge
{
    char pad[24];
    float ax, aHeight, ay, bx, bHeight, by;
    float Crossing(Segment *);
    float Intersect(Segment *);
};
float MeshEdge::Intersect(Segment *s)
{
    Determinant x1, y1, x2, y2, det1, det2, s1, s2;
    det2.value = bx - s->bx;
    det1.value = by - s->by;
    x2.value = ax - s->bx;
    s2.value = ay - s->by;
    x1.value = det2.value * s2.value - x2.value * det1.value;
    y1.bits = x1.bits & 0x80000000;
    det2.value = bx - s->ax;
    det1.value = by - s->ay;
    x2.value = ax - s->ax;
    s2.value = ay - s->ay;
    s1.value = det2.value * s2.value - x2.value * det1.value;
    y2.bits = s1.bits & 0x80000000;
    if (y1.bits == y2.bits)
        return noIntersection;
    return Crossing(s);
}
#endif

#if RETAIL_ROUTINE == 0x508810
extern "C" double sqrt(double);
extern "C" const float rotationZero;
inline void Field()
{
    return;
}
struct MatrixStorage
{
    float cells[16];
    void Initialize();
};
struct Axis
{
    float x, y, z;
};
struct RotationMatrix
{
    float m[16];
    RotationMatrix();
    void Yaw(float, float);
    void Pitch(float, float);
    void Roll(float);
    RotationMatrix *AroundAxis(Axis *, float);
};
RotationMatrix *RotationMatrix::AroundAxis(Axis *a, float angle)
{
    struct
    {
        float length, cosine;
        MatrixStorage temp;
        float sine;
    } f;
    f.temp.Initialize();
    Field();
    Field();
    f.length = (float)sqrt(a->z * a->z + a->x * a->x);
    Field();
    if (f.length != rotationZero)
    {
        f.sine = a->x / f.length;
        f.cosine = a->z / f.length;
        Yaw(f.sine, f.cosine);
    }
    Pitch(a->y, f.length);
    Roll(angle);
    Pitch(-a->y, f.length);
    if (f.length != rotationZero)
        Yaw(-f.sine, f.cosine);
    return this;
}
#endif
