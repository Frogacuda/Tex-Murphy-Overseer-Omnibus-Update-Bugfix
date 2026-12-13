#include "retail-resource.h"
#include "retail-bitmap-font.h"

extern "C" void AcquireFontIntensityTables();
extern "C" void ReleaseFontIntensityTables(int force);

AAFont::AAFont()
{
    loaded = 0;
    data = 0;
    AcquireFontIntensityTables();
}

AAFont::~AAFont()
{
    if (loaded) {
        delete [] (unsigned char*)data;
        data = 0;
    }
    ReleaseFontIntensityTables(0);
    loaded = 0;
}

int AAFont::PairWidth(unsigned short character, unsigned short following)
{
    int width = 0;
    if (character) {
        width += data->glyphs[character].width;
        if (following) {
            width += data->glyphs[character].rightSpacing;
            width += data->glyphs[following].leftSpacing;
        }
    }
    return width;
}

int AAFont::Attach(MovieFontData* packed, int id)
{
    data = packed;
    if (data->header != 0x0AAF0AAF) {
        packed = 0;
        loaded = 0;
        return loaded;
    }
    resourceId = id;
    data->glyphs[' '].width = data->glyphs[' '].width + data->glyphs[' '].leftSpacing + data->glyphs[' '].rightSpacing;
    data->glyphs[' '].leftSpacing = 0;
    data->glyphs[' '].rightSpacing = 0;
    loaded = 1;
    return loaded;
}

int AAFont::ResourceId() { return resourceId; }
int AAFont::DialogWidth() { return data->glyphs['0'].width - 1; }
int AAFont::DialogHeight() { return data->glyphs['0'].height; }

int AAFont::TextWidth(unsigned short* text)
{
    int width = 0;
    if (!text)
        return 0;
    while (*text) {
        width += data->glyphs[(unsigned char)*text].width;
        if (text[1])
            width += data->glyphs[(unsigned char)*text].rightSpacing;
        ++text;
        if (*text)
            width += data->glyphs[(unsigned char)*text].leftSpacing;
    }
    return width;
}



Font::Font() { bitmap = 0; }
Font::~Font()
{
    if (maskSurface)
        delete maskSurface;
    if (colorSurface)
        delete colorSurface;
    if (bitmap)
        delete [] bitmap;
}

int Font::TextWidth(char* text)
{
    int width = 0;
    for (; *text; ++text)
        width += widths[(unsigned char)*text];
    return width;
}

int Font::LabelWidth(char* text)
{
    int width = 0;
    for (; *text; ++text) {
        if (*text != '&')
            width += widths[(unsigned char)*text];
    }
    return width;
}

int AAFont::LabelWidth(char* text)
{
    int width = 0;
    unsigned char next;
    if (!text)
        return 0;
    while (*text) {
        if (text[1] == '&')
            next = (unsigned char)text[2];
        else
            next = (unsigned char)text[1];
        if (*text != '&') {
            width += data->glyphs[(unsigned char)*text].width;
            if (next) {
                width += data->glyphs[(unsigned char)*text].rightSpacing;
                width += data->glyphs[next].leftSpacing;
            }
        }
        ++text;
    }
    return width;
}

int AAFont::LabelWidth(unsigned short* text)
{
    int width = 0;
    unsigned char next;
    if (!text)
        return 0;
    while (*text) {
        if (text[1] == '&')
            next = (unsigned char)text[2];
        else
            next = (unsigned char)text[1];
        if (*text != '&') {
            width += data->glyphs[(unsigned char)*text].width;
            if (next) {
                width += data->glyphs[(unsigned char)*text].rightSpacing;
                width += data->glyphs[next].leftSpacing;
            }
        }
        ++text;
    }
    return width;
}
