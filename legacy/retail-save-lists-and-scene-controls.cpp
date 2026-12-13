#pragma pack(1)
#if RETAIL_ROUTINE == 0x48b58e
struct FileInfo
{
    int fields[5];
    char name[260];
};
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int _chdir(const char *);
    long _findfirst(const char *, FileInfo *);
    int _findnext(long, FileInfo *);
    int _findclose(long);
    extern char gameDir[], scanParent[];
    void IdleDuringScan(int, int);
}
class ListBox
{
  public:
    int AddItem(char *, int);
};
struct Pointer
{
    void Set(int);
};
struct WinMan
{
    char pad[212];
    Pointer *mouse;
};
extern "C" WinMan *graphicsWinMan;
typedef void(__cdecl *ItemCallback)(ListBox *, char *, char *);
class SaveSlots
{
    char flags;
    char base[32];

  public:
    int Read(char *, char *, int);
    void List(ListBox *, ItemCallback);
};
void SaveSlots::List(ListBox *list, ItemCallback added)
{
    struct
    {
        FileInfo info;
        long handle;
        char title[256];
        int result;
        unsigned count;
        char mask[36];
    } f;
    graphicsWinMan->mouse->Set(6);
    f.count = 0;
    if (!_chdir(gameDir))
    {
        strcpy(f.mask, base);
        strcat(f.mask, ".*");
        f.handle = _findfirst(f.mask, &f.info);
        if (f.handle == -1)
            f.result = -1;
        else
            f.result = 0;
        while (!f.result)
        {
            if (!Read(f.info.name, f.title, 0))
            {
                if (!added)
                    list->AddItem(f.info.name, 0);
                else
                    added(list, f.title, f.info.name);
            }
            f.result = _findnext(f.handle, &f.info);
            ++f.count;
            if (f.count & 7)
                IdleDuringScan(1, 1);
        }
        if (f.handle != -1)
            _findclose(f.handle);
        _chdir(scanParent);
    }
    graphicsWinMan->mouse->Set(5);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x426d5c
struct Rect
{
    int l, t, r, b;
};
struct Window
{
    char pad[20];
    Rect box;
    char mid[8];
    unsigned int flags;
    int Visible()
    {
        return flags & 2 ? 1 : 0;
    }
};
struct Scene
{
    char pad[192];
    Window *window;
};
struct Canvas
{
    void Mode(int, int);
    void Blit(int, int, Canvas *, Rect);
};
struct WinMan
{
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C"
{
    extern WinMan *graphicsWinMan;
    extern Scene *activeScene;
}
inline void Field()
{
    return;
}
struct View
{
    char pad[12];
    Canvas *image;
    Window *window;
    char mid[190];
    int frame;
    char more[20];
    Rect area;
    void Prepare();
    void Update();
    void Compose();
    void Refresh(int paint, int index);
};
void View::Refresh(int paint, int index)
{
    if (index >= 0)
        frame = index;
    Prepare();
    Update();
    Compose();
    if (!activeScene->window->Visible())
    {
        if (paint)
        {
            image->Mode(0, -1);
            Canvas *dest = graphicsWinMan->BeginPaint(0);
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            dest->Blit(window->box.l + area.l, window->box.t + area.t, image, area);
            graphicsWinMan->EndPaint();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48b731
struct FileInfo
{
    int fields[5];
    char name[260];
};
struct Profile
{
    char version;
    char name[255];
};
extern "C"
{
    int _chdir(const char *);
    long _findfirst(const char *, FileInfo *);
    int _findnext(long, FileInfo *);
    int _findclose(long);
    extern char playerDir[], playerMask[], playerParent[];
}
class ListBox
{
  public:
    int AddItem(char *, int);
};
class ComboBox
{
  public:
    int AddItem(char *, int);
};
class Profiles
{
  public:
    void Fill(ListBox *, ComboBox *);
    int Read(char *, Profile *, int);
};
void Profiles::Fill(ListBox *list, ComboBox *combo)
{
    struct
    {
        FileInfo info;
        long handle;
        int result;
        Profile profile;
    } f;
    if (!_chdir(playerDir))
    {
        f.handle = _findfirst(playerMask, &f.info);
        if (f.handle == -1)
            f.result = -1;
        else
            f.result = 0;
        while (f.result == 0)
        {
            if (!Read(f.info.name, &f.profile, 0))
            {
                if (list)
                    list->AddItem(f.profile.name, 0);
                if (combo)
                    combo->AddItem(f.profile.name, 0);
            }
            f.result = _findnext(f.handle, &f.info);
        }
        if (f.handle != -1)
            _findclose(f.handle);
        _chdir(playerParent);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41a88f
inline void Field()
{
    return;
}
extern "C" int Magnitude(int);
struct Rect
{
    int l, t, r, b;
};
struct Canvas
{
    void Blit(int, int, Canvas *, int, int, int, int);
};
struct Window;
struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
struct Image
{
    Canvas *source;
    int x, y, frame;
    Rect box;
};
struct TileView
{
    char pad[20];
    int x, y;
    void Paint(Canvas *, Image *);
};
void TileView::Paint(Canvas *c, Image *i)
{
    struct
    {
        int right, left, offset;
        Rect src;
    } f;
    f.src = i->box;
    Field();
    if (graphicsWinMan->screen == c)
        graphicsWinMan->BeginPaint(0);
    Field();
    f.offset = (Magnitude(i->box.r - i->box.l) + 1) * i->frame;
    Field();
    f.left = (f.src.l * 1) + f.offset;
    f.src.l = f.left;
    Field();
    Field();
    f.right = (f.src.r * 1) + f.offset;
    f.src.r = f.right;
    Field();
    Field();
    Field();
    Field();
    Field();
    c->Blit(i->x + x, i->y + y, i->source, f.src.l, f.src.t, f.src.r, f.src.b);
    Field();
    if (graphicsWinMan->screen == c)
        graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x455890
struct Box
{
    int l, t, r, b;
    int Contains(int x, int y)
    {
        return l <= x && x <= r && t <= y && y <= b;
    }
};
class Window
{
  public:
    char pad[20];
    Box box;
    Box Frame()
    {
        return box;
    }
};
class Dialog
{
  public:
    Window *GetDlgItem(int);
};
class ChoicePanel : public Dialog
{
    char pad[0x5f9];
    int last, selected;
    void Select(int);
    void Highlight(int);

  public:
    void Click(int, int);
};
void ChoicePanel::Click(int x, int y)
{
    int i;
    Window *item;
    for (i = 0; i < 5; i++)
    {
        item = GetDlgItem(0xa8c + i);
        if (item->Frame().Contains(x, y))
        {
            if (selected == i)
            {
                Select(-1);
                Highlight(-1);
            }
            else
            {
                Select(i);
                Highlight(i);
            }
            break;
        }
    }
    if (last >= 0 && i == 5)
    {
        Select(-1);
        Highlight(-1);
    }
    return;
}
#endif
