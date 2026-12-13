#pragma pack(1)
#if RETAIL_ROUTINE == 0x40fbb9
struct Point
{
    int x, y;
};
struct Color
{
    unsigned value;
};
struct Surface
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual Color ColorFor(int, int, int);
    char pad[0x48];
    int px, py;
    void Print(char *, int);
    static void GetPen(Surface *&s, Point &out)
    {
        Point prev;
        prev.y = s->py;
        prev.x = s->px;
        out.x = prev.x;
        out.y = prev.y;
    }
    static Point MovePen(Surface *&s, int x, int y)
    {
        Point prev;
        GetPen(s, prev);
        s->px = x;
        s->py = y;
        return prev;
    }
};
struct LabelControl
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void Hide();
};
struct ScreenManager
{
    Surface *Begin(void *);
    void End();
};
struct StringTable
{
    char *Get(int);
};
extern "C"
{
    extern StringTable *strings;
    extern ScreenManager *cursorMgr;
    char *WrapLine(char *, int, int, char *, int *, void *, int);
}
inline void ReadField()
{
    return;
}
struct DescriptionDialog
{
    char pad[20];
    int x, y;
    char g[0xed];
    void *font;
    char gap[0x118];
    int *items;
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    LabelControl *GetItem(int);
    void Line(int *, int *);
};
void DescriptionDialog::Line(int *item, int *line)
{
    struct
    {
        char text[152];
        LabelControl *label;
        char *cursor;
        int width;
        Surface *surface;
    } f;
    f.label = GetItem(*line + 0x899);
    f.label->Hide();
    f.cursor = strings->Get(items[*item] + 13000);
    f.surface = cursorMgr->Begin(0);
    do
    {
        f.cursor = WrapLine(f.cursor, 515, 0, f.text, &f.width, font, 1);
        ReadField();
        ReadField();
        Surface::MovePen(f.surface, X() + 78, Y() + *line * 24 + 144);
        f.surface->ColorFor(255, 0, 0);
        f.surface->Print(f.text, 0);
        ++*line;
    } while (*f.cursor);
    cursorMgr->End();
    ++*item;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48e20e
struct FontData
{
    char header[9];
    unsigned char height;
};
struct CaptionFont
{
    FontData *data;
    int Width(char *);
};
struct Point
{
    int x, y;
};
struct Color
{
    unsigned value;
};
struct Surface
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual Color ColorFor(int, int, int);
    char pad[0x48];
    int px, py;
    char rest[20];
    CaptionFont *font;
    static void SetFont(Surface *&s, CaptionFont *&font)
    {
        CaptionFont *p = font;
        s->font = p;
        return;
    }
    void Print(char *, int);
    static void GetPen(Surface *&s, Point &out)
    {
        Point prev;
        prev.y = s->py;
        prev.x = s->px;
        out.x = prev.x;
        out.y = prev.y;
    }
    static Point MovePen(Surface *&s, int x, int y)
    {
        Point prev;
        GetPen(s, prev);
        s->px = x;
        s->py = y;
        return prev;
    }
};
extern "C" int Magnitude(int);
inline void ReadField()
{
    return;
}
struct Label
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
    virtual char *Text();
    char head[16];
    int x, y, right, bottom;
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    unsigned Width()
    {
        return Magnitude(right - x) + 1;
    }
    unsigned Height()
    {
        return Magnitude(bottom - y) + 1;
    }
};
struct CaptionDialog : Label
{
    char body[0x105];
    CaptionFont *font;
    Label *GetItem(int);
    void PaintText(Surface *);
};
void CaptionDialog::PaintText(Surface *s)
{
    struct
    {
        Label *label;
        int y, x;
        char *text;
    } f;
    f.label = GetItem(1);
    f.text = f.label->Text();
    ReadField();
    ReadField();
    ReadField();
    f.x = (f.label->X() - X()) + ((f.label->Width() - font->Width(f.text)) / 2);
    ReadField();
    ReadField();
    ReadField();
    ReadField();
    f.y = (f.label->Y() - Y()) + ((f.label->Height() - font->data->height) / 2);
    Surface::SetFont(s, font);
    s->ColorFor(200, 200, 200);
    Surface::MovePen(s, f.x, f.y);
    s->Print(f.text, 0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x40f10c
struct Box
{
    int left, top, right, bottom;
    Box(int x1, int y1, int x2, int y2, int normalize)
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
            if (y1 * 1 < y2)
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
};
struct Color
{
    unsigned value;
};
struct DrawSurface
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
    virtual Color ColorFor(int, int, int);
    char pad[0x54];
    int mode;
    int SetMode(int m)
    {
        int old = mode;
        mode = m;
        return old;
    }
    void Fill(Box);
};
struct DrawManager
{
    DrawSurface *Begin(void *);
    void End();
};
extern "C" DrawManager *cursorMgr;
inline void ReadField()
{
    return;
}
struct AnswerDialog
{
    char pad[20];
    int x, y;
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    void ClearLine(int);
};
void AnswerDialog::ClearLine(int line)
{
    DrawSurface *canvas = cursorMgr->Begin(0);
    ReadField();
    ReadField();
    ReadField();
    ReadField();
    Box area(X() + 34, Y() + line * 24 + 144, X() + 52, Y() + line * 24 + 162, 1);
    canvas->SetMode(1);
    canvas->ColorFor(0, 0, 0);
    canvas->Fill(area);
    cursorMgr->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4725d9
struct HitRegion
{
    int Contains(int, int);
};
struct Toolbar
{
    char pre[0x2c];
    int flags;
    char gap[0x68];
    int hit;
    char pad[0x54];
    HitRegion *first, *second, *regions[14];
    int Enabled()
    {
        return (flags & 8) ? 0 : 1;
    }
    int Contains(int, int);
};
int Toolbar::Contains(int x, int y)
{
    struct
    {
        int i, result;
    } f;
    f.result = 0;
    if (Enabled())
    {
        if (first->Contains(x, y))
            f.result = 1;
        else if (second->Contains(x, y))
            f.result = 1;
        else
        {
            for (f.i = 0; f.i < 14; ++f.i)
                if (regions[f.i]->Contains(x, y))
                {
                    f.result = 1;
                    break;
                }
        }
    }
    hit = f.result;
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x4509ad
typedef unsigned char Byte;
struct EntryMask
{
    Byte flags[10];
};
extern "C"
{
    extern Byte selectedSet, activeSlot, changedSlot, needsRefresh, slotDirty;
    extern EntryMask entryMask[];
}
extern "C" Byte selection[1];
struct SlotScript
{
    char pad[20];
    Byte *cursor;
    Byte Next()
    {
        Byte *p = cursor++;
        return *p;
    }
    void Choose();
};
void SlotScript::Choose()
{
    Byte previous = selectedSet;
    selectedSet = Next() - 1;
    if (previous == selection[0])
        return;
    if (entryMask[selectedSet].flags[0] == 1)
        activeSlot = selectedSet * 10;
    else if (entryMask[selectedSet].flags[1] == 1)
        activeSlot = selectedSet * 10 + 1;
    else
    {
        selectedSet = previous;
        return;
    }
    needsRefresh = 1;
    changedSlot = activeSlot;
    slotDirty = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x424a78
struct ListPacket
{
    short count;
    short header[4];
    short values[1];
};
struct FilterEntry
{
    unsigned char disabled;
    char other[8];
};
extern "C"
{
    extern unsigned char itemTypes[];
    extern FilterEntry itemFilter[];
}
struct InventoryFilter
{
    void Apply(ListPacket *);
};
void InventoryFilter::Apply(ListPacket *p)
{
    struct
    {
        int type, i, count;
        short *read, *write;
    } f;
    f.count = p->count;
    f.read = p->values;
    f.write = f.read;
    for (f.i = 0; f.i < f.count; ++f.i)
    {
        *f.write = *f.read;
        f.type = itemTypes[*f.read];
        if (itemFilter[f.type].disabled)
            --p->count;
        else
            ++f.write;
        ++f.read;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4282a0
struct Device
{
    char header[64];
    int type;
    char name[48];
};
struct PlaybackOptions
{
    char hdr[0x184];
    int type;
    char name[32];
    int selection;
};
extern "C"
{
    extern PlaybackOptions *playbackOptions;
    extern char mciDatabase[], dvdDevice[];
    Device *LoadDevices(char *, int *);
    int ChooseDevice(Device *, int);
    char *strncpy(char *, const char *, unsigned);
    void ReleaseDevices(void *);
}
inline void EndField()
{
    return;
}
extern "C" void SelectMciDevice()
{
    struct
    {
        PlaybackOptions *deviceName, *defaultName, *indexOption, *typeOption;
        int type;
        PlaybackOptions *defaultIndex, *defaultType;
        Device *released, *owned, *devices;
        int count, selected;
    } f;
    f.count = 0;
    f.selected = 0;
    f.devices = LoadDevices(mciDatabase, &f.count);
    if (!f.devices)
        return;
    f.selected = ChooseDevice(f.devices, f.count);
    if (f.selected < 0)
    {
        f.selected = -1;
        f.defaultType = playbackOptions;
        f.defaultType->type = 0;
        EndField();
        f.defaultName = playbackOptions;
        strncpy(f.defaultName->name, dvdDevice, 32);
        f.defaultName->name[31] = 0;
        EndField();
        f.defaultIndex = playbackOptions;
        f.defaultIndex->selection = f.selected;
        EndField();
    }
    else
    {
        f.type = f.devices[f.selected].type;
        f.typeOption = playbackOptions;
        f.typeOption->type = f.type;
        EndField();
        f.deviceName = playbackOptions;
        strncpy(f.deviceName->name, f.devices[f.selected].name, 32);
        f.deviceName->name[31] = 0;
        EndField();
        f.indexOption = playbackOptions;
        f.indexOption->selection = f.selected;
        EndField();
    }
    f.owned = f.devices;
    f.released = f.owned;
    ReleaseDevices(f.released);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x428d30
typedef unsigned long DWord;
struct MciRecord
{
    char hdr[64];
    int type;
    char name[16], description[32];
};
extern "C"
{
    extern char mciRegistryPath[], mciDescription[];
    int sprintf(char *, const char *, ...);
    char *strstr(const char *, const char *);
    __declspec(dllimport) long __stdcall RegOpenKeyExA(void *, const char *, DWord, DWord, void **);
    __declspec(dllimport) long __stdcall RegQueryValueExA(void *, const char *, void *, DWord *, unsigned char *,
                                                          DWord *);
    __declspec(dllimport) long __stdcall RegCloseKey(void *);
}
extern "C" int FindMciDriver(MciRecord *records, int count)
{
    struct
    {
        DWord type, length;
        char path[256];
        void *key;
        long status;
        char *match;
        int index;
        unsigned char value[256];
    } f;
    if (!records || count < 1)
        return -2;
    for (f.index = 0; f.index < count; ++f.index)
    {
        sprintf(f.path, mciRegistryPath, records[f.index].name);
        f.status = RegOpenKeyExA((void *)0x80000002, f.path, 0, 0x20019, &f.key);
        if (!f.status)
        {
            f.length = 256;
            f.type = 1;
            f.status = RegQueryValueExA(f.key, mciDescription, 0, &f.type, f.value, &f.length);
            if (!f.status)
            {
                f.match = strstr((char *)f.value, records[f.index].description);
                if (f.match)
                {
                    RegCloseKey(&f.key);
                    return f.index;
                }
            }
            RegCloseKey(&f.key);
        }
    }
    return -1;
}
#endif
