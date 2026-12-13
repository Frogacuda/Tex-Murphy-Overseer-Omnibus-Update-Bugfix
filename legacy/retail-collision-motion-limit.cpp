#pragma pack(1)
#if RETAIL_ROUTINE == 0x5065da
extern "C"
{
    double sqrt(double);
    extern float collisionRadiusSq, quadraticFactor, collisionDivisor, contactBias, collisionRadius;
}
inline void PrepareRoot()
{
    return;
}
struct Point3
{
    float x, y, z;
};
struct Collision
{
    char pad[16];
    float slideX, slideY, slideZ;
    float LimitMotion(float, const Point3 *);
};
float Collision::LimitMotion(float step, const Point3 *p)
{
    struct
    {
        float distance, square, discriminant, amount, twiceZ;
    } f;
    f.twiceZ = p->z + p->z;
    f.square = f.twiceZ * f.twiceZ;
    if ((f.discriminant = (p->x * p->x + p->z * p->z - collisionRadiusSq) * quadraticFactor) > f.square)
        f.distance = f.twiceZ / collisionDivisor;
    else
    {
        PrepareRoot();
        PrepareRoot();
        f.distance = (float)((f.twiceZ - sqrt(f.square - f.discriminant)) / collisionDivisor);
    }
    if ((step + 0) > f.distance)
    {
        f.amount = -((step - f.distance) * p->x / collisionRadius);
        slideX = (p->z - f.distance) * f.amount / collisionRadius;
        slideZ = -(p->x * f.amount / collisionRadius);
        return f.distance + contactBias;
    }
    return step;
}
#endif
