#pragma pack(1)
#if RETAIL_ROUTINE == 0x43f516
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Target0043f516_004CC6B3 { unsigned fn0043f516_004CC6B3(unsigned, unsigned); };
struct Field0043f516_8_unsigned { char prefix[8]; unsigned value; };
struct Field0043f516_48_unsigned { char prefix[48]; unsigned value; };
struct Field0043f516_32_unsigned { char prefix[32]; unsigned value; };
struct Field0043f516_24_unsigned { char prefix[24]; unsigned value; };
struct Field0043f516_28_unsigned { char prefix[28]; unsigned value; };
struct Field0043f516_20_unsigned { char prefix[20]; unsigned value; };
struct Field0043f516_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global0043f516_00533214;
extern "C" unsigned fn0043f516_00401730(unsigned);
extern "C" unsigned fn0043f516_0050EE40(unsigned);
struct RetailRecord0043f516 {
    unsigned fn0043f516_004BE5E5(unsigned);
    unsigned fn0043f516_004BC080(unsigned);
    unsigned fn0043f516_0043E824(unsigned);
    void operation0043f516Void(unsigned arg1);
};
void RetailRecord0043f516::operation0043f516Void(unsigned arg1)
{
    unsigned local4;
    if (!InputEnabled()) return;
    switch (arg1) {
        case 9: 
        fn0043f516_004BE5E5(arg1);
        finishInlineOperation();
        local4 = ((Field0043f516_8_unsigned*)(global0043f516_00533214))->value;
        finishInlineOperation();
        if (((Field0043f516_48_unsigned*)(local4))->value == ((unsigned)this)) {
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            ((Target0043f516_004CC6B3*)(((Field0043f516_212_unsigned*)(global0043f516_00533214))->value))->fn0043f516_004CC6B3((((Field0043f516_20_unsigned*)(local4))->value + ((int)((fn0043f516_00401730((((Field0043f516_28_unsigned*)(local4))->value - ((Field0043f516_20_unsigned*)(local4))->value)) + 1)) / 2)), (((Field0043f516_24_unsigned*)(local4))->value + ((int)((fn0043f516_00401730((((Field0043f516_32_unsigned*)(local4))->value - ((Field0043f516_24_unsigned*)(local4))->value)) + 1)) / 2)));
        }
        break;
        case 27: 
        fn0043f516_004BC080(0);
        break;
        default: 
        block43f600: ;
        fn0043f516_0043E824(arg1);
        if (fn0043f516_0050EE40(arg1) != 0) {
            fn0043f516_004BE5E5(arg1);
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x426cc8
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Field00426cc8_218_unsigned { char prefix[218]; unsigned value; };
struct Indexed00426cc8_28_unsignedchar { char prefix[28]; unsigned char value[1]; };
struct Field00426cc8_210_unsigned { char prefix[210]; unsigned value; };
struct RetailRecord00426cc8 {
    unsigned fn00426cc8_00424B0C(unsigned, unsigned);
    unsigned fn00426cc8_00426D5C(unsigned, unsigned);
    void operation00426cc8Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00426cc8::operation00426cc8Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (!InputEnabled()) return;
    fn00426cc8_00424B0C(arg1, arg2);
    if (((Field00426cc8_218_unsigned*)(((unsigned)this)))->value != 0xffffffffu) {
        local4 = (signed char)(((Indexed00426cc8_28_unsignedchar*)(((Field00426cc8_218_unsigned*)(((unsigned)this)))->value))->value[((unsigned)this)]);
        if (local4 != 0xffffffffu) {
            if (((Field00426cc8_210_unsigned*)(((unsigned)this)))->value != local4) {
                finishInlineOperation();
                ((Field00426cc8_210_unsigned*)(((unsigned)this)))->value = local4;
                fn00426cc8_00426D5C(1, 0xffffffffu);
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x431f52
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Target00431f52_004C1AF9 { unsigned fn00431f52_004C1AF9(unsigned, unsigned); };
struct Target00431f52_004C12ED { unsigned fn00431f52_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00431f52Slot14Args2 {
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
struct Field00431f52_4300_unsignedchar { char prefix[4300]; unsigned char value; };
struct Field00431f52_24_unsigned { char prefix[24]; unsigned value; };
struct Field00431f52_20_unsigned { char prefix[20]; unsigned value; };
struct Field00431f52_37_unsignedchar { char prefix[37]; unsigned char value; };
extern "C" unsigned global00431f52_00533214;
struct RetailRecord00431f52 {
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
    unsigned fn00431f52_00430B48(unsigned);
    unsigned fn00431f52_0042FFBE(unsigned, unsigned);
    void operation00431f52Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00431f52::operation00431f52Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    if (((Field00431f52_4300_unsignedchar*)(((unsigned)this)))->value != 0) {
        fn00431f52_00430B48(0);
    }
    if (!InputEnabled()) return;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    local4 = fn00431f52_0042FFBE((arg1 - ((Field00431f52_20_unsigned*)(((unsigned)this)))->value), (arg2 - ((Field00431f52_24_unsigned*)(((unsigned)this)))->value));
    if (local4 != 0) {
        if (((unsigned char)(((Field00431f52_37_unsignedchar*)(local4))->value) & 64) != 0) {
            local4 = 0;
        }
    }
    if (local4 != 0) {
        slot61(local4, arg1, arg2);
        finishInlineOperation();
        finishInlineOperation();
    } else {
        ((Target00431f52_004C1AF9*)(global00431f52_00533214))->fn00431f52_004C1AF9(0, 0);
        local8 = ((Target00431f52_004C12ED*)(global00431f52_00533214))->fn00431f52_004C12ED((unsigned)((unsigned)this), arg1, arg2);
        if (local8 != 0) {
            if ((((unsigned)this) * 1) != local8) {
                ((Dispatch00431f52Slot14Args2*)(local8))->invoke(arg1, arg2);
            }
        }
        ((Target00431f52_004C1AF9*)(global00431f52_00533214))->fn00431f52_004C1AF9((unsigned)((unsigned)this), 1);
        slot43();
    }
}

#endif

#if RETAIL_ROUTINE == 0x43208f
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Target0043208f_004C1AF9 { unsigned fn0043208f_004C1AF9(unsigned, unsigned); };
struct Target0043208f_004C12ED { unsigned fn0043208f_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch0043208fSlot15Args2 {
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
struct Field0043208f_1348_unsigned { char prefix[1348]; unsigned value; };
extern "C" unsigned global0043208f_00533214;
struct RetailRecord0043208f {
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
    unsigned fn0043208f_0042FD53(unsigned, unsigned);
    void operation0043208fVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0043208f::operation0043208fVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (!InputEnabled()) return;
    if (((Field0043208f_1348_unsigned*)(((unsigned)this)))->value != 0) {
        fn0043208f_0042FD53(arg1, arg2);
    } else {
        ((Target0043208f_004C1AF9*)(global0043208f_00533214))->fn0043208f_004C1AF9(0, 0);
        local4 = ((Target0043208f_004C12ED*)(global0043208f_00533214))->fn0043208f_004C12ED((unsigned)((unsigned)this), arg1, arg2);
        if (local4 != 0) {
            if (local4 != ((unsigned)this)) {
                ((Dispatch0043208fSlot15Args2*)(local4))->invoke(arg1, arg2);
            }
        }
        ((Target0043208f_004C1AF9*)(global0043208f_00533214))->fn0043208f_004C1AF9((unsigned)((unsigned)this), 1);
        slot43();
    }
}

#endif

#if RETAIL_ROUTINE == 0x4398e3
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Frame4398e3 {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target004398e3_004C13A0 { unsigned fn004398e3_004C13A0(unsigned); };
struct Target004398e3_00426D5C { unsigned fn004398e3_00426D5C(unsigned, unsigned); };
struct Target004398e3_004C1717 { unsigned fn004398e3_004C1717(); };
struct Target004398e3_00424B0C { unsigned fn004398e3_00424B0C(unsigned, unsigned); };
struct Target004398e3_004C1DC7 { unsigned fn004398e3_004C1DC7(unsigned, unsigned, unsigned); };
struct Field004398e3_324_unsigned { char prefix[324]; unsigned value; };
struct Field004398e3_292_unsigned { char prefix[292]; unsigned value; };
struct Field004398e3_288_unsigned { char prefix[288]; unsigned value; };
struct Field004398e3_284_unsigned { char prefix[284]; unsigned value; };
struct Field004398e3_280_unsigned { char prefix[280]; unsigned value; };
struct Field004398e3_276_unsigned { char prefix[276]; unsigned value; };
struct Field004398e3_144_unsigned { char prefix[144]; unsigned value; };
struct Field004398e3_148_unsigned { char prefix[148]; unsigned value; };
struct Field004398e3_296_unsigned { char prefix[296]; unsigned value; };
struct Field004398e3_300_unsigned { char prefix[300]; unsigned value; };
extern "C" unsigned global004398e3_005313B8;
extern "C" unsigned global004398e3_00558AC4;
extern "C" unsigned global004398e3_00533214;
extern "C" unsigned short global004398e3_0055C815;
extern "C" unsigned global004398e3_005300B8;
extern "C" unsigned fn004398e3_0043DBCA();
struct RetailRecord004398e3 {
    unsigned fn004398e3_00438954(unsigned);
    unsigned fn004398e3_00438609();
    unsigned fn004398e3_00438868(unsigned);
    unsigned fn004398e3_00438AFE();
    unsigned fn004398e3_00406452(unsigned, unsigned);
    void operation004398e3Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004398e3::operation004398e3Void(unsigned arg1, unsigned arg2)
{
    Frame4398e3 frame;
    if (!InputEnabled()) return;
    finishInlineOperation();
    if (global004398e3_005313B8 != 0) {
        fn004398e3_0043DBCA();
    }
    if (((Field004398e3_324_unsigned*)(this))->value != 0) {
        frame.local4 = (((Field004398e3_292_unsigned*)(this))->value - (((Field004398e3_288_unsigned*)(this))->value - arg2));
        if ((int)frame.local4 < (int)0) {
            frame.local4 = 0;
        }
        if ((int)frame.local4 > (int)global004398e3_00558AC4) {
            frame.local4 = global004398e3_00558AC4;
        }
        if (((Field004398e3_284_unsigned*)(this))->value != frame.local4) {
            frame.local8 = ((Target004398e3_004C13A0*)(global004398e3_00533214))->fn004398e3_004C13A0((unsigned)this);
            frame.local12 = ((Field004398e3_280_unsigned*)(this))->value;
            ((Field004398e3_280_unsigned*)(this))->value = ((int)((((Field004398e3_276_unsigned*)(this))->value * frame.local4)) / (int)(global004398e3_00558AC4));
            if (((Field004398e3_276_unsigned*)(this))->value == ((Field004398e3_280_unsigned*)(this))->value) {
                --((Field004398e3_280_unsigned*)(this))->value;
            }
            frame.local20 = ((Field004398e3_280_unsigned*)(this))->value;
            global004398e3_0055C815 = (unsigned short)(frame.local20);
            finishInlineOperation();
            fn004398e3_00438954(frame.local8);
            ((Field004398e3_284_unsigned*)(this))->value = frame.local4;
            fn004398e3_00438609();
            fn004398e3_00438868(frame.local8);
            if (((Field004398e3_280_unsigned*)(this))->value != frame.local12) {
                finishInlineOperation();
                if ((((Field004398e3_144_unsigned*)(this))->value == 5) || (((Field004398e3_144_unsigned*)(this))->value == 6)) {
                    frame.local24 = 1;
                } else {
                    frame.local24 = 0;
                }
                finishInlineOperation();
                ((Target004398e3_00426D5C*)(global004398e3_005300B8))->fn004398e3_00426D5C((((Field004398e3_148_unsigned*)(this))->value | frame.local24), 0xffffffffu);
            }
            ((Target004398e3_004C1717*)(global004398e3_00533214))->fn004398e3_004C1717();
        }
        return;
    }
    frame.local16 = ((Target004398e3_00424B0C*)(global004398e3_005300B8))->fn004398e3_00424B0C(arg1, arg2);
    if (((Field004398e3_296_unsigned*)(this))->value != frame.local16) {
        ((Field004398e3_296_unsigned*)(this))->value = frame.local16;
        fn004398e3_00438AFE();
        if (frame.local16 != 0xffffffffu) {
            ((Target004398e3_004C1DC7*)(global004398e3_00533214))->fn004398e3_004C1DC7(100, 21, (unsigned)this);
            ((Field004398e3_300_unsigned*)(this))->value = 1;
        }
    }
    fn004398e3_00406452(arg1, arg2);
}

#endif

#if RETAIL_ROUTINE == 0x42f5af
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Field0042f5af_308_unsigned { char prefix[308]; unsigned value; };
struct Field0042f5af_304_unsigned { char prefix[304]; unsigned value; };
struct Field0042f5af_4305_unsigned { char prefix[4305]; unsigned value; };
struct Field0042f5af_4309_unsigned { char prefix[4309]; unsigned value; };
extern "C" unsigned char global0042f5af_0055B779;
extern "C" unsigned char global0042f5af_0055B8DF;
struct RetailRecord0042f5af {
    unsigned fn0042f5af_004BC080(unsigned);
    void operation0042f5afVoid(unsigned arg1);
};
void RetailRecord0042f5af::operation0042f5afVoid(unsigned arg1)
{
    if (!InputEnabled()) return;
    finishInlineOperation();
    if (global0042f5af_0055B779 == 1) {
        return;
    }
    if (*(unsigned char*)((1 * 1) * ((Field0042f5af_308_unsigned*)(this))->value + (((Field0042f5af_304_unsigned*)(this))->value)) == arg1) {
        ++((Field0042f5af_308_unsigned*)(this))->value;
    } else {
        if (*(unsigned char*)(((Field0042f5af_304_unsigned*)(this))->value) == arg1) {
            ((Field0042f5af_308_unsigned*)(this))->value = 1;
        } else {
            ((Field0042f5af_308_unsigned*)(this))->value = 0;
        }
    }
    if (*(unsigned char*)((1 * 1) * ((Field0042f5af_308_unsigned*)(this))->value + (((Field0042f5af_304_unsigned*)(this))->value)) == 0) {
        global0042f5af_0055B8DF = 3;
        finishInlineOperation();
        ((Field0042f5af_4305_unsigned*)(this))->value = 0;
        ((Field0042f5af_4309_unsigned*)(this))->value = 0;
        finishInlineOperation();
        finishInlineOperation();
        fn0042f5af_004BC080(0);
    }
}

#endif

#if RETAIL_ROUTINE == 0x470584
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Field00470584_1348_unsigned { char prefix[1348]; unsigned value; };
struct Field00470584_6671_unsigned { char prefix[6671]; unsigned value; };
struct Field00470584_6679_unsigned { char prefix[6679]; unsigned value; };
struct Field00470584_6695_unsigned { char prefix[6695]; unsigned value; };
struct Field00470584_136_unsignedchar { char prefix[136]; unsigned char value; };
extern "C" unsigned char global00470584_0055B8DF;
struct RetailRecord00470584 {
    unsigned fn00470584_0043208F(unsigned, unsigned);
    unsigned fn00470584_00470E6C();
    unsigned fn00470584_004BC080(unsigned);
    void operation00470584Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00470584::operation00470584Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    if (!InputEnabled()) return;
    finishInlineOperation();
    if (global00470584_0055B8DF == 1) {
        return;
    }
    local4 = ((Field00470584_1348_unsigned*)(this))->value;
    ((Field00470584_6671_unsigned*)(this))->value = 1;
    fn00470584_0043208F(arg1, arg2);
    ((Field00470584_6671_unsigned*)(this))->value = 0;
    if (local4 != 0) {
        if (((Field00470584_1348_unsigned*)(this))->value == 0) {
            fn00470584_00470E6C();
            if (((Field00470584_6679_unsigned*)(this))->value == 2) {
                local8 = ((Field00470584_6695_unsigned*)(this))->value;
                ((Field00470584_136_unsignedchar*)(local8))->value = (unsigned char)(((unsigned char)(((Field00470584_136_unsignedchar*)(local8))->value) | 2));
                finishInlineOperation();
                fn00470584_004BC080(0);
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x48f26f
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Field0048f26f_506_unsignedchar { char prefix[506]; unsigned char value; };
struct Field0048f26f_505_unsignedchar { char prefix[505]; unsigned char value; };
struct RetailRecord0048f26f {
    unsigned fn0048f26f_004BC080(unsigned);
    unsigned fn0048f26f_0049081D();
    unsigned fn0048f26f_0048CC6F(unsigned);
    void operation0048f26fVoid(unsigned arg1);
};
void RetailRecord0048f26f::operation0048f26fVoid(unsigned arg1)
{
    if (((Field0048f26f_506_unsignedchar*)(this))->value != 0) {
        if (arg1 == 27) {
            fn0048f26f_004BC080(0);
        } else {
            fn0048f26f_0049081D();
        }
        return;
    }
    if (!InputEnabled()) return;
    switch (arg1) {
        case 27: 
        fn0048f26f_004BC080(0);
        break;
        default: 
        block48f2dd: ;
        if (((Field0048f26f_505_unsignedchar*)(this))->value == 0) {
            fn0048f26f_0048CC6F(arg1);
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4930f4
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Frame4930f4 {
    unsigned local4;
};
struct Target004930f4_004C1AF9 { unsigned fn004930f4_004C1AF9(unsigned, unsigned); };
struct Target004930f4_004C12ED { unsigned fn004930f4_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch004930f4Slot23Args2 {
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
extern "C" unsigned global004930f4_00535618;
extern "C" unsigned global004930f4_00533214;
struct RetailRecord004930f4 {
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
    void operation004930f4Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004930f4::operation004930f4Void(unsigned arg1, unsigned arg2)
{
    Frame4930f4 frame;
    if (!InputEnabled()) return;
    if (global004930f4_00535618 != 0) {
        return;
    }
    ((Target004930f4_004C1AF9*)(global004930f4_00533214))->fn004930f4_004C1AF9(0, 0);
    frame.local4 = ((Target004930f4_004C12ED*)(global004930f4_00533214))->fn004930f4_004C12ED(((unsigned)this), arg1, arg2);
    if (frame.local4 != 0) {
        if (frame.local4 != ((unsigned)this)) {
            global004930f4_00535618 = 1;
            ((Dispatch004930f4Slot23Args2*)(frame.local4))->invoke(arg1, arg2);
            global004930f4_00535618 = 0;
        }
    }
    ((Target004930f4_004C1AF9*)(global004930f4_00533214))->fn004930f4_004C1AF9(((unsigned)this), 1);
    slot43();
}

#endif

#if RETAIL_ROUTINE == 0x431b60
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Field00431b60_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord00431b60 {
    unsigned fn00431b60_004BC080(unsigned);
    void operation00431b60Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00431b60::operation00431b60Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (!InputEnabled()) return;
    local4 = ((Field00431b60_36_unsigned*)(arg1))->value;
    finishInlineOperation();
    switch ((int)(local4)) {
        case 1: case 2: 
        fn00431b60_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x46965e
static inline int InputEnabled(){return 1;}
static inline void finishInlineOperation() { return; }
struct Field0046965e_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord0046965e {
    unsigned fn0046965e_004BC080(unsigned);
    void operation0046965eVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0046965e::operation0046965eVoid(unsigned arg1, unsigned arg2)
{
    if (!InputEnabled()) return;
    finishInlineOperation();
    switch ((int)(((Field0046965e_36_unsigned*)(arg1))->value)) {
        case 1: case 2: 
        if (arg2 == 100) {
            fn0046965e_004BC080(0);
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4745da
inline int Disabled(){return 0;} inline void Mark(){return;} struct DialogEvent { char prefix[36];int kind;int Kind(){return kind;} };
struct InputDialog { void EndDialog(int); void Dispatch(DialogEvent*,int); };void InputDialog::Dispatch(DialogEvent* e,int unused){if(Disabled()) return; Mark(); switch(e->kind){case 1:case 2:EndDialog(0);break; }}
#endif

#if RETAIL_ROUTINE == 0x500f56
struct TrackEntry {char prefix[20]; unsigned value; char rest[20];};
inline void Enter(){return;} struct TrackIndex {char prefix[60];int start,skip;char middle[60];TrackEntry* entries; TrackEntry* GetEntries(){return entries;} unsigned Read(int i){return (entries+i)->value;} unsigned Get(int);};
unsigned TrackIndex::Get(int pos){int index=pos-start-skip;if(index<0)return 0;{Enter(); return entries[index].value;}}
#endif

#if RETAIL_ROUTINE == 0x41b300
struct SourceSlot {char bytes[88];};
struct SceneStream {char prefix[437];char* output;char middle[830];SourceSlot source[3]; void Prepare(); void Write();};
void SceneStream::Write(){ int i; char* dst; Prepare(); dst=output+1; for(i=0;i<3;++i){dst[0] = source[i].bytes[0]; dst++;}  }
#endif
