#pragma pack(1)
#if RETAIL_ROUTINE == 0x4332fe
static inline void finishInlineOperation() { return; }
struct Frame4332fe {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target004332fe_004A1EFE { unsigned fn004332fe_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Field004332fe_265_unsigned { char prefix[265]; unsigned value; };
struct Field004332fe_261_unsigned { char prefix[261]; unsigned value; };
extern "C" unsigned fn004332fe_00401730(unsigned);
struct RetailRecord004332fe {
    void operation004332feVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
void RetailRecord004332fe::operation004332feVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    Frame4332fe frame;
    finishInlineOperation();
    finishInlineOperation();
    frame.local20 = fn004332fe_00401730((arg4 - arg2));
    frame.local24 = fn004332fe_00401730((arg3 - arg1));
    if (0 < (int)frame.local24) {
        frame.local16 = 0;
        frame.local8 = frame.local24;
    } else {
        frame.local16 = frame.local24;
        frame.local8 = 0;
    }
    if (0 < (int)frame.local20) {
        frame.local12 = 0;
        frame.local4 = frame.local20;
    } else {
        frame.local12 = frame.local20;
        frame.local4 = 0;
    }
    if (0) {
    frame.local16 = 0;
    frame.local8 = frame.local24;
    frame.local12 = 0;
    frame.local4 = frame.local20;
}
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target004332fe_004A1EFE*)(((Field004332fe_261_unsigned*)(this))->value))->fn004332fe_004A1EFE(arg1, arg2, ((Field004332fe_265_unsigned*)(this))->value, frame.local16, frame.local12, frame.local8, frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x42d598
static inline void finishInlineOperation() { return; }
struct Frame42d598 {
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0042d598_004C13A0 { unsigned fn0042d598_004C13A0(unsigned); };
struct Target0042d598_004A1A6C { unsigned fn0042d598_004A1A6C(unsigned, unsigned, unsigned); };
struct Target0042d598_004A1726 { unsigned fn0042d598_004A1726(unsigned, unsigned, unsigned, unsigned); };
struct Target0042d598_004C1717 { unsigned fn0042d598_004C1717(); };
struct Field0042d598_542_unsigned { char prefix[542]; unsigned value; };
struct Field0042d598_28_unsigned { char prefix[28]; unsigned value; };
struct Field0042d598_12_unsigned { char prefix[12]; unsigned value; };
struct Field0042d598_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned global0042d598_00533214;
struct RetailRecord0042d598 {
    void operation0042d598Void();
};
void RetailRecord0042d598::operation0042d598Void()
{
    Frame42d598 frame;
    frame.local4 = ((Target0042d598_004C13A0*)(global0042d598_00533214))->fn0042d598_004C13A0(0);
    if (((Field0042d598_542_unsigned*)(this))->value != 0) {
        ((Target0042d598_004A1A6C*)(((Field0042d598_542_unsigned*)(this))->value))->fn0042d598_004A1A6C(0, 0, frame.local4);
    } else {
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        frame.local24 = ((Field0042d598_12_unsigned*)(((Field0042d598_28_unsigned*)(global0042d598_00533214))->value))->value;
        frame.local28 = ((Field0042d598_8_unsigned*)(((Field0042d598_28_unsigned*)(global0042d598_00533214))->value))->value;
        if (0 < (int)frame.local28) {
            frame.local20 = 0;
            frame.local12 = frame.local28;
        } else {
            frame.local20 = frame.local28;
            frame.local12 = 0;
        }
        if (0 < (int)frame.local24) {
            frame.local16 = 0;
            frame.local8 = frame.local24;
        } else {
            frame.local16 = frame.local24;
            frame.local8 = 0;
        }
        if (0) {
        frame.local20 = 0;
        frame.local12 = frame.local28;
        frame.local16 = 0;
        frame.local8 = frame.local24;
}
        finishInlineOperation();
        ((Field0042d598_542_unsigned*)(this))->value = ((Target0042d598_004A1726*)(frame.local4))->fn0042d598_004A1726(frame.local20, frame.local16, frame.local12, frame.local8);
    }
    ((Target0042d598_004C1717*)(global0042d598_00533214))->fn0042d598_004C1717();
}

#endif

#if RETAIL_ROUTINE == 0x416fc8
static inline int InputDisabled(){return 0;}
static inline void finishInlineOperation() { return; }
struct Target00416fc8_004C1AF9 { unsigned fn00416fc8_004C1AF9(unsigned, unsigned); };
struct Target00416fc8_004C12ED { unsigned fn00416fc8_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00416fc8Slot14Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00416fc8_4300_unsignedchar { char prefix[4300]; unsigned char value; };
struct Field00416fc8_24_unsigned { char prefix[24]; unsigned value; };
struct Field00416fc8_20_unsigned { char prefix[20]; unsigned value; };
struct Field00416fc8_37_unsignedchar { char prefix[37]; unsigned char value; };
extern "C" unsigned global00416fc8_00533214;
struct RetailRecord00416fc8 {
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
    virtual unsigned slot61(unsigned, unsigned, unsigned);
    unsigned fn00416fc8_00430B48(unsigned);
    unsigned fn00416fc8_0042FFBE(unsigned, unsigned);
    unsigned fn00416fc8_0041686E(unsigned);
    void operation00416fc8Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00416fc8::operation00416fc8Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    if (((Field00416fc8_4300_unsignedchar*)(((unsigned)this)))->value != 0) {
        fn00416fc8_00430B48(0);
    }
    if (InputDisabled()) return;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    local4 = fn00416fc8_0042FFBE((arg1 - ((Field00416fc8_20_unsigned*)(((unsigned)this)))->value), (arg2 - ((Field00416fc8_24_unsigned*)(((unsigned)this)))->value));
    if (local4 != 0) {
        if (((unsigned char)(((Field00416fc8_37_unsignedchar*)(local4))->value) & 64) != 0) {
            local4 = 0;
        } else {
            if (fn00416fc8_0041686E(local4) == 0) {
                local4 = 0;
            }
        }
    }
    if (local4 != 0) {
        slot61(local4, arg1, arg2);
        finishInlineOperation();
        finishInlineOperation();
    } else {
        ((Target00416fc8_004C1AF9*)(global00416fc8_00533214))->fn00416fc8_004C1AF9(0, 0);
        local8 = ((Target00416fc8_004C12ED*)(global00416fc8_00533214))->fn00416fc8_004C12ED((unsigned)((unsigned)this), arg1, arg2);
        if (local8 != 0) {
            if (local8 != ((unsigned)this)) {
                ((Dispatch00416fc8Slot14Args2*)(local8))->invoke(arg1, arg2);
            }
        }
        ((Target00416fc8_004C1AF9*)(global00416fc8_00533214))->fn00416fc8_004C1AF9((unsigned)((unsigned)this), 1);
        slot43();
    }
}

#endif

#if RETAIL_ROUTINE == 0x43d88e
static inline void finishInlineOperation() { return; }
struct Target0043d88e_004C13A0 { unsigned fn0043d88e_004C13A0(unsigned); };
struct Target0043d88e_004A1EFE { unsigned fn0043d88e_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target0043d88e_004A1A6C { unsigned fn0043d88e_004A1A6C(unsigned, unsigned, unsigned); };
struct Target0043d88e_004C1717 { unsigned fn0043d88e_004C1717(); };
extern "C" unsigned global0043d88e_005313B8;
extern "C" unsigned global0043d88e_00531378;
extern "C" unsigned global0043d88e_00533214;
struct Slot0 {unsigned value;}; extern "C" Slot0 panelHeight;
extern "C" unsigned panelTop;
struct Slot2 {unsigned value;}; extern "C" Slot2 panelWidth;
struct Slot3 {unsigned value;}; extern "C" Slot3 panelLeft;
extern "C" unsigned global0043d88e_00531374;
extern "C" unsigned global0043d88e_00531370;
extern "C" unsigned global0043d88e_005313AC;
extern "C" unsigned global0043d88e_005313A8;
extern "C" unsigned fn0043d88e_0047F002(unsigned);
extern "C" void operation0043d88eVoid()
{
    unsigned local12;
    unsigned local20;
    unsigned local16;
    unsigned local24;
    unsigned local32;
    unsigned local4;
    unsigned local28;
    unsigned local36;
    unsigned local8;
    if (global0043d88e_005313B8 != 0) {
        if (global0043d88e_00531378 == 0) {
            local32 = ((Target0043d88e_004C13A0*)(global0043d88e_00533214))->fn0043d88e_004C13A0(0);
            local4 = (panelHeight.value + panelTop);
            local28 = (panelWidth.value + panelLeft.value);
            local36 = panelTop;
            local8 = panelLeft.value;
            if ((int)local8 < (int)local28) {
                local24 = local8;
                local20 = local28;
            } else {
                local24 = local28;
                local20 = local8;
            }
            if ((int)local36 < (int)local4) {
                local16 = local36;
                local12 = local4;
            } else {
                local16 = local4;
                local12 = local36;
            }
            if (0) {
            local24 = local8;
            local20 = local28;
            local16 = local36;
            local12 = local4;
}
            finishInlineOperation();
            fn0043d88e_0047F002(local32);
            ((Target0043d88e_004A1EFE*)(global0043d88e_00531374))->fn0043d88e_004A1EFE(0, 0, local32, local24, local16, local20, local12);
            if (global0043d88e_00531370 != 0) {
                ((Target0043d88e_004A1A6C*)(local32))->fn0043d88e_004A1A6C(global0043d88e_005313A8, global0043d88e_005313AC, global0043d88e_00531370);
            }
            ((Target0043d88e_004C1717*)(global0043d88e_00533214))->fn0043d88e_004C1717();
            global0043d88e_00531378 = 1;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x42cff8
static inline void finishInlineOperation() { return; }
struct Frame42cff8 {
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
struct Target0042cff8_004C13A0 { unsigned fn0042cff8_004C13A0(unsigned); };
struct Target0042cff8_004A1A6C { unsigned fn0042cff8_004A1A6C(unsigned, unsigned, unsigned); };
struct Target0042cff8_004C1717 { unsigned fn0042cff8_004C1717(); };
struct Target0042cff8_004A1726 { unsigned fn0042cff8_004A1726(unsigned, unsigned, unsigned, unsigned); };
struct Dispatch0042cff8Slot8Args1 {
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
struct Field0042cff8_44_unsignedchar { char prefix[44]; unsigned value; };
struct Field0042cff8_542_unsigned { char prefix[542]; unsigned value; };
struct Field0042cff8_674_unsigned { char prefix[674]; unsigned value; };
struct Field0042cff8_16_unsigned { char prefix[16]; unsigned value; };
struct Field0042cff8_12_unsigned { char prefix[12]; unsigned value; };
struct Field0042cff8_8_unsigned { char prefix[8]; unsigned value; };
struct Field0042cff8_550_unsigned { char prefix[550]; unsigned value; };
struct Field0042cff8_24_unsigned { char prefix[24]; unsigned value; };
struct Field0042cff8_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0042cff8_00533214;
struct RetailRecord0042cff8 {
    unsigned fn0042cff8_004BAC08();
    unsigned fn0042cff8_0042C5B2();
    unsigned fn0042cff8_0042D598();
    void operation0042cff8Void();
};
void RetailRecord0042cff8::operation0042cff8Void()
{
    Frame42cff8 frame;
    if (fn0042cff8_004BAC08() != 0) {
        if ((((Field0042cff8_44_unsignedchar*)(this))->value & 2) == 0) {
            if (((Field0042cff8_542_unsigned*)(this))->value != 0) {
                if (((Field0042cff8_674_unsigned*)(this))->value != 0) {
                    frame.local24 = ((Target0042cff8_004C13A0*)(global0042cff8_00533214))->fn0042cff8_004C13A0(0);
                    ((Target0042cff8_004A1A6C*)(frame.local24))->fn0042cff8_004A1A6C(0, 0, ((Field0042cff8_542_unsigned*)(this))->value);
                    ((Target0042cff8_004C1717*)(global0042cff8_00533214))->fn0042cff8_004C1717();
                }
            }
            ((Field0042cff8_674_unsigned*)(this))->value = 0;
            finishInlineOperation();
            finishInlineOperation();
            frame.local36 = ((Field0042cff8_12_unsigned*)(((Field0042cff8_16_unsigned*)(this))->value))->value;
            frame.local40 = ((Field0042cff8_8_unsigned*)(((Field0042cff8_16_unsigned*)(this))->value))->value;
            if (0 < (int)frame.local40) {
                frame.local20 = 0;
                frame.local12 = frame.local40;
            } else {
                frame.local20 = frame.local40;
                frame.local12 = 0;
            }
            if (0 < (int)frame.local36) {
                frame.local16 = 0;
                frame.local8 = frame.local36;
            } else {
                frame.local16 = frame.local36;
                frame.local8 = 0;
            }
            if (0) {
            frame.local20 = 0;
            frame.local12 = frame.local40;
            frame.local16 = 0;
            frame.local8 = frame.local36;
}
            finishInlineOperation();
            ((Field0042cff8_550_unsigned*)(this))->value = ((Target0042cff8_004A1726*)(((Field0042cff8_16_unsigned*)(this))->value))->fn0042cff8_004A1726(frame.local20, frame.local16, frame.local12, frame.local8);
            fn0042cff8_0042C5B2();
            fn0042cff8_0042D598();
            frame.local4 = ((Target0042cff8_004C13A0*)(global0042cff8_00533214))->fn0042cff8_004C13A0((unsigned)this);
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            ((Target0042cff8_004A1A6C*)(frame.local4))->fn0042cff8_004A1A6C(((Field0042cff8_20_unsigned*)(this))->value, ((Field0042cff8_24_unsigned*)(this))->value, ((Field0042cff8_550_unsigned*)(this))->value);
            ((Target0042cff8_004C1717*)(global0042cff8_00533214))->fn0042cff8_004C1717();
            frame.local32 = ((Field0042cff8_550_unsigned*)(this))->value;
            frame.local28 = frame.local32;
            if (frame.local28 != 0) {
                ((Dispatch0042cff8Slot8Args1*)(frame.local28))->invoke(1);
                finishInlineOperation();
            }
            ((Field0042cff8_550_unsigned*)(this))->value = 0;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x43dc72
static inline void finishInlineOperation() { return; }
struct Frame43dc72 {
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
struct Target0043dc72_004C13A0 { unsigned fn0043dc72_004C13A0(unsigned); };
struct Target0043dc72_004A1A6C { unsigned fn0043dc72_004A1A6C(unsigned, unsigned, unsigned); };
struct Target0043dc72_004A1EFE { unsigned fn0043dc72_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target0043dc72_004C1717 { unsigned fn0043dc72_004C1717(); };
extern "C" unsigned global0043dc72_005313B8;
extern "C" unsigned global0043dc72_00531378;
extern "C" unsigned global0043dc72_005313B4;
extern "C" unsigned global0043dc72_00533214;
extern "C" unsigned global0043dc72_00531374;
extern "C" unsigned global0043dc72_00531380;
extern "C" unsigned global0043dc72_0053137C;
extern "C" unsigned global0043dc72_00531390;
extern "C" unsigned global0043dc72_0053138C;
extern "C" unsigned global0043dc72_00531370;
extern "C" unsigned global0043dc72_005313AC;
extern "C" unsigned global0043dc72_005313A8;
extern "C" unsigned fn0043dc72_0047F002(unsigned);
struct RetailRecord0043dc72 {
    void operation0043dc72Void();
};
void RetailRecord0043dc72::operation0043dc72Void()
{
    Frame43dc72 frame;
    if (global0043dc72_005313B8 != 0) {
        if (global0043dc72_00531378 != 0) {
            if (global0043dc72_005313B4 == 0) {
                global0043dc72_005313B4 = 1;
                frame.local20 = ((Target0043dc72_004C13A0*)(global0043dc72_00533214))->fn0043dc72_004C13A0(0);
                ((Target0043dc72_004A1A6C*)(frame.local20))->fn0043dc72_004A1A6C(global0043dc72_0053137C, global0043dc72_00531380, global0043dc72_00531374);
                frame.local24 = (global0043dc72_00531390 + global0043dc72_00531380);
                frame.local28 = (global0043dc72_0053138C + global0043dc72_0053137C);
                frame.local32 = global0043dc72_00531380;
                frame.local36 = global0043dc72_0053137C;
                if ((int)frame.local28 > (int)frame.local36) {
                    frame.local16 = frame.local36;
                    frame.local8 = frame.local28;
                } else {
                    frame.local16 = frame.local28;
                    frame.local8 = frame.local36;
                }
                if (((int)frame.local24 * 1) > (int)frame.local32) {
                    frame.local12 = frame.local32;
                    frame.local4 = frame.local24;
                } else {
                    frame.local12 = frame.local24;
                    frame.local4 = frame.local32;
                }
                if (0) {
                frame.local16 = frame.local36;
                frame.local8 = frame.local28;
                frame.local12 = frame.local32;
                frame.local4 = frame.local24;
}
                finishInlineOperation();
                fn0043dc72_0047F002(frame.local20);
                ((Target0043dc72_004A1EFE*)(global0043dc72_00531374))->fn0043dc72_004A1EFE(0, 0, frame.local20, frame.local16, frame.local12, frame.local8, frame.local4);
                if (global0043dc72_00531370 != 0) {
                    ((Target0043dc72_004A1A6C*)(frame.local20))->fn0043dc72_004A1A6C(global0043dc72_005313A8, global0043dc72_005313AC, global0043dc72_00531370);
                }
                ((Target0043dc72_004C1717*)(global0043dc72_00533214))->fn0043dc72_004C1717();
                global0043dc72_00531378 = 1;
                global0043dc72_005313B4 = 0;
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x40ec55
static inline void finishInlineOperation() { return; }
struct Frame40ec55 {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0040ec55Slot10Args4 {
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
struct Target0040ec55_0049E9EA { unsigned fn0040ec55_0049E9EA(unsigned, unsigned, unsigned, unsigned); };
struct Target0040ec55_004C13A0 { unsigned fn0040ec55_004C13A0(unsigned); };
struct Target0040ec55_004A1EFE { unsigned fn0040ec55_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target0040ec55_004C1717 { unsigned fn0040ec55_004C1717(); };
struct Field0040ec55_257_unsigned { char prefix[257]; unsigned value; };
struct Field0040ec55_24_unsigned { char prefix[24]; unsigned value; };
struct Field0040ec55_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0040ec55_00533214;
extern "C" unsigned fn0040ec55_0047F002(unsigned);
struct RetailRecord0040ec55 {
    void operation0040ec55Void(unsigned arg1);
};
void RetailRecord0040ec55::operation0040ec55Void(unsigned arg1)
{
    Frame40ec55 frame;
    fn0040ec55_0047F002(((Field0040ec55_257_unsigned*)(this))->value);
    frame.local16 = 73;
    frame.local8 = 598;
    if (0) {
    frame.local16 = 598;
    frame.local8 = 73;
}
    frame.local12 = 139;
    frame.local4 = 426;
    if (0) {
    frame.local12 = 426;
    frame.local4 = 139;
}
    if (0) {
    frame.local16 = 73;
    frame.local8 = 598;
    frame.local12 = 139;
    frame.local4 = 426;
}
    finishInlineOperation();
    ((Dispatch0040ec55Slot10Args4*)(((Field0040ec55_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local24), 0, 0, 0);
    ((Target0040ec55_0049E9EA*)(((Field0040ec55_257_unsigned*)(this))->value))->fn0040ec55_0049E9EA(frame.local16, frame.local12, frame.local8, frame.local4);
    if (arg1 != 0) {
        frame.local20 = ((Target0040ec55_004C13A0*)(global0040ec55_00533214))->fn0040ec55_004C13A0(0);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target0040ec55_004A1EFE*)(frame.local20))->fn0040ec55_004A1EFE((((Field0040ec55_20_unsigned*)(this))->value + 73), (((Field0040ec55_24_unsigned*)(this))->value + 139), ((Field0040ec55_257_unsigned*)(this))->value, frame.local16, frame.local12, frame.local8, frame.local4);
        ((Target0040ec55_004C1717*)(global0040ec55_00533214))->fn0040ec55_004C1717();
    }
}

#endif

#if RETAIL_ROUTINE == 0x40ed97
static inline void finishInlineOperation() { return; }
struct Frame40ed97 {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0040ed97Slot10Args4 {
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
struct Target0040ed97_0049E9EA { unsigned fn0040ed97_0049E9EA(unsigned, unsigned, unsigned, unsigned); };
struct Target0040ed97_004C13A0 { unsigned fn0040ed97_004C13A0(unsigned); };
struct Target0040ed97_004A1EFE { unsigned fn0040ed97_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target0040ed97_004C1717 { unsigned fn0040ed97_004C1717(); };
struct Field0040ed97_257_unsigned { char prefix[257]; unsigned value; };
struct Field0040ed97_24_unsigned { char prefix[24]; unsigned value; };
struct Field0040ed97_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0040ed97_00533214;
extern "C" unsigned fn0040ed97_0047F002(unsigned);
struct RetailRecord0040ed97 {
    void operation0040ed97Void(unsigned arg1);
};
void RetailRecord0040ed97::operation0040ed97Void(unsigned arg1)
{
    Frame40ed97 frame;
    fn0040ed97_0047F002(((Field0040ed97_257_unsigned*)(this))->value);
    frame.local16 = 540;
    frame.local8 = 623;
    if (0) {
    frame.local16 = 623;
    frame.local8 = 540;
}
    frame.local12 = 92;
    frame.local4 = 111;
    if (0) {
    frame.local12 = 111;
    frame.local4 = 92;
}
    if (0) {
    frame.local16 = 540;
    frame.local8 = 623;
    frame.local12 = 92;
    frame.local4 = 111;
}
    finishInlineOperation();
    ((Dispatch0040ed97Slot10Args4*)(((Field0040ed97_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local24), 0, 0, 0);
    ((Target0040ed97_0049E9EA*)(((Field0040ed97_257_unsigned*)(this))->value))->fn0040ed97_0049E9EA(frame.local16, frame.local12, frame.local8, frame.local4);
    if (arg1 != 0) {
        frame.local20 = ((Target0040ed97_004C13A0*)(global0040ed97_00533214))->fn0040ed97_004C13A0(0);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target0040ed97_004A1EFE*)(frame.local20))->fn0040ed97_004A1EFE((((Field0040ed97_20_unsigned*)(this))->value + 540), (((Field0040ed97_24_unsigned*)(this))->value + 92), ((Field0040ed97_257_unsigned*)(this))->value, frame.local16, frame.local12, frame.local8, frame.local4);
        ((Target0040ed97_004C1717*)(global0040ed97_00533214))->fn0040ed97_004C1717();
    }
}

#endif

#if RETAIL_ROUTINE == 0x40eed9
static inline void finishInlineOperation() { return; }
struct Frame40eed9 {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0040eed9Slot10Args4 {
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
struct Target0040eed9_0049E9EA { unsigned fn0040eed9_0049E9EA(unsigned, unsigned, unsigned, unsigned); };
struct Target0040eed9_004C13A0 { unsigned fn0040eed9_004C13A0(unsigned); };
struct Target0040eed9_004A1EFE { unsigned fn0040eed9_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target0040eed9_004C1717 { unsigned fn0040eed9_004C1717(); };
struct Field0040eed9_257_unsigned { char prefix[257]; unsigned value; };
struct Field0040eed9_24_unsigned { char prefix[24]; unsigned value; };
struct Field0040eed9_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0040eed9_00533214;
extern "C" unsigned fn0040eed9_0047F002(unsigned);
struct RetailRecord0040eed9 {
    void operation0040eed9Void(unsigned arg1);
};
void RetailRecord0040eed9::operation0040eed9Void(unsigned arg1)
{
    Frame40eed9 frame;
    fn0040eed9_0047F002(((Field0040eed9_257_unsigned*)(this))->value);
    frame.local16 = 185;
    frame.local8 = 521;
    if (0) {
    frame.local16 = 521;
    frame.local8 = 185;
}
    frame.local12 = 73;
    frame.local4 = 109;
    if (0) {
    frame.local12 = 109;
    frame.local4 = 73;
}
    if (0) {
    frame.local16 = 185;
    frame.local8 = 521;
    frame.local12 = 73;
    frame.local4 = 109;
}
    finishInlineOperation();
    ((Dispatch0040eed9Slot10Args4*)(((Field0040eed9_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local24), 0, 0, 0);
    ((Target0040eed9_0049E9EA*)(((Field0040eed9_257_unsigned*)(this))->value))->fn0040eed9_0049E9EA(frame.local16, frame.local12, frame.local8, frame.local4);
    if (arg1 != 0) {
        frame.local20 = ((Target0040eed9_004C13A0*)(global0040eed9_00533214))->fn0040eed9_004C13A0(0);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target0040eed9_004A1EFE*)(frame.local20))->fn0040eed9_004A1EFE((((Field0040eed9_20_unsigned*)(this))->value + 185), (((Field0040eed9_24_unsigned*)(this))->value + 73), ((Field0040eed9_257_unsigned*)(this))->value, frame.local16, frame.local12, frame.local8, frame.local4);
        ((Target0040eed9_004C1717*)(global0040eed9_00533214))->fn0040eed9_004C1717();
    }
}

#endif

#if RETAIL_ROUTINE == 0x411516
static inline void finishInlineOperation() { return; }
struct Frame411516 {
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
struct Dispatch00411516Slot10Args4 {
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
struct Target00411516_0049E9EA { unsigned fn00411516_0049E9EA(unsigned, unsigned, unsigned, unsigned); };
struct Field00411516_257_unsigned { char prefix[257]; unsigned value; };
struct Field00411516_88_unsigned { char prefix[88]; unsigned value; };
struct Field00411516_1260_unsigned { char prefix[1260]; unsigned value; };
struct RetailRecord00411516 {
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
    unsigned fn00411516_004125E9();
    unsigned fn00411516_004124B5();
    void operation00411516Void();
};
void RetailRecord00411516::operation00411516Void()
{
    Frame411516 frame;
    frame.local16 = 32;
    frame.local8 = 76;
    if (0) {
    frame.local16 = 76;
    frame.local8 = 32;
}
    frame.local12 = 314;
    frame.local4 = 458;
    if (0) {
    frame.local12 = 458;
    frame.local4 = 314;
}
    if (0) {
    frame.local16 = 32;
    frame.local8 = 76;
    frame.local12 = 314;
    frame.local4 = 458;
}
    finishInlineOperation();
    fn00411516_004125E9();
    slot60(frame.local16, frame.local12, frame.local8, frame.local4);
    frame.local48 = ((Field00411516_257_unsigned*)(this))->value;
    frame.local44 = ((Field00411516_88_unsigned*)(frame.local48))->value;
    ((Field00411516_88_unsigned*)(frame.local48))->value = 1;
    finishInlineOperation();
    if ((int)((Field00411516_1260_unsigned*)(this))->value < (int)145) {
        finishInlineOperation();
        frame.local36 = (((frame.local12 + 145) - ((Field00411516_1260_unsigned*)(this))->value) - 1);
        frame.local4 = frame.local36;
        finishInlineOperation();
        ((Dispatch00411516Slot10Args4*)(((Field00411516_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local20), 0, 0, 0);
        ((Target00411516_0049E9EA*)(((Field00411516_257_unsigned*)(this))->value))->fn00411516_0049E9EA(frame.local16, frame.local12, frame.local8, frame.local4);
    }
    if (((Field00411516_1260_unsigned*)(this))->value != 0) {
        if ((int)((Field00411516_1260_unsigned*)(this))->value > (int)90) {
            ((Dispatch00411516Slot10Args4*)(((Field00411516_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local24), 0, 192, 0);
        } else {
            if ((int)((Field00411516_1260_unsigned*)(this))->value > (int)50) {
                ((Dispatch00411516Slot10Args4*)(((Field00411516_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local28), 255, 255, 0);
            } else {
                ((Dispatch00411516Slot10Args4*)(((Field00411516_257_unsigned*)(this))->value))->invoke((unsigned)&(frame.local32), 255, 0, 0);
            }
        }
        frame.local40 = (459 - ((Field00411516_1260_unsigned*)(this))->value);
        frame.local12 = frame.local40;
        finishInlineOperation();
        frame.local4 = 458;
        finishInlineOperation();
        ((Target00411516_0049E9EA*)(((Field00411516_257_unsigned*)(this))->value))->fn00411516_0049E9EA(frame.local16, frame.local12, frame.local8, frame.local4);
    }
    fn00411516_004124B5();
}

#endif

#if RETAIL_ROUTINE == 0x40f01b
static inline void finishInlineOperation() { return; }
struct Frame40f01b {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0040f01b_004C13A0 { unsigned fn0040f01b_004C13A0(unsigned); };
struct Target0040f01b_004A1EFE { unsigned fn0040f01b_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target0040f01b_004C1717 { unsigned fn0040f01b_004C1717(); };
struct Field0040f01b_257_unsigned { char prefix[257]; unsigned value; };
struct Field0040f01b_24_unsigned { char prefix[24]; unsigned value; };
struct Field0040f01b_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0040f01b_00533214;
struct RetailRecord0040f01b {
    void operation0040f01bVoid(unsigned arg1);
};
void RetailRecord0040f01b::operation0040f01bVoid(unsigned arg1)
{
    Frame40f01b frame;
    if (arg1 != 0) {
        frame.local16 = 34;
        frame.local8 = 52;
        if (0) {
        frame.local16 = 52;
        frame.local8 = 34;
}
        frame.local12 = 144;
        frame.local4 = 426;
        if (0) {
        frame.local12 = 426;
        frame.local4 = 144;
}
        if (0) {
        frame.local16 = 34;
        frame.local8 = 52;
        frame.local12 = 144;
        frame.local4 = 426;
}
        finishInlineOperation();
        frame.local20 = ((Target0040f01b_004C13A0*)(global0040f01b_00533214))->fn0040f01b_004C13A0(0);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target0040f01b_004A1EFE*)(frame.local20))->fn0040f01b_004A1EFE((((Field0040f01b_20_unsigned*)(this))->value + 34), (((Field0040f01b_24_unsigned*)(this))->value + 144), ((Field0040f01b_257_unsigned*)(this))->value, frame.local16, frame.local12, frame.local8, frame.local4);
        ((Target0040f01b_004C1717*)(global0040f01b_00533214))->fn0040f01b_004C1717();
    }
}

#endif

#if RETAIL_ROUTINE == 0x469098
static inline void finishInlineOperation() { return; }
struct Frame469098 {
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
extern "C" unsigned char data00469098_534190[];
extern "C" unsigned char data00469098_5341a8[];
extern "C" unsigned char data00469098_5341c0[];
extern "C" unsigned char data00469098_5341d8[];
struct Target00469098_004A1EFE { unsigned fn00469098_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target00469098_004C13A0 { unsigned fn00469098_004C13A0(unsigned); };
struct Target00469098_004C1717 { unsigned fn00469098_004C1717(); };
struct Field00469098_5419_unsigned { char prefix[5419]; unsigned value; };
struct Field00469098_257_unsigned { char prefix[257]; unsigned value; };
struct Field00469098_261_unsigned { char prefix[261]; unsigned value; };
struct Field00469098_24_unsigned { char prefix[24]; unsigned value; };
struct Field00469098_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global00469098_00533214;
struct RetailRecord00469098 {
    unsigned fn00469098_00469296(unsigned, unsigned, unsigned, unsigned);
    void operation00469098Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00469098::operation00469098Void(unsigned arg1, unsigned arg2)
{
    Frame469098 frame;
    frame.local56 = (unsigned)data00469098_534190;
    frame.local52 = (unsigned)data00469098_5341a8;
    frame.local48 = (unsigned)data00469098_5341c0;
    frame.local20 = 131;
    frame.local12 = 491;
    if (0) {
    frame.local20 = 491;
    frame.local12 = 131;
}
    frame.local16 = 0;
    frame.local8 = 479;
    if (0) {
    frame.local16 = 479;
    frame.local8 = 0;
}
    if (0) {
    frame.local20 = 131;
    frame.local12 = 491;
    frame.local16 = 0;
    frame.local8 = 479;
}
    finishInlineOperation();
    if (((Field00469098_5419_unsigned*)(this))->value == arg1) {
        return;
    }
    ((Field00469098_5419_unsigned*)(this))->value = arg1;
    finishInlineOperation();
    finishInlineOperation();
    ((Target00469098_004A1EFE*)(((Field00469098_261_unsigned*)(this))->value))->fn00469098_004A1EFE(frame.local20, frame.local16, ((Field00469098_257_unsigned*)(this))->value, frame.local20, frame.local16, frame.local12, frame.local8);
    if (((Field00469098_5419_unsigned*)(this))->value != 0xffffffffu) {
        frame.local4 = ((unsigned*)&(frame.local56))[((Field00469098_5419_unsigned*)(this))->value];
        frame.local24 = (unsigned)data00469098_5341d8;
        frame.local40 = 0;
        for (; (int)frame.local40 < (int)24; ++frame.local40) {
            frame.local32 = (short)(*(unsigned short*)(frame.local24));
            frame.local24 += 2;
            frame.local36 = (short)(*(unsigned short*)(frame.local24));
            frame.local24 += 2;
            frame.local44 = (signed char)(*(unsigned char*)(frame.local4));
            ++frame.local4;
            if (frame.local44 != 0xffffffffu) {
                fn00469098_00469296(((Field00469098_261_unsigned*)(this))->value, frame.local32, frame.local36, frame.local44);
            }
        }
    }
    if (arg2 != 0) {
        frame.local28 = ((Target00469098_004C13A0*)(global00469098_00533214))->fn00469098_004C13A0(0);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Target00469098_004A1EFE*)(frame.local28))->fn00469098_004A1EFE((((Field00469098_20_unsigned*)(this))->value + frame.local20), (((Field00469098_24_unsigned*)(this))->value + frame.local16), ((Field00469098_261_unsigned*)(this))->value, frame.local20, frame.local16, frame.local12, frame.local8);
        ((Target00469098_004C1717*)(global00469098_00533214))->fn00469098_004C1717();
    }
}

#endif
