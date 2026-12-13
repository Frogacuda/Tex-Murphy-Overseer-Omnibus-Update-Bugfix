#pragma pack(1)
#if RETAIL_ROUTINE == 0x4f7a3c
struct Field004f7a3c_12_unsigned { char prefix[12]; unsigned value; };
struct Field004f7a3c_562_unsignedshort { char prefix[562]; unsigned short value; };
struct Field004f7a3c_348_unsigned { char prefix[348]; unsigned value; };
extern "C" unsigned fn004f7a3c_0051E900(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned short);
struct RetailRecord004f7a3c {
    unsigned operation004f7a3cResult(unsigned arg1);
};
unsigned RetailRecord004f7a3c::operation004f7a3cResult(unsigned arg1)
{
    ((Field004f7a3c_12_unsigned*)(this))->value = arg1;
    return (unsigned)(fn004f7a3c_0051E900(((Field004f7a3c_348_unsigned*)(this))->value, 0, 0, 640, 480, 1280, (unsigned short)(((Field004f7a3c_562_unsignedshort*)(this))->value)));
}

#endif

#if RETAIL_ROUTINE == 0x44de3e
static inline void finishInlineOperation() { return; }
struct Frame44de3e {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044de3e_00466114 { unsigned fn0044de3e_00466114(unsigned, unsigned, unsigned char); };
struct Field0044de3e_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044de3e_00533224;
struct RetailRecord0044de3e {
    void operation0044de3eVoid();
};
void RetailRecord0044de3e::operation0044de3eVoid()
{
    Frame44de3e frame;
    frame.local8 = ((Field0044de3e_20_unsigned*)(this))->value;
    ++((Field0044de3e_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local4 = *(unsigned char*)(frame.local8);
    frame.local12 = ((Field0044de3e_20_unsigned*)(this))->value;
    ++((Field0044de3e_20_unsigned*)(this))->value;
    finishInlineOperation();
    ((Target0044de3e_00466114*)(global0044de3e_00533224))->fn0044de3e_00466114(frame.local4, 0, (unsigned char)(*(unsigned char*)(frame.local12)));
    *(unsigned char*)(this) = 0;
}

#endif

#if RETAIL_ROUTINE == 0x44e7d5
static inline void finishInlineOperation() { return; }
struct Target0044e7d5_00438B90 { unsigned fn0044e7d5_00438B90(unsigned char); };
struct Field0044e7d5_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044e7d5_192_unsigned { char prefix[192]; unsigned value; };
struct Field0044e7d5_152_unsigned { char prefix[152]; unsigned value; };
extern "C" unsigned global0044e7d5_00533220;
extern "C" unsigned global0044e7d5_00533214;
struct RetailRecord0044e7d5 {
    unsigned fn0044e7d5_004504EA();
    void operation0044e7d5Void();
};
void RetailRecord0044e7d5::operation0044e7d5Void()
{
    unsigned local4;
    local4 = ((Field0044e7d5_20_unsigned*)(this))->value;
    ++((Field0044e7d5_20_unsigned*)(this))->value;
    finishInlineOperation();
    ((Target0044e7d5_00438B90*)(((Field0044e7d5_192_unsigned*)(global0044e7d5_00533220))->value))->fn0044e7d5_00438B90((unsigned char)(*(unsigned char*)(local4)));
    finishInlineOperation();
    if (((Field0044e7d5_152_unsigned*)(global0044e7d5_00533214))->value != 0) {
        fn0044e7d5_004504EA();
    }
}

#endif

#if RETAIL_ROUTINE == 0x4508af
static inline void finishInlineOperation() { return; }
struct Frame4508af {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data004508af_55b718[];
struct Target004508af_0044430E { unsigned fn004508af_0044430E(unsigned, unsigned char); };
struct Target004508af_0047DBDB { unsigned fn004508af_0047DBDB(); };
struct Target004508af_0046335B { unsigned fn004508af_0046335B(unsigned); };
struct Field004508af_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned char global004508af_0055B81D;
extern "C" unsigned global004508af_00533230;
extern "C" unsigned global004508af_00533D48;
struct RetailRecord004508af {
    unsigned fn004508af_004144C1();
    void operation004508afVoid();
};
void RetailRecord004508af::operation004508afVoid()
{
    Frame4508af frame;
    frame.local4 = (fn004508af_004144C1() & 65535);
    frame.local12 = ((Field004508af_20_unsigned*)(this))->value;
    ++((Field004508af_20_unsigned*)(this))->value;
    finishInlineOperation();
    ((Target004508af_0044430E*)((unsigned)data004508af_55b718))->fn004508af_0044430E(frame.local4, (unsigned char)(*(unsigned char*)(frame.local12)));
    frame.local8 = 1;
    finishInlineOperation();
    if (global004508af_0055B81D == 0) {
        if (((Target004508af_0047DBDB*)(global004508af_00533230))->fn004508af_0047DBDB() == 0) {
            frame.local8 = 0;
        }
    }
    ((Target004508af_0046335B*)(global004508af_00533D48))->fn004508af_0046335B(frame.local8);
}

#endif

#if RETAIL_ROUTINE == 0x451422
static inline void finishInlineOperation() { return; }
struct Frame451422 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data00451422_55b718[];
struct Target00451422_0044450F { unsigned fn00451422_0044450F(unsigned, unsigned char); };
struct Target00451422_0047DBDB { unsigned fn00451422_0047DBDB(); };
struct Target00451422_00426D5C { unsigned fn00451422_00426D5C(unsigned, unsigned); };
struct Field00451422_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned char global00451422_0055B81D;
extern "C" unsigned global00451422_00533230;
extern "C" unsigned global00451422_005300B8;
struct RetailRecord00451422 {
    void operation00451422Void();
};
void RetailRecord00451422::operation00451422Void()
{
    Frame451422 frame;
    frame.local12 = ((Field00451422_20_unsigned*)(this))->value;
    ++((Field00451422_20_unsigned*)(this))->value;
    finishInlineOperation();
    frame.local8 = *(unsigned char*)(frame.local12);
    frame.local16 = ((Field00451422_20_unsigned*)(this))->value;
    ++((Field00451422_20_unsigned*)(this))->value;
    finishInlineOperation();
    ((Target00451422_0044450F*)((unsigned)data00451422_55b718))->fn00451422_0044450F(frame.local8, (unsigned char)(*(unsigned char*)(frame.local16)));
    frame.local4 = 1;
    finishInlineOperation();
    if (global00451422_0055B81D == 0) {
        if (((Target00451422_0047DBDB*)(global00451422_00533230))->fn00451422_0047DBDB() == 0) {
            frame.local4 = 0;
        }
    }
    ((Target00451422_00426D5C*)(global00451422_005300B8))->fn00451422_00426D5C(frame.local4, 0xffffffffu);
}

#endif
