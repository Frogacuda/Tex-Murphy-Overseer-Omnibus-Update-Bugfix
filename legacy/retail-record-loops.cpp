#pragma pack(1)
#if RETAIL_ROUTINE == 0x40df03
struct Target0040df03_004BABD8 { unsigned fn0040df03_004BABD8(); };
struct Dispatch0040df03Slot53Args0 {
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
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void reserved35();
    virtual void reserved36();
    virtual void reserved37();
    virtual void reserved38();
    virtual void reserved39();
    virtual void reserved40();
    virtual void reserved41();
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual void reserved51();
    virtual void reserved52();
    virtual unsigned invoke();
};
struct Field0040df03_473_unsigned { char prefix[473]; unsigned value; };
struct RetailRecord0040df03 {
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
    virtual unsigned slot41();
    unsigned fn0040df03_004BE535(unsigned);
    unsigned fn0040df03_0040ED97(unsigned);
    unsigned fn0040df03_0040EC55(unsigned);
    unsigned fn0040df03_0040EED9(unsigned);
    unsigned fn0040df03_0040F01B(unsigned);
    unsigned fn0040df03_0040E00B(unsigned);
    unsigned fn0040df03_0040E5E3();
    unsigned fn0040df03_0040E9FA(unsigned);
    void operation0040df03Void(unsigned arg1);
};
void RetailRecord0040df03::operation0040df03Void(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local8 = 2201;
    for (; (int)local8 <= (int)2214; ++local8) {
        local4 = fn0040df03_004BE535(local8);
        ((Target0040df03_004BABD8*)(local4))->fn0040df03_004BABD8();
        ((Dispatch0040df03Slot53Args0*)(local4))->invoke();
    }
    local4 = fn0040df03_004BE535(2093);
    ((Target0040df03_004BABD8*)(local4))->fn0040df03_004BABD8();
    ((Dispatch0040df03Slot53Args0*)(local4))->invoke();
    fn0040df03_0040ED97(*(unsigned char*)&arg1);
    fn0040df03_0040EC55(*(unsigned char*)&arg1);
    fn0040df03_0040EED9(*(unsigned char*)&arg1);
    fn0040df03_0040F01B(*(unsigned char*)&arg1);
    fn0040df03_0040E00B(arg1);
    if (*(unsigned char*)&arg1 == 0) {
        slot41();
        *(unsigned char*)&arg1 = 1;
    }
    fn0040df03_0040E5E3();
    fn0040df03_0040E9FA(arg1);
    ((Field0040df03_473_unsigned*)(this))->value = 1;
}

#endif

#if RETAIL_ROUTINE == 0x40e6e2
extern "C" unsigned char data0040e6e2_52f2b4[];
extern "C" unsigned fn0040e6e2_0040E785(unsigned);
extern "C" void operation0040e6e2Void(unsigned arg1)
{
    unsigned local4;
    local4 = 0;
    for (; (short)(((unsigned short*)data0040e6e2_52f2b4)[local4]) != 0xffffffffu; ++local4) {
        if ((short)(((unsigned short*)data0040e6e2_52f2b4)[local4]) != arg1) {
            block40e722: ;
            if ((short)(((unsigned short*)data0040e6e2_52f2b4)[local4]) != 0xffffffffu) {
                ++local4;
                goto block40e722;
            }
        } else {
            ++local4;
            block40e746: ;
            if ((short)(((unsigned short*)data0040e6e2_52f2b4)[local4]) != 0xffffffffu) {
                fn0040e6e2_0040E785((short)(((unsigned short*)data0040e6e2_52f2b4)[local4]));
                ++local4;
                goto block40e746;
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x427995
struct Field00427995_1340_unsigned { char prefix[1340]; unsigned value; };
struct RetailRecord00427995 {
    unsigned fn00427995_0042789C(unsigned);
    void operation00427995Void();
};
void RetailRecord00427995::operation00427995Void()
{
    unsigned local4;
    local4 = 0;
    for (; (int)((Field00427995_1340_unsigned*)(this))->value > (int)local4; ++local4) {
        fn00427995_0042789C(local4);
    }
}

#endif

#if RETAIL_ROUTINE == 0x444f5a
struct Indexed00444f5a_4_unsigned { char prefix[4]; unsigned value[1]; };
struct RetailRecord00444f5a {
    unsigned fn00444f5a_00444CEA();
    unsigned operation00444f5aResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00444f5a::operation00444f5aResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = 0;
    for (; (int)local4 < (int)4; ++local4) {
        *(unsigned*)(this + (local4) * 8) += arg1;
        *(unsigned*)((this) + (local4) * 8 + 4) += arg2;
    }
    return (unsigned)(fn00444f5a_00444CEA());
}

#endif

#if RETAIL_ROUTINE == 0x4501d0
extern "C" unsigned char data004501d0_55b718[];
struct Target004501d0_0044474A { unsigned fn004501d0_0044474A(); };
struct Target004501d0_0044450F { unsigned fn004501d0_0044450F(unsigned, unsigned); };
struct Target004501d0_00426E6E { unsigned fn004501d0_00426E6E(); };
extern "C" unsigned global004501d0_005300B8;
struct RetailRecord004501d0 {
    void operation004501d0Void();
};
void RetailRecord004501d0::operation004501d0Void()
{
    unsigned local4;
    ((Target004501d0_0044474A*)((unsigned)data004501d0_55b718))->fn004501d0_0044474A();
    local4 = 0;
    for (; (int)local4 <= (int)128; ++local4) {
        ((Target004501d0_0044450F*)((unsigned)data004501d0_55b718))->fn004501d0_0044450F(local4, 0);
    }
    if (global004501d0_005300B8 != 0) {
        ((Target004501d0_00426E6E*)(global004501d0_005300B8))->fn004501d0_00426E6E();
    }
}

#endif

#if RETAIL_ROUTINE == 0x463d34
extern "C" unsigned char data00463d34_533e28[];
struct Field00463d34_2_unsignedshort { char prefix[2]; unsigned short value; };
extern "C" unsigned fn00463d34_0040E785(unsigned);
struct RetailRecord00463d34 {
    void operation00463d34Void(unsigned arg1);
};
void RetailRecord00463d34::operation00463d34Void(unsigned arg1)
{
    unsigned local4;
    local4 = (unsigned)data00463d34_533e28;
    for (; (short)(*(unsigned short*)(local4)) != 0xffffffffu; local4 += 4) {
        if ((short)(*(unsigned short*)(local4)) == arg1) {
            fn00463d34_0040E785((short)(((Field00463d34_2_unsignedshort*)(local4))->value));
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x465b45
struct Field00465b45_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned fn00465b45_0050F420(unsigned, unsigned);
struct RetailRecord00465b45 {
    unsigned operation00465b45Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord00465b45::operation00465b45Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    local4 = arg2;
    for (; *(unsigned*)(local4) != 0; local4 += 8) {
        if (fn00465b45_0050F420(arg1, *(unsigned*)(local4)) == 0) {
            break;
        }
    }
    if (*(unsigned*)(local4) != 0) {
        return (unsigned)(((Field00465b45_4_unsigned*)(local4))->value);
    }
    return (unsigned)(arg3);
}

#endif

#if RETAIL_ROUTINE == 0x469579
struct Target00469579_004C13A0 { unsigned fn00469579_004C13A0(unsigned); };
struct Target00469579_004C1717 { unsigned fn00469579_004C1717(); };
struct Field00469579_4605_unsignedchar { char prefix[4605]; unsigned char value; };
extern "C" unsigned global00469579_00533214;
extern "C" unsigned fn00469579_0041F08B(unsigned, unsigned);
struct RetailRecord00469579 {
    unsigned fn00469579_00469098(unsigned, unsigned);
    unsigned fn00469579_00433F0C(unsigned, unsigned, unsigned);
    unsigned operation00469579Result();
};
unsigned RetailRecord00469579::operation00469579Result()
{
    unsigned local4;
    unsigned local8;
    local4 = ((Target00469579_004C13A0*)(global00469579_00533214))->fn00469579_004C13A0(0);
    local8 = 0;
    for (; (int)local8 < (int)3; ++local8) {
        fn00469579_00469098(local8, 1);
        fn00469579_0041F08B(1000, 0);
    }
    fn00469579_00469098(0xffffffffu, 1);
    if (((unsigned char)(((Field00469579_4605_unsignedchar*)(this))->value) & 1) == 0) {
        fn00469579_00433F0C(96, 8, 1);
        ((Field00469579_4605_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field00469579_4605_unsignedchar*)(this))->value) | 1));
    }
    return (unsigned)(((Target00469579_004C1717*)(global00469579_00533214))->fn00469579_004C1717());
}

#endif

#if RETAIL_ROUTINE == 0x4ac825
struct Field004ac825_4_unsignedshort { char prefix[4]; unsigned short value; };
struct Field004ac825_6_unsignedshort { char prefix[6]; unsigned short value; };
struct Field004ac825_2_unsignedshort { char prefix[2]; unsigned short value; };
struct Field004ac825_8_unsignedshort { char prefix[8]; unsigned short value; };
struct Field004ac825_10_unsignedshort { char prefix[10]; unsigned short value; };
struct Field004ac825_12_unsignedshort { char prefix[12]; unsigned short value; };
extern "C" unsigned fn004ac825_00460110(unsigned);
extern "C" unsigned fn004ac825_004AD9C0(unsigned);
struct RetailRecord004ac825 {
    void operation004ac825Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004ac825::operation004ac825Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)(((short)(((Field004ac825_4_unsignedshort*)(arg2))->value) - (short)(*(unsigned short*)(arg2))));
    *(unsigned short*)(arg1) = (unsigned short)(*(unsigned short*)(arg2));
    ((Field004ac825_2_unsignedshort*)(arg1))->value = (unsigned short)(((Field004ac825_6_unsignedshort*)(arg2))->value);
    ((Field004ac825_4_unsignedshort*)(arg1))->value = (unsigned short)(((short)(((Field004ac825_6_unsignedshort*)(arg2))->value) - (short)(((Field004ac825_2_unsignedshort*)(arg2))->value)));
    ((Field004ac825_6_unsignedshort*)(arg1))->value = (unsigned short)(((int)((short)(*(unsigned short*)&local4)) / (int)((short)(((Field004ac825_4_unsignedshort*)(arg1))->value))));
    ((Field004ac825_8_unsignedshort*)(arg1))->value = (unsigned short)(fn004ac825_00460110(((int)((short)(*(unsigned short*)&local4)) % (int)((short)(((Field004ac825_4_unsignedshort*)(arg1))->value)))));
    ((Field004ac825_10_unsignedshort*)(arg1))->value = (unsigned short)(fn004ac825_004AD9C0((short)(*(unsigned short*)&local4)));
    ((Field004ac825_12_unsignedshort*)(arg1))->value = (unsigned short)(((int)((short)(((Field004ac825_4_unsignedshort*)(arg1))->value)) / 2));
}

#endif

#if RETAIL_ROUTINE == 0x4eaefb
struct Indexed004eaefb_12_unsigned { char prefix[12]; unsigned value[1]; };
struct Field004eaefb_16548_unsigned { char prefix[16548]; unsigned value; };
struct RetailRecord004eaefb {
    unsigned operation004eaefbResult();
};
unsigned RetailRecord004eaefb::operation004eaefbResult()
{
    unsigned local4;
    local4 = 0;
    for (; (int)local4 < (int)10; ++local4) {
        if (((Indexed004eaefb_12_unsigned*)(this))->value[local4] != 0) {
            if (((Field004eaefb_16548_unsigned*)(((Indexed004eaefb_12_unsigned*)(this))->value[local4]))->value == 3) {
                return (unsigned)(local4);
            }
        }
    }
    return (unsigned)(0xffffffffu);
}

#endif

#if RETAIL_ROUTINE == 0x5031aa
struct Target005031aa_0050AD72 { unsigned fn005031aa_0050AD72(unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Field005031aa_48_unsigned { char prefix[48]; unsigned value; };
struct Field005031aa_272_unsigned { char prefix[272]; unsigned value; };
struct Field005031aa_4_unsigned { char prefix[4]; unsigned value; };
struct Field005031aa_276_unsigned { char prefix[276]; unsigned value; };
struct Field005031aa_8_unsigned { char prefix[8]; unsigned value; };
struct Field005031aa_100_unsigned { char prefix[100]; unsigned value; };
struct Field005031aa_252_unsigned { char prefix[252]; unsigned value; };
struct Field005031aa_180_unsigned { char prefix[180]; unsigned value; };
struct Field005031aa_200_unsigned { char prefix[200]; unsigned value; };
struct RetailRecord005031aa {
    unsigned fn005031aa_00502F3C();
    unsigned operation005031aaResult(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
unsigned RetailRecord005031aa::operation005031aaResult(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    unsigned local4;
    unsigned local8;
    fn005031aa_00502F3C();
    if (((Field005031aa_48_unsigned*)(this))->value != 0) {
        local4 = 0;
        for (; (int)((Field005031aa_4_unsigned*)(((Field005031aa_272_unsigned*)(this))->value))->value > (int)local4; ++local4) {
            ((unsigned*)(((Field005031aa_8_unsigned*)(((Field005031aa_272_unsigned*)(this))->value))->value))[local4] = (~(((unsigned*)(((Field005031aa_8_unsigned*)(((Field005031aa_276_unsigned*)(this))->value))->value))[local4]) & ((unsigned*)(((Field005031aa_48_unsigned*)(((Field005031aa_100_unsigned*)(this))->value))->value))[local4]);
        }
    } else {
        local8 = 0;
        for (; (int)((Field005031aa_4_unsigned*)(((Field005031aa_272_unsigned*)(this))->value))->value > (int)local8; ++local8) {
            ((unsigned*)(((Field005031aa_8_unsigned*)(((Field005031aa_272_unsigned*)(this))->value))->value))[local8] = ~(((unsigned*)(((Field005031aa_8_unsigned*)(((Field005031aa_276_unsigned*)(this))->value))->value))[local8]);
        }
    }
    ((Field005031aa_200_unsigned*)(this))->value = ((Target005031aa_0050AD72*)(((Field005031aa_180_unsigned*)(this))->value))->fn005031aa_0050AD72(arg1, arg2, arg3, arg4, ((Field005031aa_252_unsigned*)(this))->value);
    return (unsigned)(((Field005031aa_200_unsigned*)(this))->value);
}

#endif

#if RETAIL_ROUTINE == 0x50907d
extern "C" unsigned char data0050907d_5243a0[];
struct RetailRecord0050907d {
    void operation0050907dVoid();
};
void RetailRecord0050907d::operation0050907dVoid()
{
    *(unsigned*)(this) = (unsigned)data0050907d_5243a0;
}

#endif

#if RETAIL_ROUTINE == 0x50909c
struct Block0050909cSize44 { unsigned char bytes[44]; };
struct RetailRecord0050909c {
    unsigned operation0050909cResult(unsigned arg1);
};
unsigned RetailRecord0050909c::operation0050909cResult(unsigned arg1)
{
    if (arg1 != 0) {
        *(Block0050909cSize44*)((this + 28)) = *(Block0050909cSize44*)(arg1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x509116
struct Field00509116_328_unsigned { char prefix[328]; unsigned value; };
struct Field00509116_332_unsigned { char prefix[332]; unsigned value; };
struct Field00509116_336_unsigned { char prefix[336]; unsigned value; };
struct Field00509116_44_unsigned { char prefix[44]; unsigned value; };
struct Field00509116_48_unsigned { char prefix[48]; unsigned value; };
struct RetailRecord00509116 {
    unsigned fn00509116_005091A3(unsigned, unsigned, unsigned);
    unsigned operation00509116Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord00509116::operation00509116Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    ((Field00509116_328_unsigned*)(this))->value = arg1;
    ((Field00509116_332_unsigned*)(this))->value = arg2;
    ((Field00509116_336_unsigned*)(this))->value = arg3;
    ((Field00509116_44_unsigned*)(this))->value = fn00509116_005091A3(((Field00509116_328_unsigned*)(this))->value, ((Field00509116_332_unsigned*)(this))->value, ((Field00509116_336_unsigned*)(this))->value);
    if (arg2 != 0) {
        ((Field00509116_48_unsigned*)(this))->value = 2;
    } else {
        ((Field00509116_48_unsigned*)(this))->value = 1;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x5091a3
struct RetailRecord005091a3 {
    unsigned operation005091a3Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord005091a3::operation005091a3Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    if (arg3 == 1) {
        if (arg1 == 0) {
            if (arg2 == 0) {
                return (unsigned)(3);
            }
        }
        if (arg1 == 0) {
            if (arg2 == 1) {
                return (unsigned)(4);
            }
        }
        if (arg1 == 1) {
            if (arg2 == 0) {
                return (unsigned)(5);
            }
        }
        if (arg1 == 1) {
            if (arg2 == 1) {
                return (unsigned)(6);
            }
        }
    } else {
        if (arg2 == 1) {
            return (unsigned)(2);
        } else {
            return (unsigned)(1);
        }
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x509387
extern "C" unsigned char data00509387_5546c8[];
struct RetailRecord00509387 {
    unsigned operation00509387Result(unsigned arg1);
};
unsigned RetailRecord00509387::operation00509387Result(unsigned arg1)
{
    return (unsigned)((unsigned)data00509387_5546c8);
}

#endif

#if RETAIL_ROUTINE == 0x5093f0
struct RetailRecord005093f0 {
    unsigned operation005093f0Result(unsigned arg1);
};
unsigned RetailRecord005093f0::operation005093f0Result(unsigned arg1)
{
    return (unsigned)(0xffffffffu);
}

#endif

#if RETAIL_ROUTINE == 0x5094d5
extern "C" unsigned char data005094d5_5243fc[];
struct Field005094d5_24_unsigned { char prefix[24]; unsigned value; };
extern "C" unsigned fn005094d5_0050CF06(unsigned);
struct RetailRecord005094d5 {
    void operation005094d5Void();
};
void RetailRecord005094d5::operation005094d5Void()
{
    *(unsigned*)(this) = (unsigned)data005094d5_5243fc;
    if (((Field005094d5_24_unsigned*)(this))->value != 0) {
        fn005094d5_0050CF06(((Field005094d5_24_unsigned*)(this))->value);
    }
}

#endif

#if RETAIL_ROUTINE == 0x50cf06
extern "C" unsigned fn0050cf06_004242BB(unsigned);
extern "C" unsigned operation0050cf06Result(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local4 = arg1;
    local8 = local4;
    return (unsigned)(fn0050cf06_004242BB(local8));
}

#endif

#if RETAIL_ROUTINE == 0x40e785
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data0040e785_55c313[];
extern "C" unsigned char data0040e785_52f2b8[];
struct Field0040e785_2_unsignedshort { char prefix[2]; unsigned short value; };
extern "C" unsigned char global0040e785_0055D719;
extern "C" unsigned short global0040e785_0055B825;
extern "C" unsigned fn0040e785_0040E873(unsigned);
extern "C" unsigned fn0040e785_0040E785(unsigned);
extern "C" void operation0040e785Void(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    if ((int)arg1 >= (int)0) {
        local8 = 1;
    } else {
        arg1 = (0 - arg1);
        local8 = 0;
    }
    finishInlineOperation();
    if (((unsigned char)(((unsigned char*)data0040e785_55c313)[arg1]) & 1) == 0) {
        ((unsigned char*)data0040e785_55c313)[arg1] = (unsigned char)(((unsigned char)(((unsigned char*)data0040e785_55c313)[arg1]) | 1));
        global0040e785_0055D719 = 1;
        finishInlineOperation();
        global0040e785_0055B825 = (unsigned short)(((short)(global0040e785_0055B825) + (short)(*(unsigned short*)&local8)));
        global0040e785_0055D719 = 1;
        finishInlineOperation();
        global0040e785_0055D719 = 1;
        finishInlineOperation();
        fn0040e785_0040E873(arg1);
    }
    local4 = (unsigned)data0040e785_52f2b8;
    for (; (short)(*(unsigned short*)(local4)) != 0xffffffffu; local4 += 4) {
        if ((short)(*(unsigned short*)(local4)) == arg1) {
            fn0040e785_0040E785((short)(((Field0040e785_2_unsignedshort*)(local4))->value));
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x40fd65
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data0040fd65_52f400[];
extern "C" unsigned char data0040fd65_55c713[];
extern "C" unsigned char global0040fd65_0055D719;
extern "C" void operation0040fd65Void(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local4 = 0;
    for (; (short)(((unsigned short*)data0040fd65_52f400)[local4]) != 0xffffffffu; ++local4) {
        if ((short)(((unsigned short*)data0040fd65_52f400)[local4]) != arg1) {
            block40fda5: ;
            if ((short)(((unsigned short*)data0040fd65_52f400)[local4]) != 0xffffffffu) {
                ++local4;
                goto block40fda5;
            }
        } else {
            ++local4;
            block40fdc9: ;
            if ((short)(((unsigned short*)data0040fd65_52f400)[local4]) != 0xffffffffu) {
                local8 = (short)(((unsigned short*)data0040fd65_52f400)[local4]);
                if (((unsigned char*)data0040fd65_55c713)[local8] != 2) {
                    ((unsigned char*)data0040fd65_55c713)[local8] = 1;
                }
                global0040fd65_0055D719 = 1;
                finishInlineOperation();
                ++local4;
                goto block40fdc9;
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x471fc4
static inline void finishInlineOperation() { return; }
struct Target00471fc4_00444EC4 { unsigned fn00471fc4_00444EC4(unsigned, unsigned); };
struct Field00471fc4_24_unsigned { char prefix[24]; unsigned value; };
struct Field00471fc4_20_unsigned { char prefix[20]; unsigned value; };
struct Field00471fc4_240_unsigned { char prefix[240]; unsigned value; };
struct Field00471fc4_244_unsigned { char prefix[244]; unsigned value; };
struct Indexed00471fc4_248_unsigned { char prefix[248]; unsigned value[1]; };
struct RetailRecord00471fc4 {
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
    virtual unsigned slot43();
    unsigned fn00471fc4_004BAD71();
    void operation00471fc4Void();
};
void RetailRecord00471fc4::operation00471fc4Void()
{
    unsigned local4;
    finishInlineOperation();
    fn00471fc4_004BAD71();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00471fc4_00444EC4*)(((Field00471fc4_240_unsigned*)(this))->value))->fn00471fc4_00444EC4(((Field00471fc4_20_unsigned*)(this))->value, ((Field00471fc4_24_unsigned*)(this))->value);
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00471fc4_00444EC4*)(((Field00471fc4_244_unsigned*)(this))->value))->fn00471fc4_00444EC4(((Field00471fc4_20_unsigned*)(this))->value, ((Field00471fc4_24_unsigned*)(this))->value);
    local4 = 0;
    for (; (int)local4 < (int)14; ++local4) {
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target00471fc4_00444EC4*)(((Indexed00471fc4_248_unsigned*)(this))->value[local4]))->fn00471fc4_00444EC4(((Field00471fc4_20_unsigned*)(this))->value, ((Field00471fc4_24_unsigned*)(this))->value);
    }
    slot43();
}

#endif