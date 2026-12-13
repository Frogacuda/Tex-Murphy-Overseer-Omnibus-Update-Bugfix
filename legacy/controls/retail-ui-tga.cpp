// TGAImage constructors that load by file name, from a loose file or an
// archive member. JPEG files go through the decoder object on the stack.
// Compiled with /GX for the decoder's destructor.
#include "window-layout.h"

class CursorImage;

unsigned long ExtensionCode(char* name);

// Image kinds stored in TGAImage::type.
enum ImageKind { KindAuto, KindTGA, KindGIF, KindJPEG };

// Extension codes returned by ExtensionCode, as little-endian text.
enum ExtensionTag { TagGIF = 0x4649472E, TagJPG = 0x47504A2E };

#pragma pack(push, 1)
class JpegReader {
    unsigned char state[0x1E26];
    int failed;
    unsigned char unknown1E2A[6];
public:
    JpegReader(char* name, char* archive);
    ~JpegReader();
    int Failed() { return failed; }
    CursorImage* Decode();
};
#pragma pack(pop)

class TGAImage {
    unsigned char unknown00[0x18];
    unsigned char* tga;
    CursorImage* canvas;
    int ownsTGA;
    int ownsCanvas;
    int flip;
    int type;
    void ReadTGA(char* name, char* member);
    void ReadGIF(char* name, char* member);
public:
    TGAImage(char* name, int kind);
    TGAImage(char* archive, char* name, int kind);
};

// Kind 0 picks the format from the extension: .GIF is 2, .JPG is 3 and
// anything else is a TGA (1).
TGAImage::TGAImage(char* name, int kind)
{
    tga = 0;
    canvas = 0;
    ownsTGA = 0;
    ownsCanvas = 0;
    flip = 0;
    type = kind;
    if (type == 0) {
        switch (ExtensionCode(name)) {
        default:
            type = 1;
            break;
        case 0x4649472E:
            type = 2;
            break;
        case 0x47504A2E:
            type = 3;
            break;
        }
    }
    switch (type) {
    case 1:
        ReadTGA(name, 0);
        break;
    case 2:
        ReadGIF(name, 0);
        break;
    case 3:
        {
            JpegReader jpeg(name, 0);
            if (!jpeg.Failed()) {
                canvas = jpeg.Decode();
                ownsCanvas = 1;
            }
        }
        break;
    }
}

TGAImage::TGAImage(char* archive, char* name, int kind)
{
    tga = 0;
    canvas = 0;
    ownsTGA = 0;
    ownsCanvas = 0;
    flip = 0;
    type = kind;
    if (type == 0) {
        switch (ExtensionCode(name)) {
        default:
            type = 1;
            break;
        case 0x4649472E:
            type = 2;
            break;
        case 0x47504A2E:
            type = 3;
            break;
        }
    }
    switch (type) {
    case 1:
        ReadTGA(archive, name);
        break;
    case 2:
        ReadGIF(archive, name);
        break;
    case 3:
        {
            JpegReader jpeg(name, archive);
            if (!jpeg.Failed()) {
                canvas = jpeg.Decode();
                ownsCanvas = 1;
            }
        }
        break;
    }
}
