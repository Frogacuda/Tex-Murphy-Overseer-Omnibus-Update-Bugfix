#pragma pack(1)
#if RETAIL_ROUTINE == 0x433ada
inline void Field()
{
    return;
}
extern "C" int abs(int);
extern "C" int snapEnabled;
struct Marker
{
    char pad[8];
    int x, y;
    char mid[8];
    int targetX, targetY;
    char index;
    unsigned char kind;
    char spare[3];
    unsigned char flags;
};
struct SnapPanel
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
    virtual void Move(int, int);
    virtual void hook0();
    virtual void hook1();
    virtual void hook2();
    virtual void hook3();
    virtual void hook4();
    virtual void hook5();
    virtual void hook6();
    virtual void hook7();
    virtual void hook8();
    virtual void hook9();
    virtual void hook10();
    virtual void hook11();
    virtual void hook12();
    virtual void hook13();
    virtual void hook14();
    virtual void hook15();
    virtual void hook16();
    virtual void hook17();
    virtual void hook18();
    virtual void hook19();
    virtual void hook20();
    virtual void hook21();
    virtual void hook22();
    virtual void hook23();
    virtual void hook24();
    virtual void hook25();
    virtual void hook26();
    virtual void hook27();
    virtual void hook28();
    virtual void hook29();
    virtual void hook30();
    virtual void hook31();
    virtual void Update(Marker *);
    char pad[265];
    int x, y, tolerance;
    char mid[1067];
    Marker *active;
    int DeltaX()
    {
        return active->targetX - active->x;
    }
    int DeltaY()
    {
        return active->targetY - active->y;
    }
    void Accept(Marker *);
    void Check();
    void Place();
    void Locate(Marker *, int *, int *);
};
void SnapPanel::Place()
{
    struct
    {
        int dy, dx, ay, ax;
    } f;
    if (!active)
        return;
    if (active->flags & 2)
        Update(active);
    if (!active->kind || (active->flags & 4))
    {
        Locate(active, &f.ax, &f.ay);
        f.dx = active->targetX - f.ax;
        f.dy = active->targetY - f.ay;
        if ((tolerance * 1) >= abs(f.dx) && (tolerance * 1) >= abs(f.dy))
            Move(x + f.dx, y + f.dy);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4717f8
struct Point
{
    int x, y;
    Point(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct Canvas
{
    char pad[76];
    int x, y;
    Point Move(int nx, int ny)
    {
        Point old(x, y);
        x = nx;
        y = ny;
        return old;
    }
};
struct Face
{
    char pad[9];
    unsigned char size;
};
struct Font
{
    Face *face;
    unsigned Size()
    {
        return face->size;
    }
    void Draw(Canvas *, char *, int);
    int Width(char *);
};
struct SlantedText
{
    char pad[236];
    Font *font;
    char more[64];
    int tracking;
    void Draw(Canvas *, int, int, char *);
};
void SlantedText::Draw(Canvas *s, int x, int y, char *text)
{
    struct
    {
        int startX;
        union {
            int advance;
            unsigned accumulated;
        };
        int spacing;
        char letter[4];
        int startY;
    } f;
    f.spacing = tracking + font->Size() / 3;
    f.advance = 0;
    f.startX = x;
    f.startY = y;
    f.letter[1] = 0;
    do
    {
        f.letter[0] = *text;
        s->Move(x, y);
        font->Draw(s, f.letter, 0);
        f.advance = (font->Width(f.letter) - f.spacing) + f.accumulated;
        ++text;
        x = (f.startX * 1) + f.advance;
        y = (f.startY * 1) - f.advance * 18 / 100;
    } while (*text);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48cd43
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
    return FrameBox(area.left + *(&d.x + 0), area.top + *(&d.y + 0), *(&area.right + 0) + d.x,
                    area.bottom + *(&d.y + 0), 1);
}
struct Canvas
{
    void Blit(int, int, Canvas *, int, int, int, int);
};
struct Sprite
{
    int id, x, y;
    char pad[40];
    FrameBox frame;
};
struct ChartView
{
    char pad[257];
    Canvas *art, *output;
    void BlitSprite(Sprite *);
};
void ChartView::BlitSprite(Sprite *s)
{
    ShiftPoint screen(s->x, s->y);
    FrameBox Rect = MoveRect(s->frame, screen);
    output->Blit(s->x, s->y, art, Rect.left, Rect.top, Rect.right, Rect.bottom);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x461604
extern "C"
{
    extern void *dialogInstance;
    extern char captionArgument[];
    __declspec(dllimport) int __stdcall GetWindowTextA(void *, char *, int);
    __declspec(dllimport) int __stdcall SetWindowTextA(void *, const char *);
    __declspec(dllimport) int __stdcall LoadStringA(void *, unsigned, char *, int);
    __declspec(dllimport) unsigned __stdcall GetDlgItemTextA(void *, int, char *, int);
    __declspec(dllimport) int __stdcall SetDlgItemTextA(void *, int, const char *);
    __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
    void FormatDialogLabels(void *w)
    {
        struct
        {
            char text[256], format[256], label[256];
        } f;
        GetWindowTextA(w, f.format, 256);
        wsprintfA(f.text, f.format, captionArgument);
        SetWindowTextA(w, f.text);
        LoadStringA(dialogInstance, 0x3e93, f.label, 256);
        GetDlgItemTextA(w, 2757, f.format, 256);
        wsprintfA(f.text, f.format, f.label);
        SetDlgItemTextA(w, 2757, f.text);
        GetDlgItemTextA(w, 2758, f.format, 256);
        wsprintfA(f.text, f.format, f.label);
        SetDlgItemTextA(w, 2758, f.text);
        return;
    }
}
#endif
