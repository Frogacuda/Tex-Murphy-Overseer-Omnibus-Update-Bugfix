#pragma pack(1)
#if RETAIL_ROUTINE == 0x41eb7e
struct HoverMap
{
    int Query(int, int);
};
struct CursorImage;
struct CursorManager
{
    void SetImage(CursorImage *);
    void SetCursor(int);
};
extern "C" HoverMap *hoverMap;
extern "C" CursorManager *cursorManager;
struct InteractionScript
{
    char pad[2];
    unsigned char enabled;
    char gap[2];
    unsigned short cursor;
    void Enable(unsigned char mode)
    {
        enabled = mode;
    }
    int Probe(int);
    int HasCursor()
    {
        return cursor;
    }
    int Query(int id)
    {
        Enable(1);
        int hit = Probe(id);
        Enable(0);
        if (hit)
            return HasCursor();
        return 0;
    }
};
extern "C" InteractionScript *hoverScript;
struct HoverWindow
{
    char pad[0xa0];
    CursorImage *image;
    int last;
    void Move(int, int, int);
};
void HoverWindow::Move(int x, int y, int force)
{
    int id = hoverMap->Query(x, y);
    if (last != id || force)
    {
        last = id;
        if (id >= 0 && hoverScript->Query(id))
        {
            cursorManager->SetImage(image);
        }
        else
        {
            cursorManager->SetCursor(5);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x490359
struct PenPosition
{
    int x, y;
};
struct PenSurface
{
    char prefix[76];
    int px, py;
    char gap[20];
    unsigned field;
    static void SetFont(PenSurface *&canvas, unsigned &font)
    {
        unsigned value = font;
        canvas->field = value;
    }
    static void GetPenInto(PenSurface *&canvas, PenPosition &prev)
    {
        PenPosition captured;
        captured.y = canvas->py;
        captured.x = canvas->px;
        prev.x = captured.x;
        prev.y = captured.y;
    }
    static PenPosition MovePen(PenSurface *&canvas, int x, int y)
    {
        PenPosition previous;
        GetPenInto(canvas, previous);
        canvas->px = x;
        canvas->py = y;
        return previous;
    }
};
static inline void finishInlineOperation()
{
    return;
}
struct Frame490359
{

    unsigned local84;
    unsigned local80;
    unsigned char tail[76];
};
struct Target00490359_004D35AA
{
    unsigned fn00490359_004D35AA(unsigned, unsigned, unsigned);
};
struct Target00490359_004ADEEC
{
    unsigned fn00490359_004ADEEC(unsigned);
};
struct Dispatch00490359Slot10Args4
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual unsigned invoke(unsigned, unsigned, unsigned, unsigned);
};
struct Target00490359_004A12DB
{
    unsigned fn00490359_004A12DB(unsigned, unsigned);
};
struct Field00490359_301_unsigned
{
    char prefix[301];
    unsigned value;
};
struct Field00490359_104_unsigned
{
    char prefix[104];
    unsigned value;
};
struct Field00490359_485_unsigned
{
    char prefix[485];
    unsigned value;
};
struct Field00490359_80_unsigned
{
    char prefix[80];
    unsigned value;
};
struct Field00490359_76_unsigned
{
    char prefix[76];
    unsigned value;
};
struct Field00490359_481_unsigned
{
    char prefix[481];
    unsigned value;
};
extern "C" unsigned global00490359_0053321C;
struct RetailRecord00490359
{
    void operation00490359Void(unsigned arg1);
};
void RetailRecord00490359::operation00490359Void(unsigned arg1)
{
    Frame490359 frame;
    PenSurface::SetFont((PenSurface *&)arg1, ((Field00490359_301_unsigned *)(this))->value);
    ((Target00490359_004D35AA *)(global00490359_0053321C))->fn00490359_004D35AA(67, (unsigned)&(frame.local80), 80);
    ((Field00490359_485_unsigned *)(this))->value =
        (((Target00490359_004ADEEC *)(((Field00490359_301_unsigned *)(this))->value))
             ->fn00490359_004ADEEC((unsigned)&(frame.local80)) +
         10);
    ((Dispatch00490359Slot10Args4 *)(arg1))->invoke((unsigned)&(frame.local84), 160, 0, 0);
    PenSurface::MovePen((PenSurface *&)arg1, 0, 320);
    ((Target00490359_004A12DB *)(arg1))->fn00490359_004A12DB((unsigned)&(frame.local80), 0);
    ((Target00490359_004D35AA *)(global00490359_0053321C))->fn00490359_004D35AA(68, (unsigned)&(frame.local80), 80);
    ((Field00490359_481_unsigned *)(this))->value =
        (((Target00490359_004ADEEC *)(((Field00490359_301_unsigned *)(this))->value))
             ->fn00490359_004ADEEC((unsigned)&(frame.local80)) +
         10);
    PenSurface::MovePen((PenSurface *&)arg1, 0, 350);
    ((Target00490359_004A12DB *)(arg1))->fn00490359_004A12DB((unsigned)&(frame.local80), 0);
}

#endif

#if RETAIL_ROUTINE == 0x4b11f9
struct AreaRect
{
    int left, top, right, bottom;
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
    AreaRect(int x1, int y1, int x2, int y2, int normalize)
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
            if ((0 + y2) > y1)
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
    AreaRect Union(AreaRect);
};
AreaRect AreaRect::Union(AreaRect other)
{
    struct
    {
        int x1, y1, x2, y2;
    } bounds0;
    bounds0.x1 = other.Left();
    bounds0.x2 = other.Right();
    bounds0.y1 = other.Top();
    bounds0.y2 = other.Bottom();
    if (left < bounds0.x1)
        bounds0.x1 = left;
    if (right > bounds0.x2)
        bounds0.x2 = right;
    if (top < bounds0.y1)
        bounds0.y1 = top;
    if (bottom > bounds0.y2)
        bounds0.y2 = bottom;
    return AreaRect(bounds0.x1, bounds0.y1, bounds0.x2, bounds0.y2, 1);
}
#endif

#if RETAIL_ROUTINE == 0x4a4e88
static inline void finishInlineOperation()
{
    return;
}
struct Frame4a4e88
{
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
struct Field004a4e88_68_unsigned
{
    char prefix[68];
    unsigned value;
};
struct Field004a4e88_16_unsigned
{
    char prefix[16];
    unsigned value;
};
struct Field004a4e88_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field004a4e88_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct RetailRecord004a4e88
{
    unsigned fn004a4e88_004A506A(unsigned, unsigned);
    unsigned operation004a4e88Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004a4e88::operation004a4e88Result(unsigned arg1, unsigned arg2)
{
    Frame4a4e88 frame;
    if (((Field004a4e88_68_unsigned *)(this))->value == 0)
    {
        return (unsigned)(0);
    }
    frame.local8 = ((int)(((Field004a4e88_16_unsigned *)(this))->value + 7) >> 3);
    frame.local32 = ((Field004a4e88_68_unsigned *)(this))->value;
    if ((int)arg2 < (int)0)
    {
        frame.local4 = ((((Field004a4e88_12_unsigned *)(this))->value + 1) * frame.local8);
        frame.local12 =
            ((((((Field004a4e88_8_unsigned *)(this))->value - 1) * ((Field004a4e88_12_unsigned *)(this))->value) *
              frame.local8) +
             arg1);
        frame.local20 = ((Field004a4e88_12_unsigned *)(this))->value;
        for (; frame.local20 != 0; --frame.local20)
        {
            frame.local16 = frame.local12;
            frame.local24 = ((Field004a4e88_8_unsigned *)(this))->value;
            for (; frame.local24 != 0; --frame.local24)
            {
                frame.local28 = 0;
                for (; (int)frame.local28 < (int)frame.local8; ++frame.local28)
                {
                    *(unsigned char *)(frame.local16) = (unsigned char)(*(unsigned char *)(frame.local32));
                    ++frame.local32;
                    ++frame.local16;
                }
                frame.local16 -= -((-frame.local4));
            }
            frame.local12 += frame.local8;
        }
    }
    else
    {
        frame.local4 = ((((Field004a4e88_12_unsigned *)(this))->value - 1) * frame.local8);
        frame.local12 = (frame.local4 + arg1);
        frame.local20 = ((Field004a4e88_12_unsigned *)(this))->value;
        for (; frame.local20 != 0; --frame.local20)
        {
            frame.local16 = frame.local12;
            frame.local24 = ((Field004a4e88_8_unsigned *)(this))->value;
            for (; frame.local24 != 0; --frame.local24)
            {
                frame.local28 = 0;
                for (; (int)frame.local28 < (int)frame.local8; ++frame.local28)
                {
                    *(unsigned char *)(frame.local16) = (unsigned char)(*(unsigned char *)(frame.local32));
                    ++frame.local32;
                    ++frame.local16;
                }
                frame.local16 += frame.local4;
            }
            frame.local12 -= -((-frame.local8));
        }
    }
    memcpy(
        (void *)(((Field004a4e88_68_unsigned *)(this))->value), (const void *)(arg1),
        ((((Field004a4e88_8_unsigned *)(this))->value * ((Field004a4e88_12_unsigned *)(this))->value) * frame.local8));
    fn004a4e88_004A506A(((Field004a4e88_12_unsigned *)(this))->value, ((Field004a4e88_8_unsigned *)(this))->value);
    finishInlineOperation();
    return (unsigned)(arg2);
}

#endif

#if RETAIL_ROUTINE == 0x408c37
struct ModeWindow408c37
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void Refresh(int);
    char pad[8];
    int state;
    char gap[128];
    int mode;
    char gap2[116];
    int marker;
    void SetMarker(int value)
    {
        marker = value;
        return;
    }
    int State()
    {
        return state;
    }
    void SetState(const int &v)
    {
        state = v;
        return;
    }
    int Alternate()
    {
        return mode == 6;
    }
    void SetAlternate(int enable)
    {
        if (enable)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else
        {
            if (mode == 6)
            {
                mode = 5;
                return;
            }
        }
    }
    void Suspend(int);
    void Resume(int, int);
    void Perform();
};
struct WindowRoot
{
    char pad[4];
    ModeWindow408c37 *window;
    ModeWindow408c37 *Window()
    {
        return window;
    }
};
struct GameScene
{
    char pad[192];
    ModeWindow408c37 *window;
    void Refresh();
};
extern "C" WindowRoot *modeManager;
extern "C" GameScene *modeScene;
extern "C" unsigned char optionVisible;
extern "C" int ModalAction408c37();
extern "C" void EnterModal();
extern "C" void LeaveModal();
extern "C" void SetInput(int);
inline void Done()
{
    return;
}
void ModeWindow408c37::Perform()
{
    int alternate, saved;
    saved = State();
    alternate = Alternate();
    SetAlternate(0);
    Suspend(1);
    if (ModalAction408c37())
    {
        Done();
    }
    else if (alternate)
    {
        SetState(saved);
        Resume(1, 1);
        SetAlternate(1);
    }
    SetInput(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4088dc
struct ModeWindow4088dc
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void Refresh(int);
    char pad[8];
    int state;
    char gap[128];
    int mode;
    char gap2[116];
    int marker;
    void SetMarker(int value)
    {
        marker = value;
        return;
    }
    int State()
    {
        return state;
    }
    void SetState(const int &v)
    {
        state = v;
        return;
    }
    int Alternate()
    {
        return mode == 6;
    }
    void SetAlternate(int enable)
    {
        if (enable)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else
        {
            if (mode == 6)
            {
                mode = 5;
                return;
            }
        }
    }
    void Suspend(int);
    void Resume(int, int);
    void Perform();
};
struct WindowRoot
{
    char pad[4];
    ModeWindow4088dc *window;
    ModeWindow4088dc *Window()
    {
        return window;
    }
};
struct GameScene
{
    char pad[192];
    ModeWindow4088dc *window;
    void Refresh();
};
extern "C" WindowRoot *modeManager;
extern "C" GameScene *modeScene;
extern "C" unsigned char optionVisible;
extern "C" int ModalAction4088dc();
extern "C" void EnterModal();
extern "C" void LeaveModal();
extern "C" void SetInput(int);
inline void Done()
{
    return;
}
void ModeWindow4088dc::Perform()
{
    int alternate, saved;
    saved = State();
    alternate = Alternate();
    SetAlternate(0);
    Suspend(1);
    if (ModalAction4088dc())
    {
        modeScene->window->SetMarker(0);
        modeScene->Refresh();
    }
    else if (alternate)
    {
        SetState(saved);
        Resume(1, 1);
        SetAlternate(1);
    }
    SetInput(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x408a3e
struct ModeWindow408a3e
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void Refresh(int);
    char pad[8];
    int state;
    char gap[128];
    int mode;
    char gap2[116];
    int marker;
    void SetMarker(int value)
    {
        marker = value;
        return;
    }
    int State()
    {
        return state;
    }
    void SetState(const int &v)
    {
        state = v;
        return;
    }
    int Alternate()
    {
        return mode == 6;
    }
    void SetAlternate(int enable)
    {
        if (enable)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else
        {
            if (mode == 6)
            {
                mode = 5;
                return;
            }
        }
    }
    void First(int);
    void Second(int);
    void Suspend(int);
    void Resume(int, int);
    void Perform();
};
struct WindowRoot
{
    char pad[4];
    ModeWindow408a3e *window;
    ModeWindow408a3e *Window()
    {
        return window;
    }
};
struct GameScene
{
    char pad[192];
    ModeWindow408a3e *window;
    void Refresh();
};
extern "C" WindowRoot *modeManager;
extern "C" GameScene *modeScene;
extern "C" unsigned char optionVisible;
extern "C" int ModalAction408a3e();
extern "C" void EnterModal();
extern "C" void LeaveModal();
extern "C" void SetInput(int);
inline void Done()
{
    return;
}
void ModeWindow408a3e::Perform()
{
    int alternate, saved;
    saved = State();
    alternate = Alternate();
    SetAlternate(0);
    Suspend(1);
    if (ModalAction408a3e())
    {
        modeScene->window->SetMarker(0);
        modeScene->window->SetAlternate(0);
        modeScene->window->First(0);
        modeScene->window->Suspend(0);
        modeScene->window->Second(0);
        modeScene->Refresh();
    }
    else if (alternate)
    {
        SetState(saved);
        Resume(1, 1);
        SetAlternate(1);
    }
    SetInput(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x408d73
struct ModeWindow408d73
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void Refresh(int);
    char pad[8];
    int state;
    char gap[128];
    int mode;
    char gap2[116];
    int marker;
    void SetMarker(int value)
    {
        marker = value;
        return;
    }
    int State()
    {
        return state;
    }
    void SetState(const int &v)
    {
        state = v;
        return;
    }
    int Alternate()
    {
        return mode == 6;
    }
    void SetAlternate(int enable)
    {
        if (enable)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else
        {
            if (mode == 6)
            {
                mode = 5;
                return;
            }
        }
    }
    void Suspend(int);
    void Resume(int, int);
    void Perform();
};
struct WindowRoot
{
    char pad[4];
    ModeWindow408d73 *window;
    ModeWindow408d73 *Window()
    {
        return window;
    }
};
struct GameScene
{
    char pad[192];
    ModeWindow408d73 *window;
    void Refresh();
};
extern "C" WindowRoot *modeManager;
extern "C" GameScene *modeScene;
extern "C" unsigned char optionVisible;
extern "C" int ModalAction408d73();
extern "C" void EnterModal();
extern "C" void LeaveModal();
extern "C" void SetInput(int);
inline void Done()
{
    return;
}
void ModeWindow408d73::Perform()
{
    int alternate, saved;
    saved = State();
    alternate = Alternate();
    SetAlternate(0);
    Suspend(1);
    EnterModal();
    ModalAction408d73();
    LeaveModal();
    Refresh(1);
    if (alternate)
    {
        SetState(saved);
        modeManager->Window()->Refresh(1);
        Resume(1, 1);
        SetAlternate(1);
    }
    SetInput(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x408ed7
struct ModeWindow408ed7
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void Refresh(int);
    char pad[8];
    int state;
    char gap[128];
    int mode;
    char gap2[116];
    int marker;
    void SetMarker(int value)
    {
        marker = value;
        return;
    }
    int State()
    {
        return state;
    }
    void SetState(const int &v)
    {
        state = v;
        return;
    }
    int Alternate()
    {
        return mode == 6;
    }
    void SetAlternate(int enable)
    {
        if (enable)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else
        {
            if (mode == 6)
            {
                mode = 5;
                return;
            }
        }
    }
    void Suspend(int);
    void Resume(int, int);
    void Perform();
};
struct WindowRoot
{
    char pad[4];
    ModeWindow408ed7 *window;
    ModeWindow408ed7 *Window()
    {
        return window;
    }
};
struct GameScene
{
    char pad[192];
    ModeWindow408ed7 *window;
    void Refresh();
};
extern "C" WindowRoot *modeManager;
extern "C" GameScene *modeScene;
extern "C" unsigned char optionVisible;
extern "C" int ModalAction408ed7();
extern "C" void EnterModal();
extern "C" void LeaveModal();
extern "C" void SetInput(int);
inline int Visible()
{
    return optionVisible;
}
inline void Done()
{
    return;
}
void ModeWindow408ed7::Perform()
{
    if (Visible())
    {
        Done();
        EnterModal();
        Suspend(1);
        ModalAction408ed7();
        Refresh(1);
        if (Alternate())
        {
            Resume(1, 1);
            modeManager->Window()->Refresh(1);
        }
        LeaveModal();
    }
    SetInput(0);
    return;
}
#endif
