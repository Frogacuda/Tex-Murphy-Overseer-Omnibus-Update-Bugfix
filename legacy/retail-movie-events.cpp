#include "retail-movie-events.h"
void AviMovieEvents::setFrame(int value)
{
    if (frame > value)
        current = entries;
    frame = value;
    return;
}

char* AviMovieEvents::currentText()
{
    if (current && (flags & 2))
        return current->text;
    return 0;
}

void AviMovieEvents::configure(const char* path, AviFrameRect area, int mode, int output)
{
    if (!load(path))
        disable();
    else
        enable();
    frame = -1;
    previousFrame = -1;
    target = output;
    rect = area;
    current = entries;
    end = &entries[count];
    option = mode;
    return;
}

void AviMovieEvents::reload(const char* path)
{
    if (!load(path))
        disable();
    else
        enable();
    frame = -1;
    previousFrame = -1;
    current = entries;
    end = &entries[count];
    return;
}

struct CaptionOffset {
    int x, y;
    CaptionOffset() { x = y = 0; }
};
inline int captionLeft(const AviFrameRect& area) { return area.left; }
inline int captionTop(const AviFrameRect& area) { return area.top; }
struct PositionedMovieEvents : AviMovieEvents {
    AviFrameRect translate(CaptionOffset delta) {
        rect.left += delta.x;
        rect.top += delta.y;
        rect.right += delta.x;
        rect.bottom += delta.y;
        return rect;
    }
    void move(int x, int y);
};
void PositionedMovieEvents::move(int x, int y)
{
    CaptionOffset delta;
    delta.x = x - captionLeft(rect);
    delta.y = y - captionTop(rect);
    translate(delta);
    return;
}

struct FontArchiveFile;
class FontArchiveReader {
public:
    FontArchiveFile* Open(char*, int);
    int Close(FontArchiveFile*);
    int Seek(FontArchiveFile*, int, int);
    int Read(FontArchiveFile*, void*, int);
};
class Resource32 {
public:
    char* GetString(int, char*, int);
};
class Window {
public:
    int Message_Box(const char*, const char*, unsigned long);
};
struct CaptionWindowManager {
    int unknown;
    Window* root;
    Window* getRoot() { return root; }
};
extern "C" {
    extern FontArchiveReader* fontArchiveReader;
    extern Resource32* captionResources;
    extern CaptionWindowManager* captionWindows;
    int strcmp(const char*, const char*);
    int sprintf(char*, const char*, ...);
}
#pragma intrinsic(strcmp)
int AviMovieEvents::load(const char* path)
{
    struct {

        int available;
        char tag[8];
        int header[8];
        int size, first, last, kind, track;
    } block;
    int bytes;
    struct {
        int records;
        FontArchiveFile* file;
        char* text;
        AviCaptionEntry* entry;
    } input;

    count = 0;
    input.file = fontArchiveReader->Open((char*)path, 0);
    fontArchiveReader->Seek(input.file, 12, 0);
    fontArchiveReader->Read(input.file, block.tag, 4);
    block.tag[4] = 0;
    if (!strcmp(block.tag, "SUBT")) {
        fontArchiveReader->Seek(input.file, 20, 0);
        fontArchiveReader->Read(input.file, block.header, 32);
        fontArchiveReader->Seek(input.file, block.header[2] * 72, 1);
        input.text = (char*)unknown00;
        block.available = 20000;
        input.entry = entries;
        for (input.records = block.header[3]; input.records; --input.records) {
            fontArchiveReader->Read(input.file, &block.size, 20);
            bytes = block.size - 20;
            if (unknown0d == block.track) {
                input.entry->firstFrame = block.first;
                input.entry->lastFrame = block.last;
                input.entry->kind = (unsigned char)block.kind;
                if (block.available >= bytes) {
                    fontArchiveReader->Read(input.file, input.text, bytes);
                    input.entry->text = input.text;
                    input.text += bytes;
                    block.available -= bytes;
                } else {
                    struct { char detail[80], title[100], message[100]; } warning;
                    captionResources->GetString(26, warning.message, 100);
                    captionResources->GetString(25, warning.title, 100);
                    sprintf(warning.detail, warning.message, "AVIText.cpp:  AVI_TEXT_DATA_SIZE");
                    captionWindows->getRoot()->Message_Box(warning.message, warning.title, 2);
                }
                if (count < 100) {
                    ++count;
                    ++input.entry;
                } else {
                    struct { char detail[80], title[100], message[100]; } warning;
                    captionResources->GetString(26, warning.message, 100);
                    captionResources->GetString(25, warning.title, 100);
                    sprintf(warning.detail, warning.message, "AVIText.cpp: MAX_ELEMENTS");
                    captionWindows->getRoot()->Message_Box(warning.message, warning.title, 2);
                }
            } else {
                fontArchiveReader->Seek(input.file, bytes, 1);
            }
        }
        fontArchiveReader->Close(input.file);
        return 0;
    }
    fontArchiveReader->Close(input.file);
    return -1;
}

struct MovieCaptionStorage : AviMovieEvents {
    void clearRect() { rect.left = rect.top = rect.right = rect.bottom = 0; return; }
    MovieCaptionStorage();
    ~MovieCaptionStorage();
};

MovieCaptionStorage::MovieCaptionStorage()
{
    clearRect();
    unknown0d = 0;
    frame = 0;
    flags = 1;
    option = 0;
    unknown539 = 0;
    unknown00 = (int)new char[20000];
    return;
}

MovieCaptionStorage::~MovieCaptionStorage()
{
    delete[] (char*)unknown00;
    return;
}
