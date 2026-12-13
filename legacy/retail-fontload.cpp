#include "retail-resource.h"

extern "C" {
    __declspec(dllimport) void* __stdcall FindResourceA(void*, const char*, const char*);
    __declspec(dllimport) void* __stdcall LoadResource(void*, void*);
    __declspec(dllimport) void* __stdcall LockResource(void*);
    __declspec(dllimport) unsigned long __stdcall SizeofResource(void*, void*);
    void* __cdecl memcpy(void*, const void*, unsigned);
    extern char aaFontResourceType[];
}
#pragma intrinsic(memcpy)

AAFont* Resource32::GetAAFont(int id)
{
    if (!status)
        return 0;
    struct { int index; unsigned char* copy; int slot; } entry;
    struct { AAFont* font; unsigned length; const void* bytes; void* resource; void* loaded; } result;
    for (entry.index = 0; entry.index < 8; ++entry.index) {
        if (aaFonts[entry.index] && aaFonts[entry.index]->ResourceId() == id) {
            ++aaFontUsers[entry.index];
            return aaFonts[entry.index];
        }
    }
    entry.slot = -1;
    for (entry.index = 0; entry.index < 8; ++entry.index) {
        if (!aaFontUsers[entry.index])
            entry.slot = entry.index;
        if (!aaFonts[entry.index])
            break;
    }
    if (entry.slot < 0)
        return 0;
    if (aaFonts[entry.slot]) {
        delete aaFonts[entry.slot];
        aaFonts[entry.slot] = 0;
    }
    result.resource = FindResourceA(module, (char*)id, aaFontResourceType);
    if (!result.resource)
        return 0;
    result.length = SizeofResource(module, result.resource);
    result.loaded = LoadResource(module, result.resource);
    if (!result.loaded)
        return 0;
    result.bytes = LockResource(result.loaded);
    if (!result.bytes)
        return 0;
    entry.copy = new unsigned char[result.length];
    if (!entry.copy)
        return 0;
    memcpy(entry.copy, result.bytes, result.length);
    result.font = new AAFont;
    aaFonts[entry.slot] = result.font;
    ++aaFontUsers[entry.slot];
    result.font->Attach((MovieFontData*)entry.copy, id);
    return result.font;
}

#pragma pack(push, 1)
struct FontArchiveFile {
    unsigned char unknown00[0x15a];
    int length;
};
#pragma pack(pop)

class FontArchiveReader {
public:
    FontArchiveFile* Open(char* path, int mode);
    void Close(FontArchiveFile* file);
    int Read(FontArchiveFile* file, void* bytes, int length);
    int ReadMember(FontArchiveFile* file, char* member, unsigned char** bytes);
};
extern "C" FontArchiveReader* fontArchiveReader;
extern "C" FontArchiveFile* currentFontArchive;

AAFont* Resource32::GetAAFont(char* file, char* member)
{
    struct {
        FontArchiveFile* handle;
        int index;
        unsigned char* bytes;
        int slot;
        AAFont* font;
        int length;
    } load;
    load.slot = -1;
    for (load.index = 0; load.index < 8; ++load.index) {
        if (!aaFontUsers[load.index])
            load.slot = load.index;
        if (!aaFonts[load.index])
            break;
    }
    if (load.slot < 0)
        return 0;
    if (aaFonts[load.slot]) {
        delete aaFonts[load.slot];
        aaFonts[load.slot] = 0;
    }
    load.bytes = 0;
    load.length = 0;
    if (file) {
        load.handle = fontArchiveReader->Open(file, 0);
        if (!load.handle)
            return 0;
        if (member) {
            load.length = fontArchiveReader->ReadMember(load.handle, member, &load.bytes);
        } else {
            load.length = load.handle->length;
            load.bytes = new unsigned char[load.length];
            fontArchiveReader->Read(load.handle, load.bytes, load.length);
        }
        fontArchiveReader->Close(load.handle);
    } else {
        if (!member)
            return 0;
        if (currentFontArchive)
            load.length = fontArchiveReader->ReadMember(currentFontArchive, member, &load.bytes);
    }
    if (load.length == -1)
        return 0;
    if (!load.bytes)
        return 0;
    load.font = new AAFont;
    aaFonts[load.slot] = load.font;
    ++aaFontUsers[load.slot];
    load.font->Attach((MovieFontData*)load.bytes, -1);
    return load.font;
}

#include "retail-bitmap-font.h"
#include "window-layout.h"

#pragma pack(push, 1)
class FontMaskSurface : public FontBitmapSurface {
    unsigned char unknown94[0xFA - sizeof(FontBitmapSurface)];
public:
    FontMaskSurface(int width, int height, unsigned char* bits);
};
class FontColorSurface : public FontBitmapSurface {
    unsigned char unknown94[0xF8 - sizeof(FontBitmapSurface)];
public:
    FontColorSurface(int width, int height);
};
#pragma pack(pop)

extern "C" char bitmapFontResourceType[], bitmapFontNameFormat[], averageWidthSample[];
extern "C" int __cdecl sprintf(char*, const char*, ...);

Font* Resource32::GetFont(int id)
{
    if (!status)
        return 0;
    struct {
        int index;
        const unsigned char* data;
        int slot;
        Font* font;
        void* resource;
        void* loaded;
        int size;
    } lookup;
    for (lookup.index = 0; lookup.index < 8; ++lookup.index) {
        if (fonts[lookup.index] && fonts[lookup.index]->resourceId == id) {
            ++fontUsers[lookup.index];
            return fonts[lookup.index];
        }
    }
    lookup.slot = -1;
    for (lookup.index = 0; lookup.index < 8; ++lookup.index) {
        if (!fontUsers[lookup.index])
            lookup.slot = lookup.index;
        if (!fonts[lookup.index])
            break;
    }
    if (lookup.slot < 0)
        return 0;
    if (fonts[lookup.slot]) {
        delete fonts[lookup.slot];
        fonts[lookup.slot] = 0;
    }
    lookup.resource = FindResourceA(module, (char*)id, bitmapFontResourceType);
    if (!lookup.resource)
        return 0;
    lookup.loaded = LoadResource(module, lookup.resource);
    if (!lookup.loaded)
        return 0;
    lookup.data = (const unsigned char*)LockResource(lookup.loaded);
    if (!lookup.data)
        return 0;
    lookup.font = new Font;
    memcpy(&lookup.font->pitch, lookup.data, 0x304);
    lookup.size = lookup.font->bitmapHeight * lookup.font->pitch;
    lookup.font->bitmap = new unsigned char[lookup.size];
    memcpy(lookup.font->bitmap, lookup.data + 0x304, lookup.size);
    fonts[lookup.slot] = lookup.font;
    ++fontUsers[lookup.slot];
    sprintf(lookup.font->name, bitmapFontNameFormat, id);
    lookup.font->resourceId = id;
    lookup.font->height = lookup.font->bitmapHeight;
    lookup.font->maskSurface = new FontMaskSurface(lookup.font->pitch * 8, lookup.font->height, lookup.font->bitmap);
    lookup.font->colorSurface = new FontColorSurface(lookup.font->pitch * 8, lookup.font->height);
    lookup.font->colorSurface->Blit(0, 0, lookup.font->maskSurface, Rect(0, 0, lookup.font->pitch * 8 - 1, lookup.font->height - 1, 1));
    lookup.font->averageWidth = (short)(lookup.font->TextWidth(averageWidthSample) / 52);
    return lookup.font;
}

extern "C" {
    int __cdecl strcmp(const char*, const char*);
    char* __cdecl strcpy(char*, const char*);
    void* __cdecl fopen(const char*, const char*);
    unsigned __cdecl fread(void*, unsigned, unsigned, void*);
    int __cdecl fclose(void*);
    extern char fontReadMode[], fileFontSample[];
    extern Font* bitmapFontCache[10];
}
#pragma intrinsic(strcmp, strcpy)

Font* Font::LoadFile(char* path)
{
    struct { void* file; Font* font; unsigned size; } load;
    load.font = new Font;
    strcpy(load.font->name, path);
    load.file = fopen(path, fontReadMode);
    if (!load.file) {
        delete load.font;
        return 0;
    }
    if (fread(&load.font->pitch, 1, 0x304, load.file) != 0x304) {
        delete load.font;
        return 0;
    }
    load.size = load.font->bitmapHeight * load.font->pitch;
    load.font->bitmap = new unsigned char[load.size];
    if (fread(load.font->bitmap, 1, load.size, load.file) != load.size) {
        delete load.font;
        return 0;
    }
    fclose(load.file);
    load.font->height = load.font->bitmapHeight;
    load.font->maskSurface = new FontMaskSurface(load.font->pitch * 8, load.font->height, load.font->bitmap);
    load.font->colorSurface = new FontColorSurface(load.font->pitch * 8, load.font->height);
    load.font->colorSurface->Blit(0, 0, load.font->maskSurface, Rect(0, 0, load.font->pitch * 8 - 1, load.font->height - 1, 1));
    load.font->averageWidth = (short)(load.font->TextWidth(fileFontSample) / 52);
    return load.font;
}

Font* Font::FindFile(char* path)
{
    int index;
    for (index = 0; index < 10; ++index) {
        if (bitmapFontCache[index] && !strcmp(path, bitmapFontCache[index]->name))
            return bitmapFontCache[index];
    }
    for (index = 0; index < 10; ++index) {
        if (!bitmapFontCache[index])
            break;
    }
    if (index == 10) {
        --index;
        delete bitmapFontCache[index];
        bitmapFontCache[index] = 0;
    }
    bitmapFontCache[index] = LoadFile(path);
    return bitmapFontCache[index];
}

void Font::ReleaseCached(Font* font)
{
    for (int index = 0; index < 10; ++index) {
        if (bitmapFontCache[index] == font) {
            bitmapFontCache[index] = 0;
            delete font;
        }
    }
}

void Font::ClearCache()
{
    for (int index = 0; index < 10; ++index) {
        if (bitmapFontCache[index]) {
            delete bitmapFontCache[index];
            bitmapFontCache[index] = 0;
        }
    }
}

struct ArchivePath {
    char text[80];
    FontArchiveFile* OpenReadOnly();
};
FontArchiveFile* ArchivePath::OpenReadOnly()
{
    return fontArchiveReader->Open(text, 0);
}
