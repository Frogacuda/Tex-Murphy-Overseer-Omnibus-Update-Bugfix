// The caption window stores its lines in the exported ListBox control.
#include "retail-listbox.h"
#include "retail-scroll.h"

extern "C" {
    void* __cdecl memcpy(void*, const void*, unsigned int);
    void* __cdecl memmove(void*, const void*, unsigned int);
    int __cdecl strncmp(const char*, const char*, unsigned int);
    int __cdecl _strnicmp(const char*, const char*, unsigned int);
    char* __cdecl strcpy(char*, const char*);
    unsigned int __cdecl strlen(const char*);
}
#pragma intrinsic(memcpy, strcpy, strlen)

extern int captionWindowBorder;
#pragma pack(push, 1)
struct ListColor { unsigned char red, green, blue; };
#pragma pack(pop)

// Partial view of the retail Canvas vtable. Reset calls slot 11 with a packed RGB value.
class ListCanvas {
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
    virtual ListColor SetColor(ListColor color);
};

int ListBox::Reset(int releaseStorage)
{
    if (IsVisible()) {
        Canvas* canvas = windowManager->BeginPaint(this);
        Rect area = WindowRect();
        if (!hideScrollBar)
            area.Right(area.Right() - 2 * captionWindowBorder);
        area.Left(area.Left() + 1);
        area.Right(area.Right() - 1);
        area.Bottom(area.Bottom() - 1);
        area.Top(area.Top() + 1);
        Canvas::Fill(canvas, 1);
        ((ListCanvas*)canvas)->SetColor(*(ListColor*)&controlColors);
        canvas->DrawRectangle(area.left, area.top, area.right, area.bottom);
        windowManager->EndPaint();
    }
    count = 0;
    selectedCount = 0;
    currentSelection = -1;
    topItem = 0;
    if (releaseStorage) {
        if (items)
            delete[] items;
        if (offsets)
            delete[] offsets;
        indexSize = 0;
        memorySize = 0;
        memoryUsed = 0;
        offsets = 0;
        items = 0;
        ResizeIndex();
        ResizeMem();
    }
    SetScroll();
    return 0;
}

void ListBox::Sort()
{
    struct {
        int right, left, gap, comparison, swaps;
        lbstruct* second;
        lbstruct* first;
    } pass;
    for (pass.gap = (count + 1) / 2; pass.gap; pass.gap = (pass.gap + 1) / 2) {
        pass.swaps = 0;
        for (pass.left = 0, pass.right = pass.gap; pass.right < count; ++pass.left, ++pass.right) {
            pass.first = (lbstruct*)(items + offsets[pass.left]);
            pass.second = (lbstruct*)(items + offsets[pass.right]);
            if (caseSort)
                pass.comparison = strncmp(pass.first->text + sortIndex, pass.second->text + sortIndex, sortLength);
            else
                pass.comparison = _strnicmp(pass.first->text + sortIndex, pass.second->text + sortIndex, sortLength);
            if (sortDirection)
                pass.comparison = 0 - pass.comparison;
            if (pass.comparison > 0) {
                pass.comparison = offsets[pass.left];
                offsets[pass.left] = offsets[pass.right];
                offsets[pass.right] = pass.comparison;
                ++pass.swaps;
            }
        }
        if (pass.gap == 1 && !pass.swaps)
            break;
    }
}

int ListBox::SetItemData(int index, int data)
{
    struct {
        lbstruct* item;
        int previous;
    } change;
    change.item = GetItem(index);
    if (!change.item)
        return -1;
    change.previous = change.item->data;
    change.item->data = data;
    return change.previous;
}

int ListBox::SetCurSel(int index)
{
    if (ListStyle() & 0x40000000UL)
        return -1;
    if (index < -1 || index >= count)
        return currentSelection;
    int previous = currentSelection;
    currentSelection = index;
    if (index != previous && (IsItemVisible(index) || IsItemVisible(previous)))
        UpdatePaint(previous, -1);
    return previous;
}

void ListBox::Select(int index)
{
    lbstruct* item = GetItem(index);
    if (IsItemSelected(index))
        return;
    if (!item)
        return;
    ++selectedCount;
    item->flags |= 1;
    UpdatePaint(index, -1);
}

int ListBox::IsItemVisible(int index)
{
    if (index < topItem)
        return 0;
    if (index > topItem + visibleItems - 1)
        return 0;
    return IsVisible();
}

void ListBox::ResizeMem()
{
    struct {
        int oldSize;
        char* replacement;
    } resize;
    resize.oldSize = memorySize;
    memorySize += memoryIncrement;
    resize.replacement = new char[memorySize];
    memcpy(resize.replacement, items, resize.oldSize);
    if (items) {
        delete[] items;
    }
    items = resize.replacement;
}

int ListBox::AddItem(char* text, int data)
{
    int index;
    {
        struct {
            int low;
            int comparison;
            int newStart;
            int existingStart;
            int high;
            int middle;
            char* existing;
            lbstruct* item;
            int length;
            int comparisonLength;

        } insert;
        insert.length = strlen(text);
        if (memorySize - memoryUsed < insert.length + (int)sizeof(lbstruct))
            ResizeMem();
        if (count == indexSize)
            ResizeIndex();
        insert.item = (lbstruct*)(items + memoryUsed);
        insert.item->data = data;
        insert.item->flags = 0;
        strcpy(insert.item->text, text);
        if (style & 4) {
            insert.high = count - 1;
            insert.low = 0;
            insert.newStart = sortIndex;
            if (sortIndex) {
                insert.comparisonLength = strlen(text);
                if (sortIndex < insert.comparisonLength)
                    insert.newStart = insert.comparisonLength;
            }
            while ((insert.low & ~0) < insert.high) {
                insert.middle = (insert.high + (&insert.low)[0]) / 2;
                insert.existing = GetItem(insert.middle)->text;
                insert.existingStart = sortIndex;
                if (sortIndex) {
                    insert.comparisonLength = strlen(insert.existing);
                    if (sortIndex < insert.comparisonLength)
                        insert.existingStart = insert.comparisonLength;
                }
                if (caseSort) {
                    insert.comparison = strncmp(text + insert.newStart, insert.existing + insert.existingStart, sortLength);
                } else {
                    insert.comparison = _strnicmp(text + insert.newStart, insert.existing + insert.existingStart, sortLength);
                }
                if (sortDirection)
                    insert.comparison = 0 - insert.comparison;
                if (insert.comparison < 0) {
                    insert.high = insert.middle - 1;
                } else if (insert.comparison > 0) {
                    insert.low = insert.middle + 1;
                } else {
                    insert.low = insert.middle;
                    break;
                }
            }
            insert.existing = GetItem(insert.low)->text;
            if (count > 0) {
                insert.existingStart = sortIndex;
                if (sortIndex) {
                    insert.comparisonLength = strlen(insert.existing);
                    if (sortIndex < insert.comparisonLength)
                        insert.existingStart = insert.comparisonLength;
                }
                if (caseSort) {
                    insert.comparison = strncmp(text + insert.newStart, insert.existing + insert.existingStart, sortLength);
                } else {
                    insert.comparison = _strnicmp(text + insert.newStart, insert.existing + insert.existingStart, sortLength);
                }
                if (sortDirection)
                    insert.comparison = 0 - insert.comparison;
            } else {
                insert.comparison = 0;
            }
            if (insert.comparison > 0)
                ++insert.low;
            index = insert.low;
            memmove(&offsets[index + 1], offsets + index, (count - index) * 4);
            offsets[index] = memoryUsed;
        } else {
            index = count;
            offsets[count] = memoryUsed;
        }
        memoryUsed = memoryUsed + insert.length + sizeof(lbstruct);
        ++count;
        if (currentSelection >= index)
            ++currentSelection;
        SetScroll();
    }
    return index;
}

void ListBox::SetScroll()
{
    scrollBar->SetRange(0, count - 1, visibleItems);
    scrollBar->SetPos(topItem);
}



lbstruct* ListBox::GetItem(int index)
{
    if (index < count && count > 0) {
        return (lbstruct*)(items + offsets[index]);
    } else {
        return 0;
    }
}





void ListBox::ResizeIndex()
{
    struct {
        int oldSize;
        int* replacement;
    } resize;
    resize.oldSize = indexSize;
    indexSize += indexIncrement;
    resize.replacement = new int[indexSize];
    memcpy(resize.replacement, offsets, resize.oldSize * 4);
    if (offsets) {
        delete[] offsets;
    }
    offsets = resize.replacement;
}



int ListBox::GetItemData(int index)
{
    lbstruct* item = GetItem(index);
    if (!item)
        return 0;
    return item->data;
}

int ListBox::GetCount()
{
    return count;
}



int ListBox::SetTopItem(int index)
{
    int previous = topItem;
    topItem = index;
    if (topItem > count - visibleItems)
        topItem = count - visibleItems;
    if (topItem < 0)
        topItem = 0;
    if (previous != index)
        UpdatePaint(-1, previous);
    SetScroll();
    return previous;
}

int ListBox::GetItem(int index, char* text)
{
    if (index < 0)
        return 0;
    lbstruct* item = GetItem(index);
    if (!item)
        return 0;
    if (text)
        strcpy(text, item->text);
    return strlen(text);
}

void ListBox::Deselect(int index)
{
    lbstruct* item = GetItem(index);
    if (!IsItemSelected(index))
        return;
    if (!item)
        return;
    --selectedCount;
    item->flags &= ~1;
    UpdatePaint(index, -1);
}



void ListBox::OnCommand(Window* control, int command)
{
    if (command == 0x190) {
        int previous = topItem;
        topItem = scrollBar->GetPos();
        if (topItem != previous)
            UpdatePaint(-1, previous);
    }
    control = 0;
}

int ListBox::GetCurSel()
{
    if (ListStyle() & 0x40000000UL)
        return -1;
    return currentSelection;
}

int ListBox::IsItemSelected(int index)
{
    lbstruct* item = GetItem(index);
    if (!item)
        return 0;
    return (item->flags & 1) ? 1 : 0;
}

int ListBox::GetItem(int index, char* text, int limit)
{
    lbstruct* item = GetItem(index);
    if (!item)
        return 0;
    if (text) {
        if (strlen(item->text) >= (unsigned int)limit) {
            memcpy(text, item->text, limit - 2);
            text[limit - 1] = 0;
        } else {
            strcpy(text, item->text);
        }
    }
    return strlen(text);
}
