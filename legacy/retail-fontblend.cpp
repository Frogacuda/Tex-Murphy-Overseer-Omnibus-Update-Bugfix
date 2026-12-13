#include "retail-resource.h"

extern "C" unsigned char* fontIntensityTables[8];
extern "C" char narrowFontText[256];
extern "C" unsigned __cdecl wcslen(const unsigned short*);

extern "C" void BlendRGB555(RGB555 color, unsigned char coverage, RGB555* pixel)
{
    RGB555 background = *pixel;
    RGB555 result;
    unsigned char alpha = 8 - coverage;
    result.red = fontIntensityTables[alpha & ~0U][background.red] + color.red;
    result.green = fontIntensityTables[alpha & ~0U][background.green] + color.green;
    result.blue = fontIntensityTables[alpha & ~0U][background.blue] + color.blue;
    *pixel = result;
}

extern "C" void BlendRGB565(RGB565 color, unsigned char coverage, RGB565* pixel)
{
    RGB565 background = *pixel;
    RGB565 result;
    unsigned char alpha = 8 - coverage;
    result.red = fontIntensityTables[alpha][background.red] + color.red;
    result.green = fontIntensityTables[alpha][background.green] + color.green;
    result.blue = fontIntensityTables[alpha][background.blue] + color.blue;
    *pixel = result;
}

extern "C" void BlendBGR24(BGR24 color, unsigned char coverage, BGR24* pixel)
{
    BGR24 background = *pixel;
    BGR24 output;
    unsigned char remaining = 8 - coverage;
    output.red = fontIntensityTables[remaining][background.red] + color.red;
    output.green = fontIntensityTables[remaining][background.green] + color.green;
    output.blue = fontIntensityTables[remaining][background.blue] + color.blue;
    *pixel = output;
}

extern "C" void BlendXBGR32(XBGR32 color, unsigned char coverage, XBGR32* pixel)
{
    XBGR32 background = *pixel;
    XBGR32 output;
    unsigned char remaining = 8 - coverage;
    output.red = fontIntensityTables[remaining][background.red] + color.red;
    output.green = fontIntensityTables[remaining][background.green] + color.green;
    output.blue = fontIntensityTables[remaining][background.blue] + color.blue;
    output.unused = 0;
    *pixel = output;
}

void AAFont::DrawText(Canvas* canvas, unsigned short* text, int style)
{
    if (wcslen(text) >= 256)
        return;
    char* dest = narrowFontText;
    while (*text) {
        *dest = (char)*text;
        ++dest;
        ++text;
    }
    *dest = 0;
    DrawText(canvas, narrowFontText, style);
}

void AAFont::DrawLabel(Canvas* canvas, unsigned short* text, int style, int)
{
    if (wcslen(text) >= 256)
        return;
    char* dest = narrowFontText;
    while (*text) {
        *dest = (char)*text;
        ++dest;
        ++text;
    }
    *dest = 0;
    DrawLabel(canvas, narrowFontText, style, -1);
}
