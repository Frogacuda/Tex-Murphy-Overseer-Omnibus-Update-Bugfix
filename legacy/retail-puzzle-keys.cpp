#pragma pack(1)
#if RETAIL_ROUTINE == 0x478d90
#include "window-layout.h"
struct InputController
{
    void ProcessKey(int);
};
extern "C" InputController *inputController;
class KeyDialog : public Window
{
  public:
    virtual void OnKeyDown(int);
};
void KeyDialog::OnKeyDown(int key)
{
    inputController->ProcessKey(key);
    switch (key)
    {
    case 0x70:
        OnHelp();
        break;
    default:
        if (Parent())
            Parent()->OnKeyDown(key);
        break;
    }
}
#endif

#if RETAIL_ROUTINE == 0x473107
extern "C"
{
    extern char keyPicturePattern[], puzzleLibrary[];
    int sprintf(char *, const char *, ...);
}
struct PuzzleButton
{
    void LoadGraphic(const char *, char *);
    void SetupGraphic(int, unsigned char *, int, int, int, int);
    void SetDepressNotify(int);
};
struct KeyPuzzle
{
    PuzzleButton *GetItem(int);
    void CompleteSetup();
    void Initialize();
};
void KeyPuzzle::Initialize()
{
    struct
    {
        int i;
        PuzzleButton *button;
        char file[40];
        unsigned char colour[4];
    } local;
    local.colour[0] = 0;
    local.colour[1] = 1;
    local.colour[2] = 255;
    for (local.i = 0; local.i <= 17; ++local.i)
    {
        sprintf(local.file, keyPicturePattern, local.i);
        local.button = GetItem(local.i + 0x898);
        local.button->LoadGraphic(puzzleLibrary, local.file);
        local.button->SetupGraphic(2, local.colour, 150, 0, 0, 0);
        local.button->SetDepressNotify(1);
    }
    local.button = GetItem(1);
    local.button->SetDepressNotify(1);
    CompleteSetup();
}
#endif
