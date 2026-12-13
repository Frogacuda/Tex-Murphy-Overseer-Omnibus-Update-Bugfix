#pragma pack(1)
#if RETAIL_ROUTINE == 0x4731c3
struct DisplayControl
{
    void Hide(int);
    void Show();
};
struct DisplayManager
{
    char pad[0xd4];
    DisplayControl *control;
};
extern "C"
{
    extern DisplayManager *modalDisplay;
    extern unsigned char modalState;
    void delay(int, int);
}
inline unsigned char ModalState()
{
    return modalState;
}
struct MessageDialog
{
    char pre[0x196];
    void *surface;
    char gap[0x23];
    int message;
    void DoModal();
    void DrawMessage(int, int, void *, void *, int);
    void Run();
};
void MessageDialog::Run()
{
    unsigned char colour[3];
    colour[2] = 255;
    colour[1] = 0;
    colour[0] = 0;
    DoModal();
    if (ModalState() == 1)
    {
        modalDisplay->control->Hide(1);
        DrawMessage(message, 33, surface, colour, 0);
        delay(2000, 0);
        modalDisplay->control->Show();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46273f
extern "C"
{
    extern short selectionGroups[];
    extern unsigned char selectionStates[];
}
inline unsigned char *States()
{
    return selectionStates;
}
struct Selections
{
    int FindGroup(int, int);
};
int Selections::FindGroup(int first, int second)
{
    struct
    {
        unsigned char state;
        char pad[3];
        int i;
        short *group, *entry;
    } f;
    for (f.group = selectionGroups; *f.group != -1; f.group += 5)
    {
        if (*f.group == first || *f.group == second)
        {
            f.entry = &f.group[1];
            for (f.i = 1; f.i <= 4; ++f.i)
            {
                if (*f.entry != -1)
                {
                    f.state = States()[*f.entry];
                    if (f.state != 2)
                        break;
                }
                else
                    f.state = 2;
                ++f.entry;
            }
            if (f.state != 2)
                break;
        }
    }
    return *f.group;
}
#endif

#if RETAIL_ROUTINE == 0x41be32
struct Delta
{
    int dx, dy;
    Delta(int x, int y)
    {
        dx = x;
        dy = y;
    }
};
struct Bounds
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
    Bounds operator+=(Delta p)
    {
        left += p.dx;
        top += p.dy;
        right += p.dx;
        bottom += p.dy;
        return *this;
    }
};
struct PanelBase
{
    char pad[0xb4];
    void Move(int, int);
};
struct MovingPanel : PanelBase
{
    Bounds bounds;
    void Move(int, int);
};
void MovingPanel::Move(int x, int y)
{
    bounds += Delta(x - bounds.Left(), y - bounds.Top());
    PanelBase::Move(x, y);
    return;
}
#endif
