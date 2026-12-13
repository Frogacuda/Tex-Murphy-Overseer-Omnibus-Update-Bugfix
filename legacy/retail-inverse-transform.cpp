#pragma pack(1)
#if RETAIL_ROUTINE == 0x50c37b
struct Vector3
{
    float x, y, z;
    Vector3()
    {
    }
};
extern "C" void inverseTransformPoint(Vector3 *out, const Vector3 *in, const float *m)
{
    Vector3 v;
    v = *in;
    v.x -= m[12];
    v.y -= m[13];
    v.z -= m[14];
    out->x = m[0] * v.x + (m[1] * v.y + (double)(m[2] * v.z));
    out->y = m[4] * v.x + (m[5] * v.y + (double)(m[6] * v.z));
    out->z = m[8] * v.x + (m[9] * v.y + (double)(m[10] * v.z));
    return;
}
#endif
