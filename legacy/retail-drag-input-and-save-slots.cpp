#pragma pack(1)
#if RETAIL_ROUTINE == 0x48b489
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    unsigned int strlen(const char *);
    int _chdir(const char *);
    int _stat(const char *, void *);
    int sprintf(char *, const char *, ...);
    extern char gameDir[], numberFormat[], parentDir[];
}
class SaveSlots
{
    char flags;
    char base[32];

  public:
    int FindFree();
};
int SaveSlots::FindFree()
{
    struct
    {
        int suffix, index;
        char status[36];
    } f;
    char path[36];
    strcpy(path, base);
    strcat(path, ".");
    f.suffix = strlen(path);
    if (!_chdir(gameDir))
    {
        for (f.index = 0; f.index <= 999; f.index++)
        {
            sprintf(&path[f.suffix], numberFormat, f.index);
            if (_stat(path, f.status))
                break;
        }
        _chdir(parentDir);
    }
    else
        f.index = 1000;
    if (f.index == 1000)
        return -1;
    return f.index;
}
#endif

#if RETAIL_ROUTINE == 0x439713
struct Window
{
};
class WinMan
{
  public:
    void SetFocusCapture(Window *, int);
};
class PointerRouter
{
  public:
    void Click(int, int);
};
extern "C"
{
    extern WinMan *graphicsWinMan;
    extern PointerRouter *pointerRouter;
}
struct Box
{
    int l, t, r, b;
    int Left()
    {
        return l;
    }
    int Right()
    {
        return r;
    }
    int Top()
    {
        return t;
    }
    int Bottom()
    {
        return b;
    }
};
class DragPanel
{
    char pad[144];
    int mode;
    char more[128];
    int items, unused, position, mouse, start;
    char gap[12];
    Box bounds;
    int dragging;
    void Reset();
    void Close(int, int);

  public:
    void Click(int, int);
};
void DragPanel::Click(int x, int y)
{
    Reset();
    if (mode == 3)
    {
        Close(1, 1);
        return;
    }
    if (items > 0 && bounds.Left() < x && bounds.Right() > x && bounds.Top() < y && bounds.Bottom() > y)
    {
        dragging = 1;
        graphicsWinMan->SetFocusCapture((Window *)this, 1);
        mouse = y;
        start = position;
    }
    else
        pointerRouter->Click(x, y);
    return;
}
#endif
