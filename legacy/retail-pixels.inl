class SURFACE : public PixelSurfaceStorage {
public:
    SURFACE(int width, int height);
    SURFACE(int width, int height, void* pixels);
    SURFACE(int width, int height, int* rows, void* pixels);
    SURFACE(DirectDrawSurface* surface);
    SURFACE(PixelSurfaceStorage* original);
    ~SURFACE();
    PixelSurfaceStorage* CreateWithRows(int width, int height, int* rows, void* pixels);
    PixelSurfaceStorage* Create(int width, int height);
#if DEPTH == 16
    void PreparePalette();
#endif
#if DEPTH == 8
    void InitPalette();
    int CompareInk(int x, int y);
    int CompareAlternateInk(int x, int y);
#else
    void DrawLabel(char* text, int style);
#endif
    void ConvertPalette(RasterColor* colors, int count, int depth);
    FontPixel PixelAt(int x, int y);
    FontPixel Retreat(FontPixel pos, int count);
    FontPixel Advance(FontPixel pos, int count);
    FontPixel NextRow(FontPixel pos, int advanced);
    RasterColor ReadPixel(FontPixel pos);
    void PaletteInk(unsigned char index);
    RasterColor SetColor(BGR24 color);
    RasterColor SetComponents(int red, int green, int blue);
#if DEPTH == 8
    void CopyPalette(RasterColor* colors, int start, unsigned count);
    void DrawLabel(char* text, int style);
    int ColorDistance(const RasterColor* color, int red, int green, int blue);
    unsigned char ClosestColor(int red, int green, int blue);
    PaletteRGB GetPaletteRGB(unsigned char index);
#else
    PaletteRGB GetPaletteRGB(unsigned char index);
#endif
};

FontPixel SURFACE::PixelAt(int x, int y)
{
    FontPixel pos;
#if DEPTH == 24
    pos.address = (unsigned char*)((unsigned long)(RowOffsets()[y] + Pixels()) & ~0UL) + x * 2 + x;
#else
    pos.address = (unsigned char*)((unsigned long)(RowOffsets()[y] + Pixels()) & ~0UL) + x * PIXEL_BYTES;
#endif
    return pos;
}

FontPixel SURFACE::Retreat(FontPixel pos, int count)
{
    pos.address -= count * PIXEL_BYTES;
    return pos;
}

FontPixel SURFACE::Advance(FontPixel pos, int count)
{
    pos.address += count * PIXEL_BYTES;
    return pos;
}

FontPixel SURFACE::NextRow(FontPixel pos, int advanced)
{
#if PIXEL_BYTES == 1
    pos.address += pitch - advanced;
#else
    pos.address += pitch;
    pos.address -= advanced * PIXEL_BYTES;
#endif
    return pos;
}

RasterColor SURFACE::ReadPixel(FontPixel pos)
{
    RasterColor color;
#if DEPTH != 32
    color.value = 0;
#endif
#if DEPTH == 8
    color.index = *pos.address;
#elif DEPTH == 24
    color.bgr = *(BGR24*)pos.address;
#elif DEPTH == 32
    color.value = *(unsigned long*)pos.address;
#else
    color.word = *(unsigned short*)pos.address;
#endif
    return color;
}

void SURFACE::PaletteInk(unsigned char index)
{
    ink.value = 0;
#if DEPTH == 8
    ink.index = index;
#elif DEPTH == 16 || DEPTH == 15
    ink.word = palette[index].word;
#else
    ink.bgr = palette[index].bgr;
#if DEPTH == 32
    if (shifted) ink.value <<= 8;
#endif
#endif
}

RasterColor SURFACE::SetColor(BGR24 color)
{
    ink.value = 0;
#if DEPTH == 8
    ink.index = ClosestColor(color.red, color.green, color.blue);
#elif DEPTH == 16
    ink.rgb565.red = color.red >> 3;
    ink.rgb565.green = color.green >> 2;
    ink.rgb565.blue = color.blue >> 3;
#elif DEPTH == 15
    ink.rgb555.red = color.red >> 3;
    ink.rgb555.green = color.green >> 3;
    ink.rgb555.blue = color.blue >> 3;
#else
    ink.bgr = color;
#if DEPTH == 32
    if (shifted) ink.value <<= 8;
#endif
#endif
    return ink;
}

RasterColor SURFACE::SetComponents(int red, int green, int blue)
{
    ink.value = 0;
#if DEPTH == 8
    ink.index = ClosestColor(red, green, blue);
#elif DEPTH == 16
    ink.rgb565.red = red >> 3;
    ink.rgb565.green = green >> 2;
    ink.rgb565.blue = blue >> 3;
#elif DEPTH == 15
    ink.rgb555.red = red >> 3;
    ink.rgb555.green = green >> 3;
    ink.rgb555.blue = blue >> 3;
#else
    ink.bgr.red = red;
    ink.bgr.green = green;
    ink.bgr.blue = blue;
#if DEPTH == 32
    if (shifted) ink.value <<= 8;
#endif
#endif
    return ink;
}

#if DEPTH == 8
PaletteRGB SURFACE::GetPaletteRGB(unsigned char index)
{
    return *(PaletteRGB*)&palette[index];
}

void SURFACE::DrawLabel(char* text, int style)
{
}

void SURFACE::CopyPalette(RasterColor* colors, int start, unsigned count)
{
    if (&palette[start] != colors)
        memcpy(&palette[start], colors, count * sizeof(RasterColor));
}

unsigned char SURFACE::ClosestColor(int red, int green, int blue)
{
    struct {
        int bestIndex, index, bestDistance, distance;
        RasterColor* next;
    } search;
    search.next = palette;
    search.bestIndex = 0;
    search.bestDistance = ColorDistance(search.next++, red, green, blue);
    for (search.index = 1; search.index < 256; ++search.index) {
        search.distance = ColorDistance(search.next++, red, green, blue);
        if ((search.distance & ~0) < search.bestDistance) {
            search.bestDistance = search.distance;
            search.bestIndex = search.index;
        }
    }
    return (unsigned char)search.bestIndex;
}

int SURFACE::ColorDistance(const RasterColor* color, int red, int green, int blue)
{
    struct { int green, red, blue; } delta;
    switch (paletteDepth) {
    case 15:
        delta.red = red - (color->rgb555.red << 3);
        delta.green = green - (color->rgb555.green << 3);
        delta.blue = blue - (color->rgb555.blue << 3);
        break;
    case 16:
        delta.red = red - (color->rgb565.red << 3);
        delta.green = green - (color->rgb565.green << 2);
        delta.blue = blue - (color->rgb565.blue << 3);
        break;
    case 18:
        delta.red = red - color->bgr.blue;
        delta.green = green - color->bgr.green;
        delta.blue = blue - color->bgr.red;
        break;
    case 24:
        delta.red = red - color->bgr.red;
        delta.green = green - color->bgr.green;
        delta.blue = blue - color->bgr.blue;
        break;
    case 32:
        delta.red = red - color->bgr.red;
        delta.green = green - color->bgr.green;
        delta.blue = blue - color->bgr.blue;
        break;
    }
    return delta.red * delta.red + delta.blue * delta.blue + ((delta.green * delta.green) & ~0);
}
#else
PaletteRGB SURFACE::GetPaletteRGB(unsigned char index)
{
    PaletteRGB result = { 0 };
    if (palette) {
#if DEPTH == 15
        result.red = palette[index].rgb555.red << 1;
        result.green = palette[index].rgb555.green << 1;
        result.blue = palette[index].rgb555.blue << 1;
#elif DEPTH == 16
        result.red = palette[index].rgb565.red << 1;
        result.green = palette[index].rgb565.green;
        result.blue = palette[index].rgb565.blue << 1;
#else
        result.red = palette[index].bgr.red >> 2;
        result.green = palette[index].bgr.green >> 2;
        result.blue = palette[index].bgr.blue >> 2;
#endif
    }
    return result;
}
#endif
#define CACHE_NAME_(n) rasterCache##n
#define CACHE_NAME(n) CACHE_NAME_(n)

SURFACE::SURFACE(int width, int height) : PixelSurfaceStorage(width, height, DEPTH)
{
    rasterCache = CACHE_NAME(DEPTH);
    RasterMode(0, -1);
#if DEPTH == 8
    InitPalette();
#elif DEPTH == 16
    SURFACE::PreparePalette();
#endif
    ClearSurface();
}

SURFACE::SURFACE(int width, int height, void* pixels) : PixelSurfaceStorage(width, height, DEPTH, pixels)
{
    rasterCache = CACHE_NAME(DEPTH);
    RasterMode(0, -1);
#if DEPTH == 8
    InitPalette();
#elif DEPTH == 16
    SURFACE::PreparePalette();
#endif
}

SURFACE::SURFACE(int width, int height, int* rows, void* pixels) : PixelSurfaceStorage(width, height, DEPTH, rows, pixels)
{
    rasterCache = CACHE_NAME(DEPTH);
    RasterMode(0, -1);
#if DEPTH == 8
    InitPalette();
#elif DEPTH == 16
    SURFACE::PreparePalette();
#endif
}

SURFACE::SURFACE(DirectDrawSurface* surface) : PixelSurfaceStorage(surface)
{
    rasterCache = CACHE_NAME(DEPTH);
    RasterMode(0, -1);
#if DEPTH == 16
    SURFACE::PreparePalette();
#endif
}

SURFACE::SURFACE(PixelSurfaceStorage* original) : PixelSurfaceStorage(original)
{
    rasterCache = CACHE_NAME(DEPTH);
    RasterMode(0, -1);
#if DEPTH == 16
    SURFACE::PreparePalette();
#endif
}

SURFACE::~SURFACE() {}

PixelSurfaceStorage* SURFACE::Create(int width, int height)
{
    return new SURFACE(width, height);
}

PixelSurfaceStorage* SURFACE::CreateWithRows(int width, int height, int* rows, void* pixels)
{
    return new SURFACE(width, height, rows, pixels);
}
#undef CACHE_NAME
#undef CACHE_NAME_
