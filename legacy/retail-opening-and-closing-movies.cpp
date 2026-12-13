#pragma pack(1)
#if RETAIL_ROUTINE == 0x407f25
struct Rect
{
    int l, t, r, b;
};
class Window;
class MovieCanvas
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(); // Retail calls the scalar deleting destructor through this vtable slot.
    virtual void Destroy(unsigned);
    int pad1, w, h;
    char pad2[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    MovieCanvas *Capture(int, int, int, int);
    void Mode(int, int);
    void Blit(int, int, MovieCanvas *);
    void DisableKey()
    {
        int old = keyed;
        keyed = 0;
        Mode(mode, -1);
        return;
    }
};
struct MovieWindows
{
    char pad[4];
    Window *root;
    char more[20];
    MovieCanvas *screen;
    MovieCanvas *BeginPaint(Window *);
    void EndPaint();
};
struct MoviePlayer
{
    void Play(char *, int, int, int);
    void Finish(int);
};
struct MovieProfile
{
    void Ready();
};
struct MediaFolder
{
    char path[80];
    int Find(int);
};
extern "C"
{
    extern MovieWindows *movieWindows;
    extern MoviePlayer *moviePlayer;
    extern MovieProfile movieProfile;
    void restoreGameState(int);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
}
#pragma intrinsic(strcpy, strcat)
inline void Field()
{
    return;
}
extern "C" void PlayOpeningMovie()
{
    struct
    {
        int w, h, old;
        MovieCanvas *released, *owned;
        Rect box;
        MovieCanvas *saved, *canvas;
        MediaFolder folder;
        char path[128];
    } f;
    f.folder.path[0] = 0;
    Field();
    movieProfile.Ready();
    if (f.folder.Find(0))
    {
        Field();
        Field();
        Field();
        Field();
        f.h = movieWindows->screen->h;
        f.w = movieWindows->screen->w;
        if (1)
        {
            if (0 < f.w)
            {
                f.box.l = 0;
                f.box.r = f.w;
            }
            else
            {
                f.box.l = f.w;
                f.box.r = 0;
            }
            if (0 < f.h)
            {
                f.box.t = 0;
                f.box.b = f.h;
            }
            else
            {
                f.box.t = f.h;
                f.box.b = 0;
            }
        }
        else
        {
            f.box.l = 0;
            f.box.r = f.w;
            f.box.t = 0;
            f.box.b = f.h;
        }
        Field();
        Field();
        f.canvas = movieWindows->BeginPaint(movieWindows->root);
        f.saved = f.canvas->Capture(f.box.l, f.box.t, f.box.r, f.box.b);
        movieWindows->EndPaint();
        strcpy(f.path, f.folder.path);
        Field();
        strcat(f.path, "C01\\C01.022");
        moviePlayer->Play(f.path, 0, 1, 0);
        moviePlayer->Finish(0);
        Field();
        f.canvas = movieWindows->BeginPaint(movieWindows->root);
        f.canvas->Mode(0, -1);
        f.old = f.canvas->keyed;
        f.canvas->keyed = 0;
        f.canvas->Mode(f.canvas->mode, -1);
        Field();
        Field();
        Field();
        f.canvas->Blit(f.box.l, f.box.t, f.saved);
        movieWindows->EndPaint();
        f.released = f.saved;
        f.owned = f.released;
        if (f.owned)
        {
            f.owned->Destroy(1);
            Field();
        }
        f.saved = 0;
    }
    restoreGameState(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x408211
struct Rect
{
    int l, t, r, b;
};
class Window;
class MovieCanvas
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(); // Retail calls the scalar deleting destructor through this vtable slot.
    virtual void Destroy(unsigned);
    int pad1, w, h;
    char pad2[0x4e];
    unsigned short low : 3, keyed : 1, mode : 4, other : 8;
    MovieCanvas *Capture(int, int, int, int);
    void Mode(int, int);
    void Blit(int, int, MovieCanvas *);
    void DisableKey()
    {
        int old = keyed;
        keyed = 0;
        Mode(mode, -1);
        return;
    }
};
struct MovieWindows
{
    char pad[4];
    Window *root;
    char more[20];
    MovieCanvas *screen;
    MovieCanvas *BeginPaint(Window *);
    void EndPaint();
};
struct MoviePlayer
{
    void Play(char *, int, int, int);
    void Finish(int);
};
struct MovieProfile
{
    void Ready();
};
struct MediaFolder
{
    char path[80];
    int Find(int);
};
extern "C"
{
    extern MovieWindows *movieWindows;
    extern MoviePlayer *moviePlayer;
    extern MovieProfile movieProfile;
    void restoreGameState(int);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
}
#pragma intrinsic(strcpy, strcat)
inline void Field()
{
    return;
}
extern "C" void PlayClosingMovie()
{
    struct
    {
        int w, h, old;
        MovieCanvas *released, *owned;
        Rect box;
        MovieCanvas *saved, *canvas;
        MediaFolder folder;
        char path[128];
    } f;
    f.folder.path[0] = 0;
    Field();
    movieProfile.Ready();
    if (f.folder.Find(0))
    {
        Field();
        Field();
        Field();
        Field();
        f.h = movieWindows->screen->h;
        f.w = movieWindows->screen->w;
        if (1)
        {
            if (0 < f.w)
            {
                f.box.l = 0;
                f.box.r = f.w;
            }
            else
            {
                f.box.l = f.w;
                f.box.r = 0;
            }
            if (0 < f.h)
            {
                f.box.t = 0;
                f.box.b = f.h;
            }
            else
            {
                f.box.t = f.h;
                f.box.b = 0;
            }
        }
        else
        {
            f.box.l = 0;
            f.box.r = f.w;
            f.box.t = 0;
            f.box.b = f.h;
        }
        Field();
        Field();
        f.canvas = movieWindows->BeginPaint(movieWindows->root);
        f.saved = f.canvas->Capture(f.box.l, f.box.t, f.box.r, f.box.b);
        movieWindows->EndPaint();
        strcpy(f.path, f.folder.path);
        Field();
        strcat(f.path, "C58\\C58.000");
        moviePlayer->Play(f.path, 0, 0, 0);
        moviePlayer->Finish(0);
        Field();
        f.canvas = movieWindows->BeginPaint(movieWindows->root);
        f.canvas->Mode(0, -1);
        f.old = f.canvas->keyed;
        f.canvas->keyed = 0;
        f.canvas->Mode(f.canvas->mode, -1);
        Field();
        Field();
        Field();
        f.canvas->Blit(f.box.l, f.box.t, f.saved);
        movieWindows->EndPaint();
        f.released = f.saved;
        f.owned = f.released;
        if (f.owned)
        {
            f.owned->Destroy(1);
            Field();
        }
        f.saved = 0;
    }
    restoreGameState(0);
    return;
}
#endif
