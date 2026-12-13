#pragma pack(1)
#if RETAIL_ROUTINE == 0x427365
struct Base00427365 {
    virtual ~Base00427365();
};
struct Target00427365_004C1C81 { unsigned fn00427365_004C1C81(unsigned, unsigned); };
extern "C" unsigned global00427365_00533214;
struct RetailRecord00427365 : Base00427365 {
    virtual ~RetailRecord00427365();
};
RetailRecord00427365::~RetailRecord00427365()
{
    ((Target00427365_004C1C81*)(global00427365_00533214))->fn00427365_004C1C81((unsigned)this, 0xffffffffu);
}

#endif

#if RETAIL_ROUTINE == 0x451fe2
struct Base00451fe2 {
    virtual ~Base00451fe2();
};
struct Target00451fe2_004C1C81 { unsigned fn00451fe2_004C1C81(unsigned, unsigned); };
struct Target00451fe2_004C1AF9 { unsigned fn00451fe2_004C1AF9(unsigned, unsigned); };
struct Field00451fe2_3231_unsignedchar { char prefix[3231]; unsigned char value; };
extern "C" unsigned global00451fe2_00533214;
struct RetailRecord00451fe2 : Base00451fe2 {
    virtual ~RetailRecord00451fe2();
};
RetailRecord00451fe2::~RetailRecord00451fe2()
{
    ((Target00451fe2_004C1C81*)(global00451fe2_00533214))->fn00451fe2_004C1C81((unsigned)this, 0xffffffffu);
    if (((unsigned char)(((Field00451fe2_3231_unsignedchar*)(this))->value) & 1) != 0) {
        ((Target00451fe2_004C1AF9*)(global00451fe2_00533214))->fn00451fe2_004C1AF9(0, 0);
    }
}

#endif

#if RETAIL_ROUTINE == 0x473a40
static inline void finishInlineOperation() { return; }
struct Base00473a40 {
    virtual ~Base00473a40();
};
extern "C" unsigned char data00473a40_55b718[];
struct Target00473a40_004C1C81 { unsigned fn00473a40_004C1C81(unsigned, unsigned); };
struct Target00473a40_004D426A { unsigned fn00473a40_004D426A(unsigned); };
struct Target00473a40_004D44C1 { unsigned fn00473a40_004D44C1(unsigned); };
struct Target00473a40_00444221 { unsigned fn00473a40_00444221(unsigned, unsigned); };
struct Field00473a40_1249_unsigned { char prefix[1249]; unsigned value; };
extern "C" unsigned global00473a40_00533214;
extern "C" unsigned global00473a40_0053321C;
extern "C" unsigned char global00473a40_0055B8DF;
struct RetailRecord00473a40 : Base00473a40 {
    virtual ~RetailRecord00473a40();
};
RetailRecord00473a40::~RetailRecord00473a40()
{
    ((Target00473a40_004C1C81*)(global00473a40_00533214))->fn00473a40_004C1C81((unsigned)this, 0xffffffffu);
    if (((Field00473a40_1249_unsigned*)(this))->value != 0) {
        ((Target00473a40_004D426A*)(global00473a40_0053321C))->fn00473a40_004D426A(((Field00473a40_1249_unsigned*)(this))->value);
        ((Target00473a40_004D44C1*)(global00473a40_0053321C))->fn00473a40_004D44C1(((Field00473a40_1249_unsigned*)(this))->value);
    }
    finishInlineOperation();
    if (((unsigned char)(global00473a40_0055B8DF) & 1) != 0) {
        ((Target00473a40_00444221*)((unsigned)data00473a40_55b718))->fn00473a40_00444221(52, 1);
    }
}

#endif

#if RETAIL_ROUTINE == 0x47a130
struct Base0047a130 {
    virtual ~Base0047a130();
    Base0047a130(unsigned, unsigned, unsigned);
};
struct Target0047a130_004D3836 { unsigned fn0047a130_004D3836(unsigned); };
struct Target0047a130_004D35AA { unsigned fn0047a130_004D35AA(unsigned, unsigned, unsigned); };
struct Target0047a130_004B0C81 { unsigned fn0047a130_004B0C81(unsigned); };
struct Field0047a130_144_unsigned { char prefix[144]; unsigned value; };
struct Field0047a130_132_unsigned { char prefix[132]; unsigned value; };
struct Field0047a130_136_unsignedchar { char prefix[136]; unsigned char value; };
struct Field0047a130_140_unsigned { char prefix[140]; unsigned value; };
struct Field0047a130_139_unsignedchar { char prefix[139]; unsigned char value; };
struct Field0047a130_138_unsignedchar { char prefix[138]; unsigned char value; };
struct Field0047a130_137_unsignedchar { char prefix[137]; unsigned char value; };
struct Field0047a130_178_unsigned { char prefix[178]; unsigned value; };
extern "C" unsigned global0047a130_0053321C;
struct RetailRecord0047a130 : Base0047a130 {
    virtual ~RetailRecord0047a130();
    RetailRecord0047a130(unsigned arg1, unsigned arg2);
};
RetailRecord0047a130::RetailRecord0047a130(unsigned arg1, unsigned arg2) : Base0047a130(arg1, arg2, 0)
{
    ((Field0047a130_144_unsigned*)(this))->value = arg1;
    ((Field0047a130_132_unsigned*)(this))->value = 0;
    ((Field0047a130_136_unsignedchar*)(this))->value = 0;
    ((Field0047a130_140_unsigned*)(this))->value = ((Target0047a130_004D3836*)(global0047a130_0053321C))->fn0047a130_004D3836(30008);
    ((Field0047a130_139_unsignedchar*)(this))->value = 0;
    ((Field0047a130_138_unsignedchar*)(this))->value = 0;
    ((Field0047a130_137_unsignedchar*)(this))->value = 0;
    ((Target0047a130_004D35AA*)(global0047a130_0053321C))->fn0047a130_004D35AA(61, ((unsigned)this + 148), 30);
    ((Field0047a130_178_unsigned*)(this))->value = ((Target0047a130_004B0C81*)(((Field0047a130_140_unsigned*)(this))->value))->fn0047a130_004B0C81(((unsigned)this + 148));
}

#endif

#if RETAIL_ROUTINE == 0x47a23d
struct Base0047a23d {
    virtual ~Base0047a23d();
};
struct Target0047a23d_004C1C81 { unsigned fn0047a23d_004C1C81(unsigned, unsigned); };
struct Target0047a23d_004D41F2 { unsigned fn0047a23d_004D41F2(unsigned); };
struct Field0047a23d_140_unsigned { char prefix[140]; unsigned value; };
extern "C" unsigned global0047a23d_00533214;
extern "C" unsigned global0047a23d_0053321C;
struct RetailRecord0047a23d : Base0047a23d {
    virtual ~RetailRecord0047a23d();
};
RetailRecord0047a23d::~RetailRecord0047a23d()
{
    ((Target0047a23d_004C1C81*)(global0047a23d_00533214))->fn0047a23d_004C1C81((unsigned)this, 0xffffffffu);
    ((Target0047a23d_004D41F2*)(global0047a23d_0053321C))->fn0047a23d_004D41F2(((Field0047a23d_140_unsigned*)(this))->value);
}

#endif

#if RETAIL_ROUTINE == 0x47ae25
struct Base0047ae25 {
    virtual ~Base0047ae25();
};
struct Target0047ae25_004C1C81 { unsigned fn0047ae25_004C1C81(unsigned, unsigned); };
extern "C" unsigned global0047ae25_00533214;
struct RetailRecord0047ae25 : Base0047ae25 {
    unsigned fn0047ae25_0047C4A5();
    virtual ~RetailRecord0047ae25();
};
RetailRecord0047ae25::~RetailRecord0047ae25()
{
    ((Target0047ae25_004C1C81*)(global0047ae25_00533214))->fn0047ae25_004C1C81((unsigned)this, 0xffffffffu);
    fn0047ae25_0047C4A5();
}

#endif

#if RETAIL_ROUTINE == 0x491a21
static inline void finishInlineOperation() { return; }
struct Base00491a21 {
    virtual ~Base00491a21();
};
struct Target00491a21_004C1C81 { unsigned fn00491a21_004C1C81(unsigned, unsigned); };
struct Target00491a21_004C1AF9 { unsigned fn00491a21_004C1AF9(unsigned, unsigned); };
struct Dispatch00491a21Slot8Args1 {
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
struct Field00491a21_1243_unsigned { char prefix[1243]; unsigned value; };
extern "C" unsigned global00491a21_00533214;
struct RetailRecord00491a21 : Base00491a21 {
    virtual ~RetailRecord00491a21();
};
RetailRecord00491a21::~RetailRecord00491a21()
{
    unsigned local4;
    unsigned local8;
    ((Target00491a21_004C1C81*)(global00491a21_00533214))->fn00491a21_004C1C81((unsigned)this, 0xffffffffu);
    ((Target00491a21_004C1AF9*)(global00491a21_00533214))->fn00491a21_004C1AF9(0, 0);
    if (((Field00491a21_1243_unsigned*)(this))->value != 0) {
        local8 = ((Field00491a21_1243_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Dispatch00491a21Slot8Args1*)(local4))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x410507
struct Frame410507 {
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
static inline void finishInlineOperation() { return; }
struct Base00410507 {
    virtual ~Base00410507();
};
struct Target00410507_004C1C81 { unsigned fn00410507_004C1C81(unsigned, unsigned); };
struct Target00410507_004CEC2E { unsigned fn00410507_004CEC2E(); };
struct Dispatch00410507Slot8Args1 {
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
struct Field00410507_212_unsigned { char prefix[212]; unsigned value; };
struct Field00410507_1311_unsigned { char prefix[1311]; unsigned value; };
struct Field00410507_1436_unsigned { char prefix[1436]; unsigned value; };
struct Field00410507_1404_unsigned { char prefix[1404]; unsigned value; };
struct Field00410507_2908_unsigned { char prefix[2908]; unsigned value; };
struct Indexed00410507_1243_unsigned { char prefix[1243]; unsigned value[1]; };
extern "C" unsigned global00410507_00533214;
extern "C" unsigned fn00410507_004242BB(unsigned);
struct RetailRecord00410507 : Base00410507 {
    virtual ~RetailRecord00410507();
};
RetailRecord00410507::~RetailRecord00410507()
{
    Frame410507 frame;
    ((Target00410507_004C1C81*)(global00410507_00533214))->fn00410507_004C1C81((unsigned)this, 0xffffffffu);
    ((Target00410507_004CEC2E*)(((Field00410507_212_unsigned*)(global00410507_00533214))->value))->fn00410507_004CEC2E();
    frame.local8 = ((Field00410507_1311_unsigned*)(this))->value;
    frame.local40 = frame.local8;
    fn00410507_004242BB(frame.local40);
    frame.local16 = ((Field00410507_1436_unsigned*)(this))->value;
    frame.local12 = frame.local16;
    if (frame.local12 != 0) {
        ((Dispatch00410507Slot8Args1*)(frame.local12))->invoke(1);
        finishInlineOperation();
    }
    frame.local24 = ((Field00410507_1404_unsigned*)(this))->value;
    frame.local20 = frame.local24;
    if (frame.local20 != 0) {
        ((Dispatch00410507Slot8Args1*)(frame.local20))->invoke(1);
        finishInlineOperation();
    }
    frame.local32 = ((Field00410507_2908_unsigned*)(this))->value;
    frame.local28 = frame.local32;
    if (frame.local28 != 0) {
        ((Dispatch00410507Slot8Args1*)(frame.local28))->invoke(1);
        finishInlineOperation();
    }
    frame.local4 = 3;
    for (; frame.local4 != 0; --frame.local4) {
        if (((Indexed00410507_1243_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local36 = ((Indexed00410507_1243_unsigned*)(this))->value[frame.local4];
            frame.local44 = frame.local36;
            fn00410507_004242BB(frame.local44);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x45a8b0
struct Frame45a8b0 {
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned char tail[16];
};
static inline void finishInlineOperation() { return; }
struct Base0045a8b0 {
    virtual ~Base0045a8b0();
    Base0045a8b0(unsigned);
};
extern "C" unsigned char data0045a8b0_5331e8[];
extern "C" unsigned char data0045a8b0_5331f8[];
struct Target0045a8b0_004A1A6C { unsigned fn0045a8b0_004A1A6C(unsigned, unsigned, unsigned); };
struct Dispatch0045a8b0Slot8Args1 {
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
struct Field0045a8b0_1242_unsignedchar { char prefix[1242]; unsigned char value; };
struct Field0045a8b0_257_unsigned { char prefix[257]; unsigned value; };
extern "C" unsigned fn0045a8b0_0050E460(unsigned, unsigned, unsigned);
extern "C" unsigned fn0045a8b0_0047EBE0(unsigned, unsigned);
struct RetailRecord0045a8b0 : Base0045a8b0 {
    virtual ~RetailRecord0045a8b0();
    RetailRecord0045a8b0(unsigned arg1);
};
RetailRecord0045a8b0::RetailRecord0045a8b0(unsigned arg1) : Base0045a8b0(18)
{
    Frame45a8b0 frame;
    if (((Field0045a8b0_1242_unsignedchar*)(this))->value != 0) {
        return;
    }
    fn0045a8b0_0050E460((unsigned)&(frame.local20), (unsigned)data0045a8b0_5331e8, arg1);
    frame.local24 = fn0045a8b0_0047EBE0((unsigned)data0045a8b0_5331f8, (unsigned)&(frame.local20));
    ((Target0045a8b0_004A1A6C*)(((Field0045a8b0_257_unsigned*)(this))->value))->fn0045a8b0_004A1A6C(368, 67, frame.local24);
    frame.local32 = frame.local24;
    frame.local28 = frame.local32;
    if (frame.local28 != 0) {
        ((Dispatch0045a8b0Slot8Args1*)(frame.local28))->invoke(1);
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x46b929
struct Frame46b929 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base0046b929 {
    virtual ~Base0046b929();
};
struct Target0046b929_004C1C81 { unsigned fn0046b929_004C1C81(unsigned, unsigned); };
struct Target0046b929_004D41F2 { unsigned fn0046b929_004D41F2(unsigned); };
struct Dispatch0046b929Slot8Args1 {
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
struct Target0046b929_00451BE2 { unsigned fn0046b929_00451BE2(); };
struct Field0046b929_265_unsigned { char prefix[265]; unsigned value; };
struct Field0046b929_257_unsigned { char prefix[257]; unsigned value; };
struct Field0046b929_15_unsignedchar { char prefix[15]; unsigned char value; };
extern "C" unsigned global0046b929_00533214;
extern "C" unsigned global0046b929_0053321C;
extern "C" unsigned global0046b929_00533234;
struct RetailRecord0046b929 : Base0046b929 {
    virtual ~RetailRecord0046b929();
};
RetailRecord0046b929::~RetailRecord0046b929()
{
    Frame46b929 frame;
    ((Target0046b929_004C1C81*)(global0046b929_00533214))->fn0046b929_004C1C81((unsigned)this, 0xffffffffu);
    ((Target0046b929_004D41F2*)(global0046b929_0053321C))->fn0046b929_004D41F2(((Field0046b929_265_unsigned*)(this))->value);
    if (((Field0046b929_257_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0046b929_257_unsigned*)(this))->value;
        frame.local4 = frame.local8;
        if (frame.local4 != 0) {
            ((Dispatch0046b929Slot8Args1*)(frame.local4))->invoke(1);
            finishInlineOperation();
        }
    }
    finishInlineOperation();
    if (*(unsigned char*)(global0046b929_00533234) != 0) {
        finishInlineOperation();
        if (((Field0046b929_15_unsignedchar*)(global0046b929_00533234))->value != 0) {
            frame.local12 = global0046b929_00533234;
            *(unsigned char*)(frame.local12) = 0;
            finishInlineOperation();
        } else {
            ((Target0046b929_00451BE2*)(global0046b929_00533234))->fn0046b929_00451BE2();
        }
    }
}

#endif
