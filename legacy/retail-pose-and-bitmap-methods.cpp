#pragma pack(1)
#if RETAIL_ROUTINE == 0x50972b
extern "C"
{
    extern const float matrixOne;
    double sin(double);
    double cos(double);
}
#pragma intrinsic(sin, cos)
inline void Field()
{
    return;
}
struct Vec
{
    float x, y, z;
};
struct Keyframe
{
    float time;
    Vec pos, axis;
    float angle;
};
struct Transform
{
    float m[16];
    void Identity();
    void Compose(Transform *);
    void Translate(Vec *);
    void RotateY(float);
    void Scale(float, float, float);
};
class ChannelPose
{
    char header[28];
    Transform initial;
    char gap[12];
    int index;
    char space[4];
    Keyframe *frames;
    char next[36];
    Transform output;

  public:
    Transform *Pose();
};
Transform *ChannelPose::Pose()
{
    struct
    {
        float angle;
        Vec pos;
        float z, y, x, t, s, c;
        Vec axis;
        Transform m;
    } f;
    f.pos = frames[index].pos;
    f.axis = frames[index].axis;
    f.angle = frames[index].angle;
    __asm {
 mov esi,this
 mov edi,this
 add edi,152
 add esi,28
 mov ecx,16
 rep movsd
    }
    f.m.Identity();
    Field();
    f.x = f.axis.x;
    f.y = f.axis.y;
    f.z = f.axis.z;
    Field();
    f.s = (float)sin(f.angle);
    Field();
    Field();
    f.c = (float)cos(f.angle);
    Field();
    f.t = matrixOne - f.c;
    f.m.m[0] = f.x * f.x * f.t + f.c;
    f.m.m[1] = f.y * f.x * f.t + (f.z) * f.s;
    f.m.m[2] = (f.t * (f.z) * f.x) - f.y * f.s;
    f.m.m[4] = f.y * f.x * f.t - (f.z) * f.s;
    f.m.m[5] = f.y * f.y * f.t + f.c;
    f.m.m[6] = (f.t * (f.z) * f.y) + f.x * f.s;
    f.m.m[8] = (f.t * (f.z) * f.x) + f.y * f.s;
    f.m.m[9] = (f.t * (f.z) * f.y) - f.x * f.s;
    f.m.m[10] = (f.z * f.z) * f.t + f.c;
    output.Compose(&f.m);
    output.Translate(&f.pos);
    output.RotateY(3.14159f);
    output.Scale(1.f, 1.f, -1.f);
    return &output;
}
#endif

#if RETAIL_ROUTINE == 0x5099b1
extern "C"
{
    extern const float matrixOne;
    double sin(double);
    double cos(double);
}
#pragma intrinsic(sin, cos)
inline void Field()
{
    return;
}
struct Vec
{
    float x, y, z;
};
struct Keyframe
{
    float time;
    Vec pos, axis;
    float angle;
};
struct Transform
{
    float m[16];
    void Identity();
    void Compose(Transform *);
    void Translate(Vec *);
    void RotateY(float);
    void Scale(float, float, float);
};
class SpatialPose
{
    char header[68];
    Transform initial;
    char gap[12];
    int index;
    char space[24];
    Keyframe *frames;
    char next[36];
    Transform output;

  public:
    Transform *Pose();
};
Transform *SpatialPose::Pose()
{
    struct
    {
        float angle;
        Vec pos;
        float z, y, x, t, s, c;
        Vec axis;
        Transform m;
    } f;
    f.pos = frames[index].pos;
    f.axis = frames[index].axis;
    f.angle = frames[index].angle;
    __asm {
 mov esi,this
 mov edi,this
 add edi,212
 add esi,68
 mov ecx,16
 rep movsd
    }
    f.m.Identity();
    Field();
    f.x = f.axis.x;
    f.y = f.axis.y;
    f.z = f.axis.z;
    Field();
    f.s = (float)sin(f.angle);
    Field();
    Field();
    f.c = (float)cos(f.angle);
    Field();
    f.t = matrixOne - f.c;
    f.m.m[0] = f.x * f.x * f.t + f.c;
    f.m.m[1] = f.y * f.x * f.t + (f.z) * f.s;
    f.m.m[2] = (f.t * (f.z) * f.x) - f.y * f.s;
    f.m.m[4] = f.y * f.x * f.t - (f.z) * f.s;
    f.m.m[5] = f.y * f.y * f.t + f.c;
    f.m.m[6] = (f.t * (f.z) * f.y) + f.x * f.s;
    f.m.m[8] = (f.t * (f.z) * f.x) + f.y * f.s;
    f.m.m[9] = (f.t * (f.z) * f.y) - f.x * f.s;
    f.m.m[10] = (f.z * f.z) * f.t + f.c;
    output.Compose(&f.m);
    output.Translate(&f.pos);
    output.RotateY(3.14159f);
    output.Scale(1.f, 1.f, -1.f);
    return &output;
}
#endif

#if RETAIL_ROUTINE == 0x49d733
extern "C"
{
    void releaseBitmapPixels(char **);
    void releaseBitmapSource(void **);
}
class BitmapSurface
{
    char *header;
    char pad[0x38];
    unsigned borrowed;
    char *pixels, *rows;
    char more[0x30];
    void *source;
    char gap[0x14];
    char *palette;
    void Detach();

  public:
    virtual ~BitmapSurface();
};
BitmapSurface::~BitmapSurface()
{
    if (source)
    {
        releaseBitmapPixels(&pixels);
        releaseBitmapSource(&source);
    }
    Detach();
    if (pixels && !((borrowed >> 0) & 1))
        delete[] pixels;
    if (rows && !((borrowed >> 1) & 1))
        delete[] rows;
    if (palette && !((borrowed >> 2) & 1))
        delete[] palette;
    if (header && !((borrowed >> 3) & 1))
        delete[] header;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x437726
class Button
{
    char pad[0x8c];

  public:
    void *graphic;
    void DrawBtn(char &);
};
struct DialEvent
{
    Button *button;
    char pad[24];
    int id;
    char space[8];
    unsigned flags;
};
struct DigitImage
{
    void *graphic;
    int id;
};
class DialPanel
{
    char pad[0x139];
    DigitImage images[10];
    char space[0x352];
    char digits[9];
    int offset;

  public:
    void Refresh(int, int);
    void DrawDigit(DialEvent *);
};
void DialPanel::DrawDigit(DialEvent *e)
{
    struct
    {
        char flags;
        char pad[3];
        int digit;
        Button *button;
    } f;
    f.button = e->button;
    f.flags = (char)e->flags;
    if (e->id >= 2200 && e->id <= 2202)
    {
        f.digit = (unsigned char)digits[e->id + offset - 2200] - 48;
        if (e->flags & 4)
        {
            ++f.digit;
            if (f.digit >= 10)
                f.digit = 0;
            f.button->graphic = images[f.digit].graphic;
            Refresh(0, 0);
        }
    }
    f.button->DrawBtn(f.flags);
    e->flags = (unsigned char)f.flags;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x49e644
struct Pixel
{
    unsigned value;
};
struct ColorColor
{
    int value;
};
class PixelSurface
{
  public:
    virtual void r0();
    virtual Pixel Read(int, int);
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual ColorColor Decode(Pixel);
    char pad[20];
    int xoff, yoff, l, t, r, b;
    char gap[20];
    void *bits;
    char gapPen[4];
    int penX, penY;
    char gapMode[0x3c];
    int mode;
    int Contains(int x, int y)
    {
        return (l <= x && r >= x && t <= y && b >= y) ? 1 : 0;
    }
    Pixel Blit(Pixel, Pixel, int);
    ColorColor ColorAtPen();
};
ColorColor PixelSurface::ColorAtPen()
{
    struct
    {
        ColorColor shade;
        int y, x;
    } f;
    f.x = xoff + penX;
    f.y = yoff + penY;
    if (bits && Contains(f.x, f.y))
    {
        return Decode(Read(f.x, f.y));
    }
    f.shade.value = -1;
    return f.shade;
}
#endif

#if RETAIL_ROUTINE == 0x49e7ee
struct Pixel
{
    unsigned value;
};
struct ColorColor
{
    int value;
};
class PixelSurface
{
  public:
    virtual void r0();
    virtual Pixel Read(int, int);
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual ColorColor Decode(Pixel);
    char pad[20];
    int xoff, yoff, l, t, r, b;
    char gap[20];
    void *bits;
    char gapPen[4];
    int penX, penY;
    char gapMode[0x3c];
    int mode;
    int Contains(int x, int y)
    {
        return (l <= x && r >= x && t <= y && b >= y) ? 1 : 0;
    }
    Pixel Blit(Pixel, Pixel, int);
    ColorColor PlotPen();
};
ColorColor PixelSurface::PlotPen()
{
    struct
    {
        ColorColor shade;
        int y, x, old;
        Pixel p;
    } f;
    f.old = mode;
    f.x = xoff + penX;
    f.y = yoff + penY;
    if (bits && Contains(f.x, f.y))
    {
        f.p = Read(f.x, f.y);
        f.shade = Decode(f.p);
        Blit(f.p, f.p, 1);
        return f.shade;
    }
    f.shade.value = -1;
    return f.shade;
}
#endif

#if RETAIL_ROUTINE == 0x49e8fe
struct Pixel
{
    unsigned value;
};
struct ColorColor
{
    int value;
};
class PixelSurface
{
  public:
    virtual void r0();
    virtual Pixel Read(int, int);
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual ColorColor Decode(Pixel);
    char pad[20];
    int xoff, yoff, l, t, r, b;
    char gap[20];
    void *bits;
    char gapPen[4];
    int penX, penY;
    char gapMode[0x3c];
    int mode;
    int Contains(int x, int y)
    {
        return (l <= x && r >= x && t <= y && b >= y) ? 1 : 0;
    }
    Pixel Blit(Pixel, Pixel, int);
    ColorColor PlotPoint(int x, int y);
};
ColorColor PixelSurface::PlotPoint(int x, int y)
{
    struct
    {
        ColorColor shade;
        int old;
        Pixel p;
    } f;
    f.old = mode;
    x += xoff;
    y += yoff;
    if (bits && Contains(x, y))
    {
        f.p = Read(x, y);
        Blit(f.p, f.p, 1);
        // Retail returns this local without assigning it on the successful draw path.
        return f.shade;
    }
    f.shade.value = -1;
    return f.shade;
}
#endif

#if RETAIL_ROUTINE == 0x4575ae
struct DiscMask
{
    unsigned char mask;
    char pad[30];
};
struct Config
{
    char fields[20];
    int edition;
};
extern "C"
{
    extern Config *requiredDiscConfig;
    extern DiscMask requiredDiscTable[];
    extern unsigned char availableDiscMask[1];
    unsigned char promptForRequiredDisc(unsigned char, unsigned char);
};
inline void Field()
{
    return;
}
extern "C" unsigned char checkRequiredMedia(int *p, unsigned char prompt)
{
    struct
    {
        unsigned char result;
        char pad[3];
        unsigned char mask;
        char gap[3];
    } f;
    if (*p == -1)
        return 0;
    Field();
    if (requiredDiscConfig->edition == 3)
    {
        f.mask = requiredDiscTable[*p].mask;
        ++p;
        while (*p != -1)
        {
            f.mask &= requiredDiscTable[*p].mask;
            ++p;
        }
    }
    else
        f.mask = 1;
    if (!f.mask)
        return 0;
    if (!(f.mask & (1 * availableDiscMask[0])))
        f.result = promptForRequiredDisc(f.mask, prompt);
    else
        f.result = 0;
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x42cf1e
class Window
{
  public:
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
    virtual void Paint();
    int IsVisible();
    char pad[40];
    unsigned flags;
};
class Canvas
{
  public:
    void Image(int, int, Canvas *);
};
class WinMan
{
  public:
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
struct ScreenState
{
    char data[33];
    unsigned char enabled;
};
extern "C"
{
    extern ScreenState *restoreState;
    extern WinMan *graphicsWinMan;
}
inline int Enabled()
{
    return restoreState->enabled;
}
class RestorePanel : public Window
{
    char gap[0x1ee];
    Canvas *bitmap;
    char more[128];
    int pending;

  public:
    void Update(int);
};
void RestorePanel::Update(int)
{
    if (IsVisible() && !(flags & 2))
        Paint();
    else if (!IsVisible() && (flags & 2) && Enabled() && bitmap && pending)
    {
        Canvas *s = graphicsWinMan->BeginPaint(0);
        s->Image(0, 0, bitmap);
        graphicsWinMan->EndPaint();
        pending = 0;
    }
    return;
}
#endif
