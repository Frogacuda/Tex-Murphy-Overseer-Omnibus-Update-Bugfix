#define RETAIL_TEXT_LIST_VIEW
#include "retail-listbox.h"

class TextListView {
    Window* window;
    int ownsWindow;
public:
    TextListView(ListBox* target);
    TextListView(int x, int y, int width, int height, Window* parent);
    ~TextListView();
    void setText(char* text);
    void clear();
    void enableListStyle();
    void hook44B0EA();
    void show();
    int itemText(int index, char* text);
    int add(char* text);
    int setData(int index, int data);
    int data(int index);
    int selection();
};

TextListView::TextListView(ListBox* target)
{
    window = target;
    Window::WriteStyle(window, Window::ReadStyle(window) | 0x4000);
    ListBox::EnableNoCopy((ListBox*)window);
    ownsWindow = 0;
    return;
}

TextListView::~TextListView()
{
    if (ownsWindow && window) {
        window->Hide(1);
        delete window;
    }
    return;
}

void TextListView::setText(char* text)
{
    window->SetText(text, 0);
    return;
}

void TextListView::clear()
{
    if (!window)
        return;
    ((ListBox*)window)->Reset(1);
}

void TextListView::show()
{
    window->Show();
}

int TextListView::itemText(int index, char* text)
{
    return ((ListBox*)window)->GetItem(index, text);
}

int TextListView::add(char* text)
{
    return ((ListBox*)window)->AddItem(text, 0);
}

int TextListView::setData(int index, int data)
{
    return ((ListBox*)window)->SetItemData(index, data);
}

int TextListView::data(int index)
{
    return ((ListBox*)window)->GetItemData(index);
}

int TextListView::selection()
{
    return ((ListBox*)window)->GetCurSel();
}

void TextListView::enableListStyle()
{
    Window::WriteStyle(window, Window::ReadStyle(window) | 0x4000);
    return;
}

void TextListView::hook44B0EA()
{
    return;
}



TextListView::TextListView(int x, int y, int width, int height, Window* parent)
{
    window = new ListBox(x, y, width, height, parent, 0, 0x4000);
    window->Show();
    ((ListBox*)window)->SetNoCopyScroll();
    ownsWindow = 1;
    return;
}

class OwnedListWindow {
    Window* window;
    int ownsWindow;
public:
    OwnedListWindow(int x, int y, int width, int height, Window* parent);
};
OwnedListWindow::OwnedListWindow(int x, int y, int width, int height, Window* parent)
{
    window = new ListBox(x, y, width, height, parent, 0, 0x4000);
    window->Show();
    ownsWindow = 1;
}
