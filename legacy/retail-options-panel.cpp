#pragma pack(1)
#if RETAIL_ROUTINE == 0x42d750
struct Rect
{
    int l, t, r, b;
};
class Resource32;
class Window
{
  public:
    virtual void v0();
    char pad[0x10];
    Rect bounds;
    void Size(int, int, int);
};
class Dialog : public Window
{
  public:
    Dialog(int, Resource32 *, Window *);
    virtual ~Dialog();
    void Customize(void *, int, void *, int, int, int, int, int, int);
    void MakeNonMoveable();
};
struct DialogWindows
{
    char pad[4];
    Window *root;
};
extern "C" DialogWindows *dialogWindows;
inline void Field()
{
    return;
}
class OptionsPanel : public Dialog
{
  public:
    OptionsPanel();
};
OptionsPanel::OptionsPanel() : Dialog(0x3ed, 0, 0)
{
    struct
    {
        Window *w;
        Rect box;
    } f;
    Field();
    f.w = dialogWindows->root;
    f.box = f.w->bounds;
    Field();
    Field();
    Field();
    Size(f.box.r, f.box.b, 1);
    MakeNonMoveable();
    Customize(0, 1, 0, 8, 16, 0, 130, 490, -1);
    return;
}
#endif
