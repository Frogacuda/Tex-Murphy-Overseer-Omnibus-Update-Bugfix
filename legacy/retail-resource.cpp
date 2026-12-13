#include "retail-resource.h"

extern "C" {
    __declspec(dllimport) void* __stdcall LoadLibraryA(const char*);
    __declspec(dllimport) int __stdcall FreeLibrary(void*);
    __declspec(dllimport) int __stdcall LoadStringA(void*, int, char*, int);
    __declspec(dllimport) void* __stdcall FindResourceA(void*, const char*, const char*);
    __declspec(dllimport) void* __stdcall LoadResource(void*, void*);
    __declspec(dllimport) void* __stdcall LockResource(void*);
    __declspec(dllimport) unsigned long __stdcall SizeofResource(void*, void*);
    void* __cdecl memset(void*, int, unsigned);
    void* __cdecl memcpy(void*, const void*, unsigned);
    char* __cdecl strcpy(char*, const char*);
    extern char invalidStringId[], tgaResourceType[];
}
#pragma intrinsic(memset, memcpy, strcpy)

#include "retail-bitmap-font.h"

Resource32::Resource32(char* filename)
{
    status = 0;
    stringIndex = 0;
    memset(strings, 0, sizeof(strings));
    for (int index = 0; index < 8; ++index) {
        fonts[index] = 0;
        aaFonts[index] = 0;
        fontUsers[index] = 0;
        aaFontUsers[index] = 0;
    }
    module = LoadLibraryA(filename);
    borrowedModule = 0;
    if (module)
        status = 1;
}

Resource32::Resource32(void* instance)
{
    status = 0;
    stringIndex = 0;
    memset(strings, 0, sizeof(strings));
    for (int index = 0; index < 8; ++index) {
        fonts[index] = 0;
        aaFonts[index] = 0;
        fontUsers[index] = 0;
        aaFontUsers[index] = 0;
    }
    module = instance;
    borrowedModule = 1;
    if (instance)
        status = 1;
}

Resource32::~Resource32()
{
    if (status) {
        for (int slot = 0; slot < 8; ++slot) {
            if (fonts[slot])
                delete fonts[slot];
            if (aaFonts[slot])
                delete aaFonts[slot];
            fonts[slot] = 0;
        }
        if (!borrowedModule)
            FreeLibrary(module);
    }
    for (int index = 0; index < 16; ++index) {
        if (strings[index])
            delete [] strings[index];
        strings[index] = 0;
    }
}

int Resource32::GetStatus() { return status; }

char* Resource32::GetString(int id, char* buffer, int capacity)
{
    if (!status)
        return 0;
    if (LoadStringA(module, id, buffer, capacity))
        return buffer;
    strcpy(buffer, invalidStringId);
    return buffer;
}

char* Resource32::GetString(int id)
{
    if (!status)
        return 0;
    if (++stringIndex >= 16)
        stringIndex = 0;
    if (strings[stringIndex])
        delete [] strings[stringIndex];
    strings[stringIndex] = 0;
    struct { int length; char buffer[512]; } text;
    text.length = LoadStringA(module, id, text.buffer, sizeof(text.buffer));
    if (text.length) {
        strings[stringIndex] = new char[text.length + 1];
        strcpy(strings[stringIndex], text.buffer);
        return strings[stringIndex];
    } else {
        return invalidStringId;
    }
}

DLGTEMPLATE* Resource32::GetDialog(int id, int*)
{
    struct { DLGTEMPLATE* result; void* resource; void* loaded; } lookup;
    lookup.resource = FindResourceA(module, (char*)id, (char*)5);
    if (!lookup.resource)
        return 0;
    lookup.loaded = LoadResource(module, lookup.resource);
    if (!lookup.loaded)
        return 0;
    lookup.result = (DLGTEMPLATE*)LockResource(lookup.loaded);
    return lookup.result;
}


unsigned char* Resource32::GetTGA(int id, int* size)
{
    void* resourceInfo; int imageSize; void* data; unsigned char* copy; void* loadedResource;
    resourceInfo = FindResourceA(module, (char*)id, tgaResourceType);
    if (!resourceInfo)
        return 0;
    imageSize = SizeofResource(module, resourceInfo);
    loadedResource = LoadResource(module, resourceInfo);
    if (!loadedResource)
        return 0;
    data = LockResource(loadedResource);
    if (size)
        *size = imageSize;
    copy = new unsigned char[imageSize];
    memcpy(copy, data, imageSize);
    return copy;
}



void Resource32::DeleteAllFonts(int force)
{
    for (int slot = 0; slot < 8; ++slot) {
        if (aaFonts[slot] && (force || !aaFontUsers[slot])) {
            delete aaFonts[slot];
            aaFonts[slot] = 0;
            aaFontUsers[slot] = 0;
        }
        if (fonts[slot] && (force || !fontUsers[slot])) {
            delete fonts[slot];
            fonts[slot] = 0;
            fontUsers[slot] = 0;
        }
    }
}

void Resource32::ReleaseFont(Font* font)
{
    for (int slot = 0; slot < 8; ++slot) {
        if (fonts[slot] == font && !fontUsers[slot]) {
            delete font;
            fonts[slot] = 0;
            return;
        }
    }
}

void Resource32::FreeFont(Font* font)
{
    if (!font)
        return;
    for (int slot = 0; slot < 8; ++slot) {
        if (fonts[slot] == font && fontUsers[slot] > 0) {
            --fontUsers[slot];
            return;
        }
    }
}

void Resource32::Delete_Font(Font* font)
{
    for (int slot = 0; slot < 8; ++slot) {
        if (fonts[slot] == font && !fontUsers[slot]) {
            delete fonts[slot];
            fonts[slot] = 0;
        }
    }
}

void Resource32::FreeFont(AAFont* font)
{
    if (!font)
        return;
    for (int slot = 0; slot < 8; ++slot) {
        if (aaFonts[slot] == font && aaFontUsers[slot] > 0) {
            --aaFontUsers[slot];
            return;
        }
    }
}

void Resource32::Delete_Font(AAFont* font)
{
    for (int slot = 0; slot < 8; ++slot) {
        if (aaFonts[slot] == font && !aaFontUsers[slot]) {
            delete aaFonts[slot];
            aaFonts[slot] = 0;
        }
    }
}

