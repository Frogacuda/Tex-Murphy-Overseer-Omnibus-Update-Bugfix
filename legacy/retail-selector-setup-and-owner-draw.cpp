#pragma pack(1)
#if RETAIL_ROUTINE == 0x427bb8
struct CursorKey
{
    unsigned long value;
};

class Canvas
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();

  public:
    virtual CursorKey MakeKey(int red, int green, int blue);

  private:
    unsigned char unknown04[0x5A];
    unsigned short low : 3;
    unsigned short keyed : 1;
    unsigned short mode : 4;
    unsigned short other : 8;
    unsigned char unknown60[4];
    void *font;
    unsigned char unknown68[0x6c];
    CursorKey key;

  public:
    void SetFont(void *f)
    {
        font = f;
        return;
    }
    int SetRasterMode(int mode, int option);
    void RestoreKey(const CursorKey &saved)
    {
        CursorKey restore = saved;
        key = restore;
    }
    CursorKey Key()
    {
        return key;
    }
    void SetKey(CursorKey value)
    {
        key = value;
    }
    int Keyed()
    {
        return keyed;
    }
    int SetKeyed(int on)
    {
        int previous = keyed;
        keyed = on;
        SetRasterMode(mode, -1);
        return previous;
    }
};

struct Color24
{
    unsigned char b, g, r, pad;
};
class Button
{
  public:
    char pad[0x8c];
    Canvas *image;
    void PrintBtnText(char *, Color24 &, int, int);
};
class Resource32
{
  public:
    char *GetString(int, char *, int);
};
extern "C" Resource32 *selectorResources;
struct SourceEntry
{
    Canvas *image;
    int other;
};
struct TileChoice
{
    Canvas *image;
    char pad[28];
};
struct SelectorPanel
{
    char pad[0x139];
    SourceEntry sources[3];
    char g1[0x196 - 0x151];
    void *font;
    char g2[0x256 - 0x19a];
    int state;
    char g3[0x4db - 0x25a];
    TileChoice choices[3];
    void BaseOpen();
    Button *GetDlgItem(int);
    void LoadTiles();
    void SetLabels();
    void DrawAll();
    void Setup();
};
void SelectorPanel::Setup()
{
    struct
    {
        int index;
        Button *button;
        char text[40];
        Color24 color;
        TileChoice *dest;
    } f;
    BaseOpen();
    f.button = GetDlgItem(2200);
    if (f.button)
    {
        f.button->image->SetKey(f.button->image->MakeKey(252, 0, 252));
        f.button->image->SetKeyed(1);
        f.button->image->SetFont(font);
        selectorResources->GetString(76, f.text, 40);
        f.color.r = 168;
        f.color.g = 124;
        f.color.b = 84;
        f.button->PrintBtnText(f.text, f.color, -1, -1);
    }
    f.dest = choices;
    for (f.index = 0; f.index < 3; f.index++)
    {
        f.dest->image = sources[f.index].image;
        f.dest++;
    }
    LoadTiles();
    SetLabels();
    DrawAll();
    state = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47e27e

extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
class OwnerControl;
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
    OwnerControl *button;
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
    OwnerControl *focused;
    OwnerControl *Focus()
    {
        return focused;
    }
};
extern "C" DrawManager *focusManager;
class OwnerControl
{
    char prefix[20];
    DrawBounds bounds;
    int id;
    char unknown28[4];
    unsigned style;
    OwnerWindow *parent;
    char unknown34[0x88 - 0x34];
    int selected;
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
void OwnerControl::Draw(char state)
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
    else
    {
        DrawItem(state);
    }
    selected = state & 4;
}

#endif
