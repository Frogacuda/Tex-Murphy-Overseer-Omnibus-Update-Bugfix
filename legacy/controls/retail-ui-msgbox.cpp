// MsgBox constructor, compiled with /GX in its own translation unit so its
// exception-record labels stay distinct from the other control constructors.
#include "window-layout.h"

extern "C" {
    unsigned int __cdecl strlen(const char*);
    char* __cdecl strcpy(char*, const char*);
    void* __cdecl memset(void*, int, unsigned int);
}
#pragma intrinsic(strlen, strcpy, memset)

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

// The box keeps its own copies of the message and title.
MsgBox::MsgBox(const char* text, const char* caption, unsigned long flags)
    : Dialog(flags, 0, 0)
{
    message = 0;
    title = 0;
    if (text) {
        message = new char[strlen(text) + 1];
        memset(message, 0, strlen(text) + 1);
        strcpy(message, text);
    }
    if (caption) {
        title = new char[strlen(caption) + 1];
        memset(title, 0, strlen(caption) + 1);
        strcpy(title, caption);
    }
    timeout = -1;
}
