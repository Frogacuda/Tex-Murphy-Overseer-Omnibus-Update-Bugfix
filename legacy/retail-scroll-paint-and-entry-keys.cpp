#pragma pack(1)
#if RETAIL_ROUTINE == 0x4c90a7
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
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
    virtual void Down(int);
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
    virtual void OnKeyDown(int);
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
    int capacity, cursor, selection, unused, length, first;
    EntryParent *Parent()
    {
        return parent;
    }
    int ClearSelection();
    void MakeCursorVisible();
    void UpdateWorkCanvas();
    void DrawCursor();
    void BackSpace(int);
    void FlushCursorRight();
};
void Entry::OnKeyDown(int key)
{
    switch (key)
    {
    case 36:
        if (GetAsyncKeyState(16) & 0x8000)
            selection = 0;
        else
        {
            cursor = 0;
            selection = cursor;
        }
        first = 0;
        Parent()->Notify(this, 601);
        UpdateWorkCanvas();
        Redraw();
        Parent()->Notify(this, 600);
        DrawCursor();
        return;
    case 35:
        if (GetAsyncKeyState(16) & 0x8000)
            selection = length;
        else
        {
            cursor = length;
            selection = cursor;
        }
        MakeCursorVisible();
        Parent()->Notify(this, 601);
        UpdateWorkCanvas();
        Redraw();
        Parent()->Notify(this, 600);
        DrawCursor();
        return;
    case 37:
        if (GetAsyncKeyState(16) & 0x8000)
        {
            if (selection)
                --selection;
        }
        else
        {
            if (cursor != selection)
                cursor = (cursor < selection ? cursor : selection);
            else if (cursor)
                --cursor;
            selection = cursor;
        }
        MakeCursorVisible();
        UpdateWorkCanvas();
        Redraw();
        DrawCursor();
        return;
    case 39:
        if (GetAsyncKeyState(16) & 0x8000)
        {
            if (selection < length)
                ++selection;
        }
        else
        {
            if (cursor != selection)
                cursor = (cursor > selection ? cursor : selection);
            else if (cursor < length)
                ++cursor;
            selection = cursor;
        }
        MakeCursorVisible();
        UpdateWorkCanvas();
        Redraw();
        DrawCursor();
        return;
    case 46:
        if (!ClearSelection())
            BackSpace(cursor + 1);
        MakeCursorVisible();
        Parent()->Notify(this, 601);
        UpdateWorkCanvas();
        Redraw();
        Parent()->Notify(this, 600);
        DrawCursor();
        return;
    case 8:
        if (!ClearSelection())
            BackSpace(cursor);
        FlushCursorRight();
        MakeCursorVisible();
        Parent()->Notify(this, 601);
        UpdateWorkCanvas();
        Redraw();
        Parent()->Notify(this, 600);
        DrawCursor();
        return;
    }
    Parent()->Down(key);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4d76ed
struct Rect
{
    int l, t, r, b;
};
struct Shade
{
    unsigned value;
};
class Window
{
};
class Canvas
{
  public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual Shade Key(int, int, int);
    char pre[8];
    int height;
    char pad[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    char space[0x74];
    Shade key;
    void SetRasterMode(int, int);
    void Image(int, int, Canvas *);
    static void SetKey(Canvas *&s, Shade v)
    {
        s->key = v;
    }
    static int Enable(Canvas *&s)
    {
        int old = s->keyed;
        s->keyed = 1;
        s->SetRasterMode(s->mode, -1);
        return old;
    }
};
class WinMan
{
  public:
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C"
{
    extern WinMan *graphicsWinMan;
    int scrollMagnitude(int);
}
inline void FinishField()
{
    return;
}
class VScroll : public Window
{
    char pre[0x14];
    Rect frame;
    char pad[0x64];
    Canvas *track;
    char gap[4];
    Canvas *thumb;
    char before[4];
    Rect arrow;
    char between[0x18];
    int minimum, limit, position, drag, top, bottom, page, dragX, offset;
    void DrawUpArrow(Canvas *, int);
    void DrawDownArrow(Canvas *, int);
    void PaintGraphics();
    void GetFrame(Rect &out)
    {
        out = frame;
        return;
    }
};
void VScroll::PaintGraphics()
{
    struct
    {
        int travel;
        Canvas *s;
        int range, center;
        Rect box;
    } f;
    FinishField();
    FinishField();
    f.travel = track->height - thumb->height;
    GetFrame(f.box);
    f.s = graphicsWinMan->BeginPaint(this);
    f.range = limit - page - minimum;
    if (f.range <= 0)
        f.center = 0;
    else
    {
        FinishField();
        FinishField();
        FinishField();
        f.center = (position - minimum) * f.travel / (limit - page - minimum) + scrollMagnitude(arrow.r - arrow.l) +
                   thumb->height / 2 + f.box.t + offset + 1;
    }
    FinishField();
    top = f.center - thumb->height / 2;
    FinishField();
    bottom = thumb->height + top - 1;
    DrawUpArrow(f.s, 1);
    DrawDownArrow(f.s, 1);
    Canvas::SetKey(f.s, f.s->Key(252, 0, 252));
    Canvas::Enable(f.s);
    FinishField();
    FinishField();
    FinishField();
    f.s->Image(f.box.l, f.box.t + scrollMagnitude(arrow.r - arrow.l) + offset + 1, track);
    FinishField();
    f.s->Image(f.box.l, top, thumb);
    graphicsWinMan->EndPaint();
    return;
}
#endif
