#define RETAIL_DIALOG_EVENT_LAYOUT
#include "window-layout.h"
#include "retail-object-actions.h"

// Help-topic numbers come from the DVD TEXHELP.CMD index. Their titles and
// the ordinary destructor chains identify the corresponding screens. Class
// names for unexported screens describe their purpose. Layouts are partial.
class DialogHelp {
public:
    int ShowTopic(Window* owner, int topic);
};
class SettingsTabs {
public:
    int HitTest(int x, int y);
    void Paint();
};
class SavedGameList {
public:
    int OnLBUp(int x, int y);
    void OnOwnerDraw(odstruct* item);
};
extern "C" DialogHelp* dialogHelp;
extern "C" void ClearKeyboardState(unsigned char preserveFlags);

void Dialog::OnCancel()
{
    EndDialog(2);
}

void Dialog::Init()
{
}

#pragma pack(push, 1)
// Retail vtable 0x0051F0E0, TEXHELP.CMD topic 742.
class CdRomSettingsDialog : public Dialog {
    unsigned char unknown101[0x8];
    SettingsTabs* tabs;
public:
    virtual void OnHelp();
    virtual void OnLBDown(int x, int y);
    virtual void Paint();
};

void CdRomSettingsDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x2e6);
}

void CdRomSettingsDialog::OnLBDown(int x, int y)
{
    if (tabs->HitTest(x, y) >= 0) EndDialog(0);
}

void CdRomSettingsDialog::Paint()
{
    Dialog::Paint();
    tabs->Paint();
}

// Retail vtable 0x0051F1C0.
class GameOverlayWindow : public Window {
public:
    virtual void OnLBDown(int x, int y);
    virtual void OnLBUp(int x, int y);
    virtual void OnMouseMove(int x, int y);
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void ReservedSlot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual void Slot65(int value0);
};

void GameOverlayWindow::OnLBDown(int x, int y)
{
}

void GameOverlayWindow::OnLBUp(int x, int y)
{
}

void GameOverlayWindow::OnMouseMove(int x, int y)
{
}

void GameOverlayWindow::Slot57()
{
}

void GameOverlayWindow::Slot58()
{
}

void GameOverlayWindow::Slot60()
{
}

void GameOverlayWindow::Slot61()
{
}

void GameOverlayWindow::Slot65(int value0)
{
}

// Retail vtable 0x0051F2C8, TEXHELP.CMD topic 60.
class ControlPanelWindow : public GameOverlayWindow {
public:
    virtual void OnHelp();
};

void ControlPanelWindow::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x3c);
    ClearKeyboardState(0);
}

// Retail vtable 0x0051F3D0.
class GameWindow51F3D0 : public Dialog {
public:
    virtual void OnOwnerDraw(odstruct* item);
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual int Slot62();
};

void GameWindow51F3D0::OnOwnerDraw(odstruct* item)
{
}

int GameWindow51F3D0::Slot62()
{
    return 0;
}

// Retail vtable 0x0051F4D8, TEXHELP.CMD topic 741.
class AdvancedPreferencesDialog : public Dialog {
    SettingsTabs* tabs;
public:
    virtual void OnHelp();
    virtual void OnLBDown(int x, int y);
    virtual void Paint();
};

void AdvancedPreferencesDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x2e5);
}

void AdvancedPreferencesDialog::OnLBDown(int x, int y)
{
    if (tabs->HitTest(x, y) >= 0) EndDialog(0);
}

void AdvancedPreferencesDialog::Paint()
{
    Dialog::Paint();
    tabs->Paint();
}

// Retail vtable 0x0051F5B8, TEXHELP.CMD topic 190.
class HintSystemDialog : public Dialog {
public:
    virtual void OnHelp();
};

void HintSystemDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0xbe);
}

// Retail vtable 0x0051F890, TEXHELP.CMD topic 710.
class VideoSettingsDialog : public Dialog {
    unsigned char unknown101[0x8];
    SettingsTabs* tabs;
public:
    virtual void OnHelp();
    virtual void OnLBDown(int x, int y);
};

void VideoSettingsDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x2c6);
}

void VideoSettingsDialog::OnLBDown(int x, int y)
{
    if (tabs->HitTest(x, y) >= 0) EndDialog(0);
}

// Retail vtable 0x0051FA78.
class GameWindow51FA78 : public Dialog {
public:
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual int Slot62();
};

int GameWindow51FA78::Slot62()
{
    return 0;
}

// Retail vtable 0x005203C8, TEXHELP.CMD topic 150.
class ConversationWindow : public Window {
public:
    virtual void OnHelp();
    virtual void OnLBUp(int x, int y);
    virtual void OnLoseAppFocus();
};

void ConversationWindow::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x96);
}

void ConversationWindow::OnLBUp(int x, int y)
{
}

void ConversationWindow::OnLoseAppFocus()
{
}

// Retail vtable 0x00520788, TEXHELP.CMD topic 270.
class TravelWindow : public GameOverlayWindow {
public:
    virtual void OnHelp();
};

void TravelWindow::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x10e);
}

// Retail vtable 0x00520890, TEXHELP.CMD topic 110.
class InventoryWindow : public GameOverlayWindow {
public:
    virtual void OnHelp();
};

void InventoryWindow::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x6e);
}

// Retail vtable 0x00520B80.
class GameWindow520B80 : public Window {
public:
    virtual void OnRefresh(int redraw);
};

void GameWindow520B80::OnRefresh(int redraw)
{
    if (redraw) Paint();
}

// Retail vtable 0x00520D68, TEXHELP.CMD topic 160.
class SaveGameDialog : public Dialog {
    unsigned char unknown101[0x7];
    SavedGameList* list;
public:
    virtual void OnHelp();
    virtual void OnLBUp(int x, int y);
    virtual void OnOwnerDraw(odstruct* item);
};

void SaveGameDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0xa0);
}

void SaveGameDialog::OnLBUp(int x, int y)
{
    Dialog::OnLBUp(x, y);
    list->OnLBUp(x, y);
}

void SaveGameDialog::OnOwnerDraw(odstruct* item)
{
    list->OnOwnerDraw(item);
}

// Retail vtable 0x00521148.
class GameWindow521148 : public Dialog {
public:
    virtual void OnMouseMove(int x, int y);
    virtual void OnOwnerDraw(odstruct* item);
};

void GameWindow521148::OnMouseMove(int x, int y)
{
}

void GameWindow521148::OnOwnerDraw(odstruct* item)
{
}

// Retail vtable 0x00521338, TEXHELP.CMD topic 730.
class KeyboardSettingsDialog : public Dialog {
    SettingsTabs* tabs;
public:
    virtual void OnHelp();
    virtual void Paint();
};

void KeyboardSettingsDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x2da);
}

void KeyboardSettingsDialog::Paint()
{
    Dialog::Paint();
    tabs->Paint();
}

// Retail vtable 0x00521418.
class GameWindow521418 : public Dialog {
public:
    virtual void OnCommand(Window* control, int command);
};

void GameWindow521418::OnCommand(Window* control, int command)
{
    EndDialog(control->GetID());
}

// Retail vtable 0x00521710.
class GameWindow521710 : public Window {
public:
    virtual void OnMouseMove(int x, int y);
};

void GameWindow521710::OnMouseMove(int x, int y)
{
}

// Retail vtable 0x005217F0, TEXHELP.CMD topic 240.
class ResumeGameDialog : public Dialog {
    SavedGameList* list;
public:
    virtual void OnHelp();
    virtual void OnLBUp(int x, int y);
    virtual void OnOwnerDraw(odstruct* item);
};

void ResumeGameDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0xf0);
}

void ResumeGameDialog::OnLBUp(int x, int y)
{
    Dialog::OnLBUp(x, y);
    list->OnLBUp(x, y);
}

void ResumeGameDialog::OnOwnerDraw(odstruct* item)
{
    list->OnOwnerDraw(item);
}

// Retail vtable 0x00521BA0.
class GameWindow521BA0 : public Dialog {
public:
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual int Slot62();
};

int GameWindow521BA0::Slot62()
{
    return 0;
}

// Retail vtable 0x00521DB0, TEXHELP.CMD topic 390.
class NotepadOverlay : public GameOverlayWindow {
public:
    virtual void OnHelp();
};

void NotepadOverlay::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x186);
}

// Retail vtable 0x005222A8, TEXHELP.CMD topic 80.
class NewGameDialog : public Dialog {
public:
    virtual void OnHelp();
};

void NewGameDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x50);
}

// Retail vtable 0x00522388, TEXHELP.CMD topic 740.
class BasicPreferencesDialog : public Dialog {
    unsigned char unknown101[0x8];
    SettingsTabs* tabs;
public:
    virtual void OnHelp();
    virtual void OnLBDown(int x, int y);
    virtual void Paint();
};

void BasicPreferencesDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x2e4);
}

void BasicPreferencesDialog::OnLBDown(int x, int y)
{
    if (tabs->HitTest(x, y) >= 0) EndDialog(0);
}

void BasicPreferencesDialog::Paint()
{
    Dialog::Paint();
    tabs->Paint();
}

// Retail vtable 0x00522468, TEXHELP.CMD topic 90.
class RoomNavigationWindow : public GameOverlayWindow {
public:
    virtual void OnHelp();
};

void RoomNavigationWindow::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x5a);
}

// Retail vtable 0x00522668, TEXHELP.CMD topic 100.
class ObjectInteractionDialog : public Dialog {
public:
    virtual void OnHelp();
    virtual void OnRefresh(int redraw);
    virtual void OnAcquireAppFocus();
};

void ObjectInteractionDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x64);
}

void ObjectInteractionDialog::OnRefresh(int redraw)
{
    if (redraw) Paint();
}

void ObjectInteractionDialog::OnAcquireAppFocus()
{
}

// Retail vtable 0x00522E10, TEXHELP.CMD topic 720.
class AudioSettingsDialog : public Dialog {
    unsigned char unknown101[0xc];
    SettingsTabs* tabs;
public:
    virtual void OnHelp();
    virtual void OnLBDown(int x, int y);
};

void AudioSettingsDialog::OnHelp()
{
    dialogHelp->ShowTopic(this, 0x2d0);
}

void AudioSettingsDialog::OnLBDown(int x, int y)
{
    if (tabs->HitTest(x, y) >= 0) EndDialog(0);
}

// Retail vtable 0x00522EF0.
class GameWindow522EF0 : public Window {
public:
    virtual void OnRefresh(int redraw);
};

void GameWindow522EF0::OnRefresh(int redraw)
{
    if (redraw) Paint();
}

// Retail vtable 0x00522FD0.
class GameWindow522FD0 : public Dialog {
public:
    virtual void OnCancel();
};

void GameWindow522FD0::OnCancel()
{
}

#pragma pack(pop)

struct ObjectActionIcon {
    ObjectAction action;
    int captionString;
    const char* animation;
    int width, height;
};

extern "C" {
extern const char actionLookAnimation[] = "LOOK.FLC";
extern const char actionGetAnimation[] = "GET.FLC";
extern const char actionMoveAnimation[] = "MOVE.FLC";
extern const char actionOpenAnimation[] = "OPEN.FLC";
extern const char actionTalkAnimation[] = "TALK.FLC";
extern const char actionOnAnimation[] = "ON.FLC";
extern const char actionOffAnimation[] = "OFF.FLC";
extern const char actionCloseAnimation[] = "CLOSE.FLC";
extern const char actionTimerAnimation[] = "TIMER.FLC";

ObjectActionIcon objectActionIcons[] = {
    { ActionLook, 40, actionLookAnimation, 45, 30 },
    { ActionGet, 44, actionGetAnimation, 37, 39 },
    { ActionMove, 41, actionMoveAnimation, 28, 39 },
    { ActionOpen, 1, actionOpenAnimation, 40, 35 },
    { ActionTalk, 42, actionTalkAnimation, 18, 41 },
    { ActionOn, 3, actionOnAnimation, 42, 40 },
    { ActionOff, 4, actionOffAnimation, 42, 40 },
    { ActionClose, 2, actionCloseAnimation, 40, 35 },
    { ActionTimer, 43, actionTimerAnimation, 40, 33 }
};
}

class ProgressDisplayWindow : public Window {
public:
    void Dismiss();
};

void ProgressDisplayWindow::Dismiss()
{
    Hide(1);
}

struct ConditionalDisplayUpdate {
    unsigned char preceding[0x88];
    int value;
    void Update(int value);
    void UpdateIfRequested(int requested);
};

void ConditionalDisplayUpdate::UpdateIfRequested(int requested)
{
    if (requested)
        Update(value);
}
