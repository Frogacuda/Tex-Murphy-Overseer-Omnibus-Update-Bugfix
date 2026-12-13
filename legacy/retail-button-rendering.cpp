#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c4b43
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
class Button;
struct DrawBounds
{
    int left, top, right, bottom;
    DrawBounds()
    {
        left = top = right = bottom = 0;
    }
};
struct DrawArguments
{
    Button *button;
    int reserved;
    DrawBounds bounds;
    int type;
    int id;
    int unused;
    unsigned flags;
    unsigned state;
};
struct OwnerWindow
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void DrawControl(DrawArguments *);
};
struct DrawManager
{
    char prefix[8];
    Button *focused;
    Button *Focus()
    {
        return focused;
    }
};
extern "C" DrawManager *focusManager;
class Button
{
    char prefix[20];
    DrawBounds bounds;
    int id;
    char unknown28[4];
    unsigned style;
    OwnerWindow *parent;
    char unknown34[88];
    int graphic;
    char unknown90[16];
    char pressed;
    char unknownA1[38];
    int graphicId;
    int OwnerDraw()
    {
        return (style & 0x200) ? 1 : 0;
    }
    int IsEnabled()
    {
        return (style & 8) ? 0 : 1;
    }
    OwnerWindow *Parent()
    {
        return parent;
    }
    void DrawBtn(char *);
    void DrawItem(char);

  public:
    void Draw(char state);
};
void Button::Draw(char state)
{
    DrawArguments args;
    if (OwnerDraw())
    {
        memset(&args, 0, sizeof(args));
        args.button = this;
        args.type = 0x80;
        args.id = id;
        args.bounds = bounds;
        if (!IsEnabled())
            args.flags |= 4;
        if (focusManager->Focus() == this)
            args.flags |= 16;
        args.state = state;
        Parent()->DrawControl(&args);
        state = (char)args.state;
    }
    else if (graphic && graphicId)
    {
        DrawBtn(&state);
    }
    else
    {
        DrawItem(state);
    }
    if (state & 2)
        pressed = 0;
    if (state & 4)
        pressed = 1;
}
#endif

#if RETAIL_ROUTINE == 0x4c5dff
extern "C" unsigned long focusRectColor;
struct Rect
{
    int left, top, right, bottom;
    Rect Inset(int n)
    {
        left += n;
        top += n;
        right -= n;
        bottom += -n;
        return *this;
    }
    int Left()
    {
        return left;
    }
    int Right()
    {
        return right;
    }
    int Top()
    {
        return top;
    }
    int Bottom()
    {
        return bottom;
    }
};
struct PixelAddress
{
    void *bits;
};
class Canvas
{
    char prefix[144];
    unsigned long color;

  public:
    static void SetColor(Canvas *&c, unsigned long k)
    {
        c->color = k;
    }
    PixelAddress Plot(int, int);
};
class Button
{
    char prefix[20];
    Rect bounds;
    void BoundsInto(Rect &out)
    {
        out = bounds;
    }
    void DrawFocusRect(Canvas *);
};
void Button::DrawFocusRect(Canvas *canvas)
{
    struct FocusLocals
    {
        int y, x;
        Rect area;
    } f;
    BoundsInto(f.area);
    f.area.Inset(2);
    f.y = f.area.Top();
    Canvas::SetColor(canvas, focusRectColor);
    for (f.x = f.area.Left() + 1; f.x < f.area.Right(); f.x += 2)
        canvas->Plot(f.x, f.y);
    f.x = f.area.Right();
    for (f.y = f.area.Top() + 1; f.y < f.area.Bottom(); f.y += 2)
        canvas->Plot(f.x, f.y);
    f.y = f.area.Bottom();
    for (f.x = f.area.Left() + 1; f.x < f.area.Right(); f.x += 2)
        canvas->Plot(f.x, f.y);
    f.x = f.area.Left();
    for (f.y = f.area.Top() + 1; f.y < f.area.Bottom(); f.y += 2)
        canvas->Plot(f.x, f.y);
}
#endif
