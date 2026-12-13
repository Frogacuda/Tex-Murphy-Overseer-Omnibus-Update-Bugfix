#define RETAIL_TEXT_LIST_VIEW
#include "retail-listbox.h"

struct MenuSurface {
    char prefix[8];
    int width, height;
    int Width() { return width; }
    int Height() { return height; }
};
struct MenuManager {
    int quit;
    Window* root;
    char gap[0x14];
    MenuSurface* screen;
    Window* Root() { return root; }
    MenuSurface* Screen() { return screen; }
};
extern "C" MenuManager* menuManager;
inline Window::Window(int x, int y, int width, int height, Window* owner, int windowId, unsigned long flags)
{
    restore = 0;
    OpenWindow(x, y, width, height, owner, windowId, flags);
}
inline ControlColor Window::GetControlColors() { return controlColors; }
class MenuListWindow : public Window {
    ListBox* list;
public:
    MenuListWindow();
    virtual ~MenuListWindow();
};

MenuListWindow::MenuListWindow() : Window(0, 0, 640, 480, menuManager->Root(), -1, 0)
{
    list = new ListBox((menuManager->Screen()->Width() - 400) / 2,
                       (menuManager->Screen()->Height() - 150) / 2,
                       400, 150, this, 2501, 0);
    list->SetOwnerDraw();
    ControlColor colors = list->GetControlColors();
    colors.unknown[2] = 0;
    colors.unknown[1] = 0;
    colors.unknown[0] = 0;
    list->SetControlColors(colors);
    list->Show();
}
