#pragma pack(1)
#if RETAIL_ROUTINE == 0x42d2b2
static inline void finishInlineOperation() { return; }
struct Frame42d2b2 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0042d2b2Slot42Args1 {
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
struct Target0042d2b2_004BABD8 { unsigned fn0042d2b2_004BABD8(); };
struct Dispatch0042d2b2Slot41Args0 {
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
struct Target0042d2b2_004BAD71 { unsigned fn0042d2b2_004BAD71(); };
struct Target0042d2b2_0040487E { unsigned fn0042d2b2_0040487E(unsigned, unsigned); };
struct Field0042d2b2_7_unsigned { char prefix[7]; unsigned value; };
struct Indexed0042d2b2_213_unsignedchar { char prefix[213]; unsigned char value[1]; };
struct Field0042d2b2_172_unsigned { char prefix[172]; unsigned value; };
struct Field0042d2b2_33_unsignedchar { char prefix[33]; unsigned char value; };
struct Field0042d2b2_184_unsigned { char prefix[184]; unsigned value; };
struct Field0042d2b2_34_unsignedchar { char prefix[34]; unsigned char value; };
struct Field0042d2b2_32_unsignedchar { char prefix[32]; unsigned char value; };
extern "C" unsigned global0042d2b2_00533234;
extern "C" unsigned global0042d2b2_00533220;
struct RetailRecord0042d2b2 {
    void operation0042d2b2Void(unsigned arg1);
};
void RetailRecord0042d2b2::operation0042d2b2Void(unsigned arg1)
{
    Frame42d2b2 frame;
    frame.local4 = global0042d2b2_00533234;
    ((Field0042d2b2_7_unsigned*)(frame.local4))->value = (arg1 + 1);
    finishInlineOperation();
    switch (((Indexed0042d2b2_213_unsignedchar*)((arg1 * 82)))->value[((unsigned)this)]) {
        case 1: 
        ((Dispatch0042d2b2Slot42Args1*)(((Field0042d2b2_172_unsigned*)(global0042d2b2_00533220))->value))->invoke(1);
        ((Target0042d2b2_004BABD8*)(((Field0042d2b2_172_unsigned*)(global0042d2b2_00533220))->value))->fn0042d2b2_004BABD8();
        ((Dispatch0042d2b2Slot41Args0*)(((Field0042d2b2_172_unsigned*)(global0042d2b2_00533220))->value))->invoke();
        ((Target0042d2b2_004BAD71*)(((Field0042d2b2_172_unsigned*)(global0042d2b2_00533220))->value))->fn0042d2b2_004BAD71();
        ((Target0042d2b2_0040487E*)(((Field0042d2b2_172_unsigned*)(global0042d2b2_00533220))->value))->fn0042d2b2_0040487E(1, 1);
        frame.local12 = global0042d2b2_00533234;
        ((Field0042d2b2_33_unsignedchar*)(frame.local12))->value = 1;
        finishInlineOperation();
        break;
        case 2: 
        ((Dispatch0042d2b2Slot42Args1*)(((Field0042d2b2_184_unsigned*)(global0042d2b2_00533220))->value))->invoke(1);
        ((Target0042d2b2_004BABD8*)(((Field0042d2b2_184_unsigned*)(global0042d2b2_00533220))->value))->fn0042d2b2_004BABD8();
        ((Dispatch0042d2b2Slot41Args0*)(((Field0042d2b2_184_unsigned*)(global0042d2b2_00533220))->value))->invoke();
        ((Target0042d2b2_004BAD71*)(((Field0042d2b2_184_unsigned*)(global0042d2b2_00533220))->value))->fn0042d2b2_004BAD71();
        ((Target0042d2b2_0040487E*)(((Field0042d2b2_184_unsigned*)(global0042d2b2_00533220))->value))->fn0042d2b2_0040487E(1, 1);
        frame.local16 = global0042d2b2_00533234;
        ((Field0042d2b2_34_unsignedchar*)(frame.local16))->value = 1;
        finishInlineOperation();
        break;
        default: 
        block42d410: ;
        frame.local8 = global0042d2b2_00533234;
        ((Field0042d2b2_32_unsignedchar*)(frame.local8))->value = 1;
        finishInlineOperation();
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4e805c
struct Field004e805c_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord004e805c {
    void operation004e805cVoid();
};
void RetailRecord004e805c::operation004e805cVoid()
{
    short local4;
    local4 = (unsigned short)(*(unsigned short*)(((Field004e805c_4_unsigned*)(this))->value));
    ((Field004e805c_4_unsigned*)(this))->value += 2;
    local4 = (unsigned short)(((((unsigned short)local4 >> 8) & 255) + ((unsigned short)local4 << 8)));
    ((Field004e805c_4_unsigned*)(this))->value += ((unsigned short)local4 - 2);
}

#endif

#if RETAIL_ROUTINE == 0x50136f
struct Target0050136f_00509E77 { unsigned fn0050136f_00509E77(); };
struct Field0050136f_60_unsigned { char prefix[60]; unsigned value; };
struct Field0050136f_64_unsigned { char prefix[64]; unsigned value; };
struct Field0050136f_128_unsigned { char prefix[128]; unsigned value; };
struct RetailRecord0050136f {
    unsigned operation0050136fResult(unsigned arg1);
};
unsigned RetailRecord0050136f::operation0050136fResult(unsigned arg1)
{
    unsigned local4;
    local4 = ((arg1 - ((Field0050136f_60_unsigned*)(this))->value) - ((Field0050136f_64_unsigned*)(this))->value);
    if ((int)local4 < (int)0) {
        return (unsigned)(0xffffffffu);
    }
    return (unsigned)(((Target0050136f_00509E77*)(((local4 * 44) + ((Field0050136f_128_unsigned*)(this))->value)))->fn0050136f_00509E77());
}

#endif
