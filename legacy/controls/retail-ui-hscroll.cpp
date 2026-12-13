// HScroll mouse handlers. The class view here is separate from the one in
// retail-ui-misc.cpp so that these bodies do not disturb that unit.
#include "window-layout.h"

#pragma pack(push, 1)
class HScroll : public Window {
    unsigned char unknown84[0x0C];
    int hit;
    int minimum;
    int maximum;
    int position;
    int dragStart;
    unsigned char unknownA4[8];
    int page;
    int dragX;
    int timing;
    int repeating;
    int HitTest(int x, int y);
    void DrawLeftArrow(Canvas* canvas, int x, int y, int pressed);
    void DrawRightArrow(Canvas* canvas, int x, int y, int pressed);
public:
    virtual void OnLBDown(int x, int y);
    virtual void OnLBUp(int x, int y);
};
#pragma pack(pop)

struct HScrollBoundsView {
    unsigned char unknown00[0x14];
    Rect bounds;
};

// The arrows are square, as wide as the scrollbar is tall.
inline int ArrowSize(HScroll* bar) { return ((HScrollBoundsView*)bar)->bounds.Height(); }

// Hit codes: 1 left arrow, 2 right arrow, 3 thumb, 4 and 5 the track on
// either side of the thumb. Arrows and track auto-repeat from a 250 ms
// timer; the thumb starts a drag.
void HScroll::OnLBDown(int x, int y)
{
    Canvas* canvas;

    if (!IsEnabled())
        return;
    Rect area = WindowRect();
    CaptureFocus(0);
    hit = HitTest(x, y);
    canvas = windowManager->BeginPaint(this);
    switch (hit) {
    case 1:
        if (position > minimum)
            DrawLeftArrow(canvas, area.Left() + 1, area.Top() + 1, 0);
        break;
    case 2:
        if (maximum - page > position)
            DrawRightArrow(canvas, area.Right() - ArrowSize(this) + 2, area.Top() + 1, 0);
        break;
    case 3:
        dragStart = position;
        dragX = x;
        break;
    }
    if (hit == 1 || hit == 2 || hit == 4 || hit == 5) {
        windowManager->SetTimer(250, 0, this);
        repeating = 1;
        timing = 1;
    }
    windowManager->EndPaint();
    return;
}


// Releasing the mouse redraws a pressed arrow raised. If the button comes
// up over the region it went down on, the arrows step by one and the track
// by a page. The position is clamped and the parent gets command 400 if
// it changed.
void HScroll::OnLBUp(int x, int y)
{
    int oldPos = position;
    Canvas* canvas;
    int region;

    if (timing) {
        windowManager->KillTimer(0, this);
        timing = 0;
    }
    if (windowManager->FocusCapture() == this)
        ReleaseFocus();
    region = HitTest(x, y);
    Rect rect = WindowRect();
    canvas = windowManager->BeginPaint(this);
    switch (region) {
    case 1:
        DrawLeftArrow(canvas, rect.Left() + 1, rect.Top() + 1, 1);
        break;
    case 2:
        DrawRightArrow(canvas, rect.Right() - ArrowSize(this) + 2, rect.Top() + 1, 1);
        break;
    }
    windowManager->EndPaint();
    if (hit == region) {
        switch (region) {
        case 1:
            position--;
            break;
        case 2:
            position++;
            break;
        case 4:
            position -= page;
            break;
        case 5:
            position += page;
            break;
        }
    }
    if (maximum - page < position)
        position = maximum - page;
    if (position < minimum)
        position = minimum;
    if (position != oldPos || hit == 3)
        Paint();
    if (position != oldPos)
        Parent()->OnCommand(this, 400);
    hit = 0;
    return;
}

