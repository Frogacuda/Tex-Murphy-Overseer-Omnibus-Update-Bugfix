#define RETAIL_OUT_OF_LINE_RECT
#include "retail-listbox.h"

extern int captionWindowBorder;

#pragma pack(push, 1)
struct ListPaintColor { unsigned char red, green, blue; };
#pragma pack(pop)

// The paint code uses the RGB setter and the rectangular area-copy slot.
class ListPaintSurface {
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
public:
    virtual ListPaintColor SetColor(ListPaintColor color);
private:
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
public:
    virtual void CopyArea(int sourceX, int sourceY, int destX, int destY, int width, int height);
};

struct ListPaintMode {
    unsigned char prefix[0x5e];
    unsigned short low : 3;
    unsigned short enabled : 1;
    unsigned short mode : 4;
    unsigned short other : 8;
    static int Enable(Canvas*& canvas) {
        struct { int enabled; } previous; previous.enabled = ((ListPaintMode*)canvas)->enabled;
        ((ListPaintMode*)canvas)->enabled = 1;
        canvas->SetRasterMode(((ListPaintMode*)canvas)->mode, -1);
        return previous.enabled;
    }
};

struct ListClipState {
    unsigned char prefix[0x20];
    Rect clipRectangle;
    Rect drawableRectangle;
    static Rect SetListClip(Canvas*& canvas, Rect area, int clipToDrawable)
    {
        Rect previous = ((ListClipState*)canvas)->clipRectangle;
        ((ListClipState*)canvas)->clipRectangle = clipToDrawable ? area.Intersect(((ListClipState*)canvas)->drawableRectangle) : area;
        return previous;
    }
};

inline Rect CopyListBounds(const Rect& value) { return value; }

void ListBox::UpdatePaint(int oldSelection, int oldTop)
{
    if (!IsVisible())
        return;
    Rect row = WindowRect();
    int clearY;
    Rect inner;
    if (!hideScrollBar)
        row.Right(row.Right() - 2 * captionWindowBorder);
    Canvas* drawing = windowManager->BeginPaint(this);
    ++row.left;
    ++row.top;
    --row.right;
    --row.bottom;
    CopyListBounds(row);
    ListClipState::SetListClip(drawing, row, 1);
    inner = row;
    ListPaintMode::Enable(drawing);
    Canvas::Fill(drawing, 1);
    if (oldSelection >= 0 && oldSelection != currentSelection && IsItemVisible(oldSelection)) {
        if (oldTop >= 0)
            PaintItem(drawing, oldSelection, oldTop);
        else
            PaintItem(drawing, oldSelection, -1);
    }
    if (oldTop >= 0 && oldTop != topItem) {
        if (oldTop - topItem == -1 && !noCopyScroll) {
            row = inner;
            row.Top(row.Top() + itemHeight);
            ((ListPaintSurface*)drawing)->CopyArea(row.Left(), row.Top(), inner.Left(), inner.Top(), inner.Width(), row.Height());
            PaintItem(drawing, topItem + visibleItems - 1, -1);
            clearY = visibleItems * itemHeight + inner.Top();
            if (inner.Bottom() >= clearY) {
                row = inner;
                row.Top(clearY);
                ((ListPaintSurface*)drawing)->SetColor(*(ListPaintColor*)&controlColors);
                drawing->DrawRectangle(row.left, row.top, row.right, row.bottom);
            }
        } else if (oldTop - topItem == 1 && !noCopyScroll) {
            row = inner;
            row.Bottom(row.Bottom() - itemHeight);
            ((ListPaintSurface*)drawing)->CopyArea(row.Left(), row.Top(), inner.Left(), inner.Top() + itemHeight, inner.Width(), row.Height());
            PaintItem(drawing, topItem, -1);
        } else {
            Paint();
            windowManager->EndPaint();
            return;
        }
    }
    if (oldSelection != currentSelection && IsItemVisible(currentSelection))
        PaintItem(drawing, currentSelection, -1);
    windowManager->EndPaint();
}

struct odstruct {
    Window* control;
    Canvas* canvas;
    Rect area;
    int type, id, index, state, data;
};

extern "C" char* __cdecl strstr(const char*, const char*);
extern "C" char listTabDelimiter[];

inline int Window::IsOwnerDraw()
{
    return (style & 0x200) ? 1 : 0;
}

void ListBox::PaintItem(Canvas* canvas, int index, int alternateTop)
{
    int top = topItem;
    if (alternateTop >= 0)
        top = alternateTop;
    if (!IsItemVisible(index))
        return;
    lbstruct* listItem = GetItem(index);
    if (!listItem)
        return;
    Rect row = WindowRect();
    if (!hideScrollBar)
        row.Right(row.Right() - 2 * captionWindowBorder);
    ++row.left;
    ++row.top;
    --row.right;
    --row.bottom;
    CopyListBounds(row);
    ListClipState::SetListClip(canvas, row, 1);
    int relativeIndex = index - top;
    int topY = itemHeight * relativeIndex + row.Top();
    row.Top(topY);
    row.Bottom(itemHeight + topY - 1);
    int selectMultiple = ListStyle() & 0x40000000;
    if (IsOwnerDraw()) {
        odstruct request;
        request.control = this;
        request.canvas = canvas;
        request.area = row;
        request.type = 0x83;
        request.id = GetID();
        request.index = index;
        request.state = 0;
        if (!IsEnabled())
            request.state += 4;
        if (((selectMultiple && (listItem->flags & 1)) || (!selectMultiple && currentSelection == index)) && !(ListStyle() & 0x4000)) {
            ++request.state;
            if (windowManager->InFocus() == this)
                request.state += 0x10;
        }
        request.data = listItem->data;
        Parent()->OnOwnerDraw(&request);
    } else {
        canvas->SetRasterMode(0, -1);
        Canvas::Fill(canvas, 1);
        if (!IsEnabled())
            ((ListPaintSurface*)canvas)->SetColor(*(ListPaintColor*)&controlColors.unknown[0x1e]);
        if (((selectMultiple && (listItem->flags & 1)) || (!selectMultiple && currentSelection == index)) && !(ListStyle() & 0x4000))
            ((ListPaintSurface*)canvas)->SetColor(*(ListPaintColor*)&controlColors.unknown[0x21]);
        else
            ((ListPaintSurface*)canvas)->SetColor(*(ListPaintColor*)&controlColors.unknown[0]);
        canvas->DrawRectangle(row.left, row.top, row.right, row.bottom);
        ListPaintMode::Enable(canvas);
        Canvas::MovePen(canvas, row.Left() + 1, topY + 1);
        if (!IsEnabled())
            ((ListPaintSurface*)canvas)->SetColor(*(ListPaintColor*)&controlColors.unknown[0x1b]);
        if (((selectMultiple && (listItem->flags & 1)) || (!selectMultiple && currentSelection == index)) && !(ListStyle() & 0x4000)) {
            if (windowManager->InFocus() == this)
                ((ListPaintSurface*)canvas)->SetColor(*(ListPaintColor*)&controlColors.unknown[0x15]);
            else
                ((ListPaintSurface*)canvas)->SetColor(*(ListPaintColor*)&controlColors.unknown[0x24]);
        } else {
            ((ListPaintSurface*)canvas)->SetColor(*(ListPaintColor*)&controlColors.unknown[0xc]);
        }
        char* tab = strstr(listItem->text, listTabDelimiter);
        if (tab)
            *tab = 0;
        canvas->DrawText(listItem->text, 0);
        if (tab)
            *tab = '\t';
    }
}


inline Rect InsetListBounds(Rect& area)
{
    Rect inset(area.left + 1, area.top + 1, area.right - 1, area.bottom - 1, 1);
    return inset;
}

void ListBox::Paint()
{
    if (!IsVisible())
        return;
    Rect row = WindowRect();
    if (!hideScrollBar) {
        row.Right(row.Right() - 2 * captionWindowBorder);
        ((Window*)scrollBar)->Paint();
    }
    Canvas* surface = windowManager->BeginPaint(this);
    if (windowManager->InFocus() == this)
        RaiseRect(surface, row);
    else
        LowerRect(surface, row);
    ListClipState::SetListClip(surface, InsetListBounds(row), 1);
    struct { int last, first, y, index; } paint;
    paint.y = row.Top() + 1;
    row.Left(row.Left() + 1);
    row.Right(row.Right() - 1);
    ListPaintMode::Enable(surface);
    Canvas::Fill(surface, 1);
    paint.first = topItem;
    paint.last = (visibleItems & ~0) + topItem;
    if (paint.last >= count)
        paint.last = count - 1;

    if (count > 0) {
        for (paint.index = paint.first; (paint.last & ~0) >= paint.index; ++paint.index) {
            PaintItem(surface, paint.index, -1);
            paint.y += itemHeight;
        }
    }
    if (paint.y < ListBottom() - 1) {
        row.Top(paint.y);
        row.Bottom(ListBottom() - 1);
        ((ListPaintSurface*)surface)->SetColor(*(ListPaintColor*)&controlColors);
        surface->DrawRectangle(row.left, row.top, row.right, row.bottom);
    }
    windowManager->EndPaint();
}

Rect::Rect(int x1, int y1, int x2, int y2, int normalize)
#include "retail-rect-constructor.inl"



