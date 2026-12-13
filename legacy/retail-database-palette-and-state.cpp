#pragma pack(1)
#if RETAIL_ROUTINE == 0x494d70
class Window;
extern "C" char controlCaption[];
class Button
{
  public:
    virtual ~Button();
    char before[0x4c];
    unsigned char red, green, blue;
    char rest[0xff - 0x53];
    Button(char *, int, int, int, int, Window *, int, unsigned long, char *, char *, int, signed char *, int, int, int,
           int);
};
class ImageButton : public Button
{
    char pad[8];
    int fields[7], selection;
    char pressed;

  public:
    ImageButton(int, int, int, int, Window *);
};
ImageButton::ImageButton(int x, int y, int w, int h, Window *p)
    : Button(controlCaption, x, y, w, h, p, -1, 0x280, 0, 0, 0, 0, 0, 0, 0, 0)
{
    fields[0] = 0;
    fields[1] = 0;
    fields[2] = 0;
    fields[3] = 0;
    fields[4] = 0;
    fields[5] = 0;
    fields[6] = 0;
    selection = -1;
    pressed = 0;
    blue = 0;
    green = 0;
    red = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4985d3
struct CriticalSection
{
    char storage[24];
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CriticalSection *);
class CReObject
{
  public:
    CReObject();
    ~CReObject();
    char pad[16];
};
class ResourceBase : public CReObject
{
  public:
    ResourceBase()
    {
        return;
    }
    ~ResourceBase();
};
class FileBase : public ResourceBase
{
  public:
    FileBase()
    {
        return;
    }
    ~FileBase();
};
class Database : public FileBase
{
    char *tag;
    int reserved;
    unsigned short flags;
    char *items, *buffers;
    CriticalSection lock;

  public:
    Database(unsigned short);
};
Database::Database(unsigned short f)
{
    tag = new char[4];
    tag[0] = 68;
    tag[1] = 66;
    tag[2] = 83;
    tag[3] = 0;
    flags = f;
    items = new char[0x2040];
    buffers = new char[0x8c00];
    InitializeCriticalSection(&lock);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46e849
extern "C" int abs(int);
typedef unsigned char Byte;
struct Marker
{
    char pre[24];
    int x, y;
    Byte index;
    char more[25];
};
struct MarkerBoard
{
    char pre[0x115];
    int tolerance, count;
    char more[0x548 - 0x11d];
    Marker markers[3];
    void Locate(Marker *, int *, int *);
    int State();
};
int MarkerBoard::State()
{
    struct
    {
        int y, x;
        Byte result;
        char pad[3];
        int i, code[3];
        Marker *m;
    } f;
    f.m = markers;
    for (f.i = 0; f.i < count; ++f.i, ++f.m)
    {
        Locate(f.m, &f.x, &f.y);
        if (abs(f.m->x - f.x) <= tolerance && abs(f.m->y - f.y) <= tolerance)
            f.code[f.i] = f.m->index;
        else
            break;
    }
    if (f.code[0] == 0)
        f.i = 0;
    if (f.code[1] == 3)
        f.i = 0;
    f.result = 0;
    if (count == f.i)
    {
        f.result = f.code[2] - 6;
        if (f.code[0] == 2)
            f.result = f.result | 16;
        f.result = ((f.code[1] - 3) << 6) | f.result;
    }
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x41bbd0
extern "C" void *memset(void *, int, unsigned int);
struct Status
{
    unsigned char type;
    short value, x, y, flags;
    char tail[8];
};
struct Settings
{
    char pad[132];
    int initial, value;
    char gap[8];
    int maxX, x, rangeX, drag, maxY, y, rangeY, flags;
    char tail[36];
    int type;
    void Restore(Status *);
};
void Settings::Restore(Status *s)
{
    if (s->type == type)
    {
        value = s->value;
        x = s->x;
        y = s->y;
        flags = s->flags;
    }
    else
    {
        memset(s, 0, sizeof(Status));
        value = initial;
        x = 0;
        y = 0;
        flags = 0;
    }
    rangeX = (maxX - x > 0 ? maxX - x : 0);
    rangeY = (maxY - y > 0 ? maxY - y : 0);
    drag = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4b532f
typedef unsigned char Byte;
struct RGB
{
    Byte r, g, b;
};
struct Color555
{
    unsigned short blue : 5, green : 5, red : 5, pad : 1;
    unsigned short unused;
};
struct Display
{
    char pad[148];
    Color555 *table;
    void Palette(RGB *, int, int);
};
void Display::Palette(RGB *source, int first, int count)
{
    if (!table)
        table = new Color555[256];
    for (int i = first; i < (count * 1) + first; ++i)
    {
        table[i].red = source[i].r / 2;
        table[i].green = source[i].g / 2;
        table[i].blue = source[i].b / 2;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x444fb1
extern "C" float edgeZero;
struct Quad
{
    char pad[32];
    float slopes[4], offsets[4];
    int Contains(int, int);
};
int Quad::Contains(int x, int y)
{
    struct
    {
        float a, b, c, d;
    } f;
    f.a = x * slopes[0] + offsets[0] - y;
    f.b = y * slopes[1] + offsets[1] - x;
    f.c = x * slopes[2] + offsets[2] - y;
    f.d = y * slopes[3] + offsets[3] - x;
    if (!(f.a > edgeZero || f.c < edgeZero || f.b < edgeZero || f.d > edgeZero))
        return 1;
    return 0;
}
#endif
