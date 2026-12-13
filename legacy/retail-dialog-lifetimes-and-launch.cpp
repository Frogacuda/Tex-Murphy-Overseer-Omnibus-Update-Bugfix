#pragma pack(1)
#if RETAIL_ROUTINE == 0x45207e
extern "C" char *strcpy(char *, const char *);
struct SceneDialog
{
    char fields[1242];
    unsigned char unavailable;
    char tail[2069];
    SceneDialog(int, int);
    ~SceneDialog();
    void Run();
};
extern "C" void showSceneDialog(unsigned short first, unsigned short second)
{
    SceneDialog dialog(first, second);
    if (dialog.unavailable)
        return;
    dialog.Run();
}
#endif

#if RETAIL_ROUTINE == 0x474e0c
extern "C" char *strcpy(char *, const char *);
struct ChoiceDialog
{
    char fields[1242];
    unsigned char unavailable;
    char tail[69];
    ChoiceDialog(int, int);
    ~ChoiceDialog();
    void Run();
};
extern "C" void showChoiceDialog(unsigned short id)
{
    ChoiceDialog dialog(id, id ? 19 : 0);
    if (dialog.unavailable)
        return;
    dialog.Run();
}
#endif

#if RETAIL_ROUTINE == 0x42d8a8
extern "C" char *strcpy(char *, const char *);
struct NamedDialog
{
    char fields[257];
    char title[32];
    int result;
    char tail[3];
    NamedDialog();
    ~NamedDialog();
    void Run();
};
extern "C" int showNamedDialog(char *text)
{
    NamedDialog dialog;
    strcpy(dialog.title, text);
    dialog.Run();
    return dialog.result;
}
#endif

#if RETAIL_ROUTINE == 0x41586e
struct ModeDialog
{
    char fields[1242];
    unsigned char unavailable;
    char tail[57];
    ModeDialog(int);
    ~ModeDialog();
    void Run();
};
extern "C" void showModeDialog(unsigned short id)
{
    ModeDialog dialog(id);
    if (id != 2)
        return;
    if (dialog.unavailable)
        return;
    dialog.Run();
}
#endif

#if RETAIL_ROUTINE == 0x441d04
inline void Field()
{
    return;
}
struct PaletteSurface
{
    char pad[0x44];
    void *palette;
};
struct PaletteManager
{
    char pad[0x1c];
    PaletteSurface *screen;
};
struct PaletteContext
{
    char pad[0x1a7e];
    void *palette;
};
extern "C"
{
    extern PaletteManager *paletteWinMan;
    extern PaletteContext *paletteContext;
    void applyPalette(void *, void *);
}
struct PaletteDialog
{
    char fields[116];
    unsigned char unavailable;
    char tail[3];
    PaletteDialog(int);
    ~PaletteDialog();
    void Run();
};
extern "C" void showPaletteDialog()
{
    PaletteDialog dialog(1);
    if (dialog.unavailable)
        return;
    Field();
    Field();
    Field();
    applyPalette(paletteContext->palette, paletteWinMan->screen->palette);
    dialog.Run();
}
#endif
