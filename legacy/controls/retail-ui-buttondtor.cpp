// Button::~Button, compiled with /GX for the base Window destructor.
#include "window-layout.h"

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

#pragma pack(push, 1)
class Button : public Window {
    SavedSurface* face;
    SavedSurface* graphic;
    SavedSurface* disabledArt;
    char helpShown;
    unsigned char unknown91;
    unsigned char state;
    char selfSave;
    char hasCaption;
    char repeating;
    char timerSet;
    SavedSurface* pressedArt;
    SavedSurface* helpSave;
    char readOnly;
    char noFocusDraw;
    char clickPending;
    char clicked;
    char* helpText;
public:
    virtual ~Button();
};
#pragma pack(pop)

// Frees the button's art, help text and saved help background, and stops
// the auto-repeat timer.
Button::~Button()
{
    if (face)
        delete face;
    if (graphic)
        delete graphic;
    if (pressedArt)
        delete pressedArt;
    if (disabledArt)
        delete disabledArt;
    if (helpText)
        delete helpText;
    if (helpSave)
        delete helpSave;
    clickPending = -1;
    if (timerSet)
        windowManager->KillTimer(0, this);
}
