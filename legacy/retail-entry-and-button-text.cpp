#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c8e39
extern "C"
{
    int isdigit(int);
    int isalpha(int);
    void *MoveCharacters(void *, const void *, unsigned);
}
class Entry;
class EntryParent
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Notify(Entry *, int);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Key(int);
};
class Entry
{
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
    virtual void OnChar(int);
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
    virtual void Redraw();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual char *Text();
    char data[40];
    unsigned flags;
    EntryParent *parent;
    char gap[0x54];
    int capacity, cursor, selection, unused, length;
    EntryParent *Parent()
    {
        return parent;
    }
    int ClearSelection();
    void MakeCursorVisible();
    void UpdateWorkCanvas();
};
void Entry::OnChar(int key)
{
    if (flags & 0x200000)
        return;
    if (key < 32 || key > 255)
    {
        Parent()->Key(key);
        return;
    }
    if (flags & 0x40000)
    {
        if (!isdigit(key) && key != 32)
            return;
    }
    else if (flags & 0x20000)
    {
        if (!isalpha(key) && key != 32)
            return;
    }
    else if (flags & 0x80000)
    {
        if (!isalpha(key) && !isdigit(key) && key != 32)
            return;
    }
    if ((flags & 0x400000) && key == 32)
        return;
    struct
    {
        int cleared;
        char *text;
    } f;
    f.text = Text();
    f.cleared = ClearSelection();
    if (capacity <= length)
        return;
    if (length > cursor)
        MoveCharacters(f.text + cursor + 1, f.text + cursor, length - cursor);
    f.text[cursor] = (char)key;
    ++cursor;
    selection = cursor;
    ++length;
    f.text[length] = 0;
    Parent()->Notify(this, 601);
    MakeCursorVisible();
    UpdateWorkCanvas();
    Redraw();
    Parent()->Notify(this, 600);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4c79ae
struct Color24
{
    unsigned char r, g, b;
};
struct Shade
{
    unsigned value;
};
struct Point
{
    int x, y;
};
struct FontInfo
{
    char gap[9];
    unsigned char height;
};
struct FontAA
{
    FontInfo *data;
    unsigned Width(char *);
    unsigned Height()
    {
        return data->height;
    }
};
struct BitmapFont
{
    char gap[19];
    short height;
    int Width(char *);
};
struct ButtonSurface
{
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
    virtual Shade SetColor(Color24);
    char fields[4];
    int width, height, depth;
    char pad[0x38];
    int px, py;
    char space[16];
    BitmapFont *bitmap;
    FontAA *aa;
    int Width()
    {
        return width;
    }
    int Height()
    {
        return height;
    }
    int Depth()
    {
        return depth;
    }
    FontAA *Antialias()
    {
        return aa;
    }
    BitmapFont *Bitmap()
    {
        return bitmap;
    }
    void Draw(char *, int);
    void DrawAt(int, int, char *);
    static void GetPen(ButtonSurface *&s, Point &out)
    {
        Point prev;
        prev.y = s->py;
        prev.x = s->px;
        out.x = prev.x;
        out.y = prev.y;
    }
    void ReadPen(Point &out)
    {
        Point prev;
        prev.y = py;
        prev.x = px;
        out.x = prev.x;
        out.y = prev.y;
    }
    Point Move(int x, int y)
    {
        Point old;
        ReadPen(old);
        px = x;
        py = y;
        return old;
    }
};
class Button
{
    char pre[0x8c];
    ButtonSurface *graphic;
    char gap[0x37];
    int frames;

  public:
    void PrintBtnText(char *, Color24 &, int, int);
};
void Button::PrintBtnText(char *text, Color24 &color, int dx, int dy)
{
    struct
    {
        int height;
        BitmapFont *bitmap;
        FontAA *aa;
        int i, y, x;
    } f;
    if (!graphic || !frames)
        return;
    f.height = graphic->Height() / frames;
    graphic->SetColor(color);
    f.aa = graphic->Antialias();
    if (f.aa && graphic->Depth() >= 15)
    {
        f.x = (graphic->Width() - f.aa->Width(text)) / 2;
        f.y = (f.height - f.aa->Height()) / 2 + (frames - 1) * f.height;
        for (f.i = frames; f.i; --f.i)
        {
            graphic->Move(f.x, f.y);
            graphic->Draw(text, 0);
            f.x += dx;
            f.y += (0 - f.height) + dy;
        }
    }
    else
    {
        f.bitmap = graphic->Bitmap();
        if (f.bitmap)
        {
            f.x = (graphic->Width() - f.bitmap->Width(text)) / 2;
            f.y = (f.height - f.bitmap->height) / 2 + (frames - 1) * f.height;
            for (f.i = frames; f.i; --f.i)
            {
                graphic->DrawAt(f.x, f.y, text);
                f.x += dx;
                f.y += (0 - f.height) + dy;
            }
        }
    }
    return;
}
#endif
