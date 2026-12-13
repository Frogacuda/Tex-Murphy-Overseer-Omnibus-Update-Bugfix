#include "retail-listbox.h"
#include "retail-scroll.h"

extern "C" {
    void* __cdecl memmove(void*, const void*, unsigned int);
    int __cdecl strcmp(const char*, const char*);
    unsigned int __cdecl strlen(const char*);
    char* __cdecl strncpy(char*, const char*, unsigned int);
    char* __cdecl _strupr(char*);
}
#pragma intrinsic(strcmp, strlen)

void ListBox::RemoveItem(int index)
{
    memmove(&offsets[index], offsets + (index + 1), (count - index - 1) * sizeof(int));
    if (currentSelection > index)
        --currentSelection;
    if (currentSelection == index)
        currentSelection = -1;
    --count;
    SetScroll();
}

void ListBox::SetMultiSel()
{
    SetListStyle(ListStyle() | 0x40000000);
}

void ListBox::SetNoSel()
{
    SetListStyle(ListStyle() | 0x4000);
}

void ListBox::OnLBDblClick(int x, int y)
{
    if (currentSelection >= 0)
        Parent()->OnCommand(this, 0x1F6);
    x = y;
}





void ListBox::AdjustItem(int index, char* text)
{
    struct { int newLength, oldLength; lbstruct* item; } update;
    if (index < count && count > 0) {
        update.item = (lbstruct*)(items + offsets[index]);
        update.oldLength = strlen(update.item->text);
        update.newLength = strlen(text);
        strncpy(update.item->text, text, update.newLength < update.oldLength ? update.newLength : update.oldLength);
    }
}

int ListBox::FindItemPartial(char* text)
{
    struct {
        lbstruct* item;
        int index;
        char* query;
        char* label;
        char letter;
    } search;
    _strupr(text);
    for (search.index = 0; search.index < count; ++search.index) {
        search.item = GetItem(search.index);
        search.label = search.item->text;
        search.query = text;
        do {
            search.letter = *search.label;
            if (search.letter > 0x60)
                search.letter -= 0x20;
            if (*search.query != search.letter)
                break;
            ++search.query;
            ++search.label;
        } while (*search.query && *search.label);
        if (!*search.query)
            return search.index;
    }
    return -1;
}

void ListBox::SetNoScroll()
{
    scrollBar->MakeHidden();
    hideScrollBar = 1;
}

void ListBox::OnChar(int key)
{
    Parent()->OnChar(key);
}



int ListBox::FindItem(char* text)
{
    struct { lbstruct* item; int index; } search;
    for (search.index = 0; search.index < count; ++search.index) {
        search.item = GetItem(search.index);
        if (!strcmp(text, search.item->text))
            return search.index;
    }
    return -1;
}

int ListBox::FindItem(int data)
{
    struct { lbstruct* item; int index; } search;
    for (search.index = 0; search.index < count; ++search.index) {
        search.item = GetItem(search.index);
        if (search.item->data == data)
            return search.index;
    }
    return -1;
}
