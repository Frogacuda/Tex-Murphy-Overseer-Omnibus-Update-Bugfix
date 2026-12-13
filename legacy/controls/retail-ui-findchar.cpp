// Entry::FindChar on its own: VC4.2 picks the register operand of its loop
// comparison differently depending on what else the translation unit holds,
// and the retail order only reproduces with this body compiled alone.
#include "window-layout.h"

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

int Entry::FindChar(int x)
{
    char* buffer = (char*)GetText();
    AAFont* font = ((FontCanvasView*)windowManager->Screen())->Font();
    int lastX;
    int pos;
    int index;
    int width;
    int offset;

    pos = lastX = 0;
    index = 0;
    do {
        lastX = pos;
        pos += font->PairWidth(buffer[0], buffer[1]);
        buffer++;
        index++;
    } while (*buffer && pos < x);
    width = pos - lastX;
    offset = x - lastX;
    if (width / 2 > offset)
        index--;
    if (length < index)
        index = length;
    return index;
}
