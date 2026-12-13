#pragma pack(1)
#if RETAIL_ROUTINE == 0x4183c0
extern "C"
{
    int strcmp(const char *, const char *);
    void PlayClue(int);
    extern unsigned char solved;
}
inline void Field()
{
    return;
}
class Dialog
{
  public:
    void EndDialog(int);
};
class CodeBoard : public Dialog
{
    char pad[0x122b];
    unsigned char flags[8];
    char gap[8];
    int selected;
    char expected[34], entered[13];

  public:
    void Check();
    void Accept(int);
    void Refresh();
    void Next();
};
void CodeBoard::Check()
{
    if (!strcmp(entered, expected))
    {
        flags[selected] = 1;
        Accept(1);
        Refresh();
        Next();
        PlayClue(selected * 2 + 0x28f);
        selected = -1;
        int i;
        for (i = 0; i < 8; i++)
        {
            if (flags[i] != 1)
                break;
        }
        if (i == 8)
        {
            solved = 1;
            Field();
            EndDialog(0);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x424b0c
inline void Field()
{
    return;
}
struct Region
{
    short l, t, r, b;
};
struct Window
{
    char pad[20];
    int l, t;
};
struct Action
{
    unsigned char id;
    char pad[8];
};
extern "C" Action hitActions[];
struct HitArea
{
    char pad[16];
    Window *window;
    char gap[8];
    signed char map[13];
    char more[177];
    int selected, unused;
    Region *regions;
    int Hit(int, int);
};
int HitArea::Hit(int x, int y)
{
    struct
    {
        int action, i;
        Region *r;
    } f;
    Field();
    Field();
    x -= -(int)(-window->l);
    Field();
    Field();
    y -= -(int)(-window->t);
    f.r = regions;
    for (f.i = 0; f.i < 13; f.i++)
    {
        if (f.r->l <= x && f.r->r >= x && f.r->t <= y && f.r->b >= y)
            break;
        ++f.r;
    }
    if (f.i < 13)
    {
        selected = f.i;
        f.action = map[f.i];
        if (f.action >= 0)
            return hitActions[f.action].id;
    }
    selected = -1;
    return selected;
}
#endif

#if RETAIL_ROUTINE == 0x4124b5
extern "C" int Magnitude(int);
struct ShiftPoint
{
    int x, y;
    ShiftPoint(int a, int b)
    {
        x = a;
        y = b;
        return;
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
            if ((y1 * 1) < y2)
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
    FrameBox()
    {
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
    return FrameBox(area.left + d.x, area.top + d.y, *(&area.right + 0) + d.x, area.bottom + *(&d.y + 0), 1);
}
struct Canvas
{
    void Blit(int, int, Canvas *, int, int, int, int);
};
struct MapView
{
    char pre[0x101];
    Canvas *art;
    char pad[0x57c - 0x105];
    Canvas *dest;
    FrameBox frame;
    ShiftPoint origin;
    void Paint();
};
void MapView::Paint()
{
    if (frame.Width() > 1)
    {
        FrameBox clip = MoveRect(frame, origin);
        dest->Blit(0, 0, art, clip.left, clip.top, clip.right, clip.bottom);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x429335
struct Message
{
    void *window;
    unsigned type, wParam;
    long lParam;
    unsigned time;
    int x, y;
};
extern "C"
{
    __declspec(dllimport) int __stdcall PeekMessageA(Message *, void *, unsigned, unsigned, unsigned);
    __declspec(dllimport) int __stdcall GetMessageA(Message *, void *, unsigned, unsigned);
    __declspec(dllimport) int __stdcall TranslateMessage(const Message *);
    __declspec(dllimport) int __stdcall DispatchMessageA(const Message *);
    int PumpInputMessages(int limit)
    {
        struct
        {
            int unlimited;
            Message msg;
            int found;
            unsigned first, unused;
            int count;
            unsigned last;
            int low;
        } f;
        f.count = 0;
        f.low = 1;
        f.unlimited = 0;
        if (limit < 0)
            f.unlimited = 1;
        while (f.count < limit || f.unlimited)
        {
            if (f.low)
            {
                f.first = 0;
                f.last = 0x200;
                f.found = PeekMessageA(&f.msg, 0, f.first, f.last, 0);
                f.low = 0;
            }
            else
            {
                f.first = 0x204;
                f.last = ~0u;
                f.found = PeekMessageA(&f.msg, 0, f.first, f.last, 0);
                f.low = 1;
            }
            if (f.found)
            {
                if (!GetMessageA(&f.msg, 0, f.first, f.last))
                    return f.msg.wParam;
                f.count++;
                TranslateMessage(&f.msg);
                DispatchMessageA(&f.msg);
            }
            else if (f.low)
                break;
        }
        return 0;
    }
}
#endif
