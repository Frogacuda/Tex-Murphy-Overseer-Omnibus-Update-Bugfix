#pragma pack(1)
#if RETAIL_ROUTINE == 0x506851
struct Edge
{
    int a, b;
    float scale;
};
struct EdgeList
{
    int pad, count;
    Edge *edges;
};
struct Vec
{
    float x, y, z;
};
extern "C" float edgeThreshold;
struct MeshProjection
{
    int pad[3];
    Vec *points;
    int TestEdges(EdgeList *);
};
int MeshProjection::TestEdges(EdgeList *l)
{
    struct
    {
        int count;
        float z2, z1;
        int i;
        float x2, x1, value;
        int b, a;
    } f;
    f.count = l->count;
    for (f.i = 0; f.i < (f.count * 1); ++f.i)
    {
        f.a = ((Edge *)((char *)l->edges + 0))[f.i].a;
        f.x1 = ((Vec *)((char *)points + 0))[f.a].x;
        f.z1 = ((Vec *)((char *)points + 0))[f.a].z;
        f.b = ((Edge *)((char *)l->edges + 0))[f.i].b;
        f.x2 = ((Vec *)((char *)points + 0 + 0))[*(&f.b)].x;
        f.z2 = ((Vec *)((char *)points + 0 + 0))[*(&f.b)].z;
        if ((f.value = (f.x2 * f.z1 - *(&f.z2 + 0) * f.x1) / ((Edge *)((char *)l->edges + 0))[f.i].scale) <
            edgeThreshold)
            return 1;
    }
    return 0;
}
#endif
