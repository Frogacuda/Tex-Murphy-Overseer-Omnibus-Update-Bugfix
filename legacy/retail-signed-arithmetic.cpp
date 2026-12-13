#pragma pack(1)
#if RETAIL_ROUTINE == 0x465d47
struct Indexed00465d47_288_unsignedchar { char prefix[288]; unsigned char value[1]; };
struct RetailRecord00465d47 {
    unsigned operation00465d47Result(unsigned arg1);
};
unsigned RetailRecord00465d47::operation00465d47Result(unsigned arg1)
{
    if (((1 << (unsigned char)((unsigned char)(((int)(arg1) % 8)))) & ((Indexed00465d47_288_unsignedchar*)(this))->value[((int)(arg1) / 8)]) != 0) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x46e31e
struct Target0046e31e_00482388 { unsigned fn0046e31e_00482388(unsigned, unsigned, unsigned); };
struct Field0046e31e_35_unsigned { char prefix[35]; unsigned value; };
struct RetailRecord0046e31e {
    unsigned operation0046e31eResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0046e31e::operation0046e31eResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    if (*(unsigned char*)(this) != 0) {
        if ((int)arg3 <= (int)256) {
            if ((int)((int)arg2 < (int)0) <= (int)arg2) {
                if ((int)arg2 < (int)256) {
                    if ((int)(arg3 + arg2) <= (int)256) {
                        ((Target0046e31e_00482388*)(((Field0046e31e_35_unsigned*)(this))->value))->fn0046e31e_00482388(arg1, arg2, arg3);
                        return (unsigned)(1);
                    }
                }
            }
        }
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x451913
static inline void finishInlineOperation() { return; }
struct Target00451913_004EF454 { unsigned fn00451913_004EF454(unsigned, unsigned); };
struct Target00451913_0041E729 { unsigned fn00451913_0041E729(unsigned); };
struct Target00451913_0047A05C { unsigned fn00451913_0047A05C(); };
struct Target00451913_004BAD71 { unsigned fn00451913_004BAD71(); };
struct Target00451913_004CE0B3 { unsigned fn00451913_004CE0B3(unsigned); };
struct Target00451913_00426D5C { unsigned fn00451913_00426D5C(unsigned, unsigned); };
struct Target00451913_0040487E { unsigned fn00451913_0040487E(unsigned, unsigned); };
struct Target00451913_004CC6B3 { unsigned fn00451913_004CC6B3(unsigned, unsigned); };
struct Target00451913_004CE9C8 { unsigned fn00451913_004CE9C8(unsigned); };
struct Field00451913_37_unsignedchar { char prefix[37]; unsigned char value; };
struct Field00451913_1_unsignedchar { char prefix[1]; unsigned char value; };
struct Field00451913_188_unsigned { char prefix[188]; unsigned value; };
struct Field00451913_184_unsigned { char prefix[184]; unsigned value; };
struct Field00451913_192_unsigned { char prefix[192]; unsigned value; };
struct Field00451913_180_unsigned { char prefix[180]; unsigned value; };
struct Field00451913_212_unsigned { char prefix[212]; unsigned value; };
struct Field00451913_268_unsigned { char prefix[268]; unsigned value; };
struct Field00451913_12_unsigned { char prefix[12]; unsigned value; };
struct Field00451913_28_unsigned { char prefix[28]; unsigned value; };
struct Field00451913_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned char global00451913_0055B81D;
extern "C" unsigned global00451913_005333A4;
extern "C" unsigned global00451913_00533220;
extern "C" unsigned global00451913_00533214;
extern "C" unsigned global00451913_005300B8;
struct RetailRecord00451913 {
    void operation00451913Void();
};
void RetailRecord00451913::operation00451913Void()
{
    unsigned local4;
    unsigned local8;
    if (((Field00451913_37_unsignedchar*)(this))->value != 0) {
        ((Field00451913_1_unsignedchar*)(this))->value = 1;
        return;
    }
    finishInlineOperation();
    if (global00451913_0055B81D == 0) {
        ((Target00451913_004EF454*)(global00451913_005333A4))->fn00451913_004EF454(0, 0);
        ((Target00451913_0041E729*)(global00451913_00533220))->fn00451913_0041E729(0);
        ((Target00451913_0047A05C*)(((Field00451913_188_unsigned*)(global00451913_00533220))->value))->fn00451913_0047A05C();
        ((Target00451913_004BAD71*)(((Field00451913_188_unsigned*)(global00451913_00533220))->value))->fn00451913_004BAD71();
        ((Target00451913_004BAD71*)(((Field00451913_184_unsigned*)(global00451913_00533220))->value))->fn00451913_004BAD71();
        ((Target00451913_004BAD71*)(((Field00451913_192_unsigned*)(global00451913_00533220))->value))->fn00451913_004BAD71();
    }
    ((Target00451913_004BAD71*)(((Field00451913_180_unsigned*)(global00451913_00533220))->value))->fn00451913_004BAD71();
    ((Target00451913_004CE0B3*)(((Field00451913_212_unsigned*)(global00451913_00533214))->value))->fn00451913_004CE0B3(1);
    local4 = ((Field00451913_192_unsigned*)(global00451913_00533220))->value;
    ((Field00451913_268_unsigned*)(local4))->value = 1;
    finishInlineOperation();
    ((Target00451913_004BAD71*)(((Field00451913_192_unsigned*)(global00451913_00533220))->value))->fn00451913_004BAD71();
    local8 = ((Field00451913_192_unsigned*)(global00451913_00533220))->value;
    ((Field00451913_12_unsigned*)(local8))->value = 1;
    finishInlineOperation();
    ((Target00451913_00426D5C*)(global00451913_005300B8))->fn00451913_00426D5C(0, 0xffffffffu);
    ((Target00451913_0040487E*)(((Field00451913_192_unsigned*)(global00451913_00533220))->value))->fn00451913_0040487E(1, 1);
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00451913_004CC6B3*)(((Field00451913_212_unsigned*)(global00451913_00533214))->value))->fn00451913_004CC6B3(((int)(((Field00451913_8_unsigned*)(((Field00451913_28_unsigned*)(global00451913_00533214))->value))->value) / 4), ((int)(((Field00451913_12_unsigned*)(((Field00451913_28_unsigned*)(global00451913_00533214))->value))->value) / 2));
    ((Target00451913_004CE9C8*)(((Field00451913_212_unsigned*)(global00451913_00533214))->value))->fn00451913_004CE9C8(1);
    ((Field00451913_37_unsignedchar*)(this))->value = 1;
    ((Field00451913_1_unsignedchar*)(this))->value = 1;
}

#endif

#if RETAIL_ROUTINE == 0x4ed11a
static inline void finishInlineOperation() { return; }
struct Frame4ed11a {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target004ed11a_00504667 { unsigned fn004ed11a_00504667(); };
struct Target004ed11a_005045D9 { unsigned fn004ed11a_005045D9(unsigned, unsigned, unsigned, unsigned); };
struct Dispatch004ed11aSlot22Args4 {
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
    virtual unsigned invoke(unsigned, unsigned, unsigned, unsigned);
};
struct Dispatch004ed11aSlot20Args1 {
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
    virtual unsigned invoke(unsigned char);
};
struct Dispatch004ed11aSlot21Args1 {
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
    virtual unsigned invoke(unsigned char);
};
struct Field004ed11a_272_unsigned { char prefix[272]; unsigned value; };
struct Field004ed11a_2436_unsigned { char prefix[2436]; unsigned value; };
struct Field004ed11a_276_unsigned { char prefix[276]; unsigned value; };
struct Field004ed11a_333_unsigned { char prefix[333]; unsigned value; };
extern "C" unsigned global004ed11a_005333DC;
extern "C" unsigned global004ed11a_00533228;
struct RetailRecord004ed11a {
    unsigned operation004ed11aResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004ed11a::operation004ed11aResult(unsigned arg1, unsigned arg2)
{
    Frame4ed11a frame;
    ((Field004ed11a_272_unsigned*)(this))->value = arg1;
    ((Field004ed11a_2436_unsigned*)(this))->value = arg2;
    if (global004ed11a_005333DC == 3) {
        ((Target004ed11a_00504667*)(((Field004ed11a_276_unsigned*)(this))->value))->fn004ed11a_00504667();
        ((Target004ed11a_005045D9*)(((Field004ed11a_276_unsigned*)(this))->value))->fn004ed11a_005045D9((unsigned)&(frame.local8), (unsigned)&(frame.local12), (unsigned)&(frame.local4), (unsigned)&(frame.local16));
        ((Dispatch004ed11aSlot22Args4*)(((Field004ed11a_272_unsigned*)(this))->value))->invoke(frame.local8, frame.local12, frame.local4, frame.local16);
        finishInlineOperation();
        ((Dispatch004ed11aSlot20Args1*)(((Field004ed11a_272_unsigned*)(this))->value))->invoke((unsigned char)((((Field004ed11a_333_unsigned*)(global004ed11a_00533228))->value == 2)));
        finishInlineOperation();
        ((Dispatch004ed11aSlot21Args1*)(((Field004ed11a_272_unsigned*)(this))->value))->invoke((unsigned char)((((Field004ed11a_333_unsigned*)(global004ed11a_00533228))->value == 1)));
    }
    return (unsigned)(0);
}

#endif
