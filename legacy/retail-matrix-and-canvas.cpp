#pragma pack(1)
#if RETAIL_ROUTINE == 0x49e255
struct Frame49e255
{
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0049e255Slot2Args3
{
    virtual void reserved0();
    virtual void reserved1();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Dispatch0049e255Slot3Args3
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Field0049e255_172_unsigned
{
    char prefix[172];
    unsigned value;
};
struct Field0049e255_168_unsigned
{
    char prefix[168];
    unsigned value;
};
struct Field0049e255_156_unsigned
{
    char prefix[156];
    unsigned value;
};
struct Field0049e255_188_unsigned
{
    char prefix[188];
    unsigned value;
};
struct Field0049e255_152_unsigned
{
    char prefix[152];
    unsigned value;
};
struct Field0049e255_228_unsigned
{
    char prefix[228];
    unsigned value;
};
struct RetailRecord0049e255
{
    unsigned operation0049e255Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0049e255::operation0049e255Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame49e255 frame;
    ((Field0049e255_168_unsigned *)(this))->value -= -((-(((Field0049e255_172_unsigned *)(this))->value * arg3)));
    frame.local4 =
        ((((int)((Field0049e255_168_unsigned *)(this))->value >> 16) + ((Field0049e255_156_unsigned *)(this))->value) &
         ((Field0049e255_188_unsigned *)(this))->value);
    ((Field0049e255_168_unsigned *)(this))->value &= 65535;
    if ((int)((Field0049e255_156_unsigned *)(this))->value > (int)frame.local4)
    {
        arg2 = *(unsigned *)(((Dispatch0049e255Slot2Args3 *)(((Field0049e255_152_unsigned *)(this))->value))
                                 ->invoke((unsigned)&(frame.local8), arg2,
                                          (((Field0049e255_156_unsigned *)(this))->value - frame.local4)));
    }
    else
    {
        arg2 = *(unsigned *)(((Dispatch0049e255Slot3Args3 *)(((Field0049e255_152_unsigned *)(this))->value))
                                 ->invoke((unsigned)&(frame.local12), arg2,
                                          (frame.local4 - ((Field0049e255_156_unsigned *)(this))->value)));
    }
    ((Field0049e255_156_unsigned *)(this))->value = frame.local4;
    ((Field0049e255_228_unsigned *)(this))->value = (((Field0049e255_168_unsigned *)(this))->value << 16);
    *(unsigned *)(arg1) = arg2;
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x49e147
static inline void finishInlineOperation()
{
    return;
}
struct Frame49e147
{
    unsigned local36;
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0049e147_184_unsigned
{
    char prefix[184];
    unsigned value;
};
struct Field0049e147_180_unsigned
{
    char prefix[180];
    unsigned value;
};
struct Field0049e147_160_unsigned
{
    char prefix[160];
    unsigned value;
};
struct Field0049e147_192_unsigned
{
    char prefix[192];
    unsigned value;
};
struct Field0049e147_152_unsigned
{
    char prefix[152];
    unsigned value;
};
struct Field0049e147_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct RetailRecord0049e147
{
    unsigned operation0049e147Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0049e147::operation0049e147Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame49e147 frame;
    ((Field0049e147_180_unsigned *)(this))->value += (((Field0049e147_184_unsigned *)(this))->value * arg3);
    frame.local4 =
        ((((int)((Field0049e147_180_unsigned *)(this))->value >> 16) + ((Field0049e147_160_unsigned *)(this))->value) &
         ((Field0049e147_192_unsigned *)(this))->value);
    ((Field0049e147_180_unsigned *)(this))->value &= 65535;
    if ((int)((Field0049e147_160_unsigned *)(this))->value < (int)frame.local4)
    {
        frame.local16 = (frame.local4 - ((Field0049e147_160_unsigned *)(this))->value);
        frame.local20 = arg2;
        frame.local24 = ((Field0049e147_152_unsigned *)(this))->value;
        frame.local20 += (((Field0049e147_20_unsigned *)(frame.local24))->value * frame.local16);
        frame.local8 = frame.local20;
        finishInlineOperation();
        arg2 = frame.local8;
    }
    else
    {
        frame.local28 = (((Field0049e147_160_unsigned *)(this))->value - frame.local4);
        frame.local32 = arg2;
        frame.local36 = ((Field0049e147_152_unsigned *)(this))->value;
        frame.local32 -= -((-(((Field0049e147_20_unsigned *)(frame.local36))->value * frame.local28)));
        frame.local12 = frame.local32;
        finishInlineOperation();
        arg2 = frame.local12;
    }
    ((Field0049e147_160_unsigned *)(this))->value = frame.local4;
    *(unsigned *)(arg1) = arg2;
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x427d6d
static inline void finishInlineOperation()
{
    return;
}
struct Frame427d6d
{
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00427d6d_36_unsigned
{
    char prefix[36];
    unsigned value;
};
struct Field00427d6d_28_unsigned
{
    char prefix[28];
    unsigned value;
};
struct Indexed00427d6d_1344_unsigned
{
    char prefix[1344];
    unsigned value[1];
};
struct Field00427d6d_1340_unsigned
{
    char prefix[1340];
    unsigned value;
};
extern "C" unsigned char global00427d6d_0055B8DF;
struct RetailRecord00427d6d
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual unsigned slot61();
    unsigned fn00427d6d_004BC080(unsigned);
    unsigned fn00427d6d_0042789C(unsigned);
    unsigned fn00427d6d_00427548();
    unsigned fn00427d6d_004279DD(unsigned);
    unsigned fn00427d6d_004403AF(unsigned, unsigned);
    void operation00427d6dVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord00427d6d::operation00427d6dVoid(unsigned arg1, unsigned arg2)
{
    Frame427d6d frame;
    finishInlineOperation();
    switch ((int)((Field00427d6d_36_unsigned *)(arg1))->value)
    {
    case 1:
    case 2:
        if (arg2 == 100)
        {
            fn00427d6d_004BC080(0);
        }
        break;
    case 2200:
        frame.local4 = ((unsigned)this + 1243);
        frame.local8 = 0;
        for (; (int)frame.local8 < (int)3; ++frame.local8)
        {
            if (((Indexed00427d6d_1344_unsigned *)(this))->value[frame.local8] !=
                ((Field00427d6d_28_unsigned *)(frame.local4))->value)
            {
                break;
            }
            frame.local4 += 32;
        }
        if (frame.local8 == 3)
        {
            frame.local16 = ((Field00427d6d_1340_unsigned *)(this))->value;
            ++((Field00427d6d_1340_unsigned *)(this))->value;
            fn00427d6d_0042789C(frame.local16);
            slot61();
            if (((Field00427d6d_1340_unsigned *)(this))->value == 3)
            {
                global00427d6d_0055B8DF = 1;
                finishInlineOperation();
                fn00427d6d_004BC080(0);
            }
            else
            {
                fn00427d6d_00427548();
            }
        }
        else
        {
            frame.local4 = ((unsigned)this + 1243);
            frame.local12 = 0;
            frame.local8 = 0;
            for (; (int)frame.local8 < (int)3; ++frame.local8)
            {
                if (((Field00427d6d_28_unsigned *)(frame.local4))->value != 0)
                {
                    ((Field00427d6d_28_unsigned *)(frame.local4))->value = 0;
                    fn00427d6d_004279DD(frame.local4);
                    frame.local12 = 1;
                }
                frame.local4 += 32;
            }
            if (frame.local12 != 0)
            {
                fn00427d6d_004403AF(0, 0);
            }
            slot61();
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x49e033
static inline void finishInlineOperation()
{
    return;
}
struct Frame49e033
{
    unsigned local36;
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0049e033_184_unsigned
{
    char prefix[184];
    unsigned value;
};
struct Field0049e033_180_unsigned
{
    char prefix[180];
    unsigned value;
};
struct Field0049e033_160_unsigned
{
    char prefix[160];
    unsigned value;
};
struct Field0049e033_192_unsigned
{
    char prefix[192];
    unsigned value;
};
struct Field0049e033_152_unsigned
{
    char prefix[152];
    unsigned value;
};
struct Field0049e033_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct RetailRecord0049e033
{
    unsigned operation0049e033Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0049e033::operation0049e033Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame49e033 frame;
    ((Field0049e033_180_unsigned *)(this))->value -= -((-(((Field0049e033_184_unsigned *)(this))->value * arg3)));
    frame.local4 =
        ((((int)((Field0049e033_180_unsigned *)(this))->value >> 16) + ((Field0049e033_160_unsigned *)(this))->value) &
         ((Field0049e033_192_unsigned *)(this))->value);
    ((Field0049e033_180_unsigned *)(this))->value &= 65535;
    if ((int)((Field0049e033_160_unsigned *)(this))->value > (int)frame.local4)
    {
        frame.local16 = (((Field0049e033_160_unsigned *)(this))->value - frame.local4);
        frame.local20 = arg2;
        frame.local24 = ((Field0049e033_152_unsigned *)(this))->value;
        frame.local20 -= -((-(((Field0049e033_20_unsigned *)(frame.local24))->value * frame.local16)));
        frame.local8 = frame.local20;
        finishInlineOperation();
        arg2 = frame.local8;
    }
    else
    {
        frame.local28 = (frame.local4 - ((Field0049e033_160_unsigned *)(this))->value);
        frame.local32 = arg2;
        frame.local36 = ((Field0049e033_152_unsigned *)(this))->value;
        frame.local32 += (((Field0049e033_20_unsigned *)(frame.local36))->value * frame.local28);
        frame.local12 = frame.local32;
        finishInlineOperation();
        arg2 = frame.local12;
    }
    ((Field0049e033_160_unsigned *)(this))->value = frame.local4;
    *(unsigned *)(arg1) = arg2;
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x413a5d
static inline void finishInlineOperation()
{
    return;
}
struct Target00413a5d_004CC6B3
{
    unsigned fn00413a5d_004CC6B3(unsigned, unsigned);
};
struct Target00413a5d_004C1BDB
{
    unsigned fn00413a5d_004C1BDB(unsigned);
};
struct Field00413a5d_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct Field00413a5d_24_unsigned
{
    char prefix[24];
    unsigned value;
};
struct Field00413a5d_1396_unsigned
{
    char prefix[1396];
    unsigned value;
};
struct Field00413a5d_1400_unsigned
{
    char prefix[1400];
    unsigned value;
};
struct Field00413a5d_212_unsigned
{
    char prefix[212];
    unsigned value;
};
extern "C" unsigned global00413a5d_00533214;
struct RetailRecord00413a5d
{
    unsigned fn00413a5d_0041333C(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
    unsigned fn00413a5d_004108BE();
    void operation00413a5dVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord00413a5d::operation00413a5dVoid(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    finishInlineOperation();
    arg1 -= -((-((Field00413a5d_20_unsigned *)(this))->value));
    finishInlineOperation();
    finishInlineOperation();
    arg2 -= -((-((Field00413a5d_24_unsigned *)(this))->value));
    fn00413a5d_0041333C(((unsigned)this + 1396), ((unsigned)this + 1400), ((unsigned)this + 1243),
                        ((unsigned)this + 1259), arg1, arg2);
    fn00413a5d_004108BE();
    if ((((Field00413a5d_1396_unsigned *)(this))->value != arg1) ||
        (((Field00413a5d_1400_unsigned *)(this))->value != arg2))
    {
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target00413a5d_004CC6B3 *)(((Field00413a5d_212_unsigned *)(global00413a5d_00533214))->value))
            ->fn00413a5d_004CC6B3(
                (((Field00413a5d_20_unsigned *)(this))->value + ((Field00413a5d_1396_unsigned *)(this))->value),
                (((Field00413a5d_24_unsigned *)(this))->value + ((Field00413a5d_1400_unsigned *)(this))->value));
        ((Target00413a5d_004C1BDB *)(global00413a5d_00533214))->fn00413a5d_004C1BDB((unsigned)this);
    }
}

#endif

#if RETAIL_ROUTINE == 0x45f6bb
extern "C" int FixedProduct(int, int);
struct FixedMatrix
{
    int m[4][4];
    FixedMatrix();
    FixedMatrix Multiply(const FixedMatrix *other);
};
FixedMatrix FixedMatrix::Multiply(const FixedMatrix *other)
{
    FixedMatrix result;
    int i, j;
    for (i = 0; i < 4; ++i)
        for (j = 0; j < 4; ++j)
            result.m[i][j] =
                FixedProduct(m[i][0], ((const int *)other->m)[j + 0]) + FixedProduct(m[i][1], other->m[1][j]) +
                FixedProduct(m[i][2], ((const int *)other->m)[j + 8]) + FixedProduct(m[i][3], other->m[3][j]);
    return result;
}
#endif

#if RETAIL_ROUTINE == 0x508b66
struct Vec3
{
    float x, y, z;
    Vec3()
    {
    }
};
extern "C" Vec3 rotateBasis(const float *m, const Vec3 *in)
{
    Vec3 temp;
    Vec3 result;
    result.x = ((const volatile float &)m[0]) * in->x +
               (((const volatile float &)m[1]) * in->y + ((const volatile float &)m[2]) * in->z);
    result.y = m[4] * in->x + (m[5] * in->y + m[6] * in->z);
    result.z = m[8] * in->x + (m[9] * in->y + m[10] * in->z);
    return result;
}
#endif

#if RETAIL_ROUTINE == 0x4301be
struct CanvasShape
{
    char pad[8];
    int w, h;
    int Width()
    {
        return w;
    }
    int Height()
    {
        return h;
    }
};
static inline void finishInlineOperation()
{
    return;
}
struct Target004301be_004A506A
{
    unsigned fn004301be_004A506A(unsigned, unsigned);
};
struct Target004301be_004A1EFE
{
    unsigned fn004301be_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
};
struct Field004301be_265_unsigned
{
    char prefix[265];
    unsigned value;
};
struct Field004301be_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field004301be_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field004301be_261_unsigned
{
    char prefix[261];
    unsigned value;
};
extern "C" unsigned fn004301be_00401730(unsigned);
struct RetailRecord004301be
{
    char pad[265];
    CanvasShape *canvas;
    CanvasShape *Canvas()
    {
        return canvas;
    }
    void operation004301beVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
void RetailRecord004301be::operation004301beVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{

    if (((fn004301be_00401730((arg3 - arg1)) + 1) != Canvas()->Width()) ||
        ((fn004301be_00401730((arg4 - arg2)) + 1) != Canvas()->Height()))
    {
        finishInlineOperation();
        finishInlineOperation();
        ((Target004301be_004A506A *)(((Field004301be_265_unsigned *)(this))->value))
            ->fn004301be_004A506A((fn004301be_00401730((arg3 - arg1)) + 1), (fn004301be_00401730((arg4 - arg2)) + 1));
    }
    ((Target004301be_004A1EFE *)(((Field004301be_265_unsigned *)(this))->value))
        ->fn004301be_004A1EFE(0, 0, ((Field004301be_261_unsigned *)(this))->value, arg1, arg2, arg3, arg4);
}

#endif
