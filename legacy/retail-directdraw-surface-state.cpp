#pragma pack(1)
#if RETAIL_ROUTINE == 0x4f9f6a
struct Surface;
struct Rect
{
    int left, top, right, bottom;
};
struct SurfaceMethods
{
    void *unused[12];
    long(__stdcall *dirty)(Surface *, int, Rect *, unsigned);
    void *more[11];
    long(__stdcall *lost)(Surface *);
};
struct Surface
{
    SurfaceMethods *methods;
};
struct SurfaceSlot
{
    int flags;
    Surface *surface;
    char reserved[24];
};
struct TextureSet
{
    virtual void Release();
    char reserved[0xc6c];
    SurfaceSlot slots[256];
    int count;
    void Reset();
    long Check();
};
long TextureSet::Check()
{
    long result = 0;
    int index;
    for (index = 0; count > index; ++index)
    {
        result = slots[index].surface->methods->lost(slots[index].surface);
        if (result != 0)
        {
            Reset();
            Release();
            result = 0x887601c2;
            break;
        }
    }
    return result;
}
#endif

#if RETAIL_ROUTINE == 0x4fb1f3
struct Surface;
struct Rect
{
    int left, top, right, bottom;
};
struct SurfaceMethods
{
    void *unused[12];
    long(__stdcall *dirty)(Surface *, int, Rect *, unsigned);
    void *more[11];
    long(__stdcall *lost)(Surface *);
};
struct Surface
{
    SurfaceMethods *methods;
};
struct DisplaySurface
{
    int reserved;
    long status;
    char pad[20];
    int mode;
    char pad2[0x150];
    Surface *surface;
    char pad3[0x34];
    int width, height;
    long Update(int);
};
long DisplaySurface::Update(int flags)
{
    if (flags & 1)
    {
        unsigned options = 1;
        Rect rect;
        if (mode == 1)
            options |= 2;
        rect.left = 0;
        rect.top = 0;
        rect.right = width;
        rect.bottom = height;
        status = surface->methods->dirty(surface, 1, &rect, options);
    }
    else
    {
        ;
    }
    return status;
}
#endif
