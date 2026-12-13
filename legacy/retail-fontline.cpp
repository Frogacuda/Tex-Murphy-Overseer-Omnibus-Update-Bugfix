#include "retail-fontsurface.h"

extern "C" int IntegerSign(int value);
extern "C" int IntegerMagnitude(int value);
extern "C" unsigned char RotatePatternBit(unsigned short* pattern);

// The shallow-line path reserves two unreferenced stack words before its
// first row-step temporary in the DVD build.
static inline FontPixel NextShallowRow(FontPixel pixel, int stride)
{
    int reserved[2];
    pixel.address += stride;
    return pixel;
}

void FontDrawingSurface::LineTo(int endX, int endY)
{
    struct {
        int deltaY, deltaX, stepY, startY, stepX, currentY, currentX, startX;
        short pattern;
        int error, dy, dx;
        FontPixel pos;
    } line;
    line.pattern = pattern;
    if (!pixels)
        return;
    line.startX = x;
    line.startY = y;
    x = endX;
    y = endY;
    line.startX += originX;
    line.startY += originY;
    endX += originX;
    endY += originY;
    if (!ClipLine(line.startX, endX, line.startY, endY))
        return;
    line.deltaX = endX - line.startX;
    line.dx = IntegerMagnitude(line.deltaX);
    line.stepX = IntegerSign(line.deltaX);
    line.deltaY = endY - line.startY;
    line.dy = IntegerMagnitude(line.deltaY);
    line.stepY = IntegerSign(line.deltaY);
    line.currentX = line.startX;
    line.currentY = line.startY;

    if (!line.dy && line.pattern == -1) {
        line.pos = PixelAt(line.currentX < endX ? line.currentX : endX, line.currentY);
        ++line.dx;
        line.pos = Plot(line.pos, line.pos, line.dx);
    } else if (!line.dx && line.pattern == -1) {
        line.pos = PixelAt(line.currentX, line.currentY < endY ? line.currentY : endY);
        ++line.dy;
        for (line.currentY = 0; line.currentY < (line.dy & ~0);
             ++line.currentY, line.pos = NextRow(line.pos, 1)) {
            line.pos = Plot(line.pos, line.pos, 1);
        }
    } else if ((line.dy & ~0) < line.dx) {
        line.dx <<= 1;
        line.dy <<= 1;
        line.pos = PixelAt(line.currentX, line.currentY);
        line.error = line.dy - (line.dx >> 1);
        for (;;) {
            if (RotatePatternBit((unsigned short*)&line.pattern))
                line.pos = Plot(line.pos, line.pos, 1);
            else
                line.pos = Advance(line.pos, 1);
            if (line.currentX == endX)
                break;
            if (line.error >= 0) {
                if (line.stepY > 0)
                    line.pos = NextShallowRow(line.pos, stride);
                else
                    line.pos = Above(line.pos, stride);
                line.error -= line.dx;
            }
            if (line.stepX < 0)
                line.pos = Retreat(line.pos, 2);
            line.currentX += line.stepX;
            line.error += line.dy;
        }
    } else {
        line.dx <<= 1;
        line.dy <<= 1;
        line.pos = PixelAt(line.currentX, line.currentY);
        line.error = line.dx - (line.dy >> 1);
        for (;;) {
            if (RotatePatternBit((unsigned short*)&line.pattern))
                line.pos = Plot(line.pos, line.pos, 1);
            else
                line.pos = Advance(line.pos, 1);
            if (line.currentY == endY)
                break;
            if (line.error >= 0) {
                if (line.stepX < 0)
                    line.pos = Retreat(line.pos, 2);
                line.error -= line.dy;
            } else {
                line.pos = Retreat(line.pos, 1);
            }
            if (line.stepY > 0)
                line.pos = Below(line.pos, stride);
            else
                line.pos = Above(line.pos, stride);
            line.currentY += line.stepY;
            line.error += line.dx;
        }
    }
}

class RasterClipMath {
public:
    int Interpolate(int coordinate, int start, int end, int first, int last);
};

int RasterClipMath::Interpolate(int coordinate, int start, int end, int first, int last)
{
    if (end == start)
        return first;
    if (start < coordinate)
        return ((coordinate - start) & ~0) * (last - first) / (end - start) + first;
    else
        return ((coordinate - end) & ~0) * (first - last) / (start - end) + last;
}

class RasterInterpolation {
public:
    int Interpolate(int coordinate, int start, int end, int first, int last);
};

class ShadedLineSurface : public FontDrawingSurface {
public:
    int ClipShadedLine(int& x1, int& x2, int& y1, int& y2, int& value1, int& value2);
};

#define CLIP_INTERPOLATED_VALUE 0
#include "retail-clipline.inl"
#undef CLIP_INTERPOLATED_VALUE
#define CLIP_INTERPOLATED_VALUE 1
#include "retail-clipline.inl"
#undef CLIP_INTERPOLATED_VALUE
