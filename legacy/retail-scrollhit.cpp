#include "retail-scroll.h"

// The arrow images use Canvas virtual slot 13 to test the pixel under the pointer.
class ScrollGraphic {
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
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
public:
    virtual int Sample(int x, int y);
};

int VScroll::ParseMouse(int x, int y)
{
    Rect controlBounds = WindowRect();
    int clampedX;
    if (controlBounds.Left() - 5 > x || controlBounds.Right() + 5 < x ||
        controlBounds.Top() - 5 > y || controlBounds.Bottom() + 5 < y)
        return Outside;
    if (pressedPart == Thumb)
        return Thumb;
    if (upGraphic) {
        if (controlBounds.Top() + upFrame.Height() - 1 >= y) {
            if (controlBounds.Left() > x)
                clampedX = controlBounds.Left();
            else if (controlBounds.Right() < x)
                clampedX = controlBounds.Right();
            else
                clampedX = x;
            if (!((ScrollGraphic*)upGraphic)->Sample(clampedX - controlBounds.Left(), y - controlBounds.Top()))
                return UpArrow;
        }
    } else {
        if (controlBounds.Top() + PaintWidth() - 1 >= y)
            return UpArrow;
    }
    if (thumbTop > y)
        return PageUp;
    if (thumbBottom >= y)
        return Thumb;
    if (downGraphic) {
        if (controlBounds.Bottom() - downFrame.Height() + 1 <= y) {
            if (controlBounds.Left() > x)
                clampedX = controlBounds.Left();
            else if (controlBounds.Right() < x)
                clampedX = controlBounds.Right();
            else
                clampedX = x;
            if (!((ScrollGraphic*)downGraphic)->Sample(clampedX - controlBounds.Left(), downFrame.Height() - (controlBounds.Bottom() - y)))
                return DownArrow;
        }
        return PageDown;
    } else {
        if (controlBounds.Bottom() - (PaintWidth() + 1) - 2 > y)
            return PageDown;
        else
            return DownArrow;
    }
}
