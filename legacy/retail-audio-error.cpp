#define RETAIL_WINDOW_MESSAGE_BOX
#include "window-layout.h"
extern "C" int lastAudioResult;
extern "C" unsigned long __stdcall sosGetErrorString(unsigned long);
extern "C" void ShowAudioError() {
    windowManager->Root()->Message_Box((const char*)sosGetErrorString(lastAudioResult), 0, 2);
    return;
}
