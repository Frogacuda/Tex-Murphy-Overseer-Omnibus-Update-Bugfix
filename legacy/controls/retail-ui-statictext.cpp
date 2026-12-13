// StaticText line breaking, compiled on its own: VC4.2 orders the operands
// of its additions and comparisons differently when other functions share
// the translation unit.
#include "window-layout.h"

class LabelFont {
public:
    int LabelWidth(char* text);
};

struct LabelCanvasView {
    unsigned char unknown00[0x68];
    LabelFont* font;

    LabelFont* Font() { return font; }
};

class StaticText : public Window {
    char* GetLine(char* text, char* line, int width, Canvas* canvas);
public:
    int GetFullTextHeight(int width);
};

// Copies the next line of text that fits in width into line and returns
// where the following line starts, or 0 at the end of the text. Lines break
// after the last space; a word too long for the line is cut.
char* StaticText::GetLine(char* text, char* line, int width, Canvas* canvas)
{
    int total = 3;
    int last = -1;
    int idx = 0;

    line[0] = 0;
    while (text[idx]) {
        if (text[idx] == ' ')
            last = idx;
        line[idx] = text[idx];
        line[idx + 1] = 0;
        total += ((LabelCanvasView*)canvas)->Font()->LabelWidth(line + idx);
        total = ((LabelCanvasView*)canvas)->Font()->LabelWidth(line);
        if (total > width) {
            if (last >= 0) {
                line[last + 1] = 0;
                if (idx == last) {
                    while (text[last] == ' ')
                        last++;
                } else {
                    last++;
                }
                return text + last;
            } else if (idx) {
                line[idx] = 0;
                return text + idx;
            } else {
                line[0] = 0;
                return 0;
            }
        }
        idx++;
    }
    return 0;
}


struct TextView {
    unsigned char unknown00[0x28];
    char* text;
};

struct LineFontHeader {
    unsigned char unknown00[9];
    unsigned char height;
};

class LineFont {
    LineFontHeader* header;
public:
    int LineHeight() { return header->height; }
};

struct ScreenFontView {
    unsigned char unknown00[0x68];
    LineFont* font;

    LineFont* Font() { return font; }
};

struct TextBoundsView {
    unsigned char unknown00[0x14];
    Rect bounds;

    int TextWidth() { return bounds.Width(); }
};

// Height of the whole text when wrapped to width (the window's width when
// width is negative).
int StaticText::GetFullTextHeight(int width)
{
    char line[256];
    Canvas* canvas;
    unsigned height;
    char* next;

    if (width < 0)
        width = ((TextBoundsView*)this)->TextWidth();
    canvas = windowManager->Screen();
    height = 0;
    if (((TextView*)this)->text) {
        next = ((TextView*)this)->text;
        while (next) {
            next = GetLine(next, line, width, canvas);
            if (!line[0])
                break;
            height = ((ScreenFontView*)canvas)->Font()->LineHeight() + (int)height + 1;
        }
    }
    return height;
}
