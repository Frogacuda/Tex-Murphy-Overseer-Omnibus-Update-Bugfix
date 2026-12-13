// Entry::DrawCursor and Entry::OnTimer, which blink the text caret. They
// share a unit because the anchor/caret comparison only comes out in the
// retail operand order away from the other Entry methods.
#include "window-layout.h"

class FontDrawingSurface {
public:
    void LineTo(int x, int y);
};

class Entry : public Window {
    Canvas* work;
    int limit;
    int anchor;
    int caret;
    int cursorShown;
    int length;
    int cursor;
private:
    void DrawCursor();
    int CharXPos(int index);
    virtual void OnTimer(int id);
    void HideCursor();
};

extern unsigned long scrollArrowColor;

// The caret is a two-pixel-wide vertical line at the anchor, drawn only
// when there is no selection.
void Entry::DrawCursor()
{
    Canvas* canvas;
    int caretX;

    if (anchor != caret)
        return;
    canvas = windowManager->BeginPaint(this);
    Canvas::SetColor(canvas, scrollArrowColor);
    caretX = CharXPos(anchor);
    caretX -= cursor;
    Canvas::MovePen(canvas, ListLeft() + caretX + 4, ListTop() + 2);
    ((FontDrawingSurface*)canvas)->LineTo(ListLeft() + caretX + 4, ListBottom() - 2);
    Canvas::MovePen(canvas, ListLeft() + caretX + 3, ListTop() + 2);
    ((FontDrawingSurface*)canvas)->LineTo(ListLeft() + caretX + 3, ListBottom() - 2);
    windowManager->EndPaint();
    cursorShown = 1;
}

void Entry::OnTimer(int id)
{
    if (anchor != caret)
        return;
    if (cursorShown)
        HideCursor();
    else
        DrawCursor();
}
