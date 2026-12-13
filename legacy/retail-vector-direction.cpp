#pragma pack(1)
#if RETAIL_ROUTINE == 0x50c787
struct Vector3
{
    float x, y, z;
};
extern "C" void transformDirection(Vector3 *out, const Vector3 *in, const float *m)
{
    Vector3 v = *in;
    out->x = ((double)(m[4] * v.y) + m[8] * v.z) + m[0] * v.x;
    out->y = ((double)(m[1] * v.x) + m[5] * v.y) + m[9] * v.z;
    out->z = (m[6] * v.y + m[10] * v.z) + (double)m[2] * v.x;
    return;
}
#endif
