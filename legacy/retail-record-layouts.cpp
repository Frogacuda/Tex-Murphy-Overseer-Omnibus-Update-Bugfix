#pragma pack(1)
#if RETAIL_ROUTINE == 0x40a4a2
struct Frame40a4a2 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0040a4a2_52e428[];
struct Field0040a4a2_36_unsignedchar { char prefix[36]; unsigned char value; };
struct RetailRecord0040a4a2 {
    unsigned fn0040a4a2_00433BF2(unsigned, unsigned, unsigned);
    unsigned fn0040a4a2_0042F8E3(unsigned, unsigned, unsigned);
    void operation0040a4a2Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord0040a4a2::operation0040a4a2Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame40a4a2 frame;
    if ((int)*(unsigned*)(arg1) > (int)22) {
        fn0040a4a2_00433BF2(arg1, (unsigned)&(frame.local8), (unsigned)&(frame.local12));
        frame.local4 = (unsigned)data0040a4a2_52e428;
        frame.local16 = 0;
        for (; frame.local16 < 8; ++frame.local16) {
            frame.local20 = frame.local4;
            frame.local4 += 2;
            if ((int)(short)(*(unsigned short*)(frame.local20)) <= (int)frame.local12) {
                ((Field0040a4a2_36_unsignedchar*)(arg1))->value = (unsigned char)(*(unsigned char*)(frame.local4));
                break;
            }
            frame.local4 += 2;
        }
    }
    fn0040a4a2_0042F8E3(arg1, arg2, arg3);
}

#endif

#if RETAIL_ROUTINE == 0x40e873
static inline void finishInlineOperation() { return; }
struct Frame40e873 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0040e873_52f350[];
extern "C" unsigned char data0040e873_55c713[];
extern "C" unsigned char data0040e873_52f3b8[];
extern "C" unsigned char global0040e873_0055D719;
extern "C" unsigned fn0040e873_0040E6E2(unsigned);
extern "C" void operation0040e873Void(unsigned arg1)
{
    Frame40e873 frame;
    frame.local4 = 0;
    for (; (short)(((unsigned short*)data0040e873_52f350)[frame.local4]) != 0xffffffffu; ++frame.local4) {
        if ((short)(((unsigned short*)data0040e873_52f350)[frame.local4]) != arg1) {
            block40e8b3: ;
            if ((short)(((unsigned short*)data0040e873_52f350)[frame.local4]) != 0xffffffffu) {
                ++frame.local4;
                goto block40e8b3;
            }
        } else {
            ++frame.local4;
            block40e8d7: ;
            if ((short)(((unsigned short*)data0040e873_52f350)[frame.local4]) != 0xffffffffu) {
                frame.local8 = (short)(((unsigned short*)data0040e873_52f350)[frame.local4]);
                if (((unsigned char*)data0040e873_55c713)[frame.local8] != 2) {
                    ((unsigned char*)data0040e873_55c713)[frame.local8] = 1;
                }
                global0040e873_0055D719 = 1;
                finishInlineOperation();
                ++frame.local4;
                goto block40e8d7;
            }
        }
    }
    frame.local4 = 0;
    for (; (short)(((unsigned short*)data0040e873_52f3b8)[frame.local4]) != 0xffffffffu; ++frame.local4) {
        if ((short)(((unsigned short*)data0040e873_52f3b8)[frame.local4]) != arg1) {
            block40e967: ;
            if ((short)(((unsigned short*)data0040e873_52f3b8)[frame.local4]) != 0xffffffffu) {
                ++frame.local4;
                goto block40e967;
            }
        } else {
            ++frame.local4;
            block40e98b: ;
            if ((short)(((unsigned short*)data0040e873_52f3b8)[frame.local4]) != 0xffffffffu) {
                frame.local12 = (short)(((unsigned short*)data0040e873_52f3b8)[frame.local4]);
                if (((unsigned char*)data0040e873_55c713)[frame.local12] != 2) {
                    ((unsigned char*)data0040e873_55c713)[frame.local12] = 2;
                }
                global0040e873_0055D719 = 1;
                finishInlineOperation();
                fn0040e873_0040E6E2(frame.local4);
                ++frame.local4;
                goto block40e98b;
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x40f266
struct Frame40f266 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0040f266Slot52Args0 {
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
    virtual unsigned invoke();
};
struct Dispatch0040f266Slot53Args0 {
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
struct Field0040f266_525_unsigned { char prefix[525]; unsigned value; };
struct Field0040f266_529_unsigned { char prefix[529]; unsigned value; };
struct Field0040f266_521_unsigned { char prefix[521]; unsigned value; };
struct Field0040f266_533_unsigned { char prefix[533]; unsigned value; };
struct Field0040f266_537_unsigned { char prefix[537]; unsigned value; };
struct RetailRecord0040f266 {
    unsigned fn0040f266_004BE535(unsigned);
    unsigned fn0040f266_0040EC55(unsigned);
    unsigned fn0040f266_0040F33F();
    unsigned fn0040f266_0040FE88(unsigned);
    unsigned fn0040f266_0040F5BB(unsigned);
    void operation0040f266Void();
};
void RetailRecord0040f266::operation0040f266Void()
{
    Frame40f266 frame;
    frame.local4 = fn0040f266_004BE535(2093);
    ((Dispatch0040f266Slot52Args0*)(frame.local4))->invoke();
    frame.local8 = 2201;
    for (; (int)frame.local8 <= (int)2212; ++frame.local8) {
        frame.local12 = fn0040f266_004BE535(frame.local8);
        ((Dispatch0040f266Slot53Args0*)(frame.local12))->invoke();
    }
    fn0040f266_0040EC55(1);
    ((Field0040f266_525_unsigned*)(this))->value = 0xffffffffu;
    ((Field0040f266_529_unsigned*)(this))->value = 0;
    ((Field0040f266_521_unsigned*)(this))->value = 0;
    fn0040f266_0040F33F();
    fn0040f266_0040FE88(0);
    ((Field0040f266_533_unsigned*)(this))->value = 25;
    ((Field0040f266_537_unsigned*)(this))->value = 0;
    fn0040f266_0040F5BB(0);
}

#endif

#if RETAIL_ROUTINE == 0x412e49
struct Frame412e49 {
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00412e49_21_unsigned { char prefix[21]; unsigned value; };
struct Field00412e49_34_unsigned { char prefix[34]; unsigned value; };
struct Field00412e49_30_unsigned { char prefix[30]; unsigned value; };
struct Field00412e49_1315_unsigned { char prefix[1315]; unsigned value; };
struct Field00412e49_1311_unsigned { char prefix[1311]; unsigned value; };
struct Field00412e49_12_unsigned { char prefix[12]; unsigned value; };
struct Field00412e49_16_unsignedchar { char prefix[16]; unsigned char value; };
struct Field00412e49_95_unsignedchar { char prefix[95]; unsigned char value; };
struct Field00412e49_4_unsigned { char prefix[4]; unsigned value; };
struct Field00412e49_8_unsigned { char prefix[8]; unsigned value; };
struct RetailRecord00412e49 {
    unsigned fn00412e49_004131A5(unsigned, unsigned, unsigned, unsigned);
    void operation00412e49Void(unsigned arg1);
};
void RetailRecord00412e49::operation00412e49Void(unsigned arg1)
{
    Frame412e49 frame;
    frame.local20 = 0;
    for (; (int)((Field00412e49_21_unsigned*)(arg1))->value > (int)frame.local20; ++frame.local20) {
        if ((int)((Field00412e49_34_unsigned*)(arg1))->value >= (int)0) {
            frame.local8 = (((((Field00412e49_34_unsigned*)(arg1))->value << 2) + arg1) + 38);
            frame.local24 = (short)(*(unsigned short*)(frame.local8));
            frame.local8 += 2;
            frame.local28 = (short)(*(unsigned short*)(frame.local8));
            frame.local8 += 2;
            --((Field00412e49_34_unsigned*)(arg1))->value;
        } else {
            if (((Field00412e49_1315_unsigned*)(this))->value == ((Field00412e49_30_unsigned*)(arg1))->value) {
                break;
            }
            frame.local4 = (((Field00412e49_30_unsigned*)(arg1))->value + 1);
            if ((int)frame.local4 >= (int)4000) {
                frame.local4 = 0;
            }
            frame.local8 = ((((Field00412e49_30_unsigned*)(arg1))->value << 2) + ((Field00412e49_1311_unsigned*)(this))->value);
            frame.local24 = (short)(*(unsigned short*)(frame.local8));
            frame.local8 += 2;
            frame.local28 = (short)(*(unsigned short*)(frame.local8));
            frame.local8 += 2;
            ((Field00412e49_30_unsigned*)(arg1))->value = frame.local4;
        }
        frame.local16 = ((Field00412e49_12_unsigned*)(arg1))->value;
        *(unsigned char*)&frame.local12 = (unsigned char)(((Field00412e49_16_unsignedchar*)(arg1))->value);
        if (fn00412e49_004131A5(frame.local24, frame.local28, (unsigned)&(frame.local16), (unsigned)&(frame.local12)) != 0) {
            if (frame.local16 == 0xffffffffu) {
                ((Field00412e49_95_unsignedchar*)(arg1))->value = (unsigned char)(((unsigned char)(((Field00412e49_95_unsignedchar*)(arg1))->value) & 247));
                break;
            } else {
                ((Field00412e49_4_unsigned*)(arg1))->value = frame.local24;
                ((Field00412e49_8_unsigned*)(arg1))->value = frame.local28;
                ((Field00412e49_12_unsigned*)(arg1))->value = frame.local16;
                ((Field00412e49_16_unsignedchar*)(arg1))->value = (unsigned char)(*(unsigned char*)&frame.local12);
            }
        } else {
            ((Field00412e49_95_unsignedchar*)(arg1))->value = (unsigned char)(((unsigned char)(((Field00412e49_95_unsignedchar*)(arg1))->value) & 247));
            break;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x415b6a
static inline void finishInlineOperation() { return; }
struct Frame415b6a {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00415b6a_00444FB1 { unsigned fn00415b6a_00444FB1(unsigned, unsigned); };
struct Target00415b6a_004C4CCD { unsigned fn00415b6a_004C4CCD(unsigned); };
struct Field00415b6a_1247_unsigned { char prefix[1247]; unsigned value; };
struct Field00415b6a_24_unsigned { char prefix[24]; unsigned value; };
struct Field00415b6a_20_unsigned { char prefix[20]; unsigned value; };
struct Indexed00415b6a_1276_unsigned { char prefix[1276]; unsigned value[1]; };
struct RetailRecord00415b6a {
    unsigned fn00415b6a_004403AF(unsigned, unsigned);
    unsigned fn00415b6a_004BE535(unsigned);
    void operation00415b6aVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord00415b6a::operation00415b6aVoid(unsigned arg1, unsigned arg2)
{
    Frame415b6a frame;
    *(unsigned char*)&frame.local12 = 4;
    frame.local8 = 0;
    for (; (int)((Field00415b6a_1247_unsigned*)(this))->value > (int)frame.local8; ++frame.local8) {
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        if (((Target00415b6a_00444FB1*)(((Indexed00415b6a_1276_unsigned*)(this))->value[frame.local8]))->fn00415b6a_00444FB1((arg1 - ((Field00415b6a_20_unsigned*)(this))->value), (arg2 - ((Field00415b6a_24_unsigned*)(this))->value)) != 0) {
            fn00415b6a_004403AF(frame.local8, 0);
            frame.local4 = fn00415b6a_004BE535((frame.local8 + 2200));
            ((Target00415b6a_004C4CCD*)(frame.local4))->fn00415b6a_004C4CCD((unsigned)&(frame.local12));
            break;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x426f71
static inline void finishInlineOperation() { return; }
struct Frame426f71 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00426f71_210_unsigned { char prefix[210]; unsigned value; };
extern "C" unsigned char global00426f71_00558DD0;
extern "C" unsigned char global00426f71_0055D2CA;
extern "C" unsigned fn00426f71_00457937(unsigned);
extern "C" unsigned fn00426f71_00457CD7(unsigned, unsigned);
extern "C" unsigned fn00426f71_004578D1(unsigned);
struct RetailRecord00426f71 {
    unsigned fn00426f71_00424C21(unsigned);
    unsigned operation00426f71Result();
};
unsigned RetailRecord00426f71::operation00426f71Result()
{
    Frame426f71 frame;
    if ((int)((Field00426f71_210_unsigned*)(this))->value < (int)0) {
        return (unsigned)(0);
    }
    *(unsigned char*)&frame.local12 = (unsigned char)(fn00426f71_00424C21(((Field00426f71_210_unsigned*)(this))->value));
    if ((global00426f71_00558DD0 & *(unsigned char*)&frame.local12) != 0) {
        return (unsigned)(1);
    }
    finishInlineOperation();
    if (global00426f71_0055D2CA != 0) {
        finishInlineOperation();
        *(unsigned char*)&frame.local4 = (unsigned char)(((unsigned char)(fn00426f71_00457937(global00426f71_0055D2CA)) & *(unsigned char*)&frame.local12));
        if (*(unsigned char*)&frame.local4 != 0) {
            return (unsigned)((unsigned char)(fn00426f71_00457CD7(frame.local12, 1)));
        }
    }
    frame.local8 = fn00426f71_004578D1(frame.local12);
    return (unsigned)((unsigned char)(fn00426f71_00457CD7((1 << (unsigned char)((unsigned char)((frame.local8 - 1)))), 1)));
}

#endif

#if RETAIL_ROUTINE == 0x42789c
static inline void finishInlineOperation() { return; }
struct Frame42789c {
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0042789c_5303b0[];
struct Dispatch0042789cSlot10Args4 {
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
struct Target0042789c_0049E9EA { unsigned fn0042789c_0049E9EA(unsigned, unsigned, unsigned, unsigned); };
struct Field0042789c_257_unsigned { char prefix[257]; unsigned value; };
struct Field0042789c_88_unsigned { char prefix[88]; unsigned value; };
struct RetailRecord0042789c {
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
    virtual unsigned slot60(unsigned, unsigned, unsigned, unsigned);
    void operation0042789cVoid(unsigned arg1);
};
void RetailRecord0042789c::operation0042789cVoid(unsigned arg1)
{
    Frame42789c frame;
    frame.local4 = 0;
    frame.local8 = frame.local4;
    frame.local12 = frame.local8;
    frame.local16 = frame.local12;
    finishInlineOperation();
    frame.local20 = (short)(((unsigned short*)data0042789c_5303b0)[arg1]);
    frame.local16 = frame.local20;
    finishInlineOperation();
    frame.local12 = 141;
    finishInlineOperation();
    frame.local8 = (frame.local20 + 34);
    finishInlineOperation();
    frame.local4 = 150;
    finishInlineOperation();
    frame.local32 = ((Field0042789c_257_unsigned*)(this))->value;
    frame.local28 = ((Field0042789c_88_unsigned*)(frame.local32))->value;
    ((Field0042789c_88_unsigned*)(frame.local32))->value = 1;
    finishInlineOperation();
    ((Dispatch0042789cSlot10Args4*)(((Field0042789c_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local24), 255, 0, 0);
    ((Target0042789c_0049E9EA*)(((Field0042789c_257_unsigned*)(this))->value))->fn0042789c_0049E9EA(frame.local16, frame.local12, frame.local8, frame.local4);
    slot60(frame.local16, frame.local12, frame.local8, frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x42d1e1
static inline void finishInlineOperation() { return; }
struct Frame42d1e1 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0042d1e1Slot8Args1 {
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
struct Field0042d1e1_4_unsigned { char prefix[4]; unsigned value; };
struct Field0042d1e1_16_unsigned { char prefix[16]; unsigned value; };
struct Field0042d1e1_542_unsigned { char prefix[542]; unsigned value; };
struct RetailRecord0042d1e1 {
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
    virtual unsigned slot42(unsigned);
    unsigned fn0042d1e1_0042C567();
    void operation0042d1e1Void(unsigned arg1);
};
void RetailRecord0042d1e1::operation0042d1e1Void(unsigned arg1)
{
    Frame42d1e1 frame;
    if (arg1 == 0) {
        ((Field0042d1e1_4_unsigned*)(this))->value = 0;
    }
    fn0042d1e1_0042C567();
    slot42(1);
    if (((Field0042d1e1_16_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0042d1e1_16_unsigned*)(this))->value;
        frame.local4 = frame.local8;
        if (frame.local4 != 0) {
            ((Dispatch0042d1e1Slot8Args1*)(frame.local4))->invoke(1);
            finishInlineOperation();
        }
        ((Field0042d1e1_16_unsigned*)(this))->value = 0;
    }
    if (((Field0042d1e1_542_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0042d1e1_542_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch0042d1e1Slot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
        ((Field0042d1e1_542_unsigned*)(this))->value = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x42e4e2
static inline void finishInlineOperation() { return; }
struct Frame42e4e2 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0042e4e2_55b718[];
extern "C" unsigned char data0042e4e2_55b8df[];
extern "C" unsigned char data0042e4e2_55c189[];
struct Target0042e4e2_0044430E { unsigned fn0042e4e2_0044430E(unsigned, unsigned); };
struct Target0042e4e2_004635D3 { unsigned fn0042e4e2_004635D3(unsigned); };
struct Target0042e4e2_0046335B { unsigned fn0042e4e2_0046335B(unsigned); };
struct Target0042e4e2_00444221 { unsigned fn0042e4e2_00444221(unsigned, unsigned); };
struct Target0042e4e2_0044450F { unsigned fn0042e4e2_0044450F(unsigned, unsigned); };
struct Target0042e4e2_00426D5C { unsigned fn0042e4e2_00426D5C(unsigned, unsigned); };
struct Field0042e4e2_774_unsigned { char prefix[774]; unsigned value; };
struct Field0042e4e2_778_unsignedshort { char prefix[778]; unsigned short value; };
struct Field0042e4e2_780_unsignedshort { char prefix[780]; unsigned short value; };
struct Field0042e4e2_782_unsignedshort { char prefix[782]; unsigned short value; };
struct Field0042e4e2_784_unsignedshort { char prefix[784]; unsigned short value; };
struct Field0042e4e2_786_unsignedshort { char prefix[786]; unsigned short value; };
struct Field0042e4e2_788_unsignedchar { char prefix[788]; unsigned char value; };
struct Field0042e4e2_789_unsignedchar { char prefix[789]; unsigned char value; };
struct Field0042e4e2_790_unsignedchar { char prefix[790]; unsigned char value; };
struct Field0042e4e2_791_unsignedchar { char prefix[791]; unsigned char value; };
struct Field0042e4e2_792_unsignedchar { char prefix[792]; unsigned char value; };
struct Field0042e4e2_796_unsignedshort { char prefix[796]; unsigned short value; };
extern "C" unsigned global0042e4e2_00533D48;
extern "C" unsigned global0042e4e2_005300B8;
extern "C" unsigned fn0042e4e2_0040E785(unsigned);
struct RetailRecord0042e4e2 {
    unsigned fn0042e4e2_0042E47D(unsigned);
    unsigned operation0042e4e2Result();
};
unsigned RetailRecord0042e4e2::operation0042e4e2Result()
{
    Frame42e4e2 frame;
    frame.local8 = 0;
    fn0042e4e2_0042E47D(((Field0042e4e2_774_unsigned*)(this))->value);
    frame.local12 = 0;
    frame.local4 = frame.local12;
    if ((short)(((Field0042e4e2_778_unsignedshort*)(this))->value) != ((Field0042e4e2_774_unsigned*)(this))->value) {
        ++frame.local12;
        if ((short)(((Field0042e4e2_778_unsignedshort*)(this))->value) != 0xffffffffu) {
            ((Target0042e4e2_0044430E*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_0044430E((short)(((Field0042e4e2_778_unsignedshort*)(this))->value), 1);
            ++frame.local4;
        }
    } else {
        frame.local8 = 1;
    }
    if ((short)(((Field0042e4e2_780_unsignedshort*)(this))->value) != ((Field0042e4e2_774_unsigned*)(this))->value) {
        ++frame.local12;
        if ((short)(((Field0042e4e2_780_unsignedshort*)(this))->value) != 0xffffffffu) {
            ((Target0042e4e2_0044430E*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_0044430E((short)(((Field0042e4e2_780_unsignedshort*)(this))->value), 1);
            ++frame.local4;
        }
    } else {
        frame.local8 = 1;
    }
    if ((short)(((Field0042e4e2_782_unsignedshort*)(this))->value) != ((Field0042e4e2_774_unsigned*)(this))->value) {
        ++frame.local12;
        if ((short)(((Field0042e4e2_782_unsignedshort*)(this))->value) != 0xffffffffu) {
            ((Target0042e4e2_0044430E*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_0044430E((short)(((Field0042e4e2_782_unsignedshort*)(this))->value), 1);
            ++frame.local4;
        }
    } else {
        frame.local8 = 1;
    }
    if ((short)(((Field0042e4e2_784_unsignedshort*)(this))->value) != ((Field0042e4e2_774_unsigned*)(this))->value) {
        ++frame.local12;
        if ((short)(((Field0042e4e2_784_unsignedshort*)(this))->value) != 0xffffffffu) {
            ((Target0042e4e2_0044430E*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_0044430E((short)(((Field0042e4e2_784_unsignedshort*)(this))->value), 1);
            ++frame.local4;
        }
    } else {
        frame.local8 = 1;
    }
    if (frame.local8 == 0) {
        ((Target0042e4e2_0044430E*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_0044430E(((Field0042e4e2_774_unsigned*)(this))->value, 2);
        ++frame.local4;
    }
    ((Target0042e4e2_004635D3*)(global0042e4e2_00533D48))->fn0042e4e2_004635D3(0);
    if (frame.local4 != 0) {
        ((Target0042e4e2_0046335B*)(global0042e4e2_00533D48))->fn0042e4e2_0046335B(0);
    }
    if ((short)(((Field0042e4e2_786_unsignedshort*)(this))->value) != 0xffffffffu) {
        *(unsigned char*)&frame.local16 = (unsigned char)(((Field0042e4e2_788_unsignedchar*)(this))->value);
        frame.local20 = (short)(((Field0042e4e2_786_unsignedshort*)(this))->value);
        ((unsigned char*)data0042e4e2_55b8df)[frame.local20] = (unsigned char)(*(unsigned char*)&frame.local16);
        finishInlineOperation();
    }
    if (((Field0042e4e2_789_unsignedchar*)(this))->value != 255) {
        finishInlineOperation();
        if (((unsigned char*)data0042e4e2_55c189)[((Field0042e4e2_789_unsignedchar*)(this))->value] == 0) {
            ((Target0042e4e2_00444221*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_00444221(((Field0042e4e2_789_unsignedchar*)(this))->value, 1);
        }
    }
    if (((Field0042e4e2_790_unsignedchar*)(this))->value != 255) {
        finishInlineOperation();
        if (((unsigned char*)data0042e4e2_55c189)[((Field0042e4e2_790_unsignedchar*)(this))->value] == 0) {
            ((Target0042e4e2_00444221*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_00444221(((Field0042e4e2_790_unsignedchar*)(this))->value, 1);
        }
    }
    if (((Field0042e4e2_791_unsignedchar*)(this))->value != 255) {
        ((Target0042e4e2_0044450F*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_0044450F(((Field0042e4e2_791_unsignedchar*)(this))->value, 1);
        ((Target0042e4e2_00426D5C*)(global0042e4e2_005300B8))->fn0042e4e2_00426D5C(0, 0xffffffffu);
    }
    if (((Field0042e4e2_792_unsignedchar*)(this))->value != 255) {
        ((Target0042e4e2_0044450F*)((unsigned)data0042e4e2_55b718))->fn0042e4e2_0044450F(((Field0042e4e2_792_unsignedchar*)(this))->value, 1);
        ((Target0042e4e2_00426D5C*)(global0042e4e2_005300B8))->fn0042e4e2_00426D5C(0, 0xffffffffu);
    }
    if ((short)(((Field0042e4e2_796_unsignedshort*)(this))->value) != 0xffffffffu) {
        fn0042e4e2_0040E785((short)(((Field0042e4e2_796_unsignedshort*)(this))->value));
    }
    return (unsigned)(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x4333f4
static inline void finishInlineOperation() { return; }
struct Frame4333f4 {
    unsigned local8;
    unsigned local4;
};
struct Target004333f4_0041BBD0 { unsigned fn004333f4_0041BBD0(unsigned); };
struct Field004333f4_4296_unsigned { char prefix[4296]; unsigned value; };
struct Field004333f4_4264_unsigned { char prefix[4264]; unsigned value; };
struct Field004333f4_4305_unsigned { char prefix[4305]; unsigned value; };
struct Field004333f4_4309_unsigned { char prefix[4309]; unsigned value; };
struct Field004333f4_176_unsigned { char prefix[176]; unsigned value; };
struct Field004333f4_4272_unsigned { char prefix[4272]; unsigned value; };
struct Field004333f4_4605_unsignedchar { char prefix[4605]; unsigned char value; };
struct RetailRecord004333f4 {
    void operation004333f4Void();
};
void RetailRecord004333f4::operation004333f4Void()
{
    Frame4333f4 frame;
    if (((Field004333f4_4296_unsigned*)(this))->value != 0) {
        ((Target004333f4_0041BBD0*)(((Field004333f4_4296_unsigned*)(this))->value))->fn004333f4_0041BBD0(((Field004333f4_4264_unsigned*)(this))->value);
        frame.local4 = (((Field004333f4_4305_unsigned*)(this))->value + ((Field004333f4_4309_unsigned*)(this))->value);
        frame.local8 = ((Field004333f4_4296_unsigned*)(this))->value;
        ((Field004333f4_176_unsigned*)(frame.local8))->value = frame.local4;
        finishInlineOperation();
    }
    ((Field004333f4_4605_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)(((Field004333f4_4272_unsigned*)(this))->value));
}

#endif

#if RETAIL_ROUTINE == 0x43dbca
static inline void finishInlineOperation() { return; }
struct Frame43dbca {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0043dbcaSlot8Args1 {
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
struct Field0043dbca_798_unsignedshort { char prefix[798]; unsigned short value; };
extern "C" unsigned global0043dbca_005313B8;
extern "C" unsigned global0043dbca_00531370;
extern "C" unsigned global0043dbca_00531374;
extern "C" unsigned global0043dbca_00533D48;
extern "C" unsigned fn0043dbca_0043DAFE();
extern "C" void operation0043dbcaVoid()
{
    Frame43dbca frame;
    if (global0043dbca_005313B8 != 0) {
        fn0043dbca_0043DAFE();
        if (global0043dbca_00531370 != 0) {
            frame.local8 = global0043dbca_00531370;
            frame.local4 = frame.local8;
            if (frame.local4 != 0) {
                ((Dispatch0043dbcaSlot8Args1*)(frame.local4))->invoke(1);
                finishInlineOperation();
            }
            global0043dbca_00531370 = 0;
        }
        frame.local16 = global0043dbca_00531374;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch0043dbcaSlot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
        global0043dbca_005313B8 = 0;
        ((Field0043dbca_798_unsignedshort*)(global0043dbca_00533D48))->value = 65535;
    }
}

#endif

#if RETAIL_ROUTINE == 0x44047f
static inline void finishInlineOperation() { return; }
struct Frame44047f {
    unsigned local8;
    unsigned local4;
};
struct Target0044047f_0041BBD0 { unsigned fn0044047f_0041BBD0(unsigned); };
struct Field0044047f_441_unsigned { char prefix[441]; unsigned value; };
struct Field0044047f_429_unsigned { char prefix[429]; unsigned value; };
struct Field0044047f_449_unsigned { char prefix[449]; unsigned value; };
struct Field0044047f_453_unsigned { char prefix[453]; unsigned value; };
struct Field0044047f_176_unsigned { char prefix[176]; unsigned value; };
struct Field0044047f_433_unsigned { char prefix[433]; unsigned value; };
struct Field0044047f_585_unsignedchar { char prefix[585]; unsigned char value; };
struct RetailRecord0044047f {
    void operation0044047fVoid();
};
void RetailRecord0044047f::operation0044047fVoid()
{
    Frame44047f frame;
    if (((Field0044047f_441_unsigned*)(this))->value != 0) {
        ((Target0044047f_0041BBD0*)(((Field0044047f_441_unsigned*)(this))->value))->fn0044047f_0041BBD0(((Field0044047f_429_unsigned*)(this))->value);
        frame.local4 = (((Field0044047f_449_unsigned*)(this))->value + ((Field0044047f_453_unsigned*)(this))->value);
        frame.local8 = ((Field0044047f_441_unsigned*)(this))->value;
        ((Field0044047f_176_unsigned*)(frame.local8))->value = frame.local4;
        finishInlineOperation();
    }
    ((Field0044047f_585_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)(((Field0044047f_433_unsigned*)(this))->value));
}

#endif

#if RETAIL_ROUTINE == 0x440c60
struct Frame440c60 {
    unsigned local176;
    unsigned local172;
    unsigned local168;
    unsigned local164;
    unsigned local160;
    unsigned local156;
    unsigned char unused24[12];
    unsigned local140;
    unsigned local136;
    unsigned char tail[132];
};
extern "C" __declspec(dllimport) unsigned __stdcall import00440c60_OpenFile(unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import00440c60__lread(unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import00440c60__lclose(unsigned);
extern "C" unsigned fn00440c60_00440DA7(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn00440c60_00424296(unsigned);
extern "C" unsigned fn00440c60_004242BB(unsigned);
extern "C" unsigned operation00440c60Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    Frame440c60 frame;
    frame.local140 = 0;
    if (arg1 != 0) {
        if (arg2 != 0) {
            if (arg3 != 0) {
                *(unsigned*)(arg2) = 0;
                *(unsigned*)(arg3) = 0;
                frame.local160 = import00440c60_OpenFile(arg1, (unsigned)&(frame.local136), 34);
                if (frame.local160 != 0xffffffffu) {
                    if (fn00440c60_00440DA7(frame.local160, arg4, (unsigned)&(frame.local156), (unsigned)&(frame.local164)) != 0) {
                        frame.local168 = fn00440c60_00424296(frame.local156);
                        if (frame.local168 != 0) {
                            if (import00440c60__lread(frame.local160, frame.local168, frame.local156) == frame.local156) {
                                *(unsigned*)(arg2) = frame.local168;
                                *(unsigned*)(arg3) = frame.local156;
                                frame.local140 = 1;
                            } else {
                                frame.local172 = frame.local168;
                                frame.local176 = frame.local172;
                                fn00440c60_004242BB(frame.local176);
                            }
                        }
                    }
                    import00440c60__lclose(frame.local160);
                }
            }
        }
    }
    return (unsigned)(frame.local140);
}

#endif

#if RETAIL_ROUTINE == 0x441c10
static inline void finishInlineOperation() { return; }
struct Frame441c10 {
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
struct Dispatch00441c10Slot8Args1 {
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
struct Indexed00441c10_12_unsigned { char prefix[12]; unsigned value[1]; };
struct Field00441c10_4_unsigned { char prefix[4]; unsigned value; };
struct Field00441c10_56_unsigned { char prefix[56]; unsigned value; };
struct Field00441c10_52_unsigned { char prefix[52]; unsigned value; };
extern "C" unsigned fn00441c10_004242BB(unsigned);
struct RetailRecord00441c10 {
    void operation00441c10Void();
};
void RetailRecord00441c10::operation00441c10Void()
{
    Frame441c10 frame;
    frame.local4 = 4;
    for (; (int)frame.local4 >= (int)0; --frame.local4) {
        frame.local8 = ((Indexed00441c10_12_unsigned*)(this))->value[frame.local4];
        frame.local36 = frame.local8;
        fn00441c10_004242BB(frame.local36);
    }
    frame.local16 = ((Field00441c10_4_unsigned*)(this))->value;
    frame.local12 = frame.local16;
    if (frame.local12 != 0) {
        ((Dispatch00441c10Slot8Args1*)(frame.local12))->invoke(1);
        finishInlineOperation();
    }
    frame.local24 = *(unsigned*)(this);
    frame.local20 = frame.local24;
    if (frame.local20 != 0) {
        ((Dispatch00441c10Slot8Args1*)(frame.local20))->invoke(1);
        finishInlineOperation();
    }
    if (((Field00441c10_56_unsigned*)(this))->value != 0) {
        frame.local32 = ((Field00441c10_56_unsigned*)(this))->value;
        frame.local28 = frame.local32;
        if (frame.local28 != 0) {
            ((Dispatch00441c10Slot8Args1*)(frame.local28))->invoke(1);
            finishInlineOperation();
        }
        ((Field00441c10_56_unsigned*)(this))->value = 0;
    }
    ((Field00441c10_52_unsigned*)(this))->value = 0;
}

#endif

#if RETAIL_ROUTINE == 0x44a203
static inline void finishInlineOperation() { return; }
struct Frame44a203 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044a203_0041C01C { unsigned fn0044a203_0041C01C(); };
struct Target0044a203_004C13A0 { unsigned fn0044a203_004C13A0(unsigned); };
struct Dispatch0044a203Slot42Args1 {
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
struct Dispatch0044a203Slot39Args1 {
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
    virtual unsigned invoke(unsigned);
};
struct Target0044a203_004C1717 { unsigned fn0044a203_004C1717(); };
struct Field0044a203_4296_unsigned { char prefix[4296]; unsigned value; };
struct Field0044a203_277_unsigned { char prefix[277]; unsigned value; };
struct Field0044a203_4597_unsigned { char prefix[4597]; unsigned value; };
struct Field0044a203_4605_unsignedchar { char prefix[4605]; unsigned char value; };
struct Field0044a203_4611_unsigned { char prefix[4611]; unsigned value; };
extern "C" unsigned char global0044a203_0055B8DF;
extern "C" unsigned global0044a203_00533228;
extern "C" unsigned global0044a203_00533214;
extern "C" unsigned char global0044a203_0055BA89;
extern "C" unsigned fn0044a203_0041F08B(unsigned, unsigned);
struct RetailRecord0044a203 {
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
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual unsigned slot64();
    unsigned fn0044a203_004BD0C8();
    unsigned fn0044a203_00449AC9();
    unsigned fn0044a203_00434358();
    unsigned fn0044a203_00449D1D(unsigned);
    unsigned fn0044a203_00433F0C(unsigned, unsigned, unsigned);
    void operation0044a203Void();
};
void RetailRecord0044a203::operation0044a203Void()
{
    Frame44a203 frame;
    fn0044a203_004BD0C8();
    if (((Field0044a203_4296_unsigned*)(this))->value != 0) {
        ((Target0044a203_0041C01C*)(((Field0044a203_4296_unsigned*)(this))->value))->fn0044a203_0041C01C();
    }
    finishInlineOperation();
    if (global0044a203_0055B8DF == 3) {
        fn0044a203_00449AC9();
    }
    fn0044a203_00434358();
    slot64();
    finishInlineOperation();
    if (((unsigned char)(global0044a203_0055B8DF) & 1) != 0) {
        finishInlineOperation();
        if (((Field0044a203_277_unsigned*)(global0044a203_00533228))->value == 0) {
            ((Target0044a203_004C13A0*)(global0044a203_00533214))->fn0044a203_004C13A0(0);
        }
        frame.local4 = 1;
        for (; (int)frame.local4 < (int)12; ++frame.local4) {
            fn0044a203_00449D1D((frame.local4 & 1));
            if (frame.local4 == 3) {
                fn0044a203_00433F0C(96, 5, 2);
            }
            fn0044a203_0041F08B(500, 0);
        }
        block44a2f4: ;
        if (((Field0044a203_4597_unsigned*)(this))->value != 0) {
            fn0044a203_0041F08B(250, 0);
            goto block44a2f4;
        }
        ((Field0044a203_4605_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field0044a203_4605_unsignedchar*)(this))->value) | 4));
        ((Dispatch0044a203Slot42Args1*)(((Field0044a203_4611_unsigned*)(this))->value))->invoke(1);
        frame.local12 = ((Field0044a203_4611_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            ((Dispatch0044a203Slot39Args1*)(frame.local8))->invoke(1);
            finishInlineOperation();
        }
        ((Field0044a203_4611_unsigned*)(this))->value = 0;
        finishInlineOperation();
        if (((Field0044a203_277_unsigned*)(global0044a203_00533228))->value == 0) {
            ((Target0044a203_004C1717*)(global0044a203_00533214))->fn0044a203_004C1717();
        }
        global0044a203_0055BA89 = 1;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44c52c
static inline void finishInlineOperation() { return; }
struct Frame44c52c {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0044c52c_55b8df[];
struct Field0044c52c_20_unsigned { char prefix[20]; unsigned value; };
struct RetailRecord0044c52c {
    unsigned fn0044c52c_004144C1();
    void operation0044c52cVoid();
};
void RetailRecord0044c52c::operation0044c52cVoid()
{
    Frame44c52c frame;
    frame.local4 = (fn0044c52c_004144C1() & 65535);
    frame.local8 = ((Field0044c52c_20_unsigned*)(this))->value;
    ++((Field0044c52c_20_unsigned*)(this))->value;
    finishInlineOperation();
    finishInlineOperation();
    *(unsigned char*)&frame.local12 = (unsigned char)((((unsigned char*)data0044c52c_55b8df)[frame.local4] + *(unsigned char*)(frame.local8)));
    ((unsigned char*)data0044c52c_55b8df)[frame.local4] = (unsigned char)(*(unsigned char*)&frame.local12);
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x44c723
struct Frame44c723 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044c723_004F1A6C { unsigned fn0044c723_004F1A6C(unsigned); };
struct Target0044c723_004F19AC { unsigned fn0044c723_004F19AC(unsigned, unsigned); };
extern "C" unsigned global0044c723_005333A4;
struct RetailRecord0044c723 {
    unsigned fn0044c723_004144C1();
    unsigned fn0044c723_004146FA(unsigned);
    void operation0044c723Void();
};
void RetailRecord0044c723::operation0044c723Void()
{
    Frame44c723 frame;
    frame.local8 = (fn0044c723_004144C1() & 65535);
    frame.local4 = fn0044c723_004146FA(frame.local8);
    frame.local12 = ((int)(((Target0044c723_004F1A6C*)(global0044c723_005333A4))->fn0044c723_004F1A6C(frame.local4)) / 2);
    ((Target0044c723_004F19AC*)(global0044c723_005333A4))->fn0044c723_004F19AC(frame.local4, frame.local12);
}

#endif

#if RETAIL_ROUTINE == 0x44c7cf
static inline void finishInlineOperation() { return; }
struct Frame44c7cf {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0044c7cf_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned char global0044c7cf_00557BE8;
extern "C" unsigned char global0044c7cf_00557C78;
extern "C" unsigned fn0044c7cf_00415417();
struct RetailRecord0044c7cf {
    void operation0044c7cfVoid();
};
void RetailRecord0044c7cf::operation0044c7cfVoid()
{
    Frame44c7cf frame;
    frame.local8 = ((Field0044c7cf_20_unsigned*)(this))->value;
    ++((Field0044c7cf_20_unsigned*)(this))->value;
    finishInlineOperation();
    global0044c7cf_00557BE8 = (unsigned char)((*(unsigned char*)(frame.local8) - 1));
    frame.local12 = ((Field0044c7cf_20_unsigned*)(this))->value;
    ++((Field0044c7cf_20_unsigned*)(this))->value;
    *(unsigned char*)&frame.local4 = (unsigned char)(*(unsigned char*)(frame.local12));
    finishInlineOperation();
    global0044c7cf_00557C78 = (unsigned char)((unsigned)&(*(unsigned*)(*(unsigned char*)&frame.local4 + ((global0044c7cf_00557BE8 * 5)) * 2)));
    fn0044c7cf_00415417();
}

#endif

#if RETAIL_ROUTINE == 0x44cf69
static inline void finishInlineOperation() { return; }
struct Frame44cf69 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044cf69_004F1C2E { unsigned fn0044cf69_004F1C2E(unsigned); };
struct Field0044cf69_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044cf69_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned global0044cf69_005333A4;
struct RetailRecord0044cf69 {
    unsigned fn0044cf69_004147A7(unsigned);
    unsigned fn0044cf69_004144C1();
    void operation0044cf69Void();
};
void RetailRecord0044cf69::operation0044cf69Void()
{
    Frame44cf69 frame;
    frame.local12 = ((Field0044cf69_20_unsigned*)(this))->value;
    ++((Field0044cf69_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local8 = fn0044cf69_004147A7(*(unsigned char*)(frame.local12));
    frame.local4 = (fn0044cf69_004144C1() & 65535);
    if (((Target0044cf69_004F1C2E*)(global0044cf69_005333A4))->fn0044cf69_004F1C2E(frame.local8) == frame.local4) {
        ((Field0044cf69_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044cf69_20_unsigned*)(this))->value) + ((Field0044cf69_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044cf69_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44d334
static inline void finishInlineOperation() { return; }
struct Frame44d334 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0044d334_55bcff[];
struct Field0044d334_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044d334_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0044d334 {
    unsigned fn0044d334_004144C1();
    void operation0044d334Void();
};
void RetailRecord0044d334::operation0044d334Void()
{
    Frame44d334 frame;
    frame.local8 = (fn0044d334_004144C1() & 65535);
    finishInlineOperation();
    *(unsigned char*)&frame.local4 = (unsigned char)(((unsigned char)(((unsigned char*)data0044d334_55bcff)[frame.local8]) & 251));
    frame.local12 = ((Field0044d334_20_unsigned*)(this))->value;
    ++((Field0044d334_20_unsigned*)(this))->value;
    finishInlineOperation();
    if (*(unsigned char*)(frame.local12) == *(unsigned char*)&frame.local4) {
        ((Field0044d334_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044d334_20_unsigned*)(this))->value) + ((Field0044d334_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044d334_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44d631
static inline void finishInlineOperation() { return; }
struct Frame44d631 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044d631_004ED208 { unsigned fn0044d631_004ED208(unsigned, unsigned); };
struct Field0044d631_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044d631_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned global0044d631_005333A4;
struct RetailRecord0044d631 {
    unsigned fn0044d631_004144C1();
    unsigned fn0044d631_004146FA(unsigned);
    unsigned fn0044d631_00414493();
    void operation0044d631Void();
};
void RetailRecord0044d631::operation0044d631Void()
{
    Frame44d631 frame;
    frame.local12 = fn0044d631_004146FA((fn0044d631_004144C1() & 65535));
    if (frame.local12 == 0xffffffffu) {
        ((Field0044d631_20_unsigned*)(this))->value += 4;
        finishInlineOperation();
        return;
    }
    *(unsigned short*)&frame.local16 = (unsigned short)(fn0044d631_00414493());
    ((Target0044d631_004ED208*)(global0044d631_005333A4))->fn0044d631_004ED208(frame.local12, (unsigned)&(frame.local8));
    if ((int)(short)(*(unsigned short*)&frame.local4) > (int)(short)(*(unsigned short*)&frame.local16)) {
        ((Field0044d631_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044d631_20_unsigned*)(this))->value) + ((Field0044d631_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044d631_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44dc64
struct Frame44dc64 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0044dc64_55b718[];
struct Target0044dc64_0048BD49 { unsigned fn0044dc64_0048BD49(); };
struct Target0044dc64_0042C567 { unsigned fn0044dc64_0042C567(); };
struct Target0044dc64_0042AC84 { unsigned fn0044dc64_0042AC84(unsigned, unsigned); };
struct Target0044dc64_00471CF6 { unsigned fn0044dc64_00471CF6(unsigned); };
struct Dispatch0044dc64Slot41Args0 {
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
    virtual unsigned invoke();
};
struct Target0044dc64_0042D453 { unsigned fn0044dc64_0042D453(); };
struct Field0044dc64_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044dc64_24_unsigned { char prefix[24]; unsigned value; };
struct Field0044dc64_176_unsigned { char prefix[176]; unsigned value; };
struct Field0044dc64_34_unsignedchar { char prefix[34]; unsigned char value; };
struct Field0044dc64_28_unsigned { char prefix[28]; unsigned value; };
struct Field0044dc64_33_unsignedchar { char prefix[33]; unsigned char value; };
struct Field0044dc64_172_unsigned { char prefix[172]; unsigned value; };
struct Field0044dc64_32_unsignedchar { char prefix[32]; unsigned char value; };
struct Field0044dc64_1_unsignedchar { char prefix[1]; unsigned char value; };
extern "C" unsigned global0044dc64_00533220;
struct RetailRecord0044dc64 {
    unsigned fn0044dc64_0041445F();
    void operation0044dc64Void(unsigned arg1);
};
void RetailRecord0044dc64::operation0044dc64Void(unsigned arg1)
{
    Frame44dc64 frame;
    ((Target0044dc64_0048BD49*)((unsigned)data0044dc64_55b718))->fn0044dc64_0048BD49();
    ((Field0044dc64_24_unsigned*)(this))->value = ((Field0044dc64_20_unsigned*)(this))->value;
    --((Field0044dc64_24_unsigned*)(this))->value;
    ((Target0044dc64_0042C567*)(((Field0044dc64_176_unsigned*)(global0044dc64_00533220))->value))->fn0044dc64_0042C567();
    ((Field0044dc64_34_unsignedchar*)(this))->value = 0;
    frame.local8 = 0;
    for (; (int)frame.local8 < (int)arg1; ++frame.local8) {
        frame.local12 = fn0044dc64_0041445F();
        frame.local4 = 0;
        if (*(unsigned char*)(frame.local12) != 0) {
            if (*(unsigned char*)(frame.local12) == 94) {
                ++frame.local12;
                frame.local4 = (*(unsigned char*)(frame.local12) - 48);
                frame.local12 += 2;
            }
        }
        ((Target0044dc64_0042AC84*)(((Field0044dc64_176_unsigned*)(global0044dc64_00533220))->value))->fn0044dc64_0042AC84(frame.local12, frame.local4);
    }
    ((Field0044dc64_28_unsigned*)(this))->value = ((Field0044dc64_20_unsigned*)(this))->value;
    if (((Field0044dc64_33_unsignedchar*)(this))->value != 0) {
        ((Target0044dc64_00471CF6*)(((Field0044dc64_172_unsigned*)(global0044dc64_00533220))->value))->fn0044dc64_00471CF6(1);
        ((Dispatch0044dc64Slot41Args0*)(((Field0044dc64_172_unsigned*)(global0044dc64_00533220))->value))->invoke();
    } else {
        ((Target0044dc64_0042D453*)(((Field0044dc64_176_unsigned*)(global0044dc64_00533220))->value))->fn0044dc64_0042D453();
    }
    ((Field0044dc64_32_unsignedchar*)(this))->value = 0;
    ((Field0044dc64_1_unsignedchar*)(this))->value = 1;
    *(unsigned char*)(this) = 0;
}

#endif

#if RETAIL_ROUTINE == 0x44e2aa
static inline void finishInlineOperation() { return; }
struct Frame44e2aa {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0044e2aa_532190[];
struct Target0044e2aa_004EB67D { unsigned fn0044e2aa_004EB67D(unsigned); };
struct Field0044e2aa_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044e2aa_005333A8;
struct RetailRecord0044e2aa {
    unsigned fn0044e2aa_00414804(unsigned);
    void operation0044e2aaVoid();
};
void RetailRecord0044e2aa::operation0044e2aaVoid()
{
    Frame44e2aa frame;
    frame.local12 = ((Field0044e2aa_20_unsigned*)(this))->value;
    ++((Field0044e2aa_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local4 = fn0044e2aa_00414804(*(unsigned char*)(frame.local12));
    frame.local8 = 0;
    for (; (int)frame.local8 < (int)10; ++frame.local8) {
        if (((unsigned*)data0044e2aa_532190)[frame.local8] == frame.local4) {
            ((Target0044e2aa_004EB67D*)(global0044e2aa_005333A8))->fn0044e2aa_004EB67D(frame.local8);
            ((unsigned*)data0044e2aa_532190)[frame.local8] = 0xffffffffu;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x44e335
static inline void finishInlineOperation() { return; }
struct Frame44e335 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044e335_004F1E96 { unsigned fn0044e335_004F1E96(unsigned, unsigned); };
struct Target0044e335_004F2011 { unsigned fn0044e335_004F2011(unsigned); };
struct Field0044e335_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044e335_005333A4;
struct RetailRecord0044e335 {
    unsigned fn0044e335_004147A7(unsigned);
    void operation0044e335Void();
};
void RetailRecord0044e335::operation0044e335Void()
{
    Frame44e335 frame;
    frame.local12 = ((Field0044e335_20_unsigned*)(this))->value;
    ++((Field0044e335_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local4 = fn0044e335_004147A7(*(unsigned char*)(frame.local12));
    frame.local16 = ((Field0044e335_20_unsigned*)(this))->value;
    ++((Field0044e335_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local8 = *(unsigned char*)(frame.local16);
    ((Target0044e335_004F1E96*)(global0044e335_005333A4))->fn0044e335_004F1E96(frame.local4, frame.local8);
    ((Target0044e335_004F2011*)(global0044e335_005333A4))->fn0044e335_004F2011(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x44e8e1
static inline void finishInlineOperation() { return; }
struct Frame44e8e1 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044e8e1_004F2162 { unsigned fn0044e8e1_004F2162(unsigned, unsigned); };
struct Field0044e8e1_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044e8e1_005333A4;
struct RetailRecord0044e8e1 {
    void operation0044e8e1Void();
};
void RetailRecord0044e8e1::operation0044e8e1Void()
{
    Frame44e8e1 frame;
    frame.local12 = ((Field0044e8e1_20_unsigned*)(this))->value;
    ++((Field0044e8e1_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local4 = *(unsigned char*)(frame.local12);
    frame.local16 = ((Field0044e8e1_20_unsigned*)(this))->value;
    ++((Field0044e8e1_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local8 = *(unsigned char*)(frame.local16);
    ((Target0044e8e1_004F2162*)(global0044e8e1_005333A4))->fn0044e8e1_004F2162(frame.local4, frame.local8);
}

#endif

#if RETAIL_ROUTINE == 0x44f873
static inline void finishInlineOperation() { return; }
struct Frame44f873 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0044f873_55b8df[];
struct Field0044f873_20_unsigned { char prefix[20]; unsigned value; };
struct RetailRecord0044f873 {
    unsigned fn0044f873_004144C1();
    void operation0044f873Void();
};
void RetailRecord0044f873::operation0044f873Void()
{
    Frame44f873 frame;
    frame.local4 = (fn0044f873_004144C1() & 65535);
    frame.local8 = ((Field0044f873_20_unsigned*)(this))->value;
    ++((Field0044f873_20_unsigned*)(this))->value;
    finishInlineOperation();
    finishInlineOperation();
    *(unsigned char*)&frame.local12 = (unsigned char)(((unsigned char)(((unsigned char*)data0044f873_55b8df)[frame.local4]) | *(unsigned char*)(frame.local8)));
    ((unsigned char*)data0044f873_55b8df)[frame.local4] = (unsigned char)(*(unsigned char*)&frame.local12);
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x450652
static inline void finishInlineOperation() { return; }
struct Frame450652 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00450652_00466427 { unsigned fn00450652_00466427(unsigned, unsigned, unsigned); };
struct Field00450652_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global00450652_00533224;
struct RetailRecord00450652 {
    void operation00450652Void();
};
void RetailRecord00450652::operation00450652Void()
{
    Frame450652 frame;
    frame.local12 = ((Field00450652_20_unsigned*)(this))->value;
    ++((Field00450652_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local8 = *(unsigned char*)(frame.local12);
    frame.local16 = ((Field00450652_20_unsigned*)(this))->value;
    ++((Field00450652_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local4 = *(unsigned char*)(frame.local16);
    frame.local20 = ((Field00450652_20_unsigned*)(this))->value;
    ++((Field00450652_20_unsigned*)(this))->value;
    finishInlineOperation();
    ((Target00450652_00466427*)(global00450652_00533224))->fn00450652_00466427(frame.local8, frame.local4, *(unsigned char*)(frame.local20));
}

#endif

#if RETAIL_ROUTINE == 0x450d1f
static inline void finishInlineOperation() { return; }
struct Frame450d1f {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data00450d1f_55cb19[];
struct Field00450d1f_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned char global00450d1f_0055D719;
struct RetailRecord00450d1f {
    void operation00450d1fVoid();
};
void RetailRecord00450d1f::operation00450d1fVoid()
{
    Frame450d1f frame;
    frame.local12 = ((Field00450d1f_20_unsigned*)(this))->value;
    ++((Field00450d1f_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local4 = *(unsigned char*)(frame.local12);
    finishInlineOperation();
    if (((unsigned char)(((unsigned char*)data00450d1f_55cb19)[frame.local4]) & 2) == 0) {
        frame.local8 = ((Field00450d1f_20_unsigned*)(this))->value;
        ((Field00450d1f_20_unsigned*)(this))->value += 1;
        finishInlineOperation();
        *(unsigned char*)&frame.local16 = (unsigned char)(*(unsigned char*)(frame.local8));
        ((unsigned char*)data00450d1f_55cb19)[frame.local4] = (unsigned char)(*(unsigned char*)&frame.local16);
        global00450d1f_0055D719 = 1;
        finishInlineOperation();
    } else {
        ++((Field00450d1f_20_unsigned*)(this))->value;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x450db1
static inline void finishInlineOperation() { return; }
struct Frame450db1 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data00450db1_55c713[];
struct Field00450db1_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned char global00450db1_0055D719;
struct RetailRecord00450db1 {
    void operation00450db1Void();
};
void RetailRecord00450db1::operation00450db1Void()
{
    Frame450db1 frame;
    frame.local12 = ((Field00450db1_20_unsigned*)(this))->value;
    ++((Field00450db1_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local8 = *(unsigned char*)(frame.local12);
    frame.local16 = ((Field00450db1_20_unsigned*)(this))->value;
    ++((Field00450db1_20_unsigned*)(this))->value;
    *(unsigned char*)&frame.local4 = (unsigned char)(*(unsigned char*)(frame.local16));
    finishInlineOperation();
    if (((unsigned char*)data00450db1_55c713)[frame.local8] != 2) {
        ((unsigned char*)data00450db1_55c713)[frame.local8] = (unsigned char)(*(unsigned char*)&frame.local4);
    }
    global00450db1_0055D719 = 1;
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x4513a3
static inline void finishInlineOperation() { return; }
struct Frame4513a3 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data004513a3_55b827[];
extern "C" unsigned char data004513a3_55b867[];
extern "C" unsigned char data004513a3_55b8a7[];
struct Field004513a3_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global004513a3_0055D71A;
struct RetailRecord004513a3 {
    unsigned fn004513a3_004144C1();
    void operation004513a3Void();
};
void RetailRecord004513a3::operation004513a3Void()
{
    Frame4513a3 frame;
    frame.local12 = ((Field004513a3_20_unsigned*)(this))->value;
    ++((Field004513a3_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local8 = *(unsigned char*)(frame.local12);
    *(unsigned short*)&frame.local4 = (unsigned short)(fn004513a3_004144C1());
    ((unsigned short*)data004513a3_55b827)[frame.local8] = (unsigned short)(*(unsigned short*)&frame.local4);
    finishInlineOperation();
    ((unsigned short*)data004513a3_55b867)[frame.local8] = (unsigned short)(((unsigned short*)data004513a3_55b827)[frame.local8]);
    ((unsigned char*)data004513a3_55b8a7)[frame.local8] = 1;
    ++global004513a3_0055D71A;
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x45e5ef
struct Frame45e5ef {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0045e5ef_533bc0[];
extern "C" unsigned global0045e5ef_00533BC0;
extern "C" unsigned fn0045e5ef_004242BB(unsigned);
extern "C" void operation0045e5efVoid()
{
    Frame45e5ef frame;
    frame.local4 = global0045e5ef_00533BC0;
    for (; (int)frame.local4 > (int)0; --frame.local4) {
        if (*(unsigned*)(*(unsigned*)(data0045e5ef_533bc0 + (frame.local4) * 8)) != 0) {
            frame.local8 = *(unsigned*)(*(unsigned*)(data0045e5ef_533bc0 + (frame.local4) * 8));
            frame.local12 = frame.local8;
            fn0045e5ef_004242BB(frame.local12);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x460c1d
struct Frame460c1d {
    unsigned local100;
    unsigned local96;
    unsigned local92;
    unsigned local88;
    unsigned local84;
    unsigned local80;
    unsigned char tail[76];
};
extern "C" unsigned char data00460c1d_533cec[];
extern "C" __declspec(dllimport) unsigned __stdcall import00460c1d_RegOpenKeyExA(unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned char data00460c1d_533d04[];
extern "C" __declspec(dllimport) unsigned __stdcall import00460c1d_RegQueryValueExA(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned char data00460c1d_533d18[];
extern "C" unsigned char data00460c1d_4612ee[];
extern "C" __declspec(dllimport) unsigned __stdcall import00460c1d_DialogBoxParamA(unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned global00460c1d_00533C70;
extern "C" unsigned global00460c1d_0055A078;
extern "C" unsigned global00460c1d_0055A068;
extern "C" unsigned global00460c1d_00558FF8;
extern "C" unsigned fn00460c1d_0050F1E0(unsigned);
extern "C" unsigned operation00460c1dResult(unsigned arg1)
{
    Frame460c1d frame;
    if (global00460c1d_00533C70 != 0) {
        return (unsigned)(1);
    }
    frame.local84 = import00460c1d_RegOpenKeyExA(0x80000001u, (unsigned)data00460c1d_533cec, 0, 131097, (unsigned)&(frame.local88));
    if (frame.local84 == 0) {
        frame.local92 = 80;
        frame.local96 = 1;
        frame.local84 = import00460c1d_RegQueryValueExA(frame.local88, (unsigned)data00460c1d_533d04, 0, (unsigned)&(frame.local96), (unsigned)&(frame.local80), (unsigned)&(frame.local92));
        if (frame.local84 == 0) {
            if (*(unsigned char*)&frame.local80 == 49) {
                frame.local92 = 80;
                frame.local84 = import00460c1d_RegQueryValueExA(frame.local88, (unsigned)data00460c1d_533d18, 0, (unsigned)&(frame.local96), (unsigned)&(frame.local80), (unsigned)&(frame.local92));
                if (frame.local84 == 0) {
                    global00460c1d_0055A078 = ((int)(fn00460c1d_0050F1E0((unsigned)&(frame.local80))) / (int)(60));
                    if (global00460c1d_0055A078 < global00460c1d_0055A068) {
                        frame.local100 = import00460c1d_DialogBoxParamA(global00460c1d_00558FF8, 1042, arg1, (unsigned)data00460c1d_4612ee, 0);
                        if (frame.local100 == 2) {
                            return (unsigned)(0);
                        }
                    }
                }
            }
        }
    }
    return (unsigned)(1);
}

#endif

#if RETAIL_ROUTINE == 0x46c2cc
static inline void finishInlineOperation() { return; }
struct Frame46c2cc {
    unsigned local84;
    unsigned local80;
    unsigned char tail[76];
};
extern "C" unsigned char data0046c2cc_5342ac[];
extern "C" unsigned char data0046c2cc_55cb19[];
struct Target0046c2cc_004D35AA { unsigned fn0046c2cc_004D35AA(unsigned, unsigned, unsigned); };
struct Target0046c2cc_004BAA41 { unsigned fn0046c2cc_004BAA41(unsigned, unsigned, unsigned); };
struct Field0046c2cc_274_unsigned { char prefix[274]; unsigned value; };
struct Field0046c2cc_270_unsigned { char prefix[270]; unsigned value; };
struct Field0046c2cc_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global0046c2cc_0053321C;
extern "C" unsigned global0046c2cc_00533214;
extern "C" unsigned char global0046c2cc_0055D719;
struct RetailRecord0046c2cc {
    unsigned fn0046c2cc_0046C10E();
    void operation0046c2ccVoid();
};
void RetailRecord0046c2cc::operation0046c2ccVoid()
{
    Frame46c2cc frame;
    fn0046c2cc_0046C10E();
    if (((Field0046c2cc_270_unsigned*)(this))->value == ((Field0046c2cc_274_unsigned*)(this))->value) {
        return;
    }
    ((Target0046c2cc_004D35AA*)(global0046c2cc_0053321C))->fn0046c2cc_004D35AA(63, (unsigned)&(frame.local80), 80);
    finishInlineOperation();
    if (((Target0046c2cc_004BAA41*)(((Field0046c2cc_4_unsigned*)(global0046c2cc_00533214))->value))->fn0046c2cc_004BAA41((unsigned)&(frame.local80), (unsigned)data0046c2cc_5342ac, 4) == 6) {
        frame.local84 = 0;
        for (; (int)frame.local84 < (int)25; ++frame.local84) {
            finishInlineOperation();
            if (((unsigned char)(((unsigned char*)data0046c2cc_55cb19)[frame.local84]) & 4) != 0) {
                ((unsigned char*)data0046c2cc_55cb19)[frame.local84] = 2;
                global0046c2cc_0055D719 = 1;
                finishInlineOperation();
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x46c55a
static inline void finishInlineOperation() { return; }
struct Frame46c55a {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0046c55a_55cb19[];
extern "C" unsigned char data0046c55a_534280[];
extern "C" unsigned char data0046c55a_534281[];
struct Target0046c55a_00466114 { unsigned fn0046c55a_00466114(unsigned, unsigned, unsigned); };
extern "C" unsigned global0046c55a_00534294;
extern "C" unsigned char global0046c55a_0055D719;
extern "C" unsigned global0046c55a_00533224;
struct RetailRecord0046c55a {
    unsigned fn0046c55a_004BC080(unsigned);
    void operation0046c55aVoid();
};
void RetailRecord0046c55a::operation0046c55aVoid()
{
    Frame46c55a frame;
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)25; ++frame.local4) {
        frame.local12 = global0046c55a_00534294;
        ++global0046c55a_00534294;
        if ((int)global0046c55a_00534294 >= (int)25) {
            global0046c55a_00534294 = 0;
        }
        finishInlineOperation();
        if (((unsigned char)(((unsigned char*)data0046c55a_55cb19)[frame.local12]) & 1) != 0) {
            ((unsigned char*)data0046c55a_55cb19)[frame.local12] = 5;
            global0046c55a_0055D719 = 1;
            finishInlineOperation();
            frame.local8 = (signed char)(*(unsigned char*)(data0046c55a_534280 + (frame.local12) * 2));
            if ((int)frame.local8 < (int)0) {
                continue;
            }
            ((Target0046c55a_00466114*)(global0046c55a_00533224))->fn0046c55a_00466114(frame.local8, *(unsigned char*)(data0046c55a_534281 + (frame.local12) * 2), 1);
            fn0046c55a_004BC080(0);
            break;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x46d425
static inline void finishInlineOperation() { return; }
struct Frame46d425 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0046d425Slot0Args1 {

    virtual unsigned invoke(unsigned);
};
struct Target0046d425_00498C5D { unsigned fn0046d425_00498C5D(unsigned); };
struct Field0046d425_31_unsigned { char prefix[31]; unsigned value; };
struct Field0046d425_35_unsigned { char prefix[35]; unsigned value; };
struct Field0046d425_47_unsigned { char prefix[47]; unsigned value; };
struct Field0046d425_51_unsignedchar { char prefix[51]; unsigned char value; };
extern "C" unsigned global0046d425_00533210;
extern "C" unsigned fn0046d425_004242BB(unsigned);
struct RetailRecord0046d425 {
    void operation0046d425Void();
};
void RetailRecord0046d425::operation0046d425Void()
{
    Frame46d425 frame;
    if (((Field0046d425_31_unsigned*)(this))->value != 0) {
        frame.local4 = ((Field0046d425_31_unsigned*)(this))->value;
        frame.local16 = frame.local4;
        fn0046d425_004242BB(frame.local16);
    }
    if (((Field0046d425_35_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field0046d425_35_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            ((Dispatch0046d425Slot0Args1*)(frame.local8))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0046d425_47_unsigned*)(this))->value != 0) {
        ((Target0046d425_00498C5D*)(global0046d425_00533210))->fn0046d425_00498C5D(((Field0046d425_47_unsigned*)(this))->value);
    }
    ((Field0046d425_47_unsigned*)(this))->value = 0;
    *(unsigned char*)(this) = 0;
    ((Field0046d425_35_unsigned*)(this))->value = 0;
    ((Field0046d425_31_unsigned*)(this))->value = 0;
    ((Field0046d425_51_unsignedchar*)(this))->value = 0;
}

#endif

#if RETAIL_ROUTINE == 0x46e0aa
static inline void finishInlineOperation() { return; }
struct Frame46e0aa {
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
struct Dispatch0046e0aaSlot2Args0 {
    virtual void reserved0();
    virtual void reserved1();
    virtual unsigned invoke();
};
struct Field0046e0aa_1_unsignedchar { char prefix[1]; unsigned char value; };
struct Field0046e0aa_35_unsigned { char prefix[35]; unsigned value; };
struct Field0046e0aa_10_unsignedshort { char prefix[10]; unsigned short value; };
struct Field0046e0aa_136_unsigned { char prefix[136]; unsigned value; };
struct Field0046e0aa_156_unsigned { char prefix[156]; unsigned value; };
struct Field0046e0aa_7_unsigned { char prefix[7]; unsigned value; };
struct Field0046e0aa_3_unsigned { char prefix[3]; unsigned value; };
struct Field0046e0aa_144_unsigned { char prefix[144]; unsigned value; };
struct Field0046e0aa_148_unsigned { char prefix[148]; unsigned value; };
struct Field0046e0aa_39_unsigned { char prefix[39]; unsigned value; };
struct RetailRecord0046e0aa {
    unsigned operation0046e0aaResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0046e0aa::operation0046e0aaResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame46e0aa frame;
    if (*(unsigned char*)(this) != 0) {
        if (((Field0046e0aa_1_unsignedchar*)(this))->value != 0) {
            if (arg1 != 0) {
                finishInlineOperation();
                finishInlineOperation();
                if ((int)((Field0046e0aa_10_unsignedshort*)(((Field0046e0aa_35_unsigned*)(this))->value))->value > (int)((Field0046e0aa_136_unsigned*)(((Field0046e0aa_35_unsigned*)(this))->value))->value) {
                    frame.local4 = ((Field0046e0aa_35_unsigned*)(this))->value;
                    ((Field0046e0aa_156_unsigned*)(frame.local4))->value = arg1;
                    finishInlineOperation();
                    frame.local16 = (((Field0046e0aa_7_unsigned*)(this))->value + arg3);
                    frame.local20 = (((Field0046e0aa_3_unsigned*)(this))->value + arg2);
                    frame.local24 = ((Field0046e0aa_35_unsigned*)(this))->value;
                    ((Field0046e0aa_144_unsigned*)(frame.local24))->value = frame.local20;
                    ((Field0046e0aa_148_unsigned*)(frame.local24))->value = frame.local16;
                    finishInlineOperation();
                    ((Dispatch0046e0aaSlot2Args0*)(((Field0046e0aa_35_unsigned*)(this))->value))->invoke();
                    frame.local8 = ((Field0046e0aa_39_unsigned*)(this))->value;
                    frame.local12 = ((Field0046e0aa_35_unsigned*)(this))->value;
                    ((Field0046e0aa_156_unsigned*)(frame.local12))->value = frame.local8;
                    finishInlineOperation();
                    frame.local28 = ((Field0046e0aa_7_unsigned*)(this))->value;
                    frame.local32 = ((Field0046e0aa_3_unsigned*)(this))->value;
                    frame.local36 = ((Field0046e0aa_35_unsigned*)(this))->value;
                    ((Field0046e0aa_144_unsigned*)(frame.local36))->value = frame.local32;
                    ((Field0046e0aa_148_unsigned*)(frame.local36))->value = frame.local28;
                    finishInlineOperation();
                    return (unsigned)(1);
                }
            }
        }
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x46eb89
struct Frame46eb89 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0046eb89_1348_unsigned { char prefix[1348]; unsigned value; };
struct Field0046eb89_4639_unsignedchar { char prefix[4639]; unsigned char value; };
struct Field0046eb89_24_unsigned { char prefix[24]; unsigned value; };
struct Field0046eb89_28_unsigned { char prefix[28]; unsigned value; };
struct RetailRecord0046eb89 {
    unsigned fn0046eb89_0043208F(unsigned, unsigned);
    unsigned fn0046eb89_0046E849();
    unsigned fn0046eb89_00433BF2(unsigned, unsigned, unsigned);
    unsigned fn0046eb89_00432D4C(unsigned, unsigned);
    void operation0046eb89Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0046eb89::operation0046eb89Void(unsigned arg1, unsigned arg2)
{
    Frame46eb89 frame;
    frame.local4 = ((Field0046eb89_1348_unsigned*)(this))->value;
    fn0046eb89_0043208F(arg1, arg2);
    if (frame.local4 != 0) {
        if (((Field0046eb89_4639_unsignedchar*)(this))->value != 0) {
            if (fn0046eb89_0046E849() != 0) {
                fn0046eb89_00433BF2(frame.local4, (unsigned)&(frame.local8), (unsigned)&(frame.local12));
                if (((Field0046eb89_24_unsigned*)(frame.local4))->value == frame.local8) {
                    if (((Field0046eb89_28_unsigned*)(frame.local4))->value == frame.local12) {
                        fn0046eb89_00432D4C(0, 0);
                    }
                }
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x47065f
static inline void finishInlineOperation() { return; }
struct Frame47065f {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0047065f_534328[];
struct Field0047065f_6683_unsigned { char prefix[6683]; unsigned value; };
struct Field0047065f_4606_unsignedchar { char prefix[4606]; unsigned char value; };
struct Field0047065f_6687_unsigned { char prefix[6687]; unsigned value; };
extern "C" unsigned char global0047065f_0055B8DF;
extern "C" unsigned char global0047065f_0055BA80;
struct RetailRecord0047065f {
    unsigned fn0047065f_004323C1(unsigned);
    unsigned fn0047065f_00433F0C(unsigned, unsigned, unsigned);
    unsigned fn0047065f_004BC080(unsigned);
    void operation0047065fVoid(unsigned arg1);
};
void RetailRecord0047065f::operation0047065fVoid(unsigned arg1)
{
    Frame47065f frame;
    fn0047065f_004323C1(arg1);
    finishInlineOperation();
    if (((unsigned char)(global0047065f_0055B8DF) & 1) != 0) {
        return;
    }
    if (arg1 == 0) {
        --((Field0047065f_6683_unsigned*)(this))->value;
        if ((int)((Field0047065f_6683_unsigned*)(this))->value > (int)0) {
            if (((Field0047065f_4606_unsignedchar*)(this))->value == 0) {
                if ((int)((Field0047065f_6687_unsigned*)(this))->value >= (int)0) {
                    fn0047065f_00433F0C(62, ((Field0047065f_6687_unsigned*)(this))->value, 0);
                    ((Field0047065f_4606_unsignedchar*)(this))->value = 2;
                    ((Field0047065f_6687_unsigned*)(this))->value = 0xffffffffu;
                }
            }
        } else {
            ((Field0047065f_6683_unsigned*)(this))->value = 545;
            finishInlineOperation();
            frame.local8 = (global0047065f_0055BA80 + 1);
            global0047065f_0055BA80 = (unsigned char)(*(unsigned char*)&frame.local8);
            finishInlineOperation();
            if (frame.local8 == 10) {
                fn0047065f_004BC080(0);
            } else {
                frame.local4 = (unsigned)&(*(unsigned*)(data0047065f_534328 + (frame.local8) * 2));
                frame.local12 = (signed char)(*(unsigned char*)(frame.local4));
                ++frame.local4;
                if ((int)frame.local12 >= (int)0) {
                    fn0047065f_00433F0C(62, frame.local12, 0);
                    ((Field0047065f_4606_unsignedchar*)(this))->value = 2;
                }
                ((Field0047065f_6687_unsigned*)(this))->value = (signed char)(*(unsigned char*)(frame.local4));
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4720a7
static inline void finishInlineOperation() { return; }
struct Frame4720a7 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004720a7_308_unsigned { char prefix[308]; unsigned value; };
struct Indexed004720a7_324_unsigned { char prefix[324]; unsigned value[1]; };
struct Indexed004720a7_836_unsigned { char prefix[836]; unsigned value[1]; };
extern "C" unsigned fn004720a7_004242BB(unsigned);
struct RetailRecord004720a7 {
    unsigned fn004720a7_00405FE8(unsigned);
    unsigned fn004720a7_004BADF2();
    void operation004720a7Void(unsigned arg1);
};
void RetailRecord004720a7::operation004720a7Void(unsigned arg1)
{
    Frame4720a7 frame;
    finishInlineOperation();
    fn004720a7_00405FE8(arg1);
    fn004720a7_004BADF2();
    frame.local4 = 0;
    for (; (int)((Field004720a7_308_unsigned*)(this))->value > (int)frame.local4; ++frame.local4) {
        if (((Indexed004720a7_324_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local8 = ((Indexed004720a7_324_unsigned*)(this))->value[frame.local4];
            frame.local12 = frame.local8;
            fn004720a7_004242BB(frame.local12);
        }
        ((Indexed004720a7_324_unsigned*)(this))->value[frame.local4] = 0;
        ((Indexed004720a7_836_unsigned*)(this))->value[frame.local4] = 0xffffffffu;
    }
}

#endif

#if RETAIL_ROUTINE == 0x47284f
static inline void finishInlineOperation() { return; }
struct Frame47284f {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0047284f_00444FB1 { unsigned fn0047284f_00444FB1(unsigned, unsigned); };
struct Dispatch0047284fSlot52Args0 {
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
    virtual unsigned invoke();
};
struct Target0047284f_004663A4 { unsigned fn0047284f_004663A4(unsigned); };
struct Field0047284f_240_unsigned { char prefix[240]; unsigned value; };
struct Field0047284f_312_unsigned { char prefix[312]; unsigned value; };
struct Field0047284f_316_unsigned { char prefix[316]; unsigned value; };
struct Field0047284f_244_unsigned { char prefix[244]; unsigned value; };
struct Field0047284f_33_unsignedchar { char prefix[33]; unsigned char value; };
struct Field0047284f_176_unsigned { char prefix[176]; unsigned value; };
struct Indexed0047284f_248_unsigned { char prefix[248]; unsigned value[1]; };
struct Field0047284f_308_unsigned { char prefix[308]; unsigned value; };
struct Indexed0047284f_324_unsigned { char prefix[324]; unsigned value[1]; };
struct Indexed0047284f_836_unsigned { char prefix[836]; unsigned value[1]; };
struct Field0047284f_320_unsigned { char prefix[320]; unsigned value; };
struct Field0047284f_11_unsigned { char prefix[11]; unsigned value; };
struct Field0047284f_32_unsignedchar { char prefix[32]; unsigned char value; };
extern "C" unsigned global0047284f_00533234;
extern "C" unsigned global0047284f_00533220;
extern "C" unsigned global0047284f_00533224;
struct RetailRecord0047284f {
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
    virtual unsigned slot42(unsigned);
    virtual void slot43();
    virtual void slot44();
    virtual unsigned slot45();
    unsigned fn0047284f_00471CF6(unsigned);
    unsigned fn0047284f_004720A7(unsigned);
    void operation0047284fVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0047284f::operation0047284fVoid(unsigned arg1, unsigned arg2)
{
    Frame47284f frame;
    if (((Target0047284f_00444FB1*)(((Field0047284f_240_unsigned*)(this))->value))->fn0047284f_00444FB1(arg1, arg2) != 0) {
        if ((int)((Field0047284f_312_unsigned*)(this))->value > (int)1) {
            ++((Field0047284f_316_unsigned*)(this))->value;
            if ((int)((Field0047284f_312_unsigned*)(this))->value <= (int)((Field0047284f_316_unsigned*)(this))->value) {
                ((Field0047284f_316_unsigned*)(this))->value = 0;
            }
            finishInlineOperation();
            fn0047284f_00471CF6(0);
            slot45();
        }
    } else {
        if (((Target0047284f_00444FB1*)(((Field0047284f_244_unsigned*)(this))->value))->fn0047284f_00444FB1(arg1, arg2) != 0) {
            fn0047284f_004720A7(1);
            frame.local24 = global0047284f_00533234;
            ((Field0047284f_33_unsignedchar*)(frame.local24))->value = 0;
            finishInlineOperation();
            ((Dispatch0047284fSlot52Args0*)(((Field0047284f_176_unsigned*)(global0047284f_00533220))->value))->invoke();
        } else {
            frame.local4 = 0;
            for (; (int)frame.local4 < (int)14; ++frame.local4) {
                if (((Target0047284f_00444FB1*)(((Indexed0047284f_248_unsigned*)(this))->value[frame.local4]))->fn0047284f_00444FB1(arg1, arg2) != 0) {
                    frame.local8 = (((((Field0047284f_316_unsigned*)(this))->value * 3) << 2) + frame.local4);
                    if ((int)((Field0047284f_308_unsigned*)(this))->value > (int)frame.local8) {
                        if (((Indexed0047284f_324_unsigned*)(this))->value[frame.local8] != 0) {
                            ((Field0047284f_320_unsigned*)(this))->value = ((Indexed0047284f_836_unsigned*)(this))->value[frame.local8];
                            ((Target0047284f_004663A4*)(global0047284f_00533224))->fn0047284f_004663A4(((Field0047284f_320_unsigned*)(this))->value);
                            slot42(1);
                            finishInlineOperation();
                            frame.local12 = ((Field0047284f_320_unsigned*)(this))->value;
                            frame.local16 = global0047284f_00533234;
                            ((Field0047284f_11_unsigned*)(frame.local16))->value = frame.local12;
                            finishInlineOperation();
                            frame.local20 = global0047284f_00533234;
                            ((Field0047284f_32_unsignedchar*)(frame.local20))->value = 1;
                            finishInlineOperation();
                        }
                    }
                }
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x47c4a5
static inline void finishInlineOperation() { return; }
struct Frame47c4a5 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0047c4a5_0046D3BF { unsigned fn0047c4a5_0046D3BF(); };
struct Indexed0047c4a5_313_unsigned { char prefix[313]; unsigned value[1]; };
struct Indexed0047c4a5_281_unsigned { char prefix[281]; unsigned value[1]; };
struct Indexed0047c4a5_297_unsigned { char prefix[297]; unsigned value[1]; };
extern "C" unsigned fn0047c4a5_004242BB(unsigned);
struct RetailRecord0047c4a5 {
    void operation0047c4a5Void();
};
void RetailRecord0047c4a5::operation0047c4a5Void()
{
    Frame47c4a5 frame;
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)4; ++frame.local4) {
        if (((Indexed0047c4a5_313_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local12 = ((Indexed0047c4a5_313_unsigned*)(this))->value[frame.local4];
            frame.local8 = frame.local12;
            if (frame.local8 != 0) {
                ((Target0047c4a5_0046D3BF*)(frame.local8))->fn0047c4a5_0046D3BF();
                fn0047c4a5_004242BB(frame.local8);
                finishInlineOperation();
                finishInlineOperation();
            }
        }
        ((Indexed0047c4a5_313_unsigned*)(this))->value[frame.local4] = 0;
        ((Indexed0047c4a5_281_unsigned*)(this))->value[frame.local4] = 0;
        ((Indexed0047c4a5_297_unsigned*)(this))->value[frame.local4] = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x47ef94
static inline void finishInlineOperation() { return; }
struct Frame47ef94 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0047ef94_004C13A0 { unsigned fn0047ef94_004C13A0(unsigned); };
struct Dispatch0047ef94Slot10Args4 {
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
struct Target0047ef94_004C1717 { unsigned fn0047ef94_004C1717(); };
struct Field0047ef94_4_unsigned { char prefix[4]; unsigned value; };
struct Field0047ef94_144_unsigned { char prefix[144]; unsigned value; };
extern "C" unsigned global0047ef94_00533214;
extern "C" unsigned global0047ef94_0055B304;
extern "C" void operation0047ef94Void()
{
    Frame47ef94 frame;
    finishInlineOperation();
    frame.local4 = ((Target0047ef94_004C13A0*)(global0047ef94_00533214))->fn0047ef94_004C13A0(((Field0047ef94_4_unsigned*)(global0047ef94_00533214))->value);
    ((Dispatch0047ef94Slot10Args4*)(frame.local4))->invoke((unsigned)&(frame.local8), 255, 0, 255);
    frame.local12 = ((Field0047ef94_144_unsigned*)(frame.local4))->value;
    finishInlineOperation();
    global0047ef94_0055B304 = frame.local12;
    ((Target0047ef94_004C1717*)(global0047ef94_00533214))->fn0047ef94_004C1717();
}

#endif

#if RETAIL_ROUTINE == 0x48695d
static inline void finishInlineOperation() { return; }
struct Frame48695d {
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0048695d_0049DCD0 { unsigned fn0048695d_0049DCD0(unsigned); };
struct Dispatch0048695dSlot1Args3 {
    virtual void reserved0();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Target0048695d_004874D0 { unsigned fn0048695d_004874D0(unsigned, unsigned, unsigned, unsigned); };
struct Dispatch0048695dSlot4Args3 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Field0048695d_156_unsigned { char prefix[156]; unsigned value; };
struct Field0048695d_152_unsigned { char prefix[152]; unsigned value; };
struct Field0048695d_148_unsigned { char prefix[148]; unsigned value; };
struct Field0048695d_144_unsigned { char prefix[144]; unsigned value; };
struct Field0048695d_14_unsignedshort { char prefix[14]; unsigned short value; };
struct Field0048695d_12_unsignedshort { char prefix[12]; unsigned short value; };
struct RetailRecord0048695d {
    void operation0048695dVoid(unsigned arg1);
};
void RetailRecord0048695d::operation0048695dVoid(unsigned arg1)
{
    Frame48695d frame;
    finishInlineOperation();
    frame.local12 = ((Field0048695d_152_unsigned*)(((Field0048695d_156_unsigned*)(this))->value))->value;
    ((Target0048695d_0049DCD0*)(((Field0048695d_156_unsigned*)(this))->value))->fn0048695d_0049DCD0(((Field0048695d_152_unsigned*)(this))->value);
    frame.local4 = *(unsigned*)(((Dispatch0048695dSlot1Args3*)(((Field0048695d_156_unsigned*)(this))->value))->invoke((unsigned)&(frame.local20), ((Field0048695d_144_unsigned*)(this))->value, ((Field0048695d_148_unsigned*)(this))->value));
    frame.local16 = arg1;
    frame.local8 = 0;
    for (; (int)((Field0048695d_14_unsignedshort*)(this))->value > (int)frame.local8; ++frame.local8) {
        frame.local4 = *(unsigned*)(((Target0048695d_004874D0*)(((Field0048695d_156_unsigned*)(this))->value))->fn0048695d_004874D0((unsigned)&(frame.local24), frame.local16, frame.local4, ((Field0048695d_12_unsignedshort*)(this))->value));
        frame.local4 = *(unsigned*)(((Dispatch0048695dSlot4Args3*)(((Field0048695d_156_unsigned*)(this))->value))->invoke((unsigned)&(frame.local28), frame.local4, ((Field0048695d_12_unsignedshort*)(this))->value));
        frame.local16 += ((Field0048695d_12_unsignedshort*)(this))->value;
    }
    ((Target0048695d_0049DCD0*)(((Field0048695d_156_unsigned*)(this))->value))->fn0048695d_0049DCD0(frame.local12);
}

#endif

#if RETAIL_ROUTINE == 0x48ae76
struct Frame48ae76 {
    unsigned local8;
    unsigned local4;
};
struct RetailRecord0048ae76 {
    unsigned operation0048ae76Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0048ae76::operation0048ae76Result(unsigned arg1, unsigned arg2)
{
    Frame48ae76 frame;
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)arg2; ++frame.local4) {
        frame.local8 = arg1;
        ++arg1;
        if ((int)*(unsigned char*)(frame.local8) > (int)1) {
            break;
        }
    }
    if ((int)frame.local4 < (int)arg2) {
        return (unsigned)(0);
    }
    return (unsigned)(1);
}

#endif

#if RETAIL_ROUTINE == 0x494a46
static inline void finishInlineOperation() { return; }
struct Frame494a46 {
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
struct Target00494a46_004D6428 { unsigned fn00494a46_004D6428(unsigned); };
struct Target00494a46_004D1732 { unsigned fn00494a46_004D1732(unsigned); };
struct Field00494a46_257_unsigned { char prefix[257]; unsigned value; };
struct Field00494a46_261_unsigned { char prefix[261]; unsigned value; };
struct Field00494a46_329_unsigned { char prefix[329]; unsigned value; };
struct Field00494a46_29_unsigned { char prefix[29]; unsigned value; };
struct Field00494a46_37_unsigned { char prefix[37]; unsigned value; };
struct Field00494a46_33_unsigned { char prefix[33]; unsigned value; };
struct Field00494a46_45_unsigned { char prefix[45]; unsigned value; };
struct Field00494a46_333_unsigned { char prefix[333]; unsigned value; };
struct Field00494a46_349_unsigned { char prefix[349]; unsigned value; };
struct Field00494a46_129_unsigned { char prefix[129]; unsigned value; };
struct Field00494a46_133_unsigned { char prefix[133]; unsigned value; };
struct Field00494a46_341_unsigned { char prefix[341]; unsigned value; };
extern "C" unsigned global00494a46_0053322C;
extern "C" unsigned global00494a46_00533228;
struct RetailRecord00494a46 {
    unsigned fn00494a46_004BE535(unsigned);
    void operation00494a46Void();
};
void RetailRecord00494a46::operation00494a46Void()
{
    Frame494a46 frame;
    finishInlineOperation();
    frame.local8 = ((Field00494a46_257_unsigned*)(global00494a46_0053322C))->value;
    frame.local12 = global00494a46_00533228;
    ((Field00494a46_257_unsigned*)(frame.local12))->value = frame.local8;
    finishInlineOperation();
    finishInlineOperation();
    frame.local16 = ((Field00494a46_261_unsigned*)(global00494a46_0053322C))->value;
    frame.local20 = global00494a46_00533228;
    ((Field00494a46_261_unsigned*)(frame.local20))->value = frame.local16;
    finishInlineOperation();
    finishInlineOperation();
    ((Target00494a46_004D6428*)(((Field00494a46_329_unsigned*)(this))->value))->fn00494a46_004D6428((100 - ((Field00494a46_257_unsigned*)(global00494a46_00533228))->value));
    frame.local4 = fn00494a46_004BE535(2301);
    finishInlineOperation();
    ((Target00494a46_004D1732*)(frame.local4))->fn00494a46_004D1732(((Field00494a46_261_unsigned*)(global00494a46_00533228))->value);
    finishInlineOperation();
    frame.local24 = ((Field00494a46_29_unsigned*)(global00494a46_0053322C))->value;
    frame.local28 = global00494a46_00533228;
    ((Field00494a46_29_unsigned*)(frame.local28))->value = frame.local24;
    finishInlineOperation();
    finishInlineOperation();
    frame.local32 = ((Field00494a46_37_unsigned*)(global00494a46_0053322C))->value;
    frame.local36 = global00494a46_00533228;
    ((Field00494a46_37_unsigned*)(frame.local36))->value = frame.local32;
    finishInlineOperation();
    finishInlineOperation();
    frame.local40 = ((Field00494a46_33_unsigned*)(global00494a46_0053322C))->value;
    frame.local44 = global00494a46_00533228;
    ((Field00494a46_33_unsigned*)(frame.local44))->value = frame.local40;
    finishInlineOperation();
    finishInlineOperation();
    frame.local48 = ((Field00494a46_45_unsigned*)(global00494a46_0053322C))->value;
    frame.local52 = global00494a46_00533228;
    ((Field00494a46_45_unsigned*)(frame.local52))->value = frame.local48;
    finishInlineOperation();
    finishInlineOperation();
    ((Target00494a46_004D6428*)(((Field00494a46_333_unsigned*)(this))->value))->fn00494a46_004D6428((100 - ((Field00494a46_29_unsigned*)(global00494a46_00533228))->value));
    finishInlineOperation();
    ((Target00494a46_004D6428*)(((Field00494a46_349_unsigned*)(this))->value))->fn00494a46_004D6428((100 - ((Field00494a46_45_unsigned*)(global00494a46_00533228))->value));
    frame.local4 = fn00494a46_004BE535(2303);
    finishInlineOperation();
    ((Target00494a46_004D1732*)(frame.local4))->fn00494a46_004D1732(((Field00494a46_33_unsigned*)(global00494a46_00533228))->value);
    finishInlineOperation();
    frame.local56 = ((Field00494a46_129_unsigned*)(global00494a46_0053322C))->value;
    frame.local60 = global00494a46_00533228;
    ((Field00494a46_129_unsigned*)(frame.local60))->value = frame.local56;
    finishInlineOperation();
    finishInlineOperation();
    frame.local64 = ((Field00494a46_133_unsigned*)(global00494a46_0053322C))->value;
    frame.local68 = global00494a46_00533228;
    ((Field00494a46_133_unsigned*)(frame.local68))->value = frame.local64;
    finishInlineOperation();
    finishInlineOperation();
    ((Target00494a46_004D6428*)(((Field00494a46_341_unsigned*)(this))->value))->fn00494a46_004D6428((100 - ((Field00494a46_129_unsigned*)(global00494a46_00533228))->value));
    frame.local4 = fn00494a46_004BE535(2304);
    finishInlineOperation();
    ((Target00494a46_004D1732*)(frame.local4))->fn00494a46_004D1732(((Field00494a46_133_unsigned*)(global00494a46_00533228))->value);
}

#endif

#if RETAIL_ROUTINE == 0x49d946
static inline void finishInlineOperation() { return; }
struct Frame49d946 {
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
struct Field0049d946_144_unsigned { char prefix[144]; unsigned value; };
struct Field0049d946_152_unsigned { char prefix[152]; unsigned value; };
struct Field0049d946_12_unsigned { char prefix[12]; unsigned value; };
struct Field0049d946_8_unsigned { char prefix[8]; unsigned value; };
struct RetailRecord0049d946 {
    virtual void slot0();
    virtual unsigned slot1(unsigned, unsigned, unsigned);
    virtual void slot2();
    virtual void slot3();
    virtual unsigned slot4(unsigned, unsigned, unsigned);
    unsigned fn0049d946_0049DA66(unsigned, unsigned);
    unsigned fn0049d946_0049DCD0(unsigned);
    unsigned fn0049d946_004874D0(unsigned, unsigned, unsigned, unsigned);
    void operation0049d946Void();
};
void RetailRecord0049d946::operation0049d946Void()
{
    Frame49d946 frame;
    frame.local4 = *(unsigned*)(slot1((unsigned)&(frame.local28), 0, 0));
    frame.local32 = ((Field0049d946_144_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local24 = frame.local32;
    frame.local16 = fn0049d946_0049DA66(0, 0xffffffffu);
    finishInlineOperation();
    frame.local8 = ((Field0049d946_152_unsigned*)(this))->value;
    fn0049d946_0049DCD0(0);
    frame.local12 = 0;
    frame.local44 = frame.local12;
    ((Field0049d946_144_unsigned*)(this))->value = frame.local44;
    finishInlineOperation();
    frame.local20 = 0;
    for (; (int)((Field0049d946_12_unsigned*)(this))->value > (int)frame.local20; ++frame.local20) {
        frame.local4 = *(unsigned*)(fn0049d946_004874D0((unsigned)&(frame.local36), frame.local4, frame.local4, ((Field0049d946_8_unsigned*)(this))->value));
        frame.local4 = *(unsigned*)(slot4((unsigned)&(frame.local40), frame.local4, ((Field0049d946_8_unsigned*)(this))->value));
    }
    frame.local48 = frame.local24;
    ((Field0049d946_144_unsigned*)(this))->value = frame.local48;
    finishInlineOperation();
    fn0049d946_0049DA66(frame.local16, 0xffffffffu);
    fn0049d946_0049DCD0(frame.local8);
}

#endif

#if RETAIL_ROUTINE == 0x49e35c
struct Frame49e35c {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0049e35cSlot3Args3 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Dispatch0049e35cSlot2Args3 {
    virtual void reserved0();
    virtual void reserved1();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Field0049e35c_172_unsigned { char prefix[172]; unsigned value; };
struct Field0049e35c_168_unsigned { char prefix[168]; unsigned value; };
struct Field0049e35c_156_unsigned { char prefix[156]; unsigned value; };
struct Field0049e35c_188_unsigned { char prefix[188]; unsigned value; };
struct Field0049e35c_152_unsigned { char prefix[152]; unsigned value; };
struct Field0049e35c_228_unsigned { char prefix[228]; unsigned value; };
struct RetailRecord0049e35c {
    unsigned operation0049e35cResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0049e35c::operation0049e35cResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame49e35c frame;
    ((Field0049e35c_168_unsigned*)(this))->value += (((Field0049e35c_172_unsigned*)(this))->value * arg3);
    frame.local4 = ((((int)((Field0049e35c_168_unsigned*)(this))->value >> 16) + ((Field0049e35c_156_unsigned*)(this))->value) & ((Field0049e35c_188_unsigned*)(this))->value);
    ((Field0049e35c_168_unsigned*)(this))->value &= 65535;
    if ((int)((Field0049e35c_156_unsigned*)(this))->value < (int)frame.local4) {
        arg2 = *(unsigned*)(((Dispatch0049e35cSlot3Args3*)(((Field0049e35c_152_unsigned*)(this))->value))->invoke((unsigned)&(frame.local8), arg2, (frame.local4 - ((Field0049e35c_156_unsigned*)(this))->value)));
    } else {
        arg2 = *(unsigned*)(((Dispatch0049e35cSlot2Args3*)(((Field0049e35c_152_unsigned*)(this))->value))->invoke((unsigned)&(frame.local12), arg2, (((Field0049e35c_156_unsigned*)(this))->value - frame.local4)));
    }
    ((Field0049e35c_156_unsigned*)(this))->value = frame.local4;
    ((Field0049e35c_228_unsigned*)(this))->value = (((Field0049e35c_168_unsigned*)(this))->value << 16);
    *(unsigned*)(arg1) = arg2;
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x4e7884
struct Frame4e7884 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004e7884_58_unsigned { char prefix[58]; unsigned value; };
struct Field004e7884_7722_unsigned { char prefix[7722]; unsigned value; };
extern "C" unsigned fn004e7884_004242BB(unsigned);
struct RetailRecord004e7884 {
    void operation004e7884Void();
};
void RetailRecord004e7884::operation004e7884Void()
{
    Frame4e7884 frame;
    if (((Field004e7884_58_unsigned*)(this))->value != 0) {
        frame.local4 = ((Field004e7884_58_unsigned*)(this))->value;
        frame.local12 = frame.local4;
        fn004e7884_004242BB(frame.local12);
    }
    if (((Field004e7884_7722_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field004e7884_7722_unsigned*)(this))->value;
        frame.local16 = frame.local8;
        fn004e7884_004242BB(frame.local16);
    }
}

#endif

#if RETAIL_ROUTINE == 0x4ea2dc
struct Frame4ea2dc {
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned global004ea2dc_00589394;
extern "C" unsigned global004ea2dc_005893A4;
extern "C" unsigned global004ea2dc_005893C0;
extern "C" unsigned global004ea2dc_00589398;
extern "C" unsigned global004ea2dc_0058936C;
extern "C" unsigned fn004ea2dc_004242BB(unsigned);
extern "C" void operation004ea2dcVoid()
{
    Frame4ea2dc frame;
    if (global004ea2dc_00589394 != 0) {
        frame.local4 = global004ea2dc_005893A4;
        frame.local20 = frame.local4;
        fn004ea2dc_004242BB(frame.local20);
    }
    frame.local8 = global004ea2dc_005893C0;
    frame.local24 = frame.local8;
    fn004ea2dc_004242BB(frame.local24);
    frame.local12 = global004ea2dc_00589398;
    frame.local28 = frame.local12;
    fn004ea2dc_004242BB(frame.local28);
    frame.local16 = global004ea2dc_0058936C;
    frame.local32 = frame.local16;
    fn004ea2dc_004242BB(frame.local32);
}

#endif

#if RETAIL_ROUTINE == 0x4ea364
struct Frame4ea364 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data004ea364_55370c[];
extern "C" unsigned global004ea364_00589384;
extern "C" unsigned fn004ea364_004E9D94();
extern "C" unsigned fn004ea364_004E9AE0(unsigned);
extern "C" void operation004ea364Void(unsigned arg1)
{
    Frame4ea364 frame;
    frame.local8 = arg1;
    frame.local4 = global004ea364_00589384;
    for (; (int)frame.local4 > (int)0; --frame.local4) {
        frame.local12 = fn004ea364_004E9D94();
        if ((int)frame.local12 < (int)0) {
            fn004ea364_004E9AE0((unsigned)data004ea364_55370c);
        }
        *(unsigned char*)(frame.local8) = (unsigned char)(*(unsigned char*)&frame.local12);
        ++frame.local8;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4ee13c
static inline void finishInlineOperation() { return; }
struct Frame4ee13c {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch004ee13cSlot12Args0 {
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
    virtual unsigned invoke();
};
struct Target004ee13c_004EB994 { unsigned fn004ee13c_004EB994(); };
struct Target004ee13c_00502143 { unsigned fn004ee13c_00502143(); };
struct Field004ee13c_272_unsigned { char prefix[272]; unsigned value; };
struct Field004ee13c_280_unsigned { char prefix[280]; unsigned value; };
struct Field004ee13c_284_unsigned { char prefix[284]; unsigned value; };
extern "C" unsigned global004ee13c_005333A8;
extern "C" unsigned fn004ee13c_004242BB(unsigned);
struct RetailRecord004ee13c {
    unsigned operation004ee13cResult();
};
unsigned RetailRecord004ee13c::operation004ee13cResult()
{
    Frame4ee13c frame;
    if (((Field004ee13c_272_unsigned*)(this))->value == 0) {
        return (unsigned)(0x80070057u);
    }
    ((Dispatch004ee13cSlot12Args0*)(((Field004ee13c_272_unsigned*)(this))->value))->invoke();
    if (((Field004ee13c_280_unsigned*)(this))->value != 0) {
        ((Target004ee13c_004EB994*)(global004ee13c_005333A8))->fn004ee13c_004EB994();
        frame.local4 = ((Field004ee13c_284_unsigned*)(this))->value;
        frame.local16 = frame.local4;
        fn004ee13c_004242BB(frame.local16);
        frame.local12 = ((Field004ee13c_280_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            ((Target004ee13c_00502143*)(frame.local8))->fn004ee13c_00502143();
            fn004ee13c_004242BB(frame.local8);
            finishInlineOperation();
            finishInlineOperation();
        }
        ((Field004ee13c_280_unsigned*)(this))->value = 0;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4f615a
struct Frame4f615a {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004f615a_396_unsigned { char prefix[396]; unsigned value; };
struct Indexed004f615a_4_unsigned { char prefix[4]; unsigned value[1]; };
struct RetailRecord004f615a {
    unsigned fn004f615a_004F5B10(unsigned);
    unsigned operation004f615aResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004f615a::operation004f615aResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame4f615a frame;
    frame.local8 = *(unsigned*)((((Field004f615a_396_unsigned*)(this))->value) + ((arg1 << 5)) * 1 + 4);
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)arg3; ++frame.local4) {
        frame.local12 = arg2;
        arg2 += 4;
        *(unsigned short*)(frame.local8) = (unsigned short)(fn004f615a_004F5B10(frame.local12));
        frame.local8 += 2;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4ff69e
struct Frame4ff69e {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" __declspec(dllimport) unsigned __stdcall import004ff69e__lclose(unsigned);
struct Target004ff69e_005079D1 { unsigned fn004ff69e_005079D1(unsigned, unsigned); };
struct Field004ff69e_28_unsigned { char prefix[28]; unsigned value; };
struct Field004ff69e_136_unsigned { char prefix[136]; unsigned value; };
struct Field004ff69e_92_unsigned { char prefix[92]; unsigned value; };
struct Field004ff69e_32_unsigned { char prefix[32]; unsigned value; };
extern "C" unsigned fn004ff69e_004242BB(unsigned);
struct RetailRecord004ff69e {
    void operation004ff69eVoid();
};
void RetailRecord004ff69e::operation004ff69eVoid()
{
    Frame4ff69e frame;
    if (*(unsigned*)(this) != 0) {
        import004ff69e__lclose(*(unsigned*)(this));
    }
    *(unsigned*)(this) = 0;
    if (((Field004ff69e_28_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field004ff69e_28_unsigned*)(this))->value;
        frame.local16 = frame.local12;
        fn004ff69e_004242BB(frame.local16);
        ((Field004ff69e_28_unsigned*)(this))->value = 0;
    }
    frame.local4 = ((Field004ff69e_136_unsigned*)(this))->value;
    frame.local8 = 0;
    for (; (int)((Field004ff69e_92_unsigned*)(this))->value > (int)frame.local8; ++frame.local8) {
        ((Target004ff69e_005079D1*)(frame.local4))->fn004ff69e_005079D1(((Field004ff69e_32_unsigned*)(this))->value, 1);
        frame.local4 += 464;
    }
}

#endif

#if RETAIL_ROUTINE == 0x50444e
struct Frame50444e {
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
struct Field0050444e_948_unsigned { char prefix[948]; unsigned value; };
struct Field0050444e_952_unsigned { char prefix[952]; unsigned value; };
struct Field0050444e_972_unsigned { char prefix[972]; unsigned value; };
struct Field0050444e_968_unsigned { char prefix[968]; unsigned value; };
struct Field0050444e_956_unsigned { char prefix[956]; unsigned value; };
struct Field0050444e_960_unsigned { char prefix[960]; unsigned value; };
extern "C" unsigned fn0050444e_004242BB(unsigned);
struct RetailRecord0050444e {
    void operation0050444eVoid();
};
void RetailRecord0050444e::operation0050444eVoid()
{
    Frame50444e frame;
    if (((Field0050444e_948_unsigned*)(this))->value != 0) {
        frame.local4 = ((Field0050444e_948_unsigned*)(this))->value;
        frame.local28 = frame.local4;
        fn0050444e_004242BB(frame.local28);
    }
    if (((Field0050444e_952_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0050444e_952_unsigned*)(this))->value;
        frame.local32 = frame.local8;
        fn0050444e_004242BB(frame.local32);
    }
    if (((Field0050444e_972_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field0050444e_972_unsigned*)(this))->value;
        frame.local36 = frame.local12;
        fn0050444e_004242BB(frame.local36);
    }
    if (((Field0050444e_968_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0050444e_968_unsigned*)(this))->value;
        frame.local40 = frame.local16;
        fn0050444e_004242BB(frame.local40);
    }
    if (((Field0050444e_956_unsigned*)(this))->value != 0) {
        frame.local20 = ((Field0050444e_956_unsigned*)(this))->value;
        frame.local44 = frame.local20;
        fn0050444e_004242BB(frame.local44);
    }
    if (((Field0050444e_960_unsigned*)(this))->value != 0) {
        frame.local24 = ((Field0050444e_960_unsigned*)(this))->value;
        frame.local48 = frame.local24;
        fn0050444e_004242BB(frame.local48);
    }
}

#endif

#if RETAIL_ROUTINE == 0x50a519
struct Frame50a519 {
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
struct Field0050a519_104_unsigned { char prefix[104]; unsigned value; };
struct Field0050a519_92_unsigned { char prefix[92]; unsigned value; };
struct Field0050a519_80_unsigned { char prefix[80]; unsigned value; };
struct Field0050a519_68_unsigned { char prefix[68]; unsigned value; };
struct Field0050a519_56_unsigned { char prefix[56]; unsigned value; };
struct Field0050a519_108_unsigned { char prefix[108]; unsigned value; };
extern "C" unsigned fn0050a519_004242BB(unsigned);
struct RetailRecord0050a519 {
    void operation0050a519Void();
};
void RetailRecord0050a519::operation0050a519Void()
{
    Frame50a519 frame;
    if (((Field0050a519_104_unsigned*)(this))->value != 0) {
        frame.local4 = ((Field0050a519_104_unsigned*)(this))->value;
        frame.local28 = frame.local4;
        fn0050a519_004242BB(frame.local28);
    }
    if (((Field0050a519_92_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0050a519_92_unsigned*)(this))->value;
        frame.local32 = frame.local8;
        fn0050a519_004242BB(frame.local32);
    }
    if (((Field0050a519_80_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field0050a519_80_unsigned*)(this))->value;
        frame.local36 = frame.local12;
        fn0050a519_004242BB(frame.local36);
    }
    if (((Field0050a519_68_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0050a519_68_unsigned*)(this))->value;
        frame.local40 = frame.local16;
        fn0050a519_004242BB(frame.local40);
    }
    if (((Field0050a519_56_unsigned*)(this))->value != 0) {
        frame.local20 = ((Field0050a519_56_unsigned*)(this))->value;
        frame.local44 = frame.local20;
        fn0050a519_004242BB(frame.local44);
    }
    frame.local24 = ((Field0050a519_108_unsigned*)(this))->value;
    frame.local48 = frame.local24;
    fn0050a519_004242BB(frame.local48);
}

#endif

#if RETAIL_ROUTINE == 0x50cd7c
struct Frame50cd7c {
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0050cd7c_1_unsignedchar { char prefix[1]; unsigned char value; };
struct Field0050cd7c_2_unsignedchar { char prefix[2]; unsigned char value; };
struct Field0050cd7c_3_unsignedchar { char prefix[3]; unsigned char value; };
extern "C" void operation0050cd7cVoid(unsigned arg1, unsigned arg2)
{
    Frame50cd7c frame;
    frame.local24 = arg1;
    *(unsigned short*)&frame.local16 = (unsigned short)(*(unsigned short*)(frame.local24));
    frame.local24 += 2;
    frame.local28 = 0;
    frame.local8 = 0;
    for (; (int)(frame.local16 & 65535) > (int)frame.local8; ++frame.local8) {
        frame.local28 += (signed char)(*(unsigned char*)(frame.local24));
        ++frame.local24;
        frame.local4 = (signed char)(*(unsigned char*)(frame.local24));
        ++frame.local24;
        if (frame.local4 == 0) {
            frame.local4 = 256;
        }
        frame.local20 = ((frame.local28 << 2) + arg2);
        frame.local12 = 0;
        for (; (int)frame.local4 > (int)frame.local12; ++frame.local12) {
            *(unsigned char*)(frame.local20) = (unsigned char)(((signed char)(*(unsigned char*)(frame.local24)) << 2));
            ++frame.local24;
            ((Field0050cd7c_1_unsignedchar*)(frame.local20))->value = (unsigned char)(((signed char)(*(unsigned char*)(frame.local24)) << 2));
            ++frame.local24;
            ((Field0050cd7c_2_unsignedchar*)(frame.local20))->value = (unsigned char)(((signed char)(*(unsigned char*)(frame.local24)) << 2));
            ++frame.local24;
            ((Field0050cd7c_3_unsignedchar*)(frame.local20))->value = 1;
            frame.local20 += 4;
        }
        frame.local28 += frame.local4;
    }
}

#endif
