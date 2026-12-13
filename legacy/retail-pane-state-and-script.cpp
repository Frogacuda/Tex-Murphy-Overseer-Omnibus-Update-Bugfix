#pragma pack(1)
#if RETAIL_ROUTINE == 0x40487e
struct CursorManager
{
    void SetCursor(int);
};
extern "C" CursorManager *cursorMgr;
struct ModalWindow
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
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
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
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void Start();
    virtual void Open(int);
    virtual void Finish();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void Focus();
    char data[0x8c];
    int mode;
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    void SetMode(int m)
    {
        mode = m;
        return;
    }
    void Capture(int);
    void Resume(int, int);
};
void ModalWindow::Resume(int focus, int activate)
{
    if (mode == 6)
        return;
    if (mode && !Modal())
    {
        Capture(0);
        cursorMgr->SetCursor(5);
        SetMode(4);
        Start();
        Open(activate);
        if (focus)
            Focus();
        Finish();
        SetMode(5);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40646a
struct ClipRectangle
{
    int l, t, r, b;
    int Left()
    {
        return l;
    }
    void SetLeft(int v)
    {
        l = v;
        return;
    }
    int Top()
    {
        return t;
    }
    void SetTop(int v)
    {
        t = v;
        return;
    }
    int Right()
    {
        return r;
    }
    void SetRight(int v)
    {
        r = v;
        return;
    }
    int Bottom()
    {
        return b;
    }
    void SetBottom(int v)
    {
        b = v;
        return;
    }
};
struct ClipSurface
{
    char gap[8];
    int w, h;
    int Width()
    {
        return w;
    }
    int Height()
    {
        return h;
    }
};
struct SlidingPane
{
    char front[0x84];
    ClipSurface *surface;
    char space[4];
    int flags;
    char skip[12];
    int distance;
    char reserved[32];
    ClipRectangle destination, source;
    void Place(int);
};
void SlidingPane::Place(int v)
{
    distance = v;
    destination = source;
    if (flags & 4)
    {
        destination.SetBottom(destination.Top() + v);
        destination.SetTop(destination.Bottom() - surface->Height());
    }
    else if (flags & 2)
    {
        destination.SetRight(destination.Left() + v);
        destination.SetLeft(destination.Right() - surface->Width());
    }
    else if (flags & 1)
    {
        destination.SetLeft(destination.Right() - v + 1);
        destination.SetRight(destination.Left() + surface->Width() - 1);
    }
    else
    {
        destination.SetTop(destination.Bottom() - v);
        destination.SetBottom(destination.Top() + surface->Height());
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4070c3
struct PaneRect
{
    int l, t, r, b;
    int Left()
    {
        return l;
    }
    int Top()
    {
        return t;
    }
    int Right()
    {
        return r;
    }
    int Bottom()
    {
        return b;
    }
};
struct PaneCanvas
{
    void *Capture(PaneRect);
};
struct PaneTimer;
struct PaneManager
{
    PaneCanvas *Begin(void *);
    void End();
    void SetTimer(int, int, PaneTimer *);
};
struct RightPane
{
    char fields[0x108];
    int visible;
    int Visible()
    {
        return visible;
    }
};
struct PaneGroup
{
    char data[0xc0];
    RightPane *right;
};
extern "C"
{
    extern PaneGroup *screenRoot;
    extern PaneManager *cursorMgr;
    extern unsigned char singlePanel;
}
inline int Single()
{
    return singlePanel;
}
struct PaneTimer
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
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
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
    virtual void Paint(int);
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
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void Move(int, int);
    virtual void Resize(int, int, int);
    char initial[8];
    int saved;
    void *image;
    char gap[0x7c];
    int mode;
    char pad[0x1c];
    PaneRect bounds, previous, region;
    int delay, step;
    void SetMode(int value)
    {
        mode = value;
        return;
    }
    void BeginTimer();
};
void PaneTimer::BeginTimer()
{
    if (mode != 3)
    {
        if (Single() || screenRoot->right->Visible())
        {
            PaneCanvas *c = cursorMgr->Begin(0);
            image = c->Capture(region);
            cursorMgr->End();
            saved = 1;
        }
        if (mode == 2)
        {
            Move(bounds.Left(), bounds.Top());
            Resize(bounds.Right(), bounds.Bottom(), 1);
        }
        SetMode(3);
        step = 4;
        cursorMgr->SetTimer(100, 0xa00, this);
        Paint(1);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x405fe8
struct PaneRect
{
    int l, t, r, b;
    int Left()
    {
        return l;
    }
    int Top()
    {
        return t;
    }
    int Right()
    {
        return r;
    }
    int Bottom()
    {
        return b;
    }
};
struct Backing
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual ~Backing();
};
struct Owner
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
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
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
    virtual void Restore();
};
struct CursorManager
{
    void SetCursor(int);
};
extern "C"
{
    extern CursorManager *cursorMgr;
    extern int redrawPanes;
}
struct FoldingPane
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
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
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
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void Move(int, int);
    virtual void Resize(int, int, int);
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void BeforeRestore();
    virtual void Close(int);
    virtual void Freeze();
    virtual void Done();
    virtual void slot62();
    virtual void slot63();
    virtual void BeforeClose();
    char hd[8];
    int saved;
    Backing *image;
    char pad[0x1c];
    Owner *owner;
    char gap[0x5c];
    int mode, dirty;
    char reserved[8];
    PaneRect base, old, alternate;
    int Alternate()
    {
        return mode == 6 ? 1 : 0;
    }
    int Dirty()
    {
        return dirty;
    }
    void SetMode(int m)
    {
        mode = m;
        return;
    }
    Owner *GetOwner()
    {
        return owner;
    }
    void StopTimer();
    void Suspend(int);
};
void FoldingPane::Suspend(int animate)
{
    if (Alternate())
        return;
    if ((mode != 5 && mode != 7) || mode == 2)
        return;
    StopTimer();
    Freeze();
    SetMode(8);
    cursorMgr->SetCursor(5);
    if (Dirty())
    {
        if (mode != 9)
        {
            BeforeRestore();
            Close(animate);
            Move(alternate.Left(), alternate.Top());
            Resize(alternate.Right(), alternate.Bottom(), 1);
            SetMode(9);
        }
    }
    else
    {
        BeforeClose();
        Close(animate);
        Move(base.Left(), base.Top());
        Resize(base.Right(), base.Bottom(), 1);
        SetMode(2);
        if (image)
        {
            delete image;
            image = 0;
        }
        saved = 0;
    }
    GetOwner()->Restore();
    Done();
    redrawPanes = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41da3c
struct MovieState
{
    char prefix[24];
    int playing;
    int Playing()
    {
        return playing;
    }
};
struct ActionScript
{
    char pre[3];
    short command;
    char gap[6];
    int item;
    char more[17];
    unsigned char pending, pad, enabled;
    int Enabled()
    {
        return enabled;
    }
    void SetItem(int i)
    {
        item = i;
        return;
    }
    void SetPending()
    {
        pending = 1;
        return;
    }
    void SetCommand()
    {
        command = 64;
        return;
    }
    void Start(int);
};
struct HitMap
{
    int Hit(int, int);
};
struct SidePanel
{
    void Disable();
};
struct PanelRoot
{
    char fields[0xb8];
    SidePanel *left;
};
struct PageList
{
    void Highlight(int);
};
struct ItemFlags
{
    unsigned char category : 2;
    unsigned char flags : 6;
};
extern "C"
{
    extern MovieState *movieState;
    extern int overlayEnabled, overlayId;
    extern unsigned char singlePanel;
    extern short currentItem;
    extern ItemFlags itemFlags[];
    extern ActionScript *actionScript;
    extern HitMap *hitMap;
    extern PageList *pages;
    extern PanelRoot *screenRoot;
    void CancelOverlay();
}
inline int Active()
{
    return overlayEnabled;
}
inline int Single()
{
    return singlePanel;
}
inline void FinishRead()
{
    return;
}
inline void SelectItem(int i)
{
    currentItem = (short)i;
    return;
}
inline unsigned Category(int i)
{
    return ((unsigned char *)itemFlags)[i];
}
struct SceneInput
{
    void Drop(int, int);
};
void SceneInput::Drop(int x, int y)
{
    struct
    {
        ActionScript *command, *pending, *target;
        int item, hit;
    } f;
    if (movieState->Playing())
        return;
    if (Active())
    {
        f.hit = -1;
        f.item = overlayId;
        FinishRead();
        CancelOverlay();
        if (Single())
        {
            screenRoot->left->Disable();
            if (actionScript->Enabled())
            {
                f.target = actionScript;
                f.target->item = f.item;
                FinishRead();
                f.pending = actionScript;
                f.pending->pending = 1;
                FinishRead();
            }
        }
        else
        {
            f.hit = hitMap->Hit(x, y);
            if (f.hit != -1)
            {
                f.command = actionScript;
                f.command->command = 64;
                FinishRead();
                SelectItem(f.item);
                actionScript->Start(f.hit);
                if ((Category(f.item) & 3) == 1)
                    pages->Highlight(1);
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44ce39
struct ScriptReader
{
    char prefix[16];
    unsigned char *start, *cursor;
    unsigned char *Next()
    {
        unsigned char *p = cursor++;
        return p;
    }
    void Jump()
    {
        cursor = start + *(unsigned short *)cursor;
        return;
    }
    void Skip()
    {
        cursor += 2;
        return;
    }
    void Branch();
};
void ScriptReader::Branch()
{
    struct
    {
        unsigned char mask;
        char pad[3];
        short bit;
        short padding;
    } f;
    f.mask = 1;
    f.bit = (unsigned short)*Next();
    f.mask = (int)f.mask << (f.bit - 1);
    if (1)
        Jump();
    else
        Skip();
    return;
}
#endif
