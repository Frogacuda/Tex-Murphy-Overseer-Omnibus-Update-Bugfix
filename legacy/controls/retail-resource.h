#pragma once
#include "retail-font-pixel.h"

class Canvas;
class Font;
class AAFont;
struct DLGTEMPLATE;

class Resource32 {
    void* module;
    int borrowedModule, status;
    Font* fonts[8];
    AAFont* aaFonts[8];
    int fontUsers[8], aaFontUsers[8];
    char* strings[16];
    int stringIndex;
public:
    Resource32(char* filename);
    Resource32(void* instance);
    ~Resource32();
    int GetStatus();
    char* GetString(int id, char* buffer, int capacity);
    char* GetString(int id);
    DLGTEMPLATE* GetDialog(int id, int* size);
    unsigned char* GetTGA(int id, int* size);
    Font* GetFont(int id);
    AAFont* GetAAFont(int id);
    AAFont* GetAAFont(char* file, char* member);
    void FreeFont(Font* font);
    void FreeFont(AAFont* font);
    void DeleteAllFonts(int force);
    void Delete_Font(Font* font);
    void Delete_Font(AAFont* font);
    void ReleaseFont(Font* font);
};
struct MovieGlyph {
    unsigned long offset;
    unsigned char width;
    unsigned char height;
    signed char leftSpacing;
    signed char rightSpacing;
};

struct MovieFontData {
    unsigned long header;
    MovieGlyph glyphs[256];
};

class AAFont {
    MovieFontData* data;
    int loaded, resourceId;
    FontBlend blend;
    FontShade shades[8];
    void Set555(Canvas*& canvas);
    void Set565(Canvas*& canvas);
    void Set24(Canvas*& canvas);
    void Set32(Canvas*& canvas);

public:
    AAFont();
    ~AAFont();
    int Attach(MovieFontData* packed, int id);
    int ResourceId();
    int DialogWidth();
    int DialogHeight();
    int TextWidth(unsigned short* text);
    int PairWidth(unsigned short character, unsigned short following);
    int LabelWidth(char* text);
    int LabelWidth(unsigned short* text);
    int TextWidth(char* text);
    void Draw(Canvas* canvas, char* text, int style);
    void DrawText(Canvas* canvas, char* text, int style);
    void DrawText(Canvas* canvas, unsigned short* text, int style);
    void DrawLabel(Canvas* canvas, char* text, int style, int highlight);
    void DrawLabel(Canvas* canvas, unsigned short* text, int style, int);
    int PairWidth(unsigned char character, unsigned char following);
    unsigned char Height() { return data->glyphs[0].height; }
};

