#if CLIP_INTERPOLATED_VALUE
int ShadedLineSurface::ClipShadedLine(int& x1, int& x2, int& y1, int& y2, int& value1, int& value2)
#else
int FontDrawingSurface::ClipLine(int& x1, int& x2, int& y1, int& y2)
#endif
{
    const int left = 1, right = 2, above = 4, BottomBit = 8;
    int outcode1, endCode;
    for (;;) {
        outcode1 = endCode = 0;
        if (x1 < bounds.Left()) outcode1 |= left;
        if (x1 > bounds.Right()) outcode1 |= right;
        if (y1 < bounds.Top()) outcode1 |= above;
        if (y1 > bounds.Bottom()) outcode1 |= BottomBit;
        if (x2 < bounds.Left()) endCode |= left;
        if (x2 > bounds.Right()) endCode |= right;
        if (y2 < bounds.Top()) endCode |= above;
        if (y2 > bounds.Bottom()) endCode |= BottomBit;
        if (outcode1 & endCode) return 0;
        if (outcode1 | endCode) {
            if (outcode1 & left) {
#if CLIP_INTERPOLATED_VALUE
                value1 = ((RasterInterpolation*)this)->Interpolate(bounds.Left(), x1, x2, value1, value2);
#endif
                y1 = ((RasterClipMath*)this)->Interpolate(bounds.Left(), x1, x2, y1, y2);
                x1 = bounds.Left();
            }
            if (endCode & left) {
#if CLIP_INTERPOLATED_VALUE
                value2 = ((RasterInterpolation*)this)->Interpolate(bounds.Left(), x1, x2, value1, value2);
#endif
                y2 = ((RasterClipMath*)this)->Interpolate(bounds.Left(), x1, x2, y1, y2);
                x2 = bounds.Left();
            }
            if (outcode1 & right) {
#if CLIP_INTERPOLATED_VALUE
                value1 = ((RasterInterpolation*)this)->Interpolate(bounds.Right(), x1, x2, value1, value2);
#endif
                y1 = ((RasterClipMath*)this)->Interpolate(bounds.Right(), x1, x2, y1, y2);
                x1 = bounds.Right();
            }
            if (endCode & right) {
#if CLIP_INTERPOLATED_VALUE
                value2 = ((RasterInterpolation*)this)->Interpolate(bounds.Right(), x1, x2, value1, value2);
#endif
                y2 = ((RasterClipMath*)this)->Interpolate(bounds.Right(), x1, x2, y1, y2);
                x2 = bounds.Right();
            }
            if (outcode1 & above) {
#if CLIP_INTERPOLATED_VALUE
                value1 = ((RasterInterpolation*)this)->Interpolate(bounds.Top(), y1, y2, value1, value2);
#endif
                x1 = ((RasterClipMath*)this)->Interpolate(bounds.Top(), y1, y2, x1, x2);
                y1 = bounds.Top();
            }
            if (endCode & above) {
#if CLIP_INTERPOLATED_VALUE
                value2 = ((RasterInterpolation*)this)->Interpolate(bounds.Top(), y1, y2, value1, value2);
#endif
                x2 = ((RasterClipMath*)this)->Interpolate(bounds.Top(), y1, y2, x1, x2);
                y2 = bounds.Top();
            }
            if (outcode1 & BottomBit) {
#if CLIP_INTERPOLATED_VALUE
                value1 = ((RasterInterpolation*)this)->Interpolate(bounds.Bottom(), y1, y2, value1, value2);
#endif
                x1 = ((RasterClipMath*)this)->Interpolate(bounds.Bottom(), y1, y2, x1, x2);
                y1 = bounds.Bottom();
            }
            if (endCode & BottomBit) {
#if CLIP_INTERPOLATED_VALUE
                value2 = ((RasterInterpolation*)this)->Interpolate(bounds.Bottom(), y1, y2, value1, value2);
#endif
                x2 = ((RasterClipMath*)this)->Interpolate(bounds.Bottom(), y1, y2, x1, x2);
                y2 = bounds.Bottom();
            }
        } else {
            break;
        }
    }
    return 1;
}
