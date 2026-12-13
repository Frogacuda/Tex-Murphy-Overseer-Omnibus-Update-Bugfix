#pragma pack(1)
#if RETAIL_ROUTINE == 0x491bdc
struct CharacterGrid
{
    char prefix[0x4df];
    char grid[10][21];
    char pad[2];
    int lastRow, row, column, unused, lengths[10];
    void MoveDown();
};
void CharacterGrid::MoveDown()
{
    char c;
    char *line;
    do
    {
        ++row;
        if (row > lastRow)
            row = 0;
        line = grid[row];
        c = line[column];
    } while (!c || c == ' ');
}
#endif

#if RETAIL_ROUTINE == 0x44c5c7
struct ScriptMixer
{
    void Level(unsigned, unsigned);
    int GetLevel(unsigned);
};
extern "C" ScriptMixer *scriptMixer;
struct ScriptReader
{
    unsigned ReadWord();
    unsigned Lookup(unsigned);
    void SetLevel();
};
void ScriptReader::SetLevel()
{
    struct Args
    {
        unsigned value, id, target;
    } f;
    f.id = (unsigned short)ReadWord();
    f.value = (unsigned short)ReadWord();
    if (f.value & 0x8000)
    {
        f.value = ((int)f.value) | -65536;
    }
    f.target = Lookup(f.id);
    if (f.value == 1)
        f.value = scriptMixer->GetLevel(f.target) / 2;
    scriptMixer->Level(f.target, f.value);
}
#endif

#if RETAIL_ROUTINE == 0x5038f5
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
extern "C" void Orient(Displacement *, Displacement *, void *);
struct MatrixPart
{
    void Move(Displacement *);
};
struct MotionObject
{
    char prefix[96];
    MatrixPart part;
    char matrixData[63];
    char orientation[64];
    void Update();
    void Forward(float);
};
void MotionObject::Forward(float distance)
{
    Displacement world, v;
    Done();
    Done();
    if (fabs(distance) < motionThreshold)
        return;
    Done();
    v.Set(0, 0, distance);
    Orient(&world, &v, orientation);
    part.Move(&world);
    Update();
}
#endif

#if RETAIL_ROUTINE == 0x503980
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
extern "C" void Orient(Displacement *, Displacement *, void *);
struct MatrixPart
{
    void Move(Displacement *);
};
struct MotionObject
{
    char prefix[96];
    MatrixPart part;
    char matrixData[63];
    char orientation[64];
    void Update();
    void Sideways(float);
};
void MotionObject::Sideways(float distance)
{
    Displacement world, v;
    Done();
    Done();
    if (fabs(distance) < motionThreshold)
        return;
    Done();
    v.Set(distance, 0, 0);
    Orient(&world, &v, orientation);
    part.Move(&world);
    Update();
}
#endif

#if RETAIL_ROUTINE == 0x427548
struct WorldClock
{
    char prefix[0x111];
    char readout[10][2];
    char gap[0x53c - 0x125];
    int index, hour, east, west;
    void Sync();
};
void WorldClock::Sync()
{
    int n;
    char *digits;
    digits = readout[index];
    n = *digits - '0';
    digits++;
    n *= 10;
    n += *digits - '0';
    digits++;
    hour = n;
    east = (n + 9) % 24;
    west = (n + 18) % 24;
}
#endif

#if RETAIL_ROUTINE == 0x464070
extern "C" char *__cdecl strcpy(char *, const char *);
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(strcpy, memset)
struct NamedScene
{
    char name[0xd9];
    unsigned char active;
    char reserved[0x155 - 0xda];
    char state[27];
    int a, b, c;
    char reserved17c[12];
    char visible;
    NamedScene(char *);
};
NamedScene::NamedScene(char *text)
{
    strcpy(name, text);
    active = 0;
    visible = 0;
    c = 0;
    memset(state, 0, sizeof(state));
    *(__int64 *)&a = 0;
}
#endif

#if RETAIL_ROUTINE == 0x4ed330
inline void EndBitUpdate()
{
    return;
}
struct Bits
{
    int a, b;
    unsigned *words;
};
struct BitBank
{
    char prefix[276];
    Bits *bits;
};
struct Selection
{
    char prefix[280];
    BitBank *bank;
    int Set(int);
};
int Selection::Set(int index)
{
    struct Vars
    {
        BitBank *bank;
        Bits *bits;
        int bit, word;
        unsigned mask, complement;
    } f;
    f.bank = bank;
    f.bits = f.bank->bits;
    f.word = index >> 5;
    f.bit = index & 31;
    if (1)
    {
        f.mask = 1u << f.bit;
        f.bits->words[f.word] |= f.mask;
    }
    else
    {
        f.complement = ~(1u << f.bit);
        f.bits->words[f.word] &= f.complement;
    }
    EndBitUpdate();
    EndBitUpdate();
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4ed29e
inline void EndBitUpdate()
{
    return;
}
struct Bits
{
    int a, b;
    unsigned *words;
};
struct BitBank
{
    char prefix[276];
    Bits *bits;
};
struct Selection
{
    char prefix[280];
    BitBank *bank;
    int Clear(int);
};
int Selection::Clear(int index)
{
    struct Vars
    {
        BitBank *bank;
        Bits *bits;
        int bit, word;
        unsigned mask, complement;
    } f;
    f.bank = bank;
    f.bits = f.bank->bits;
    f.word = index >> 5;
    f.bit = index & 31;
    if (0)
    {
        f.mask = 1u << f.bit;
        f.bits->words[f.word] |= f.mask;
    }
    else
    {
        f.complement = ~(1u << f.bit);
        f.bits->words[f.word] &= f.complement;
    }
    EndBitUpdate();
    EndBitUpdate();
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x4f54e1
extern "C" char renderNoError[];
extern "C" char renderInvalidArguments[];
extern "C" char renderAllocationFailure[];
extern "C" char renderDepthCompareUnsupported[];
extern "C" char renderUnknownError[];
extern "C" char renderEmptyMessage[];
struct RenderErrors
{
    char *Describe(int);
};
char *RenderErrors::Describe(int error)
{
    switch (error)
    {
    case 0:
        return renderNoError;
    case (int)0x89000001:
        return renderInvalidArguments;
    case (int)0x89000002:
        return renderAllocationFailure;
    case (int)0x89000003:
        return renderDepthCompareUnsupported;
    default:
        return renderUnknownError;
    }
    return renderEmptyMessage;
}
#endif

#if RETAIL_ROUTINE == 0x4fca0a
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
struct SurfaceRows
{
    int a, b;
    unsigned height, width;
    int pitch;
    char gap[16];
    char *pixels;
};
struct VideoTransfer
{
    int reserved;
    unsigned error;
    unsigned Fill(SurfaceRows *, const char *, int);
};
unsigned VideoTransfer::Fill(SurfaceRows *surface, const char *source, int depth)
{
    struct Vars
    {
        char *dst;
        unsigned row;
        int bytes;
    } f;
    if (!surface || !source)
    {
        error = 0x80070057u;
        return error;
    }
    f.bytes = depth / 8;
    f.dst = surface->pixels;
    for (f.row = 0; f.row < surface->height; f.row++)
    {
        memcpy(f.dst, source, surface->width * f.bytes);
        f.dst += surface->pitch;
    }
    return 0;
}
#endif
