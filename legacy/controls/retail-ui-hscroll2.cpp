// HScroll::OnTimer. Next to the button handlers it flips their
// position/minimum comparisons, so it has its own unit.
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
    virtual void OnTimer(int id);
};
#pragma pack(pop)

struct HScrollCursorPoint { long x; long y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(HScrollCursorPoint* point);

struct HScrollBoundsView {
    unsigned char unknown00[0x14];
    Rect bounds;
};

// The arrows are square, as wide as the scrollbar is tall.
inline int ArrowSize(HScroll* bar) { return ((HScrollBoundsView*)bar)->bounds.Height(); }


// Auto-repeat while the button is held: the first tick switches from the
// 250 ms start delay to a 100 ms repeat. Each tick steps the position as
// long as the pointer is still over the region that was pressed.
void HScroll::OnTimer(int id)
{
    int oldPos = position;
    HScrollCursorPoint cursor;
    int pointX;
    int pointY;
    int piece;

    if (repeating) {
        windowManager->KillTimer(0, this);
        repeating = 0;
        windowManager->SetTimer(100, 0, this);
    }
    GetCursorPos(&cursor);
    pointX = cursor.x;
    pointY = cursor.y;
    piece = HitTest(pointX, pointY);
    if (hit == piece) {
        switch (piece) {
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
        if (maximum - page < position)
            position = maximum - page;
        if (position < minimum)
            position = minimum;
        if (position != oldPos)
            Paint();
        if (piece == 1 || piece == 2) {
            Rect area = WindowRect();
            Canvas* canvas = windowManager->BeginPaint(this);
            switch (piece) {
            case 1:
                if (position > minimum)
                    DrawLeftArrow(canvas, area.Left() + 1, area.Top() + 1, 0);
                break;
            case 2:
                if (maximum - page > position)
                    DrawRightArrow(canvas, area.Right() - ArrowSize(this) + 2, area.Top() + 1, 0);
                break;
            }
            windowManager->EndPaint();
        }
        if (position != oldPos)
            Parent()->OnCommand(this, 400);
    }
    id = 0;
    return;
}
