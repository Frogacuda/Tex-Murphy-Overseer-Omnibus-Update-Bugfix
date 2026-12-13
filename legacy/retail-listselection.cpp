#include "retail-listbox.h"

extern int captionWindowBorder;

void ListBox::ShowCurSel()
{
    if (currentSelection < 0)
        return;
    struct { int selection, top; } old;
    old.selection = currentSelection;
    old.top = topItem;
    if (topItem > currentSelection || topItem + visibleItems - 1 < currentSelection) {
        if (topItem > currentSelection)
            topItem = currentSelection;
        else
            topItem = currentSelection - visibleItems + 1;
    }
    UpdatePaint(old.selection, old.top);
    SetScroll();
}

void ListBox::ShowForCombo()
{
    if (!(style & 0x80000000UL))
        return;
    if ((currentSelection >= 0 && topItem > currentSelection) || topItem + visibleItems - 1 < currentSelection) {
        if (topItem > currentSelection)
            topItem = currentSelection;
        else
            topItem = currentSelection - visibleItems + 1;
        SetScroll();
    }
    ShowHidden();
    CaptureFocus(0);
    comboCaptured = 0;
}

void ListBox::OnLBUp(int x, int y)
{
    if (repeatTimer) {
        windowManager->KillTimer(0, this);
        repeatTimer = 0;
    }
    if ((style & 0x80000000UL) && !comboCaptured &&
        (ListLeft() > x || ListRight() < x || ListTop() > y || ListBottom() < y)) {
        comboCaptured = 1;
        ReleaseFocus();
        CaptureFocus(0);
        return;
    }
    if (captured)
        ReleaseFocus();
    captured = 0;
    if (style & 0x80000000UL) {
        MakeHidden();
        Parent()->OnCommand(this, 0x1F5);
    }
}

void ListBox::OnSetFocus()
{
    if (!IsVisible())
        return;
    Rect area = WindowRect();
    if (!hideScrollBar)
        area.Right(area.Right() - 2 * captionWindowBorder);
    Canvas* canvas = windowManager->BeginPaint(this);
    RaiseRect(canvas, area);
    if (IsItemVisible(currentSelection))
        UpdatePaint(currentSelection, -1);
    windowManager->EndPaint();
}

void ListBox::OnLooseFocus(int)
{
    if (!IsVisible())
        return;
    Rect area = WindowRect();
    if (!hideScrollBar)
        area.Right(area.Right() - 2 * captionWindowBorder);
    Canvas* canvas = windowManager->BeginPaint(this);
    LowerRect(canvas, area);
    PaintItem(canvas, GetCurSel(), -1);
    windowManager->EndPaint();
}
