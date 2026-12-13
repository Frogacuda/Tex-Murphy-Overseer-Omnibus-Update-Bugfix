#pragma pack(1)
#if RETAIL_ROUTINE == 0x4870ae
struct Target004870ae_0049926A { unsigned fn004870ae_0049926A(unsigned, unsigned, unsigned); };
struct Target004870ae_00498F59 { unsigned fn004870ae_00498F59(unsigned, unsigned, unsigned); };
struct Field004870ae_1004_unsigned { char prefix[1004]; unsigned value; };
struct Field004870ae_936_unsigned { char prefix[936]; unsigned value; };
struct Field004870ae_940_unsigned { char prefix[940]; unsigned value; };
struct Field004870ae_976_unsigned { char prefix[976]; unsigned value; };
struct Field004870ae_952_unsigned { char prefix[952]; unsigned value; };
struct Field004870ae_132_unsigned { char prefix[132]; unsigned value; };
struct Field004870ae_944_unsigned { char prefix[944]; unsigned value; };
struct Field004870ae_4_unsignedshort { char prefix[4]; unsigned short value; };
struct Field004870ae_136_unsigned { char prefix[136]; unsigned value; };
extern "C" unsigned global004870ae_00533210;
struct RetailRecord004870ae {
    unsigned fn004870ae_00486CF0(unsigned, unsigned);
    unsigned operation004870aeResult();
};
unsigned RetailRecord004870ae::operation004870aeResult()
{
    unsigned local4;
    unsigned local8;
    if (((Field004870ae_1004_unsigned*)(this))->value == 0) {
        return (unsigned)(0);
    }
    local8 = ((Field004870ae_936_unsigned*)(this))->value;
    if (((Field004870ae_940_unsigned*)(this))->value == 0) {
        if (((Field004870ae_976_unsigned*)(this))->value != 0) {
            ((Target004870ae_0049926A*)(global004870ae_00533210))->fn004870ae_0049926A(((Field004870ae_132_unsigned*)(this))->value, ((Field004870ae_952_unsigned*)(this))->value, 0);
            if ((int)((Target004870ae_00498F59*)(global004870ae_00533210))->fn004870ae_00498F59(((Field004870ae_132_unsigned*)(this))->value, local8, 16) < (int)0) {
                return (unsigned)(0);
            }
        } else {
            if (((Target004870ae_00498F59*)(global004870ae_00533210))->fn004870ae_00498F59(((Field004870ae_132_unsigned*)(this))->value, local8, 16) != 16) {
                return (unsigned)(0);
            }
        }
    } else {
        local8 = (((Field004870ae_944_unsigned*)(this))->value + ((Field004870ae_936_unsigned*)(this))->value);
    }
    if (((Field004870ae_4_unsignedshort*)(local8))->value == 61946) {
        local4 = (*(unsigned*)(local8) - 16);
        if ((int)local4 > (int)0) {
            if (((Field004870ae_940_unsigned*)(this))->value == 0) {
                if (((Field004870ae_976_unsigned*)(this))->value != 0) {
                    if (((Target004870ae_00498F59*)(global004870ae_00533210))->fn004870ae_00498F59(((Field004870ae_132_unsigned*)(this))->value, (((Field004870ae_936_unsigned*)(this))->value + 16), local4) != local4) {
                        return (unsigned)(0);
                    }
                    ((Field004870ae_952_unsigned*)(this))->value += *(unsigned*)(local8);
                } else {
                    if (((Target004870ae_00498F59*)(global004870ae_00533210))->fn004870ae_00498F59(((Field004870ae_132_unsigned*)(this))->value, (((Field004870ae_936_unsigned*)(this))->value + 16), local4) != local4) {
                        return (unsigned)(0);
                    }
                }
                fn004870ae_00486CF0(((Field004870ae_936_unsigned*)(this))->value, 0);
            } else {
                fn004870ae_00486CF0((((Field004870ae_944_unsigned*)(this))->value + ((Field004870ae_936_unsigned*)(this))->value), 0);
                ((Field004870ae_944_unsigned*)(this))->value += 16;
                ((Field004870ae_944_unsigned*)(this))->value += local4;
            }
        } else {
            if (((Field004870ae_940_unsigned*)(this))->value != 0) {
                ((Field004870ae_944_unsigned*)(this))->value += 16;
            }
            if (((Field004870ae_976_unsigned*)(this))->value != 0) {
                ((Field004870ae_952_unsigned*)(this))->value += *(unsigned*)(local8);
            }
        }
    } else {
        return (unsigned)(0);
    }
    ++((Field004870ae_136_unsigned*)(this))->value;
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x40de33
static inline void finishInlineOperation() { return; }
struct Field0040de33_28_unsigned { char prefix[28]; unsigned value; };
struct Field0040de33_12_unsigned { char prefix[12]; unsigned value; };
struct Field0040de33_32_unsigned { char prefix[32]; unsigned value; };
struct Field0040de33_24_unsigned { char prefix[24]; unsigned value; };
struct Field0040de33_8_unsigned { char prefix[8]; unsigned value; };
struct Field0040de33_20_unsigned { char prefix[20]; unsigned value; };
struct Field0040de33_257_unsigned { char prefix[257]; unsigned value; };
struct Field0040de33_88_unsigned { char prefix[88]; unsigned value; };
extern "C" unsigned global0040de33_00533214;
extern "C" unsigned fn0040de33_00401730(unsigned);
struct RetailRecord0040de33 {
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
    unsigned fn0040de33_0040DF03(unsigned);
    void operation0040de33Void();
};
void RetailRecord0040de33::operation0040de33Void()
{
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
    slot47(((int)((((Field0040de33_8_unsigned*)(((Field0040de33_28_unsigned*)(global0040de33_00533214))->value))->value - (fn0040de33_00401730((((Field0040de33_28_unsigned*)(this))->value - ((Field0040de33_20_unsigned*)(this))->value)) + 1))) / 2), ((int)((((Field0040de33_12_unsigned*)(((Field0040de33_28_unsigned*)(global0040de33_00533214))->value))->value - (fn0040de33_00401730((((Field0040de33_32_unsigned*)(this))->value - ((Field0040de33_24_unsigned*)(this))->value)) + 1))) / 2));
    local8 = ((Field0040de33_257_unsigned*)(this))->value;
    local4 = ((Field0040de33_88_unsigned*)(local8))->value;
    ((Field0040de33_88_unsigned*)(local8))->value = 1;
    finishInlineOperation();
    fn0040de33_0040DF03(0);
}

#endif

#if RETAIL_ROUTINE == 0x41601c
static inline void finishInlineOperation() { return; }
struct Dispatch0041601cSlot53Args0 {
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
struct Field0041601c_28_unsigned { char prefix[28]; unsigned value; };
struct Field0041601c_12_unsigned { char prefix[12]; unsigned value; };
struct Field0041601c_32_unsigned { char prefix[32]; unsigned value; };
struct Field0041601c_24_unsigned { char prefix[24]; unsigned value; };
struct Field0041601c_8_unsigned { char prefix[8]; unsigned value; };
struct Field0041601c_20_unsigned { char prefix[20]; unsigned value; };
struct Field0041601c_380_unsigned { char prefix[380]; unsigned value; };
extern "C" unsigned global0041601c_00533214;
extern "C" unsigned global0041601c_00533228;
extern "C" unsigned fn0041601c_00401730(unsigned);
extern "C" unsigned fn0041601c_00428411(unsigned);
struct RetailRecord0041601c {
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
    unsigned fn0041601c_004BE535(unsigned);
    unsigned fn0041601c_0041612A();
    void operation0041601cVoid();
};
void RetailRecord0041601c::operation0041601cVoid()
{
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
    slot47(((int)((((Field0041601c_8_unsigned*)(((Field0041601c_28_unsigned*)(global0041601c_00533214))->value))->value - (fn0041601c_00401730((((Field0041601c_28_unsigned*)(this))->value - ((Field0041601c_20_unsigned*)(this))->value)) + 1))) / 2), ((int)((((Field0041601c_12_unsigned*)(((Field0041601c_28_unsigned*)(global0041601c_00533214))->value))->value - (fn0041601c_00401730((((Field0041601c_32_unsigned*)(this))->value - ((Field0041601c_24_unsigned*)(this))->value)) + 1))) / 2));
    local4 = fn0041601c_004BE535(2106);
    finishInlineOperation();
    if (((Field0041601c_380_unsigned*)(global0041601c_00533228))->value == 1) {
        ((Dispatch0041601cSlot53Args0*)(local4))->invoke();
        local8 = fn0041601c_004BE535(2105);
        ((Dispatch0041601cSlot53Args0*)(local8))->invoke();
    } else {
        fn0041601c_00428411(local4);
        fn0041601c_0041612A();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44c9ac
static inline void finishInlineOperation() { return; }
struct Target0044c9ac_004F1A96 { unsigned fn0044c9ac_004F1A96(unsigned); };
struct Field0044c9ac_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044c9ac_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned global0044c9ac_005333A4;
struct RetailRecord0044c9ac {
    unsigned fn0044c9ac_004144C1();
    unsigned fn0044c9ac_004146FA(unsigned);
    void operation0044c9acVoid();
};
void RetailRecord0044c9ac::operation0044c9acVoid()
{
    unsigned local4;
    local4 = fn0044c9ac_004146FA((fn0044c9ac_004144C1() & 65535));
    if (local4 == 0xffffffffu) {
        ((Field0044c9ac_20_unsigned*)(this))->value += 4;
        finishInlineOperation();
        return;
    }
    if ((fn0044c9ac_004144C1() & 65535) == ((Target0044c9ac_004F1A96*)(global0044c9ac_005333A4))->fn0044c9ac_004F1A96(local4)) {
        ((Field0044c9ac_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044c9ac_20_unsigned*)(this))->value) + ((Field0044c9ac_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044c9ac_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x45176f
static inline void finishInlineOperation() { return; }
extern "C" unsigned short global0045176f_0055B823;
extern "C" unsigned char global0045176f_0055D719;
struct RetailRecord0045176f {
    unsigned fn0045176f_00414493();
    void operation0045176fVoid();
};
void RetailRecord0045176f::operation0045176fVoid()
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)((0 - (short)((unsigned short)(fn0045176f_00414493()))));
    global0045176f_0055B823 = (unsigned short)((global0045176f_0055B823 + (short)(*(unsigned short*)&local4)));
    global0045176f_0055D719 = 1;
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x41a6f1
static inline void finishInlineOperation() { return; }
struct Frame41a6f1 {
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
struct Target0041a6f1_004C13A0 { unsigned fn0041a6f1_004C13A0(unsigned); };
struct Target0041a6f1_004A1EFE { unsigned fn0041a6f1_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target0041a6f1_004C1717 { unsigned fn0041a6f1_004C1717(); };
struct Field0041a6f1_385_unsigned { char prefix[385]; unsigned value; };
struct Field0041a6f1_28_unsigned { char prefix[28]; unsigned value; };
struct Indexed0041a6f1_1_unsignedchar { char prefix[1]; unsigned char value[1]; };
struct Field0041a6f1_8_unsigned { char prefix[8]; unsigned value; };
struct Field0041a6f1_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global0041a6f1_00533214;
struct RetailRecord0041a6f1 {
    void operation0041a6f1Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord0041a6f1::operation0041a6f1Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame41a6f1 frame;
    frame.local48 = 4;
    frame.local44 = 4;
    frame.local40 = 5;
    frame.local36 = 4;
    frame.local32 = 4;
    frame.local28 = 4;
    frame.local24 = 5;
    frame.local20 = 4;
    frame.local64 = ((Field0041a6f1_385_unsigned*)(this))->value;
    frame.local4 = 0;
    frame.local8 = frame.local4;
    frame.local12 = frame.local8;
    frame.local16 = frame.local12;
    finishInlineOperation();
    finishInlineOperation();
    if (((Field0041a6f1_28_unsigned*)(global0041a6f1_00533214))->value == arg1) {
        ((Target0041a6f1_004C13A0*)(global0041a6f1_00533214))->fn0041a6f1_004C13A0(0);
    }
    frame.local68 = ((Field0041a6f1_28_unsigned*)(arg2))->value;
    frame.local60 = 0;
    for (; (int)frame.local60 < (int)8; ++frame.local60) {
        frame.local56 = ((((int)(frame.local68) / (int)(6)) * 5) << 3);
        frame.local52 = ((((int)(frame.local68) % (int)(6)) * 5) << 3);
        frame.local16 = frame.local52;
        finishInlineOperation();
        frame.local8 = (frame.local52 + 39);
        finishInlineOperation();
        frame.local12 = frame.local56;
        finishInlineOperation();
        frame.local4 = (frame.local56 + 39);
        finishInlineOperation();
        ((Target0041a6f1_004A1EFE*)(arg1))->fn0041a6f1_004A1EFE((*(unsigned char*)(arg3 + (frame.local68) * 2) + ((Field0041a6f1_4_unsigned*)(arg2))->value), (*(unsigned char*)((arg3) + (frame.local68) * 2 + 1) + ((Field0041a6f1_8_unsigned*)(arg2))->value), ((Field0041a6f1_385_unsigned*)(this))->value, frame.local16, frame.local12, frame.local8, frame.local4);
        frame.local68 += ((unsigned*)&(frame.local48))[frame.local60];
        if ((int)frame.local68 >= (int)34) {
            frame.local68 -= 34;
        }
    }
    finishInlineOperation();
    if (((Field0041a6f1_28_unsigned*)(global0041a6f1_00533214))->value == arg1) {
        ((Target0041a6f1_004C1717*)(global0041a6f1_00533214))->fn0041a6f1_004C1717();
    }
}

#endif

#if RETAIL_ROUTINE == 0x42fdd0
static inline void finishInlineOperation() { return; }
struct Frame42fdd0 {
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
struct Dispatch0042fdd0Slot51Args0 {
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
    virtual unsigned invoke();
};
struct Target0042fdd0_004B0C81 { unsigned fn0042fdd0_004B0C81(unsigned); };
struct Dispatch0042fdd0Slot10Args4 {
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
    virtual unsigned invoke(unsigned, unsigned, unsigned, unsigned);
};
struct Target0042fdd0_004A16C7 { unsigned fn0042fdd0_004A16C7(unsigned, unsigned, unsigned); };
struct Field0042fdd0_28_unsigned { char prefix[28]; unsigned value; };
struct Field0042fdd0_20_unsigned { char prefix[20]; unsigned value; };
struct Field0042fdd0_1_unsigned { char prefix[1]; unsigned value; };
struct Field0042fdd0_1344_unsigned { char prefix[1344]; unsigned value; };
struct Field0042fdd0_32_unsigned { char prefix[32]; unsigned value; };
struct Field0042fdd0_24_unsigned { char prefix[24]; unsigned value; };
struct Field0042fdd0_19_unsignedshort { char prefix[19]; unsigned short value; };
struct Field0042fdd0_257_unsigned { char prefix[257]; unsigned value; };
struct Field0042fdd0_100_unsigned { char prefix[100]; unsigned value; };
struct Field0042fdd0_303_unsignedchar { char prefix[303]; unsigned char value; };
struct Field0042fdd0_302_unsignedchar { char prefix[302]; unsigned char value; };
struct Field0042fdd0_301_unsignedchar { char prefix[301]; unsigned char value; };
struct Field0042fdd0_261_unsigned { char prefix[261]; unsigned value; };
extern "C" unsigned fn0042fdd0_00401730(unsigned);
struct RetailRecord0042fdd0 {
    unsigned fn0042fdd0_004BE535(unsigned);
    void operation0042fdd0Void();
};
void RetailRecord0042fdd0::operation0042fdd0Void()
{
    Frame42fdd0 frame;
    frame.local16 = fn0042fdd0_004BE535(1);
    frame.local4 = ((Dispatch0042fdd0Slot51Args0*)(frame.local16))->invoke();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    frame.local8 = (unsigned)&(*(unsigned*)((((Field0042fdd0_20_unsigned*)(frame.local16))->value - ((Field0042fdd0_20_unsigned*)(this))->value) + (((int)(((unsigned)&(((Field0042fdd0_1_unsigned*)(fn0042fdd0_00401730((((Field0042fdd0_28_unsigned*)(frame.local16))->value - ((Field0042fdd0_20_unsigned*)(frame.local16))->value))))->value) - ((Target0042fdd0_004B0C81*)(((Field0042fdd0_1344_unsigned*)(this))->value))->fn0042fdd0_004B0C81(frame.local4))) / 2)) * 1));
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    frame.local12 = (((int)(((fn0042fdd0_00401730((((Field0042fdd0_32_unsigned*)(frame.local16))->value - ((Field0042fdd0_24_unsigned*)(frame.local16))->value)) + 1) - (short)(((Field0042fdd0_19_unsignedshort*)(((Field0042fdd0_1344_unsigned*)(this))->value))->value))) / 2) + (((Field0042fdd0_24_unsigned*)(frame.local16))->value - ((Field0042fdd0_24_unsigned*)(this))->value));
    frame.local28 = ((Field0042fdd0_1344_unsigned*)(this))->value;
    frame.local32 = ((Field0042fdd0_257_unsigned*)(this))->value;
    ((Field0042fdd0_100_unsigned*)(frame.local32))->value = frame.local28;
    finishInlineOperation();
    ((Dispatch0042fdd0Slot10Args4*)(((Field0042fdd0_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local20), ((Field0042fdd0_301_unsignedchar*)(this))->value, ((Field0042fdd0_302_unsignedchar*)(this))->value, ((Field0042fdd0_303_unsignedchar*)(this))->value);
    ((Target0042fdd0_004A16C7*)(((Field0042fdd0_257_unsigned*)(this))->value))->fn0042fdd0_004A16C7(frame.local8, frame.local12, frame.local4);
    frame.local36 = ((Field0042fdd0_1344_unsigned*)(this))->value;
    frame.local40 = ((Field0042fdd0_261_unsigned*)(this))->value;
    ((Field0042fdd0_100_unsigned*)(frame.local40))->value = frame.local36;
    finishInlineOperation();
    ((Dispatch0042fdd0Slot10Args4*)(((Field0042fdd0_261_unsigned*)(this))->value))->invoke((unsigned)&(frame.local24), ((Field0042fdd0_301_unsignedchar*)(this))->value, ((Field0042fdd0_302_unsignedchar*)(this))->value, ((Field0042fdd0_303_unsignedchar*)(this))->value);
    ((Target0042fdd0_004A16C7*)(((Field0042fdd0_261_unsigned*)(this))->value))->fn0042fdd0_004A16C7(frame.local8, frame.local12, frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x44c655
struct Frame44c655 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044c655_004F1AC0 { unsigned fn0044c655_004F1AC0(unsigned, unsigned); };
extern "C" unsigned global0044c655_005333A4;
struct RetailRecord0044c655 {
    unsigned fn0044c655_004144C1();
    unsigned fn0044c655_004146FA(unsigned);
    void operation0044c655Void();
};
void RetailRecord0044c655::operation0044c655Void()
{
    Frame44c655 frame;
    frame.local12 = (fn0044c655_004144C1() & 65535);
    frame.local4 = ((((fn0044c655_004144C1() & 65535) << 2) * 5) * 5);
    frame.local8 = fn0044c655_004146FA(frame.local12);
    ((Target0044c655_004F1AC0*)(global0044c655_005333A4))->fn0044c655_004F1AC0(frame.local8, frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x44d102
static inline void finishInlineOperation() { return; }
struct Frame44d102 {
    unsigned local4;
};
extern "C" unsigned char data0044d102_55bcdf[];
struct Field0044d102_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044d102_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0044d102 {
    unsigned fn0044d102_004144C1();
    void operation0044d102Void();
};
void RetailRecord0044d102::operation0044d102Void()
{
    Frame44d102 frame;
    frame.local4 = (fn0044d102_004144C1() & 65535);
    finishInlineOperation();
    if (((unsigned short*)data0044d102_55bcdf)[frame.local4] == (fn0044d102_004144C1() & 65535)) {
        ((Field0044d102_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044d102_20_unsigned*)(this))->value) + ((Field0044d102_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044d102_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44daa2
static inline void finishInlineOperation() { return; }
struct Frame44daa2 {
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0044daa2_55b8a7[];
struct Field0044daa2_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044daa2_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0044daa2 {
    unsigned fn0044daa2_004144C1();
    void operation0044daa2Void();
};
void RetailRecord0044daa2::operation0044daa2Void()
{
    Frame44daa2 frame;
    frame.local8 = ((Field0044daa2_20_unsigned*)(this))->value;
    ++((Field0044daa2_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local4 = *(unsigned char*)(frame.local8);
    finishInlineOperation();
    if (((unsigned char*)data0044daa2_55b8a7)[frame.local4] == (fn0044daa2_004144C1() & 65535)) {
        ((Field0044daa2_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044daa2_20_unsigned*)(this))->value) + ((Field0044daa2_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044daa2_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x4502f3
static inline void finishInlineOperation() { return; }
struct Frame4502f3 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data004502f3_55b8df[];
extern "C" unsigned fn004502f3_0050E9E0();
struct RetailRecord004502f3 {
    unsigned fn004502f3_004144C1();
    void operation004502f3Void();
};
void RetailRecord004502f3::operation004502f3Void()
{
    Frame4502f3 frame;
    *(unsigned short*)&frame.local16 = (unsigned short)(fn004502f3_004144C1());
    *(unsigned short*)&frame.local20 = (unsigned short)(fn004502f3_004144C1());
    *(unsigned short*)&frame.local12 = (unsigned short)(fn004502f3_004144C1());
    *(unsigned short*)&frame.local8 = (unsigned short)(((frame.local20 & 65535) - (frame.local16 & 65535)));
    frame.local4 = fn004502f3_0050E9E0();
    frame.local4 = ((int)(frame.local4) % (int)((frame.local8 & 65535)));
    frame.local4 += (frame.local16 & 65535);
    ((unsigned char*)data004502f3_55b8df)[(frame.local12 & 65535)] = (unsigned char)(*(unsigned char*)&frame.local4);
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x4511a0
static inline void finishInlineOperation() { return; }
struct Frame4511a0 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004511a0_20_unsigned { char prefix[20]; unsigned value; };
struct RetailRecord004511a0 {
    unsigned fn004511a0_00414493();
    unsigned fn004511a0_0045120B(unsigned, unsigned, unsigned, unsigned);
    void operation004511a0Void();
};
void RetailRecord004511a0::operation004511a0Void()
{
    Frame4511a0 frame;
    frame.local16 = ((Field004511a0_20_unsigned*)(this))->value;
    ++((Field004511a0_20_unsigned*)(this))->value;
    *(unsigned char*)&frame.local4 = (unsigned char)(*(unsigned char*)(frame.local16));
    finishInlineOperation();
    frame.local8 = (short)((unsigned short)(fn004511a0_00414493()));
    frame.local12 = (short)((unsigned short)(fn004511a0_00414493()));
    fn004511a0_0045120B(frame.local4, frame.local8, frame.local12, fn004511a0_00414493());
}

#endif

#if RETAIL_ROUTINE == 0x45167c
static inline void finishInlineOperation() { return; }
struct Frame45167c {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0045167c_20_unsigned { char prefix[20]; unsigned value; };
struct RetailRecord0045167c {
    unsigned fn0045167c_004144C1();
    unsigned fn0045167c_00414220(unsigned, unsigned, unsigned);
    void operation0045167cVoid();
};
void RetailRecord0045167c::operation0045167cVoid()
{
    Frame45167c frame;
    frame.local12 = ((Field0045167c_20_unsigned*)(this))->value;
    ++((Field0045167c_20_unsigned*)(this))->value;
    *(unsigned char*)&frame.local8 = (unsigned char)(*(unsigned char*)(frame.local12));
    finishInlineOperation();
    *(unsigned short*)&frame.local4 = (unsigned short)(fn0045167c_004144C1());
    fn0045167c_00414220(*(unsigned char*)&frame.local8, frame.local4, fn0045167c_004144C1());
}

#endif

#if RETAIL_ROUTINE == 0x45e2c7
static inline void finishInlineOperation() { return; }
struct Frame45e2c7 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0045e2c7_55b718[];
extern "C" __declspec(dllimport) unsigned __stdcall import0045e2c7_timeGetTime();
struct Target0045e2c7_0042C567 { unsigned fn0045e2c7_0042C567(); };
struct Dispatch0045e2c7Slot42Args1 {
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
    virtual unsigned invoke(unsigned);
};
struct Target0045e2c7_0041E729 { unsigned fn0045e2c7_0041E729(unsigned); };
struct Target0045e2c7_0047A05C { unsigned fn0045e2c7_0047A05C(); };
struct Target0045e2c7_004EB954 { unsigned fn0045e2c7_004EB954(); };
struct Target0045e2c7_004F04BC { unsigned fn0045e2c7_004F04BC(); };
struct Target0045e2c7_0041E7FB { unsigned fn0045e2c7_0041E7FB(unsigned); };
struct Target0045e2c7_0041E22A { unsigned fn0045e2c7_0041E22A(); };
struct Dispatch0045e2c7Slot29Args1 {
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
    virtual unsigned invoke(unsigned);
};
struct Target0045e2c7_00444903 { unsigned fn0045e2c7_00444903(); };
struct Field0045e2c7_1_unsignedchar { char prefix[1]; unsigned char value; };
struct Field0045e2c7_176_unsigned { char prefix[176]; unsigned value; };
struct Field0045e2c7_184_unsigned { char prefix[184]; unsigned value; };
struct Field0045e2c7_188_unsigned { char prefix[188]; unsigned value; };
extern "C" unsigned global0045e2c7_00533234;
extern "C" unsigned global0045e2c7_00533220;
extern "C" unsigned global0045e2c7_00531378;
extern "C" unsigned global0045e2c7_005333A8;
extern "C" unsigned global0045e2c7_005333A4;
extern "C" unsigned char global0045e2c7_0055D718;
extern "C" unsigned char global0045e2c7_0055B81D;
extern "C" unsigned fn0045e2c7_004151B9();
extern "C" unsigned fn0045e2c7_0043DBCA();
extern "C" unsigned fn0045e2c7_00429105();
extern "C" void operation0045e2c7Void()
{
    Frame45e2c7 frame;
    fn0045e2c7_004151B9();
    frame.local12 = global0045e2c7_00533234;
    ((Field0045e2c7_1_unsignedchar*)(frame.local12))->value = 1;
    finishInlineOperation();
    frame.local16 = global0045e2c7_00533234;
    *(unsigned char*)(frame.local16) = 0;
    finishInlineOperation();
    if (((Field0045e2c7_176_unsigned*)(global0045e2c7_00533220))->value != 0) {
        ((Target0045e2c7_0042C567*)(((Field0045e2c7_176_unsigned*)(global0045e2c7_00533220))->value))->fn0045e2c7_0042C567();
        ((Dispatch0045e2c7Slot42Args1*)(((Field0045e2c7_176_unsigned*)(global0045e2c7_00533220))->value))->invoke(1);
    }
    frame.local8 = ((Field0045e2c7_184_unsigned*)(global0045e2c7_00533220))->value;
    global0045e2c7_00531378 = 0;
    finishInlineOperation();
    fn0045e2c7_0043DBCA();
    ((Target0045e2c7_0041E729*)(global0045e2c7_00533220))->fn0045e2c7_0041E729(0);
    ((Target0045e2c7_0047A05C*)(((Field0045e2c7_188_unsigned*)(global0045e2c7_00533220))->value))->fn0045e2c7_0047A05C();
    ((Target0045e2c7_004EB954*)(global0045e2c7_005333A8))->fn0045e2c7_004EB954();
    ((Target0045e2c7_004F04BC*)(global0045e2c7_005333A4))->fn0045e2c7_004F04BC();
    ((Target0045e2c7_0041E7FB*)(global0045e2c7_00533220))->fn0045e2c7_0041E7FB(0);
    ((Target0045e2c7_0041E22A*)(global0045e2c7_00533220))->fn0045e2c7_0041E22A();
    ((Dispatch0045e2c7Slot29Args1*)(global0045e2c7_00533220))->invoke(1);
    ((Target0045e2c7_00444903*)((unsigned)data0045e2c7_55b718))->fn0045e2c7_00444903();
    global0045e2c7_0055D718 = 0;
    finishInlineOperation();
    global0045e2c7_0055B81D = 0;
    finishInlineOperation();
    frame.local4 = import0045e2c7_timeGetTime();
    block45e3e9: ;
    if ((import0045e2c7_timeGetTime() - frame.local4) < 2000) {
        fn0045e2c7_00429105();
        goto block45e3e9;
    }
}

#endif

#if RETAIL_ROUTINE == 0x471f48
struct Frame471f48 {
    unsigned local104;
    unsigned local100;
    unsigned char tail[96];
};
struct Target00471f48_004D35AA { unsigned fn00471f48_004D35AA(unsigned, unsigned, unsigned); };
struct Dispatch00471f48Slot10Args4 {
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
    virtual unsigned invoke(unsigned, unsigned, unsigned, unsigned);
};
struct Field00471f48_312_unsigned { char prefix[312]; unsigned value; };
extern "C" unsigned global00471f48_0053321C;
struct RetailRecord00471f48 {
    unsigned fn00471f48_00471909(unsigned);
    unsigned fn00471f48_004717F8(unsigned, unsigned, unsigned, unsigned);
    void operation00471f48Void(unsigned arg1);
};
void RetailRecord00471f48::operation00471f48Void(unsigned arg1)
{
    Frame471f48 frame;
    if ((int)((Field00471f48_312_unsigned*)(this))->value > (int)1) {
        ((Target00471f48_004D35AA*)(global00471f48_0053321C))->fn00471f48_004D35AA(28, (unsigned)&(frame.local100), 100);
        ((Dispatch00471f48Slot10Args4*)(arg1))->invoke((unsigned)&(frame.local104), 255, 0, 0);
        fn00471f48_004717F8(arg1, (190 - fn00471f48_00471909((unsigned)&(frame.local100))), 225, (unsigned)&(frame.local100));
    }
}

#endif

#if RETAIL_ROUTINE == 0x476448
static inline void finishInlineOperation() { return; }
struct Frame476448 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data00476448_55b718[];
struct Target00476448_004C976F { unsigned fn00476448_004C976F(unsigned, unsigned); };
struct Target00476448_0048B731 { unsigned fn00476448_0048B731(unsigned, unsigned); };
struct Target00476448_004DEEB4 { unsigned fn00476448_004DEEB4(unsigned); };
struct Target00476448_004DE5FD { unsigned fn00476448_004DE5FD(unsigned); };
struct Dispatch00476448Slot53Args0 {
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
struct Dispatch00476448Slot42Args1 {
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
    virtual unsigned invoke(unsigned);
};
struct Target00476448_004BADF2 { unsigned fn00476448_004BADF2(); };
struct Field00476448_136_unsigned { char prefix[136]; unsigned value; };
struct Field00476448_44_unsigned { char prefix[44]; unsigned value; };
struct RetailRecord00476448 {
    unsigned fn00476448_004BE535(unsigned);
    unsigned fn00476448_0047654C();
    void operation00476448Void();
};
void RetailRecord00476448::operation00476448Void()
{
    Frame476448 frame;
    frame.local16 = fn00476448_004BE535(2008);
    finishInlineOperation();
    ((Target00476448_004C976F*)(frame.local16))->fn00476448_004C976F(((unsigned)data00476448_55b718 + 1), 1);
    ((Field00476448_136_unsigned*)(frame.local16))->value = 31;
    finishInlineOperation();
    finishInlineOperation();
    frame.local20 = (((Field00476448_44_unsigned*)(frame.local16))->value | 524288);
    ((Field00476448_44_unsigned*)(frame.local16))->value = frame.local20;
    finishInlineOperation();
    ((Target00476448_0048B731*)((unsigned)data00476448_55b718))->fn00476448_0048B731(fn00476448_004BE535(2001), 0);
    frame.local12 = fn00476448_004BE535(2001);
    finishInlineOperation();
    frame.local8 = ((Target00476448_004DEEB4*)(frame.local12))->fn00476448_004DEEB4(((unsigned)data00476448_55b718 + 1));
    if ((int)frame.local8 >= (int)0) {
        ((Target00476448_004DE5FD*)(frame.local12))->fn00476448_004DE5FD(frame.local8);
    }
    frame.local4 = fn00476448_004BE535(2041);
    ((Dispatch00476448Slot53Args0*)(frame.local4))->invoke();
    ((Dispatch00476448Slot42Args1*)(frame.local4))->invoke(1);
    ((Target00476448_004BADF2*)(frame.local4))->fn00476448_004BADF2();
    fn00476448_0047654C();
}

#endif

#if RETAIL_ROUTINE == 0x47f1a7
struct Frame47f1a7 {
    unsigned local260;
    unsigned char unused4[252];
    unsigned local4;
};
extern "C" __declspec(dllimport) unsigned __stdcall import0047f1a7_GetKeyboardState(unsigned);
struct Dispatch0047f1a7Slot10Args1 {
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
    virtual unsigned invoke(unsigned);
};
extern "C" void operation0047f1a7Void(unsigned arg1)
{
    Frame47f1a7 frame;
    import0047f1a7_GetKeyboardState((unsigned)&(frame.local260));
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)256; ++frame.local4) {
        if (((unsigned char)(((unsigned char*)&(frame.local260))[frame.local4]) & 128) != 0) {
            ((Dispatch0047f1a7Slot10Args1*)(arg1))->invoke(frame.local4);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x496949
struct Frame496949 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00496949_004DF23E { unsigned fn00496949_004DF23E(); };
struct Target00496949_004E2788 { unsigned fn00496949_004E2788(unsigned, unsigned); };
struct Target00496949_004DF062 { unsigned fn00496949_004DF062(unsigned, unsigned); };
struct Target00496949_004DE5FD { unsigned fn00496949_004DE5FD(unsigned); };
struct Target00496949_004DFB0D { unsigned fn00496949_004DFB0D(); };
struct Dispatch00496949Slot45Args0 {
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
    virtual unsigned invoke();
};
struct Field00496949_257_unsigned { char prefix[257]; unsigned value; };
struct Field00496949_261_unsigned { char prefix[261]; unsigned value; };
extern "C" unsigned global00496949_0053568C;
struct RetailRecord00496949 {
    void operation00496949Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00496949::operation00496949Void(unsigned arg1, unsigned arg2)
{
    Frame496949 frame;
    if (arg2 != 0) {
        frame.local8 = 2;
    } else {
        if (global00496949_0053568C != 0) {
            frame.local8 = 1;
        } else {
            frame.local8 = 0;
        }
        if (global00496949_0053568C == 0) {
            global00496949_0053568C = 1;
        } else {
            global00496949_0053568C = 0;
        }
    }
    frame.local4 = ((Target00496949_004DF23E*)(((Field00496949_257_unsigned*)(this))->value))->fn00496949_004DF23E();
    ((Target00496949_004E2788*)(((Field00496949_261_unsigned*)(this))->value))->fn00496949_004E2788(arg1, 0);
    frame.local16 = ((Target00496949_004DF23E*)(((Field00496949_257_unsigned*)(this))->value))->fn00496949_004DF23E();
    frame.local12 = frame.local4;
    for (; (int)frame.local12 < (int)frame.local16; ++frame.local12) {
        ((Target00496949_004DF062*)(((Field00496949_257_unsigned*)(this))->value))->fn00496949_004DF062(frame.local12, frame.local8);
    }
    ((Target00496949_004DE5FD*)(((Field00496949_257_unsigned*)(this))->value))->fn00496949_004DE5FD((frame.local16 - 1));
    ((Target00496949_004DFB0D*)(((Field00496949_257_unsigned*)(this))->value))->fn00496949_004DFB0D();
    ((Dispatch00496949Slot45Args0*)(((Field00496949_257_unsigned*)(this))->value))->invoke();
}

#endif

#if RETAIL_ROUTINE == 0x5092d7
struct Frame5092d7 {
    unsigned local256;
    unsigned char tail[252];
};
extern "C" unsigned char data005092d7_5546a8[];
extern "C" __declspec(dllimport) unsigned __stdcall import005092d7_lstrcpyA(unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import005092d7_lstrlenA(unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import005092d7_wvsprintfA(unsigned);
extern "C" unsigned char data005092d7_5546b8[];
extern "C" __declspec(dllimport) unsigned __stdcall import005092d7_lstrcatA(unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import005092d7_OutputDebugStringA(unsigned);
extern "C" void operation005092d7Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame5092d7 frame;
    import005092d7_lstrcpyA((unsigned)&(frame.local256), (unsigned)data005092d7_5546a8);
    import005092d7_wvsprintfA((unsigned)&(*(unsigned*)((unsigned char*)&(frame.local256) + (import005092d7_lstrlenA((unsigned)&(frame.local256), arg2, (unsigned)&(arg3))) * 1)));
    import005092d7_lstrcatA((unsigned)&(frame.local256), (unsigned)data005092d7_5546b8);
    import005092d7_OutputDebugStringA((unsigned)&(frame.local256));
}

#endif
