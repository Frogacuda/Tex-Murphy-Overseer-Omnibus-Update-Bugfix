#include "retail-font-pixel.h"

struct PaletteRGB { unsigned char red, green, blue; };
extern "C" void* __cdecl memcpy(void*, const void*, unsigned);
#pragma intrinsic(memcpy)

struct RasterColor {
    union {
        unsigned long value;
        unsigned short word;
        unsigned char index;
        BGR24 bgr;
        RGB555 rgb555;
        RGB565 rgb565;
    };
};

struct DirectDrawSurface;
class PixelSurfaceStorage {
public:
    virtual void PreparePalette();
    virtual FontPixel PixelAt(int x, int y);
    virtual FontPixel Retreat(FontPixel pos, int count);
    virtual FontPixel Advance(FontPixel pos, int count);
    virtual FontPixel NextRow(FontPixel pos, int advanced);
    virtual RasterColor ReadPixel(FontPixel pos);
    virtual PixelSurfaceStorage* CreateWithRows(int width, int height, int* rows, void* pixels);
    virtual PixelSurfaceStorage* Create(int width, int height);
    virtual ~PixelSurfaceStorage();
    virtual void PaletteInk(unsigned char index);
    virtual RasterColor SetComponents(int red, int green, int blue);
    virtual RasterColor SetColor(BGR24 color);
    virtual int CompareInk(int x, int y);
    virtual int CompareAlternateInk(int x, int y);
    virtual void DrawLabel(char* text, int style);
    virtual void DrawBitmapRun();
    virtual PaletteRGB GetPaletteRGB(unsigned char index);
    virtual void CopyPalette(RasterColor* colors, int start, unsigned count);
    virtual void ConvertPalette(RasterColor* colors, int count, int depth);
    PixelSurfaceStorage(int width, int height, int depth);
    PixelSurfaceStorage(int width, int height, int depth, void* pixels);
    PixelSurfaceStorage(int width, int height, int depth, int* rows, void* pixels);
    PixelSurfaceStorage(DirectDrawSurface* surface);
    PixelSurfaceStorage(PixelSurfaceStorage* original);
    void RasterMode(int mode, int parameter);
    void ClearSurface();
protected:
    unsigned char unknown04[0x10];
    int pitch;
    unsigned char unknown18[0x2C];
    unsigned char* pixels;
    int* rowOffsets;
    unsigned char unknown4C[0x24];
    int paletteDepth;
    unsigned char unknown74[0x14];
    void** rasterCache;
    unsigned char unknown8C[4];
    RasterColor ink;
    RasterColor* palette;
    unsigned char unknown98[0x30];
    int shifted;
    unsigned char unknownCC[0x2C];
    unsigned char* Pixels() { return pixels; }
    int* RowOffsets() { return rowOffsets; }
};
extern "C" {
    extern void* rasterCache8[];
    extern void* rasterCache32[];
    extern void* rasterCache24[];
    extern void* rasterCache16[];
    extern void* rasterCache15[];
}
// Pixel formats and their retail virtual table order.

#define SURFACE PixelSurface8
#define DEPTH 8
#define PIXEL_BYTES 1
#include "retail-pixels.inl"
#undef PIXEL_BYTES
#undef DEPTH
#undef SURFACE

#define SURFACE PixelSurface32
#define DEPTH 32
#define PIXEL_BYTES 4
#include "retail-pixels.inl"
#undef PIXEL_BYTES
#undef DEPTH
#undef SURFACE

#define SURFACE PixelSurface24
#define DEPTH 24
#define PIXEL_BYTES 3
#include "retail-pixels.inl"
#undef PIXEL_BYTES
#undef DEPTH
#undef SURFACE

#define SURFACE PixelSurface16
#define DEPTH 16
#define PIXEL_BYTES 2
#include "retail-pixels.inl"
#undef PIXEL_BYTES
#undef DEPTH
#undef SURFACE

#define SURFACE PixelSurface15
#define DEPTH 15
#define PIXEL_BYTES 2
#include "retail-pixels.inl"
#undef PIXEL_BYTES
#undef DEPTH
#undef SURFACE
