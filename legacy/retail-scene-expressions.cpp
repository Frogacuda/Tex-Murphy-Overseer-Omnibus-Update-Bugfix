#pragma pack(1)
#if RETAIL_ROUTINE == 0x42944f
extern "C" unsigned fn0042944f_0045E28F();
extern "C" unsigned fn0042944f_0042900E();
extern "C" unsigned operation0042944fResult(unsigned arg1)
{
    unsigned local4;
    local4 = 0;
    fn0042944f_0045E28F();
    if ((int)arg1 < (int)0) {
        block42946e: ;
        if (fn0042944f_0042900E() != 0) {
            goto block42946e;
        }
    } else {
        block429485: ;
        if (fn0042944f_0042900E() != 0) {
            if (((int)arg1 * 1) > (int)local4) {
                ++local4;
                goto block429485;
            }
        }
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x43d9d6
struct Frame43d9d6 {
    unsigned local4;
};
struct Target0043d9d6_004C13A0 { unsigned fn0043d9d6_004C13A0(unsigned); };
struct Target0043d9d6_004C1717 { unsigned fn0043d9d6_004C1717(); };
extern "C" unsigned global0043d9d6_00531378;
extern "C" unsigned global0043d9d6_005313B8;
extern "C" unsigned global0043d9d6_005313B4;
extern "C" unsigned global0043d9d6_00533214;
extern "C" unsigned global0043d9d6_00531384;
extern "C" unsigned global0043d9d6_00531388;
extern "C" unsigned global0043d9d6_00531394;
extern "C" unsigned global0043d9d6_0053137C;
extern "C" unsigned global0043d9d6_00531398;
extern "C" unsigned global0043d9d6_00531380;
extern "C" unsigned global0043d9d6_0053139C;
extern "C" unsigned global0043d9d6_005313A0;
extern "C" unsigned global0043d9d6_005313A8;
extern "C" unsigned global0043d9d6_005313AC;
extern "C" unsigned fn0043d9d6_0043DAFE();
extern "C" unsigned fn0043d9d6_0043D88E();
extern "C" void operation0043d9d6Void(unsigned arg1, unsigned arg2)
{
    Frame43d9d6 frame;
    frame.local4 = global0043d9d6_00531378;
    if (global0043d9d6_005313B8 == 0) {
        return;
    }
    if (global0043d9d6_005313B4 == 0) {
        global0043d9d6_005313B4 = 1;
        if (frame.local4 != 0) {
            ((Target0043d9d6_004C13A0*)(global0043d9d6_00533214))->fn0043d9d6_004C13A0(0);
            fn0043d9d6_0043DAFE();
        }
        global0043d9d6_00531384 = arg1;
        global0043d9d6_00531388 = arg2;
        global0043d9d6_0053137C = (arg1 - global0043d9d6_00531394);
        global0043d9d6_00531380 = (arg2 - global0043d9d6_00531398);
        if ((int)global0043d9d6_0053137C < (int)0) {
            global0043d9d6_0053137C = 0;
        }
        if ((int)global0043d9d6_00531380 < (int)0) {
            global0043d9d6_00531380 = 0;
        }
        if ((int)global0043d9d6_0053137C > (int)global0043d9d6_0053139C) {
            global0043d9d6_0053137C = global0043d9d6_0053139C;
        }
        if (((int)global0043d9d6_00531380 * 1) > (int)global0043d9d6_005313A0) {
            global0043d9d6_00531380 = global0043d9d6_005313A0;
        }
        global0043d9d6_005313A8 = global0043d9d6_0053137C;
        global0043d9d6_005313AC = global0043d9d6_00531380;
        if (frame.local4 != 0) {
            fn0043d9d6_0043D88E();
            ((Target0043d9d6_004C1717*)(global0043d9d6_00533214))->fn0043d9d6_004C1717();
        }
        global0043d9d6_005313B4 = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x44d488
static inline void finishInlineOperation() { return; }
struct Field0044d488_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned short global0044d488_0055CAA8;
extern "C" unsigned short global0044d488_0055CAAA;
struct RetailRecord0044d488 {
    unsigned fn0044d488_00414493();
    unsigned fn0044d488_0041445F();
    void operation0044d488Void();
};
void RetailRecord0044d488::operation0044d488Void()
{
    unsigned local12;
    unsigned local20;
    unsigned local16;
    unsigned local24;
    unsigned local4;
    unsigned local8;
    *(unsigned short*)&local24 = (unsigned short)(fn0044d488_00414493());
    *(unsigned short*)&local12 = (unsigned short)(fn0044d488_00414493());
    *(unsigned short*)&local4 = (unsigned short)(fn0044d488_00414493());
    *(unsigned short*)&local20 = (unsigned short)(fn0044d488_00414493());
    local8 = fn0044d488_0041445F();
    if ((int)(short)(*(unsigned short*)&local4) < (int)(short)(*(unsigned short*)&local24)) {
        *(unsigned short*)&local16 = (unsigned short)(*(unsigned short*)&local24);
        *(unsigned short*)&local24 = (unsigned short)(*(unsigned short*)&local4);
        *(unsigned short*)&local4 = (unsigned short)(*(unsigned short*)&local16);
    }
    finishInlineOperation();
    if (((int)(short)(global0044d488_0055CAA8) * 1) > (int)(short)(*(unsigned short*)&local4)) {
        return;
    }
    finishInlineOperation();
    if ((int)(short)(global0044d488_0055CAA8) < (int)(short)(*(unsigned short*)&local24)) {
        return;
    }
    if ((int)(short)(*(unsigned short*)&local20) < (int)(short)(*(unsigned short*)&local12)) {
        *(unsigned short*)&local16 = (unsigned short)(*(unsigned short*)&local12);
        *(unsigned short*)&local12 = (unsigned short)(*(unsigned short*)&local20);
        *(unsigned short*)&local20 = (unsigned short)(*(unsigned short*)&local16);
    }
    finishInlineOperation();
    if ((int)(short)(global0044d488_0055CAAA) > (int)(short)(*(unsigned short*)&local20)) {
        return;
    }
    finishInlineOperation();
    if ((int)(short)(global0044d488_0055CAAA) < (int)(short)(*(unsigned short*)&local12)) {
        return;
    }
    ((Field0044d488_20_unsigned*)(this))->value = local8;
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x461df2
struct Frame461df2 {
    unsigned local76;
    unsigned local72;
    unsigned local68;
    unsigned local64;
    unsigned local60;
    unsigned local56;
    unsigned local52;
    unsigned local48;
    unsigned local44;
    unsigned local40;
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
extern "C" __declspec(dllimport) unsigned __stdcall import00461df2_GetWindowRect(unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import00461df2_SystemParametersInfoA(unsigned, unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import00461df2_GetSystemMetrics(unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import00461df2_SetWindowPos(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" void operation00461df2Void(unsigned arg1, unsigned arg2)
{
    Frame461df2 frame;
    import00461df2_GetWindowRect(arg1, (unsigned)&(frame.local68));
    frame.local4 = (frame.local60 - frame.local68);
    frame.local8 = (frame.local56 - frame.local64);
    import00461df2_GetWindowRect(arg2, (unsigned)&(frame.local52));
    frame.local20 = (frame.local44 - frame.local52);
    frame.local16 = (frame.local40 - frame.local48);
    frame.local12 = import00461df2_SystemParametersInfoA(48, 16, (unsigned)&(frame.local36), 0);
    if (frame.local12 == 0) {
        frame.local32 = 0;
        frame.local36 = frame.local32;
        frame.local28 = import00461df2_GetSystemMetrics(0);
        frame.local24 = import00461df2_GetSystemMetrics(1);
    }
    frame.local72 = (frame.local52 + ((int)((frame.local20 - frame.local4)) / 2));
    if (((int)frame.local36 * 1) > (int)frame.local72) {
        frame.local72 = frame.local36;
    } else {
        if ((int)(frame.local72 + frame.local4) > (int)frame.local28) {
            frame.local72 = (frame.local28 - frame.local4);
        }
    }
    frame.local76 = (frame.local48 + ((int)((frame.local16 - frame.local8)) / 2));
    if ((int)frame.local32 > (int)frame.local76) {
        frame.local76 = frame.local32;
    } else {
        if ((int)((frame.local76 * 1) + frame.local8) > (int)frame.local24) {
            frame.local76 = (frame.local24 - frame.local8);
        }
    }
    import00461df2_SetWindowPos(arg1, 0, frame.local72, frame.local76, 0, 0, 5);
}

#endif

#if RETAIL_ROUTINE == 0x41bfa9
struct Target0041bfa9_004C1D0B { unsigned fn0041bfa9_004C1D0B(unsigned, unsigned, unsigned); };
struct Field0041bfa9_204_unsigned { char prefix[204]; unsigned value; };
struct Field0041bfa9_224_unsigned { char prefix[224]; unsigned value; };
struct Field0041bfa9_220_unsigned { char prefix[220]; unsigned value; };
struct Field0041bfa9_204_unsignedchar { char prefix[204]; unsigned value; };
extern "C" unsigned global0041bfa9_00533214;
struct RetailRecord0041bfa9 {
    void operation0041bfa9Void();
};
void RetailRecord0041bfa9::operation0041bfa9Void()
{
    ((Field0041bfa9_204_unsigned*)(((unsigned)this)))->value |= 128;
    ((Field0041bfa9_224_unsigned*)(((unsigned)this)))->value = 0;
    ((Field0041bfa9_220_unsigned*)(((unsigned)this)))->value = 0;
    if ((((Field0041bfa9_204_unsignedchar*)(((unsigned)this)))->value & 2) != 0) {
        if ((((Field0041bfa9_204_unsignedchar*)(((unsigned)this)))->value & 32) == 0) {
            ((Target0041bfa9_004C1D0B*)(global0041bfa9_00533214))->fn0041bfa9_004C1D0B(((unsigned)this), 0, 1000);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x426eaa
struct Frame426eaa {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00426eaa_206_unsigned { char prefix[206]; unsigned value; };
struct Field00426eaa_10_unsignedchar { char prefix[10]; unsigned char value; };
struct RetailRecord00426eaa {
    unsigned operation00426eaaResult();
};
unsigned RetailRecord00426eaa::operation00426eaaResult()
{
    Frame426eaa frame;
    frame.local4 = ((Field00426eaa_206_unsigned*)(((unsigned)this)))->value;
    frame.local12 = 0;
    frame.local8 = 0;
    for (; (int)frame.local8 < (int)15; ++frame.local8) {
        if ((short)(*(unsigned short*)(frame.local4)) == 0xffffffffu) {
            break;
        }
        if (((unsigned char)(((Field00426eaa_10_unsignedchar*)(frame.local4))->value) & 3) == 0) {
            break;
        }
        frame.local4 += 11;
        if ((((unsigned)this) + 206) <= frame.local4) {
            frame.local4 = (((unsigned)this) + 41);
        }
    }
    ((Field00426eaa_206_unsigned*)(((unsigned)this)))->value = (frame.local4 + 11);
    if (((((unsigned)this) + 206) * 1) <= ((Field00426eaa_206_unsigned*)(((unsigned)this)))->value) {
        ((Field00426eaa_206_unsigned*)(((unsigned)this)))->value = (((unsigned)this) + 41);
    }
    return (unsigned)(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x463508
struct Frame463508 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00463508_758_unsigned { char prefix[758]; unsigned value; };
struct Field00463508_10_unsignedchar { char prefix[10]; unsigned char value; };
struct RetailRecord00463508 {
    unsigned operation00463508Result();
};
unsigned RetailRecord00463508::operation00463508Result()
{
    Frame463508 frame;
    frame.local4 = ((Field00463508_758_unsigned*)(((unsigned)this)))->value;
    frame.local12 = 0;
    frame.local8 = 0;
    for (; (int)frame.local8 < (int)36; ++frame.local8) {
        if ((short)(*(unsigned short*)(frame.local4)) == 0xffffffffu) {
            break;
        }
        if (((unsigned char)(((Field00463508_10_unsignedchar*)(frame.local4))->value) & 3) == 0) {
            break;
        }
        frame.local4 += 11;
        if ((((unsigned)this) + 758) <= frame.local4) {
            frame.local4 = (((unsigned)this) + 362);
        }
    }
    ((Field00463508_758_unsigned*)(((unsigned)this)))->value = (frame.local4 + 11);
    if (((((unsigned)this) + 758) * 1) <= ((Field00463508_758_unsigned*)(((unsigned)this)))->value) {
        ((Field00463508_758_unsigned*)(((unsigned)this)))->value = (((unsigned)this) + 362);
    }
    return (unsigned)(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x453d95
struct Target00453d95_004C1AF9 { unsigned fn00453d95_004C1AF9(unsigned, unsigned); };
struct Target00453d95_004C12ED { unsigned fn00453d95_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00453d95Slot15Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00453d95_3231_unsignedchar { char prefix[3231]; unsigned char value; };
extern "C" unsigned global00453d95_00533214;
struct RetailRecord00453d95 {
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
    void operation00453d95Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00453d95::operation00453d95Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (((unsigned char)(((Field00453d95_3231_unsignedchar*)(((unsigned)this)))->value) & 1) != 0) {
        ((Target00453d95_004C1AF9*)(global00453d95_00533214))->fn00453d95_004C1AF9(0, 0);
        local4 = ((Target00453d95_004C12ED*)(global00453d95_00533214))->fn00453d95_004C12ED(((unsigned)this), arg1, arg2);
        if (local4 != 0) {
            if ((((unsigned)this) * 1) != local4) {
                ((Dispatch00453d95Slot15Args2*)(local4))->invoke(arg1, arg2);
            }
        }
        ((Target00453d95_004C1AF9*)(global00453d95_00533214))->fn00453d95_004C1AF9(((unsigned)this), 1);
        slot43();
    }
}

#endif

#if RETAIL_ROUTINE == 0x4756f8
struct Target004756f8_004C1AF9 { unsigned fn004756f8_004C1AF9(unsigned, unsigned); };
struct Target004756f8_004C12ED { unsigned fn004756f8_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch004756f8Slot23Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field004756f8_1308_unsigned { char prefix[1308]; unsigned value; };
extern "C" unsigned global004756f8_005345F4;
extern "C" unsigned global004756f8_00533214;
struct RetailRecord004756f8 {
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
    void operation004756f8Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004756f8::operation004756f8Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (global004756f8_005345F4 != 0) {
        return;
    }
    ((Target004756f8_004C1AF9*)(global004756f8_00533214))->fn004756f8_004C1AF9(0, 0);
    local4 = ((Target004756f8_004C12ED*)(global004756f8_00533214))->fn004756f8_004C12ED(((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if ((((unsigned)this) * 1) != local4) {
            global004756f8_005345F4 = 1;
            ((Dispatch004756f8Slot23Args2*)(local4))->invoke(arg1, arg2);
            global004756f8_005345F4 = 0;
            ((Field004756f8_1308_unsigned*)(((unsigned)this)))->value = local4;
        }
    }
    ((Target004756f8_004C1AF9*)(global004756f8_00533214))->fn004756f8_004C1AF9(((unsigned)this), 1);
    slot43();
}

#endif

#if RETAIL_ROUTINE == 0x476c86
static inline void finishInlineOperation() { return; }
struct Frame476c86 {
    int local20;
    int local16;
    int local12;
    int local8;
    int local4;
};
struct Target00476c86_004D16D2 { unsigned fn00476c86_004D16D2(unsigned); };
struct Target00476c86_004D1732 { unsigned fn00476c86_004D1732(unsigned); };
struct Target00476c86_004CFEDC { unsigned fn00476c86_004CFEDC(unsigned); };
struct Target00476c86_004B94EA { unsigned fn00476c86_004B94EA(unsigned, unsigned); };
struct Dispatch00476c86Slot53Args0 {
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
struct Field00476c86_28_unsigned { char prefix[28]; unsigned value; };
struct Field00476c86_12_unsigned { char prefix[12]; unsigned value; };
struct Field00476c86_32_unsigned { char prefix[32]; unsigned value; };
struct Field00476c86_24_unsigned { char prefix[24]; unsigned value; };
struct Field00476c86_8_unsigned { char prefix[8]; unsigned value; };
struct Field00476c86_20_unsigned { char prefix[20]; unsigned value; };
struct Field00476c86_281_unsigned { char prefix[281]; unsigned value; };
struct Field00476c86_285_unsigned { char prefix[285]; unsigned value; };
struct Field00476c86_293_unsigned { char prefix[293]; unsigned value; };
struct Field00476c86_289_unsigned { char prefix[289]; unsigned value; };
struct Field00476c86_249_unsigned { char prefix[249]; unsigned value; };
extern "C" unsigned global00476c86_00533214;
extern "C" unsigned global00476c86_00533228;
extern "C" unsigned global00476c86_005333DC;
extern "C" unsigned fn00476c86_00401730(unsigned);
struct RetailRecord00476c86 {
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
    unsigned fn00476c86_004BE535(unsigned);
    void operation00476c86Void();
};
void RetailRecord00476c86::operation00476c86Void()
{
    Frame476c86 frame;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((int)((((Field00476c86_8_unsigned*)(((Field00476c86_28_unsigned*)(global00476c86_00533214))->value))->value - (fn00476c86_00401730((((Field00476c86_28_unsigned*)(this))->value - ((Field00476c86_20_unsigned*)(this))->value)) + 1))) / 2), ((int)((((Field00476c86_12_unsigned*)(((Field00476c86_28_unsigned*)(global00476c86_00533214))->value))->value - (fn00476c86_00401730((((Field00476c86_32_unsigned*)(this))->value - ((Field00476c86_24_unsigned*)(this))->value)) + 1))) / 2));
    frame.local4 = fn00476c86_004BE535(2090);
    finishInlineOperation();
    ((Target00476c86_004D16D2*)(frame.local4))->fn00476c86_004D16D2(((Field00476c86_281_unsigned*)(global00476c86_00533228))->value);
    frame.local4 = fn00476c86_004BE535(2091);
    finishInlineOperation();
    ((Target00476c86_004D1732*)(frame.local4))->fn00476c86_004D1732(((Field00476c86_285_unsigned*)(global00476c86_00533228))->value);
    finishInlineOperation();
    frame.local12 = fn00476c86_004BE535((((Field00476c86_293_unsigned*)(global00476c86_00533228))->value + 2400));
    ((Target00476c86_004CFEDC*)(frame.local12))->fn00476c86_004CFEDC(1);
    finishInlineOperation();
    finishInlineOperation();
    frame.local12 = fn00476c86_004BE535((((Field00476c86_289_unsigned*)(global00476c86_00533228))->value + 2403));
    ((Target00476c86_004CFEDC*)(frame.local12))->fn00476c86_004CFEDC(1);
    finishInlineOperation();
    frame.local20 = ((Field00476c86_249_unsigned*)(global00476c86_00533228))->value;
    finishInlineOperation();
    switch (frame.local20) {
        case 7: case 8: 
        frame.local8 = 0;
        break;
        default: 
        block476dfa: ;
        frame.local8 = 1;
        break;
    }
    if (global00476c86_005333DC != 3) {
        frame.local12 = fn00476c86_004BE535((frame.local8 + 2415));
        ((Target00476c86_004CFEDC*)(frame.local12))->fn00476c86_004CFEDC(1);
        finishInlineOperation();
    } else {
        frame.local12 = fn00476c86_004BE535(2416);
        ((Target00476c86_004CFEDC*)(frame.local12))->fn00476c86_004CFEDC(1);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target00476c86_004B94EA*)(frame.local12))->fn00476c86_004B94EA(((Field00476c86_20_unsigned*)(frame.local12))->value, (((Field00476c86_24_unsigned*)(frame.local12))->value - 25));
        frame.local12 = fn00476c86_004BE535(2415);
        ((Dispatch00476c86Slot53Args0*)(frame.local12))->invoke();
    }
    finishInlineOperation();
    finishInlineOperation();
    if ((int)((Field00476c86_8_unsigned*)(((Field00476c86_28_unsigned*)(global00476c86_00533214))->value))->value < (int)800) {
        frame.local12 = fn00476c86_004BE535(2411);
        ((Dispatch00476c86Slot53Args0*)(frame.local12))->invoke();
        frame.local16 = 1;
        for (; (int)frame.local16 < (int)9; ++frame.local16) {
            frame.local12 = fn00476c86_004BE535((2411 - frame.local16));
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            ((Target00476c86_004B94EA*)(frame.local12))->fn00476c86_004B94EA(((Field00476c86_20_unsigned*)(frame.local12))->value, (((Field00476c86_24_unsigned*)(frame.local12))->value - 25));
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x477571
static inline void finishInlineOperation() { return; }
struct Frame477571 {
    int local60;
    int local56;
    int local52;
    int local48;
    int local44;
    int local40;
    int local36;
    int local32;
    int local28;
    int local24;
    int local20;
    int local16;
    int local12;
    int local8;
    int local4;
};
struct Target00477571_004D16D2 { unsigned fn00477571_004D16D2(unsigned); };
struct Target00477571_004CFEDC { unsigned fn00477571_004CFEDC(unsigned); };
struct Field00477571_281_unsigned { char prefix[281]; unsigned value; };
struct Field00477571_285_unsigned { char prefix[285]; unsigned value; };
struct Field00477571_293_unsigned { char prefix[293]; unsigned value; };
struct Field00477571_289_unsigned { char prefix[289]; unsigned value; };
struct Field00477571_249_unsigned { char prefix[249]; unsigned value; };
extern "C" unsigned global00477571_0053322C;
extern "C" unsigned global00477571_00533228;
struct RetailRecord00477571 {
    unsigned fn00477571_004BE535(unsigned);
    void operation00477571Void();
};
void RetailRecord00477571::operation00477571Void()
{
    Frame477571 frame;
    finishInlineOperation();
    frame.local24 = ((Field00477571_281_unsigned*)(global00477571_0053322C))->value;
    frame.local28 = global00477571_00533228;
    if ((int)frame.local24 >= (int)0) {
        if ((int)frame.local24 <= (int)1) {
            ((Field00477571_281_unsigned*)(frame.local28))->value = frame.local24;
        }
    }
    finishInlineOperation();
    finishInlineOperation();
    frame.local32 = ((Field00477571_285_unsigned*)(global00477571_0053322C))->value;
    frame.local36 = global00477571_00533228;
    if ((int)frame.local32 >= (int)0) {
        if ((int)frame.local32 <= (int)1) {
            ((Field00477571_285_unsigned*)(frame.local36))->value = frame.local32;
        }
    }
    finishInlineOperation();
    finishInlineOperation();
    frame.local40 = ((Field00477571_293_unsigned*)(global00477571_0053322C))->value;
    frame.local44 = global00477571_00533228;
    if ((int)frame.local40 >= (int)0) {
        if ((int)frame.local40 <= (int)2) {
            ((Field00477571_293_unsigned*)(frame.local44))->value = frame.local40;
        }
    }
    finishInlineOperation();
    finishInlineOperation();
    frame.local48 = ((Field00477571_289_unsigned*)(global00477571_0053322C))->value;
    frame.local52 = global00477571_00533228;
    if ((int)frame.local48 >= (int)0) {
        if ((int)frame.local48 <= (int)8) {
            ((Field00477571_289_unsigned*)(frame.local52))->value = frame.local48;
        }
    }
    finishInlineOperation();
    finishInlineOperation();
    frame.local56 = ((Field00477571_249_unsigned*)(global00477571_0053322C))->value;
    frame.local60 = global00477571_00533228;
    if ((int)frame.local56 > (int)0) {
        if ((int)frame.local56 <= (int)8) {
            ((Field00477571_249_unsigned*)(frame.local60))->value = frame.local56;
        }
    }
    finishInlineOperation();
    frame.local4 = fn00477571_004BE535(2090);
    finishInlineOperation();
    ((Target00477571_004D16D2*)(frame.local4))->fn00477571_004D16D2(((Field00477571_281_unsigned*)(global00477571_00533228))->value);
    frame.local4 = fn00477571_004BE535(2091);
    finishInlineOperation();
    ((Target00477571_004D16D2*)(frame.local4))->fn00477571_004D16D2(((Field00477571_285_unsigned*)(global00477571_00533228))->value);
    frame.local16 = 2400;
    for (; (int)frame.local16 <= (int)2416; ++frame.local16) {
        frame.local12 = fn00477571_004BE535(frame.local16);
        if (frame.local12 != 0) {
            ((Target00477571_004CFEDC*)(frame.local12))->fn00477571_004CFEDC(0);
        }
    }
    finishInlineOperation();
    frame.local12 = fn00477571_004BE535((((Field00477571_293_unsigned*)(global00477571_00533228))->value + 2400));
    ((Target00477571_004CFEDC*)(frame.local12))->fn00477571_004CFEDC(1);
    finishInlineOperation();
    frame.local12 = fn00477571_004BE535((((Field00477571_289_unsigned*)(global00477571_00533228))->value + 2403));
    ((Target00477571_004CFEDC*)(frame.local12))->fn00477571_004CFEDC(1);
    frame.local20 = ((Field00477571_249_unsigned*)(global00477571_00533228))->value;
    finishInlineOperation();
    switch (frame.local20) {
        case 7: case 8: 
        frame.local8 = 0;
        break;
        default: 
        block4777d3: ;
        frame.local8 = 1;
    }
    frame.local12 = fn00477571_004BE535((frame.local8 + 2415));
    ((Target00477571_004CFEDC*)(frame.local12))->fn00477571_004CFEDC(1);
}

#endif

#if RETAIL_ROUTINE == 0x416363
static inline void finishInlineOperation() { return; }
struct Frame416363 {
    int local12;
    int local8;
    int local4;
};
struct Target00416363_00441DC3 { unsigned fn00416363_00441DC3(unsigned); };
struct Target00416363_004DA4A9 { unsigned fn00416363_004DA4A9(); };
struct Field00416363_36_unsigned { char prefix[36]; unsigned value; };
struct Field00416363_265_unsigned { char prefix[265]; unsigned value; };
extern "C" unsigned fn00416363_00428658(unsigned);
struct RetailRecord00416363 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00416363_004BC080(unsigned);
    void operation00416363Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00416363::operation00416363Void(unsigned arg1, unsigned arg2)
{
    Frame416363 frame;
    frame.local12 = ((Field00416363_36_unsigned*)(arg1))->value;
    finishInlineOperation();
    switch (frame.local12) {
        case 2: 
        ((Target00416363_00441DC3*)(((Field00416363_265_unsigned*)(this))->value))->fn00416363_00441DC3(1);
        fn00416363_004BC080(0);
        break;
        case 1: 
        ((Target00416363_00441DC3*)(((Field00416363_265_unsigned*)(this))->value))->fn00416363_00441DC3(0);
        fn00416363_004BC080(0);
        break;
        case 9: 
        slot5();
        break;
        case 2106: 
        if (arg2 == 700) {
            frame.local4 = arg1;
            frame.local8 = ((Target00416363_004DA4A9*)(frame.local4))->fn00416363_004DA4A9();
            if (frame.local8 != 0xffffffffu) {
                fn00416363_00428658(frame.local8);
            }
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x49755a
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data0049755a_55b718[];
struct Target0049755a_00444221 { unsigned fn0049755a_00444221(unsigned, unsigned); };
struct Field0049755a_4619_unsignedchar { char prefix[4619]; unsigned value; };
struct Field0049755a_4619_unsigned { char prefix[4619]; unsigned value; };
extern "C" unsigned char global0049755a_0055B8DF;
struct RetailRecord0049755a {
    void operation0049755aVoid();
};
void RetailRecord0049755a::operation0049755aVoid()
{
    unsigned local4;
    finishInlineOperation();
    if (global0049755a_0055B8DF == 3) {
        local4 = 1;
    } else {
        local4 = 0;
    }
    if (((((Field0049755a_4619_unsignedchar*)(this))->value & 32) != 0) || (local4 != 0)) {
        ((Target0049755a_00444221*)((unsigned)data0049755a_55b718))->fn0049755a_00444221(47, 1);
    }
    if (((((Field0049755a_4619_unsignedchar*)(this))->value & 64) != 0) || (local4 != 0)) {
        ((Target0049755a_00444221*)((unsigned)data0049755a_55b718))->fn0049755a_00444221(46, 1);
    }
    if (((((Field0049755a_4619_unsignedchar*)(this))->value & 128) != 0) || (local4 != 0)) {
        ((Target0049755a_00444221*)((unsigned)data0049755a_55b718))->fn0049755a_00444221(45, 1);
    }
    if ((((Field0049755a_4619_unsigned*)(this))->value == 1023) || (local4 != 0)) {
        ((Target0049755a_00444221*)((unsigned)data0049755a_55b718))->fn0049755a_00444221(44, 1);
    }
}

#endif

#if RETAIL_ROUTINE == 0x44e3b2
static inline void finishInlineOperation() { return; }
struct Frame44e3b2 {
        unsigned local456;
    unsigned local452;
    unsigned char unused12[96];
    unsigned local352;
    unsigned char unused112[48];
    unsigned local300;
    unsigned char tail[296];
};
extern "C" char* __cdecl strcat(char*,const char*);
#pragma intrinsic(strcat)
extern "C" unsigned char data0044e3b2_53248c[];
extern "C" unsigned char data0044e3b2_532490[];
struct Target0044e3b2_004D35AA { unsigned fn0044e3b2_004D35AA(unsigned, unsigned, unsigned); };
struct Target0044e3b2_004BAA41 { unsigned fn0044e3b2_004BAA41(unsigned, unsigned, unsigned); };
struct Field0044e3b2_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global0044e3b2_0053321C;
extern "C" unsigned char global0044e3b2_0055B779;
extern "C" unsigned short global0044e3b2_0055B825;
extern "C" unsigned global0044e3b2_00533214;
extern "C" unsigned fn0044e3b2_0050E460(unsigned, unsigned, unsigned);
struct RetailRecord0044e3b2 {
    void operation0044e3b2Void();
};
void RetailRecord0044e3b2::operation0044e3b2Void()
{
    Frame44e3b2 frame;
    ((Target0044e3b2_004D35AA*)(global0044e3b2_0053321C))->fn0044e3b2_004D35AA(88, (unsigned)&(frame.local300), 300);
    ((Target0044e3b2_004D35AA*)(global0044e3b2_0053321C))->fn0044e3b2_004D35AA(87, (unsigned)&(frame.local352), 50);
    finishInlineOperation();
    if (global0044e3b2_0055B779 == 0) {
        ((Target0044e3b2_004D35AA*)(global0044e3b2_0053321C))->fn0044e3b2_004D35AA(7000, (unsigned)&(frame.local452), 100);
        frame.local456 = 1500;
    } else {
        ((Target0044e3b2_004D35AA*)(global0044e3b2_0053321C))->fn0044e3b2_004D35AA(7001, (unsigned)&(frame.local452), 100);
        frame.local456 = 4000;
    }
    strcat((char*)((unsigned)&(frame.local300)), (const char*)((unsigned)&(frame.local452)));
    ((Target0044e3b2_004D35AA*)(global0044e3b2_0053321C))->fn0044e3b2_004D35AA(89, (unsigned)&(frame.local452), 100);
    strcat((char*)((unsigned)&(frame.local300)), (const char*)((unsigned)&(frame.local452)));
    finishInlineOperation();
    fn0044e3b2_0050E460((unsigned)&(frame.local452), (unsigned)data0044e3b2_53248c, (short)(global0044e3b2_0055B825));
    strcat((char*)((unsigned)&(frame.local300)), (const char*)((unsigned)&(frame.local452)));
    ((Target0044e3b2_004D35AA*)(global0044e3b2_0053321C))->fn0044e3b2_004D35AA(90, (unsigned)&(frame.local452), 100);
    strcat((char*)((unsigned)&(frame.local300)), (const char*)((unsigned)&(frame.local452)));
    fn0044e3b2_0050E460((unsigned)&(frame.local452), (unsigned)data0044e3b2_532490, frame.local456);
    strcat((char*)((unsigned)&(frame.local300)), (const char*)((unsigned)&(frame.local452)));
    ((Target0044e3b2_004D35AA*)(global0044e3b2_0053321C))->fn0044e3b2_004D35AA(91, (unsigned)&(frame.local452), 100);
    strcat((char*)((unsigned)&(frame.local300)), (const char*)((unsigned)&(frame.local452)));
    finishInlineOperation();
    ((Target0044e3b2_004BAA41*)(((Field0044e3b2_4_unsigned*)(global0044e3b2_00533214))->value))->fn0044e3b2_004BAA41((unsigned)&(frame.local300), (unsigned)&(frame.local352), 2);
}

#endif
