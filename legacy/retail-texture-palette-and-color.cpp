#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e929a
extern "C" int chromaBlue[256], chromaGreen1[256], chromaGreen2[256], chromaRed[256];
struct JpegImage
{
    char pad[0x21];
    unsigned char channels;
    int columns, rows, unused, xSampling, ySampling;
    char more[0x1e2a - 0x36];
    unsigned char *pixels;
    void ConvertColor();
};
void JpegImage::ConvertColor()
{
    struct
    {
        int h, y, x, luma, green, cb, cr;
        unsigned char *p;
        int w, red, blue;
    } f;
    f.p = pixels;
    f.w = xSampling * columns * 8;
    f.h = rows * ySampling * 8;
    for (f.y = 0; f.y < f.h + 0; f.y++)
    {
        for (f.x = 0; f.x < f.w + 0; f.x++, f.p += channels)
        {
            f.luma = f.p[0];
            f.cb = f.p[1];
            f.cr = f.p[2];
            f.blue = chromaBlue[f.cb] + f.luma;
            if (f.blue >= 0)
                f.p[0] = f.blue < 255 ? f.blue : 255;
            else
                f.p[0] = 0;
            f.green = chromaGreen1[f.cb] + chromaGreen2[f.cr] + f.luma;
            if (f.green >= 0)
                f.p[1] = f.green < 255 ? f.green : 255;
            else
                f.p[1] = 0;
            f.red = chromaRed[f.cr] + f.luma;
            if (f.red >= 0)
                f.p[2] = f.red < 255 ? f.red : 255;
            else
                f.p[2] = 0;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f5b10
struct ChannelMask
{
    int shift, bits;
    unsigned short overflow;
};
struct ColorConverter
{
    char pad[0x214];
    ChannelMask channels[3];
    unsigned short Pack(unsigned char *);
};
unsigned short ColorConverter::Pack(unsigned char *rgb)
{
    struct
    {
        unsigned short result, pad;
        int i;
        unsigned short value, pad2;
        unsigned char color[4];
    } f;
    f.value = 0;
    f.result = 0;
    f.color[0] = rgb[0];
    f.color[1] = rgb[1];
    f.color[2] = rgb[2];
    for (f.i = 0; f.i < 3; f.i++)
    {
        f.value = f.color[f.i];
        f.value >>= 8 - channels[f.i].bits - 1;
        f.value += 1;
        if (f.value & channels[f.i].overflow)
            f.value -= 1;
        f.value >>= 1;
        f.value <<= channels[f.i].shift;
        f.result = (f.result * 1) | f.value;
    }
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x4fd306
struct Surface;
struct SurfaceMethods
{
    void *slots[32];
    long(__stdcall *Unlock)(Surface *, void *);
};
struct Surface
{
    SurfaceMethods *vt;
};
struct RegisteredTexture
{
    int handle;
    Surface *surface;
    char reserved[20];
    int managed;
};
extern "C" const char textureLookupError[], textureUnlockError[];
struct TextureManager
{
    int reserved;
    long error;
    char pad[0xc70 - 8];
    RegisteredTexture textures[256];
    int count;
    void Record(long, const char *);
    long UnlockRegisteredTexture(int);
};
long TextureManager::UnlockRegisteredTexture(int handle)
{
    struct
    {
        int i, found;
    } f;
    f.found = -1;
    for (f.i = 0; f.i < count; f.i++)
    {
        if (textures[f.i].handle == handle)
        {
            f.found = f.i;
            break;
        }
    }
    if (f.found == -1)
    {
        error = 0x80070057;
        Record(error, textureLookupError);
        return error;
    }
    if (!textures[f.i].managed)
    {
        error = textures[f.i].surface->vt->Unlock(textures[f.i].surface, 0);
        if (error)
        {
            Record(error, textureUnlockError);
            return error;
        }
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4fd418
struct Palette;
struct PaletteMethods
{
    void *slots[6];
    long(__stdcall *SetEntries)(Palette *, unsigned, unsigned, unsigned, void *);
};
struct Palette
{
    PaletteMethods *vt;
};
struct Surface;
struct SurfaceMethods
{
    void *slots[20];
    long(__stdcall *GetPalette)(Surface *, Palette **);
    void *more[11];
    long(__stdcall *Unlock)(Surface *, void *);
};
struct Surface
{
    SurfaceMethods *vt;
};
struct RegisteredTexture
{
    int handle;
    Surface *surface;
    char reserved[20];
    int managed;
};
extern "C" const char textureLookupError[], textureUnlockError[];
struct TextureManager
{
    int reserved;
    long error;
    char pad[0xc70 - 8];
    RegisteredTexture textures[256];
    int count;
    void Record(long, const char *);
    long ChangeTexturePalette(int, void *, unsigned);
};
extern "C" const char paletteNull[], paletteMissing[], paletteGetError[], paletteSetError[];
long TextureManager::ChangeTexturePalette(int handle, void *entries, unsigned n)
{
    struct
    {
        Palette *p;
        int i, found;
    } f;
    if (!entries)
    {
        error = 0x80070057;
        Record(error, paletteNull);
        return error;
    }
    f.found = -1;
    for (f.i = 0; count + 0 > f.i; f.i++)
    {
        if (textures[f.i].handle == handle)
        {
            f.found = f.i;
            break;
        }
    }
    if (f.found == -1)
    {
        error = 0x80070057;
        Record(error, paletteMissing);
        return error;
    }
    error = textures[f.i].surface->vt->GetPalette(textures[f.i].surface, &f.p);
    if (error)
    {
        Record(error, paletteGetError);
        return error;
    }
    error = f.p->vt->SetEntries(f.p, 0, 0, n, entries);
    if (error)
    {
        Record(error, paletteSetError);
        return error;
    }
    return 0;
}
#endif
