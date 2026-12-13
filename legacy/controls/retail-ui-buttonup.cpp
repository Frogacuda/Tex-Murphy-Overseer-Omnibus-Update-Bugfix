// Button::OnLBUp. It has its own unit because next to the other Button
// methods it flips a byte comparison in Button::ChangeColor.
#include "window-layout.h"

extern "C" {
    char* __cdecl strcpy(char*, const char*);
    unsigned int __cdecl strlen(const char*);
}
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
extern "C" void* __cdecl memmove(void*, const void*, unsigned int);
#pragma intrinsic(strlen, strcpy, memcpy)

extern "C" void* __cdecl _memccpy(void* destination, const void* source, int terminator, unsigned int count);

#pragma pack(push, 1)
class StaticText : public Window {
    int parseAmpersand;
    int noRestore;
public:
    __declspec(dllexport) void NoRestore() { noRestore = 1; }
};

struct Color24 { unsigned char blue, green, red; };
struct ButtonPixel { unsigned char blue, green, red, unused; };
struct ButtonKey { unsigned long value; };
struct ButtonPlot { unsigned char* address; };

class ButtonSurface {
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
public:
    virtual ButtonKey MakeKey(int red, int green, int blue);
    int unknown04;
    int width;
    int height;

    int Width() { return width; }
    int Height() { return height; }
    ButtonPixel Pixel(int x, int y);
    ButtonPlot Plot(int x, int y);
};

class Button : public Window {
    ButtonSurface* face;
    Canvas* graphic;
    unsigned char unknown8C[4];
    char helpShown;
    unsigned char unknown91;
    unsigned char state;
    char selfSave;
    char hasCaption;
    char repeating;
    char timerSet;
    unsigned char unknown97[4];
    Canvas* helpSave;
    char readOnly;
    char noFocusDraw;
    char clickPending;
    char clicked;
    char* helpText;
    char clickKind;
    int helpX;
    int helpY;
    Rect helpArea;
    int isDefault;
    char selected;
    char animated;
    unsigned char unknownC6;
    int graphicId;
    int graphicFrame;
    int graphicMode;
    int upFrame;
    int downFrame;
    signed char animation[0x14];
    unsigned char unknownEF[0x10];
    int repeatStart;
    int repeatDelay;
public:
    __declspec(dllexport) void SetSelfSave() { selfSave = 1; }
    __declspec(dllexport) void SetAnim(signed char* name)
    {
        if (name) {
            _memccpy(animation, name, -1, 0x14);
            animation[0x13] = -1;
        } else {
            animation[0] = -1;
        }
    }
    void Draw(char state);
    void ChangeColor(Color24* color);
    void SetupGraphic(int id, signed char* anim, int frame, int mode, int up, int down);
    void SetReadOnly();
    void SetTGAUp(char* name, int frame);
    void SetTGAUp(int id, int frame);
    void SetDepressNotify(int value);
    void SetMouse();
    void AutoChoose();
    virtual void SetDefault(int value);
    void HideHelpText();
    void SetHelpText(char* text);
private:
    virtual void OnKeyDown(int key);
    __declspec(dllexport) virtual void Paint() { Draw(1); }
    virtual void OnSetFocus();
    virtual void OnLooseFocus(int value);
    virtual void OnTimer(int id);
    virtual void OnLBUp(int x, int y);
    virtual void OnLBDown(int x, int y);
    virtual void OnLBDblClick(int x, int y);
    virtual void OnMouseMove(int x, int y);
    void ShowHelpText();
};
#pragma pack(pop)

extern int captionTitleHeight;
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);
extern "C" __declspec(dllimport) int __stdcall IsBadWritePtr(void* address, unsigned int size);

// Releasing the mouse over a pressed button redraws it raised and sends
// command 100 to the parent. The parent may destroy the button while it
// handles the command, so the pending-click flag is only cleared if the
// object is still writable and nobody changed it meanwhile.
void Button::OnLBUp(int x, int y)
{
    char before = clickPending;
    char pressed;

    if (state & 0x10)
        return;
    if (timerSet) {
        windowManager->KillTimer(0, this);
        timerSet = 0;
        repeating = 0;
    }
    x = y;
    y = x;
    if (helpText && unknown91) {
        HideHelpText();
        unknown91 = 0;
    }
    if ((style & 2) || (style & 8) || readOnly)
        return;
    pressed = noFocusDraw;
    if (noFocusDraw) {
        Draw(2);
        if (style & 0x1000)
            Parent()->OnCommand(this, 0x66);
    }
    if (helpShown) {
        ReleaseFocus();
        helpShown = 0;
    }
    if (pressed) {
        clicked = 1;
        Parent()->OnCommand(this, 100);
    }
    if (IsBadWritePtr(&clickPending, 1))
        return;
    if (clickPending != before)
        return;
    clickPending = 0;
}

// Pressing a button captures the mouse and draws it sunk. A button with
// click kind 1 auto-repeats: after the press it starts a 250 ms timer and
// OnTimer counts down repeatStart ticks before repeating.
void Button::OnLBDown(int x, int y)
{
    char buttonKind;
    char entryClick;

    if (!IsVisible() || (state & 0x10))
        return;
    if ((style & 8) || (style & 2) || readOnly)
        return;
    Rect area = WindowRect();
    if (face && hasCaption) {
        area.Right(area.Right() - captionTitleHeight);
        area.Bottom(area.Bottom() - captionTitleHeight);
    }
    if (x > area.Right() || y > area.Bottom())
        return;
    helpShown = 1;
    CaptureFocus(0);
    buttonKind = clickKind;
    entryClick = clickPending;
    if (!(style & 8) && !(state & 0x10)) {
        Draw(4);
        if (style & 0x1000)
            Parent()->OnCommand(this, 0x65);
    } else
        noFocusDraw = 1;
    if (IsBadWritePtr(&clickPending, 1))
        return;
    if (clickPending != entryClick)
        return;
    clickPending = 1;
    if (buttonKind == 1 && !timerSet) {
        repeating = 1;
        timerSet = 1;
        repeatDelay = repeatStart;
        windowManager->SetTimer(250, 0, this);
    }
    return;
}

void Button::OnLBDblClick(int x, int y)
{
    char buttonKind;

    if (!IsVisible() || (state & 0x10))
        return;
    if ((style & 8) || (style & 2) || readOnly)
        return;
    Rect area = WindowRect();
    if (face && hasCaption) {
        area.Right(area.Right() - captionTitleHeight);
        area.Bottom(area.Bottom() - captionTitleHeight);
    }
    if (x > area.Right() || y > area.Bottom())
        return;
    helpShown = 1;
    CaptureFocus(0);
    buttonKind = clickKind;
    if (!(style & 8) && !(state & 0x10)) {
        if (style & 0x1000)
            Parent()->OnCommand(this, 0x67);
    } else
        noFocusDraw = 0;
    clickPending = 1;
    if (buttonKind == 1 && !timerSet) {
        repeating = 1;
        timerSet = 1;
        repeatDelay = repeatStart;
        windowManager->SetTimer(250, 0, this);
    }
    return;
}

// Mouse movement shows the help text while the pointer is over the button
// and hides it when the pointer leaves. While a mouse button is held over
// a selected button, crossing its edge raises or sinks it again.
void Button::OnMouseMove(int x, int y)
{
    if (!IsVisible() || (state & 0x10) || !IsEnabled())
        return;
    Rect area = WindowRect();
    Parent()->OnMouseMove(x, y);
    if (face && hasCaption) {
        area.Right(area.Right() - captionTitleHeight);
        area.Bottom(area.Bottom() - captionTitleHeight);
    }
    if (area.Right() < x || area.Left() > x || area.Bottom() < y || area.Top() > y) {
        if (helpText && unknown91) {
            HideHelpText();
            unknown91 = 0;
            if (helpShown) {
                ReleaseFocus();
                helpShown = 0;
            }
        }
    }
    if (area.Left() <= x && area.Right() >= x && area.Top() <= y && area.Bottom() >= y && helpText && !unknown91) {
        ShowHelpText();
        unknown91 = 1;
        if (!helpShown) {
            CaptureFocus(0);
            helpShown = 1;
        }
    }
    if (!selected)
        return;
    if (!(GetAsyncKeyState(1) & 0x8000) && !(GetAsyncKeyState(2) & 0x8000))
        return;
    if (area.Right() < x || area.Left() > x || area.Bottom() < y || area.Top() > y) {
        if (noFocusDraw) {
            Draw(2);
            if (timerSet) {
                windowManager->KillTimer(0, this);
                timerSet = 0;
            }
            if (helpShown) {
                ReleaseFocus();
                helpShown = 0;
            }
            if (style & 0x1000)
                Parent()->OnCommand(this, 0x66);
        }
    }
    if (area.Left() <= x && area.Right() >= x && area.Top() <= y && area.Bottom() >= y && !noFocusDraw) {
        Draw(4);
        if (!helpShown) {
            CaptureFocus(0);
            helpShown = 1;
        }
        if (style & 0x1000)
            Parent()->OnCommand(this, 0x65);
    }
    return;
}
