#pragma pack(1)
#if RETAIL_ROUTINE == 0x4a1163
struct Box
{
    int left, top, right, bottom;
    Box(int x1, int y1, int x2, int y2, int normalize)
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
            if (y1 < y2)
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
};
struct BitmapFont
{
    char hdr[0x13];
    short height;
    char pitch[3];
    unsigned short offsets[256];
    unsigned char widths[256];
    char unknown;
    void *color, *mask;
};
extern "C" int fontInk;
inline void EndField()
{
    return;
}
struct TextSurface
{
    char pre[76];
    int x, y;
    char gap[16];
    BitmapFont *font;
    char rest[40];
    int ink;
    void BlitMask(int, int, void *, Box);
    void Draw(char *);
};
void TextSurface::Draw(char *text)
{
    if (!font)
        return;
    int color = ink;
    EndField();
    fontInk = color;
    for (; *text; ++text)
    {
        Box rect(font->offsets[*text], 0, (font->offsets[*text] * 1) + font->widths[*text] - 1, font->height - 1, 1);
        BlitMask(x, y, font->mask, rect);
        x += font->widths[*text];
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4d9b09
struct ComboRect
{
    int left, top, right, bottom;
    int Left()
    {
        return left;
    }
    int Top()
    {
        return top;
    }
    int Right()
    {
        return right;
    }
    int Bottom()
    {
        return bottom;
    }
};
struct ComboFontInfo
{
    char data[9];
    unsigned char height;
};
struct ComboFont
{
    ComboFontInfo *info;
    int Height()
    {
        return info->height;
    }
};
class Canvas
{
  public:
    char prefix[0x68];
    ComboFont *font;
    ComboFont *Font()
    {
        return font;
    }
};
class ComboBox;
struct ComboManager
{
    char data[28];
    Canvas *surface;
    Canvas *Surface()
    {
        return surface;
    }
    Canvas *Begin(ComboBox *);
    void End();
};
extern "C" ComboManager *cursorMgr;
inline void EndField()
{
    return;
}
class ComboBox
{
    char hd[16];
    ComboRect bounds;
    char reserved[0x60];
    ComboRect button, selection;

  public:
    int Visible();
    void DrawButton(Canvas *, int);
    void DrawSelection(Canvas *);
    virtual void Paint();
};
void ComboBox::Paint()
{
    struct
    {
        int selectionLeft, selectionRight, selectionTop, selectionBottom, buttonTop, buttonBottom, buttonLeft,
            buttonRight, height;
        Canvas *surface;
        ComboRect original;
    } f;
    if (!Visible())
        return;
    f.height = cursorMgr->Surface()->Font()->Height() + 4;
    EndField();
    EndField();
    f.selectionLeft = bounds.left;
    selection.left = f.selectionLeft;
    EndField();
    EndField();
    f.selectionRight = bounds.Right() - f.height - 2;
    selection.right = f.selectionRight;
    EndField();
    EndField();
    EndField();
    f.selectionTop = bounds.top;
    selection.top = f.selectionTop;
    EndField();
    EndField();
    f.selectionBottom = bounds.Top() + cursorMgr->Surface()->Font()->Height() + 2;
    selection.bottom = f.selectionBottom;
    EndField();
    EndField();
    EndField();
    f.buttonTop = bounds.top;
    button.top = f.buttonTop;
    EndField();
    EndField();
    f.buttonBottom = bounds.Bottom() - 1;
    button.bottom = f.buttonBottom;
    EndField();
    EndField();
    f.buttonLeft = bounds.Right() - f.height + 1;
    button.left = f.buttonLeft;
    EndField();
    EndField();
    EndField();
    f.buttonRight = bounds.right;
    button.right = f.buttonRight;
    EndField();
    f.original = bounds;
    EndField();
    f.surface = cursorMgr->Begin(this);
    DrawButton(f.surface, 1);
    DrawSelection(f.surface);
    cursorMgr->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4b90da
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
inline void ReadField()
{
    return;
}
class Window
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void Cancel();
    virtual void Help();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();

  public:
    virtual void OnChar(int);

  private:
    virtual void slot11();
    virtual void slot12();
    virtual void Activate();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void Focus();
    char data[0x28];
    unsigned flags;
    Window *parent, *child, *previous, *next;
    Window *Parent()
    {
        return parent;
    }
    int Enabled()
    {
        return (flags & 8) ? 0 : 1;
    }
    unsigned char GetHotKey();
    int IsVisible();
    void NextFocus();
    void PrevFocus();
};
void Window::OnChar(int key)
{
    struct
    {
        Window *current, *first, *following;
        int direct;
    } f;
    if (key >= 49 && key <= 56)
    {
    }
    if (key == 57)
        key = 57;
    if (key == 48)
        key = 48;
    if (key >= 65 && key <= 90)
        key += 32;
    if ((key >= 97 && key <= 122) || (key >= 48 && key <= 57))
    {
        ReadField();
        f.current = child;
        f.first = f.current;
        while (f.current)
        {
            if (f.current->Enabled() && f.current->GetHotKey() == key)
            {
                f.direct = 1;
                while (f.current)
                {
                    if ((f.current->flags & 0x400) && IsVisible() && !(f.current->flags & 8) && !(f.current->flags & 2))
                    {
                        f.current->Focus();
                        if (f.direct)
                            f.current->Activate();
                        return;
                    }
                    f.direct = 0;
                    ReadField();
                    f.current = f.current->next;
                }
                break;
            }
            ReadField();
            f.following = f.current->next;
            f.current = f.following;
        }
        return;
    }
    switch (key)
    {
    case 112:
        Help();
        return;
    case 9:
        if (GetAsyncKeyState(16) & 0x8000)
            PrevFocus();
        else
            NextFocus();
        return;
    case 32:
        break;
    case 27:
        Cancel();
        break;
    default:
        if (Parent())
            Parent()->OnChar(key);
        break;
    }
    return;
}
#endif
