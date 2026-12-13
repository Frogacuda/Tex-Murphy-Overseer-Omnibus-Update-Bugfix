// TGAImage::DecodeGIF, which wraps decoded pixels in a surface of the
// right depth. Compiled with /GX for the surface constructors.
#include "window-layout.h"

// Unused enums; they keep this unit's exception labels apart from
// the other /GX units (see RESULTS.md).
enum DecodeTag0 { DecodeTag0Value };
enum DecodeTag1 { DecodeTag1Value };
enum DecodeTag2 { DecodeTag2Value };
enum DecodeTag3 { DecodeTag3Value };
enum DecodeTag4 { DecodeTag4Value };
enum DecodeTag5 { DecodeTag5Value };
enum DecodeTag6 { DecodeTag6Value };
enum DecodeTag7 { DecodeTag7Value };
enum DecodeTag8 { DecodeTag8Value };
enum DecodeTag9 { DecodeTag9Value };
enum DecodeTag10 { DecodeTag10Value };
enum DecodeTag11 { DecodeTag11Value };
enum DecodeTag12 { DecodeTag12Value };
enum DecodeTag13 { DecodeTag13Value };
enum DecodeTag14 { DecodeTag14Value };
enum DecodeTag15 { DecodeTag15Value };

class CursorImage {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
public:
    virtual void SetPalette(unsigned char* palette, int first, int count);
};

class PixelSurface8 {
    unsigned char storage[0xF8];
public:
    PixelSurface8(int width, int height, void* bits);
};

class PixelSurface15 {
    unsigned char storage[0xF8];
public:
    PixelSurface15(int width, int height, void* bits);
};

class PixelSurface16 {
    unsigned char storage[0xF8];
public:
    PixelSurface16(int width, int height, void* bits);
};

class PixelSurface24 {
    unsigned char storage[0xF8];
public:
    PixelSurface24(int width, int height, void* bits);
};

class PixelSurface32 {
    unsigned char storage[0xF8];
public:
    PixelSurface32(int width, int height, void* bits);
};

struct PalettedSurfaceView {
    unsigned char unknown00[0x70];
    int value;
    unsigned char unknown74[0x50];
    int unknownC4;

    void Prepare(int id) { value = id; unknownC4 = 0; }
};

class TGAImage {
    int width;
    int height;
    int depth;
    int paletteStart;
    int colors;
    unsigned char* palette;
    unsigned char* tga;
    CursorImage* canvas;
    int ownsTGA;
    int ownsCanvas;
    int flip;
    int type;
    CursorImage* DecodeGIF(int value, unsigned char* data);
};

// 8-bit images get a palette, swapped from BGR to RGB first for TGA
// files. 16-bit images use the palette-aware surface only when the file
// has a palette.
CursorImage* TGAImage::DecodeGIF(int value, unsigned char* data)
{
    int red;
    int index;

    switch (depth) {
    case 8:
        canvas = (CursorImage*)new PixelSurface8(width, height, data);
        ((PalettedSurfaceView*)canvas)->Prepare(value);
        if (type == 1) {
            for (index = 0; index < colors; index++) {
                red = ((unsigned char (*)[3])palette)[index][2];
                ((unsigned char (*)[3])palette)[index][2] = ((unsigned char (*)[3])palette)[index][0];
                ((unsigned char (*)[3])palette)[index][0] = red;
            }
        }
        canvas->SetPalette(palette, paletteStart, colors);
        break;
    case 16:
        if (palette) {
            canvas = (CursorImage*)new PixelSurface16(width, height, data);
            ((PalettedSurfaceView*)canvas)->Prepare(value);
            canvas->SetPalette(palette, paletteStart, colors);
        } else
            canvas = (CursorImage*)new PixelSurface15(width, height, data);
        break;
    case 24:
        canvas = (CursorImage*)new PixelSurface24(width, height, data);
        break;
    case 32:
        canvas = (CursorImage*)new PixelSurface32(width, height, data);
        break;
    }
    return canvas;
}
