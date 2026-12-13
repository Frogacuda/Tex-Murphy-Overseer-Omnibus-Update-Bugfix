#include "retail-listbox.h"

struct ListPoint { long x, y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(ListPoint* point);

void ListBox::OnKeyDown(int key)
{
    struct { int selection, top, multi; } old;
    old.selection = currentSelection;
    old.top = topItem;
    // The retail handler snapshots this style bit before processing the key.
    old.multi = ListStyle() & 0x40000000UL;
    if ((key == 0x1B || key == 0x0D) && (style & 0x80000000UL)) {
        ReleaseFocus();
        captured = 0;
        MakeHidden();
        Parent()->OnCommand(this, 501);
        Parent()->SetFocus();
        return;
    }
    switch (key) {
    case 0x26:
        --currentSelection;
        if (ListStyle() & 0x4000)
            --topItem;
        break;
    case 0x28:
        ++currentSelection;
        if (ListStyle() & 0x4000)
            ++topItem;
        break;
    case 0x21: currentSelection -= visibleItems - 1; break;
    case 0x22: currentSelection += visibleItems - 1; break;
    case 0x24: currentSelection = 0; break;
    case 0x23: currentSelection = count - 1; break;
    default:
        Parent()->OnKeyDown(key);
        if (key == 0x1B && windowManager->FocusCapture() == this)
            ReleaseFocus();
        return;
    }
    if (currentSelection < 0)
        currentSelection = 0;
    if ((currentSelection + 0) >= count)
        currentSelection = count - 1;
    if (IsItemVisible(currentSelection)) {
        // Keep the existing scroll position.
    } else {
        if (topItem > currentSelection)
            topItem = currentSelection;
        else
            topItem = currentSelection - visibleItems + 1;
    }
    if (count - visibleItems < topItem)
        topItem = count - visibleItems;
    if (topItem < 0)
        topItem = 0;
    if (currentSelection != old.selection || topItem != old.top) {
        UpdatePaint(old.selection, old.top);
        SetScroll();
        if ((style & 1) && !(style & 0x4000))
            Parent()->OnCommand(this, 500);
    }
}

void ListBox::OnTimer(int timer)
{
    ListPoint cursor;
    struct { int previousTop, row; } saved;
    GetCursorPos(&cursor);
    int x = cursor.x;
    int y = cursor.y;
    if (!captured) {
        windowManager->KillTimer(0, this);
        repeatTimer = 0;
        return;
    }
    Rect area = WindowRect();
    if (area.Left() > x || area.Right() < x)
        return;
    saved.row = (y - area.Top() - 1) / itemHeight;
    if ((area.Top() > y && saved.row <= 0) || visibleItems <= saved.row) {
        saved.previousTop = topItem;
        int previousSelection = currentSelection;
        if (saved.row <= 0) {
            --topItem;
            --currentSelection;
        } else {
            ++topItem;
            ++currentSelection;
        }
        if (currentSelection < 0)
            currentSelection = 0;
        if (count <= currentSelection)
            currentSelection = count - 1;
        if (count - visibleItems < topItem)
            topItem = count - visibleItems;
        if (topItem < 0)
            topItem = 0;
        if (topItem != saved.previousTop || currentSelection != previousSelection) {
            UpdatePaint(previousSelection, saved.previousTop);
            SetScroll();
            if (style & 1)
                Parent()->OnCommand(this, 500);
        }
    }
    timer = 0;
}





extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);

__declspec(dllexport) inline Window* WinMan::InWindow(int x, int y)
{
    return InWindow(root, x, y);
}

void ListBox::OnLBDown(int x, int y)
{
    struct { Window* target; int anchor, index, row; } selection;
    if ((style & 0x80000000UL) &&
        (ListLeft() > x || ListRight() < x || ListTop() > y || ListBottom() < y)) {
        ReleaseFocus();
        MakeHidden();
        selection.target = windowManager->InWindow(x, y);
        if (selection.target != Parent()) {
            selection.target->SetFocus();
            selection.target->OnLBDown(x, y);
        } else {
            Parent()->SetFocus();
        }
        return;
    }
    if (!IsEnabled())
        return;
    if (ListStyle() & 0x40000000UL) {
        Rect area = WindowRect();

        selection.row = (y - area.Top() - 1) / itemHeight;
        if (selection.row < 0)
            selection.row = 0;
        if (visibleItems <= selection.row)
            selection.row = visibleItems - 1;
        selection.row += topItem;
        if (GetAsyncKeyState(0x10) & 0x8000) {
            selection.anchor = -1;
            for (selection.index = 0; selection.index < count; ++selection.index) {
                if (IsItemSelected(selection.index)) {
                    selection.anchor = selection.index;
                    break;
                }
            }
            if (selection.anchor == -1 || selection.row == selection.anchor)
                return;
            if (selection.row < selection.anchor) {
                for (selection.index = selection.row; (selection.anchor + 0) >= selection.index; ++selection.index)
                    Select(selection.index);
            } else {
                for (selection.index = selection.anchor; (selection.row + 0) >= selection.index; ++selection.index)
                    Select(selection.index);
            }
        } else if (GetAsyncKeyState(0x11) & 0x8000) {
            if (IsItemSelected(selection.row))
                Deselect(selection.row);
            else
                Select(selection.row);
        } else {
            for (selection.index = 0; selection.index < count; ++selection.index)
                if (IsItemSelected(selection.index))
                    Deselect(selection.index);
            Select(selection.row);
        }
        Paint();
        if (style & 1)
            Parent()->OnCommand(this, 500);
    } else {
        CaptureFocus(1);
        captured = 1;
        selectOnMouseMove = 1;
        OnMouseMove(x, y);
        selectOnMouseMove = 0;
    }
}

Window* WinMan::InWindow(Window* start, int x, int y)
{
    if (captureChildExclude)
        return focusCapture;
    if (start) {
        struct { Window* child; Window* hit; } search;
        search.child = start->LastChild();
        while (search.child) {
            search.hit = InWindow(search.child, x, y);
            if (search.hit)
                return search.hit;
            search.child = search.child->PrevSibling();
        }
        if (!start->OnHitTest(x, y))
            start = 0;
    }
    return start;
}

void ListBox::OnMouseMove(int x, int y)
{
    struct { int index; int row; int previous; } tracking;
    tracking.previous = currentSelection;
    if (!captured)
        return;
    Rect area = WindowRect();
    if (area.Left() > x || area.Right() < x)
        return;
    tracking.row = (y - area.Top() - 1) / itemHeight;
    if ((area.Top() > y && tracking.row <= 0) || visibleItems <= tracking.row) {
        if (!repeatTimer) {
            windowManager->SetTimer(100, 0, this);
            repeatTimer = 1;
        }
    } else if (repeatTimer) {
        windowManager->KillTimer(0, this);
        repeatTimer = 0;
    }
    if (tracking.row < 0)
        tracking.row = 0;
    if (visibleItems <= tracking.row)
        tracking.row = visibleItems - 1;
    if (ListStyle() & 0x40000000UL) {
        if (selectOnMouseMove) {
            tracking.index = topItem + tracking.row;
            if (tracking.index >= count)
                return;
            lbstruct* item = GetItem(tracking.index);
            item->flags ^= 1;
            if (item->flags & 1)
                ++selectedCount;
            else
                --selectedCount;
            UpdatePaint(tracking.index, -1);
            if (style & 1)
                Parent()->OnCommand(this, 500);
        }
    } else {
        currentSelection = topItem + tracking.row;
        if (count <= currentSelection)
            currentSelection = count - 1;
        if (currentSelection != tracking.previous) {
            UpdatePaint(tracking.previous, -1);
            if (style & 1)
                Parent()->OnCommand(this, 500);
        }
    }
}




