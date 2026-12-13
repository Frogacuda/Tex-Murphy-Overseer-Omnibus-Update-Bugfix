#pragma pack(1)
#if RETAIL_ROUTINE == 0x41b046
static inline void finishInlineOperation() { return; }
struct Field0041b046_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord0041b046 {
    unsigned fn0041b046_004BC080(unsigned);
    void operation0041b046Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0041b046::operation0041b046Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field0041b046_36_unsigned*)(arg1))->value) {
        case 1: 
        if (arg2 == 100) {
            fn0041b046_004BC080(0);
        }
        break;
        default: break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x440555
static inline void finishInlineOperation() { return; }
struct Frame440555 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00440555_24_unsignedchar { char prefix[24]; unsigned char value; };
struct Field00440555_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned char global00440555_0055B8DF;
struct RetailRecord00440555 {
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
    virtual unsigned slot56(unsigned, unsigned);
    unsigned fn00440555_004BC080(unsigned);
    void operation00440555Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00440555::operation00440555Void(unsigned arg1, unsigned arg2)
{
    Frame440555 frame;
    switch ((int)arg1) {
        case 36903: 
        fn00440555_004BC080(0);
        break;
        case 36904: 
        frame.local4 = arg2;
        *(unsigned char*)&frame.local12 = (unsigned char)(((Field00440555_24_unsignedchar*)(frame.local4))->value);
        global00440555_0055B8DF = (unsigned char)(*(unsigned char*)&frame.local12);
        finishInlineOperation();
        break;
        case 36908: 
        frame.local8 = arg2;
        slot56((frame.local8 + 12), ((Field00440555_8_unsigned*)(frame.local8))->value);
        break;
        default: break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x486cf0
static inline void finishInlineOperation() { return; }
struct Frame486cf0 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00486cf0_1004_unsigned { char prefix[1004]; unsigned value; };
struct Field00486cf0_156_unsigned { char prefix[156]; unsigned value; };
struct Field00486cf0_68_unsigned { char prefix[68]; unsigned value; };
struct Field00486cf0_6_unsignedshort { char prefix[6]; unsigned short value; };
struct Field00486cf0_4_unsignedshort { char prefix[4]; unsigned short value; };
struct RetailRecord00486cf0 {
    unsigned fn00486cf0_00481533(unsigned, unsigned);
    void operation00486cf0Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00486cf0::operation00486cf0Void(unsigned arg1, unsigned arg2)
{
    Frame486cf0 frame;
    if (((Field00486cf0_1004_unsigned*)(this))->value == 0) {
        return;
    }
    frame.local16 = arg1;
    frame.local4 = (arg1 + 16);
    if (arg2 != 0) {
        finishInlineOperation();
        frame.local12 = ((Field00486cf0_68_unsigned*)(((Field00486cf0_156_unsigned*)(this))->value))->value;
        finishInlineOperation();
        ((Field00486cf0_68_unsigned*)(((Field00486cf0_156_unsigned*)(this))->value))->value = ((Field00486cf0_68_unsigned*)(arg2))->value;
    }
    frame.local8 = 0;
    for (; (int)(short)(((Field00486cf0_6_unsignedshort*)(frame.local16))->value) > (int)frame.local8; ++frame.local8) {
        switch ((int)((Field00486cf0_4_unsignedshort*)(frame.local4))->value) {
            case 4: 
            fn00486cf0_00481533((frame.local4 + 6), 2);
            break;
            case 11: 
            fn00486cf0_00481533((frame.local4 + 6), 0);
            break;
        default: break;
        }
        frame.local4 += *(unsigned*)(frame.local4);
    }
    if (arg2 != 0) {
        ((Field00486cf0_68_unsigned*)(((Field00486cf0_156_unsigned*)(this))->value))->value = frame.local12;
    }
}

#endif
