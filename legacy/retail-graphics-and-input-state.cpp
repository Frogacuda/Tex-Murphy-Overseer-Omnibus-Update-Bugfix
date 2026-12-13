#pragma pack(1)
#if RETAIL_ROUTINE == 0x50c437
struct Vec3
{
    float x, y, z;
    Vec3()
    {
    }
};
extern "C" void transformPoint(Vec3 *out, const Vec3 *in, const float *m)
{
    Vec3 v;
    v = *in;
    out->x = m[0] * v.x + (((double)(m[4] * v.y)) + ((const volatile float &)m[8]) * v.z) + m[12];
    out->y = m[1] * v.x + (m[5] * v.y + (double)(m[9] * v.z)) + m[13];
    out->z = m[2] * v.x + (m[6] * v.y + m[10] * v.z) + m[14];
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50c2d0
struct Vector3
{
    float x, y, z;
    Vector3()
    {
    }
};
extern "C" void triangleNormal(Vector3 *out, const Vector3 *a, const Vector3 *b, const Vector3 *c)
{
    Vector3 u, v;
    u.x = b->x - a->x;
    u.y = b->y - a->y;
    u.z = b->z - a->z;
    v.x = c->x - b->x;
    v.y = c->y - b->y;
    v.z = c->z - b->z;
    out->x = v.z * u.y - v.y * u.z;
    out->y = v.x * u.z - v.z * u.x;
    out->z = v.y * u.x - ((const volatile float &)v.x) * u.y;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41db7e
static inline void finishInlineOperation()
{
    return;
}
struct Target0041db7e_00405FE8
{
    unsigned fn0041db7e_00405FE8(unsigned);
};
struct Target0041db7e_004BADF2
{
    unsigned fn0041db7e_004BADF2();
};
struct Target0041db7e_004CE0B3
{
    unsigned fn0041db7e_004CE0B3(unsigned);
};
struct Target0041db7e_004CC6B3
{
    unsigned fn0041db7e_004CC6B3(unsigned, unsigned);
};
struct Field0041db7e_192_unsigned
{
    char prefix[192];
    unsigned value;
};
struct Field0041db7e_264_unsigned
{
    char prefix[264];
    unsigned value;
};
struct Field0041db7e_24_unsigned
{
    char prefix[24];
    unsigned value;
};
struct Field0041db7e_152_unsigned
{
    char prefix[152];
    unsigned value;
};
struct Field0041db7e_136_unsigned
{
    char prefix[136];
    unsigned value;
};
struct Field0041db7e_140_unsigned
{
    char prefix[140];
    unsigned value;
};
struct Field0041db7e_28_unsigned
{
    char prefix[28];
    unsigned value;
};
struct Field0041db7e_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field0041db7e_144_unsigned
{
    char prefix[144];
    unsigned value;
};
struct Field0041db7e_148_unsigned
{
    char prefix[148];
    unsigned value;
};
struct Field0041db7e_188_unsigned
{
    char prefix[188];
    unsigned value;
};
struct Field0041db7e_180_unsigned
{
    char prefix[180];
    unsigned value;
};
struct Field0041db7e_184_unsigned
{
    char prefix[184];
    unsigned value;
};
struct Field0041db7e_212_unsigned
{
    char prefix[212];
    unsigned value;
};
extern "C" unsigned char global0041db7e_0055D718;
extern "C" unsigned global0041db7e_005313B8;
extern "C" unsigned char global0041db7e_0055B81D;
extern "C" unsigned global0041db7e_005333B4;
inline unsigned get_state0041db7e_005333B4()
{
    return global0041db7e_005333B4;
}
extern "C" unsigned global0041db7e_00533214;
extern "C" unsigned fn0041db7e_0043DBCA();
struct RetailRecord0041db7e
{
    void operation0041db7eVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0041db7e::operation0041db7eVoid(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    if (global0041db7e_0055D718 == 0)
    {
        return;
    }
    finishInlineOperation();
    if (((Field0041db7e_264_unsigned *)(((Field0041db7e_192_unsigned *)(this))->value))->value == 0)
    {
        finishInlineOperation();
    }
    else
    {
        return;
    }
    finishInlineOperation();
    if (global0041db7e_005313B8 != 0)
    {
        fn0041db7e_0043DBCA();
    }
    finishInlineOperation();

    if ((global0041db7e_0055B81D != 0) || (((Field0041db7e_24_unsigned *)(get_state0041db7e_005333B4()))->value != 0))
    {
        return;
    }
    ((Field0041db7e_152_unsigned *)(this))->value = 1;
    ((Field0041db7e_136_unsigned *)(this))->value = arg1;
    ((Field0041db7e_140_unsigned *)(this))->value = arg2;
    finishInlineOperation();
    finishInlineOperation();
    if (((Field0041db7e_8_unsigned *)(((Field0041db7e_28_unsigned *)(global0041db7e_00533214))->value))->value == 800)
    {
        ((Field0041db7e_144_unsigned *)(this))->value = 400;
        ((Field0041db7e_148_unsigned *)(this))->value = 300;
    }
    else
    {
        ((Field0041db7e_144_unsigned *)(this))->value = 320;
        ((Field0041db7e_148_unsigned *)(this))->value = 240;
    }
    ((Target0041db7e_00405FE8 *)(((Field0041db7e_188_unsigned *)(this))->value))->fn0041db7e_00405FE8(0);
    ((Target0041db7e_00405FE8 *)(((Field0041db7e_180_unsigned *)(this))->value))->fn0041db7e_00405FE8(0);
    ((Target0041db7e_00405FE8 *)(((Field0041db7e_184_unsigned *)(this))->value))->fn0041db7e_00405FE8(0);
    ((Target0041db7e_00405FE8 *)(((Field0041db7e_192_unsigned *)(this))->value))->fn0041db7e_00405FE8(0);
    ((Target0041db7e_004BADF2 *)(((Field0041db7e_188_unsigned *)(this))->value))->fn0041db7e_004BADF2();
    ((Target0041db7e_004BADF2 *)(((Field0041db7e_180_unsigned *)(this))->value))->fn0041db7e_004BADF2();
    ((Target0041db7e_004BADF2 *)(((Field0041db7e_184_unsigned *)(this))->value))->fn0041db7e_004BADF2();
    ((Target0041db7e_004BADF2 *)(((Field0041db7e_192_unsigned *)(this))->value))->fn0041db7e_004BADF2();
    ((Target0041db7e_004CE0B3 *)(((Field0041db7e_212_unsigned *)(global0041db7e_00533214))->value))
        ->fn0041db7e_004CE0B3(1);
    ((Target0041db7e_004CC6B3 *)(((Field0041db7e_212_unsigned *)(global0041db7e_00533214))->value))
        ->fn0041db7e_004CC6B3(((Field0041db7e_144_unsigned *)(this))->value,
                              ((Field0041db7e_148_unsigned *)(this))->value);
}

#endif

#if RETAIL_ROUTINE == 0x41dd48
static inline void finishInlineOperation()
{
    return;
}
struct Target0041dd48_004F0674
{
    unsigned fn0041dd48_004F0674();
};
struct Target0041dd48_004CC6B3
{
    unsigned fn0041dd48_004CC6B3(unsigned, unsigned);
};
struct Target0041dd48_004BAD71
{
    unsigned fn0041dd48_004BAD71();
};
struct Target0041dd48_004CD701
{
    unsigned fn0041dd48_004CD701();
};
struct Field0041dd48_24_unsigned
{
    char prefix[24];
    unsigned value;
};
struct Field0041dd48_152_unsigned
{
    char prefix[152];
    unsigned value;
};
struct Field0041dd48_140_unsigned
{
    char prefix[140];
    unsigned value;
};
struct Field0041dd48_136_unsigned
{
    char prefix[136];
    unsigned value;
};
struct Field0041dd48_212_unsigned
{
    char prefix[212];
    unsigned value;
};
struct Field0041dd48_188_unsigned
{
    char prefix[188];
    unsigned value;
};
struct Field0041dd48_180_unsigned
{
    char prefix[180];
    unsigned value;
};
struct Field0041dd48_184_unsigned
{
    char prefix[184];
    unsigned value;
};
struct Field0041dd48_192_unsigned
{
    char prefix[192];
    unsigned value;
};
extern "C" unsigned char global0041dd48_0055B81D;
extern "C" unsigned global0041dd48_005333B4;
inline unsigned get_state0041dd48_005333B4()
{
    return global0041dd48_005333B4;
}
extern "C" unsigned global0041dd48_005333A4;
extern "C" unsigned global0041dd48_00533214;
struct RetailRecord0041dd48
{
    unsigned fn0041dd48_0041EB7E(unsigned, unsigned, unsigned);
    void operation0041dd48Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0041dd48::operation0041dd48Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();

    if ((global0041dd48_0055B81D != 0) || (((Field0041dd48_24_unsigned *)(get_state0041dd48_005333B4()))->value != 0))
    {
        return;
    }
    if (((Field0041dd48_152_unsigned *)(this))->value != 0)
    {
        ((Target0041dd48_004F0674 *)(global0041dd48_005333A4))->fn0041dd48_004F0674();
        ((Field0041dd48_152_unsigned *)(this))->value = 0;
        finishInlineOperation();
        fn0041dd48_0041EB7E(((Field0041dd48_136_unsigned *)(this))->value,
                            ((Field0041dd48_140_unsigned *)(this))->value, 1);
        ((Target0041dd48_004CC6B3 *)(((Field0041dd48_212_unsigned *)(global0041dd48_00533214))->value))
            ->fn0041dd48_004CC6B3(((Field0041dd48_136_unsigned *)(this))->value,
                                  ((Field0041dd48_140_unsigned *)(this))->value);
        ((Target0041dd48_004BAD71 *)(((Field0041dd48_188_unsigned *)(this))->value))->fn0041dd48_004BAD71();
        ((Target0041dd48_004BAD71 *)(((Field0041dd48_180_unsigned *)(this))->value))->fn0041dd48_004BAD71();
        ((Target0041dd48_004BAD71 *)(((Field0041dd48_184_unsigned *)(this))->value))->fn0041dd48_004BAD71();
        ((Target0041dd48_004BAD71 *)(((Field0041dd48_192_unsigned *)(this))->value))->fn0041dd48_004BAD71();
        ((Target0041dd48_004CD701 *)(((Field0041dd48_212_unsigned *)(global0041dd48_00533214))->value))
            ->fn0041dd48_004CD701();
    }
}

#endif

#if RETAIL_ROUTINE == 0x4ef13c
struct Frame4ef13c
{
    unsigned char unused0[4];
    unsigned local4;
};
struct Field004ef13c_280_unsigned
{
    char prefix[280];
    unsigned value;
};
struct Field004ef13c_2416_unsigned
{
    char prefix[2416];
    unsigned value;
};
struct Field004ef13c_2428_unsigned
{
    char prefix[2428];
    unsigned value;
};
struct Field004ef13c_2420_unsigned
{
    char prefix[2420];
    unsigned value;
};
struct Field004ef13c_2424_unsigned
{
    char prefix[2424];
    unsigned value;
};
struct Field004ef13c_272_unsigned
{
    char prefix[272];
    unsigned value;
};
struct Field004ef13c_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct RetailRecord004ef13c
{
    unsigned fn004ef13c_004EED21(unsigned, unsigned);
    unsigned operation004ef13cResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004ef13c::operation004ef13cResult(unsigned arg1, unsigned arg2)
{
    Frame4ef13c frame;
    if (((Field004ef13c_280_unsigned *)(this))->value == 0)
    {
        return (unsigned)(0xffffffffu);
    }
    if (((int)((Field004ef13c_2416_unsigned *)(this))->value >= (int)arg1) ||
        ((int)(((Field004ef13c_2428_unsigned *)(this))->value + ((Field004ef13c_2416_unsigned *)(this))->value) <=
         (int)arg1) ||
        ((int)((Field004ef13c_2420_unsigned *)(this))->value >= (int)arg2) ||
        ((int)(((int *)(((char *)this) + 2416))[2] + ((Field004ef13c_2420_unsigned *)(this))->value) <= (int)arg2))
    {
        return (unsigned)(0xffffffffu);
    }
    if (((Field004ef13c_8_unsigned *)(((Field004ef13c_272_unsigned *)(this))->value))->value != 0)
    {
        arg1 = ((int)(((((Field004ef13c_2416_unsigned *)(this))->value +
                        ((int)(((Field004ef13c_2428_unsigned *)(this))->value) / 2)) +
                       arg1)) /
                2);
        arg2 = ((int)(((((Field004ef13c_2420_unsigned *)(this))->value +
                        ((int)(((Field004ef13c_2424_unsigned *)(this))->value) / 2)) +
                       arg2)) /
                2);
    }
    frame.local4 = fn004ef13c_004EED21(arg1, arg2);
    return (unsigned)(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x419754
extern "C" void *memcpy(void *, const void *, unsigned);
struct PointPair
{
    int x, y;
};
struct SurfaceSize
{
    char fields[0x84];
    int height;
    void SetHeight(int y)
    {
        height = y;
        return;
    }
};
extern "C" unsigned char compactMode;
inline int CompactMode()
{
    return compactMode;
}
struct ScreenLayout
{
    char prefix[0x10b4];
    int *destination;
    char region[0x173];
    PointPair position;
    char gap[0x45];
    SurfaceSize *surface;
    void ReadBase();
    void ReadPlacement();
    void Refresh();
    void SetPlacement();
    SurfaceSize *Surface()
    {
        return surface;
    }
};
void ScreenLayout::ReadPlacement()
{
    struct
    {
        int sourceY;
        int height;
        int *next;
    } f;
    ReadBase();
    f.next = destination;
    f.sourceY = *f.next++;
    for (;;)
    {
        if (!CompactMode())
            f.height = 180 - f.sourceY;
        else
            f.height = 120 - f.sourceY;
        if (f.height > 1)
            break;
        f.sourceY = 0;
    }
    surface->SetHeight(f.height);
    memcpy(&position, f.next, 8);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fdc44
extern "C" void paintCheckerboard(unsigned char *dest, int height, int width, int stride, int phase)
{
    struct
    {
        int pixelBytes;
        int scanline;
    } offsets;
    struct
    {
        unsigned char *pixel;
        unsigned char light;
        char pad1[3];
    } state;
    struct
    {
        int index;
        unsigned char dark;
        char pad2[3];
        int col;
    } fill;
    if (phase % 2)
    {
        fill.dark = 0;
        state.light = 1;
    }
    else
    {
        fill.dark = 1;
        state.light = 2;
    }
    offsets.pixelBytes = 1;
    state.pixel = dest;
    for (offsets.scanline = 0; offsets.scanline < height; ++offsets.scanline)
    {
        for (fill.col = 0; fill.col < width; ++fill.col)
        {
            fill.index = fill.col + (offsets.scanline % 2);
            if (fill.index % 2)
                *state.pixel++ = fill.dark;
            else
                *state.pixel++ = state.light;
        }
        state.pixel += stride - width * offsets.pixelBytes;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fe009
extern "C" void paintCheckerAlpha(unsigned char *dest, int height, int width, int stride, int mask)
{
    struct
    {
        int bytesPerPixel;
        int row;
        unsigned short oddColor;
        short pad2;
    } offsets;
    struct
    {
        unsigned char *line;
        unsigned short evenColor;
        short pad1;
    } state;
    struct
    {
        int parity;
        unsigned short *current;
        int column;
    } fill;
    offsets.oddColor = 0;
    state.evenColor = 0;
    if (mask)
    {
        offsets.oddColor = 0x8000;
        state.evenColor = 0;
    }
    offsets.bytesPerPixel = 2;
    state.line = dest;
    for (offsets.row = 0; offsets.row < height; ++offsets.row)
    {
        for (fill.column = 0; fill.column < width; ++fill.column)
        {
            fill.parity = fill.column + (offsets.row % 2);
            fill.current = (unsigned short *)state.line;
            if (fill.parity % 2)
            {
                *fill.current = offsets.oddColor;
                state.line += 2;
            }
            else
            {
                *fill.current = state.evenColor;
                state.line += 2;
            }
        }
        state.line += stride - (width * offsets.bytesPerPixel);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47d37e
extern "C" void *memcpy(void *, const void *, unsigned);
struct PaletteState
{
    unsigned data[7];
};
struct SavedGame
{
    char data[0x1390];
    PaletteState palette;
};
extern "C" SavedGame stateForPictures;
struct Decor
{
    char pad[8];
    PaletteState state;
    void SetState()
    {
        state = stateForPictures.palette;
    }
};
struct Picture;
struct Resources
{
    void *Open(char *, int);
    int Read(void *, char *, Picture *);
    void Close(void *);
};
extern "C" Resources *pictureResources;
struct Picture
{
    Decor *data;
    int Load(char *, char *);
};
inline void CopyState(PaletteState *dest)
{
    *dest = stateForPictures.palette;
    return;
}
int Picture::Load(char *id, char *index)
{
    void *file = pictureResources->Open(id, 0);
    if (!file)
        return 0;
    if (pictureResources->Read(file, index, this) == -1)
        return 0;
    pictureResources->Close(file);
    CopyState(&data->state);
    return 1;
}
#endif
