#pragma once
#include "retail-font-pixel.h"
class Canvas;

struct FontClip {
    int left, top, right, bottom;
    int Left() { return left; }
    int Top() { return top; }
    int Right() { return right; }
    int Bottom() { return bottom; }
};

// Partial view of the Canvas pixel operations used by both text renderers.
class FontDrawingSurface {
public:
    virtual void Reserved0();
    virtual FontPixel PixelAt(int x, int y);
    virtual FontPixel Retreat(FontPixel pixel, int count);
    virtual FontPixel Advance(FontPixel pixel, int count);
    virtual FontPixel NextRow(FontPixel pixel, int advanced);
    unsigned char unknown04[0xC];
    int depth, stride;
    int originX, originY;
    FontClip bounds;
    unsigned char unknown30[0x14];
    void* pixels;
    unsigned char unknown48[4];
    int x, y;
    unsigned char unknown54[8];
    short pattern;
    unsigned char unknown5E[0x32];
    FontShade color;
    unsigned char unknown94[0x14];
    int rasterPosition;
    unsigned char unknownAC[0x1c];
    int shifted32;
    unsigned char unknownCC[0x18];
    int rasterAccumulator, rasterParameter;
    FontPixel lastSource;
    int Depth() { return depth; }
    static FontShade Color(Canvas*& target) { return ((FontDrawingSurface*)target)->color; }
    static void Clip(Canvas*& target, FontClip& result) { result = ((FontDrawingSurface*)target)->bounds; }
    FontPixel Plot(FontPixel pixel, FontPixel output, int count);
    int ClipLine(int& startX, int& endX, int& startY, int& endY);
    void LineTo(int x, int y);
    static FontPixel Above(FontPixel pixel, int stride) {
        pixel.address -= stride;
        return pixel;
    }
    static FontPixel Below(FontPixel pixel, int stride) {
        pixel.address += stride;
        return pixel;
    }
};

