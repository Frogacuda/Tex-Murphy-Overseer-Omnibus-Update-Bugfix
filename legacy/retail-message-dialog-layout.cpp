#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e003b
inline void Field()
{
    return;
}
class Window
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void Move(int, int);
    virtual void Size(int, int, int);
    virtual void v49();
    virtual void SetText(char *, int);
    char prefix[0x10];
    int l, t, r, b;
    char gap[8];
    unsigned flags;
};
class Dialog : public Window
{
  public:
    Window *GetDlgItem(int);
};
class StaticText : public Window
{
  public:
    int GetFullTextHeight(int);
};
struct FontData
{
    char fields[9];
    unsigned char height;
};
struct Font
{
    FontData *data;
};
struct Surface
{
    char pad[0x68];
    Font *font;
};
class WinMan
{
  public:
    char pad[0x1c];
    Surface *screen;
    void SetTimer(int, int, Window *);
};
extern "C"
{
    extern WinMan *graphicsWinMan;
    int scrollMagnitude(int);
}
class MsgBox : public Dialog
{
    char pad[0xd1];
    char *message, *title;
    char gap[8];
    int timeout;

  public:
    virtual void Init();
};
void MsgBox::Init()
{
    struct
    {
        unsigned style;
        int y, x, delta, height;
        Window *item;
    } f;
    f.item = GetDlgItem(65535);
    if (f.item)
    {
        if (title)
            SetText(title, 0);
        if (message)
            f.item->SetText(message, 0);
        f.height = ((StaticText *)f.item)->GetFullTextHeight(-1);
        Field();
        Field();
        Field();
        if (f.height - 1 > (int)graphicsWinMan->screen->font->data->height)
        {
            Field();
            f.style = f.item->flags | 16;
            f.item->flags = f.style;
            Field();
        }
        Field();
        Field();
        if ((scrollMagnitude(f.item->b - f.item->t) + 1) < f.height)
        {
            Field();
            Field();
            f.delta = f.height - (scrollMagnitude(f.item->b - f.item->t) + 1);
            Field();
            Field();
            Field();
            Field();
            f.item->Size(f.item->r, f.item->t + f.height, 1);
            Field();
            Field();
            Field();
            Field();
            Size(r, b + f.delta, 1);
            Field();
            Field();
            Field();
            Field();
            Move(l, t - f.delta / 2);
            f.item = GetDlgItem(1);
            if (f.item)
            {
                Field();
                f.x = f.item->l;
                Field();
                Field();
                f.y = f.item->t;
                Field();
                f.item->Move(f.x, f.y + f.delta);
            }
            f.item = GetDlgItem(6);
            if (f.item)
            {
                Field();
                f.x = f.item->l;
                Field();
                Field();
                f.y = f.item->t;
                Field();
                f.item->Move(f.x, f.y + f.delta);
            }
            f.item = GetDlgItem(7);
            if (f.item)
            {
                Field();
                f.x = f.item->l;
                Field();
                Field();
                f.y = f.item->t;
                Field();
                f.item->Move(f.x, f.y + f.delta);
            }
            f.item = GetDlgItem(2);
            if (f.item)
            {
                Field();
                f.x = f.item->l;
                Field();
                Field();
                f.y = f.item->t;
                Field();
                f.item->Move(f.x, f.y + f.delta);
            }
        }
    }
    if (timeout > 0)
        graphicsWinMan->SetTimer(1000, 0, this);
    return;
}
#endif
