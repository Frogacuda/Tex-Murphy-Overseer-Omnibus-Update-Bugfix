#pragma pack(1)
#if RETAIL_ROUTINE == 0x4097e9
struct Frame4097e9 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base004097e9 {
    virtual ~Base004097e9();
};
struct Target004097e9_004D426A { unsigned fn004097e9_004D426A(unsigned); };
struct Target004097e9_004D44C1 { unsigned fn004097e9_004D44C1(unsigned); };
struct Dispatch004097e9Slot8Args1 {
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
struct Field004097e9_4923_unsigned { char prefix[4923]; unsigned value; };
struct Field004097e9_4931_unsigned { char prefix[4931]; unsigned value; };
struct Field004097e9_4959_unsigned { char prefix[4959]; unsigned value; };
extern "C" unsigned global004097e9_0053321C;
struct RetailRecord004097e9 : Base004097e9 {
    virtual ~RetailRecord004097e9();
};
RetailRecord004097e9::~RetailRecord004097e9()
{
    Frame4097e9 frame;
    if (((Field004097e9_4923_unsigned*)(this))->value != 0) {
        ((Target004097e9_004D426A*)(global004097e9_0053321C))->fn004097e9_004D426A(((Field004097e9_4923_unsigned*)(this))->value);
        ((Target004097e9_004D44C1*)(global004097e9_0053321C))->fn004097e9_004D44C1(((Field004097e9_4923_unsigned*)(this))->value);
    }
    if (((Field004097e9_4931_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field004097e9_4931_unsigned*)(this))->value;
        frame.local4 = frame.local8;
        if (frame.local4 != 0) {
            ((Dispatch004097e9Slot8Args1*)(frame.local4))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field004097e9_4959_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field004097e9_4959_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch004097e9Slot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x40c0b0
struct Frame40c0b0 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base0040c0b0 {
    virtual ~Base0040c0b0();
};
struct Dispatch0040c0b0Slot39Args1 {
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
struct Dispatch0040c0b0Slot8Args1 {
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
struct Field0040c0b0_261_unsigned { char prefix[261]; unsigned value; };
struct Indexed0040c0b0_265_unsigned { char prefix[265]; unsigned value[1]; };
struct RetailRecord0040c0b0 : Base0040c0b0 {
    virtual ~RetailRecord0040c0b0();
};
RetailRecord0040c0b0::~RetailRecord0040c0b0()
{
    Frame40c0b0 frame;
    frame.local12 = ((Field0040c0b0_261_unsigned*)(this))->value;
    frame.local8 = frame.local12;
    if (frame.local8 != 0) {
        ((Dispatch0040c0b0Slot39Args1*)(frame.local8))->invoke(1);
        finishInlineOperation();
    }
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)4; ++frame.local4) {
        if (((Indexed0040c0b0_265_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local20 = ((Indexed0040c0b0_265_unsigned*)(this))->value[frame.local4];
            frame.local16 = frame.local20;
            if (frame.local16 != 0) {
                ((Dispatch0040c0b0Slot8Args1*)(frame.local16))->invoke(1);
                finishInlineOperation();
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x40dd4f
struct Frame40dd4f {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base0040dd4f {
    virtual ~Base0040dd4f();
};
struct Dispatch0040dd4fSlot8Args1 {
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
struct Field0040dd4f_261_unsigned { char prefix[261]; unsigned value; };
struct Field0040dd4f_257_unsigned { char prefix[257]; unsigned value; };
struct RetailRecord0040dd4f : Base0040dd4f {
    virtual ~RetailRecord0040dd4f();
};
RetailRecord0040dd4f::~RetailRecord0040dd4f()
{
    Frame40dd4f frame;
    if (((Field0040dd4f_261_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0040dd4f_261_unsigned*)(this))->value;
        frame.local4 = frame.local8;
        if (frame.local4 != 0) {
            ((Dispatch0040dd4fSlot8Args1*)(frame.local4))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0040dd4f_257_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0040dd4f_257_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch0040dd4fSlot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4157be
struct Frame4157be {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Base004157be {
    virtual ~Base004157be();
};
struct Field004157be_1247_unsigned { char prefix[1247]; unsigned value; };
struct Indexed004157be_1276_unsigned { char prefix[1276]; unsigned value[1]; };
extern "C" unsigned fn004157be_004242BB(unsigned);
struct RetailRecord004157be : Base004157be {
    virtual ~RetailRecord004157be();
};
RetailRecord004157be::~RetailRecord004157be()
{
    Frame4157be frame;
    frame.local4 = 0;
    for (; (int)((Field004157be_1247_unsigned*)(this))->value > (int)frame.local4; ++frame.local4) {
        frame.local8 = ((Indexed004157be_1276_unsigned*)(this))->value[frame.local4];
        frame.local12 = frame.local8;
        fn004157be_004242BB(frame.local12);
    }
}

#endif

#if RETAIL_ROUTINE == 0x416660
struct Frame416660 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base00416660 {
    virtual ~Base00416660();
    Base00416660(unsigned);
};
extern "C" unsigned char data00416660_52fa48[];
extern "C" unsigned char data00416660_52fa54[];
struct Target00416660_004A1A6C { unsigned fn00416660_004A1A6C(unsigned, unsigned, unsigned); };
struct Dispatch00416660Slot8Args1 {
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
struct Field00416660_4618_unsignedchar { char prefix[4618]; unsigned char value; };
struct Field00416660_257_unsigned { char prefix[257]; unsigned value; };
struct Field00416660_261_unsigned { char prefix[261]; unsigned value; };
struct Field00416660_4666_unsignedchar { char prefix[4666]; unsigned char value; };
struct Field00416660_4665_unsignedchar { char prefix[4665]; unsigned char value; };
struct Field00416660_4664_unsignedchar { char prefix[4664]; unsigned char value; };
extern "C" unsigned fn00416660_0047EBE0(unsigned, unsigned);
struct RetailRecord00416660 : Base00416660 {
    virtual ~RetailRecord00416660();
    RetailRecord00416660();
};
RetailRecord00416660::RetailRecord00416660() : Base00416660(9)
{
    Frame416660 frame;
    frame.local4 = fn00416660_0047EBE0((unsigned)data00416660_52fa54, (unsigned)data00416660_52fa48);
    if (frame.local4 == 0) {
        ((Field00416660_4618_unsignedchar*)(this))->value = 1;
        return;
    }
    ((Target00416660_004A1A6C*)(((Field00416660_257_unsigned*)(this))->value))->fn00416660_004A1A6C(110, 110, frame.local4);
    ((Target00416660_004A1A6C*)(((Field00416660_261_unsigned*)(this))->value))->fn00416660_004A1A6C(110, 110, frame.local4);
    frame.local12 = frame.local4;
    frame.local8 = frame.local12;
    if (frame.local8 != 0) {
        ((Dispatch00416660Slot8Args1*)(frame.local8))->invoke(1);
        finishInlineOperation();
    }
    ((Field00416660_4666_unsignedchar*)(this))->value = 255;
    ((Field00416660_4665_unsignedchar*)(this))->value = 0;
    ((Field00416660_4664_unsignedchar*)(this))->value = 0;
}

#endif

#if RETAIL_ROUTINE == 0x41d0d1
struct Frame41d0d1 {
    unsigned local80;
    unsigned local76;
    unsigned local72;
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
static inline void finishInlineOperation() { return; }
struct Base0041d0d1 {
    virtual ~Base0041d0d1();
};
struct Target0041d0d1_004DC050 { unsigned fn0041d0d1_004DC050(); };
struct Dispatch0041d0d1Slot8Args1 {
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
struct Dispatch0041d0d1Slot39Args1 {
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
struct Field0041d0d1_156_unsigned { char prefix[156]; unsigned value; };
struct Field0041d0d1_160_unsigned { char prefix[160]; unsigned value; };
struct Field0041d0d1_132_unsigned { char prefix[132]; unsigned value; };
struct Field0041d0d1_176_unsigned { char prefix[176]; unsigned value; };
struct Field0041d0d1_172_unsigned { char prefix[172]; unsigned value; };
struct Field0041d0d1_192_unsigned { char prefix[192]; unsigned value; };
struct Field0041d0d1_184_unsigned { char prefix[184]; unsigned value; };
struct Field0041d0d1_180_unsigned { char prefix[180]; unsigned value; };
struct Field0041d0d1_188_unsigned { char prefix[188]; unsigned value; };
struct Field0041d0d1_196_unsigned { char prefix[196]; unsigned value; };
extern "C" unsigned fn0041d0d1_004242BB(unsigned);
struct RetailRecord0041d0d1 : Base0041d0d1 {
    virtual ~RetailRecord0041d0d1();
};
RetailRecord0041d0d1::~RetailRecord0041d0d1()
{
    Frame41d0d1 frame;
    if (((Field0041d0d1_156_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0041d0d1_156_unsigned*)(this))->value;
        frame.local4 = frame.local8;
        if (frame.local4 != 0) {
            ((Target0041d0d1_004DC050*)(frame.local4))->fn0041d0d1_004DC050();
            fn0041d0d1_004242BB(frame.local4);
            finishInlineOperation();
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_160_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0041d0d1_160_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Target0041d0d1_004DC050*)(frame.local12))->fn0041d0d1_004DC050();
            fn0041d0d1_004242BB(frame.local12);
            finishInlineOperation();
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_132_unsigned*)(this))->value != 0) {
        frame.local24 = ((Field0041d0d1_132_unsigned*)(this))->value;
        frame.local20 = frame.local24;
        if (frame.local20 != 0) {
            ((Dispatch0041d0d1Slot8Args1*)(frame.local20))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_176_unsigned*)(this))->value != 0) {
        frame.local32 = ((Field0041d0d1_176_unsigned*)(this))->value;
        frame.local28 = frame.local32;
        if (frame.local28 != 0) {
            ((Dispatch0041d0d1Slot39Args1*)(frame.local28))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_172_unsigned*)(this))->value != 0) {
        frame.local40 = ((Field0041d0d1_172_unsigned*)(this))->value;
        frame.local36 = frame.local40;
        if (frame.local36 != 0) {
            ((Dispatch0041d0d1Slot39Args1*)(frame.local36))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_192_unsigned*)(this))->value != 0) {
        frame.local48 = ((Field0041d0d1_192_unsigned*)(this))->value;
        frame.local44 = frame.local48;
        if (frame.local44 != 0) {
            ((Dispatch0041d0d1Slot39Args1*)(frame.local44))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_184_unsigned*)(this))->value != 0) {
        frame.local56 = ((Field0041d0d1_184_unsigned*)(this))->value;
        frame.local52 = frame.local56;
        if (frame.local52 != 0) {
            ((Dispatch0041d0d1Slot39Args1*)(frame.local52))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_180_unsigned*)(this))->value != 0) {
        frame.local64 = ((Field0041d0d1_180_unsigned*)(this))->value;
        frame.local60 = frame.local64;
        if (frame.local60 != 0) {
            ((Dispatch0041d0d1Slot39Args1*)(frame.local60))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_188_unsigned*)(this))->value != 0) {
        frame.local72 = ((Field0041d0d1_188_unsigned*)(this))->value;
        frame.local68 = frame.local72;
        if (frame.local68 != 0) {
            ((Dispatch0041d0d1Slot39Args1*)(frame.local68))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0041d0d1_196_unsigned*)(this))->value != 0) {
        frame.local80 = ((Field0041d0d1_196_unsigned*)(this))->value;
        frame.local76 = frame.local80;
        if (frame.local76 != 0) {
            ((Dispatch0041d0d1Slot39Args1*)(frame.local76))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x42ab38
struct Frame42ab38 {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base0042ab38 {
    virtual ~Base0042ab38();
};
struct Dispatch0042ab38Slot8Args1 {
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
struct Target0042ab38_004D426A { unsigned fn0042ab38_004D426A(unsigned); };
struct Target0042ab38_004D44C1 { unsigned fn0042ab38_004D44C1(unsigned); };
struct Field0042ab38_542_unsigned { char prefix[542]; unsigned value; };
struct Field0042ab38_550_unsigned { char prefix[550]; unsigned value; };
struct Field0042ab38_546_unsigned { char prefix[546]; unsigned value; };
struct Field0042ab38_554_unsigned { char prefix[554]; unsigned value; };
extern "C" unsigned global0042ab38_0053321C;
struct RetailRecord0042ab38 : Base0042ab38 {
    virtual ~RetailRecord0042ab38();
};
RetailRecord0042ab38::~RetailRecord0042ab38()
{
    Frame42ab38 frame;
    if (((Field0042ab38_542_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0042ab38_542_unsigned*)(this))->value;
        frame.local4 = frame.local8;
        if (frame.local4 != 0) {
            ((Dispatch0042ab38Slot8Args1*)(frame.local4))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0042ab38_550_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0042ab38_550_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch0042ab38Slot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0042ab38_546_unsigned*)(this))->value != 0) {
        frame.local24 = ((Field0042ab38_546_unsigned*)(this))->value;
        frame.local20 = frame.local24;
        if (frame.local20 != 0) {
            ((Dispatch0042ab38Slot8Args1*)(frame.local20))->invoke(1);
            finishInlineOperation();
        }
    }
    ((Target0042ab38_004D426A*)(global0042ab38_0053321C))->fn0042ab38_004D426A(((Field0042ab38_554_unsigned*)(this))->value);
    ((Target0042ab38_004D44C1*)(global0042ab38_0053321C))->fn0042ab38_004D44C1(((Field0042ab38_554_unsigned*)(this))->value);
}

#endif

#if RETAIL_ROUTINE == 0x436f06
struct Frame436f06 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base00436f06 {
    virtual ~Base00436f06();
};
struct Dispatch00436f06Slot8Args1 {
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
struct Field00436f06_140_unsigned { char prefix[140]; unsigned value; };
struct Field00436f06_1264_unsigned { char prefix[1264]; unsigned value; };
struct RetailRecord00436f06 : Base00436f06 {
    unsigned fn00436f06_004BE535(unsigned);
    virtual ~RetailRecord00436f06();
};
RetailRecord00436f06::~RetailRecord00436f06()
{
    Frame436f06 frame;
    frame.local8 = 2200;
    for (; (int)frame.local8 <= (int)2202; ++frame.local8) {
        frame.local4 = fn00436f06_004BE535(frame.local8);
        ((Field00436f06_140_unsigned*)(frame.local4))->value = 0;
    }
    if (((Field00436f06_1264_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field00436f06_1264_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch00436f06Slot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x43840b
struct Frame43840b {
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
struct Base0043840b {
    virtual ~Base0043840b();
};
struct Dispatch0043840bSlot8Args1 {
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
struct Field0043840b_252_unsigned { char prefix[252]; unsigned value; };
struct Field0043840b_256_unsigned { char prefix[256]; unsigned value; };
struct Field0043840b_260_unsigned { char prefix[260]; unsigned value; };
struct Field0043840b_272_unsigned { char prefix[272]; unsigned value; };
extern "C" unsigned fn0043840b_004242BB(unsigned);
struct RetailRecord0043840b : Base0043840b {
    virtual ~RetailRecord0043840b();
};
RetailRecord0043840b::~RetailRecord0043840b()
{
    Frame43840b frame;
    if (((Field0043840b_252_unsigned*)(this))->value != 0) {
        frame.local4 = ((Field0043840b_252_unsigned*)(this))->value;
        frame.local28 = frame.local4;
        fn0043840b_004242BB(frame.local28);
    }
    if (((Field0043840b_256_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0043840b_256_unsigned*)(this))->value;
        frame.local32 = frame.local8;
        fn0043840b_004242BB(frame.local32);
    }
    if (((Field0043840b_260_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0043840b_260_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch0043840bSlot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0043840b_272_unsigned*)(this))->value != 0) {
        frame.local24 = ((Field0043840b_272_unsigned*)(this))->value;
        frame.local20 = frame.local24;
        if (frame.local20 != 0) {
            ((Dispatch0043840bSlot8Args1*)(frame.local20))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x43ae5c
struct Frame43ae5c {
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
static inline void finishInlineOperation() { return; }
struct Base0043ae5c {
    virtual ~Base0043ae5c();
};
struct Dispatch0043ae5cSlot8Args1 {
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
struct Target0043ae5c_004DC050 { unsigned fn0043ae5c_004DC050(); };
struct Field0043ae5c_240_unsigned { char prefix[240]; unsigned value; };
struct Field0043ae5c_248_unsigned { char prefix[248]; unsigned value; };
struct Field0043ae5c_232_unsigned { char prefix[232]; unsigned value; };
struct Field0043ae5c_236_unsigned { char prefix[236]; unsigned value; };
struct Field0043ae5c_244_unsigned { char prefix[244]; unsigned value; };
struct Field0043ae5c_308_unsigned { char prefix[308]; unsigned value; };
extern "C" unsigned fn0043ae5c_004242BB(unsigned);
struct RetailRecord0043ae5c : Base0043ae5c {
    virtual ~RetailRecord0043ae5c();
};
RetailRecord0043ae5c::~RetailRecord0043ae5c()
{
    Frame43ae5c frame;
    if (((Field0043ae5c_240_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field0043ae5c_240_unsigned*)(this))->value;
        frame.local4 = frame.local8;
        if (frame.local4 != 0) {
            ((Dispatch0043ae5cSlot8Args1*)(frame.local4))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0043ae5c_248_unsigned*)(this))->value != 0) {
        frame.local16 = ((Field0043ae5c_248_unsigned*)(this))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch0043ae5cSlot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0043ae5c_232_unsigned*)(this))->value != 0) {
        frame.local20 = ((Field0043ae5c_232_unsigned*)(this))->value;
        frame.local44 = frame.local20;
        fn0043ae5c_004242BB(frame.local44);
    }
    if (((Field0043ae5c_236_unsigned*)(this))->value != 0) {
        frame.local24 = ((Field0043ae5c_236_unsigned*)(this))->value;
        frame.local48 = frame.local24;
        fn0043ae5c_004242BB(frame.local48);
    }
    if (((Field0043ae5c_244_unsigned*)(this))->value != 0) {
        frame.local32 = ((Field0043ae5c_244_unsigned*)(this))->value;
        frame.local28 = frame.local32;
        if (frame.local28 != 0) {
            ((Dispatch0043ae5cSlot8Args1*)(frame.local28))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0043ae5c_308_unsigned*)(this))->value != 0) {
        frame.local40 = ((Field0043ae5c_308_unsigned*)(this))->value;
        frame.local36 = frame.local40;
        if (frame.local36 != 0) {
            ((Target0043ae5c_004DC050*)(frame.local36))->fn0043ae5c_004DC050();
            fn0043ae5c_004242BB(frame.local36);
            finishInlineOperation();
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x471635
struct Frame471635 {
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
struct Base00471635 {
    virtual ~Base00471635();
};
struct Target00471635_004D426A { unsigned fn00471635_004D426A(unsigned); };
struct Target00471635_004D44C1 { unsigned fn00471635_004D44C1(unsigned); };
struct Dispatch00471635Slot8Args1 {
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
struct Field00471635_240_unsigned { char prefix[240]; unsigned value; };
struct Field00471635_244_unsigned { char prefix[244]; unsigned value; };
struct Indexed00471635_324_unsigned { char prefix[324]; unsigned value[1]; };
struct Indexed00471635_248_unsigned { char prefix[248]; unsigned value[1]; };
struct Field00471635_236_unsigned { char prefix[236]; unsigned value; };
struct Field00471635_232_unsigned { char prefix[232]; unsigned value; };
extern "C" unsigned global00471635_0053321C;
extern "C" unsigned fn00471635_004242BB(unsigned);
struct RetailRecord00471635 : Base00471635 {
    virtual ~RetailRecord00471635();
};
RetailRecord00471635::~RetailRecord00471635()
{
    Frame471635 frame;
    if (((Field00471635_240_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field00471635_240_unsigned*)(this))->value;
        frame.local32 = frame.local8;
        fn00471635_004242BB(frame.local32);
    }
    if (((Field00471635_244_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field00471635_244_unsigned*)(this))->value;
        frame.local36 = frame.local12;
        fn00471635_004242BB(frame.local36);
    }
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)128; ++frame.local4) {
        if (((Indexed00471635_324_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local16 = ((Indexed00471635_324_unsigned*)(this))->value[frame.local4];
            frame.local40 = frame.local16;
            fn00471635_004242BB(frame.local40);
        }
    }
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)14; ++frame.local4) {
        frame.local20 = ((Indexed00471635_248_unsigned*)(this))->value[frame.local4];
        frame.local44 = frame.local20;
        fn00471635_004242BB(frame.local44);
    }
    ((Target00471635_004D426A*)(global00471635_0053321C))->fn00471635_004D426A(((Field00471635_236_unsigned*)(this))->value);
    ((Target00471635_004D44C1*)(global00471635_0053321C))->fn00471635_004D44C1(((Field00471635_236_unsigned*)(this))->value);
    if (((Field00471635_232_unsigned*)(this))->value != 0) {
        frame.local28 = ((Field00471635_232_unsigned*)(this))->value;
        frame.local24 = frame.local28;
        if (frame.local24 != 0) {
            ((Dispatch00471635Slot8Args1*)(frame.local24))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x477e7f
struct Frame477e7f {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base00477e7f {
    virtual ~Base00477e7f();
};
struct Dispatch00477e7fSlot39Args1 {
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
struct Field00477e7f_284_unsigned { char prefix[284]; unsigned value; };
struct Indexed00477e7f_232_unsigned { char prefix[232]; unsigned value[1]; };
extern "C" unsigned fn00477e7f_004242BB(unsigned);
struct RetailRecord00477e7f : Base00477e7f {
    virtual ~RetailRecord00477e7f();
};
RetailRecord00477e7f::~RetailRecord00477e7f()
{
    Frame477e7f frame;
    if (((Field00477e7f_284_unsigned*)(this))->value != 0) {
        frame.local8 = ((Field00477e7f_284_unsigned*)(this))->value;
        frame.local20 = frame.local8;
        fn00477e7f_004242BB(frame.local20);
    }
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)13; ++frame.local4) {
        if (((Indexed00477e7f_232_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local16 = ((Indexed00477e7f_232_unsigned*)(this))->value[frame.local4];
            frame.local12 = frame.local16;
            if (frame.local12 != 0) {
                ((Dispatch00477e7fSlot39Args1*)(frame.local12))->invoke(1);
                finishInlineOperation();
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x47e105
struct Frame47e105 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
static inline void finishInlineOperation() { return; }
struct Base0047e105 {
    virtual ~Base0047e105();
};
struct Dispatch0047e105Slot8Args1 {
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
struct Field0047e105_132_unsigned { char prefix[132]; unsigned value; };
struct Field0047e105_161_unsigned { char prefix[161]; unsigned value; };
struct Field0047e105_140_unsigned { char prefix[140]; unsigned value; };
extern "C" unsigned fn0047e105_004242BB(unsigned);
struct RetailRecord0047e105 : Base0047e105 {
    virtual ~RetailRecord0047e105();
};
RetailRecord0047e105::~RetailRecord0047e105()
{
    Frame47e105 frame;
    if (((Field0047e105_132_unsigned*)(this))->value == 0) {
        return;
    }
    if (((Field0047e105_161_unsigned*)(this))->value != 0) {
        frame.local4 = ((Field0047e105_161_unsigned*)(this))->value;
        frame.local16 = frame.local4;
        fn0047e105_004242BB(frame.local16);
    }
    if (((Field0047e105_140_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field0047e105_140_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            ((Dispatch0047e105Slot8Args1*)(frame.local8))->invoke(1);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x493676
struct Frame493676 {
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
static inline void finishInlineOperation() { return; }
struct Base00493676 {
    virtual ~Base00493676();
};
struct Dispatch00493676Slot39Args1 {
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
struct Dispatch00493676Slot8Args1 {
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
struct Field00493676_349_unsigned { char prefix[349]; unsigned value; };
struct Field00493676_341_unsigned { char prefix[341]; unsigned value; };
struct Field00493676_345_unsigned { char prefix[345]; unsigned value; };
struct Field00493676_333_unsigned { char prefix[333]; unsigned value; };
struct Field00493676_329_unsigned { char prefix[329]; unsigned value; };
struct Indexed00493676_273_unsigned { char prefix[273]; unsigned value[1]; };
struct RetailRecord00493676 : Base00493676 {
    virtual ~RetailRecord00493676();
};
RetailRecord00493676::~RetailRecord00493676()
{
    Frame493676 frame;
    frame.local12 = ((Field00493676_349_unsigned*)(this))->value;
    frame.local8 = frame.local12;
    if (frame.local8 != 0) {
        ((Dispatch00493676Slot39Args1*)(frame.local8))->invoke(1);
        finishInlineOperation();
    }
    frame.local20 = ((Field00493676_341_unsigned*)(this))->value;
    frame.local16 = frame.local20;
    if (frame.local16 != 0) {
        ((Dispatch00493676Slot39Args1*)(frame.local16))->invoke(1);
        finishInlineOperation();
    }
    frame.local28 = ((Field00493676_345_unsigned*)(this))->value;
    frame.local24 = frame.local28;
    if (frame.local24 != 0) {
        ((Dispatch00493676Slot39Args1*)(frame.local24))->invoke(1);
        finishInlineOperation();
    }
    frame.local36 = ((Field00493676_333_unsigned*)(this))->value;
    frame.local32 = frame.local36;
    if (frame.local32 != 0) {
        ((Dispatch00493676Slot39Args1*)(frame.local32))->invoke(1);
        finishInlineOperation();
    }
    frame.local44 = ((Field00493676_329_unsigned*)(this))->value;
    frame.local40 = frame.local44;
    if (frame.local40 != 0) {
        ((Dispatch00493676Slot39Args1*)(frame.local40))->invoke(1);
        finishInlineOperation();
    }
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)14; ++frame.local4) {
        if (((Indexed00493676_273_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local52 = ((Indexed00493676_273_unsigned*)(this))->value[frame.local4];
            frame.local48 = frame.local52;
            if (frame.local48 != 0) {
                ((Dispatch00493676Slot8Args1*)(frame.local48))->invoke(1);
                finishInlineOperation();
            }
        }
    }
}

#endif
