#pragma pack(1)
#if RETAIL_ROUTINE == 0x505e5c
extern "C" float vertexProjectionUnit;
struct Vertex
{
    float x, y, z, w, u, v;
    char tail[24];
};
struct ScreenVertex
{
    float x, y, z, rhw;
    unsigned diffuse, specular;
    float u, v;
};
struct ProjectionStage
{
    char pad[16];
    float sx, sy, cx, cy;
    char gap[0x380 - 32];
    float focal;
    int count;
    char tail[0x3b4 - 0x388];
    ScreenVertex *out;
    void Project(Vertex *v, int n, int flags, int spare);
};
void ProjectionStage::Project(Vertex *v, int n, int flags, int spare)
{
    struct
    {
        float inv, scale;
        int j;
    } f;
    for (f.j = 0; f.j < n; f.j++)
    {
        f.inv = vertexProjectionUnit / v[f.j].z;
        f.scale = f.inv * focal;
        out[count].x = f.scale * (sx * v[f.j].x) + cx;
        out[count].y = f.scale * (sy * v[f.j].y) + cy;
        out[count].rhw = f.inv;
        out[count].diffuse = 0;
        out[count].u = v[f.j].u;
        out[count].v = v[f.j].v;
        count++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x505cf0
extern "C" float vertexProjectionUnit;
struct Vertex
{
    float x, y, z, w, u, v;
    char tail[24];
};
struct ScreenVertex
{
    float x, y, z, rhw;
    unsigned diffuse, specular;
    float u, v;
};
struct ProjectionStage
{
    char pad[16];
    float sx, sy, cx, cy;
    char gap[0x380 - 32];
    float focal;
    int count;
    char tail[0x3b4 - 0x388];
    ScreenVertex *out;
    void ProjectIndexed(Vertex *v, int n, short *indices, int flags, int spare);
};
void ProjectionStage::ProjectIndexed(Vertex *v, int n, short *indices, int flags, int spare)
{
    struct
    {
        float inv, scale;
        int i, j;
    } f;
    for (f.i = 0; f.i < n; f.i++)
    {
        f.j = indices[f.i];
        f.inv = vertexProjectionUnit / v[f.j].z;
        f.scale = f.inv * focal;
        out[count].x = f.scale * (sx * v[f.j].x) + cx;
        out[count].y = f.scale * (sy * v[f.j].y) + cy;
        out[count].rhw = f.inv;
        out[count].diffuse = 0;
        out[count].u = v[f.j].u;
        out[count].v = v[f.j].v;
        count++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x505756
extern "C" float vertexProjectionUnit;
struct Vertex
{
    float x, y, z, w, u, v;
    char tail[24];
};
struct ScreenVertex
{
    float x, y, z, rhw;
    unsigned diffuse, specular;
    float u, v;
};
struct ProjectionStage
{
    char pad[16];
    float sx, sy, cx, cy;
    char gap[0x380 - 32];
    float focal;
    int count;
    int batches;
    char tail[0x3a4 - 0x38c];
    float farthest, zScale, zOffset;
    int reserved;
    ScreenVertex *out;
    void ProjectDepth(Vertex *v, int n, int flags, int spare);
};
void ProjectionStage::ProjectDepth(Vertex *v, int n, int flags, int spare)
{
    float j;
    float z;
    int inv;
    float scale;
    for (inv = 0; inv < n; inv++)
    {
        z = v[inv].z;
        scale = vertexProjectionUnit / z;
        j = scale * focal;
        if (v[inv].z > farthest)
            farthest = v[inv].z;
        out[count].x = v[inv].x * sx * j + cx;
        out[count].y = v[inv].y * sy * j + cy;
        out[count].z = (zOffset - scale) * zScale;
        out[count].rhw = scale;
        out[count].diffuse = 0xffffffff;
        out[count].specular = 0xff000000;
        out[count].u = v[inv].u;
        out[count].v = v[inv].v;
        count++;
    }
    batches++;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x505590
extern "C" float vertexProjectionUnit;
struct Vertex
{
    float x, y, z, w, u, v;
    char tail[24];
};
struct ScreenVertex
{
    float x, y, z, rhw;
    unsigned diffuse, specular;
    float u, v;
};
struct ProjectionStage
{
    char pad[16];
    float sx, sy, cx, cy;
    char gap[0x380 - 32];
    float focal;
    int count;
    int batches;
    char tail[0x3a4 - 0x38c];
    float farthest, zScale, zOffset;
    int reserved;
    ScreenVertex *out;
    void ProjectIndexedDepth(Vertex *v, int n, short *indices, int flags, int spare);
};
void ProjectionStage::ProjectIndexedDepth(Vertex *v, int n, short *indices, int flags, int spare)
{
    int i;
    float j;
    float z;
    float inv;
    int scale;
    for (i = 0; i < n; i++)
    {
        scale = indices[i];
        z = v[scale].z;
        inv = vertexProjectionUnit / z;
        j = inv * focal;
        out[count].x = v[scale].x * sx * j + cx;
        out[count].y = v[scale].y * sy * j + cy;
        out[count].z = (zOffset - inv) * zScale;
        out[count].rhw = inv;
        out[count].diffuse = 0xffffffff;
        out[count].specular = 0xff000000;
        out[count].u = v[scale].u;
        out[count].v = v[scale].v;
        count++;
    }
    batches++;
    return;
}
#endif
