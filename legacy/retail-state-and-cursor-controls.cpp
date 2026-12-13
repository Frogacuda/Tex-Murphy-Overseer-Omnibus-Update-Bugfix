#pragma pack(1)
#if RETAIL_ROUTINE == 0x46ddcb
struct SurfaceMethods;
struct SurfaceFactory
{
    SurfaceMethods *methods;
};
typedef unsigned (SurfaceFactory::*Create)(unsigned, unsigned);
struct SurfaceMethods
{
    void *before[7];
    Create create;
};
struct CanvasShape
{
    char pad[8];
    int width, height;
    const int &Width()
    {
        return width;
    }
    const int &Height()
    {
        return height;
    }
};
static inline void finishInlineOperation()
{
    return;
}
struct Frame46ddcb
{
    unsigned local56;
    unsigned local52;
    unsigned local48;
    unsigned local44;
    unsigned local40;
    unsigned local36;
    SurfaceMethods *methods;
    SurfaceFactory *factory;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0046ddcbSlot8Args1
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual unsigned invoke(unsigned);
};
struct Dispatch0046ddcbSlot7Args2
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual unsigned invoke(unsigned, unsigned);
};
struct Target0046ddcb_0049DA66
{
    unsigned fn0046ddcb_0049DA66(unsigned, unsigned);
};
struct Target0046ddcb_004A1EFE
{
    unsigned fn0046ddcb_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
};
struct Field0046ddcb_2_unsignedchar
{
    char prefix[2];
    unsigned char value;
};
struct Field0046ddcb_1_unsignedchar
{
    char prefix[1];
    unsigned char value;
};
struct Field0046ddcb_43_unsigned
{
    char prefix[43];
    unsigned value;
};
struct Field0046ddcb_11_unsigned
{
    char prefix[11];
    unsigned value;
};
struct Field0046ddcb_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field0046ddcb_15_unsigned
{
    char prefix[15];
    unsigned value;
};
struct Field0046ddcb_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field0046ddcb_28_unsigned
{
    char prefix[28];
    unsigned value;
};
struct Field0046ddcb_3_unsigned
{
    char prefix[3];
    unsigned value;
};
struct Field0046ddcb_7_unsigned
{
    char prefix[7];
    unsigned value;
};
struct Field0046ddcb_35_unsigned
{
    char prefix[35];
    unsigned value;
};
struct Field0046ddcb_164_unsigned
{
    char prefix[164];
    unsigned value;
};
extern "C" unsigned global0046ddcb_00533214;
struct RetailRecord0046ddcb
{
    char header[11];
    int width, height;
    char gap[24];
    CanvasShape *canvas;
    CanvasShape *Canvas()
    {
        return canvas;
    }
    unsigned operation0046ddcbResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0046ddcb::operation0046ddcbResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame46ddcb frame;
    ((Field0046ddcb_2_unsignedchar *)(this))->value = 0;
    ((Field0046ddcb_1_unsignedchar *)(this))->value = 0;
    if (((Field0046ddcb_43_unsigned *)(this))->value != 0)
    {

        if (canvas->Width() != width || canvas->Height() != height)
        {
            frame.local24 = ((Field0046ddcb_43_unsigned *)(this))->value;
            frame.local20 = frame.local24;
            if (frame.local20 != 0)
            {
                ((Dispatch0046ddcbSlot8Args1 *)(frame.local20))->invoke(1);
                finishInlineOperation();
            }
            ((Field0046ddcb_43_unsigned *)(this))->value = 0;
        }
    }
    if (((Field0046ddcb_43_unsigned *)(this))->value == 0)
    {
        frame.factory = (SurfaceFactory *)((Field0046ddcb_28_unsigned *)(global0046ddcb_00533214))->value;
        finishInlineOperation();
        frame.methods = frame.factory->methods;
        ((Field0046ddcb_43_unsigned *)(this))->value = (frame.factory->*frame.methods->create)(
            ((Field0046ddcb_11_unsigned *)(this))->value, ((Field0046ddcb_15_unsigned *)(this))->value);
    }
    if (((Field0046ddcb_43_unsigned *)(this))->value != 0)
    {
        frame.local4 = 0;
        frame.local8 = frame.local4;
        frame.local12 = frame.local8;
        frame.local16 = frame.local12;
        finishInlineOperation();
        ((Target0046ddcb_0049DA66 *)(((Field0046ddcb_43_unsigned *)(this))->value))
            ->fn0046ddcb_0049DA66(0, 0xffffffffu);
        frame.local36 = (((Field0046ddcb_3_unsigned *)(this))->value + arg2);
        frame.local16 = frame.local36;
        finishInlineOperation();
        frame.local40 = (((Field0046ddcb_7_unsigned *)(this))->value + arg3);
        frame.local12 = frame.local40;
        finishInlineOperation();
        frame.local44 =
            ((((Field0046ddcb_3_unsigned *)(this))->value + ((Field0046ddcb_11_unsigned *)(this))->value) + arg2);
        frame.local8 = frame.local44;
        finishInlineOperation();
        frame.local48 =
            ((((Field0046ddcb_7_unsigned *)(this))->value + ((Field0046ddcb_15_unsigned *)(this))->value) + arg3);
        frame.local4 = frame.local48;
        finishInlineOperation();
        ((Target0046ddcb_004A1EFE *)(((Field0046ddcb_43_unsigned *)(this))->value))
            ->fn0046ddcb_004A1EFE(0, 0, arg1, frame.local16, frame.local12, frame.local8, frame.local4);
        if (((Field0046ddcb_35_unsigned *)(this))->value != 0)
        {
            frame.local52 = ((Field0046ddcb_43_unsigned *)(this))->value;
            frame.local56 = ((Field0046ddcb_35_unsigned *)(this))->value;
            ((Field0046ddcb_164_unsigned *)(frame.local56))->value = frame.local52;
            finishInlineOperation();
        }
        ((Field0046ddcb_1_unsignedchar *)(this))->value = 1;
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4973e1
static inline void finishInlineOperation()
{
    return;
}
struct Frame4973e1
{
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data004973e1_5356e8[];
extern "C" unsigned char data004973e1_55b718[];
struct Target004973e1_0044430E
{
    unsigned fn004973e1_0044430E(unsigned, unsigned);
};
struct Field004973e1_1360_unsigned
{
    char prefix[1360];
    unsigned value;
};
struct Field004973e1_1364_unsigned
{
    char prefix[1364];
    unsigned value;
};
struct Field004973e1_1385_unsignedchar
{
    char prefix[1385];
    unsigned char value;
};
struct Field004973e1_4619_unsigned
{
    char prefix[4619];
    unsigned value;
};
struct Field004973e1_4_unsigned
{
    char prefix[4];
    unsigned value;
};
struct Field004973e1_8_unsigned
{
    char prefix[8];
    unsigned value;
};
extern "C" unsigned char global004973e1_0055B8DF;
struct RetailRecord004973e1
{
    unsigned fn004973e1_004971B9(unsigned, unsigned);
    unsigned operation004973e1Result();
};
unsigned RetailRecord004973e1::operation004973e1Result()
{
    struct
    {
        unsigned local20, local16, local12, local8, local4;
    } state0;
    finishInlineOperation();
    state0.local8 = ((int)((((Field004973e1_1360_unsigned *)(this))->value - 72)) / (int)(18));
    finishInlineOperation();
    state0.local12 = ((int)((((Field004973e1_1364_unsigned *)(this))->value - 89)) / (int)(18));
    state0.local20 = ((Field004973e1_1385_unsignedchar *)(this))->value;
    state0.local4 = (unsigned)data004973e1_5356e8;
    state0.local16 = 0;
    for (; state0.local16 < 10; ++state0.local16)
    {
        if (((1u << state0.local16) & ((unsigned *)((char *)this + 4619))[0]) == 0)
        {
            if (*(unsigned *)(state0.local4) == state0.local8)
            {
                if (((Field004973e1_4_unsigned *)(state0.local4))->value == state0.local12)
                {
                    if (((Field004973e1_8_unsigned *)(state0.local4))->value == state0.local20)
                    {
                        ((Field004973e1_4619_unsigned *)(this))->value |=
                            (1 << (unsigned char)(*(unsigned char *)&state0.local16));
                        fn004973e1_004971B9(state0.local16, 1);
                        break;
                    }
                }
            }
        }
        state0.local4 += 12;
    }
    if (((Field004973e1_4619_unsigned *)(this))->value == 1023)
    {
        global004973e1_0055B8DF = 1;
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target004973e1_0044430E *)((unsigned)data004973e1_55b718))->fn004973e1_0044430E(111, 2);
        ((Target004973e1_0044430E *)((unsigned)data004973e1_55b718))->fn004973e1_0044430E(114, 1);
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x466427
struct SaveFlags
{
    void Read(int, unsigned char *);
    void Write(int, unsigned char *);
};
extern "C" SaveFlags flagsBySlot;
struct FlagSelection
{
    char pad[284];
    int current;
    void Select(int);
    void Update(int, int, int);
};
void FlagSelection::Update(int slot, int bit, int set)
{
    unsigned char flags[16];
    if (current == slot)
    {
        Select(bit);
        return;
    }
    flagsBySlot.Read(slot, flags);
    if (set)
    {
        flags[bit / 8] = flags[bit / 8] | (1 << (bit % 8));
    }
    else
    {
        flags[bit / 8] = flags[bit / 8] & (255 - (1 << (bit % 8)));
    }
    flagsBySlot.Write(slot, flags);
}
#endif

#if RETAIL_ROUTINE == 0x509d6a
struct TrackKey
{
    float time;
    char pad[28];
};
struct Track
{
    char pad[0xa8];
    int count;
    TrackKey *keys;
};
extern "C" float timeUnits;
struct TrackCursor
{
    int state;
    Track *source;
    int a, b, last, first, second, third;
    char gap[8];
    int count;
    TrackCursor(Track *);
};
TrackCursor::TrackCursor(Track *track)
{
    first = 0;
    second = 0;
    third = 0;
    source = track;
    a = 0;
    b = 0;
    state = 0;
    count = source->count;
    last = (int)(*(float *)(((count - 1) << 5) + (unsigned)source->keys) * timeUnits);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48eea7
struct Frame48eea7
{
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0048eea7_5_unsignedchar
{
    char prefix[5];
    unsigned char value;
};
struct Field0048eea7_4_unsignedchar
{
    char prefix[4];
    unsigned char value;
};
struct Field0048eea7_2_unsignedshort
{
    char prefix[2];
    unsigned short value;
};
struct RetailRecord0048eea7
{
    unsigned fn0048eea7_0048C98D(unsigned, unsigned, unsigned);
    void operation0048eea7Void();
};
void RetailRecord0048eea7::operation0048eea7Void()
{
    Frame48eea7 frame;
    frame.local4 = ((unsigned)this + 519);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)30; ++frame.local12, frame.local4 += 10)
    {
        if (((unsigned char)(((Field0048eea7_5_unsignedchar *)(frame.local4))->value) & 1) != 0)
        {
            if (((unsigned char)(((Field0048eea7_5_unsignedchar *)(frame.local4))->value) & 4) != 0)
            {
                ((Field0048eea7_5_unsignedchar *)(frame.local4))->value =
                    (unsigned char)(((unsigned char)(((Field0048eea7_5_unsignedchar *)(frame.local4))->value) & 251));
                continue;
            }
            frame.local8 = (unsigned)&(
                *(unsigned *)((short)(*(unsigned short *)(frame.local4)) +
                              (((signed char)(((Field0048eea7_4_unsignedchar *)(frame.local4))->value) * 5)) * 8));
            if (((int)frame.local8 > (int)719) || ((int)frame.local8 < (int)0))
            {
                ((Field0048eea7_5_unsignedchar *)(frame.local4))->value = 0;
            }
            else
            {
                if (fn0048eea7_0048C98D((short)(*(unsigned short *)(frame.local4)),
                                        (short)(((Field0048eea7_2_unsignedshort *)(frame.local4))->value),
                                        frame.local8) != 0)
                {
                    ((Field0048eea7_5_unsignedchar *)(frame.local4))->value = 0;
                }
                else
                {
                    *(unsigned short *)(frame.local4) = (unsigned short)(frame.local8);
                }
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x455abe
struct Frame455abe
{

    unsigned local284;
    unsigned local280;
    unsigned local276;
    unsigned local272;
    unsigned local268;
    unsigned char unused24[252];
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
extern "C" unsigned fn00455abe_0050F420(unsigned, unsigned);
struct RetailRecord00455abe
{
    unsigned operation00455abeResult();
};
unsigned RetailRecord00455abe::operation00455abeResult()
{
    Frame455abe frame;
    frame.local272 = 0;
    for (; (int)frame.local272 < (int)5; ++frame.local272)
    {
        frame.local8 = (((frame.local272 * 26) + ((unsigned)this)) + 1399);
        memset((void *)((unsigned)&(frame.local268)), 0, 256);
        frame.local12 = (unsigned)&(frame.local268);
        frame.local4 = 1;
        frame.local280 = 0;
        for (; (int)frame.local280 < (int)26; ++frame.local280)
        {
            *(unsigned char *)&frame.local284 = (unsigned char)(*(unsigned char *)(frame.local8));
            ++frame.local8;
            if (*(unsigned char *)&frame.local284 == 0)
            {
                break;
            }
            if (*(unsigned char *)&frame.local284 == 32)
            {
                if (frame.local4 == 0)
                {
                    *(unsigned char *)(frame.local12) = (unsigned char)(*(unsigned char *)&frame.local284);
                    ++frame.local12;
                    frame.local4 = 1;
                }
            }
            else
            {
                *(unsigned char *)(frame.local12) = (unsigned char)(*(unsigned char *)&frame.local284);
                ++frame.local12;
                frame.local4 = 0;
            }
        }
        --frame.local12;
        for (; frame.local12 >= (unsigned)&(frame.local268); --frame.local12)
        {
            if (*(unsigned char *)(frame.local12) == 32)
            {
                *(unsigned char *)(frame.local12) = 0;
            }
            else
            {
                break;
            }
        }
        frame.local276 =
            fn00455abe_0050F420((unsigned)&(frame.local268), (((frame.local272 * 26) + ((unsigned)this)) + 1269));
        if (frame.local272 == 4)
        {
            if (frame.local276 != 0)
            {
                frame.local276 = fn00455abe_0050F420((unsigned)&(frame.local268), ((unsigned)((unsigned)this) + 1243));
            }
        }
        if (frame.local276 != 0)
        {
            break;
        }
    }
    if ((int)frame.local272 < (int)5)
    {
        return (unsigned)(0);
    }
    return (unsigned)(1);
}

#endif

#if RETAIL_ROUTINE == 0x410720
struct Frame410720
{
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00410720_1315_unsigned
{
    char prefix[1315];
    unsigned value;
};
struct Field00410720_1243_unsigned
{
    char prefix[1243];
    unsigned value;
};
struct Field00410720_1319_unsigned
{
    char prefix[1319];
    unsigned value;
};
struct Field00410720_1392_unsigned
{
    char prefix[1392];
    unsigned value;
};
struct Field00410720_1311_unsigned
{
    char prefix[1311];
    unsigned value;
};
struct Field00410720_95_unsignedchar
{
    char prefix[95];
    unsigned char value;
};
struct Field00410720_30_unsigned
{
    char prefix[30];
    unsigned value;
};
struct RetailRecord00410720
{
    unsigned fn00410720_00413F9E(unsigned, unsigned, unsigned);
    unsigned fn00410720_00410949(unsigned);
    void operation00410720Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00410720::operation00410720Void(unsigned arg1, unsigned arg2)
{
    Frame410720 frame;
    fn00410720_00413F9E(arg1, arg2, ((Field00410720_1315_unsigned *)(((unsigned)this)))->value);
    if (((Field00410720_1243_unsigned *)(((unsigned)this)))->value == 0xffffffffu)
    {
        if (((Field00410720_1243_unsigned *)(((unsigned)this)))->value ==
            ((Field00410720_1319_unsigned *)(((unsigned)this)))->value)
        {
            return;
        }
    }
    ((Field00410720_1319_unsigned *)(((unsigned)this)))->value =
        ((Field00410720_1243_unsigned *)(((unsigned)this)))->value;
    --((Field00410720_1392_unsigned *)(((unsigned)this)))->value;
    frame.local8 = ((((Field00410720_1315_unsigned *)(((unsigned)this)))->value << 2) +
                    ((Field00410720_1311_unsigned *)(((unsigned)this)))->value);
    *(unsigned short *)(frame.local8) = (unsigned short)(arg1);
    frame.local8 += 2;
    *(unsigned short *)(frame.local8) = (unsigned short)(arg2);
    frame.local8 += 2;
    ++((Field00410720_1315_unsigned *)(((unsigned)this)))->value;
    if (((Field00410720_1315_unsigned *)(((unsigned)this)))->value == 4000)
    {
        ((Field00410720_1315_unsigned *)(((unsigned)this)))->value = 0;
    }
    frame.local4 = (((unsigned)this) + 1464);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)15; ++frame.local12, frame.local4 += 96)
    {
        if (((unsigned char)(((Field00410720_95_unsignedchar *)(frame.local4))->value) & 1) == 0)
        {
            continue;
        }
        if (((unsigned char)(((Field00410720_95_unsignedchar *)(frame.local4))->value) & 2) != 0)
        {
            continue;
        }
        if (((unsigned char)(((Field00410720_95_unsignedchar *)(frame.local4))->value) & 8) != 0)
        {
            if (((unsigned *)((char *)((unsigned)this) + 1311))[1] ==
                ((Field00410720_30_unsigned *)(frame.local4))->value)
            {
                ((Field00410720_95_unsignedchar *)(frame.local4))->value =
                    (unsigned char)(((unsigned char)(((Field00410720_95_unsignedchar *)(frame.local4))->value) & 247));
            }
        }
        if (((Field00410720_1392_unsigned *)(((unsigned)this)))->value == 0)
        {
            fn00410720_00410949(frame.local4);
        }
    }
    if (((Field00410720_1392_unsigned *)(((unsigned)this)))->value == 0)
    {
        ((Field00410720_1392_unsigned *)(((unsigned)this)))->value = 8;
    }
}

#endif
