#pragma pack(1)
#if RETAIL_ROUTINE == 0x412d54
struct Field00412d54_95_unsignedchar
{
    char prefix[95];
    unsigned char value;
};
struct Field00412d54_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field00412d54_4_unsigned
{
    char prefix[4];
    unsigned value;
};
struct Field00412d54_1243_unsigned
{
    char prefix[1243];
    unsigned value;
};
struct Field00412d54_94_unsignedchar
{
    char prefix[94];
    unsigned char value;
};
struct RetailRecord00412d54
{
    unsigned fn00412d54_004131A5(unsigned, unsigned, unsigned, unsigned);
    unsigned fn00412d54_00412E49(unsigned);
    unsigned fn00412d54_00412FCE(unsigned);
    unsigned fn00412d54_00410949(unsigned);
    void operation00412d54Void();
};
void RetailRecord00412d54::operation00412d54Void()
{
    unsigned local4;
    unsigned local8;
    local4 = (((unsigned)this) + 1464);
    local8 = 0;
    for (; (int)local8 < (int)15; ++local8, local4 += 96)
    {
        if (((unsigned char)(((Field00412d54_95_unsignedchar *)(local4))->value) & 1) == 0)
        {
            continue;
        }
        if (((unsigned char)(((Field00412d54_95_unsignedchar *)(local4))->value) & 2) != 0)
        {
            fn00412d54_004131A5(((Field00412d54_4_unsigned *)(local4))->value,
                                ((Field00412d54_8_unsigned *)(local4))->value, (local4 + 12), (local4 + 16));
            ((Field00412d54_95_unsignedchar *)(local4))->value =
                (unsigned char)(((unsigned char)(((Field00412d54_95_unsignedchar *)(local4))->value) & 253));
            continue;
        }
        if (((unsigned char)(((Field00412d54_95_unsignedchar *)(local4))->value) & 8) != 0)
        {
            fn00412d54_00412E49(local4);
        }
        else
        {
            fn00412d54_00412FCE(local4);
        }
        if ((int)((Field00412d54_1243_unsigned *)(((unsigned)this)))->value >= (int)0)
        {
            fn00412d54_00410949(local4);
        }
        ((Field00412d54_94_unsignedchar *)(local4))->value = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4339b7
static inline void finishInlineOperation()
{
    return;
}
struct Frame4339b7
{
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target004339b7_0041BF43
{
    unsigned fn004339b7_0041BF43(unsigned);
};
struct Field004339b7_4296_unsigned
{
    char prefix[4296];
    unsigned value;
};
struct Field004339b7_4264_unsigned
{
    char prefix[4264];
    unsigned value;
};
struct Field004339b7_4256_unsigned
{
    char prefix[4256];
    unsigned value;
};
struct Field004339b7_50_unsigned
{
    char prefix[50];
    unsigned value;
};
struct Field004339b7_35_unsignedchar
{
    char prefix[35];
    unsigned char value;
};
struct Field004339b7_281_unsigned
{
    char prefix[281];
    unsigned value;
};
struct Field004339b7_4268_unsigned
{
    char prefix[4268];
    unsigned value;
};
struct Field004339b7_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field004339b7_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field004339b7_2_unsignedshort
{
    char prefix[2];
    unsigned short value;
};
struct Field004339b7_33_unsignedchar
{
    char prefix[33];
    unsigned char value;
};
struct Field004339b7_4_unsignedchar
{
    char prefix[4];
    unsigned char value;
};
struct Field004339b7_5_unsignedchar
{
    char prefix[5];
    unsigned char value;
};
struct Field004339b7_4605_unsignedchar
{
    char prefix[4605];
    unsigned char value;
};
struct Field004339b7_4272_unsigned
{
    char prefix[4272];
    unsigned value;
};
struct RetailRecord004339b7
{
    void operation004339b7Void();
};
void RetailRecord004339b7::operation004339b7Void()
{
    Frame4339b7 frame;
    frame.local16 = 0;
    if (((Field004339b7_4296_unsigned *)(((unsigned)this)))->value != 0)
    {
        ((Target004339b7_0041BF43 *)(((Field004339b7_4296_unsigned *)(((unsigned)this)))->value))
            ->fn004339b7_0041BF43(((Field004339b7_4264_unsigned *)(((unsigned)this)))->value);
    }
    frame.local8 = ((Field004339b7_4256_unsigned *)(((unsigned)this)))->value;
    for (; frame.local8 != 0; frame.local8 = ((Field004339b7_50_unsigned *)(frame.local8))->value)
    {
        ((Field004339b7_35_unsignedchar *)(frame.local8))->value = (unsigned char)(*(unsigned char *)&frame.local16);
        ++frame.local16;
    }
    frame.local8 = (((unsigned)this) + 1352);
    *(unsigned short *)(((Field004339b7_4268_unsigned *)(((unsigned)this)))->value) =
        (unsigned short)(((Field004339b7_281_unsigned *)(((unsigned)this)))->value);
    frame.local4 = (((Field004339b7_4268_unsigned *)(((unsigned)this)))->value + 2);
    frame.local12 = ((Field004339b7_281_unsigned *)(((unsigned)this)))->value;
    for (; frame.local12 != 0; --frame.local12)
    {
        finishInlineOperation();
        *(unsigned short *)(frame.local4) = (unsigned short)(((Field004339b7_8_unsigned *)(frame.local8))->value);
        finishInlineOperation();
        ((Field004339b7_2_unsignedshort *)(frame.local4))->value =
            (unsigned short)(((Field004339b7_12_unsigned *)(frame.local8))->value);
        ((Field004339b7_4_unsignedchar *)(frame.local4))->value =
            (unsigned char)(((Field004339b7_33_unsignedchar *)(frame.local8))->value);
        ((Field004339b7_5_unsignedchar *)(frame.local4))->value =
            (unsigned char)(((Field004339b7_35_unsignedchar *)(frame.local8))->value);
        frame.local4 += 6;
        frame.local8 += 58;
    }
    *(unsigned char *)(((Field004339b7_4272_unsigned *)(((unsigned)this)))->value) =
        (unsigned char)(((Field004339b7_4605_unsignedchar *)(((unsigned)this)))->value);
}

#endif

#if RETAIL_ROUTINE == 0x410cba
struct Field00410cba_1400_unsigned
{
    char prefix[1400];
    unsigned value;
};
struct Field00410cba_1396_unsigned
{
    char prefix[1396];
    unsigned value;
};
struct Field00410cba_95_unsignedchar
{
    char prefix[95];
    unsigned char value;
};
struct RetailRecord00410cba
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
    unsigned fn00410cba_00411A66(unsigned, unsigned, unsigned);
    unsigned fn00410cba_00410DBC(unsigned, unsigned);
    unsigned fn00410cba_0041174C(unsigned);
    void operation00410cbaVoid();
};
void RetailRecord00410cba::operation00410cbaVoid()
{
    unsigned local4;
    unsigned local8;
    fn00410cba_00411A66(((Field00410cba_1396_unsigned *)(((unsigned)this)))->value,
                        ((Field00410cba_1400_unsigned *)(((unsigned)this)))->value, 1);
    local4 = (((unsigned)this) + 2808);
    local8 = 14;
    for (; (int)local8 >= (int)0; --local8, local4 -= 96)
    {
        if (((unsigned char)(((Field00410cba_95_unsignedchar *)(local4))->value) & 1) != 0)
        {
            fn00410cba_00410DBC(local4, 1);
        }
    }
    fn00410cba_0041174C(3);
    local4 = (((unsigned)this) + 1464);
    local8 = 0;
    for (; (int)local8 < (int)15; ++local8, local4 += 96)
    {
        if (((unsigned char)(((Field00410cba_95_unsignedchar *)(local4))->value) & 1) != 0)
        {
            fn00410cba_00410DBC(local4, 2);
        }
    }
    fn00410cba_00411A66(((Field00410cba_1396_unsigned *)(((unsigned)this)))->value,
                        ((Field00410cba_1400_unsigned *)(((unsigned)this)))->value, 2);
    slot61();
}

#endif

#if RETAIL_ROUTINE == 0x50bcc1
struct Frame50bcc1
{
    unsigned local40;
    unsigned local36;
    unsigned local32;
    unsigned local28;
    unsigned char unused16[8];
    unsigned local16;
    unsigned char unused28[8];
    unsigned local4;
};
struct Field0050bcc1_104_unsigned
{
    char prefix[104];
    unsigned value;
};
struct Field0050bcc1_10_unsignedshort
{
    char prefix[10];
    unsigned short value;
};
struct Field0050bcc1_92_unsigned
{
    char prefix[92];
    unsigned value;
};
struct Field0050bcc1_2_unsignedshort
{
    char prefix[2];
    unsigned short value;
};
struct RetailRecord0050bcc1
{
    unsigned fn0050bcc1_0050AF6F(unsigned, unsigned, unsigned, unsigned);
    unsigned fn0050bcc1_0050BCC1(unsigned, unsigned);
    unsigned fn0050bcc1_0050BC2D(unsigned, unsigned);
    void operation0050bcc1Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0050bcc1::operation0050bcc1Void(unsigned arg1, unsigned arg2)
{
    Frame50bcc1 frame;
    frame.local4 = (((arg1 & 32767) * 18) + ((Field0050bcc1_104_unsigned *)(this))->value);
    frame.local32 = ((((short)(((Field0050bcc1_10_unsignedshort *)(frame.local4))->value) << 2) * 5) +
                     ((Field0050bcc1_92_unsigned *)(this))->value);
    frame.local40 = (unsigned)&(frame.local28);
    frame.local36 = (unsigned)&(frame.local16);
    fn0050bcc1_0050AF6F(arg2, frame.local32, (unsigned)&(frame.local40), (unsigned)&(frame.local36));
    if (frame.local40 != 0)
    {
        if ((short)(*(unsigned short *)(frame.local4)) != 0)
        {
            fn0050bcc1_0050BCC1((short)(*(unsigned short *)(frame.local4)), frame.local40);
        }
        else
        {
            *(unsigned short *)(frame.local4) = (unsigned short)(fn0050bcc1_0050BC2D(arg1, frame.local40));
        }
    }
    if (frame.local36 != 0)
    {
        if ((short)(((Field0050bcc1_2_unsignedshort *)(frame.local4))->value) != 0)
        {
            fn0050bcc1_0050BCC1((short)(((Field0050bcc1_2_unsignedshort *)(frame.local4))->value), frame.local36);
        }
        else
        {
            ((Field0050bcc1_2_unsignedshort *)(frame.local4))->value =
                (unsigned short)(fn0050bcc1_0050BC2D(arg1, frame.local36));
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x48a162
struct Frame48a162
{
    int local264;
    int local260;
    int local256;
    unsigned char tail[252];
};
extern "C" unsigned char data0048a162_534c10[];
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
struct Target0048a162_004D35AA
{
    unsigned fn0048a162_004D35AA(unsigned, unsigned, unsigned);
};
extern "C" unsigned global0048a162_0053321C;
extern "C" unsigned operation0048a162Result(unsigned arg1, unsigned arg2)
{
    Frame48a162 frame;
    frame.local260 = 0;
    frame.local264 = arg1;
    for (; ((int)frame.local264 <= (int)arg2) || (arg2 == 0xffffffffu); ++frame.local264)
    {
        ((Target0048a162_004D35AA *)(global0048a162_0053321C))
            ->fn0048a162_004D35AA(frame.local264, (unsigned)&(frame.local256), 256);
        if (strcmp((const char *)((unsigned)&(frame.local256)), (const char *)((unsigned)data0048a162_534c10)) == 0)
        {
            break;
        }
        frame.local260 += strlen((const char *)&frame.local256);
    }
    return (unsigned)(frame.local260);
}

#endif

#if RETAIL_ROUTINE == 0x43dafe
static inline void finishInlineOperation()
{
    return;
}
extern "C" __declspec(dllimport) unsigned __stdcall import0043dafe_GetTickCount();
struct Target0043dafe_004E16E2
{
    unsigned fn0043dafe_004E16E2(unsigned);
};
struct Target0043dafe_004C13A0
{
    unsigned fn0043dafe_004C13A0(unsigned);
};
struct Interface0043dafeSlot22Args3
{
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
    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Target0043dafe_004A1A6C
{
    unsigned fn0043dafe_004A1A6C(unsigned, unsigned, unsigned);
};
struct Target0043dafe_004C1717
{
    unsigned fn0043dafe_004C1717();
};
struct Field0043dafe_32_unsigned
{
    char prefix[32];
    unsigned value;
};
extern "C" unsigned global0043dafe_005313B8;
extern "C" unsigned global0043dafe_00533214;
extern "C" unsigned global0043dafe_00531378;
extern "C" unsigned global0043dafe_00531380;
extern "C" unsigned global0043dafe_00533240;
extern "C" unsigned global0043dafe_00531374;
extern "C" unsigned global0043dafe_0053137C;
extern "C" void operation0043dafeVoid()
{
    unsigned surface;
    unsigned canvas;
    unsigned start;
    unsigned until;
    if (global0043dafe_005313B8 != 0)
    {
        finishInlineOperation();
        ((Target0043dafe_004E16E2 *)(((Field0043dafe_32_unsigned *)(global0043dafe_00533214))->value))
            ->fn0043dafe_004E16E2((unsigned)&(surface));
        if (global0043dafe_00531378 != 0)
        {
            canvas = ((Target0043dafe_004C13A0 *)(global0043dafe_00533214))->fn0043dafe_004C13A0(0);
            ((Interface0043dafeSlot22Args3 *)(surface))->invoke(1, 0);
            if ((int)global0043dafe_00531380 < (int)160)
            {
                until = import0043dafe_GetTickCount();
                start = ((global0043dafe_00533240 >> 1) + until);
            block43db7d:;
                if (import0043dafe_GetTickCount() <= start)
                {
                    goto block43db7d;
                }
            }
            ((Target0043dafe_004A1A6C *)(canvas))
                ->fn0043dafe_004A1A6C(global0043dafe_0053137C, global0043dafe_00531380, global0043dafe_00531374);
            ((Target0043dafe_004C1717 *)(global0043dafe_00533214))->fn0043dafe_004C1717();
            global0043dafe_00531378 = 0;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x41e22a
static inline void finishInlineOperation()
{
    return;
}
struct Target0041e22a_0040487E
{
    unsigned fn0041e22a_0040487E(unsigned, unsigned);
};
struct Target0041e22a_00405FE8
{
    unsigned fn0041e22a_00405FE8(unsigned);
};
struct Target0041e22a_004BADF2
{
    unsigned fn0041e22a_004BADF2();
};
struct Target0041e22a_004720A7
{
    unsigned fn0041e22a_004720A7(unsigned);
};
struct Field0041e22a_180_unsigned
{
    char prefix[180];
    unsigned value;
};
struct Field0041e22a_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field0041e22a_144_unsigned
{
    char prefix[144];
    unsigned value;
};
struct Field0041e22a_184_unsigned
{
    char prefix[184];
    unsigned value;
};
struct Field0041e22a_192_unsigned
{
    char prefix[192];
    unsigned value;
};
struct Field0041e22a_172_unsigned
{
    char prefix[172];
    unsigned value;
};
struct Field0041e22a_188_unsigned
{
    char prefix[188];
    unsigned value;
};
struct RetailRecord0041e22a
{
    void operation0041e22aVoid();
};
inline void ChangeMode(const unsigned &local8, int enable)
{
    if (enable)
    {
        if (((Field0041e22a_144_unsigned *)(local8))->value == 5)
        {
            ((Field0041e22a_144_unsigned *)(local8))->value = 6;
            return;
        }
    }
    else
    {
        if (((Field0041e22a_144_unsigned *)(local8))->value == 6)
        {
            ((Field0041e22a_144_unsigned *)(local8))->value = 5;
            return;
        }
    }
}
void RetailRecord0041e22a::operation0041e22aVoid()
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field0041e22a_180_unsigned *)(this))->value;
    ((Field0041e22a_12_unsigned *)(local4))->value = 1;
    finishInlineOperation();
    ((Target0041e22a_0040487E *)(((Field0041e22a_180_unsigned *)(this))->value))->fn0041e22a_0040487E(1, 1);
    local8 = ((Field0041e22a_180_unsigned *)(this))->value;
    ChangeMode(local8, 1);
    ((Target0041e22a_00405FE8 *)(((Field0041e22a_184_unsigned *)(this))->value))->fn0041e22a_00405FE8(0);
    ((Target0041e22a_004BADF2 *)(((Field0041e22a_184_unsigned *)(this))->value))->fn0041e22a_004BADF2();
    ((Target0041e22a_00405FE8 *)(((Field0041e22a_192_unsigned *)(this))->value))->fn0041e22a_00405FE8(0);
    ((Target0041e22a_004BADF2 *)(((Field0041e22a_192_unsigned *)(this))->value))->fn0041e22a_004BADF2();
    ((Target0041e22a_004720A7 *)(((Field0041e22a_172_unsigned *)(this))->value))->fn0041e22a_004720A7(0);
    ((Target0041e22a_004BADF2 *)(((Field0041e22a_172_unsigned *)(this))->value))->fn0041e22a_004BADF2();
    ((Target0041e22a_00405FE8 *)(((Field0041e22a_188_unsigned *)(this))->value))->fn0041e22a_00405FE8(0);
    ((Target0041e22a_004BADF2 *)(((Field0041e22a_188_unsigned *)(this))->value))->fn0041e22a_004BADF2();
}

#endif

#if RETAIL_ROUTINE == 0x4f04bc
static inline void finishInlineOperation()
{
    return;
}
struct Field004f04bc_280_unsigned
{
    char prefix[280];
    unsigned value;
};
struct Field004f04bc_56_unsigned
{
    char prefix[56];
    unsigned value;
};
struct Field004f04bc_276_unsigned
{
    char prefix[276];
    unsigned value;
};
struct Field004f04bc_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field004f04bc_60_unsigned
{
    char prefix[60];
    unsigned value;
};
struct Field004f04bc_260_unsigned
{
    char prefix[260];
    unsigned value;
};
struct Field004f04bc_168_unsigned
{
    char prefix[168];
    unsigned value;
};
struct RetailRecord004f04bc
{
    unsigned fn004f04bc_004F19AC(unsigned, unsigned);
    void operation004f04bcVoid();
};
void RetailRecord004f04bc::operation004f04bcVoid()
{
    unsigned local12;
    unsigned local20;
    unsigned local16;
    unsigned local24;
    unsigned local32;
    unsigned local4;
    unsigned local28;
    unsigned local8;
    if (((Field004f04bc_280_unsigned *)(this))->value == 0)
    {
        return;
    }
    local12 = 0;
    for (; (int)((Field004f04bc_56_unsigned *)(((Field004f04bc_280_unsigned *)(this))->value))->value > (int)local12;
         ++local12)
    {
        local8 = ((Field004f04bc_280_unsigned *)(this))->value;
        local28 = ((Field004f04bc_276_unsigned *)(local8))->value;
        local32 = ((int)local12 >> 5);
        local4 = (local12 & 31);
        if (0)
        {
            local24 = (1 << (unsigned char)local4);
            ((unsigned *)(((Field004f04bc_8_unsigned *)(local28))->value))[local32] |= local24;
        }
        else
        {

            local16 = ~((1 << (unsigned char)local4));
            ((unsigned *)(((Field004f04bc_8_unsigned *)(local28))->value))[local32] &= local16;
        }
        finishInlineOperation();
        finishInlineOperation();
    }
    local12 = ((Field004f04bc_60_unsigned *)(((Field004f04bc_280_unsigned *)(this))->value))->value;
    for (; (int)((Field004f04bc_56_unsigned *)(((Field004f04bc_280_unsigned *)(this))->value))->value > (int)local12;
         ++local12)
    {
        fn004f04bc_004F19AC(local12, 0);
    }
    local20 = ((Field004f04bc_280_unsigned *)(this))->value;
    ((Field004f04bc_260_unsigned *)(local20))->value = 0;
    finishInlineOperation();
    if (((Field004f04bc_168_unsigned *)(((Field004f04bc_280_unsigned *)(this))->value))->value != 0)
    {
        *(unsigned *)(((Field004f04bc_168_unsigned *)(((Field004f04bc_280_unsigned *)(this))->value))->value) = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4fcf35
struct Frame4fcf35
{

    unsigned local160;
    unsigned local156;
    unsigned local152;
    unsigned local148;
    unsigned local144;
    unsigned local140;
    unsigned char unused28[104];
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned char tail[4];
};
extern "C" unsigned char data004fcf35_554260[];
extern "C" unsigned char data004fcf35_524b20[];
extern "C" unsigned char data004fcf35_55428c[];
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
extern "C" unsigned char data004fcf35_5542b8[];
extern "C" unsigned char data004fcf35_5542e4[];
struct Interface004fcf35Slot0Args3
{

    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Interface004fcf35Slot22Args2
{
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
    virtual unsigned __stdcall invoke(unsigned);
};
struct Interface004fcf35Slot3Args3
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Field004fcf35_4_unsigned
{
    char prefix[4];
    unsigned value;
};
struct Field004fcf35_364_unsigned
{
    char prefix[364];
    unsigned value;
};
struct RetailRecord004fcf35
{
    unsigned fn004fcf35_00509341(unsigned, unsigned);
    unsigned fn004fcf35_004FCB3D(unsigned);
    unsigned operation004fcf35Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
unsigned RetailRecord004fcf35::operation004fcf35Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    Frame4fcf35 frame;
    frame.local144 = 0;
    frame.local152 = 0;
    frame.local148 = 0;
    frame.local156 = 0;
    if ((arg1 == 0) || (arg2 == 0))
    {
        ((Field004fcf35_4_unsigned *)(this))->value = 0x80070057u;
        fn004fcf35_00509341(((Field004fcf35_4_unsigned *)(this))->value, (unsigned)data004fcf35_554260);
        return (unsigned)(((Field004fcf35_4_unsigned *)(this))->value);
    }
    ((Field004fcf35_4_unsigned *)(this))->value =
        ((Interface004fcf35Slot0Args3 *)(arg2))->invoke((unsigned)data004fcf35_524b20, (unsigned)&(frame.local148));
    if (((Field004fcf35_4_unsigned *)(this))->value != 0)
    {
        fn004fcf35_00509341(((Field004fcf35_4_unsigned *)(this))->value, (unsigned)data004fcf35_55428c);
        return (unsigned)(((Field004fcf35_4_unsigned *)(this))->value);
    }
    memset((void *)((unsigned)&(frame.local140)), 0, 108);
    frame.local140 = 108;
    ((Interface004fcf35Slot22Args2 *)(arg2))->invoke((unsigned)&(frame.local140));
    if (((Field004fcf35_4_unsigned *)(this))->value != 0)
    {
        fn004fcf35_00509341(((Field004fcf35_4_unsigned *)(this))->value, (unsigned)data004fcf35_5542b8);
        return (unsigned)(((Field004fcf35_4_unsigned *)(this))->value);
    }
    ((Field004fcf35_4_unsigned *)(this))->value =
        ((Interface004fcf35Slot3Args3 *)(frame.local148))
            ->invoke(((Field004fcf35_364_unsigned *)(this))->value, (unsigned)&(frame.local160));
    if (((Field004fcf35_4_unsigned *)(this))->value != 0)
    {
        fn004fcf35_00509341(((Field004fcf35_4_unsigned *)(this))->value, (unsigned)data004fcf35_5542e4);
        return (unsigned)(((Field004fcf35_4_unsigned *)(this))->value);
    }
    frame.local32 = arg4;
    frame.local28 = arg2;
    frame.local24 = arg3;
    frame.local20 = frame.local148;
    frame.local16 = frame.local160;
    frame.local12 = 0;
    frame.local8 = 0;
    fn004fcf35_004FCB3D((unsigned)&(frame.local32));
    *(unsigned *)(arg1) = frame.local160;
    return (unsigned)(0);
}

#endif
