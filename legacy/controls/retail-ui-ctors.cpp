// Control constructors. Retail expands Window's constructor inline in each
// of them, so this translation unit asks the header for the inline form.
// Compile with /GX: the constructors carry exception frames.
#define RETAIL_INLINE_WINDOW_CONSTRUCTOR
#include "window-layout.h"

extern int captionTitleHeight;

class AAFont {
public:
    int LabelWidth(char* text);
};

struct FontCanvasView {
    unsigned char unknown00[0x68];
    AAFont* font;

    AAFont* Font() { return font; }
};

class Radio : public Window {
    int checked;
    int pressed;
    int tracking;
    Canvas* appearance;
public:
    Radio(char* label, int x, int y, Window* parent, int id, unsigned long style);
};

class Checkbox : public Window {
    int checked;
    int pressed;
    int tracking;
    Canvas* appearance;
public:
    Checkbox(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style);
};

class ScrollGraphic {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
public:
    virtual ~ScrollGraphic();
};

class HScroll : public Window {
    ScrollGraphic* thumb;
    unsigned char unknown88[8];
    int unknown90;
    int minimum;
    int maximum;
    int position;
    int unknownA0;
    int dragX;
    int dragY;
    unsigned char unknownAC[8];
    int timing;
public:
    HScroll(int x, int y, int width, int height, Window* parent, int id, unsigned long style);
    virtual ~HScroll();
};

class ComboBox : public Window {
    unsigned char unknown84[0x28];
    Window* list;
public:
    virtual ~ComboBox();
};

class ListBox : public Window {
    unsigned char unknown84[0x2C];
    char* items;
    unsigned char unknownB4[0x18];
    int timing;
    unsigned char unknownD0[8];
    char* columns;
    Window* scroll;
public:
    virtual ~ListBox();
};

#pragma pack(push, 1)
class MsgBox : public Dialog {
    char* message;
    char* title;
    unsigned char unknown109[8];
    int timeout;
public:
    MsgBox(const char* text, const char* title, unsigned long flags);
    virtual ~MsgBox();
};
#pragma pack(pop)

class SavedSurface {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
public:
    virtual ~SavedSurface();
};

class Entry : public Window {
    Canvas* work;
    unsigned char unknown88[0x18];
    int timing;
public:
    virtual ~Entry();
};

#pragma pack(push, 1)
class VScroll : public Window {
    SavedSurface* upGraphic;
    SavedSurface* trackGraphic;
    SavedSurface* downGraphic;
    SavedSurface* thumbGraphic;
    unsigned char unknown94[0x50];
    unsigned char usesGraphics;
    int ownedGraphics;
    int repeatTimer;
public:
    virtual ~VScroll();
};
#pragma pack(pop)

class StaticText : public Window {
    int wrap;
public:
    StaticText(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style);
};

class Frame : public Window {
public:
    Frame(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style);
};

StaticText::StaticText(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style)
    : Window(label, x, y, width, height, parent, id, style)
{
    wrap = 1;
}

Frame::Frame(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style)
    : Window(label, x, y, width, height, parent, id, style)
{
}

// Both buttons are one caption line tall; a radio button is as wide as its
// label plus the indicator.
Radio::Radio(char* label, int x, int y, Window* parent, int id, unsigned long style)
    : Window(label, x, y,
             ((FontCanvasView*)windowManager->Screen())->Font()->LabelWidth(label) + captionTitleHeight / 2 + captionTitleHeight,
             captionTitleHeight + 3, parent, id, style)
{
    checked = 0;
    tracking = 0;
    pressed = tracking;
    SetRestore();
    appearance = windowManager->GetRadioButtonAppearance();
}

Checkbox::Checkbox(char* label, int x, int y, int width, int height, Window* parent, int id, unsigned long style)
    : Window(label, x, y, width, captionTitleHeight + 3, parent, id, style)
{
    checked = 0;
    tracking = 0;
    pressed = 0;
    appearance = windowManager->GetCheckboxAppearance();
    SetRestore();
}

// The bar is created 13 pixels tall; a nonzero height resizes it so that
// width and height give its far corner.
HScroll::HScroll(int x, int y, int width, int height, Window* parent, int id, unsigned long style)
    : Window(0, x, y, width, 13, parent, id, style)
{
    if (height)
        Window::Size(width + x - 1, height + y - 1, 1);
    unknown90 = 0;
    minimum = 0;
    maximum = 0;
    position = 0;
    unknownA0 = 0;
    dragX = -1;
    dragY = -1;
    timing = 0;
    thumb = 0;
}

HScroll::~HScroll()
{
    if (timing)
        windowManager->KillTimer(0, this);
    if (thumb)
        delete thumb;
}

ComboBox::~ComboBox()
{
    if (list)
        delete list;
}

ListBox::~ListBox()
{
    if (items)
        delete items;
    if (columns)
        delete columns;
    if (scroll)
        delete scroll;
    if (timing)
        windowManager->KillTimer(0, this);
}

MsgBox::~MsgBox()
{
    if (message)
        delete message;
    if (title)
        delete title;
    if (timeout > -1)
        windowManager->KillTimer(0, this);
}

// Shows a message box over the current window and gives the focus back to
// the window that had it.
int Window::Message_Box(const char* text, const char* title, unsigned long flags)
{
    Window* prev = windowManager->InFocus();
    MsgBox box(text, title, flags);
    int result = box.DoModal();

    if (prev)
        prev->SetFocus();
    return result;
}

Entry::~Entry()
{
    if (work)
        delete (SavedSurface*)work;
    if (timing)
        windowManager->KillTimer(0, this);
    timing = 0;
}

// The scrollbar deletes only the graphics it loaded itself; bits 0-3 of
// ownedGraphics mark the thumb, up arrow, track and down arrow.
VScroll::~VScroll()
{
    if (repeatTimer)
        windowManager->KillTimer(0, this);
    if (thumbGraphic && (ownedGraphics & 1))
        delete thumbGraphic;
    if (upGraphic && (ownedGraphics & 2))
        delete upGraphic;
    if (trackGraphic && (ownedGraphics & 4))
        delete trackGraphic;
    if (downGraphic && (ownedGraphics & 8))
        delete downGraphic;
}

// Help is sent to the dialog as command 100 from a throwaway window with
// id 9, so the dialog's OnCommand can tell it apart from its own controls.
void Dialog::OnHelp()
{
    Window* sender = new Window(0, 0, 1, 1, this, 9, 0);

    OnCommand(sender, 100);
    delete sender;
}
