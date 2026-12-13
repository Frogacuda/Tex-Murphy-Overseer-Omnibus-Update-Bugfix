#pragma pack(1)
#if RETAIL_ROUTINE == 0x4267e2
struct ThumbPixels
{
    int data[0x310];
};
struct ThumbPalette
{
    int data[256];
};
struct ThumbImage
{
    char fields[0x10];
    int depth;
    char pad[0x30];
    ThumbPixels *pixels;
    char more[0x4c];
    ThumbPalette *palette;
};
struct ThumbGraphics
{
    char pad[0x1c];
    ThumbImage *screen;
};
struct ThumbSlot
{
    short id;
    ThumbPixels *pixels;
    ThumbPalette *palette;
    unsigned char used;
};
struct ThumbLoader
{
    char data[48];
    ThumbLoader(char *, char *, int);
    ~ThumbLoader();
    ThumbImage *Load(int, int);
};
extern "C"
{
    extern ThumbGraphics *thumbGraphics;
    extern char _TravelThumbnailsFormat[], _TravelThumbnailsPath[];
    int sprintf(char *, const char *, ...);
    void *memcpy(void *, const void *, unsigned);
}
inline void Field()
{
    return;
}
class TravelThumbnails
{
    ThumbSlot *Find(int);
    ThumbSlot *Allocate();
    void Attach(ThumbSlot *);

  public:
    void Load(int);
};
void TravelThumbnails::Load(int id)
{
    if (!Find(id))
    {
        struct
        {
            ThumbImage *image;
            char path[16];
            ThumbSlot *slot;
        } f;
        f.slot = Find(-1);
        if (!f.slot)
        {
            f.slot = Allocate();
            Attach(f.slot);
        }
        f.slot->used = 1;
        f.slot->id = (short)id;
        sprintf(f.path, _TravelThumbnailsFormat, id);
        ThumbLoader loader(_TravelThumbnailsPath, f.path, 0);
        Field();
        Field();
        f.image = loader.Load(1, thumbGraphics->screen->depth);
        Field();
        // Copy the DVD bitmap pixels as 32-bit words.
        __asm {
mov eax,f.image
mov ecx,f.slot
mov edi,[ecx]ThumbSlot.pixels
mov esi,[eax]ThumbImage.pixels
mov ecx,SIZE ThumbPixels / 4
rep movsd
        }
        Field();
        // Copy the DVD bitmap palette as 32-bit words.
        __asm {
mov eax,f.image
mov ecx,f.slot
mov edi,[ecx]ThumbSlot.palette
mov esi,[eax]ThumbImage.palette
mov ecx,SIZE ThumbPalette / 4
rep movsd
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x462f98
struct ThumbPixels
{
    int data[0x310];
};
struct ThumbPalette
{
    int data[256];
};
struct ThumbImage
{
    char fields[0x10];
    int depth;
    char pad[0x30];
    ThumbPixels *pixels;
    char more[0x4c];
    ThumbPalette *palette;
};
struct ThumbGraphics
{
    char pad[0x1c];
    ThumbImage *screen;
};
struct ThumbSlot
{
    short id;
    ThumbPixels *pixels;
    ThumbPalette *palette;
    unsigned char used;
};
struct ThumbLoader
{
    char data[48];
    ThumbLoader(char *, char *, int);
    ~ThumbLoader();
    ThumbImage *Load(int, int);
};
extern "C"
{
    extern ThumbGraphics *thumbGraphics;
    extern char _ItemThumbnailsFormat[], _ItemThumbnailsPath[];
    int sprintf(char *, const char *, ...);
    void *memcpy(void *, const void *, unsigned);
}
inline void Field()
{
    return;
}
class ItemThumbnails
{
    ThumbSlot *Find(int);
    ThumbSlot *Allocate();
    void Attach(ThumbSlot *);

  public:
    void Load(int);
};
void ItemThumbnails::Load(int id)
{
    if (!Find(id))
    {
        struct
        {
            ThumbImage *image;
            char path[16];
            ThumbSlot *slot;
        } f;
        f.slot = Find(-1);
        if (!f.slot)
        {
            f.slot = Allocate();
            Attach(f.slot);
        }
        f.slot->used = 1;
        f.slot->id = (short)id;
        sprintf(f.path, _ItemThumbnailsFormat, id);
        ThumbLoader loader(_ItemThumbnailsPath, f.path, 0);
        Field();
        Field();
        f.image = loader.Load(1, thumbGraphics->screen->depth);
        Field();
        // Copy the DVD bitmap pixels as 32-bit words.
        __asm {
mov eax,f.image
mov ecx,f.slot
mov edi,[ecx]ThumbSlot.pixels
mov esi,[eax]ThumbImage.pixels
mov ecx,SIZE ThumbPixels / 4
rep movsd
        }
        Field();
        // Copy the DVD bitmap palette as 32-bit words.
        __asm {
mov eax,f.image
mov ecx,f.slot
mov edi,[ecx]ThumbSlot.palette
mov esi,[eax]ThumbImage.palette
mov ecx,SIZE ThumbPalette / 4
rep movsd
        }
    }
}
#endif
