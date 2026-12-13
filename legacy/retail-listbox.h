#pragma once
#include "window-layout.h"

#pragma pack(push, 1)
struct lbstruct {
    int data;
    unsigned int flags;
    char text[1];
};

#pragma pack(pop)

class VScroll;

class ListBox : public Window {
    int count;
    int currentSelection;
    int topItem;
    int visibleItems;
    int itemHeight;
    int indexSize, indexIncrement;
    int memorySize, memoryIncrement, memoryUsed;
    int selectedCount;
    int* offsets;
    int sortIndex, sortLength, caseSort;
    int selectOnMouseMove, captured;
    int sortDirection;
    int repeatTimer, comboCaptured;
    int noCopyScroll;
    char* items;
    VScroll* scrollBar;
    int hideScrollBar;

    unsigned long ListStyle() { return style; }
    void SetScroll();
    int IsItemVisible(int index);
    void SetListStyle(unsigned long value) { style = value; }
    void PaintItem(Canvas* canvas, int index, int state);
    void UpdatePaint(int first, int last);
    void ResizeIndex();
    void ResizeMem();
    lbstruct* GetItem(int index);
public:
#ifdef RETAIL_TEXT_LIST_VIEW
    ListBox(int x, int y, int width, int height, Window* parent, int id, unsigned long style);
    static void EnableNoCopy(ListBox* list) { list->noCopyScroll = 1; }
#endif
    __declspec(dllexport) int GetTopItem() { return topItem; }
    __declspec(dllexport) int GetNumSelected() { return selectedCount; }
    __declspec(dllexport) void SetNoCopyScroll() { noCopyScroll = 1; }
    __declspec(dllexport) void SetItemHeight(int height) { itemHeight = height; }
    __declspec(dllexport) int GetIndexSize() { return indexSize; }
    __declspec(dllexport) int GetMemSize() { return memorySize; }
    __declspec(dllexport) void SetIndexInc(int increment) { indexIncrement = increment; }
    __declspec(dllexport) void SetMemInc(int increment) { memoryIncrement = increment; }
    __declspec(dllexport) virtual int Type() { return 0x40; }
    __declspec(dllexport) int GetCaseSort() { return caseSort; }
    __declspec(dllexport) void SetCaseSort(int value) { caseSort = value; }
    __declspec(dllexport) int GetSortDirection() { return sortDirection; }
    __declspec(dllexport) void SetSortDirection(int value) { sortDirection = value; }
    __declspec(dllexport) int GetSortIndex() { return sortIndex; }
    __declspec(dllexport) void SetSortIndex(int value) { sortIndex = value; }
    __declspec(dllexport) void SetSortLen(int length) { sortLength = length; }
    virtual void Paint();
    void Sort();
    void ShowForCombo();
    void ShowCurSel();
    virtual void OnSetFocus();
    virtual void OnLooseFocus(int target);
    virtual void OnKeyDown(int key);
    virtual void OnLBDown(int x, int y);
    virtual void OnLBUp(int x, int y);
    virtual void OnMouseMove(int x, int y);
    virtual void OnTimer(int timer);
    void SetNoSel();
    void SetMultiSel();
    void SetNoScroll();
    int FindItem(int data);
    int FindItem(char* text);
    int FindItemPartial(char* text);
    void RemoveItem(int index);
    void AdjustItem(int index, char* text);
    virtual void OnChar(int key);
    virtual void OnLBDblClick(int x, int y);
    int GetCount();
    int GetUsableWidth();
    int Reset(int releaseStorage);
    virtual void OnCommand(Window* control, int command);
    int AddItem(char* text, int data);
    void Select(int index);
    void Deselect(int index);
    int GetItem(int index, char* text, int limit);
    int GetCurSel();
    int SetCurSel(int index);
    int SetTopItem(int index);
    int GetItem(int index, char* text);
    int GetItemData(int index);
    int SetItemData(int index, int data);
    int IsItemSelected(int index);
};



