#include "retail-resource.h"
#include "window-layout.h"

#include "retail-fontsurface.h"

inline void AAFont::Set555(Canvas*& canvas)
{
    FontShade color = FontDrawingSurface::Color(canvas);
    for (int index = 0; index < 8; ++index) {
        shades[index].rgb555.red = color.rgb555.red * index / 8;
        shades[index].rgb555.green = color.rgb555.green * index / 8;
        shades[index].rgb555.blue = color.rgb555.blue * index / 8;
    }
}

inline void AAFont::Set565(Canvas*& canvas)
{
    FontShade color = FontDrawingSurface::Color(canvas);
    for (int index = 0; index < 8; ++index) {
        shades[index].rgb565.red = color.rgb565.red * index / 8;
        shades[index].rgb565.green = color.rgb565.green * index / 8;
        shades[index].rgb565.blue = color.rgb565.blue * index / 8;
    }
}

inline void AAFont::Set24(Canvas*& canvas)
{
    FontShade color = FontDrawingSurface::Color(canvas);
    for (int index = 0; index < 8; ++index) {
        shades[index].bgr.red = color.bgr.red * index / 8;
        shades[index].bgr.green = color.bgr.green * index / 8;
        shades[index].bgr.blue = color.bgr.blue * index / 8;
    }
}

inline void AAFont::Set32(Canvas*& canvas)
{
    FontShade color = FontDrawingSurface::Color(canvas);
    for (int index = 0; index < 8; ++index) {
        shades[index].xbgr.red = color.xbgr.red * index / 8;
        shades[index].xbgr.green = color.xbgr.green * index / 8;
        shades[index].xbgr.blue = color.xbgr.blue * index / 8;
    }
}

inline unsigned char* SkipGlyphRows(unsigned char* cursor, int rows, unsigned char& width)
{
    while (rows) {
        if ((*cursor | 0) == width)
            ++cursor;
        else {
            ++cursor;
            cursor += *cursor + 1;
        }
        --rows;
    }
    return cursor;
}

#define surface ((FontDrawingSurface*)canvas)

// The retail executable contains two separately compiled copies of the glyph
// walker. DrawLabel additionally selects a raster style for partially covered pixels.
#define DRAW_WITH_RASTER_STYLE 0
#include "retail-fontdraw.inl"
#undef DRAW_WITH_RASTER_STYLE
#define DRAW_WITH_RASTER_STYLE 1
#include "retail-fontdraw.inl"
#undef DRAW_WITH_RASTER_STYLE
#undef surface

FontPixel FontDrawingSurface::Plot(FontPixel pixel, FontPixel output, int count)
{
    // The retail raster kernel accepts its state and both pixel addresses in
    // registers. It advances ESI and EDI and updates the accumulator in EBX.
    __asm {
        pushad
        mov esi, pixel
        mov edi, output
        mov ecx, count
        push ebp
        mov ebp, this
        add ebp, 4
        mov eax, [ebp+08Ch]
        mov edx, [ebp+074h]
        mov ebx, [ebp+0E0h]
        call dword ptr [ebp+0C8h]
        mov [ebp+0E0h], ebx
        pop ebp
        mov output, edi
        mov pixel, esi
        popad
    }
    lastSource = pixel;
    rasterPosition = rasterAccumulator >> 16;
    return output;
}