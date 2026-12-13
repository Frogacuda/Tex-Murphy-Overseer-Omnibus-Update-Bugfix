#pragma pack(1)
#if RETAIL_ROUTINE == 0x50852a
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)
inline void CompleteInline()
{
    return;
}
inline float RotationCos(float angle)
{
    return (float)cos(angle);
}
inline float RotationSin(float angle)
{
    return (float)sin(angle);
}
struct Matrix4
{
    float value[16];
    Matrix4();
    void Compose(Matrix4 *);
    Matrix4 *RotateX(float);
};
Matrix4 *Matrix4::RotateX(float angle)
{
    float c, s;
    Matrix4 m;
    CompleteInline();
    CompleteInline();
    c = (float)cos(angle);
    CompleteInline();
    CompleteInline();
    s = (float)sin(angle);
    CompleteInline();
    m.value[5] = c;
    m.value[6] = -s;
    m.value[9] = s;
    m.value[10] = c;
    Compose(&m);
    return this;
}
#endif

#if RETAIL_ROUTINE == 0x5085a2
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)
inline void CompleteInline()
{
    return;
}
inline float RotationCos(float angle)
{
    return (float)cos(angle);
}
inline float RotationSin(float angle)
{
    return (float)sin(angle);
}
struct Matrix4
{
    float value[16];
    Matrix4();
    void Compose(Matrix4 *);
    Matrix4 *RotateY(float);
};
Matrix4 *Matrix4::RotateY(float angle)
{
    float c, s;
    Matrix4 m;
    CompleteInline();
    CompleteInline();
    c = (float)cos(angle);
    CompleteInline();
    CompleteInline();
    s = (float)sin(angle);
    CompleteInline();
    m.value[0] = c;
    m.value[2] = -s;
    m.value[8] = s;
    m.value[10] = c;
    Compose(&m);
    return this;
}
#endif

#if RETAIL_ROUTINE == 0x50861a
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)
inline void CompleteInline()
{
    return;
}
inline float RotationCos(float angle)
{
    return (float)cos(angle);
}
inline float RotationSin(float angle)
{
    return (float)sin(angle);
}
struct Matrix4
{
    float value[16];
    Matrix4();
    void Compose(Matrix4 *);
    Matrix4 *RotateZ(float);
};
Matrix4 *Matrix4::RotateZ(float angle)
{
    float c, s;
    Matrix4 m;
    CompleteInline();
    CompleteInline();
    c = (float)cos(angle);
    CompleteInline();
    CompleteInline();
    s = (float)sin(angle);
    CompleteInline();
    m.value[0] = c;
    m.value[1] = -s;
    m.value[4] = s;
    m.value[5] = c;
    Compose(&m);
    return this;
}
#endif

#if RETAIL_ROUTINE == 0x41f8cb
struct ListTarget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void OnKey(int);
};
struct KeyDialog
{
    ListTarget *Find(int);
    void BaseKey(int);
    void OnKey(int);
};
void KeyDialog::OnKey(int key)
{
    if (key == 38 || key == 40 || key == 33 || key == 34)
    {
        Find(0x804)->OnKey(key);
        return;
    }
    BaseKey(key);
}
#endif

#if RETAIL_ROUTINE == 0x44412e
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(memset, strcpy)
struct NamedEntry
{
    char active;
    char name[96];
    char flag;
    char rest[158];
    void Finish(int);
    void SetName(char *text)
    {
        if (text)
        {
            strcpy(name, text);
        }
        else
        {
            name[0] = 0;
        }
    }
    void Init(char *, char);
    void SetFlag(char v)
    {
        flag = v;
    }
};
void NamedEntry::Init(char *text, char value)
{
    memset(this, 0, sizeof(*this));
    active = 1;
    SetName(text);
    SetFlag(value);
    Finish(0);
}
#endif

#if RETAIL_ROUTINE == 0x4142d0
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
extern "C" void *AllocateScriptStorage(unsigned);
struct ScriptStorage
{
    char first;
    char prefix[14];
    char flag15;
    void *buffer;
    unsigned cursor;
    char reserved[8];
    char flag32, flag33, flag34, pad35, flag36, flag37;
    char remaining[0x991 - 38];
    char last;
    ScriptStorage();
};
ScriptStorage::ScriptStorage()
{
    memset(this, 0, 0x992);
    buffer = AllocateScriptStorage(22000);
    cursor = 0;
    first = 0;
    flag32 = 0;
    flag33 = 0;
    flag34 = 0;
    flag37 = 0;
    flag15 = 0;
    flag36 = 0;
    last = 0;
}
#endif

#if RETAIL_ROUTINE == 0x503a0b
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
extern "C" float motionThreshold;
inline void Done()
{
    return;
}
inline float Abs(float f)
{
    return (float)fabs(f);
}
struct Displacement
{
    float x, y, z;
    void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
struct MatrixPart
{
    void Move(Displacement *);
};
struct MotionObject
{
    char prefix[96];
    MatrixPart part;
    void Update();
    void Offset(float);
};
void MotionObject::Offset(float distance)
{
    Displacement v;
    Done();
    Done();
    if (fabs(distance) < motionThreshold)
        return;
    v.x = 0;
    v.y = distance;
    v.z = 0;
    Done();
    part.Move(&v);
    Update();
}
#endif

#if RETAIL_ROUTINE == 0x443d96
extern "C" unsigned char slotMap[20];
struct Slot
{
    unsigned words[4];
};
struct SlotList
{
    char prefix[0x1ec0];
    Slot entries[20];
    Slot *Get(int);
};
Slot *SlotList::Get(int i)
{
    if (i < 0 || (unsigned)i >= 20)
        return 0;
    int n = slotMap[i];
    if (n < 0 || n >= 20)
        return 0;
    return &entries[n];
}
#endif

#if RETAIL_ROUTINE == 0x444c6c
struct PairElement
{
    int x, y;
    PairElement();
};
struct PairGroup
{
    PairElement items[4];
    PairGroup(short *);
};
PairGroup::PairGroup(short *src)
{
    int *dst;
    int i;
    dst = (int *)this;
    for (i = 0; i < 8; i++)
    {
        *dst++ = *src++;
    }
}
#endif

#if RETAIL_ROUTINE == 0x47f002
struct DrawKey
{
    unsigned value;
};
extern "C" DrawKey drawKey;
struct Surface
{
    char prefix[94];
    unsigned short low : 3;
    unsigned short keyed : 1;
    unsigned short mode : 4;
    unsigned short high : 8;
    char rest[116];
    DrawKey key;
    int Raster(int, int);
};
inline void SetKey(Surface *canvas, DrawKey key)
{
    canvas->key = key;
}
inline int Enable(Surface *canvas)
{
    int previous = canvas->keyed;
    canvas->keyed = 1;
    canvas->Raster(canvas->mode, -1);
    return previous;
}
extern "C" void EnableDrawingKey(Surface *canvas)
{
    SetKey(canvas, drawKey);
    Enable(canvas);
}
#endif
