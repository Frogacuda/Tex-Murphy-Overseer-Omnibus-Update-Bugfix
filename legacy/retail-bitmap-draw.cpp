#include "retail-bitmap-font.h"
#include "retail-resource.h"
#include "retail-fontsurface.h"
#include "window-layout.h"

extern "C" FontShade bitmapTextInk;

void FontBitmapSurface::DrawAntialiasedText(unsigned short* text, int style)
{
    if (!antialiasedFont)
        return;
    antialiasedFont->DrawText((Canvas*)this, text, style);
}

void FontBitmapSurface::DrawBitmapText(int x, int y, char* text)
{
    if (!bitmapFont)
        return;
    bitmapTextInk = Ink();
    for (; *text; ++text) {
        Blit(x, y, bitmapFont->maskSurface,
             Rect(bitmapFont->glyphOffsets[(unsigned char)*text], 0,
                  bitmapFont->widths[(unsigned char)*text] + bitmapFont->glyphOffsets[(unsigned char)*text] - 1,
                  bitmapFont->height - 1, 1));
        x += bitmapFont->widths[(unsigned char)*text];
    }
}

void FontBitmapSurface::DrawBitmapLabel(char* text, int style)
{
    struct { int y, x; unsigned char underline; } previous;
    previous.underline = 0;
    if (!bitmapFont)
        return;
    for (; *text; ++text) {
        if (*text != '&' && style) {
            Blit(penX, penY, bitmapFont->maskSurface,
                 Rect(bitmapFont->glyphOffsets[(unsigned char)*text], 0,
                      bitmapFont->widths[(unsigned char)*text] + bitmapFont->glyphOffsets[(unsigned char)*text] - 1,
                      bitmapFont->height - 1, 1));
            if (previous.underline) {
                previous.y = penY;
                previous.x = penX;
                penY += bitmapFont->height - 1;
                ((FontDrawingSurface*)this)->LineTo(bitmapFont->widths[(unsigned char)*text] + penX - 2, penY);
                penY = previous.y;
                penX = previous.x;
                previous.underline = 0;
            }
            penX += bitmapFont->widths[(unsigned char)*text];
        } else {
            previous.underline = 1;
        }
    }
}

void FontBitmapSurface::DrawBitmapLabelAt(int x, int y, char* text)
{
    struct { int y, x; } previous;
    previous.x = penX;
    previous.y = penY;
    penX = x;
    penY = y;
    DrawBitmapLabel(text, 1);
    penX = previous.x;
    penY = previous.y;
}