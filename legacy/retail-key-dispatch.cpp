#include "window-layout.h"

#define HELP_KEY_HANDLER(view) \
class view : public Window { public: virtual void OnKeyDown(int); }; \
void view::OnKeyDown(int key) { \
    switch (key) { \
        case 0x70: OnHelp(); break; \
        default: if (Parent()) Parent()->OnKeyDown(key); break; \
    } \
}
HELP_KEY_HANDLER(HelpView40882A)
HELP_KEY_HANDLER(HelpView42CBE1)
HELP_KEY_HANDLER(HelpView43A45C)
HELP_KEY_HANDLER(HelpView43DE45)

class KeyView41E1DD : public Window { public: virtual void OnKeyDown(int); };
void KeyView41E1DD::OnKeyDown(int key)
{
    if (Parent()) Parent()->OnKeyDown(key);
}
class KeyView463FEA : public Window { public: virtual void OnKeyDown(int); };
void KeyView463FEA::OnKeyDown(int key)
{
    Parent()->OnKeyDown(key);
}

