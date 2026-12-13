// WinMan screen dump: saves the screen as the first free SCRNnnnn.TGA.
// Compiled with /GX for the TGAImage destructor's unwind entry.
#define RETAIL_WINDOW_DRAWING_WRAPPERS
#include "window-layout.h"

extern "C" int __cdecl _getdrive(void);
extern "C" int __cdecl sprintf(char*, const char*, ...);

struct FontArchiveFile;
class CursorImage;

class FontArchiveReader {
public:
    FontArchiveFile* Open(char* path, int mode);
    void Close(FontArchiveFile* file);
};

extern "C" FontArchiveReader* fontArchiveReader;

class TGAImage {
    unsigned char unknown00[0x30];
public:
    TGAImage(CursorImage* image);
    ~TGAImage();
    void Load(char* text);
};

extern char screenDumpName[];

// Screens are only dumped when running from a hard drive (C: or later).
void WinMan::DumpScreen()
{
    int index = 0;
    char path[32];
    FontArchiveFile* file;

    if (_getdrive() < 3)
        return;
    for (;;) {
        sprintf(path, screenDumpName, index);
        file = fontArchiveReader->Open(path, 0);
        if (file)
            fontArchiveReader->Close(file);
        else
            break;
        index++;
    }

    TGAImage image((CursorImage*)screen);
    BeginPaint(0);
    image.Load(path);
    EndPaint();
}
