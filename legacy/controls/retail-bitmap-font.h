#pragma once

#include "retail-font-pixel.h"
class Rect;
class Font;
class AAFont;
class FontBitmapSurface {
    unsigned char unknown04[0x48];
    int penX, penY;
    unsigned char unknown54[0x10];
    Font* bitmapFont;
    AAFont* antialiasedFont;
    unsigned char unknown6C[0x24];
    FontShade ink;
    FontShade Ink() { return ink; }
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
public:
    virtual ~FontBitmapSurface();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void DrawBitmapLabel(char* text, int style);
    void DrawBitmapLabelAt(int x, int y, char* text);
    void DrawBitmapText(int x, int y, char* text);
    void DrawAntialiasedText(unsigned short* text, int style);
    void Blit(int x, int y, FontBitmapSurface* source, Rect area);
};

#pragma pack(push, 1)
class Font {
    friend class Resource32;
    friend class FontBitmapSurface;
    char name[13];
    int resourceId;
    short averageWidth, height;
    unsigned short pitch;
    unsigned char bitmapHeight;
    unsigned short glyphOffsets[256];
    unsigned char widths[256];
    unsigned char unknown318;
    FontBitmapSurface* colorSurface;
    FontBitmapSurface* maskSurface;
    unsigned char* bitmap;
public:
    static Font* LoadFile(char* path);
    static Font* FindFile(char* path);
    static void ReleaseCached(Font* font);
    static void ClearCache();
    Font();
    ~Font();
    int TextWidth(char* text);
    int LabelWidth(char* text);
};
#pragma pack(pop)
