#pragma pack(1)
#if RETAIL_ROUTINE == 0x4aa1ce
struct Rect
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
};
struct Shade
{
    int a, b, c, d;
};
extern "C" Shade spanShade;
struct Edge
{
    int x;
    char pad[36];
    Shade shade;
};
struct Pixel
{
    char *bits;
};
class SpanCanvas
{
  public:
    virtual void v0();
    virtual Pixel Position(int, int);
    char data[28];
    Rect clip;
    char gap[0x44];
    short **rows;
    char gap2[0x18];
    int mode;
    char gap3[0x3c];
    void *kernel;
    int args;
    Rect Clip()
    {
        return clip;
    }
    void Render(Edge *, Edge *, int, int);
};
void SpanCanvas::Render(Edge *start, Edge *end, int y, int flags)
{
    struct
    {
        void *kernel;
        int *args;
        int mode, length, count;
        short *depth;
        char *pixels;
    } f;
    f.length = end->x - start->x;
    if (f.length <= 0)
        return;
    spanShade = start->shade;
    f.length >>= 16;
    f.pixels = Position(start->x >> 16, y).bits;
    if (flags & 1)
    {
        f.depth = rows[y - Clip().Top()] + ((start->x >> 16) - Clip().Left());
    }
    f.count = f.length;
    if (f.count != 0)
    {
        f.mode = mode;
        f.kernel = kernel;
        f.args = &args;
        __asm {
 pushad
 mov edi,f.pixels
 mov edx,f.depth
 lea ebx,spanShade
 mov ecx,f.count
 mov esi,f.kernel
 push ebp
 mov ebp,this
 add ebp,4
 mov eax,dword ptr [ebp+4ch]
 call esi
 pop ebp
 mov f.pixels,edi
 popad
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x414a75
struct Record
{
    short x, y;
    char pad[24];
};
struct AudioMode
{
    char p[0x90];
    int mode;
};
struct SceneState
{
    char p[0xc0];
    AudioMode *audio;
};
struct SceneSound
{
    void Position(Record *);
};
extern "C"
{
    extern SceneState *sceneState;
    extern SceneSound *sceneAudio;
    extern Record scriptRecord;
}
inline void Field()
{
    return;
}
inline int Modal()
{
    return (sceneState->audio->mode == 5 || sceneState->audio->mode == 6) ? 1 : 0;
}
class PositionScript
{
    char prefix[0x25];
    unsigned char pending;
    int x, y;

  public:
    void UpdatePosition();
};
void PositionScript::UpdatePosition()
{
    if (!pending)
        return;
    if (!Modal())
    {
        Record r;
        // Copy the complete packed position record, including the remaining state words.
        __asm {
lea edi,r
lea esi,scriptRecord
mov ecx,SIZE Record / 4
rep movsd
        }
        Field();
        r.x = (short)x;
        r.y = (short)y;
        sceneAudio->Position(&r);
        pending = 0;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fdd24
struct PaletteEntry
{
    unsigned char red, green, blue, flags;
};
struct Palette;
struct Display;
struct DisplayOps
{
    void *reserved[5];
    int(__stdcall *CreatePalette)(Display *, unsigned, PaletteEntry *, Palette **, void *);
};
struct Display
{
    DisplayOps *ops;
};
extern "C" Palette *createTestPalette(Display *display, int depth, int scheme)
{
    struct
    {
        unsigned caps;
        Palette *palette;
        int i;
        PaletteEntry colors[256];
    } f;
    if (!display)
        return 0;
    switch (depth)
    {
    case 4:
        f.caps = 3;
        break;
    case 8:
        f.caps = 0x44;
        break;
    default:
        return 0;
    }
    switch (scheme % 5)
    {
    case 0:
        f.colors[0].red = 0;
        f.colors[0].green = 0;
        f.colors[0].blue = 0;
        f.colors[0].flags = 0;
        f.colors[1].red = 255;
        f.colors[1].green = 255;
        f.colors[1].blue = 255;
        f.colors[1].flags = 0;
        f.colors[2].red = 0;
        f.colors[2].green = 0;
        f.colors[2].blue = 0;
        f.colors[2].flags = 0;
        break;
    case 1:
        f.colors[0].red = 0;
        f.colors[0].green = 0;
        f.colors[0].blue = 0;
        f.colors[0].flags = 0;
        f.colors[1].red = 255;
        f.colors[1].green = 0;
        f.colors[1].blue = 0;
        f.colors[1].flags = 0;
        f.colors[2].red = 0;
        f.colors[2].green = 255;
        f.colors[2].blue = 0;
        f.colors[2].flags = 0;
        break;
    case 2:
        f.colors[0].red = 0;
        f.colors[0].green = 0;
        f.colors[0].blue = 0;
        f.colors[0].flags = 0;
        f.colors[1].red = 0;
        f.colors[1].green = 255;
        f.colors[1].blue = 255;
        f.colors[1].flags = 0;
        f.colors[2].red = 255;
        f.colors[2].green = 255;
        f.colors[2].blue = 0;
        f.colors[2].flags = 0;
        break;
    case 3:
        f.colors[0].red = 0;
        f.colors[0].green = 0;
        f.colors[0].blue = 0;
        f.colors[0].flags = 0;
        f.colors[1].red = 0;
        f.colors[1].green = 0;
        f.colors[1].blue = 255;
        f.colors[1].flags = 0;
        f.colors[2].red = 255;
        f.colors[2].green = 0;
        f.colors[2].blue = 255;
        f.colors[2].flags = 0;
        break;
    case 4:
        f.colors[0].red = 0;
        f.colors[0].green = 0;
        f.colors[0].blue = 0;
        f.colors[0].flags = 0;
        f.colors[1].red = 0;
        f.colors[1].green = 48;
        f.colors[1].blue = 255;
        f.colors[1].flags = 0;
        f.colors[2].red = 48;
        f.colors[2].green = 0;
        f.colors[2].blue = 255;
        f.colors[2].flags = 0;
        break;
    }
    for (f.i = 3; f.i < 256; ++f.i)
        f.colors[f.i].flags = 128;
    display->ops->CreatePalette(display, f.caps, f.colors, &f.palette, 0);
    return f.palette;
}
#endif

#if RETAIL_ROUTINE == 0x5076c3
struct Group
{
    float values[6];
};
class GroupCursor
{
    int active, count, index, pad;
    char *base;
    Group *current;

  public:
    short Save();
    void Restore(short);
};
short GroupCursor::Save()
{
    struct
    {
        int code;
        char *ptr;
        int i, n;
        Group *group;
    } f;
    if (active)
    {
        f.ptr = base;
        for (f.i = 0; f.i < (count * 1); ++f.i, f.ptr += ((f.n + 1) * 24) & ~3)
        {
            f.group = (Group *)f.ptr;
            f.n = (int)f.group->values[4];
            if (f.group > current)
                break;
        }
        f.code = f.i << 8;
        f.code |= index + 1;
        return (short)f.code;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x507768
struct Group
{
    float values[6];
};
class GroupCursor
{
    int active, count, index, pad;
    char *base;
    Group *current;

  public:
    short Save();
    void Restore(short);
};
void GroupCursor::Restore(short saved)
{
    struct
    {
        int code;
        char *ptr;
        int i, n;
        Group *group;
    } f;
    if (saved)
    {
        active = 1;
        index = (saved & 255) - 1;
        f.code = (((unsigned)saved >> 8) & 255) - 1;
        f.ptr = base;
        f.group = (Group *)f.ptr;
        for (f.i = 0; f.i < (f.code * 1); ++f.i, f.ptr += ((f.n + 1) * 24) & ~3)
        {
            f.group = (Group *)f.ptr;
            f.n = (int)f.group->values[4];
        }
        f.group = (Group *)f.ptr;
        current = (Group *)((char *)f.group + index * 24 + 24);
    }
    else
        active = 0;
    return;
}
#endif
