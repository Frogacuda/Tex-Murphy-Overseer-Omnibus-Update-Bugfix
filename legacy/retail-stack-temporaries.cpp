#pragma pack(1)
#if RETAIL_ROUTINE == 0x40c9d0
static inline void finishInlineOperation() { return; }
struct Frame40c9d0 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0040c9d0Slot38Args0 {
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
    virtual unsigned invoke();
};
struct Target0040c9d0_004CC6B3 { unsigned fn0040c9d0_004CC6B3(unsigned, unsigned); };
struct Target0040c9d0_00441DC3 { unsigned fn0040c9d0_00441DC3(unsigned); };
struct Field0040c9d0_8_unsigned { char prefix[8]; unsigned value; };
struct Field0040c9d0_48_unsigned { char prefix[48]; unsigned value; };
struct Field0040c9d0_20_unsigned { char prefix[20]; unsigned value; };
struct Field0040c9d0_24_unsigned { char prefix[24]; unsigned value; };
struct Field0040c9d0_28_unsigned { char prefix[28]; unsigned value; };
struct Field0040c9d0_32_unsigned { char prefix[32]; unsigned value; };
struct Field0040c9d0_212_unsigned { char prefix[212]; unsigned value; };
struct Field0040c9d0_257_unsigned { char prefix[257]; unsigned value; };
extern "C" unsigned global0040c9d0_00533214;
extern "C" unsigned fn0040c9d0_00401730(unsigned);
struct RetailRecord0040c9d0 {
    unsigned fn0040c9d0_004BE5E5(unsigned);
    unsigned fn0040c9d0_004BC080(unsigned);
    void operation0040c9d0Void(unsigned arg1);
};
void RetailRecord0040c9d0::operation0040c9d0Void(unsigned arg1)
{
    Frame40c9d0 frame;
    switch (arg1) {
        case 9: 
        fn0040c9d0_004BE5E5(arg1);
        finishInlineOperation();
        frame.local12 = ((Field0040c9d0_8_unsigned*)(global0040c9d0_00533214))->value;
        finishInlineOperation();
        if (((Field0040c9d0_48_unsigned*)(frame.local12))->value == ((unsigned)this)) {
            finishInlineOperation();
            frame.local4 = ((Field0040c9d0_20_unsigned*)(frame.local12))->value;
            finishInlineOperation();
            finishInlineOperation();
            frame.local8 = ((Field0040c9d0_24_unsigned*)(frame.local12))->value;
            finishInlineOperation();
            if (((Dispatch0040c9d0Slot38Args0*)(frame.local12))->invoke() == 32) {
                frame.local4 += 15;
                frame.local8 += 10;
            } else {
                if (((Dispatch0040c9d0Slot38Args0*)(frame.local12))->invoke() == 16) {
                    frame.local4 += 15;
                    frame.local8 += 7;
                } else {
                    finishInlineOperation();
                    finishInlineOperation();
                    frame.local4 += ((int)((fn0040c9d0_00401730((((Field0040c9d0_28_unsigned*)(frame.local12))->value - ((Field0040c9d0_20_unsigned*)(frame.local12))->value)) + 1)) / 2);
                    finishInlineOperation();
                    finishInlineOperation();
                    frame.local8 += ((int)((fn0040c9d0_00401730((((Field0040c9d0_32_unsigned*)(frame.local12))->value - ((Field0040c9d0_24_unsigned*)(frame.local12))->value)) + 1)) / 2);
                }
            }
            ((Target0040c9d0_004CC6B3*)(((Field0040c9d0_212_unsigned*)(global0040c9d0_00533214))->value))->fn0040c9d0_004CC6B3(frame.local4, frame.local8);
        }
        break;
        case 27: 
        ((Target0040c9d0_00441DC3*)(((Field0040c9d0_257_unsigned*)(((unsigned)this)))->value))->fn0040c9d0_00441DC3(1);
        fn0040c9d0_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x43f65b
static inline void finishInlineOperation() { return; }
struct Frame43f65b {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0043f65b_004CEA12 { unsigned fn0043f65b_004CEA12(); };
struct Target0043f65b_004CD6CF { unsigned fn0043f65b_004CD6CF(unsigned, unsigned); };
struct Target0043f65b_004CE9C8 { unsigned fn0043f65b_004CE9C8(unsigned); };
struct Target0043f65b_004C1CDD { unsigned fn0043f65b_004C1CDD(unsigned, unsigned); };
struct Target0043f65b_00420FB0 { unsigned fn0043f65b_00420FB0(unsigned, unsigned); };
struct Target0043f65b_004C1D6B { unsigned fn0043f65b_004C1D6B(unsigned, unsigned); };
struct Target0043f65b_004CE97A { unsigned fn0043f65b_004CE97A(unsigned, unsigned); };
struct Target0043f65b_004CC6B3 { unsigned fn0043f65b_004CC6B3(unsigned, unsigned); };
struct Field0043f65b_425_unsigned { char prefix[425]; unsigned value; };
struct Field0043f65b_212_unsigned { char prefix[212]; unsigned value; };
struct Field0043f65b_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned global0043f65b_00533214;
extern "C" unsigned global0043f65b_00533218;
extern "C" unsigned fn0043f65b_0040D890();
struct RetailRecord0043f65b {
    unsigned fn0043f65b_004BE596(unsigned);
    void operation0043f65bVoid(unsigned arg1);
};
void RetailRecord0043f65b::operation0043f65bVoid(unsigned arg1)
{
    Frame43f65b frame;
    switch (arg1) {
        case 112: 
        if (((Field0043f65b_425_unsigned*)(((unsigned)this)))->value != 0) {
            frame.local16 = ((Target0043f65b_004CEA12*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CEA12();
            if ((int)frame.local16 < (int)1) {
                ((Target0043f65b_004CD6CF*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CD6CF((unsigned)&(frame.local8), (unsigned)&(frame.local12));
                ((Target0043f65b_004CE9C8*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CE9C8(1);
            }
            finishInlineOperation();
            frame.local4 = ((Field0043f65b_8_unsigned*)(global0043f65b_00533214))->value;
            ((Target0043f65b_004C1CDD*)(global0043f65b_00533214))->fn0043f65b_004C1CDD(0, 0xffffffffu);
            ((Target0043f65b_00420FB0*)(global0043f65b_00533218))->fn0043f65b_00420FB0(((unsigned)this), ((Field0043f65b_425_unsigned*)(((unsigned)this)))->value);
            ((Target0043f65b_004C1D6B*)(global0043f65b_00533214))->fn0043f65b_004C1D6B(0, 0xffffffffu);
            frame.local20 = global0043f65b_00533214;
            ((Field0043f65b_8_unsigned*)(frame.local20))->value = frame.local4;
            finishInlineOperation();
            if ((int)frame.local16 < (int)1) {
                ((Target0043f65b_004CE97A*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CE97A(frame.local16, 1);
                ((Target0043f65b_004CC6B3*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CC6B3(frame.local8, frame.local12);
            }
        }
        break;
        case 115: 
        frame.local16 = ((Target0043f65b_004CEA12*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CEA12();
        if ((int)frame.local16 < (int)1) {
            ((Target0043f65b_004CD6CF*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CD6CF((unsigned)&(frame.local8), (unsigned)&(frame.local12));
            ((Target0043f65b_004CE9C8*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CE9C8(1);
        }
        finishInlineOperation();
        frame.local4 = ((Field0043f65b_8_unsigned*)(global0043f65b_00533214))->value;
        ((Target0043f65b_004C1CDD*)(global0043f65b_00533214))->fn0043f65b_004C1CDD(0, 0xffffffffu);
        fn0043f65b_0040D890();
        ((Target0043f65b_004C1D6B*)(global0043f65b_00533214))->fn0043f65b_004C1D6B(0, 0xffffffffu);
        frame.local24 = global0043f65b_00533214;
        ((Field0043f65b_8_unsigned*)(frame.local24))->value = frame.local4;
        finishInlineOperation();
        if ((int)frame.local16 < (int)1) {
            ((Target0043f65b_004CE97A*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CE97A(frame.local16, 1);
            ((Target0043f65b_004CC6B3*)(((Field0043f65b_212_unsigned*)(global0043f65b_00533214))->value))->fn0043f65b_004CC6B3(frame.local8, frame.local12);
        }
        break;
        default: 
        block43f830: ;
        fn0043f65b_004BE596(arg1);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x44e0a8
static inline void finishInlineOperation() { return; }
struct Frame44e0a8 {
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044e0a8_004F1964 { unsigned fn0044e0a8_004F1964(unsigned); };
struct Field0044e0a8_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044e0a8_005333A4;
struct RetailRecord0044e0a8 {
    void operation0044e0a8Void();
};
void RetailRecord0044e0a8::operation0044e0a8Void()
{
    Frame44e0a8 frame;
    frame.local20 = ((Field0044e0a8_20_unsigned*)(this))->value;
    ++((Field0044e0a8_20_unsigned*)(this))->value;
    finishInlineOperation();
    *(unsigned char*)&frame.local16 = (unsigned char)(*(unsigned char*)(frame.local20));
    frame.local24 = ((Field0044e0a8_20_unsigned*)(this))->value;
    ++((Field0044e0a8_20_unsigned*)(this))->value;
    finishInlineOperation();
    *(unsigned char*)&frame.local4 = (unsigned char)(*(unsigned char*)(frame.local24));
    frame.local28 = ((Field0044e0a8_20_unsigned*)(this))->value;
    ++((Field0044e0a8_20_unsigned*)(this))->value;
    finishInlineOperation();
    *(unsigned char*)&frame.local12 = (unsigned char)(*(unsigned char*)(frame.local28));
    frame.local32 = ((Field0044e0a8_20_unsigned*)(this))->value;
    ++((Field0044e0a8_20_unsigned*)(this))->value;
    finishInlineOperation();
    *(unsigned char*)&frame.local8 = (unsigned char)(*(unsigned char*)(frame.local32));
    switch (*(unsigned char*)&frame.local16) {
        case 1: 
        if ((int)*(unsigned char*)&frame.local12 < (int)1) {
        }
        break;
        case 2: 
        ((Target0044e0a8_004F1964*)(global0044e0a8_005333A4))->fn0044e0a8_004F1964(*(unsigned char*)&frame.local4);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x476f69
static inline void finishInlineOperation() { return; }
struct Frame476f69 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch00476f69Slot38Args0 {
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
    virtual unsigned invoke();
};
struct Target00476f69_004CC6B3 { unsigned fn00476f69_004CC6B3(unsigned, unsigned); };
struct Target00476f69_00441DC3 { unsigned fn00476f69_00441DC3(unsigned); };
struct Field00476f69_8_unsigned { char prefix[8]; unsigned value; };
struct Field00476f69_48_unsigned { char prefix[48]; unsigned value; };
struct Field00476f69_20_unsigned { char prefix[20]; unsigned value; };
struct Field00476f69_24_unsigned { char prefix[24]; unsigned value; };
struct Field00476f69_28_unsigned { char prefix[28]; unsigned value; };
struct Field00476f69_32_unsigned { char prefix[32]; unsigned value; };
struct Field00476f69_212_unsigned { char prefix[212]; unsigned value; };
struct Field00476f69_265_unsigned { char prefix[265]; unsigned value; };
extern "C" unsigned global00476f69_00533214;
extern "C" unsigned fn00476f69_00401730(unsigned);
struct RetailRecord00476f69 {
    unsigned fn00476f69_004BE5E5(unsigned);
    unsigned fn00476f69_004BC080(unsigned);
    void operation00476f69Void(unsigned arg1);
};
void RetailRecord00476f69::operation00476f69Void(unsigned arg1)
{
    Frame476f69 frame;
    switch (arg1) {
        case 9: 
        fn00476f69_004BE5E5(arg1);
        finishInlineOperation();
        frame.local12 = ((Field00476f69_8_unsigned*)(global00476f69_00533214))->value;
        finishInlineOperation();
        if (((Field00476f69_48_unsigned*)(frame.local12))->value == ((unsigned)this)) {
            finishInlineOperation();
            frame.local4 = ((Field00476f69_20_unsigned*)(frame.local12))->value;
            finishInlineOperation();
            finishInlineOperation();
            frame.local8 = ((Field00476f69_24_unsigned*)(frame.local12))->value;
            finishInlineOperation();
            if (((Dispatch00476f69Slot38Args0*)(frame.local12))->invoke() == 32) {
                frame.local4 += 15;
                frame.local8 += 10;
            } else {
                if (((Dispatch00476f69Slot38Args0*)(frame.local12))->invoke() == 16) {
                    frame.local4 += 15;
                    frame.local8 += 7;
                } else {
                    finishInlineOperation();
                    finishInlineOperation();
                    frame.local4 += ((int)((fn00476f69_00401730((((Field00476f69_28_unsigned*)(frame.local12))->value - ((Field00476f69_20_unsigned*)(frame.local12))->value)) + 1)) / 2);
                    finishInlineOperation();
                    finishInlineOperation();
                    frame.local8 += ((int)((fn00476f69_00401730((((Field00476f69_32_unsigned*)(frame.local12))->value - ((Field00476f69_24_unsigned*)(frame.local12))->value)) + 1)) / 2);
                }
            }
            ((Target00476f69_004CC6B3*)(((Field00476f69_212_unsigned*)(global00476f69_00533214))->value))->fn00476f69_004CC6B3(frame.local4, frame.local8);
        }
        break;
        case 27: 
        ((Target00476f69_00441DC3*)(((Field00476f69_265_unsigned*)(((unsigned)this)))->value))->fn00476f69_00441DC3(1);
        fn00476f69_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x49403a
static inline void finishInlineOperation() { return; }
struct Frame49403a {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0049403aSlot38Args0 {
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
    virtual unsigned invoke();
};
struct Target0049403a_004CC6B3 { unsigned fn0049403a_004CC6B3(unsigned, unsigned); };
struct Target0049403a_00441DC3 { unsigned fn0049403a_00441DC3(unsigned); };
struct Field0049403a_8_unsigned { char prefix[8]; unsigned value; };
struct Field0049403a_48_unsigned { char prefix[48]; unsigned value; };
struct Field0049403a_20_unsigned { char prefix[20]; unsigned value; };
struct Field0049403a_24_unsigned { char prefix[24]; unsigned value; };
struct Field0049403a_28_unsigned { char prefix[28]; unsigned value; };
struct Field0049403a_32_unsigned { char prefix[32]; unsigned value; };
struct Field0049403a_212_unsigned { char prefix[212]; unsigned value; };
struct Field0049403a_269_unsigned { char prefix[269]; unsigned value; };
extern "C" unsigned global0049403a_00533214;
extern "C" unsigned fn0049403a_00401730(unsigned);
struct RetailRecord0049403a {
    unsigned fn0049403a_004BE5E5(unsigned);
    unsigned fn0049403a_004BC080(unsigned);
    void operation0049403aVoid(unsigned arg1);
};
void RetailRecord0049403a::operation0049403aVoid(unsigned arg1)
{
    Frame49403a frame;
    switch (arg1) {
        case 9: 
        fn0049403a_004BE5E5(arg1);
        finishInlineOperation();
        frame.local12 = ((Field0049403a_8_unsigned*)(global0049403a_00533214))->value;
        finishInlineOperation();
        if (((Field0049403a_48_unsigned*)(frame.local12))->value == ((unsigned)this)) {
            finishInlineOperation();
            frame.local4 = ((Field0049403a_20_unsigned*)(frame.local12))->value;
            finishInlineOperation();
            finishInlineOperation();
            frame.local8 = ((Field0049403a_24_unsigned*)(frame.local12))->value;
            finishInlineOperation();
            if (((Dispatch0049403aSlot38Args0*)(frame.local12))->invoke() == 32) {
                frame.local4 += 7;
                frame.local8 += 9;
            } else {
                finishInlineOperation();
                finishInlineOperation();
                frame.local4 += ((int)((fn0049403a_00401730((((Field0049403a_28_unsigned*)(frame.local12))->value - ((Field0049403a_20_unsigned*)(frame.local12))->value)) + 1)) / 2);
                finishInlineOperation();
                finishInlineOperation();
                frame.local8 += ((int)((fn0049403a_00401730((((Field0049403a_32_unsigned*)(frame.local12))->value - ((Field0049403a_24_unsigned*)(frame.local12))->value)) + 1)) / 2);
            }
            ((Target0049403a_004CC6B3*)(((Field0049403a_212_unsigned*)(global0049403a_00533214))->value))->fn0049403a_004CC6B3(frame.local4, frame.local8);
        }
        break;
        case 27: 
        ((Target0049403a_00441DC3*)(((Field0049403a_269_unsigned*)(((unsigned)this)))->value))->fn0049403a_00441DC3(1);
        fn0049403a_004BC080(0);
        break;
    }
}

#endif
