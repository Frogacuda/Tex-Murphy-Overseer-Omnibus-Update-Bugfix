// Entry methods whose comparison operand order only reproduces when they are
// compiled apart from the Button bodies in retail-ui-controls.cpp.
// The Entry view repeats the field layout used there.
#include "window-layout.h"
extern "C" {
    char* __cdecl strcpy(char*, const char*);
    unsigned int __cdecl strlen(const char*);
    void* __cdecl memcpy(void*, const void*, unsigned int);
}
#pragma intrinsic(strlen, strcpy, memcpy)

#pragma pack(push, 1)
class Entry : public Window {
    Canvas* work;
    int limit;
    int anchor;
    int caret;
    int cursorShown;
    int length;
    int cursor;
    int hasFocus;
    int selecting;
public:
    virtual void Paint();
private:
    void UpdateWorkCanvas();
    void DrawCursor();
    int FindChar(int x);
    virtual void OnLBUp(int x, int y);
    virtual void OnLBDown(int x, int y);
    virtual void OnSetFocus();
    virtual void OnLooseFocus(int value);
    int CharXPos(int index);
    virtual void OnTimer(int id);
    void HideCursor();
    void FlushCursorRight();
    int ClearSelection();
    void BackSpace(int position);
    void MakeCursorVisible();
public:
    void SetEntry(char* text, unsigned char select);
    void GetEntry(char* buffer, int size);
    void Clear();
};
#pragma pack(pop)

class AAFont {
public:
    int TextWidth(char* text);
    int PairWidth(unsigned char first, unsigned char second);
};

struct FontCanvasView {
    unsigned char unknown00[0x68];
    AAFont* font;

    AAFont* Font() { return font; }
};

#define entryMin(a, b) (((a) < (b)) ? (a) : (b))
#define entryMax(a, b) (((a) > (b)) ? (a) : (b))

void Entry::GetEntry(char* buffer, int size)
{
    char* text = (char*)GetText();
    int count = strlen(text) + 1;

    if (size < count)
        count = size;
    memcpy(buffer, text, count);
    buffer[count - 1] = 0;
}


int Entry::ClearSelection()
{
    char* buffer = (char*)GetText();
    int start;
    int after;

    if (anchor != caret) {
        start = entryMin(anchor, caret);
        after = entryMax(anchor, caret);
        strcpy(buffer + start, buffer + after);
        length = strlen(buffer);
        anchor = start;
        caret = anchor;
        FlushCursorRight();
        UpdateWorkCanvas();
        return 1;
    }
    return 0;
}
