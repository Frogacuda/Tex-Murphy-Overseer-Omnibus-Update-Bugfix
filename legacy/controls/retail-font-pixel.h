#pragma once

struct RGB555 {
    unsigned short blue : 5, green : 5, red : 5, reserved : 1;
};
struct RGB565 {
    unsigned short blue : 5, green : 6, red : 5;
};
struct BGR24 { unsigned char blue, green, red; };
struct XBGR32 { unsigned char unused, blue, green, red; };

union FontShade {
    unsigned long value;
    RGB555 rgb555;
    RGB565 rgb565;
    BGR24 bgr;
    XBGR32 xbgr;
};
struct FontPixel { unsigned char* address; };
typedef void (__cdecl *FontBlend)(FontShade, unsigned char, FontPixel);
extern "C" void BlendRGB555(RGB555, unsigned char, RGB555*);
extern "C" void BlendRGB565(RGB565, unsigned char, RGB565*);
extern "C" void BlendBGR24(BGR24, unsigned char, BGR24*);
extern "C" void BlendXBGR32(XBGR32, unsigned char, XBGR32*);
