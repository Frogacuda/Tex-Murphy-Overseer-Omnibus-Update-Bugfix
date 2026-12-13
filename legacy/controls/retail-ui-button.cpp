// Button graphic loading. Compiled with /GX for the TGAImage destructor's
// unwind entry. The views name only what LoadGraphic touches.
#include "window-layout.h"

struct FontArchiveFile;

class FontArchiveReader {
public:
    FontArchiveFile* Open(char* path, int mode);
    void Close(FontArchiveFile* file);
};

extern "C" FontArchiveReader* fontArchiveReader;

struct ArtKey { unsigned long value; };

// Button art keys out magenta (252, 0, 252).
enum ArtKeyColor { KeyRed = 0xFC, KeyGreen = 0, KeyBlue = 0xFC };

class ButtonArt {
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
public:
    virtual ArtKey MakeKey(int red, int green, int blue);
    unsigned char unknown04[0x0C];
    int format;
    unsigned char unknown14[0x4A];
    unsigned short low : 3;
    unsigned short keyed : 1;
    unsigned short mode : 4;
    unsigned short other : 8;
    unsigned char unknown60[0x74];
    ArtKey key;

    int Format() { return format; }
    void SetKey(ArtKey value) { key = value; }
    int EnableKey()
    {
        int previous = keyed;
        keyed = 1;
        ((Canvas*)this)->SetRasterMode(mode, -1);
        return previous;
    }
};

class TGAImage {
    unsigned char unknown00[0x30];
public:
    TGAImage(char* archive, char* name, int kind);
    ~TGAImage();
    ButtonArt* GetCanvas(int mode, int value);
};

#pragma pack(push, 1)
class Button : public Window {
    unsigned char unknown84[8];
    ButtonArt* art;
public:
    int LoadGraphic(char* archive, char* name);
};
#pragma pack(pop)

// Loads the button art from a member of an archive and keys out magenta.
int Button::LoadGraphic(char* archive, char* name)
{
    FontArchiveFile* handle;

    if (!archive || !name)
        return -1;
    handle = fontArchiveReader->Open(archive, 0);
    if (!handle)
        return -1;

    TGAImage image(archive, name, 0);
    art = image.GetCanvas(2, ((ButtonArt*)windowManager->Screen())->Format());
    art->SetKey(art->MakeKey(KeyRed, KeyGreen, KeyBlue));
    art->EnableKey();
    fontArchiveReader->Close(handle);
    return 0;
}
