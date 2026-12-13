#pragma pack(1)
#if RETAIL_ROUTINE == 0x5089b3
static inline void finishInlineOperation()
{
    return;
}
struct Frame5089b3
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
struct Field005089b3_32_unsigned
{
    char prefix[32];
    unsigned value;
};
struct Field005089b3_16_unsigned
{
    char prefix[16];
    unsigned value;
};
struct Field005089b3_36_unsigned
{
    char prefix[36];
    unsigned value;
};
struct Field005089b3_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct Field005089b3_4_unsigned
{
    char prefix[4];
    unsigned value;
};
extern "C" unsigned global005089b3_00524390;
struct RetailRecord005089b3
{
    unsigned fn005089b3_00507B40();
    unsigned fn005089b3_0050861A(unsigned);
    unsigned fn005089b3_00508810(unsigned, unsigned);
    unsigned operation005089b3Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord005089b3::operation005089b3Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame5089b3 frame;
    finishInlineOperation();
    fn005089b3_00507B40();
    if (*(float *)&(arg3) != *(float *)&(global005089b3_00524390))
    {
        fn005089b3_0050861A(arg3);
    }
    if (*(float *)&(arg2) != *(float *)&(global005089b3_00524390))
    {
        frame.local16 = ((Field005089b3_32_unsigned *)(((unsigned)this)))->value;
        frame.local20 = ((Field005089b3_16_unsigned *)(((unsigned)this)))->value;
        frame.local24 = *(unsigned *)(((unsigned)this));
        frame.local12 = frame.local24;
        frame.local8 = frame.local20;
        frame.local4 = frame.local16;
        finishInlineOperation();
        fn005089b3_00508810((unsigned)&(frame.local12), arg2);
    }
    if (*(float *)&(arg1) != *(float *)&(global005089b3_00524390))
    {
        frame.local28 = ((Field005089b3_36_unsigned *)(((unsigned)this)))->value;
        frame.local32 = ((Field005089b3_20_unsigned *)(((unsigned)this)))->value;
        frame.local36 = ((Field005089b3_4_unsigned *)(((unsigned)this)))->value;
        frame.local12 = frame.local36;
        frame.local8 = frame.local32;
        frame.local4 = frame.local28;
        finishInlineOperation();
        fn005089b3_00508810((unsigned)&(frame.local12), arg1);
    }
    return (unsigned)(this);
}
#endif

#if RETAIL_ROUTINE == 0x487305
struct Target00487305_0049926A
{
    unsigned fn00487305_0049926A(unsigned, unsigned, unsigned);
};
struct Target00487305_00499384
{
    unsigned fn00487305_00499384(unsigned);
};
struct Field00487305_1004_unsigned
{
    char prefix[1004];
    unsigned value;
};
struct Field00487305_136_unsigned
{
    char prefix[136];
    unsigned value;
};
struct Field00487305_940_unsigned
{
    char prefix[940];
    unsigned value;
};
struct Field00487305_976_unsigned
{
    char prefix[976];
    unsigned value;
};
struct Field00487305_84_unsigned
{
    char prefix[84];
    unsigned value;
};
struct Field00487305_948_unsigned
{
    char prefix[948];
    unsigned value;
};
struct Field00487305_132_unsigned
{
    char prefix[132];
    unsigned value;
};
struct Field00487305_952_unsigned
{
    char prefix[952];
    unsigned value;
};
struct Field00487305_944_unsigned
{
    char prefix[944];
    unsigned value;
};
extern "C" unsigned global00487305_00533210;
struct RetailRecord00487305
{
    virtual void slot0();
    virtual unsigned slot1(unsigned);
    unsigned operation00487305Void(unsigned arg1);
};
unsigned RetailRecord00487305::operation00487305Void(unsigned arg1)
{
    if (((Field00487305_1004_unsigned *)(this))->value == 0)
    {
        return (unsigned)(this);
    }
    if ((int)((Field00487305_136_unsigned *)(this))->value > (int)arg1)
    {
        if (((Field00487305_940_unsigned *)(this))->value == 0)
        {
            if (((Field00487305_976_unsigned *)(this))->value != 0)
            {
                ((Target00487305_0049926A *)(global00487305_00533210))
                    ->fn00487305_0049926A(((Field00487305_132_unsigned *)(this))->value,
                                          ((((Field00487305_84_unsigned *)(this))->value * 1) +
                                           ((Field00487305_948_unsigned *)(this))->value),
                                          0);
                ((Field00487305_952_unsigned *)(this))->value =
                    ((Target00487305_00499384 *)(global00487305_00533210))
                        ->fn00487305_00499384(((Field00487305_132_unsigned *)(this))->value);
            }
            else
            {
                ((Target00487305_0049926A *)(global00487305_00533210))
                    ->fn00487305_0049926A(((Field00487305_132_unsigned *)(this))->value,
                                          ((Field00487305_84_unsigned *)(this))->value, 0);
            }
        }
        else
        {
            ((Field00487305_944_unsigned *)(this))->value = ((Field00487305_84_unsigned *)(this))->value;
        }
        ((Field00487305_136_unsigned *)(this))->value = 0;
    }
block4873e4:;
    if ((int)((Field00487305_136_unsigned *)(this))->value < (int)arg1)
    {
        slot1(0);
        goto block4873e4;
    }
    return (unsigned)(this);
}
#endif

#if RETAIL_ROUTINE == 0x486e41
struct Frame486e41
{
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00486e41_0049926A
{
    unsigned fn00486e41_0049926A(unsigned, unsigned, unsigned);
};
struct Target00486e41_00498F59
{
    unsigned fn00486e41_00498F59(unsigned, unsigned, unsigned);
};
struct Field00486e41_1004_unsigned
{
    char prefix[1004];
    unsigned value;
};
struct Field00486e41_936_unsigned
{
    char prefix[936];
    unsigned value;
};
struct Field00486e41_940_unsigned
{
    char prefix[940];
    unsigned value;
};
struct Field00486e41_976_unsigned
{
    char prefix[976];
    unsigned value;
};
struct Field00486e41_952_unsigned
{
    char prefix[952];
    unsigned value;
};
struct Field00486e41_132_unsigned
{
    char prefix[132];
    unsigned value;
};
struct Field00486e41_944_unsigned
{
    char prefix[944];
    unsigned value;
};
struct Field00486e41_4_unsignedshort
{
    char prefix[4];
    unsigned short value;
};
struct Field00486e41_136_unsigned
{
    char prefix[136];
    unsigned value;
};
extern "C" unsigned global00486e41_00533210;
struct RetailRecord00486e41
{
    unsigned fn00486e41_00486A79(unsigned, unsigned);
    unsigned operation00486e41Void();
};
unsigned RetailRecord00486e41::operation00486e41Void()
{
    Frame486e41 frame;
    if (((Field00486e41_1004_unsigned *)(this))->value == 0)
    {
        return (unsigned)(this);
    }
    frame.local16 = ((Field00486e41_936_unsigned *)(this))->value;
    frame.local12 = 0;
    frame.local8 = 0;
    if (((Field00486e41_940_unsigned *)(this))->value == 0)
    {
        if (((Field00486e41_976_unsigned *)(this))->value != 0)
        {
            ((Target00486e41_0049926A *)(global00486e41_00533210))
                ->fn00486e41_0049926A(((Field00486e41_132_unsigned *)(this))->value,
                                      ((Field00486e41_952_unsigned *)(this))->value, 0);
            if (((Target00486e41_00498F59 *)(global00486e41_00533210))
                    ->fn00486e41_00498F59(((Field00486e41_132_unsigned *)(this))->value, frame.local16, 16) != 16)
            {
                return (unsigned)(this);
            }
        }
        else
        {
            if (((Target00486e41_00498F59 *)(global00486e41_00533210))
                    ->fn00486e41_00498F59(((Field00486e41_132_unsigned *)(this))->value, frame.local16, 16) != 16)
            {
                return (unsigned)(this);
            }
        }
    }
    else
    {
        frame.local16 = (((Field00486e41_944_unsigned *)(this))->value + ((Field00486e41_936_unsigned *)(this))->value);
    }
    if (((Field00486e41_4_unsignedshort *)(frame.local16))->value == 61946)
    {
        frame.local4 = (*(unsigned *)(frame.local16) - 16);
        if ((int)frame.local4 > (int)0)
        {
            if (((Field00486e41_940_unsigned *)(this))->value == 0)
            {
                if (((Field00486e41_976_unsigned *)(this))->value != 0)
                {
                    if (((Target00486e41_00498F59 *)(global00486e41_00533210))
                            ->fn00486e41_00498F59(((Field00486e41_132_unsigned *)(this))->value,
                                                  (((Field00486e41_936_unsigned *)(this))->value + 16),
                                                  frame.local4) != frame.local4)
                    {
                        return (unsigned)(this);
                    }
                    ((Field00486e41_952_unsigned *)(this))->value += *(unsigned *)(frame.local16);
                }
                else
                {
                    if (((Target00486e41_00498F59 *)(global00486e41_00533210))
                            ->fn00486e41_00498F59(((Field00486e41_132_unsigned *)(this))->value,
                                                  (((Field00486e41_936_unsigned *)(this))->value + 16),
                                                  frame.local4) != frame.local4)
                    {
                        return (unsigned)(this);
                    }
                }
                fn00486e41_00486A79(((Field00486e41_936_unsigned *)(this))->value, 0);
            }
            else
            {
                fn00486e41_00486A79(
                    (((Field00486e41_944_unsigned *)(this))->value + ((Field00486e41_936_unsigned *)(this))->value), 0);
                ((Field00486e41_944_unsigned *)(this))->value += 16;
                ((Field00486e41_944_unsigned *)(this))->value += frame.local4;
            }
        }
        else
        {
            if (((Field00486e41_940_unsigned *)(this))->value != 0)
            {
                ((Field00486e41_944_unsigned *)(this))->value += 16;
            }
            if (((Field00486e41_976_unsigned *)(this))->value != 0)
            {
                ((Field00486e41_952_unsigned *)(this))->value += *(unsigned *)(frame.local16);
            }
        }
    }
    else
    {
        return (unsigned)(this);
    }
    ++((Field00486e41_136_unsigned *)(this))->value;
    return (unsigned)(this);
}
#endif
