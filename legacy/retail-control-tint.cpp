#include "window-layout.h"

inline ControlColor Window::GetControlColors()
{
    return controlColors;
}

extern "C" void setControlTint(Window* control, int red, int green, int blue)
{
    ControlColor colors = control->GetControlColors();
    colors.unknown[11] = (unsigned char)red;
    colors.unknown[10] = (unsigned char)green;
    colors.unknown[9] = (unsigned char)blue;
    control->SetControlColors(colors);
}

struct ControlTint { int id, red, green, blue; };
class ControlTintDialog : public Dialog {
public:
    Window* GetDlgItem(int id);
};
extern "C" void applyControlTints(ControlTintDialog* dialog, ControlTint* entries)
{
    for (; entries->id != -1; ++entries) {
        Window* control = dialog->GetDlgItem(entries->id);
        setControlTint(control, entries->red, entries->green, entries->blue);
    }
}

static inline void applyParentPalette(Window* control, const ControlColor& colors)
{
    control->SetControlColors(colors);
}
struct TintChild { char prefix[0xac]; Window* child; };
class ControlPalette41612a: public ControlTintDialog {
public:
    void style();
};
void ControlPalette41612a::style()
{
    Window* listControl = GetDlgItem(0x83a);
    Window* selectedControl;
    ControlColor colors = listControl->GetControlColors();
    colors.unknown[23] = 0xff;
    colors.unknown[22] = 0xff;
    colors.unknown[21] = 0x0;
    colors.unknown[35] = 0x75;
    colors.unknown[34] = 0x6b;
    colors.unknown[33] = 0x55;
    colors.unknown[14] = 0x0;
    colors.unknown[13] = 0x0;
    colors.unknown[12] = 0x0;
    colors.unknown[2] = 0x75;
    colors.unknown[1] = 0x6b;
    colors.unknown[0] = 0x55;
    applyParentPalette(listControl, colors);
    selectedControl = ((TintChild*)listControl)->child;
    colors = selectedControl->GetControlColors();
    colors.unknown[23] = 0xff;
    colors.unknown[22] = 0xff;
    colors.unknown[21] = 0xff;
    colors.unknown[35] = 0xc0;
    colors.unknown[34] = 0x0;
    colors.unknown[33] = 0x0;
    colors.unknown[38] = 0xff;
    colors.unknown[37] = 0xff;
    colors.unknown[36] = 0xff;
    colors.unknown[14] = 0x0;
    colors.unknown[13] = 0x94;
    colors.unknown[12] = 0xfc;
    colors.unknown[2] = 0x0;
    colors.unknown[1] = 0x0;
    colors.unknown[0] = 0x0;
    selectedControl->SetControlColors(colors);
}
class ControlPalette468578: public ControlTintDialog {
public:
    void style();
};
void ControlPalette468578::style()
{
    Window* listControl = GetDlgItem(0x7d1);
    Window* selectedControl;
    ControlColor colors = listControl->GetControlColors();
    colors.unknown[23] = 0xff;
    colors.unknown[22] = 0xff;
    colors.unknown[21] = 0x0;
    colors.unknown[35] = 0x75;
    colors.unknown[34] = 0x6b;
    colors.unknown[33] = 0x55;
    colors.unknown[14] = 0x0;
    colors.unknown[13] = 0x0;
    colors.unknown[12] = 0x0;
    colors.unknown[2] = 0x75;
    colors.unknown[1] = 0x6b;
    colors.unknown[0] = 0x55;
    applyParentPalette(listControl, colors);
    selectedControl = ((TintChild*)listControl)->child;
    colors = selectedControl->GetControlColors();
    colors.unknown[23] = 0xff;
    colors.unknown[22] = 0xff;
    colors.unknown[21] = 0xff;
    colors.unknown[35] = 0xc0;
    colors.unknown[34] = 0x0;
    colors.unknown[33] = 0x0;
    colors.unknown[38] = 0xff;
    colors.unknown[37] = 0xff;
    colors.unknown[36] = 0xff;
    colors.unknown[14] = 0x0;
    colors.unknown[13] = 0x94;
    colors.unknown[12] = 0xfc;
    colors.unknown[2] = 0x0;
    colors.unknown[1] = 0x0;
    colors.unknown[0] = 0x0;
    selectedControl->SetControlColors(colors);
}
class ControlPalette467580 { ControlTintDialog* dialog;
public:
    void style();
};
void ControlPalette467580::style()
{
    Window* control = dialog->GetDlgItem(0x7d2);
    ControlColor colors = control->GetControlColors();
    colors.unknown[14] = 0x0;
    colors.unknown[13] = 0x94;
    colors.unknown[12] = 0xfc;
    colors.unknown[2] = 0x0;
    colors.unknown[1] = 0x0;
    colors.unknown[0] = 0x0;
    colors.unknown[23] = 0xff;
    colors.unknown[22] = 0xff;
    colors.unknown[21] = 0xff;
    colors.unknown[35] = 0xc0;
    colors.unknown[34] = 0x0;
    colors.unknown[33] = 0x0;
    colors.unknown[38] = 0xff;
    colors.unknown[37] = 0xff;
    colors.unknown[36] = 0xff;
    control->SetControlColors(colors);
}
class ControlPalette47654c: public ControlTintDialog {
public:
    void style();
};
void ControlPalette47654c::style()
{
    Window* control = GetDlgItem(0x7d1);
    ControlColor colors = control->GetControlColors();
    colors.unknown[14] = 0x0;
    colors.unknown[13] = 0x94;
    colors.unknown[12] = 0xfc;
    colors.unknown[2] = 0x0;
    colors.unknown[1] = 0x0;
    colors.unknown[0] = 0x0;
    colors.unknown[23] = 0xff;
    colors.unknown[22] = 0xff;
    colors.unknown[21] = 0xff;
    colors.unknown[35] = 0xc0;
    colors.unknown[34] = 0x0;
    colors.unknown[33] = 0x0;
    colors.unknown[38] = 0xff;
    colors.unknown[37] = 0xff;
    colors.unknown[36] = 0xff;
    control->SetControlColors(colors);
}
class ControlPalette46c4d7: public ControlTintDialog {
public:
    void style();
};
void ControlPalette46c4d7::style()
{
    Window* control = GetDlgItem(0x9c5);
    ControlColor colors = control->GetControlColors();
    colors.unknown[2] = 0x0;
    colors.unknown[1] = 0x0;
    colors.unknown[0] = 0x0;
    colors.unknown[8] = 0x0;
    colors.unknown[7] = 0x0;
    colors.unknown[6] = 0x0;
    colors.unknown[5] = 0x0;
    colors.unknown[4] = 0x0;
    colors.unknown[3] = 0x0;
    control->SetControlColors(colors);
}
class ControlPalette493fad: public ControlTintDialog {
public:
    void style(Window* control);
};
void ControlPalette493fad::style(Window* control)
{
    ControlColor colors = control->GetControlColors();
    colors.unknown[14] = 0x0;
    colors.unknown[13] = 0x94;
    colors.unknown[12] = 0xfc;
    colors.unknown[2] = 0x0;
    colors.unknown[1] = 0x0;
    colors.unknown[0] = 0x0;
    colors.unknown[23] = 0xff;
    colors.unknown[22] = 0xff;
    colors.unknown[21] = 0xff;
    colors.unknown[35] = 0xc0;
    colors.unknown[34] = 0x0;
    colors.unknown[33] = 0x0;
    colors.unknown[38] = 0xff;
    colors.unknown[37] = 0xff;
    colors.unknown[36] = 0xff;
    control->SetControlColors(colors);
}

class ControlPalette4554fd { public: void style(Window* control); };
void ControlPalette4554fd::style(Window* control)
{
    ControlColor colors = control->GetControlColors();
    colors.unknown[8] = 0xfc;
    colors.unknown[7] = 0xe4;
    colors.unknown[6] = 0xbc;
    colors.unknown[5] = 0xfc;
    colors.unknown[4] = 0xe4;
    colors.unknown[3] = 0xbc;
    colors.unknown[23] = 0x8;
    colors.unknown[22] = 0x8;
    colors.unknown[21] = 0x8;
    colors.unknown[35] = 0xfc;
    colors.unknown[34] = 0xe4;
    colors.unknown[33] = 0xbc;
    colors.unknown[14] = 0x8;
    colors.unknown[13] = 0x8;
    colors.unknown[12] = 0x8;
    colors.unknown[2] = 0xfc;
    colors.unknown[1] = 0xe4;
    colors.unknown[0] = 0xbc;
    colors.unknown[23] = 0x8;
    colors.unknown[22] = 0x8;
    colors.unknown[21] = 0x8;
    colors.unknown[35] = 0xfc;
    colors.unknown[34] = 0xe4;
    colors.unknown[33] = 0xbc;
    colors.unknown[38] = 0x8;
    colors.unknown[37] = 0x8;
    colors.unknown[36] = 0x8;
    control->SetControlColors(colors);
}
