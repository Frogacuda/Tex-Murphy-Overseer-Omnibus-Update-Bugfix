#include "retail-listbox.h"

#pragma pack(push, 1)
class Button : public Window {
    unsigned char unknown84[0xC];
    char focusCaptured;
    unsigned char unknown91[0x3];
    char shadow;
    unsigned char unknown95[0xB];
    char depressed;
    unsigned char unknownA1[6];
    char repeat;
    unsigned char unknownA8[0x1C];
    unsigned char drawOnMove;
    unsigned char animateDownUp;
    char helpPosition;
    int frames;
    int delay;
    unsigned char unknownCF[0x30];
    int repeatInterval;
    virtual void OnChar(int key);
    virtual void OnHotKey();
public:
    void SetRepeat(int enabled, int interval);
    virtual int Type();
    char GetFocusCaptured();
    char GetDepressed();
    void SetShadow(char value);
    unsigned char AnimDnUp();
    void AnimDnUp(unsigned char value);
    unsigned char MouseMoveDraw();
    void MouseMoveDraw(unsigned char value);
    void SetHelpPos(char value);
    int NumFrames();
    void SetNumFrames(int value);
    int FrameDelay();
    void SetFrameDelay(int value);
};

class Checkbox : public Window {
    int checked;
    unsigned char unknown88[0x8];
    Canvas* appearance;
    void Draw();
    virtual void Paint();
public:
    virtual void OnKeyDown(int key);
    void SetCheck(int value);
    void SetValue(char value);
    virtual int Type();
    int GetCheck();
    char GetValue();
    void SetAppearance(Canvas* value);
    virtual void OnSetFocus();
    virtual void OnLooseFocus(int);
    void SetReadOnly();
};

class ComboBox : public Window {
    unsigned char unknown84[0x28];
    ListBox* list;
    void DrawSelection(Canvas* canvas);
public:
    virtual void OnKeyDown(int key);
    int SetCurSel(int index);
    void RemoveItem(int index);
    int Reset();
    virtual void OnLooseFocus(int);
    virtual void OnSetFocus();
    virtual int Type();
    ListBox* GetListBox();
    int GetCount();
    int GetCurSel();
    int FindItem(int data);
    int FindItem(char* text);
    int GetItemData(int index);
    int SetItemData(int index, int data);
    int AddItem(char* text, int data);
    int GetItem(int index, char* text);
    virtual void OnLBUp(int x, int y);
    virtual void OnMouseMove(int x, int y);
};

class Entry : public Window {
    void ApplyStyle(unsigned long value) { style = value; }
public:
    void SetReadWrite();
    void SetNumOnly();
    void SetAlphaOnly();
    void ClearReadOnly();
    void SetReadOnly();
    int WantFocus();
    virtual int Type();
};

class Frame : public Window {
public:
    virtual int Type();
};

class HScroll : public Window {
    unsigned char unknown84[0x18];
    int position;
public:
    virtual void OnSetFocus();
    virtual int Type();
    int GetPos();
};

class MsgBox : public Dialog {
    unsigned char unknown101[0x10];
    int timeout;
public:
    virtual void OnCommand(Window* control, int command);
    virtual int Type();
    void SetTimeOut(int value);
    int DoMessage();
};

class Radio : public Window {
    int state;
    void Draw();
    virtual void Paint();
public:
    virtual void OnChar(int key);
    void SetState(int value);
    void SetValue(char value);
    virtual int Type();
    int GetState();
    char GetValue();
    virtual void OnSetFocus();
    virtual void OnLooseFocus(int);
    void SetReadOnly();
};

class StaticText : public Window {
    int parseAmpersand;
public:
    virtual void OnMouseMove(int x, int y);
    virtual void OnLBUp(int x, int y);
    virtual void OnLBDown(int x, int y);
    virtual void OnKeyDown(int key);
    virtual void OnChar(int key);
    virtual int Type();
    void ParseAmpersand(int value);
};

#pragma pack(pop)

int Button::Type()
{
    return 0x4;
}

char Button::GetFocusCaptured()
{
    return focusCaptured;
}

char Button::GetDepressed()
{
    return depressed;
}

void Button::SetShadow(char value)
{
    shadow = value;
}

unsigned char Button::AnimDnUp()
{
    return animateDownUp;
}

void Button::AnimDnUp(unsigned char value)
{
    animateDownUp = value;
}

unsigned char Button::MouseMoveDraw()
{
    return drawOnMove;
}

void Button::MouseMoveDraw(unsigned char value)
{
    drawOnMove = value;
}

void Button::SetHelpPos(char value)
{
    helpPosition = value;
}

int Button::NumFrames()
{
    return frames;
}

void Button::SetNumFrames(int value)
{
    frames = value;
}

int Button::FrameDelay()
{
    return delay;
}

void Button::SetFrameDelay(int value)
{
    delay = value;
}

int Checkbox::Type()
{
    return 0x20;
}

int Checkbox::GetCheck()
{
    return checked;
}

char Checkbox::GetValue()
{
    return (char)checked;
}

void Checkbox::SetAppearance(Canvas* value)
{
    appearance = value;
}

void Checkbox::OnSetFocus()
{
    Paint();
}

void Checkbox::OnLooseFocus(int)
{
    Paint();
}

void Checkbox::SetReadOnly()
{
    Disable();
}

int ComboBox::Type()
{
    return 0x200;
}

ListBox* ComboBox::GetListBox()
{
    return list;
}

int ComboBox::GetCount()
{
    return list->GetCount();
}

int ComboBox::GetCurSel()
{
    return list->GetCurSel();
}

int ComboBox::FindItem(int data)
{
    return list->FindItem(data);
}

int ComboBox::FindItem(char* text)
{
    return list->FindItem(text);
}

int ComboBox::GetItemData(int index)
{
    return list->GetItemData(index);
}

int ComboBox::SetItemData(int index, int data)
{
    return list->SetItemData(index, data);
}

int ComboBox::AddItem(char* text, int data)
{
    return list->AddItem(text, data);
}

int ComboBox::GetItem(int index, char* text)
{
    return list->GetItem(index, text);
}

void ComboBox::OnLBUp(int x, int y)
{
    x = y;
    y = x;
}

void ComboBox::OnMouseMove(int x, int y)
{
    x = y;
    y = x;
}

int Entry::Type()
{
    return 0x8;
}

int Frame::Type()
{
    return 0x400;
}

int HScroll::Type()
{
    return 0x80;
}

int HScroll::GetPos()
{
    return position;
}

int MsgBox::Type()
{
    return 0x1000;
}

void MsgBox::SetTimeOut(int value)
{
    timeout = value;
}

int MsgBox::DoMessage()
{
    return DoModal();
}

int Radio::Type()
{
    return 0x10;
}

int Radio::GetState()
{
    return state;
}

char Radio::GetValue()
{
    return (char)GetState();
}

void Radio::OnSetFocus()
{
    Paint();
}

void Radio::OnLooseFocus(int)
{
    Paint();
}

void Radio::SetReadOnly()
{
    Disable();
}

int StaticText::Type()
{
    return 0x800;
}

void StaticText::ParseAmpersand(int value)
{
    parseAmpersand = value;
}

int Dialog::Type()
{
    return 2;
}

void Checkbox::Paint()
{
    Draw();
}

void Checkbox::SetValue(char value)
{
    SetCheck(value);
}

void Radio::Paint()
{
    Draw();
}

void Radio::SetValue(char value)
{
    SetState(value);
}

void Radio::SetState(int value)
{
    if (state == value)
        return;
    state = value;
    Draw();
}

void ComboBox::OnSetFocus()
{
    if (IsVisible())
        DrawSelection(0);
}

void ComboBox::OnLooseFocus(int)
{
    if (IsVisible())
        DrawSelection(0);
}

int ComboBox::Reset()
{
    list->Reset(1);
    Paint();
    return 0;
}

void ComboBox::RemoveItem(int index)
{
    list->RemoveItem(index);
    Paint();
}

int ComboBox::SetCurSel(int index)
{
    int previous = list->SetCurSel(index);
    Paint();
    return previous;
}

void Radio::OnChar(int key)
{
    Parent()->OnChar(key);
}

void Button::OnChar(int key)
{
    Parent()->OnChar(key);
}

void StaticText::OnChar(int key)
{
    Parent()->OnChar(key);
}

void StaticText::OnKeyDown(int key)
{
    Parent()->OnKeyDown(key);
}

void Checkbox::OnKeyDown(int key)
{
    Parent()->OnKeyDown(key);
}

void ComboBox::OnKeyDown(int key)
{
    Parent()->OnKeyDown(key);
}

void StaticText::OnLBDown(int x, int y)
{
    Parent()->OnLBDown(x, y);
}

void StaticText::OnLBUp(int x, int y)
{
    Parent()->OnLBUp(x, y);
}

void StaticText::OnMouseMove(int x, int y)
{
    Parent()->OnMouseMove(x, y);
}

void Button::OnHotKey()
{
    Parent()->OnCommand(this, 100);
}

void HScroll::OnSetFocus()
{
    if (IsEnabled())
        Paint();
}

void MsgBox::OnCommand(Window* control, int command)
{
    if (command == 100 && windowManager->InFocus() == control)
        EndDialog(control->GetID());
}

int Entry::WantFocus()
{
    if ((style & 0x200000) || (style & 8))
        return 0;
    return 1;
}

void Entry::SetReadOnly()
{
    ApplyStyle(style | 0x200000);
}

void Entry::ClearReadOnly()
{
    ApplyStyle(style & ~0x200000UL);
}

void Entry::SetAlphaOnly()
{
    ApplyStyle(style | 0x20000);
}

void Entry::SetNumOnly()
{
    ApplyStyle(style | 0x40000);
}

void Entry::SetReadWrite()
{
    ClearReadOnly();
}

void Button::SetRepeat(int enabled, int interval)
{
    repeat = (char)enabled;
    repeatInterval = interval;
}
