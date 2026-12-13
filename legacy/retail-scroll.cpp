#include "retail-scroll.h"

void VScroll::SetRange(int first, int last, int page)
{
    struct {
        int page, limit, minimum, position;
    } previous;
    previous.minimum = minimum;
    previous.limit = limit;
    previous.position = position;
    previous.page = pageSize;
    if (last >= first) {
        minimum = first;
        limit = last + 1;
    } else {
        minimum = last;
        limit = first + 1;
    }
    if (limit - minimum < page)
        page = limit - minimum;
    pageSize = page;
    if (minimum > position)
        position = minimum;
    if (limit - pageSize < position)
        position = limit - pageSize;
    if (position != previous.position) {
        Parent()->OnCommand(this, 0x190);
        Paint();
    } else if ((limit != previous.limit && (minimum || previous.minimum)) ||
               minimum != previous.minimum || pageSize != previous.page) {
        Paint();
    }
}

int VScroll::SetPos(int value)
{
    int previous = position;
    if (limit - pageSize < value)
        value = limit - pageSize;
    if (minimum > value)
        value = minimum;
    position = value;
    if (position != previous)
        Paint();
    return value;
}

void VScroll::OnKeyDown(int key)
{
    if (!IsEnabled()) {
        Parent()->OnKeyDown(key);
        return;
    }
    if (key == 0x21 || key == 0x26) {
        SetPos(position - 1);
        Parent()->OnCommand(this, 0x190);
    } else if (key == 0x22 || key == 0x28) {
        SetPos(position + 1);
        Parent()->OnCommand(this, 0x190);
    } else {
        Parent()->OnKeyDown(key);
    }
}

void VScroll::OnLooseFocus(int)
{
    if (repeatTimer) {
        windowManager->KillTimer(0, this);
        repeatTimer = 0;
    }
    Paint();
}

#pragma intrinsic(abs)
void VScroll::SetGraphics(Canvas* up, int upFrames, Canvas* track, int offset,
                          Canvas* down, int downFrames, Canvas* thumb, int flags)
{
    upGraphic = up;
    trackGraphic = track;
    downGraphic = down;
    thumbGraphic = thumb;
    trackOffset = offset;
    thumbFlags = flags;
    usesGraphics = 1;
    if (upFrames > 0)
        upFrame = Rect(0, 0, upGraphic->Width() - 1, upGraphic->Height() / upFrames - 1, 1);
    else
        upFrame = Rect(0, 0, upGraphic->Width() / abs(upFrames) - 1, upGraphic->Height() - 1, 1);
    if (downFrames > 0)
        downFrame = Rect(0, 0, downGraphic->Width() - 1, downGraphic->Height() / downFrames - 1, 1);
    else
        downFrame = Rect(0, 0, downGraphic->Width() / abs(downFrames) - 1, downGraphic->Height() - 1, 1);
}
