#if DRAW_WITH_RASTER_STYLE
void AAFont::DrawLabel(Canvas* canvas, char* text, int style, int rasterStyle)
#else
void AAFont::DrawText(Canvas* canvas, char* text, int style)
#endif
{
    if (!loaded)
        return;
    struct {
        int savedY, savedX;
        unsigned char* runs;
        unsigned leftSkip, offset;
        FontClip clip;
        FontPixel pos;
        int skipRows;
        unsigned char glyphWidth;
        unsigned travel, column;
        int clipped;
        unsigned zeroes, remaining, width;
        int height, rows, underlineX, underlineWidth;
    } paint;
    paint.underlineX = -1;
#if DRAW_WITH_RASTER_STYLE
    if (rasterStyle == -1) {
        canvas->SetRasterMode(0, -1);
    } else {
        switch (rasterStyle) {
        case 1: canvas->SetRasterMode(5, 0); break;
        case 2: canvas->SetRasterMode(5, 32); break;
        case 3: canvas->SetRasterMode(5, 24); break;
        case 4: canvas->SetRasterMode(5, 16); break;
        case 5: canvas->SetRasterMode(5, 8); break;
        }
    }
#else
    canvas->SetRasterMode(0, -1);
#endif
    switch (surface->Depth()) {
    case 15:
        blend = (FontBlend)BlendRGB555;
        Set555(canvas);
        break;
    case 16:
        blend = (FontBlend)BlendRGB565;
        Set565(canvas);
        break;
    case 24:
        blend = (FontBlend)BlendBGR24;
        Set24(canvas);
        break;
    case 32:
        if (surface->shifted32) {
            blend = (FontBlend)BlendXBGR32;
            Set32(canvas);
        } else {
            blend = (FontBlend)BlendBGR24;
            Set24(canvas);
        }
        break;
    default:
        return;
    }
    paint.height = data->glyphs[0].height;
    FontDrawingSurface::Clip(canvas, paint.clip);
    paint.clipped = 0;
    if (surface->y < paint.clip.Top()) {
        paint.skipRows = paint.clip.Top() - surface->y;
        paint.clipped = 1;
        paint.height -= paint.skipRows;
        if (paint.height <= 0)
            return;
    } else {
        paint.skipRows = 0;
    }
    if ((surface->y & ~0) + paint.height - 1 > paint.clip.Bottom()) {
        paint.height = paint.clip.Bottom() - surface->y + 1 - paint.skipRows;
        paint.clipped = 1;
    }
    if (paint.height <= 0)
        return;
    if (surface->x < paint.clip.Left()) {
        paint.leftSkip = paint.clip.Left() - surface->x;
        paint.clipped = 1;
    } else {
        paint.leftSkip = 0;
    }
    if (style)
        paint.width = LabelWidth(text);
    else
        paint.width = TextWidth(text);
    if (surface->x + paint.width - 1 > (unsigned)paint.clip.Right()) {
        paint.width = paint.clip.Right() - surface->x + 1;
        paint.clipped = 1;
    }
    if (!paint.clipped) {
        while (*text) {
            if (style) {
                while (*text == '&') {
                    paint.underlineX = surface->x;
                    paint.underlineWidth = (data->glyphs[(unsigned char)text[1]].width & ~0) + data->glyphs[(unsigned char)text[1]].rightSpacing;
                    ++text;
                }
            }
            if (!text)
                return;
            paint.rows = data->glyphs[(unsigned char)*text].height;
            paint.glyphWidth = data->glyphs[(unsigned char)*text].width;
            paint.runs = data->glyphs[(unsigned char)*text].offset + (unsigned char*)(data + 1);
            paint.pos = surface->PixelAt(surface->x, surface->y);
            if (*text == ' ')
                paint.rows = 0;
            while (paint.rows) {
                if (*paint.runs == paint.glyphWidth) {
                    paint.pos = FontDrawingSurface::Below(paint.pos, surface->stride);
                    --paint.rows;
                    ++paint.runs;
                    continue;
                }
                paint.travel = *paint.runs;
                paint.pos = surface->Advance(paint.pos, *paint.runs++);
                paint.remaining = *paint.runs++;
                paint.travel += paint.remaining;
                paint.column = 0;
                while (paint.remaining) {
                    if (!*paint.runs) {
                        paint.zeroes = 0;
                        do {
                            ++paint.zeroes;
                            --paint.remaining;
                            ++paint.runs;
                        } while (!*paint.runs && paint.remaining);
                        paint.pos = surface->Advance(paint.pos, paint.zeroes);
                    } else if (*paint.runs < 7) {
#if DRAW_WITH_RASTER_STYLE
                        if (rasterStyle == -1) {
#endif
                            blend(shades[*paint.runs], *paint.runs, paint.pos);
                            paint.pos = surface->Advance(paint.pos, 1);
#if DRAW_WITH_RASTER_STYLE
                        } else {
                            paint.pos = surface->Plot(paint.pos, paint.pos, 1);
                        }
#endif
                        --paint.remaining;
                        ++paint.runs;
                    } else {
                        paint.pos = surface->Plot(paint.pos, paint.pos, 1);
                        --paint.remaining;
                        ++paint.runs;
                    }
                }
                --paint.rows;
                paint.pos = surface->NextRow(paint.pos, paint.travel);
            }
            surface->x += data->glyphs[(unsigned char)*text].width;
            surface->x += data->glyphs[(unsigned char)*text].rightSpacing;
            ++text;
            surface->x += data->glyphs[(unsigned char)*text].leftSpacing;
        }
    } else {
        paint.offset = 0;
        while (*text) {
            if (style) {
                while (*text == '&') {
                    paint.underlineX = surface->x;
                    paint.underlineWidth = data->glyphs[(unsigned char)text[1]].width;
                    ++text;
                }
            }
            if (!text)
                return;
            paint.rows = paint.height;
            paint.glyphWidth = data->glyphs[(unsigned char)*text].width;
            paint.runs = data->glyphs[(unsigned char)*text].offset + (unsigned char*)(data + 1);
            paint.pos = surface->PixelAt(surface->x, surface->y + paint.skipRows);
            paint.runs = SkipGlyphRows(paint.runs, paint.skipRows, paint.glyphWidth);
            if (*text == ' ')
                paint.rows = 0;
            while (paint.rows) {
                paint.column = paint.offset;
                if (*paint.runs == paint.glyphWidth) {
                    paint.pos = FontDrawingSurface::Below(paint.pos, surface->stride);
                    --paint.rows;
                    ++paint.runs;
                    continue;
                }
                paint.travel = *paint.runs;
                paint.column += paint.travel;
                paint.pos = surface->Advance(paint.pos, *paint.runs++);
                paint.remaining = *paint.runs++;
                paint.travel += paint.remaining;
                while (paint.remaining) {
                    if (!*paint.runs) {
                        paint.pos = surface->Advance(paint.pos, 1);
                        ++paint.column;
                    } else if (*paint.runs < 7) {
                        if ((paint.column & ~0U) >= paint.leftSkip && paint.column < paint.width)
                            blend(shades[*paint.runs], *paint.runs, paint.pos);
                        paint.pos = surface->Advance(paint.pos, 1);
                        ++paint.column;
                    } else {
                        if ((paint.column & ~0U) >= paint.leftSkip && paint.column < paint.width)
                            paint.pos = surface->Plot(paint.pos, paint.pos, 1);
                        else
                            paint.pos = surface->Advance(paint.pos, 1);
                        ++paint.column;
                    }
                    --paint.remaining;
                    ++paint.runs;
                }
                --paint.rows;
                paint.pos = surface->NextRow(paint.pos, paint.travel);
            }
            surface->x += data->glyphs[(unsigned char)*text].width;
            paint.offset += data->glyphs[(unsigned char)*text].width;
            surface->x += data->glyphs[(unsigned char)*text].rightSpacing;
            paint.offset += data->glyphs[(unsigned char)*text].rightSpacing;
            ++text;
            surface->x += data->glyphs[(unsigned char)*text].leftSpacing;
            paint.offset += data->glyphs[(unsigned char)*text].leftSpacing;
        }
    }
    if (paint.underlineX > 0) {
        paint.savedX = surface->x;
        paint.savedY = surface->y;
        surface->x = paint.underlineX;
        surface->y += data->glyphs[0].height - 1;
        surface->LineTo(surface->x + paint.underlineWidth - 1, surface->y);
        if (data->glyphs[0].height > 24) {
            surface->x = paint.underlineX;
            --surface->y;
            surface->LineTo(surface->x + paint.underlineWidth - 1, surface->y);
        }
        surface->x = paint.savedX;
        surface->y = paint.savedY;
    }
}
