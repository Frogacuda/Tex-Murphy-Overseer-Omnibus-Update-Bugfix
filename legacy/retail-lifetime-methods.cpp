#pragma pack(1)
#if RETAIL_ROUTINE == 0x404260
static inline void finishInlineOperation() { return; }
struct Base00404260 {
    virtual ~Base00404260();
};
struct Dispatch00404260Slot8Args1 {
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
struct Field00404260_132_unsigned { char prefix[132]; unsigned value; };
struct RetailRecord00404260 : Base00404260 {
    virtual ~RetailRecord00404260();
};
RetailRecord00404260::~RetailRecord00404260()
{
    unsigned local4;
    unsigned local8;
    if (((Field00404260_132_unsigned*)(this))->value != 0) {
        local8 = ((Field00404260_132_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Dispatch00404260Slot8Args1*)(local4))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x407a27
struct Base00407a27 {
    virtual ~Base00407a27();
};
struct Field00407a27_236_unsigned { char prefix[236]; unsigned value; };
extern "C" unsigned fn00407a27_004242BB(unsigned);
struct RetailRecord00407a27 : Base00407a27 {
    virtual ~RetailRecord00407a27();
};
RetailRecord00407a27::~RetailRecord00407a27()
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field00407a27_236_unsigned*)(this))->value;
    local8 = local4;
    fn00407a27_004242BB(local8);
}

#endif

#if RETAIL_ROUTINE == 0x415f81
static inline void finishInlineOperation() { return; }
struct Base00415f81 {
    virtual ~Base00415f81();
};
struct Dispatch00415f81Slot8Args1 {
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
struct Field00415f81_269_unsigned { char prefix[269]; unsigned value; };
extern "C" unsigned fn00415f81_0042860A();
struct RetailRecord00415f81 : Base00415f81 {
    virtual ~RetailRecord00415f81();
};
RetailRecord00415f81::~RetailRecord00415f81()
{
    unsigned local4;
    unsigned local8;
    fn00415f81_0042860A();
    local8 = ((Field00415f81_269_unsigned*)(this))->value;
    local4 = local8;
    if (local4 != 0) {
        ((Dispatch00415f81Slot8Args1*)(local4))->invoke(1);
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x41b913
struct Base0041b913 {
    virtual ~Base0041b913();
};
struct Target0041b913_004D41F2 { unsigned fn0041b913_004D41F2(unsigned); };
struct Field0041b913_200_unsigned { char prefix[200]; unsigned value; };
extern "C" unsigned global0041b913_0053321C;
struct RetailRecord0041b913 : Base0041b913 {
    unsigned fn0041b913_0041C01C();
    virtual ~RetailRecord0041b913();
};
RetailRecord0041b913::~RetailRecord0041b913()
{
    fn0041b913_0041C01C();
    ((Target0041b913_004D41F2*)(global0041b913_0053321C))->fn0041b913_004D41F2(((Field0041b913_200_unsigned*)(this))->value);
}

#endif

#if RETAIL_ROUTINE == 0x445be1
static inline void finishInlineOperation() { return; }
struct Base00445be1 {
    virtual ~Base00445be1();
};
struct Target00445be1_004665DD { unsigned fn00445be1_004665DD(); };
struct Field00445be1_264_unsigned { char prefix[264]; unsigned value; };
extern "C" unsigned fn00445be1_004242BB(unsigned);
struct RetailRecord00445be1 : Base00445be1 {
    virtual ~RetailRecord00445be1();
};
RetailRecord00445be1::~RetailRecord00445be1()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field00445be1_264_unsigned*)(this))->value;
    local4 = local8;
    if (local4 != 0) {
        ((Target00445be1_004665DD*)(local4))->fn00445be1_004665DD();
        fn00445be1_004242BB(local4);
        finishInlineOperation();
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x44998e
static inline void finishInlineOperation() { return; }
struct Base0044998e {
    virtual ~Base0044998e();
};
struct Dispatch0044998eSlot8Args1 {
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
struct Field0044998e_4619_unsigned { char prefix[4619]; unsigned value; };
struct RetailRecord0044998e : Base0044998e {
    virtual ~RetailRecord0044998e();
};
RetailRecord0044998e::~RetailRecord0044998e()
{
    unsigned local4;
    unsigned local8;
    if (((Field0044998e_4619_unsigned*)(this))->value != 0) {
        local8 = ((Field0044998e_4619_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Dispatch0044998eSlot8Args1*)(local4))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4547d5
struct Base004547d5 {
    virtual ~Base004547d5();
};
struct Target004547d5_004D426A { unsigned fn004547d5_004D426A(unsigned); };
struct Target004547d5_004D44C1 { unsigned fn004547d5_004D44C1(unsigned); };
struct Field004547d5_1541_unsigned { char prefix[1541]; unsigned value; };
extern "C" unsigned global004547d5_0053321C;
struct RetailRecord004547d5 : Base004547d5 {
    virtual ~RetailRecord004547d5();
};
RetailRecord004547d5::~RetailRecord004547d5()
{
    if (((Field004547d5_1541_unsigned*)(this))->value != 0) {
        ((Target004547d5_004D426A*)(global004547d5_0053321C))->fn004547d5_004D426A(((Field004547d5_1541_unsigned*)(this))->value);
        ((Target004547d5_004D44C1*)(global004547d5_0053321C))->fn004547d5_004D44C1(((Field004547d5_1541_unsigned*)(this))->value);
    }
}

#endif

#if RETAIL_ROUTINE == 0x467eb0
static inline void finishInlineOperation() { return; }
struct Base00467eb0 {
    virtual ~Base00467eb0();
};
struct Target00467eb0_004665DD { unsigned fn00467eb0_004665DD(); };
struct Field00467eb0_257_unsigned { char prefix[257]; unsigned value; };
extern "C" unsigned fn00467eb0_004242BB(unsigned);
struct RetailRecord00467eb0 : Base00467eb0 {
    virtual ~RetailRecord00467eb0();
};
RetailRecord00467eb0::~RetailRecord00467eb0()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field00467eb0_257_unsigned*)(this))->value;
    local4 = local8;
    if (local4 != 0) {
        ((Target00467eb0_004665DD*)(local4))->fn00467eb0_004665DD();
        fn00467eb0_004242BB(local4);
        finishInlineOperation();
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x46e71e
static inline void finishInlineOperation() { return; }
struct Base0046e71e {
    virtual ~Base0046e71e();
};
struct Dispatch0046e71eSlot8Args1 {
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
struct Field0046e71e_4619_unsigned { char prefix[4619]; unsigned value; };
struct RetailRecord0046e71e : Base0046e71e {
    virtual ~RetailRecord0046e71e();
};
RetailRecord0046e71e::~RetailRecord0046e71e()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field0046e71e_4619_unsigned*)(this))->value;
    local4 = local8;
    if (local4 != 0) {
        ((Dispatch0046e71eSlot8Args1*)(local4))->invoke(1);
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x489529
static inline void finishInlineOperation() { return; }
struct Base00489529 {
    virtual ~Base00489529();
};
struct Target00489529_004D426A { unsigned fn00489529_004D426A(unsigned); };
struct Target00489529_004D44C1 { unsigned fn00489529_004D44C1(unsigned); };
struct Dispatch00489529Slot8Args1 {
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
struct Target00489529_004C1AF9 { unsigned fn00489529_004C1AF9(unsigned, unsigned); };
struct Field00489529_1247_unsigned { char prefix[1247]; unsigned value; };
struct Field00489529_1243_unsigned { char prefix[1243]; unsigned value; };
extern "C" unsigned global00489529_0053321C;
extern "C" unsigned global00489529_00533214;
struct RetailRecord00489529 : Base00489529 {
    virtual ~RetailRecord00489529();
};
RetailRecord00489529::~RetailRecord00489529()
{
    unsigned local4;
    unsigned local8;
    if (((Field00489529_1247_unsigned*)(this))->value != 0) {
        ((Target00489529_004D426A*)(global00489529_0053321C))->fn00489529_004D426A(((Field00489529_1247_unsigned*)(this))->value);
        ((Target00489529_004D44C1*)(global00489529_0053321C))->fn00489529_004D44C1(((Field00489529_1247_unsigned*)(this))->value);
    }
    if (((Field00489529_1243_unsigned*)(this))->value != 0) {
        local8 = ((Field00489529_1243_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Dispatch00489529Slot8Args1*)(local4))->invoke(1);
            finishInlineOperation();
        }
    }
    ((Target00489529_004C1AF9*)(global00489529_00533214))->fn00489529_004C1AF9(0, 0);
}

#endif

#if RETAIL_ROUTINE == 0x48ab70
struct Base0048ab70 {
    virtual ~Base0048ab70();
    Base0048ab70(unsigned);
};
struct Field0048ab70_4619_unsignedchar { char prefix[4619]; unsigned char value; };
struct Field0048ab70_4620_unsignedchar { char prefix[4620]; unsigned char value; };
struct Field0048ab70_4621_unsignedchar { char prefix[4621]; unsigned char value; };
struct Field0048ab70_4622_unsignedchar { char prefix[4622]; unsigned char value; };
struct Field0048ab70_4623_unsignedchar { char prefix[4623]; unsigned char value; };
struct Field0048ab70_4624_unsignedchar { char prefix[4624]; unsigned char value; };
struct Field0048ab70_4625_unsignedchar { char prefix[4625]; unsigned char value; };
struct Field0048ab70_4626_unsignedchar { char prefix[4626]; unsigned char value; };
struct RetailRecord0048ab70 : Base0048ab70 {
    virtual ~RetailRecord0048ab70();
    RetailRecord0048ab70();
};
RetailRecord0048ab70::RetailRecord0048ab70() : Base0048ab70(6)
{
    ((Field0048ab70_4619_unsignedchar*)(this))->value = 129;
    ((Field0048ab70_4620_unsignedchar*)(this))->value = 66;
    ((Field0048ab70_4621_unsignedchar*)(this))->value = 36;
    ((Field0048ab70_4622_unsignedchar*)(this))->value = 24;
    ((Field0048ab70_4623_unsignedchar*)(this))->value = 24;
    ((Field0048ab70_4624_unsignedchar*)(this))->value = 36;
    ((Field0048ab70_4625_unsignedchar*)(this))->value = 66;
    ((Field0048ab70_4626_unsignedchar*)(this))->value = 129;
}

#endif

#if RETAIL_ROUTINE == 0x495fec
static inline void finishInlineOperation() { return; }
struct Base00495fec {
    virtual ~Base00495fec();
};
struct Target00495fec_004E2718 { unsigned fn00495fec_004E2718(); };
struct Field00495fec_261_unsigned { char prefix[261]; unsigned value; };
extern "C" unsigned fn00495fec_004242BB(unsigned);
struct RetailRecord00495fec : Base00495fec {
    virtual ~RetailRecord00495fec();
};
RetailRecord00495fec::~RetailRecord00495fec()
{
    unsigned local4;
    unsigned local8;
    if (((Field00495fec_261_unsigned*)(this))->value != 0) {
        local8 = ((Field00495fec_261_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Target00495fec_004E2718*)(local4))->fn00495fec_004E2718();
            fn00495fec_004242BB(local4);
            finishInlineOperation();
            finishInlineOperation();
        }
        ((Field00495fec_261_unsigned*)(this))->value = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4b1484
struct Base004b1484 {
    virtual ~Base004b1484();
    Base004b1484(unsigned, unsigned, unsigned, unsigned);
};
extern "C" unsigned char data004b1484_5370d8[];
struct Field004b1484_136_unsigned { char prefix[136]; unsigned value; };
struct Field004b1484_148_unsigned { char prefix[148]; unsigned value; };
struct Field004b1484_64_unsigned { char prefix[64]; unsigned value; };
extern "C" unsigned fn004b1484_00424296(unsigned);
struct RetailRecord004b1484 : Base004b1484 {
    unsigned fn004b1484_0049DA66(unsigned, unsigned);
    unsigned fn004b1484_004B1CCD(unsigned, unsigned, unsigned);
    virtual ~RetailRecord004b1484();
    RetailRecord004b1484(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
RetailRecord004b1484::RetailRecord004b1484(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4) : Base004b1484(arg1, arg2, 8, arg4)
{
    ((Field004b1484_136_unsigned*)(this))->value = (unsigned)data004b1484_5370d8;
    fn004b1484_0049DA66(0, 0xffffffffu);
    ((Field004b1484_148_unsigned*)(this))->value = fn004b1484_00424296(1024);
    ((Field004b1484_64_unsigned*)(this))->value &= 0xfffffffbu;
    fn004b1484_004B1CCD(arg3, 0, 256);
}

#endif
