#pragma pack(1)
#if RETAIL_ROUTINE == 0x43b4b2
struct Origin
{
    void Move(int, int);
};
struct PageList
{
    char gap[0x2fe];
    int rows, visible;
    int Rows()
    {
        return rows;
    }
    int Visible()
    {
        return visible;
    }
    void Highlight(int);
};
extern "C" PageList *pages;
extern "C" short itemCount, selectedIndex;
extern "C" int scrollTravel;
extern "C" void FlushPages();
inline int Count()
{
    return itemCount;
}
inline int Selected()
{
    return selectedIndex;
}
inline void FinishRead()
{
    return;
}
struct PageScroll
{
    char front[0x14];
    int x, y;
    char gap[0x6c];
    void *back;
    char g[4];
    int mode, dirty;
    char space[0x54];
    Origin *origin;
    void *work;
    char pad[8];
    int pageCount, page, offset;
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int Dirty()
    {
        return dirty;
    }
    void Clip(void *);
    void Draw(void *);
    void Update();
    void Reset();
};
void PageScroll::Reset()
{
    FinishRead();
    FinishRead();
    origin->Move(X(), Y());
    pageCount = (((int)Count() * 1) + pages->Rows() - 1) / pages->Rows();
    if (pageCount < 0)
        pageCount = 0;
    Clip(0);
    if (pageCount == 1)
        offset = 0;
    else
        offset = page * scrollTravel / (pageCount - 1);
    int selected = (Modal() || Dirty()) ? 1 : 0;
    pages->Highlight(selected);
    Update();
    Draw(0);
    FlushPages();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43cd84
struct Origin
{
    void Move(int, int);
};
struct PageList
{
    char gap[0x2fe];
    int rows, visible;
    int Rows()
    {
        return rows;
    }
    int Visible()
    {
        return visible;
    }
    void Highlight(int);
};
extern "C" PageList *pages;
extern "C" short itemCount, selectedIndex;
extern "C" int scrollTravel;
extern "C" void FlushPages();
inline int Count()
{
    return itemCount;
}
inline int Selected()
{
    return selectedIndex;
}
inline void FinishRead()
{
    return;
}
struct PageScroll
{
    char front[0x14];
    int x, y;
    char gap[0x6c];
    void *back;
    char g[4];
    int mode, dirty;
    char space[0x54];
    Origin *origin;
    void *work;
    char pad[8];
    int pageCount, page, offset;
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int Dirty()
    {
        return dirty;
    }
    void Clip(void *);
    void Draw(void *);
    void Update();
    void SetBack(void *v)
    {
        back = v;
        return;
    }
    int Mode()
    {
        return mode;
    }
    void Recompute(void *);
};
inline void SetSelected(int v)
{
    selectedIndex = (short)v;
    return;
}
void PageScroll::Recompute(void *target)
{
    struct
    {
        int index;
        void *surface;
        int selected, remaining;
    } f;
    Clip(target);
    if (Mode() == 9)
        f.remaining = Count() - pages->Rows();
    else
        f.remaining = Count() - pages->Visible();
    if (f.remaining <= 0)
    {
        pageCount = 0;
        page = 0;
    }
    else
    {
        pageCount = (pages->Rows() + f.remaining - 1) / pages->Rows() + 1;
        page = Selected() / pages->Rows();
        if (pageCount <= page)
            page = pageCount - 1;
    }
    f.index = pages->Rows() * page;
    selectedIndex = (short)f.index;
    FinishRead();
    if (pageCount > 1)
        offset = page * scrollTravel / (pageCount - 1);
    else
        offset = page * scrollTravel;
    Update();
    f.surface = work;
    back = f.surface;
    FinishRead();
    if (Modal() || Dirty())
        f.selected = 1;
    else
        f.selected = 0;
    pages->Highlight(f.selected);
    Draw(target);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x438b90
inline void finishUpdate()
{
    return;
}
struct Panel
{
    char p[12];
    int state;
    char gap[128];
    int mode;
    char rest[0x74];
    int running, focus;
    void Focus(int v)
    {
        focus = v;
        return;
    }
    void Run(int);
    void SetFlag(int);
    void Resume(int, int);
    void State(int value)
    {
        state = value;
        return;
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
    void Enable();
    void Disable();
    void Show(int);
    void Hide(int);
    void Refresh();
};
extern "C" unsigned char singlePanel;
inline int SinglePanel()
{
    return singlePanel;
}
struct PanelGroup
{
    char pad[0xac];
    Panel *other;
    char gap[4];
    Panel *main, *left, *center, *right;
    void Refresh(int);
    void Reset();
};
extern "C" PanelGroup *displayGroup;
struct CoordinateService
{
    void Set(int, int);
};
struct InputService
{
    void Reset(int, int);
};
extern "C" CoordinateService *coordinateService;
extern "C" InputService *panelInput;
extern "C" void DispatchPanel();
void Panel::Run(int option)
{
    running = 1;
    displayGroup->center->Disable();
    displayGroup->left->Disable();
    displayGroup->main->SetAlternate(0);
    displayGroup->main->Enable();
    displayGroup->main->Suspend(0);
    if (!SinglePanel())
    {
        coordinateService->Set(0, 0);
        displayGroup->Refresh(0);
        displayGroup->center->Refresh();
    }
    displayGroup->other->SetAlternate(0);
    displayGroup->other->SetFlag(0);
    displayGroup->other->Disable();
    Focus(1);
    State(1);
    panelInput->Reset(0, -1);
    Show(1);
    Resume(1, (unsigned char)option);
    SetAlternate(1);
    while (running)
        DispatchPanel();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43c71c
struct ScriptEntry
{
    char data[0x98d];
    int entry;
    int Entry()
    {
        return entry;
    }
    void Clear()
    {
        entry = -1;
        return;
    }
};
struct PageList
{
    int Hit(int, int, int *);
    void Select(int);
    void Highlight(int);
};
struct PageAudio
{
    void End(int);
};
struct CursorManager
{
    void SetCursor(int);
};
struct ScreenRoot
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
    virtual void Refresh(int);
};
extern "C"
{
    extern PageList *pages;
    extern ScriptEntry *script;
    extern PageAudio *pageAudio;
    extern CursorManager *cursorMgr;
    extern ScreenRoot *screenRoot;
    extern int overlayEnabled, overlayId;
    void CancelOverlay();
}
inline void FinishRead()
{
    return;
}
struct PageScroll
{
    char front[0x14];
    int x, y;
    char gap[0x74];
    int mode, dirty;
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int Dirty()
    {
        return dirty;
    }
    void Resume(int, int);
    void Prepare();
    void Recompute(void *);
    void Pick(int, int);
};
void PageScroll::Pick(int xPos, int yPos)
{
    struct
    {
        int selected, aux, hit;
    } f;
    if (mode == 3)
    {
        Resume(1, 1);
        return;
    }
    Prepare();
    FinishRead();
    FinishRead();
    f.hit = pages->Hit(xPos - X(), yPos - Y(), &f.aux);
    if (f.hit != -1 && (!overlayEnabled || f.hit == overlayId))
    {
        FinishRead();
        CancelOverlay();
        cursorMgr->SetCursor(5);
        pageAudio->End(script->Entry());
        script->Clear();
        pages->Select(f.hit);
        Recompute(0);
        screenRoot->Refresh(1);
        f.selected = (Modal() || Dirty()) ? 1 : 0;
        pages->Highlight(f.selected);
    }
    return;
}
#endif
