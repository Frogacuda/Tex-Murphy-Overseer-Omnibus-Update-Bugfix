#pragma pack(1)
#if RETAIL_ROUTINE == 0x427f1f
struct Rectangle
{
    int left, top, right, bottom;
    int Contains(int x, int y)
    {
        return left <= x && x <= right && top <= y && y <= bottom;
    }
};
struct Choice
{
    int id;
    Rectangle box;
    char pad[12];
};
struct TimerManager
{
    void KillTimer(void *, int);
};
extern "C" TimerManager *selectorWinMan;
inline void Field()
{
    return;
}
struct SelectorPanel
{
    char pad[20];
    Rectangle rect;
    char gap[0x4db - 36];
    Choice choices[3];
    unsigned char running;
    void SelectRight(Choice *);
    void SelectLeft(Choice *);
    void Hover(int, int);
};
void SelectorPanel::Hover(int x, int y)
{
    struct
    {
        int i, y, x;
        Choice *item;
    } f;
    Field();
    Field();
    f.x = x - rect.left;
    Field();
    Field();
    f.y = y - rect.top;
    f.item = choices;
    for (f.i = 0; f.i < 3; f.i++)
    {
        if (f.item->box.Contains(f.x, f.y) != 0)
        {
            Field();
            if (f.x - f.item->box.left >= 70)
                SelectRight(f.item);
            else
                SelectLeft(f.item);
            break;
        }
        f.item++;
    }
    if (f.i < 3)
    {
        if (!running)
        {
        }
    }
    else if (running)
    {
        running = 0;
        selectorWinMan->KillTimer(this, 0);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4279dd
extern "C" int Magnitude(int);
struct ShiftPoint
{
    int x, y;
    ShiftPoint()
    {
        x = y = 0;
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
struct SelectorCanvas
{
    void Blit(int, int, SelectorCanvas *, int, int, int, int);
};
struct Choice
{
    SelectorCanvas *image;
    FrameBox box;
    int ax, ay, index;
};
extern "C" FrameBox selectorSourceBox;
inline void Field()
{
    return;
}
struct SelectorPanel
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
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void Invalidate(FrameBox);
    char gap[0xfd];
    SelectorCanvas *canvas;
    void Overlay(Choice *);
    void DrawChoice(Choice *);
};
void SelectorPanel::DrawChoice(Choice *c)
{
    ShiftPoint delta;
    int frame = c->index % 12;
    delta.x = (frame & 3) * 140;
    delta.y = (frame >> 2) * 139;
    Field();
    Field();
    FrameBox src = MoveRect(selectorSourceBox, delta);
    canvas->Blit(c->box.left, c->box.top, c->image, src.left, src.top, src.right, src.bottom);
    Invalidate(c->box);
    Overlay(c);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4275d9
extern "C" int Magnitude(int);
struct ShiftPoint
{
    int x, y;
    ShiftPoint()
    {
        x = y = 0;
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
    return FrameBox(area.left + *(&d.x + 0), *(&area.top + 0) + d.y, *(&area.right + 0) + d.x,
                    area.bottom + *(&d.y + 0), 1);
}
struct Font
{
    int TextWidth(char *);
};
struct Color
{
    unsigned value;
};
struct SelectorCanvas
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual Color MakeColor(int, int, int);
    char p[0x54];
    int mode;
    char p2[8];
    Font *font;
    int SetMode(int m)
    {
        int old = mode;
        mode = m;
        return old;
    }
    void SetFont(Font *f)
    {
        font = f;
        return;
    }
    void Fill(FrameBox);
    void Print(int, int, char *);
};
struct Choice
{
    SelectorCanvas *image;
    FrameBox box;
    ShiftPoint origin;
    int index;
};
extern "C" FrameBox selectorLabelBox;
struct SelectorPanel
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
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void Invalidate(FrameBox);
    char gap[0xfd];
    SelectorCanvas *canvas;
    char toFont[0x196 - 0x105];
    Font *font;
    char labelsGap[0x54c - 0x19a];
    char primary[10], alternate[10];
    void Overlay(Choice *);
    void DrawChoice(Choice *);
};
void SelectorPanel::Overlay(Choice *c)
{
    char *string;
    int length, xOffset;
    canvas->SetMode(1);
    canvas->MakeColor(0, 0, 0);
    canvas->Fill(MoveRect(selectorLabelBox, c->origin));
    if (c->index < 12)
        string = primary;
    else
        string = alternate;
    length = font->TextWidth(string);
    xOffset = (43 - length) / 2;
    canvas->SetFont(font);
    canvas->MakeColor(255, 87, 21);
    canvas->Print(c->origin.x + xOffset, c->origin.y, string);
    Invalidate(MoveRect(selectorLabelBox, c->origin));
    return;
}
#endif
