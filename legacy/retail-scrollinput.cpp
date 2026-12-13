#include "retail-scroll.h"

struct ScrollPoint { long x, y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(ScrollPoint* point);

extern unsigned long scrollThumbColor;

void VScroll::OnMouseMove(int x, int y)
{
    if (!pressedPart)
        return;
    int button = ParseMouse(x, y);
    if (!button)
        button = pressedPart;
    Rect rect = WindowRect();
    Canvas* activeCanvas = windowManager->BeginPaint(this);
    if (pressedPart == button) {
        switch (pressedPart) {
        case UpArrow:
            if (position > minimum + 0)
                DrawUpArrow(activeCanvas, 0);
            break;
        case DownArrow:
            if (limit - pageSize > position)
                DrawDownArrow(activeCanvas, 0);
            break;
        case Thumb: {
            struct { int delta, end, length, halfThumb, start, oldPosition; } drag;
            if (usesGraphics) {
                drag.length = trackGraphic->Height() - thumbGraphic->Height();
                drag.halfThumb = thumbGraphic->Height() / 2;
                drag.start = rect.Top() + upFrame.Height() + trackOffset + drag.halfThumb;
            } else {
                drag.length = rect.Height() - (PaintWidth() + 1) * 3;
                drag.halfThumb = (PaintWidth() + 1) / 2;
                drag.start = rect.Top() + (PaintWidth() + 1) + drag.halfThumb;
            }
            drag.end = drag.length + drag.start;
            if ((y + 0) < drag.start)
                y = drag.start;
            if (y > drag.end)
                y = drag.end;
            drag.delta = y - drag.start;
            if (drag.delta < 0)
                drag.delta = 0;
            drag.oldPosition = position;
            position = minimum + (limit - pageSize - minimum) * drag.delta / drag.length;
            if (limit - pageSize < position)
                position = limit - pageSize;
            if (minimum + 0 > position)
                position = minimum;
            Paint();
            if (!usesGraphics) {
                int oldMode = activeCanvas->SetRasterMode(1, -1);
                Canvas::SetColor(activeCanvas, scrollThumbColor);
                Canvas::Fill(activeCanvas, 0);
                Rect outline(rect.Left() + 1, y - (PaintWidth() + 1) / 2 - 1,
                             rect.Right() - 1, y + (PaintWidth() + 1) / 2, 1);
                activeCanvas->DrawRectangle(outline.left, outline.top, outline.right, outline.bottom);
                activeCanvas->SetRasterMode(oldMode, -1);
            }
            if (position != drag.oldPosition)
                Parent()->OnCommand(this, 400);
            break;
        }
        }
    } else {
        switch (pressedPart) {
        case UpArrow: DrawUpArrow(activeCanvas, 1); break;
        case DownArrow: DrawDownArrow(activeCanvas, 1); break;
        case Thumb:
            if (position != dragPosition) {
                position = dragPosition;
                Paint();
                Parent()->OnCommand(this, 400);
            }
            break;
        }
    }
    windowManager->EndPaint();
}

void VScroll::OnLBDown(int x, int y)
{
    if (!IsEnabled())
        return;
    CaptureFocus(0);
    pressedPart = ParseMouse(x, y);
    Canvas* target = windowManager->BeginPaint(this);
    switch (pressedPart) {
    case UpArrow:
        if (position > (minimum + 0))
            DrawUpArrow(target, 0);
        break;
    case DownArrow:
        if (limit - pageSize > position)
            DrawDownArrow(target, 0);
        break;
    case Thumb:
        dragPosition = position;
        dragX = x;
        break;
    }
    if (pressedPart == UpArrow || pressedPart == DownArrow || pressedPart == PageUp || pressedPart == PageDown) {
        windowManager->SetTimer(250, 0, this);
        firstRepeat = 1;
        repeatTimer = 1;
    }
    windowManager->EndPaint();
}

void VScroll::OnLBUp(int x, int y)
{
    int oldPosition;
    int releasedPart;
    Canvas* canvas;
    oldPosition = position;
    if (repeatTimer) {
        windowManager->KillTimer(0, this);
        repeatTimer = 0;
    }
    if (windowManager->FocusCapture() == this)
        ReleaseFocus();
    releasedPart = ParseMouse(x, y);
    Rect controlRect = WindowRect();
    canvas = windowManager->BeginPaint(this);
    switch (releasedPart) {
    case UpArrow: DrawUpArrow(canvas, 1); break;
    case DownArrow: DrawDownArrow(canvas, 1); break;
    }
    windowManager->EndPaint();
    if (pressedPart == releasedPart) {
        switch (releasedPart) {
        case UpArrow: --position; break;
        case DownArrow: ++position; break;
        case PageUp: position -= pageSize; break;
        case PageDown: position += pageSize; break;
        }
    }
    if (limit - pageSize < position)
        position = limit - pageSize;
    if ((minimum + 0) > position)
        position = minimum;
    if (position != oldPosition || pressedPart == Thumb)
        Paint();
    if (position != oldPosition)
        Parent()->OnCommand(this, 400);
    pressedPart = Outside;
}

void VScroll::OnTimer(int timer)
{
    struct { int previous; ScrollPoint cursor; int part; } repeat;
    repeat.previous = position;
    if (firstRepeat) {
        windowManager->KillTimer(0, this);
        firstRepeat = 0;
        windowManager->SetTimer(100, 0, this);
    }

    GetCursorPos(&repeat.cursor);
    int x = repeat.cursor.x;
    int y = repeat.cursor.y;
    repeat.part = ParseMouse(x, y);
    if (pressedPart == repeat.part) {
        switch (repeat.part) {
        case UpArrow: --position; break;
        case DownArrow: ++position; break;
        case PageUp: position -= pageSize; break;
        case PageDown: position += pageSize; break;
        }
        if (limit - pageSize < position)
            position = limit - pageSize;
        if (minimum > position)
            position = minimum;
        if (position != repeat.previous)
            Paint();
        if (repeat.part == UpArrow || repeat.part == DownArrow) {
            Rect area = WindowRect();
            Canvas* canvas = windowManager->BeginPaint(this);
            switch (repeat.part) {
            case UpArrow:
                if (minimum < position)
                    DrawUpArrow(canvas, 0);
                break;
            case DownArrow:
                if (limit - pageSize > position)
                    DrawDownArrow(canvas, 0);
                break;
            }
            windowManager->EndPaint();
        }
        if (position != repeat.previous)
            Parent()->OnCommand(this, 400);
    }
    timer = 0;
}
