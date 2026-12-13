#include "retail-scroll.h"

// Scrollbar arrow painters. The plain arrow uses the bevel helpers and a
// three-line chevron with a two-by-three stem; the graphic arrow copies the
// pressed or released frame from the arrow image with a magenta color key.

#pragma pack(push, 1)
struct ArrowColor { unsigned char red, green, blue; };
#pragma pack(pop)
struct ArrowKey { unsigned long value; };
struct ArrowPixel { unsigned char* address; };

class ArrowSurface {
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
public:
    virtual ArrowKey MakeKey(int red, int green, int blue);
    virtual ArrowColor SetColor(ArrowColor color);
    unsigned char unknown04[0x5a];
    unsigned short low : 3;
    unsigned short keyed : 1;
    unsigned short mode : 4;
    unsigned short other : 8;
    unsigned char unknown60[0x74];
    ArrowKey key;

    ArrowPixel Plot(int x, int y);
    void LineTo(int x, int y);
    void DrawArea(Rect area);
    void Blit(int x, int y, Canvas* source, Rect area);
    static void SetKey(Canvas*& canvas, ArrowKey value) { ((ArrowSurface*)canvas)->key = value; }
    static int EnableKey(Canvas*& canvas)
    {
        int previous = ((ArrowSurface*)canvas)->keyed;
        ((ArrowSurface*)canvas)->keyed = 1;
        canvas->SetRasterMode(((ArrowSurface*)canvas)->mode, -1);
        return previous;
    }
};

struct ArrowShift {
    int x, y;
    ArrowShift() { x = y = 0; }
};

struct ArrowFrame : Rect {
    Rect Shift(ArrowShift shift)
    {
        return Rect(left + shift.x, top + shift.y, right + shift.x, bottom + shift.y, 1);
    }
    Rect Inset()
    {
        Rect area(left + 1, top + 1, right - 1, bottom - 1, 1);
        return area;
    }
};

extern unsigned long scrollArrowColor;

void VScroll::DrawDownArrow(Canvas* canvas, int released)
{
    if (downGraphic) {
        ArrowShift bump;
        if (released) {
            bump.x = downGraphic->Width() - downFrame.Width();
            bump.y = downGraphic->Height() - downFrame.Height();
        }
        ArrowSurface::SetKey(canvas, ((ArrowSurface*)canvas)->MakeKey(0xFC, 0, 0xFC));
        ArrowSurface::EnableKey(canvas);
        ((ArrowSurface*)canvas)->Blit(ListLeft(), ListBottom() - downFrame.Height() + 1, downGraphic, ((ArrowFrame&)downFrame).Shift(bump));
        return;
    }
    int bx, by;
    int ox = ListLeft() + 1;
    int oy = ListBottom() - (PaintWidth() + 1) + 2;
    Rect edge(ox, oy, ox + PaintWidth() - 2, oy + PaintWidth() - 2, 1);
    if (released)
        RaiseRect(canvas, edge);
    else
        LowerRect(canvas, edge);
    canvas->SetRasterMode(0, -1);
    ((ArrowSurface*)canvas)->SetColor(*(ArrowColor*)&controlColors);
    Canvas::Fill(canvas, 1);
    ((ArrowSurface*)canvas)->DrawArea(((ArrowFrame&)edge).Inset());
    bx = ox + (PaintWidth() - 1) / 2;
    by = oy + (PaintWidth() - 1) / 2 + 3;
    if (!released) {
        ++bx;
        ++by;
    }
    if (!IsEnabled())
        ((ArrowSurface*)canvas)->SetColor(*(ArrowColor*)((char*)&controlColors + 6));
    else
        Canvas::SetColor(canvas, scrollArrowColor);
    ((ArrowSurface*)canvas)->Plot(bx, by);
    --bx;
    --by;
    Canvas::MovePen(canvas, bx, by);
    ((ArrowSurface*)canvas)->LineTo(bx + 2, by);
    --bx;
    --by;
    Canvas::MovePen(canvas, bx, by);
    ((ArrowSurface*)canvas)->LineTo(bx + 4, by);
    --bx;
    --by;
    Canvas::MovePen(canvas, bx, by);
    ((ArrowSurface*)canvas)->LineTo(bx + 6, by);
    bx += 2;
    --by;
    Rect tail(bx, by - 3, bx + 2, by, 1);
    Canvas::Fill(canvas, 1);
    canvas->DrawRectangle(tail.left, tail.top, tail.right, tail.bottom);
}
