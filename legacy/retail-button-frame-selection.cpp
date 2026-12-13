#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c7c0c
extern "C" int Magnitude(int);
struct ShiftPoint
{
    int x, y;
    ShiftPoint()
    {
        x = y = 0;
    }
};
struct FrameBox
{
    int left, top, right, bottom;
    FrameBox(int x1, int y1, int x2, int y2, int normalize)
    {
        if (normalize)
        {
            if (x1 < x2)
            {
                left = x1;
                right = x2;
            }
            else
            {
                left = x2;
                right = x1;
            }
            if (y1 < (y2 * 1))
            {
                top = y1;
                bottom = y2;
            }
            else
            {
                top = y2;
                bottom = y1;
            }
        }
        else
        {
            left = x1;
            right = x2;
            top = y1;
            bottom = y2;
        }
    }
    int Width()
    {
        return Magnitude(right - left) + 1;
    }
    int Height()
    {
        return Magnitude(bottom - top) + 1;
    }
};
inline FrameBox MoveRect(FrameBox &area, ShiftPoint d)
{
    return FrameBox(area.left + *(&d.x + 0), area.top + *(&d.y + 0), *(&area.right + 0) + d.x,
                    area.bottom + *(&d.y + 0), 1);
}
struct ButtonGraphic
{
    char data[8];
    int width, height;
    int Width()
    {
        return width;
    }
    int Height()
    {
        return height;
    }
};
class Button
{
    char pre[0x8c];
    ButtonGraphic *graphic;
    char gap[0x37];
    int frames, unused, horizontal, columns, rows;
    char pad[20];
    FrameBox frame;

  public:
    void SetFrame(int);
};
void Button::SetFrame(int index)
{
    ShiftPoint delta;
    FrameBox area(0, 0, graphic->Width() / columns - 1, graphic->Height() / rows - 1, 1);
    if (index >= frames)
        index = 0;
    if (!horizontal)
    {
        delta.x = index / rows;
        delta.y = index % rows;
    }
    else
    {
        delta.y = index / columns;
        delta.x = index % columns;
    }
    delta.x *= area.Width();
    delta.y *= area.Height();
    frame = MoveRect(area, delta);
    return;
}
#endif
