// Write the canvas to an uncompressed TGA file.
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

struct FontArchiveFile;

class FontArchiveReader {
public:
    FontArchiveFile* Open(char* path, int mode);
    void Close(FontArchiveFile* file);
    int Write(FontArchiveFile* file, void* bytes, int length);
};

extern "C" FontArchiveReader* fontArchiveReader;

struct RowPointer {
    unsigned char* bits;
    RowPointer();
};

class CursorImage {
    virtual void Reserved0();
public:
    virtual RowPointer Row(int x, int y);
private:
    virtual void Reserved2();
public:
    virtual RowPointer Advance(unsigned char* bits, int count);
    int unknown04;
    int width;
    int height;
    int depth;
};

inline int ImageWidth(CursorImage* image) { return image->width; }
inline int ImageHeight(CursorImage* image) { return image->height; }
inline int ImageDepth(CursorImage* image) { return image->depth; }

#pragma pack(push, 1)
struct TgaFileHeader {
    unsigned char idLength;
    unsigned char colorMapType;
    unsigned char imageType;
    unsigned short paletteStart;
    unsigned short paletteLength;
    unsigned char paletteBits;
    unsigned short originX;
    unsigned short originY;
    unsigned short width;
    unsigned short height;
    unsigned char bits;
    unsigned char descriptor;
};
#pragma pack(pop)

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
    void LoadText(char* path);
};

void TGAImage::LoadText(char* path)
{
    unsigned char* line;
    FontArchiveFile* stream;
    int count;
    TgaFileHeader fileInfo;
    int bytesPerPixel;

    if (!canvas)
        return;
    bytesPerPixel = (ImageDepth(canvas) + 1) >> 3;
    fileInfo.idLength = 0;
    fileInfo.colorMapType = 0;
    fileInfo.imageType = 2;
    fileInfo.paletteStart = 0;
    fileInfo.paletteLength = 0;
    fileInfo.paletteBits = 0;
    fileInfo.originX = 0;
    fileInfo.originY = 0;
    fileInfo.width = ImageWidth(canvas);
    fileInfo.height = ImageHeight(canvas);
    fileInfo.bits = bytesPerPixel << 3;
    fileInfo.descriptor = 0;
    stream = fontArchiveReader->Open(path, 0x21);
    fontArchiveReader->Write(stream, &fileInfo, 0x12);
    if (ImageDepth(canvas) != 16) {
        int row;
        for (row = ImageHeight(canvas) - 1; row >= 0; row--) {
            line = canvas->Row(0, row).bits;
            count = ImageWidth(canvas);
            fontArchiveReader->Write(stream, line, bytesPerPixel * count);
            if (ImageWidth(canvas) > count) {
                line = canvas->Advance(line, count).bits;
                fontArchiveReader->Write(stream, line, (ImageWidth(canvas) - count) * bytesPerPixel);
            }
        }
    } else {
        int scan;
        int column;
        unsigned short* dst;
        unsigned short pixel;
        unsigned short* buffer;
        buffer = new unsigned short[ImageWidth(canvas)];
        for (scan = ImageHeight(canvas) - 1; scan >= 0; scan--) {
            line = canvas->Row(0, scan).bits;
            count = ImageWidth(canvas);
            memcpy(buffer, line, bytesPerPixel * count);
            for (column = 0, dst = buffer; column + 0 < count; column++, dst++) {
                pixel = *dst;
                *dst = ((pixel >> 1) & ~0x1F) | (pixel & 0x1F);
            }
            fontArchiveReader->Write(stream, buffer, bytesPerPixel * count);
            if (ImageWidth(canvas) > count) {
                line = canvas->Advance(line, count).bits;
                count = ImageWidth(canvas) - count;
                memcpy(buffer, line, bytesPerPixel * count);
                for (column = 0, dst = buffer; column + 0 < count; column++, dst++) {
                    pixel = *dst;
                    *dst = ((pixel >> 1) & ~0x1F) | (pixel & 0x1F);
                }
                fontArchiveReader->Write(stream, buffer, bytesPerPixel * count);
            }
        }
        delete buffer;
    }
    fontArchiveReader->Close(stream);
}
