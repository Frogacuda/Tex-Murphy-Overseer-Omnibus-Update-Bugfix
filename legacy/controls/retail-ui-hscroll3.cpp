#define RETAIL_SCROLL_DRAG_RECT
// HScroll::OnMouseMove, which tracks the arrows and drags the thumb.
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
    virtual void OnMouseMove(int x, int y);
};
#pragma pack(pop)

extern unsigned long scrollThumbColor;

struct HScrollBoundsView {
    unsigned char unknown00[0x14];
    Rect bounds;
};

// The arrows are square, as wide as the scrollbar is tall.
inline int ArrowSize(HScroll* bar) { return ((HScrollBoundsView*)bar)->bounds.Height(); }


// While an arrow is held, moving off it raises it and moving back sinks
// it again. Dragging the thumb maps the pointer onto the track between the
// arrows, repaints, and draws a dotted outline where the thumb will land.
void HScroll::OnMouseMove(int x, int y)
{
    if (!hit)
        return;
    int button = HitTest(x, y);
    if (!button)
        button = hit;
    Rect rect = WindowRect();
    Canvas* canvas = windowManager->BeginPaint(this);
    if (hit == button) {
        switch (hit) {
        case 1:
            if (position > minimum)
                DrawLeftArrow(canvas, rect.Left() + 1, rect.Top() + 1, 0);
            break;
        case 2:
            if (maximum - page > position)
                DrawRightArrow(canvas, rect.Right() - ArrowSize(this) + 2, rect.Top() + 1, 0);
            break;
        case 3: {
            struct { int delta, oldMode, length; } dragging;
            int original;

            if (rect.Left() + PaintHeight(this) + ArrowSize(this) / 2 > x)
                x = rect.Left() + PaintHeight(this) + ArrowSize(this) / 2;
            if (rect.Right() - ArrowSize(this) - ArrowSize(this) / 2 + 1 < x)
                x = rect.Right() - ArrowSize(this) - ArrowSize(this) / 2 + 1;
            dragging.delta = x - (rect.Left() + PaintHeight(this)) - ArrowSize(this) / 2;
            if (dragging.delta < 0)
                dragging.delta = 0;
            dragging.length = rect.Width() - ArrowSize(this) * 3 + 1;
            original = position;
            position = minimum + (maximum - page - minimum) * dragging.delta / dragging.length;
            if (maximum - page < position)
                position = maximum - page;
            if (position < minimum)
                position = minimum;
            Paint();
            dragging.oldMode = canvas->SetRasterMode(1, -1);
            Canvas::SetColor(canvas, scrollThumbColor);
            Canvas::Fill(canvas, 0);
            Rect ghost(x - ArrowSize(this) / 2 - 1, rect.Top() + 1, x + ArrowSize(this) / 2, rect.Bottom() - 1, 1);
            canvas->DrawRectangle(ghost.left, ghost.top, ghost.right, ghost.bottom);
            canvas->SetRasterMode(dragging.oldMode, -1);
            if (position != original)
                Parent()->OnCommand(this, 400);
            break;
        }
        }
    } else {
        switch (hit) {
        case 1:
            DrawLeftArrow(canvas, rect.Left() + 1, rect.Top() + 1, 1);
            break;
        case 2:
            DrawRightArrow(canvas, rect.Right() - ArrowSize(this) + 2, rect.Top() + 1, 1);
            break;
        case 3:
            if (position != dragStart) {
                position = dragStart;
                Paint();
                Parent()->OnCommand(this, 400);
            }
            break;
        }
    }
    windowManager->EndPaint();
    return;
}
