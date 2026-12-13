// Partial Window and WinMan declarations recovered from the retail DVD.
// The Window vtable order is known. Class layouts and implementations are partial.
// Compile with Visual C++ 4.2 using /Od /Ob1 /Gy /G5.
#include "window-layout.h"

int Window::Right()
{
    return bounds.Right();
}

int Window::Left()
{
    return bounds.Left();
}

int Window::Top()
{
    return bounds.Top();
}

int Window::Bottom()
{
    return bounds.Bottom();
}

int Window::Height()
{
    return bounds.Height();
}

int Window::Width()
{
    return bounds.Width();
}

// Both dimension methods call this routine in the retail executable.
// Keep its original x86 arithmetic and register preservation for byte matching.
extern "C" int __cdecl abs(int value)
{
    __asm {
        push eax
        push edx
        mov eax, value
        cdq
        xor eax, edx
        sub eax, edx
        mov value, eax
        pop edx
        pop eax
    }
    return value;
}


void Window::SetID(int value)
{
    id = value;
}

unsigned long Window::GetStyle()
{
    return style;
}

void Window::SetStyle(unsigned long value)
{
    style = value;
}

const char* Window::GetText()
{
    return text;
}

int Window::WantFocus()
{
    return 1;
}

void Window::OnSysKeyUp(int)
{
}

void Window::OnKeyUp(int)
{
}


void Window::WindowRect(Rect value)
{
    bounds = value;
}

void Window::ParentSized(int, int)
{
}

int Window::IsHidden()
{
    return (style & 0x2) ? 1 : 0;
}

int Window::IsOwnerDraw()
{
    return (style & 0x200) ? 1 : 0;
}

int Window::WantDblClick()
{
    return (style & 0x800) ? 1 : 0;
}

int Window::WantEnterKey()
{
    return (style & 0x2000) ? 1 : 0;
}


int WinMan::UserExitKey() { return userExitKey; }
void WinMan::SetCaptionFont(AAFont* value) { captionFont = value; }
AAFont* WinMan::GetCaptionFont() { return captionFont; }
void WinMan::DontQuit() { quit = 0; }
void WinMan::SetCaptureChildExclude(int value) { captureChildExclude = value; }

void WinMan::UserExit()
{
    userExitKey = 1;
    quit = 1;
}

void WinMan::CancelUserExit()
{
    userExitKey = 0;
    quit = 0;
}

Window* WinMan::KeyboardFocus()
{
    if (keyboardFocus) {
        return keyboardFocus;
    }
    return InFocus();
}

void WinMan::ClearKeyboardFocus()
{
    SetKeyboardFocus(0);
}

void WinMan::Monkey(int value) { monkey = value; }
int WinMan::Monkey() { return monkey; }
void WinMan::RegisterTaskSwitchFunc(int (__cdecl *value)()) { taskSwitchFunc = value; }





void Window::OnHotKey() {}
void Window::OnLBDown(int, int) {}
void Window::OnLBUp(int, int) {}
void Window::OnLBDblClick(int, int) {}
void Window::OnRBDown(int, int) {}
void Window::OnRBUp(int, int) {}
void Window::OnRBDblClick(int, int) {}
void Window::OnMBDown(int, int) {}
void Window::OnMBUp(int, int) {}
void Window::OnMBDblClick(int, int) {}
void Window::OnMouseMove(int, int) {}
void Window::OnSetFocus() {}
void Window::OnLooseFocus(int) {}
void Window::OnOwnerDraw(odstruct*) {}
void Window::OnTimer(int) {}
void Window::SetEnterKeyToDefault() {}
void Window::ClearEnterKeyDefault() {}
void Window::SetDefault(int) {}
int Window::Type() { return 1; }
int Window::GetRestore() { return restore; }
ControlColor Window::GetControlColors() { return controlColors; }


void Window::Refresh()
{
    Paint();
}

#ifdef OVERSEER_COMPARE_CONSTRUCTORS
// Definitions for remaining dependencies are still being recovered.
extern ControlColor defaultControlColors;

Window::Window(char* label, int x, int y, int width, int height, Window* owner, int windowId, unsigned long flags)
{
    restore = 0;
    OpenWindow(label, x, y, width, height, owner, windowId, flags);
}

Window::Window(char* label, int width, int height, Window* owner, int windowId, unsigned long flags)
{
    restore = 0;
    OpenWindow(label, -1, -1, width, height, owner, windowId, flags);
}

Window::Window(int x, int y, int width, int height, Window* owner, int windowId, unsigned long flags)
{
    restore = 0;
    OpenWindow(x, y, width, height, owner, windowId, flags);
}

Window::Window(int width, int height, Window* owner, int windowId, unsigned long flags)
{
    restore = 0;
    OpenWindow(-1, -1, width, height, owner, windowId, flags);
}

Window::Window(char* label, Window* owner, int windowId, unsigned long flags)
{
    restore = 0;
    OpenWindow(label, 0, 0, -1, -1, owner, windowId, flags);
}

Window::Window(Window* owner, int windowId, unsigned long flags)
{
    rootWindow = 0;
    unknown08 = 0;
    restore = 0;
    unknown10 = 0;
    text = 0;
    parent = 0;
    firstChild = 0;
    lastChild = 0;
    nextSibling = 0;
    prevSibling = 0;
    previousFocusCapture = 0;
    unknown48 = 0;
    previousNetFocus = 0;
    id = windowId;
    style = flags;
    controlColors = defaultControlColors;
    SetParent(owner);
    altDown = 0;
}

Window::~Window()
{
    Window::CloseWindow();
    if (text) {
        delete text;
    }
    text = 0;
}
void Window::OpenWindow(char* label, int x, int y, int width, int height, Window* owner, int windowId, unsigned long flags)
{
    OpenWindow(x, y, width, height, owner, windowId, flags);
    SetText(label, 0);
}
void Window::OpenWindow(int x, int y, int width, int height, Window* owner, int windowId, unsigned long flags)
{
    Canvas* canvas = windowManager->Screen();
    unknown10 = 0;
    text = 0;
    parent = 0;
    firstChild = 0;
    lastChild = 0;
    nextSibling = 0;
    prevSibling = 0;
    id = windowId;
    style = flags;
    controlColors = defaultControlColors;

    if (height == -1) {
        height = canvas->Height();
    }
    if (width == -1) {
        width = canvas->Width();
    }
    if (x == -1) {
        x = (canvas->Width() - width) / 2;
    }
    if (y == -1) {
        y = (canvas->Height() - height) / 2;
    }

    bounds.Left(x);
    bounds.Top(y);
    bounds.Right(width + x - 1);
    // The all-bits mask keeps VC++ 4.2's retail operand order.
    bounds.Bottom((height & -1) + y - 1);

    rootWindow = 0;
    previousFocusCapture = 0;
    unknown48 = 0;
    previousNetFocus = 0;
    altDown = 0;
    if (owner == 0) {
        owner = windowManager->Root();
    }
    SetParent(owner);
    AppendChild(this);
}

void Window::SetParent(Window* value)
{
    if (value) {
        parent = value;
    } else {
        parent = windowManager->Root();
    }
}

void Window::AppendChild(Window* child)
{
    nextSibling = 0;
    prevSibling = 0;
    if (windowManager->Root() == 0) {
        parent = 0;
        rootWindow = 1;
        return;
    }
    if (parent->firstChild == 0) {
        parent->firstChild = child;
        parent->lastChild = child;
    } else {
        prevSibling = parent->lastChild;
        parent->lastChild = child;
        prevSibling->nextSibling = child;
    }
}
void Window::RemoveChild(Window* child)
{
    if (parent) {
        if (prevSibling) {
            prevSibling->nextSibling = nextSibling;
        }
        if (nextSibling) {
            nextSibling->prevSibling = prevSibling;
        }
        if (parent->firstChild == child) {
            parent->firstChild = nextSibling;
        }
        if (parent->lastChild == child) {
            parent->lastChild = prevSibling;
        }
    }
    nextSibling = 0;
    prevSibling = 0;
}

void Window::CloseWindow()
{
    Hide(1);
    Window* child = FirstChild();
    while (child) {
        Window* next = child->NextSibling();
        delete child;
        child = next;
    }

    if (windowManager->FocusCapture() == this) {
        ReleaseFocus();
    }

    if (windowManager->InFocus() == this) {
        if (Parent() == 0) {
            windowManager->SetFocus(0);
        } else {
            NextFocus();
            if (windowManager->InFocus() == this) {
                if (!Parent()->SetFocus()) {
                    windowManager->SetFocus(0);
                }
            }
        }
    }

    RemoveChild(this);
    windowManager->ClearMessages(this);
}
int Window::IsDescendedFrom(Window* ancestor)
{
    Window* current = this;
    while (current) {
        // Preserve the order of the operands in the retail x86 comparison.
        if ((unsigned long)current == ((unsigned long)ancestor & ~0UL)) {
            return 1;
        }
        current = current->Parent();
    }
    return 0;
}

int Window::AltIsDown()
{
    return altDown;
}

void Window::OnSysKeyDown(int key)
{
    altDown = 1;
    OnKeyDown(key);
    altDown = 0;
}

void Window::OnKeyDown(int)
{
}

void Window::OnCommand(Window* control, int)
{
    switch (control->GetID()) {
    case 1:
        OnOK();
        break;
    case 2:
        OnCancel();
        break;
    case 9:
        OnHelp();
        break;
    }
}

void Window::OnHelp()
{
    if (Parent()) {
        Parent()->OnHelp();
    }
}

void Window::OnCancel()
{
}

void Window::OnOK()
{
}

void Window::OnShiftChanged(int shift)
{
    if (Parent()) {
        Parent()->OnShiftChanged(shift);
    }
}

void Window::Paint()
{
}

void Window::SetControlColors(ControlColor value)
{
    controlColors = value;
}

int Window::OnHitTest(int x, int y)
{
    if (style & 0x80 || style & 0x2) {
        return 0;
    }
    Rect area = WindowRect();
    return area.Contains(x, y);
}

void Window::SetRestore()
{
    if (!IsVisible()) {
        restore = 1;
    }
}

int Window::IsVisible()
{
    return rootWindow;
}

void Window::OnEnable()
{
    if (IsVisible()) {
        Paint();
    }
}

void Window::OnDisable()
{
    if (IsVisible()) {
        Paint();
    }
}

void Window::SetOwnerDraw()
{
    style |= 0x200;
}

void Window::SetDblClick()
{
    style |= 0x800;
}

void Window::OnNetworkReceive(void*, unsigned long)
{
}
void Window::CaptureFocus(int excludeChildren)
{
    if (windowManager->FocusCapture() != this) {
        previousFocusCapture = windowManager->FocusCapture();
        windowManager->SetFocusCapture(this, excludeChildren);
        if (windowManager->InFocus() != this) {
            SetFocus();
        }
    }
}

void Window::ReleaseFocus()
{
    if (windowManager->FocusCapture() == this) {
        windowManager->SetFocusCapture(previousFocusCapture, 0);
        previousFocusCapture = 0;
        unknown48 = 0;
    }
}

void Window::CaptureNet()
{
    if (windowManager->NetFocus() != this) {
        previousNetFocus = windowManager->NetFocus();
        windowManager->SetNetFocus(this);
    }
}

void Window::ReleaseNet()
{
    if (windowManager->NetFocus() == this) {
        windowManager->SetNetFocus(previousNetFocus);
        previousFocusCapture = 0;
    }
}

void Window::ShowHidden()
{
    if (!(style & 0x2)) {
        return;
    }
    style &= ~0x2UL;
    Show();
    Window* child = FirstChild();
    while (child) {
        child->style &= ~0x2UL;
        child->Show();
        child = child->NextSibling();
    }
}

void Window::MakeHidden()
{
    if (IsVisible()) {
        Hide(1);
    }
    style |= 0x2UL;
    Window* child = FirstChild();
    while (child) {
        child->style |= 0x2UL;
        child = child->NextSibling();
    }
}

void Window::MakeUnhidden()
{
    if (!(style & 0x2UL)) {
        return;
    }
    style &= ~0x2UL;
    Window* child = FirstChild();
    while (child) {
        child->style &= ~0x2UL;
        child = child->NextSibling();
    }
}

void Window::Enable()
{
    if (!IsEnabled()) {
        Window* child = FirstChild();
        while (child) {
            child->Enable();
            child = child->NextSibling();
        }
        style &= ~0x8UL;
        OnEnable();
    }
}

void Window::Disable()
{
    if (IsEnabled()) {
        Window* child = FirstChild();
        while (child) {
            child->Disable();
            child = child->NextSibling();
        }
        style |= 0x8UL;
        OnDisable();
    }
}

void Window::OnSetText()
{
    if (IsVisible()) {
        Paint();
    }
}
Window* WinMan::SetFocusCapture(Window* value, int excludeChildren)
{
    Window* previous = focusCapture;
    focusCapture = value;
    captureChildExclude = excludeChildren;
    return previous;
}

void WinMan::ReleaseFocusCapture(Window* value)
{
    focusCapture = value;
    captureChildExclude = 0;
}

Window* WinMan::SetNetFocus(Window* value)
{
    Window* previous = netFocus;
    netFocus = value;
    return previous;
}

void WinMan::ReleaseNetFocus(Window* expected, Window* value)
{
    if (netFocus == expected) {
        netFocus = value;
    }
}

int Window::SetFocus()
{
    if (windowManager->FocusCapture()) {
        if (!IsDescendedFrom(windowManager->FocusCapture())) {
            return 0;
        }
    }
    if (windowManager->InFocus() != this) {
        Window* previous = windowManager->InFocus();
        windowManager->SetFocus(this);
        if (previous) {
            previous->OnLooseFocus(Type() != 4);
        }
        OnSetFocus();
    }
    return 1;
}

void Window::ResetFocus()
{
    windowManager->SetFocus(0);
    if (Parent()) {
        Parent()->OnLooseFocus(1);
    }
}

void Window::NextFocus()
{
    Window* current = windowManager->InFocus();
    Window* restart = 0;
    // Keep the retail comparison's memory operand on restart.
    while (current && (unsigned long)current != ((unsigned long)restart & ~0UL)) {
        if (!restart && windowManager->InFocus() != current) {
            restart = current;
        }
        if (!current->NextSibling()) {
            if (current->Parent() && current->Parent()->FirstChild() != current) {
                current = current->Parent()->FirstChild();
            } else {
                current = windowManager->Root();
                current->SetFocus();
                return;
            }
        } else {
            current = current->NextSibling();
        }
        if (windowManager->InFocus() == current) {
            break;
        }
        if (current && (current->style & 0x400) && current->IsVisible() &&
            current->IsEnabled() && !(current->style & 0x2) &&
            current->WantFocus() && current->SetFocus()) {
            return;
        }
    }
    if (restart) {
        restart->SetFocus();
    }
}

void Window::PrevFocus()
{
    Window* current = windowManager->InFocus();
    while (current) {
        if (!current->PrevSibling()) {
            if (current->Parent() && current->Parent()->LastChild() != current) {
                current = current->Parent()->LastChild();
            } else {
                windowManager->Root()->SetFocus();
                return;
            }
        } else {
            current = current->PrevSibling();
        }
        if (windowManager->InFocus() == current) {
            break;
        }
        if (current && (current->style & 0x400) && current->IsVisible() &&
            current->IsEnabled() && !(current->style & 0x2) &&
            current->WantFocus() && current->SetFocus()) {
            break;
        }
    }
}
#endif
