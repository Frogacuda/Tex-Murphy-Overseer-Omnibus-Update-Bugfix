// Radio and checkbox input handlers. The class views only name the fields
// these bodies use.
#include "window-layout.h"

struct WindowLinkView {
    unsigned char unknown00[0x2C];
    unsigned long style;
    Window* parent;
    Window* firstChild;
    Window* lastChild;
    Window* nextSibling;
    Window* prevSibling;

    int GroupStart() { return style & 0x20; }
    int TabStop() { return style & 0x40; }
    int Hidden() { return (style & 2) ? 1 : 0; }
};

#pragma pack(push, 1)
class Radio : public Window {
    int checked;
    int tracking;
    int pressed;
    void Draw();
    virtual void OnMouseMove(int x, int y);
    virtual void OnLBUp(int x, int y);
    virtual void OnLBDown(int x, int y);
public:
    virtual void OnKeyDown(int key);
    void SetState(int state);
    int GetState();
    virtual void OnHotKey();
};

class Checkbox : public Window {
    int checked;
    int pressed;
    int tracking;
    void Draw();
    virtual void OnLBDown(int x, int y);
    virtual void OnMouseMove(int x, int y);
    virtual void OnLBUp(int x, int y);
public:
    void SetCheck(int check);
    virtual void OnChar(int key);
    virtual void OnHotKey();
};
#pragma pack(pop)

void Radio::OnMouseMove(int x, int y)
{
    if (tracking) {
        int previous = pressed;
        Rect area = WindowRect();

        if (area.Contains(x, y))
            pressed = 1;
        else
            pressed = 0;
        if (pressed != previous)
            Draw();
    }
}

void Radio::OnLBUp(int x, int y)
{
    Window* window;
    Window* head;
    Window* previous;
    Radio* btn;

    if (!tracking)
        return;
    if (!IsVisible() || !IsEnabled())
        return;
    OnMouseMove(x, y);
    tracking = 0;
    ReleaseFocus();
    if (!pressed) {
        Draw();
        return;
    }
    head = this;
    // The no-op third clause gives the retail jump into the condition.
    for (previous = head->PrevSibling();
         !(((WindowLinkView*)head)->style & 0x20) && previous && previous->Type() == 0x10;
         head) {
        head = previous;
        previous = head->PrevSibling();
    }
    window = head;
    do {
        btn = (Radio*)window;
        if (btn != this && btn->GetState()) {
            btn->SetState(0);
            Parent()->OnCommand(btn, 0x12D);
        }
        continue;   // retail has the jump this emits
    } while ((window = ((WindowLinkView*)window)->nextSibling) != 0 && window->Type() == 0x10 && !((WindowLinkView*)window)->GroupStart());
    checked = 1;
    Draw();
    Parent()->OnCommand(this, 0x12C);
}

void Radio::OnLBDown(int x, int y)
{
    if (checked || !IsEnabled() || !IsVisible())
        return;
    pressed = 1;
    tracking = 1;
    CaptureFocus(0);
    Draw();
}

// Space toggles the button; the arrow keys move the focus within the
// group, which starts at the button whose style has 0x20 set.
void Radio::OnKeyDown(int key)
{
    Window* win;
    int original = key;
    Window* below;

    key &= 0xFF;
    if (key == 0x20) {
        OnLBDown(ListLeft(), ListTop());
        OnLBUp(ListLeft(), ListTop());
    } else if (key == 0x25 || key == 0x26) {
        if (!((WindowLinkView*)this)->GroupStart()) {
            win = PrevSibling();
            if (win->Type() == 0x10 && win->IsEnabled())
                win->SetFocus();
        }
    } else if (key == 0x27 || key == 0x28) {
        below = NextSibling();
        if (below && below->Type() == 0x10 && !((WindowLinkView*)below)->GroupStart() && below->IsEnabled())
            below->SetFocus();
    } else {
        Parent()->OnKeyDown(original);
    }
}

void Radio::OnHotKey()
{
    OnLBDown(ListLeft(), ListTop());
    OnLBUp(ListLeft(), ListTop());
}

void Checkbox::SetCheck(int check)
{
    if (checked == check)
        return;
    if (check)
        checked = 1;
    else
        checked = 0;
    Draw();
}

void Checkbox::OnLBDown(int x, int y)
{
    if (!IsVisible())
        return;
    if (style & 8) {
        Parent()->OnCommand(this, 0xCA);
        return;
    }
    CaptureFocus(0);
    pressed = 1;
    tracking = 1;
    Draw();
}

void Checkbox::OnMouseMove(int x, int y)
{
    if (tracking) {
        int previous = pressed;
        Rect area = WindowRect();

        if (area.Contains(x, y))
            pressed = 1;
        else
            pressed = 0;
        if (pressed != previous)
            Draw();
    }
}

void Checkbox::OnLBUp(int x, int y)
{
    if (!tracking)
        return;
    if (!IsVisible() || !IsEnabled())
        return;
    OnMouseMove(x, y);
    tracking = 0;
    ReleaseFocus();
    if (pressed) {
        if (!checked)
            checked = 1;
        else
            checked = 0;
    }
    Draw();
    Parent()->OnCommand(this, checked ? 0xC8 : 0xC9);
}

void Checkbox::OnChar(int key)
{
    Window* win;
    int original = key;
    Window* below;

    if (((WindowLinkView*)this)->Hidden() || !IsEnabled())
        return;
    if (!tracking) {
        if (key == 0x20) {
            if (!checked)
                checked = 1;
            else
                checked = 0;
            Draw();
            Parent()->OnCommand(this, checked ? 0xC8 : 0xC9);
        } else if (key == 0x25 || key == 0x26) {
            if (!((WindowLinkView*)this)->GroupStart()) {
                win = PrevSibling();
                if (win && ((WindowLinkView*)win)->TabStop())
                    win->SetFocus();
            }
        } else if (key == 0x27 || key == 0x28) {
            below = NextSibling();
            if (below && ((WindowLinkView*)below)->TabStop() && !((WindowLinkView*)below)->GroupStart())
                below->SetFocus();
        } else {
            Parent()->OnChar(original);
        }
    } else {
        Parent()->OnChar(original);
    }
}

void Checkbox::OnHotKey()
{
    if (tracking)
        return;
    if ((style & 2) || (style & 8))
        return;
    if (!checked)
        checked = 1;
    else
        checked = 0;
    Draw();
    Parent()->OnCommand(this, checked ? 0xC8 : 0xC9);
}
