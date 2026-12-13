#pragma pack(1)
#if RETAIL_ROUTINE == 0x495f00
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
    void BorderWidth(int);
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
class FullDialog : public Dialog
{
  public:
    FullDialog();
};
FullDialog::FullDialog() : Dialog(0x3ef, 0, 0)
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
    Customize(0, 1, 0, -1, -1, -1, 1, -1, -1);
    BorderWidth(1);
    return;
}
#endif
