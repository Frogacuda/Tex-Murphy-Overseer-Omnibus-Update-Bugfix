#define RETAIL_HELP_DIALOG
#include "window-layout.h"

#include "retail-selection-history.h"
class Resource32 {
public:
    AAFont* GetAAFont(char*, char*);
    void FreeFont(AAFont*);
    void Delete_Font(AAFont*);
};
extern "C" Resource32* captionResources;
class ListBox;
class TextListView {
    Window* window;
    int ownsWindow;
public:
    TextListView(ListBox*);
    ~TextListView();
    void hook44B0EA();
    void clear();
    void show();
    void populate(char*);
};

#pragma pack(push, 1)
class RetailHelpDialog : public Dialog {
    Window* list;
    TextListView* view;
    char* title;
    char* content;
    char state111;
    int state112;
    int recordIndex;
    AAFont* font;
    Window* GetDlgItem(int);
    static void enableList(Window* target) {
        Window::WriteListStyle(target, Window::ReadStyle(target) | 0x4000);
        return;
    }
public:
    RetailHelpDialog(Window*, int, char*, char*);
    virtual ~RetailHelpDialog();
    void selectRecord(int);
    void initializeList();
    virtual void OnKeyDown(int key);
};
#pragma pack(pop)

void RetailHelpDialog::OnKeyDown(int key)
{
    if (key == 0x26 || key == 0x28)
        list->OnKeyDown(key);
    else
        Dialog::OnKeyDown(key);
    return;
}

extern "C" char* helpTextCursor;
extern "C" char* nextHelpTextField(char* text)
{
    if (text)
        helpTextCursor = text;
    else if (helpTextCursor)
        ++helpTextCursor;
    else
        return 0;
    char* start = helpTextCursor;
    while (*helpTextCursor && *helpTextCursor != '|')
        ++helpTextCursor;
    if (!*helpTextCursor)
        helpTextCursor = 0;
    else
        *helpTextCursor = 0;
    return start;
}

void RetailHelpDialog::initializeList()
{
    list = GetDlgItem(0x802);
    enableList(list);
    view = new TextListView((ListBox*)list);
    view->hook44B0EA();
    SetText(title, 0);
    view->populate(content);
    return;
}

extern "C" {
    extern RetailSelectionHistory* helpHistory;
    extern void* helpDisplay;
    void runHelpAction(Window*, char*);
    void prepareHelpDisplay(void*);
    void refreshHelpDisplay(void*);
}
void RetailHelpDialog::selectRecord(int index)
{
    recordIndex = index;
    if (!helpHistory->loadRecord(index)) {
        view->clear();
        return;
    }
    switch (helpHistory->getSelection()) {
    case 1:
        view->clear();
        title = helpHistory->getLabel();
        SetText(title, 0);
        content = helpHistory->getValue();
        view->populate(content);
        view->show();
        break;
    case 2:
        view->clear();
        title = helpHistory->getLabel();
        SetText(title, 0);
        content = helpHistory->getValue();
        view->populate(content);
        view->show();
        Hide(1);
        runHelpAction(this, title);
        prepareHelpDisplay(helpDisplay);
        refreshHelpDisplay(helpDisplay);
        Show();
        break;
    case 3:
        title = helpHistory->getLabel();
        break;
    }
    return;
}

RetailHelpDialog::RetailHelpDialog(Window*, int, char* data, char* label)
    : Dialog(0x3f0, 0, 0)
{
    SetRestore();
    state112 = 0;
    state111 = 0;
    title = label;
    content = data;
    font = captionResources->GetAAFont("fonts.ls", "bed24.mfa");
    return;
}

RetailHelpDialog::~RetailHelpDialog()
{
    delete view;
    captionResources->FreeFont(font);
    captionResources->Delete_Font(font);
    return;
}
