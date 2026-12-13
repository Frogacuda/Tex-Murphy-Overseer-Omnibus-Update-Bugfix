#pragma once
#include "window-layout.h"
#pragma pack(push, 1)
class VScroll : public Window {
    Canvas* upGraphic;
    Canvas* trackGraphic;
    Canvas* downGraphic;
    Canvas* thumbGraphic;
    Rect upFrame, downFrame;
    int thumbWidth, thumbHeight;
    enum MousePart {
        Outside = 0, UpArrow = 1, DownArrow = 2, Thumb = 3, PageUp = 4, PageDown = 5
    };
    int pressedPart;
    int minimum, limit;
    int position;
    int dragPosition, thumbTop, thumbBottom;
    int pageSize;
    int dragX;
    int trackOffset;
    unsigned char usesGraphics;
    int thumbFlags;
    int repeatTimer, firstRepeat;
    int ParseMouse(int x, int y);
    void DrawUpArrow(Canvas* canvas, int released);
    void DrawDownArrow(Canvas* canvas, int released);
public:
    __declspec(dllexport) int GetPos() { return position; }
    __declspec(dllexport) virtual int Type() { return 0x100; }
    __declspec(dllexport) virtual void OnChar(int key) { Parent()->OnChar(key); }
    __declspec(dllexport) virtual void OnSetFocus() { if (IsEnabled()) Paint(); }
    virtual void OnKeyDown(int key);
    virtual void OnLooseFocus(int target);
    virtual void OnLBDown(int x, int y);
    virtual void OnMouseMove(int x, int y);
    virtual void OnLBUp(int x, int y);
    virtual void OnTimer(int timer);
    void SetGraphics(Canvas* up, int upFrames, Canvas* track, int offset,
                     Canvas* down, int downFrames, Canvas* thumb, int flags);
    void SetRange(int minimum, int maximum, int page);
    int SetPos(int position);
};

#pragma pack(pop)
