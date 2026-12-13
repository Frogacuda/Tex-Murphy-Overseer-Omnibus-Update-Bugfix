#pragma pack(1)
#if RETAIL_ROUTINE == 0x4eae2d
struct Position
{
    float x, y, z;
};
inline void initPosition()
{
    return;
}
struct SoundDevice;
struct SoundOps
{
    void *slots[16];
    int(__stdcall *Move)(SoundDevice *, Position *);
};
struct SoundDevice
{
    SoundOps *ops;
};
struct SourceLocation
{
    char prefix[56];
    int id;
};
struct SoundSource
{
    char prefix[0x40a4];
    int live;
    unsigned *flags;
    SourceLocation *location;
    char pad[24];
    SoundDevice *device;
};
struct AudioScene
{
    void GetPosition(int, Position *);
};
struct ActiveSources
{
    char pad[12];
    SoundSource *sources[10];
    void Update(AudioScene *);
};
void ActiveSources::Update(AudioScene *scene)
{
    struct
    {
        SoundSource *source;
        Position copy;
        int i;
        Position position;
    } f;
    initPosition();
    for (f.i = 0; f.i < 10; ++f.i)
    {
        f.source = sources[f.i];
        if (f.source && f.source->live == 1 && (*f.source->flags & 2) && f.source->location->id != -1)
        {
            scene->GetPosition(f.source->location->id, &f.position);
            f.copy.x = f.position.x;
            f.copy.y = f.position.y;
            f.copy.z = f.position.z;
            f.source->device->ops->Move(f.source->device, &f.copy);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46cccc
struct Pixel
{
    unsigned value;
};
struct PaintCanvas
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual Pixel Color(int, int, int);
    char pad[0x5a];
    unsigned short unused : 3, enabled : 1, mode : 4, rest : 8;
    char gap[0x74];
    unsigned key;
    void ApplyMode(int, int);
    void EnableKey()
    {
        int old = enabled;
        enabled = 1;
        ApplyMode(mode, -1);
        return;
    }
    void SetKey(unsigned n)
    {
        key = n;
        return;
    }
};
struct PaintService
{
    char pad[0x1c];
    PaintCanvas *current;
    PaintCanvas *Canvas()
    {
        return current;
    }
};
extern "C" PaintService *paintService;
struct PaintDialog
{
    void BasePaint();
    void Draw();
    void Paint();
};
void PaintDialog::Paint()
{
    PaintCanvas *canvas = paintService->Canvas();
    canvas->EnableKey();
    canvas->SetKey(canvas->Color(252, 0, 252).value);
    BasePaint();
    Draw();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x465bc0
struct Pixel
{
    unsigned value;
};
struct PaintCanvas
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual Pixel Color(int, int, int);
};
struct PaintService
{
    char pad[28];
    PaintCanvas *current;
    PaintCanvas *Canvas()
    {
        return current;
    }
};
extern "C" PaintService *paintService;
extern "C" void *Alloc(unsigned);
struct PaletteTable
{
    void *data;
    Pixel colors[70];
    int selection;
    PaletteTable();
};
PaletteTable::PaletteTable()
{
    struct
    {
        unsigned color;
        int index;
    } f;
    selection = -1;
    data = Alloc(1024);
    f.color = paintService->Canvas()->Color(0, 148, 252).value;
    colors[0].value = paintService->Canvas()->Color(0, 192, 0).value;
    for (f.index = 1; f.index < 70; ++f.index)
        colors[f.index].value = f.color;
    return;
}
#endif
