#pragma pack(1)
#if RETAIL_ROUTINE == 0x48fce6
#define BUILD_RECT(dst, x1, y1, x2, y2, normalize, xAscending, yAscending)                                             \
    {                                                                                                                  \
        if (normalize)                                                                                                 \
        {                                                                                                              \
            if (xAscending)                                                                                            \
            {                                                                                                          \
                dst.l = x1;                                                                                            \
                dst.r = x2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.l = x2;                                                                                            \
                dst.r = x1;                                                                                            \
            }                                                                                                          \
            if (yAscending)                                                                                            \
            {                                                                                                          \
                dst.t = y1;                                                                                            \
                dst.b = y2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.t = y2;                                                                                            \
                dst.b = y1;                                                                                            \
            }                                                                                                          \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            dst.l = x1;                                                                                                \
            dst.r = x2;                                                                                                \
            dst.t = y1;                                                                                                \
            dst.b = y2;                                                                                                \
        }                                                                                                              \
        Field();                                                                                                       \
    }
struct Rect
{
    int l, t, r, b;
};
struct Shade
{
    unsigned value;
};
struct Window;
class Canvas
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
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    void Mode(int, int);
    void Draw(int, int, int, int);
};
struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
inline void Field()
{
    return;
}
struct BorderFrame
{
    int bottomTop, screenBottom, rightStart, rightTop, rightBottom, leftTop, leftEnd, leftBottom, topEnd;
    int expandL, expandT, expandR, expandB;
    Rect outline;
    int oldOff, oldOn;
    Rect stroke, view;
    Shade gray, black;
    Rect right;
    int screenRight;
    Rect top, left;
    Canvas *s;
    Rect bottom;
};
class PuzzleFrame
{
    char pad[20];
    Rect box;

  public:
    void DrawBorder();
};
void PuzzleFrame::DrawBorder()
{
    BorderFrame f;
    Field();
    Field();
    if (graphicsWinMan->screen->width == 640)
        return;
    Field();
    Field();
    f.screenRight = graphicsWinMan->screen->width - 1;
    Field();
    Field();
    f.topEnd = box.t - 1;
    BUILD_RECT(f.top, 0, 0, f.screenRight, f.topEnd, 1, (0) < (f.screenRight), (0) < (f.topEnd));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.leftBottom = box.b;
    f.leftEnd = box.l - 1;
    f.leftTop = box.t;
    BUILD_RECT(f.left, 0, f.leftTop, f.leftEnd, f.leftBottom, 1, (0) < (f.leftEnd),
               (f.leftTop * 1) < (f.leftBottom + 0));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.rightBottom = box.b;
    f.rightTop = box.t;
    f.rightStart = box.r + 1;
    BUILD_RECT(f.right, f.rightStart, f.rightTop, f.screenRight, f.rightBottom, 1,
               (f.rightStart * 1) < (f.screenRight + 0), ((f.rightTop) * 1) < (f.rightBottom));
    Field();
    Field();
    Field();
    Field();
    f.screenBottom = graphicsWinMan->screen->height - 1;
    f.bottomTop = box.b + 1;
    BUILD_RECT(f.bottom, 0, f.bottomTop, f.screenRight, f.screenBottom, 1, (0) < (f.screenRight),
               ((f.bottomTop) * 1) < (f.screenBottom));
    f.s = graphicsWinMan->BeginPaint(0);
    f.s->Color(&f.black, 0, 0, 0);
    f.oldOn = f.s->fill;
    f.s->fill = 1;
    Field();
    f.s->Mode(0, -1);
    f.s->Draw(f.top.l, f.top.t, f.top.r, f.top.b);
    f.s->Draw(f.left.l, f.left.t, f.left.r, f.left.b);
    f.s->Draw(f.right.l, f.right.t, f.right.r, f.right.b);
    f.s->Draw(f.bottom.l, f.bottom.t, f.bottom.r, f.bottom.b);
    f.oldOff = f.s->fill;
    f.s->fill = 0;
    Field();
    f.s->Color(&f.gray, 32, 32, 32);
    f.view = box;
    Field();
    f.expandB = f.view.b + 1;
    f.expandR = f.view.r + 1;
    f.expandT = f.view.t - 1;
    f.expandL = f.view.l - 1;
    BUILD_RECT(f.outline, f.expandL, f.expandT, f.expandR, f.expandB, 1, ((f.expandL) * 1) < (f.expandR),
               ((f.expandT) * 1) < (f.expandB));
    f.stroke = f.outline;
    Field();
    f.s->Draw(f.stroke.l, f.stroke.t, f.stroke.r, f.stroke.b);
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46cd72
#define BUILD_RECT(dst, x1, y1, x2, y2, normalize, xAscending, yAscending)                                             \
    {                                                                                                                  \
        if (normalize)                                                                                                 \
        {                                                                                                              \
            if (xAscending)                                                                                            \
            {                                                                                                          \
                dst.l = x1;                                                                                            \
                dst.r = x2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.l = x2;                                                                                            \
                dst.r = x1;                                                                                            \
            }                                                                                                          \
            if (yAscending)                                                                                            \
            {                                                                                                          \
                dst.t = y1;                                                                                            \
                dst.b = y2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.t = y2;                                                                                            \
                dst.b = y1;                                                                                            \
            }                                                                                                          \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            dst.l = x1;                                                                                                \
            dst.r = x2;                                                                                                \
            dst.t = y1;                                                                                                \
            dst.b = y2;                                                                                                \
        }                                                                                                              \
        Field();                                                                                                       \
    }
struct Rect
{
    int l, t, r, b;
};
struct Shade
{
    unsigned value;
};
struct Window;
class Canvas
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
    virtual void v9(); /* VC4 passes the address of the four-byte color result explicitly. */
    virtual Shade *Color(Shade *, int, int, int);
    char prefix[4];
    int width, height;
    char pad[0x48];
    int fill;
    void Mode(int, int);
    void Draw(int, int, int, int);
};
struct WinMan
{
    char pad[28];
    Canvas *screen;
    Canvas *BeginPaint(Window *);
    void EndPaint();
};
extern "C" WinMan *graphicsWinMan;
inline void Field()
{
    return;
}
struct BorderFrame
{
    int bottomTop, screenBottom, rightStart, rightTop, rightBottom, leftTop, leftEnd, leftBottom, topEnd;
    int expandL, expandT, expandR, expandB;
    Rect outline;
    int oldOff, oldOn;
    Rect stroke, view;
    Shade gray, black;
    Rect right;
    int screenRight;
    Rect top, left;
    Canvas *s;
    Rect bottom;
};
class DialogFrame
{
    char pad[20];
    Rect box;

  public:
    void DrawBorder();
};
void DialogFrame::DrawBorder()
{
    BorderFrame f;
    Field();
    Field();
    if (graphicsWinMan->screen->width == 640)
        return;
    Field();
    Field();
    f.screenRight = graphicsWinMan->screen->width - 1;
    Field();
    Field();
    f.topEnd = box.t - 1;
    BUILD_RECT(f.top, 0, 0, f.screenRight, f.topEnd, 1, (0) < (f.screenRight), (0) < (f.topEnd));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.leftBottom = box.b;
    f.leftEnd = box.l - 1;
    f.leftTop = box.t;
    BUILD_RECT(f.left, 0, f.leftTop, f.leftEnd, f.leftBottom, 1, (0) < (f.leftEnd), f.leftTop < (f.leftBottom + 0));
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    f.rightBottom = box.b;
    f.rightTop = box.t;
    f.rightStart = box.r + 1;
    BUILD_RECT(f.right, f.rightStart, f.rightTop, f.screenRight, f.rightBottom, 1,
               (f.rightStart * 1) < (f.screenRight + 0), ((f.rightTop) * 1) < (f.rightBottom));
    Field();
    Field();
    Field();
    Field();
    f.screenBottom = graphicsWinMan->screen->height - 1;
    f.bottomTop = box.b + 1;
    BUILD_RECT(f.bottom, 0, f.bottomTop, f.screenRight, f.screenBottom, 1, (0) < (f.screenRight),
               ((f.bottomTop) * 1) < (f.screenBottom));
    f.s = graphicsWinMan->BeginPaint(0);
    f.s->Color(&f.black, 0, 0, 0);
    f.oldOn = f.s->fill;
    f.s->fill = 1;
    Field();
    f.s->Mode(0, -1);
    f.s->Draw(f.top.l, f.top.t, f.top.r, f.top.b);
    f.s->Draw(f.left.l, f.left.t, f.left.r, f.left.b);
    f.s->Draw(f.right.l, f.right.t, f.right.r, f.right.b);
    f.s->Draw(f.bottom.l, f.bottom.t, f.bottom.r, f.bottom.b);
    f.oldOff = f.s->fill;
    f.s->fill = 0;
    Field();
    f.s->Color(&f.gray, 32, 32, 32);
    f.view = box;
    Field();
    f.expandB = f.view.b + 1;
    f.expandR = f.view.r + 1;
    f.expandT = f.view.t - 1;
    f.expandL = f.view.l - 1;
    BUILD_RECT(f.outline, f.expandL, f.expandT, f.expandR, f.expandB, 1, ((f.expandL) * 1) < (f.expandR),
               ((f.expandT) * 1) < (f.expandB));
    f.stroke = f.outline;
    Field();
    f.s->Draw(f.stroke.l, f.stroke.t, f.stroke.r, f.stroke.b);
    graphicsWinMan->EndPaint();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x508c19
inline void Field()
{
    return;
}
struct Vector4
{
    float x, y, z, w;
};
extern "C" Vector4 *VectorMatrix(Vector4 *out, const Vector4 *v, const float *m)
{
    Vector4 r;
    Field();
    r.w = 1.0f;
    Field();
    r.x = v->z * ((const volatile float &)m[8]) +
          (((const volatile float &)m[4]) * v->y + v->x * ((const volatile float &)m[0])) + m[12];
    r.y = ((const volatile float &)m[5]) * ((const volatile float &)v->y) + v->z * m[9] +
          ((const volatile float &)m[1]) * ((const volatile float &)v->x) + m[13];
    r.z = v->y * ((const volatile float &)m[6]) + m[2] * v->x + ((const volatile float &)m[10]) * v->z + m[14];
    r.w = v->x * m[3] + v->z * ((const volatile float &)m[11]) + ((const volatile float &)m[7]) * v->y + m[15];
    *out = r;
    return out;
}
#endif

#if RETAIL_ROUTINE == 0x508d1b
inline void Field()
{
    return;
}
struct Vector4
{
    float x, y, z, w;
};
extern "C" Vector4 *MatrixVector(Vector4 *out, const float *m, const Vector4 *v)
{
    Vector4 r;
    Field();
    r.w = 1.0f;
    Field();
    r.x = ((const volatile float &)m[0]) * v->x +
          (v->z * ((const volatile float &)m[2]) + (double)(v->y * ((const volatile float &)m[1]))) + m[3];
    r.y = m[4] * v->x + (m[5] * v->y + (double)(m[6] * v->z)) + m[7];
    r.z = v->x * m[8] + (double)(((const volatile float &)m[10]) * ((const volatile float &)v->z)) +
          ((const volatile float &)m[9]) * ((const volatile float &)v->y) + m[11];
    r.w = (double)(v->x * ((const volatile float &)m[12])) +
          ((double)(((const volatile float &)m[14]) * ((const volatile float &)v->z)) +
           (double)(v->y * ((const volatile float &)m[13]))) +
          m[15];
    *out = r;
    return out;
}
#endif

#if RETAIL_ROUTINE == 0x508f2e
inline void Field()
{
    return;
}
struct Vector4
{
    float x, y, z, w;
};
extern "C" Vector4 *PointMatrix(Vector4 *out, const Vector4 *v, const float *m)
{
    Vector4 r;
    Field();
    r.w = 1.0f;
    Field();
    r.x = (double)(((const volatile float &)m[4]) * v->y) +
          (double)(((const volatile float &)m[0]) * ((const volatile float &)v->x)) +
          (double)(((const volatile float &)m[8]) * v->z) + m[12];
    r.y = v->x * m[1] + (double)(m[9] * v->z) + v->y * ((const volatile float &)m[5]) + m[13];
    r.z = m[2] * v->x + (double)(v->z * ((const volatile float &)m[10])) +
          (double)(v->y * ((const volatile float &)m[6])) + m[14];
    r.w =
        (double)(v->z * ((const volatile float &)m[11])) + m[3] * v->x + v->y * ((const volatile float &)m[7]) + m[15];
    *out = r;
    return out;
}
#endif

#if RETAIL_ROUTINE == 0x44f501
typedef unsigned char Byte;
inline void Field()
{
    return;
}
struct AudioBank
{
    void *Find(int);
};
struct Mixer
{
    int Attach(void *, int, int);
    void SetVolume(int, float);
    void Start(int);
};
struct AudioConfig
{
    char pad[29];
    int volume, mute;
    char mid[224];
    int disabled;
    char toEnabled[60];
    int enabled;
    int Disabled()
    {
        return disabled;
    }
    int Muted()
    {
        return mute;
    }
    int Level()
    {
        if (Disabled() || Muted())
            return 0;
        return volume;
    }
};
extern "C"
{
    extern AudioConfig *soundSettings;
    extern AudioBank *soundBank;
    extern Mixer *mixer;
    extern int soundSlots[];
    extern double volumeScale;
}
struct AudioScript
{
    char pre[20];
    Byte *cursor;
    Byte Decode(int);
    void PlayRepeated();
};
void AudioScript::PlayRepeated()
{
    struct
    {
        Byte *countArg;
        Byte *arg;
        int slot;
        Byte id;
        char gap[3];
        void *sample;
        int volume, count;
    } f;
    f.arg = cursor++;
    Field();
    f.id = Decode(*f.arg);
    f.countArg = cursor++;
    Field();
    f.count = *f.countArg;
    Field();
    if (soundSettings->enabled)
    {
        if (!f.count)
            f.count = -1;
        f.sample = soundBank->Find(f.id);
        if (!f.sample)
            return;
        f.slot = mixer->Attach(f.sample, f.count, -1);
        if (f.slot >= 0)
        {
            soundSlots[f.slot] = f.id;
            Field();
            if (soundSettings->disabled || soundSettings->Muted())
                f.volume = 0;
            else
            {
                f.volume = soundSettings->volume;
                Field();
            }
            mixer->SetVolume(f.slot, (float)((double)(float)f.volume / volumeScale));
            mixer->Start(f.slot);
        }
    }
    return;
}
#endif
