// Control methods recovered for the scrollbar-arrow assignment. Each class
// view below lists the fields these bodies use; unknown ranges keep the
// retail offsets.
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
    unsigned char unknown94;
    char repeating;
    char timerSet;
    unsigned char unknown97[4];
    Canvas* helpSave;
    char readOnly;
    char noFocusDraw;
    char clickPending;
    char clicked;
    char* helpText;
    unsigned char unknownA7;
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
    unsigned char unknownEF[0x14];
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
};

class Entry : public Window {
    Canvas* work;
    int limit;
    int anchor;
    int caret;
    int cursorShown;
    int length;
    int cursor;
    int hasFocus;
    int selecting;
public:
    virtual void Paint();
private:
    void UpdateWorkCanvas();
    void DrawCursor();
    int FindChar(int x);
    virtual void OnLBUp(int x, int y);
    virtual void OnLBDown(int x, int y);
    virtual void OnMouseMove(int x, int y);
    virtual void OnSetFocus();
    virtual void OnLooseFocus(int value);
    int CharXPos(int index);
    virtual void OnTimer(int id);
    void HideCursor();
    void FlushCursorRight();
    int ClearSelection();
    void BackSpace(int position);
    void MakeCursorVisible();
public:
    void SetEntry(char* text, unsigned char select);
    void GetEntry(char* buffer, int size);
    void Clear();
public:
    __declspec(dllexport) void LimitEntry(int value) { if (value < 0x100) limit = value; }
    __declspec(dllexport) void FlushCursorLeft() { cursor = 0; }
};

struct WindowRestore {
    void* vtable;
    int rootWindow, unknown08, restore;
};

class MsgBox : public Dialog {
public:
    __declspec(dllexport) void NoRestore() { ((WindowRestore*)this)->restore = 0; }
};
#pragma pack(pop)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern int windowHidingEnabled;
extern int buttonGraphicId;

class CursorPresentation {
public:
    void SuspendDrawing(int value);
    void ResumeDrawing();
    void SetPosition(int x, int y);
};

struct ButtonManagerView {
    unsigned char unknown00[0xD4];
    CursorPresentation* cursor;
};

void Button::SetReadOnly()
{
    readOnly = 1;
}

void Button::SetTGAUp(int id, int frame)
{
    char name[12];

    buttonGraphicId = id;
    SetTGAUp(name, frame);
}

void Button::SetDepressNotify(int value)
{
    style |= 0x1000;
    value = 0;
}

void Button::SetMouse()
{
    Rect area = WindowRect();

    ((ButtonManagerView*)windowManager)->cursor->SuspendDrawing(1);
    ((ButtonManagerView*)windowManager)->cursor->SetPosition(area.Left() + area.Width() / 2, area.Top() + area.Height() / 2);
    ((ButtonManagerView*)windowManager)->cursor->ResumeDrawing();
}

void Button::AutoChoose()
{
    SetMouse();
    Draw(4);
    Sleep(200);
    Draw(2);
    Parent()->OnCommand(this, 100);
}

void Button::SetDefault(int value)
{
    if (isDefault != value) {
        isDefault = value;
        if (!(state & 0x10))
            Draw(1);
    }
}

void Button::OnSetFocus()
{
    if (!windowHidingEnabled)
        return;
    Parent()->ClearEnterKeyDefault();
    if (!IsVisible() && !(state & 0x10))
        return;
    if (!noFocusDraw)
        Draw(1);
    Parent()->ClearEnterKeyDefault();
}

struct FocusStyleView {
    unsigned char unknown00[0x2C];
    unsigned long style;

    int KeepsDefault() { return (style & 0x2000) ? 1 : 0; }
};

void Button::OnLooseFocus(int value)
{
    if (!windowHidingEnabled)
        return;
    if (!(state & 0x10))
        Draw(1);
    if (!((FocusStyleView*)windowManager->InFocus())->KeepsDefault() && value)
        Parent()->SetEnterKeyToDefault();
}

void Button::OnKeyDown(int key)
{
    if (key == 0x20 || key == 0x0D)
        Parent()->OnCommand(this, 100);
    else
        Parent()->OnKeyDown(key);
}

class SavedCanvas {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
public:
    virtual ~SavedCanvas();
};

class HelpSurface {
public:
    void Blit(int x, int y, Canvas* source, Rect area);
    void Blit(int x, int y, Canvas* source);
};

void Button::HideHelpText()
{
    Canvas* canvas = windowManager->BeginPaint(0);

    ((HelpSurface*)canvas)->Blit(helpX, helpY, helpSave, helpArea);
    delete (SavedCanvas*)helpSave;
    helpSave = 0;
    windowManager->EndPaint();
}

void Entry::Paint()
{
    Canvas* canvas;

    if (!IsVisible())
        return;
    canvas = windowManager->BeginPaint(this);
    ((HelpSurface*)canvas)->Blit(ListLeft(), ListTop(), work);
    cursorShown = 0;
    windowManager->EndPaint();
}

void Entry::OnLBUp(int x, int y)
{
    if (selecting) {
        ReleaseFocus();
        selecting = 0;
    }
}

void Button::SetHelpText(char* text)
{
    if (helpText)
        delete helpText;
    if (helpShown) {
        ReleaseFocus();
        helpShown = 0;
    }
    if (!*text) {
        helpText = 0;
        return;
    }
    helpText = new char[strlen(text) + 1];
    strcpy(helpText, text);
}

void Entry::OnLBDown(int x, int y)
{
    int position;
    int index;

    Parent()->OnCommand(this, 0x25A);
    selecting = 1;
    CaptureFocus(0);
    position = x - (ListLeft() + 4);
    position += cursor;
    index = FindChar(position);
    caret = index;
    anchor = caret;
    UpdateWorkCanvas();
    Paint();
    DrawCursor();
}

void Entry::OnLooseFocus(int value)
{
    if (hasFocus)
        windowManager->KillTimer(0, this);
    caret = anchor;
    UpdateWorkCanvas();
    Paint();
    hasFocus = 0;
}

void Entry::OnSetFocus()
{
    anchor = length;
    caret = 0;
    UpdateWorkCanvas();
    Paint();
    windowManager->SetTimer(0x258, 0, this);
    hasFocus = 1;
}

void Entry::Clear()
{
    char* text = (char*)GetText();

    *text = 0;
    length = 0;
    caret = 0;
    anchor = caret;
    UpdateWorkCanvas();
}

void Entry::HideCursor()
{
    Paint();
    cursorShown = 0;
}

void Entry::FlushCursorRight()
{
    int x = CharXPos(caret);

    if (PaintWidth() - 7 > x)
        cursor = 0;
    else
        cursor = x - (PaintWidth() + 1) - 8;
}

class AAFont {
public:
    int TextWidth(char* text);
    int PairWidth(unsigned char first, unsigned char second);
};

struct FontCanvasView {
    unsigned char unknown00[0x68];
    AAFont* font;

    AAFont* Font() { return font; }
};

#define entryMin(a, b) (((a) < (b)) ? (a) : (b))
#define entryMax(a, b) (((a) > (b)) ? (a) : (b))

void Entry::BackSpace(int position)
{
    char* text;

    if (length < position)
        return;
    if (position <= 0)
        return;
    text = (char*)GetText();
    memmove(text + position - 1, text + position, length - position);
    length--;
    anchor = position - 1;
    caret = anchor;
    text[length] = 0;
    UpdateWorkCanvas();
}

int Entry::CharXPos(int index)
{
    char* text;
    char hold;
    AAFont* face;
    int width;

    if (length < index)
        return 0;
    text = (char*)GetText();
    hold = text[index];
    text[index] = 0;
    face = ((FontCanvasView*)windowManager->Screen())->Font();
    width = face->TextWidth(text);
    text[index] = hold;
    return width;
}

void Entry::MakeCursorVisible()
{
    int x = CharXPos(caret);

    if (cursor > x)
        cursor = x;
    if (cursor + PaintWidth() - 7 < x)
        cursor = x - (PaintWidth() - 7);
}

void Entry::SetEntry(char* text, unsigned char select)
{
    int count = strlen(text);
    char* buffer;

    if (count >= 0xFF)
        count = 0xFF;
    buffer = (char*)GetText();
    memcpy(buffer, text, count);
    buffer[count] = 0;
    length = strlen(buffer);
    if (select) {
        caret = length;
        anchor = 0;
    }
    UpdateWorkCanvas();
    Paint();
}

// Graphic buttons take their up and down frames from up/down; with neither
// given, a mode-0 button shows frame 1 for up and the graphic id for down,
// any other mode the reverse.
void Button::SetupGraphic(int id, signed char* anim, int frame, int mode, int up, int down)
{
    graphicId = id;
    graphicMode = mode;
    if (up || down) {
        upFrame = up;
        downFrame = down;
    } else if (!graphicMode) {
        upFrame = 1;
        downFrame = graphicId;
    } else {
        upFrame = graphicId;
        downFrame = 1;
    }
    graphicFrame = frame;
    SetAnim(anim);
    if (anim) {
        animated = 1;
        selected = 0;
    }
}

// Recolors the button face: every pixel matching the one at (2,2) is
// replotted in the new color.
void Button::ChangeColor(Color24* ink)
{
    ButtonPixel keyColor;
    ButtonPixel color;
    int x;
    int y;

    if (!face)
        return;
    face->MakeKey(ink->red, ink->green, ink->blue);
    ((Canvas*)face)->SetRasterMode(0, -1);
    keyColor = face->Pixel(2, 2);
    for (y = 0; y < face->Height(); y++) {
        for (x = 0; x < face->Width(); x++) {
            color = face->Pixel(x, y);
            if (color.red == keyColor.red && color.green == keyColor.green && color.blue == keyColor.blue)
                face->Plot(x, y);
        }
    }
}

struct EntryBoundsView {
    unsigned char unknown00[0x14];
    Rect bounds;

    int FieldWidth() { return bounds.Width(); }
};

// Dragging a selection past either edge scrolls the text 16 pixels at a
// time, no further right than the end of the text allows.
void Entry::OnMouseMove(int x, int y)
{
    int position;
    int index;
    int maximum;

    if (!selecting)
        return;
    if (x < ListLeft() + 4) {
        cursor -= 16;
        if (cursor < 0)
            cursor = 0;
        x = ListLeft() + 4;
    } else if (x > ListRight() - 4) {
        cursor += 16;
        maximum = CharXPos(length) - ((EntryBoundsView*)this)->FieldWidth() + 8;
        if (maximum < 0)
            maximum = 0;
        if (cursor > maximum)
            cursor = maximum;
        x = ListRight() - 4;
    }
    position = x - (ListLeft() + 4);
    position += cursor;
    index = FindChar(position);
    caret = index;
    UpdateWorkCanvas();
    Paint();
    DrawCursor();
}

struct ButtonCursorPoint { long x; long y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(ButtonCursorPoint* point);

// While a repeating button is held, the timer counts down an initial delay
// and then switches to a 100 ms repeat. Otherwise the timer only checks
// that the mouse is still over the button, then redraws it and notifies
// the parent.
void Button::OnTimer(int id)
{
    Rect area = WindowRect();
    ButtonCursorPoint cursor;
    int hotX;
    int hotY;

    if (repeating) {
        if (repeatDelay) {
            repeatDelay--;
            return;
        }
        windowManager->KillTimer(0, this);
        repeating = 0;
        windowManager->SetTimer(100, 0, this);
        return;
    }
    GetCursorPos(&cursor);
    hotX = cursor.x;
    hotY = cursor.y;
    if (area.Left() <= hotX && area.Right() >= hotX && area.Top() <= hotY && area.Bottom() >= hotY) {
        Rect bounds = WindowRect();
        Canvas* canvas = windowManager->BeginPaint(this);
        Draw(2);
        Draw(4);
        windowManager->EndPaint();
        Parent()->OnCommand(this, 100);
    }
}


