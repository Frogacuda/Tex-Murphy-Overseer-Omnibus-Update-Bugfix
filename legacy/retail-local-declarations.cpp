#pragma pack(1)
#if RETAIL_ROUTINE == 0x41592a
static inline void finishInlineOperation() { return; }
struct Target0041592a_004CE0B3 { unsigned fn0041592a_004CE0B3(unsigned); };
struct Target0041592a_004CD701 { unsigned fn0041592a_004CD701(); };
struct Field0041592a_1247_unsigned { char prefix[1247]; unsigned value; };
struct Field0041592a_44_unsigned { char prefix[44]; unsigned value; };
struct Field0041592a_585_unsignedchar { char prefix[585]; unsigned char value; };
struct Field0041592a_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global0041592a_00533214;
struct RetailRecord0041592a {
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
    unsigned fn0041592a_0043EFC4();
    unsigned fn0041592a_004BE535(unsigned);
    unsigned fn0041592a_00440605(unsigned, unsigned, unsigned);
    void operation0041592aVoid();
};
void RetailRecord0041592a::operation0041592aVoid()
{
    unsigned local12;
    unsigned local4;
    unsigned local8;
    fn0041592a_0043EFC4();
    local4 = 0;
    for (; (int)((Field0041592a_1247_unsigned*)(((unsigned)this)))->value > (int)local4; ++local4) {
        local12 = fn0041592a_004BE535((local4 + 2200));
        finishInlineOperation();
        local8 = (((Field0041592a_44_unsigned*)(local12))->value | 128);
        ((Field0041592a_44_unsigned*)(local12))->value = local8;
        finishInlineOperation();
    }
    if (((unsigned char)(((Field0041592a_585_unsignedchar*)(((unsigned)this)))->value) & 1) == 0) {
        ((Target0041592a_004CE0B3*)(((Field0041592a_212_unsigned*)(global0041592a_00533214))->value))->fn0041592a_004CE0B3(1);
        slot41();
        fn0041592a_00440605(66, 32, 1);
        ((Field0041592a_585_unsignedchar*)(((unsigned)this)))->value = (unsigned char)(((unsigned char)(((Field0041592a_585_unsignedchar*)(((unsigned)this)))->value) | 1));
        ((Target0041592a_004CD701*)(((Field0041592a_212_unsigned*)(global0041592a_00533214))->value))->fn0041592a_004CD701();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44df1e
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data0044df1e_55b718[];
struct Target0044df1e_004ED208 { unsigned fn0044df1e_004ED208(unsigned, unsigned); };
struct Target0044df1e_004447D2 { unsigned fn0044df1e_004447D2(unsigned); };
struct Target0044df1e_00444883 { unsigned fn0044df1e_00444883(unsigned); };
struct Field0044df1e_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044df1e_005333A4;
extern "C" unsigned global0044df1e_0055CABA;
extern "C" unsigned short global0044df1e_0055CAAC;
struct RetailRecord0044df1e {
    unsigned fn0044df1e_004144C1();
    unsigned fn0044df1e_004146FA(unsigned);
    unsigned fn0044df1e_00414493();
    void operation0044df1eVoid();
};
void RetailRecord0044df1e::operation0044df1eVoid()
{
    unsigned local12;
    unsigned local20;
    unsigned local16;
    unsigned local24;
    unsigned local4;
    unsigned local8;
    local8 = fn0044df1e_004146FA((fn0044df1e_004144C1() & 65535));
    if (local8 == 0xffffffffu) {
        ((Field0044df1e_20_unsigned*)(((unsigned)this)))->value += 4;
        finishInlineOperation();
        return;
    }
    *(unsigned short*)&local20 = (unsigned short)(fn0044df1e_00414493());
    *(unsigned short*)&local12 = (unsigned short)(fn0044df1e_00414493());
    ((Target0044df1e_004ED208*)(global0044df1e_005333A4))->fn0044df1e_004ED208(local8, (unsigned)&(local4));
    *(unsigned short*)&local16 = (unsigned short)(((int)global0044df1e_0055CABA >> 12));
    finishInlineOperation();
    if ((int)((short)(*(unsigned short*)&local24) - (short)(*(unsigned short*)&local20)) < (int)(short)(*(unsigned short*)&local16)) {
        *(unsigned short*)&local16 = (unsigned short)(((short)(*(unsigned short*)&local16) - (short)(*(unsigned short*)&local12)));
        ((Target0044df1e_004447D2*)((unsigned)data0044df1e_55b718))->fn0044df1e_004447D2(local16);
        finishInlineOperation();
        if ((int)(short)(global0044df1e_0055CAAC) > (int)(short)(*(unsigned short*)&local16)) {
            ((Target0044df1e_00444883*)((unsigned)data0044df1e_55b718))->fn0044df1e_00444883(local16);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4f78a8
extern "C" __declspec(dllimport) unsigned __stdcall import004f78a8_timeGetTime();
struct Field004f78a8_348_unsigned { char prefix[348]; unsigned value; };
extern "C" unsigned fn004f78a8_004F7285(unsigned, unsigned, unsigned, unsigned);
struct RetailRecord004f78a8 {
    unsigned fn004f78a8_004F7A8D();
    unsigned operation004f78a8Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
unsigned RetailRecord004f78a8::operation004f78a8Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    unsigned local12;
    unsigned local20;
    unsigned local16;
    unsigned local4;
    unsigned local8;
    local12 = import004f78a8_timeGetTime();
    local16 = 0;
    for (; (int)arg4 > (int)local16; ++local16) {
        local8 = ((unsigned*)(arg2))[local16];
        local4 = 0;
        for (; (int)(((unsigned*)(arg3))[local16] - 1) > (int)local4; ++local4) {
            fn004f78a8_004F7285(((Field004f78a8_348_unsigned*)(((unsigned)this)))->value, (((local8 + local4) << 5) + arg1), ((((local8 + local4) + 1) << 5) + arg1), 32736);
        }
        fn004f78a8_004F7285(((Field004f78a8_348_unsigned*)(((unsigned)this)))->value, (((local8 + local4) << 5) + arg1), ((local8 << 5) + arg1), 32736);
    }
    local20 = local12;
    block4f7976: ;
    if ((int)(local20 - local12) < (int)17) {
        local20 = import004f78a8_timeGetTime();
        goto block4f7976;
    }
    return (unsigned)(fn004f78a8_004F7A8D());
}

#endif

#if RETAIL_ROUTINE == 0x41f9d0
struct Buffer41f9d0_256 { unsigned value; unsigned char remaining[252]; };
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data0041f9d0_52ff54[];
struct Target0041f9d0_004215C9 { unsigned fn0041f9d0_004215C9(unsigned); };
struct Target0041f9d0_0042131F { unsigned fn0041f9d0_0042131F(unsigned, unsigned); };
struct Target0041f9d0_004DE766 { unsigned fn0041f9d0_004DE766(unsigned, unsigned); };
struct Target0041f9d0_004DF062 { unsigned fn0041f9d0_004DF062(unsigned, unsigned); };
struct Target0041f9d0_004DF23E { unsigned fn0041f9d0_004DF23E(); };
struct Target0041f9d0_004DE5FD { unsigned fn0041f9d0_004DE5FD(unsigned); };
struct Target0041f9d0_004DF0B0 { unsigned fn0041f9d0_004DF0B0(unsigned); };
struct Field0041f9d0_257_unsigned { char prefix[257]; unsigned value; };
struct Field0041f9d0_759_unsigned { char prefix[759]; unsigned value; };
struct Field0041f9d0_755_unsigned { char prefix[755]; unsigned value; };
struct Field0041f9d0_265_unsigned { char prefix[265]; unsigned value; };
struct Field0041f9d0_261_unsigned { char prefix[261]; unsigned value; };
extern "C" unsigned global0041f9d0_00533218;
extern "C" unsigned fn0041f9d0_0050EEE0(unsigned, unsigned);
struct RetailRecord0041f9d0 {
    unsigned fn0041f9d0_004BE535(unsigned);
    void operation0041f9d0Void();
};
void RetailRecord0041f9d0::operation0041f9d0Void()
{
    Buffer41f9d0_256 local268;
    unsigned local264;
    unsigned local256;
    unsigned local260;
    ((Field0041f9d0_257_unsigned*)(((unsigned)this)))->value = fn0041f9d0_004BE535(2053);
    local264 = ((Field0041f9d0_759_unsigned*)(global0041f9d0_00533218))->value;
    finishInlineOperation();
    local260 = 0;
    for (; (int)local260 < (int)local264; ++local260) {
        local256 = ((Target0041f9d0_004215C9*)(global0041f9d0_00533218))->fn0041f9d0_004215C9(local260);
        ((Target0041f9d0_0042131F*)(global0041f9d0_00533218))->fn0041f9d0_0042131F(local256, (unsigned)&(local268.value));
        fn0041f9d0_0050EEE0((unsigned)&(local268.value), (unsigned)data0041f9d0_52ff54);
        ((Target0041f9d0_004DF062*)(((Field0041f9d0_257_unsigned*)(((unsigned)this)))->value))->fn0041f9d0_004DF062(((Target0041f9d0_004DE766*)(((Field0041f9d0_257_unsigned*)(((unsigned)this)))->value))->fn0041f9d0_004DE766((unsigned)&(local268.value), 0), local256);
    }
    if (((Target0041f9d0_004DF23E*)(((Field0041f9d0_257_unsigned*)(((unsigned)this)))->value))->fn0041f9d0_004DF23E() != 0) {
        ((Field0041f9d0_265_unsigned*)(((unsigned)this)))->value = ((Field0041f9d0_755_unsigned*)(global0041f9d0_00533218))->value;
        finishInlineOperation();
        ((Target0041f9d0_004DE5FD*)(((Field0041f9d0_257_unsigned*)(((unsigned)this)))->value))->fn0041f9d0_004DE5FD(((Field0041f9d0_265_unsigned*)(((unsigned)this)))->value);
        ((Field0041f9d0_261_unsigned*)(((unsigned)this)))->value = ((Target0041f9d0_004DF0B0*)(((Field0041f9d0_257_unsigned*)(((unsigned)this)))->value))->fn0041f9d0_004DF0B0(((Field0041f9d0_265_unsigned*)(((unsigned)this)))->value);
    }
}

#endif

#if RETAIL_ROUTINE == 0x4ea3c6
extern "C" unsigned char data004ea3c6_553728[];
extern "C" unsigned char data004ea3c6_4ea4bf[];
extern "C" unsigned global004ea3c6_005893A4;
extern "C" unsigned global004ea3c6_0058939C;
extern "C" unsigned global004ea3c6_00589384;
extern "C" unsigned global004ea3c6_005893B8;
extern "C" unsigned global004ea3c6_00589374;
extern "C" unsigned global004ea3c6_005893A0;
extern "C" unsigned global004ea3c6_005893B0;
extern "C" unsigned global004ea3c6_005893C4;
extern "C" unsigned fn004ea3c6_004E9D94();
extern "C" unsigned fn004ea3c6_004E9AE0(unsigned);
extern "C" unsigned fn004ea3c6_004EA4BF(unsigned);
extern "C" unsigned operation004ea3c6Result(unsigned arg1)
{
    unsigned local12;
    unsigned local16;
    unsigned local4;
    unsigned local8;
    local8 = global004ea3c6_005893A4;
    local16 = 0;
    for (; (int)global004ea3c6_0058939C > (int)local16; ++local16) {
        local12 = global004ea3c6_00589384;
        for (; (int)local12 > (int)0; --local12) {
            local4 = fn004ea3c6_004E9D94();
            if ((int)local4 < (int)0) {
                fn004ea3c6_004E9AE0((unsigned)data004ea3c6_553728);
            }
            *(unsigned char*)(local8) = (unsigned char)(*(unsigned char*)&local4);
            ++local8;
        }
    }
    global004ea3c6_005893B8 = 0;
    global004ea3c6_00589374 = ((int)((global004ea3c6_0058939C + 7)) / 8);
    global004ea3c6_005893A0 = (global004ea3c6_00589374 + ((int)((global004ea3c6_0058939C + 3)) / 8));
    global004ea3c6_005893B0 = (global004ea3c6_005893A0 + ((int)((global004ea3c6_0058939C + 1)) / 4));
    global004ea3c6_005893C4 = (unsigned)data004ea3c6_4ea4bf;
    return (unsigned)(fn004ea3c6_004EA4BF(arg1));
}

#endif

#if RETAIL_ROUTINE == 0x45625b
static inline void finishInlineOperation() { return; }
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
extern "C" unsigned char data0045625b_532528[];
struct Target0045625b_004BAEDB { unsigned fn0045625b_004BAEDB(); };
struct Field0045625b_28_unsigned { char prefix[28]; unsigned value; };
struct Field0045625b_12_unsigned { char prefix[12]; unsigned value; };
struct Field0045625b_32_unsigned { char prefix[32]; unsigned value; };
struct Field0045625b_24_unsigned { char prefix[24]; unsigned value; };
struct Field0045625b_8_unsigned { char prefix[8]; unsigned value; };
struct Field0045625b_20_unsigned { char prefix[20]; unsigned value; };
struct Field0045625b_499_unsigned { char prefix[499]; unsigned value; };
struct Field0045625b_257_unsigned { char prefix[257]; unsigned value; };
struct Indexed0045625b_76_unsignedchar { char prefix[76]; unsigned char value[1]; };
struct Field0045625b_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global0045625b_00533214;
extern "C" unsigned fn0045625b_00401730(unsigned);
struct RetailRecord0045625b {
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
    virtual unsigned slot47(unsigned, unsigned);
    unsigned fn0045625b_004BE535(unsigned);
    unsigned fn0045625b_004563AB(unsigned);
    unsigned fn0045625b_00455FBF();
    unsigned operation0045625bResult();
};
unsigned RetailRecord0045625b::operation0045625bResult()
{
    unsigned local12;
    unsigned local16;
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((int)((((Field0045625b_8_unsigned*)(((Field0045625b_28_unsigned*)(global0045625b_00533214))->value))->value - (fn0045625b_00401730((((Field0045625b_28_unsigned*)(((unsigned)this)))->value - ((Field0045625b_20_unsigned*)(((unsigned)this)))->value)) + 1))) / 2), ((int)((((Field0045625b_12_unsigned*)(((Field0045625b_28_unsigned*)(global0045625b_00533214))->value))->value - (fn0045625b_00401730((((Field0045625b_32_unsigned*)(((unsigned)this)))->value - ((Field0045625b_24_unsigned*)(((unsigned)this)))->value)) + 1))) / 2));
    memset((void*)((((unsigned)this) + 275)), 0, 220);
    local12 = (((unsigned)this) + 275);
    local16 = (unsigned)data0045625b_532528;
    ((Field0045625b_499_unsigned*)(((unsigned)this)))->value = 17;
    local4 = 0;
    for (; (int)((Field0045625b_499_unsigned*)(((unsigned)this)))->value > (int)local4; ++local4) {
        local8 = local16;
        local16 += 4;
        *(unsigned*)(local12) = fn0045625b_004BE535(*(unsigned*)(local8));
        ((Target0045625b_004BAEDB*)(*(unsigned*)(local12)))->fn0045625b_004BAEDB();
        ((Field0045625b_4_unsigned*)(local12))->value = ((Indexed0045625b_76_unsignedchar*)(((Field0045625b_257_unsigned*)(((unsigned)this)))->value))->value[local4];
        fn0045625b_004563AB(local12);
        local12 += 11;
    }
    return (unsigned)(fn0045625b_00455FBF());
}

#endif

#if RETAIL_ROUTINE == 0x456409
struct Buffer456409_316 { unsigned value; unsigned char remaining[48]; };
struct Buffer456409_264 { unsigned value; unsigned char remaining[252]; };
static inline void finishInlineOperation() { return; }
struct Target00456409_004D35AA { unsigned fn00456409_004D35AA(unsigned, unsigned, unsigned); };
struct Target00456409_004BAA41 { unsigned fn00456409_004BAA41(unsigned, unsigned, unsigned); };
struct Field00456409_499_unsigned { char prefix[499]; unsigned value; };
struct Field00456409_8_unsignedchar { char prefix[8]; unsigned char value; };
struct Field00456409_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global00456409_0053321C;
extern "C" unsigned global00456409_00533214;
struct RetailRecord00456409 {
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
    unsigned operation00456409Result();
};
unsigned RetailRecord00456409::operation00456409Result()
{
    unsigned local264;
    unsigned local316;
    Buffer456409_264 local4;
    Buffer456409_316 local8;
    local264 = (((unsigned)this) + 275);
    local316 = 0;
    for (; (int)((Field00456409_499_unsigned*)(((unsigned)this)))->value > (int)local316; ++local316) {
        if ((int)((Field00456409_8_unsignedchar*)(local264))->value > (int)1) {
            break;
        }
        local264 += 11;
    }
    if ((int)((Field00456409_499_unsigned*)(((unsigned)this)))->value > (int)local316) {
        ((Target00456409_004D35AA*)(global00456409_0053321C))->fn00456409_004D35AA(48, (unsigned)&(local8.value), 50);
        ((Target00456409_004D35AA*)(global00456409_0053321C))->fn00456409_004D35AA(49, (unsigned)&(local4.value), 256);
        finishInlineOperation();
        ((Target00456409_004BAA41*)(((Field00456409_4_unsigned*)(global00456409_00533214))->value))->fn00456409_004BAA41((unsigned)&(local4.value), (unsigned)&(local8.value), 2);
        slot43();
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif
