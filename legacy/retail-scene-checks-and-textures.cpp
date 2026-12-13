#pragma pack(1)
#if RETAIL_ROUTINE == 0x47cea2
struct Rect
{
    int l, t, r, b;
};
struct Box
{
    char pad[0x119];
    int ids[4], indices[4];
    char gap[16];
    Rect rects[4];
    char extra[0x5c];
    int count;
    int Contains(int i, int x, int y)
    {
        return x >= rects[i].l && x <= rects[i].r && y >= rects[i].t && y <= rects[i].b;
    }
    int Find(int, int);
    int Add(int);
};
struct Key
{
    int id;
    char pad[16];
};
extern "C" Key keyDefs[9];
int Box::Find(int x, int y)
{
    for (int i = 0; i < count; ++i)
    {
        if (Contains(i, x, y))
            return i;
    }
    return -1;
}
#endif

#if RETAIL_ROUTINE == 0x4123fc
struct BitMap
{
    char pad[0x4df];
    unsigned char *images[4];
    unsigned char Pixel(int, int, int);
};
unsigned char BitMap::Pixel(int image, int x, int y)
{
    struct
    {
        int offset, value;
        unsigned char *base, *src;
    } f;
    if (x < 0 || x >= 640 || y < 0 || y >= 480)
        return 0;
    f.offset = ((y * 640 + x) / 8) * 3;
    if (image == -1)
        f.base = images[0];
    else
        f.base = images[image];
    f.src = f.offset + f.base;
    f.value = *(int *)f.src;
    f.value >>= (x & 7) * 3;
    f.value &= 7;
    return (unsigned char)f.value;
}
#endif

#if RETAIL_ROUTINE == 0x47c3dd
struct Rect
{
    int l, t, r, b;
};
struct Box
{
    char pad[0x119];
    int ids[4], indices[4];
    char gap[16];
    Rect rects[4];
    char extra[0x5c];
    int count;
    int Find(int, int);
    int Add(int);
};
struct Key
{
    int id;
    char pad[16];
};
extern "C" Key keyDefs[9];
int Box::Add(int key)
{
    int k;
    unsigned p;
    if (count < 4)
    {
        for (k = 0; k < 4; ++k)
        {
            if (!ids[k])
            {
                ids[k] = key;
                for (p = 0; p < 9; ++p)
                {
                    if (keyDefs[p].id == key)
                    {
                        indices[k] = p;
                        break;
                    }
                }
                ++count;
                return 1;
            }
        }
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4ac767
struct Edge
{
    short x, y;
    int data;
};
struct Polygon
{
    void Sort(Edge *, int);
};
void Polygon::Sort(Edge *edges, int count)
{
    int c, b;
    Edge a;
    for (c = 1; c < count; ++c)
    {
        a = edges[c];
        for (b = c; b != 0; --b)
        {
            if (edges[b - 1].y > a.y)
                edges[b] = edges[b - 1];
            else
                break;
        }
        edges[b] = a;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44ceb1
extern "C" short positionX, positionY, positionZ;
struct ScriptStream
{
    char pad[16];
    unsigned char *start, *cursor;
    short ReadSigned();
    unsigned short ReadUnsigned();
    void Jump()
    {
        cursor = start + *(unsigned short *)cursor;
        return;
    }
    void Skip()
    {
        cursor += 2;
        return;
    }
    void TestHeight();
    void TestDistance();
};
inline short X()
{
    return positionX;
}
inline short Y()
{
    return positionY;
}
inline short Z()
{
    return positionZ;
}
void ScriptStream::TestDistance()
{
    int y = ReadSigned();
    y -= X();
    int z = ReadSigned();
    z -= Y();
    int a = ReadUnsigned();
    if (z * z + y * y < a * a)
        Jump();
    else
        Skip();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a755a
struct ColorValue
{
    unsigned pixel;
};
struct CanvasProbe
{
    char pad[8];
    int width, height, depth;
    char gap[0x7c];
    ColorValue clear;
    ColorValue Sample(int, int);
    int IsClear(int, int);
};
extern "C" int memcmp(const void *, const void *, unsigned);
#pragma intrinsic(memcmp)
int CanvasProbe::IsClear(int x, int y)
{
    ColorValue x0;
    int y0;
    if (x < 0 || x >= width || y < 0 || y >= height)
        return -1;
    x0 = Sample(x, y);
    y0 = (depth + 7) >> 3;
    if (memcmp(&x0, &clear, y0))
        return 0;
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x4fcde8
struct Resource;
struct Methods
{
    void *unknown[2];
    unsigned(__stdcall *Release)(Resource *);
};
struct Resource
{
    Methods *methods;
};
struct Texture
{
    int index;
    Resource *image, *surface, *palette;
    int id;
    char reserved[12];
};
struct TextureList
{
    char pad[0xc70];
    Texture textures[256];
    int count, active[256];
    int Clear();
    int Remove(int);
};
int TextureList::Clear()
{
    Texture *texture;
    int index;
    if (count)
    {
        texture = textures;
        for (index = 0; index < count; ++index)
        {
            active[texture->index] = 0;
            if (texture->palette)
            {
                texture->palette->methods->Release(texture->palette);
                texture->palette = 0;
            }
            if (texture->surface)
            {
                texture->surface->methods->Release(texture->surface);
                texture->surface = 0;
            }
            if (texture->image)
            {
                texture->image->methods->Release(texture->image);
                texture->image = 0;
            }
            texture->index = 0;
            texture->id = 0;
            ++texture;
        }
    }
    count = 0;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4fcbf8
struct Resource;
struct Methods
{
    void *unknown[2];
    unsigned(__stdcall *Release)(Resource *);
};
struct Resource
{
    Methods *methods;
};
struct Texture
{
    int index;
    Resource *image, *surface, *palette;
    int id;
    char reserved[12];
};
struct TextureList
{
    char pad[0xc70];
    Texture textures[256];
    int count, active[256];
    int Clear();
    int Remove(int);
};
int TextureList::Remove(int id)
{
    Texture *texture;
    int index;
    if (count)
    {
        texture = textures;
        for (index = 0; index < 256; ++index)
        {
            if (texture->id == id)
            {
                active[texture->index] = 0;
                if (texture->palette)
                {
                    texture->palette->methods->Release(texture->palette);
                    texture->palette = 0;
                }
                if (texture->surface)
                {
                    texture->surface->methods->Release(texture->surface);
                    texture->surface = 0;
                }
                if (texture->image)
                {
                    texture->image->methods->Release(texture->image);
                    texture->image = 0;
                }
                texture->index = 0;
                texture->id = 0;
                return 0;
            }
            ++texture;
        }
    }
    return 1;
}
#endif
