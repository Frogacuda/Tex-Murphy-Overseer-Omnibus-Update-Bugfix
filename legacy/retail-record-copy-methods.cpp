#pragma pack(1)
#if RETAIL_ROUTINE == 0x4196cc
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct Dispatch004196ccSlot45Args0 {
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
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual unsigned invoke();
};
struct Field004196cc_4728_unsigned { char prefix[4728]; unsigned value; };
struct Field004196cc_4700_unsignedchar { char prefix[4700]; unsigned char value; };
struct RetailRecord004196cc {
    unsigned fn004196cc_00432498();
    unsigned fn004196cc_00418533();
    unsigned operation004196ccResult();
};
unsigned RetailRecord004196cc::operation004196ccResult()
{
    fn004196cc_00432498();
    ((Dispatch004196ccSlot45Args0*)(((Field004196cc_4728_unsigned*)(this))->value))->invoke();
    memset((void*)(((unsigned)this + 4686)), 32, 15);
    ((Field004196cc_4700_unsignedchar*)(this))->value = 0;
    return (unsigned)(fn004196cc_00418533());
}

#endif

#if RETAIL_ROUTINE == 0x4441b1
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct RecordCopy004441b1Size16 { unsigned char bytes[16]; };
struct RetailRecord004441b1 {
    unsigned fn004441b1_00443D96(unsigned);
    void operation004441b1Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004441b1::operation004441b1Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = fn004441b1_00443D96(arg1);
    if (local4 != 0) {
        *(RecordCopy004441b1Size16*)(arg2) = *(const RecordCopy004441b1Size16*)(local4);
    } else {
        memset((void*)(arg2), 0, 16);
    }
}

#endif

#if RETAIL_ROUTINE == 0x444675
struct Field00444675_7077_unsignedchar { char prefix[7077]; unsigned char value; };
struct Block00444675Size128 { unsigned char bytes[128]; };
struct RecordCopy00444675Size10 { unsigned char bytes[10]; };
struct Block00444675Size256 { unsigned char bytes[256]; };
struct RetailRecord00444675 {
    void operation00444675Void();
};
void RetailRecord00444675::operation00444675Void()
{
    if (((Field00444675_7077_unsignedchar*)(this))->value != 0) {
        *(Block00444675Size128*)(((unsigned)this + 4219)) = *(Block00444675Size128*)(((unsigned)this + 4613));
        *(RecordCopy00444675Size10*)(((unsigned)this + 4347)) = *(const RecordCopy00444675Size10*)(((unsigned)this + 4741));
        *(Block00444675Size256*)(((unsigned)this + 4357)) = *(Block00444675Size256*)(((unsigned)this + 4751));
        ((Field00444675_7077_unsignedchar*)(this))->value = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x44474a
struct Field0044474a_7077_unsignedchar { char prefix[7077]; unsigned char value; };
struct Block0044474aSize128 { unsigned char bytes[128]; };
struct RecordCopy0044474aSize10 { unsigned char bytes[10]; };
struct Block0044474aSize256 { unsigned char bytes[256]; };
struct RetailRecord0044474a {
    void operation0044474aVoid();
};
void RetailRecord0044474a::operation0044474aVoid()
{
    if (((Field0044474a_7077_unsignedchar*)(this))->value == 0) {
        *(Block0044474aSize128*)(((unsigned)this + 4613)) = *(Block0044474aSize128*)(((unsigned)this + 4219));
        *(RecordCopy0044474aSize10*)(((unsigned)this + 4741)) = *(const RecordCopy0044474aSize10*)(((unsigned)this + 4347));
        *(Block0044474aSize256*)(((unsigned)this + 4751)) = *(Block0044474aSize256*)(((unsigned)this + 4357));
        ((Field0044474a_7077_unsignedchar*)(this))->value = 1;
    }
}

#endif

#if RETAIL_ROUTINE == 0x50ad72
struct RecordCopy0050ad72Size12 { unsigned char bytes[12]; };
struct Field0050ad72_124_unsigned { char prefix[124]; unsigned value; };
struct Field0050ad72_128_unsigned { char prefix[128]; unsigned value; };
struct Field0050ad72_132_unsigned { char prefix[132]; unsigned value; };
struct RetailRecord0050ad72 {
    unsigned fn0050ad72_0050A9DD(unsigned, unsigned);
    unsigned operation0050ad72Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5);
};
unsigned RetailRecord0050ad72::operation0050ad72Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5)
{
    *(RecordCopy0050ad72Size12*)(((unsigned)this + 112)) = *(const RecordCopy0050ad72Size12*)((unsigned)&(arg1));
    ((Field0050ad72_124_unsigned*)(this))->value = arg4;
    ((Field0050ad72_128_unsigned*)(this))->value = arg5;
    ((Field0050ad72_132_unsigned*)(this))->value = ((Field0050ad72_128_unsigned*)(this))->value;
    fn0050ad72_0050A9DD(0, 1);
    return (unsigned)(((int)((((Field0050ad72_132_unsigned*)(this))->value - ((Field0050ad72_128_unsigned*)(this))->value)) / (int)(12)));
}

#endif

#if RETAIL_ROUTINE == 0x405286
static inline void finishInlineOperation() { return; }
struct Frame405286 {
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch00405286Slot8Args1 {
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
struct Target00405286_004C13A0 { unsigned fn00405286_004C13A0(unsigned); };
struct Target00405286_004A1726 { unsigned fn00405286_004A1726(unsigned, unsigned, unsigned, unsigned); };
struct Target00405286_004C1717 { unsigned fn00405286_004C1717(); };
struct Field00405286_16_unsigned { char prefix[16]; unsigned value; };
struct RecordCopy00405286Size16 { unsigned char bytes[16]; };
extern "C" unsigned global00405286_00533214;
struct RetailRecord00405286 {
    void operation00405286Void();
};
void RetailRecord00405286::operation00405286Void()
{
    Frame405286 frame;
    if (((Field00405286_16_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field00405286_16_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            ((Dispatch00405286Slot8Args1*)(frame.local8))->invoke(1);
            finishInlineOperation();
        }
    }
    frame.local4 = ((Target00405286_004C13A0*)(global00405286_00533214))->fn00405286_004C13A0((unsigned)this);
    *(RecordCopy00405286Size16*)((unsigned)&(frame.local28)) = *(const RecordCopy00405286Size16*)(((unsigned)this + 20));
    finishInlineOperation();
    ((Field00405286_16_unsigned*)(this))->value = ((Target00405286_004A1726*)(frame.local4))->fn00405286_004A1726(frame.local28, frame.local24, frame.local20, frame.local16);
    ((Target00405286_004C1717*)(global00405286_00533214))->fn00405286_004C1717();
}

#endif

#if RETAIL_ROUTINE == 0x411417
static inline void finishInlineOperation() { return; }
struct Frame411417 {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00411417_004C13A0 { unsigned fn00411417_004C13A0(unsigned); };
struct Target00411417_0041C063 { unsigned fn00411417_0041C063(unsigned, unsigned); };
struct Target00411417_004C1717 { unsigned fn00411417_004C1717(); };
struct Field00411417_28_unsigned { char prefix[28]; unsigned value; };
struct Field00411417_8_unsigned { char prefix[8]; unsigned value; };
struct Field00411417_441_unsigned { char prefix[441]; unsigned value; };
struct RecordCopy00411417Size16 { unsigned char bytes[16]; };
struct Field00411417_257_unsigned { char prefix[257]; unsigned value; };
extern "C" unsigned global00411417_00533214;
struct RetailRecord00411417 {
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
    virtual unsigned slot61();
    unsigned fn00411417_004125E9();
    unsigned fn00411417_004124B5();
    void operation00411417Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00411417::operation00411417Void(unsigned arg1, unsigned arg2)
{
    Frame411417 frame;
    finishInlineOperation();
    finishInlineOperation();
    if (((Field00411417_8_unsigned*)(((Field00411417_28_unsigned*)(global00411417_00533214))->value))->value == 800) {
        frame.local4 = ((Target00411417_004C13A0*)(global00411417_00533214))->fn00411417_004C13A0(0);
        ((Target00411417_0041C063*)(((Field00411417_441_unsigned*)(this))->value))->fn00411417_0041C063(frame.local4, arg2);
        ((Target00411417_004C1717*)(global00411417_00533214))->fn00411417_004C1717();
        return;
    }
    fn00411417_004125E9();
    frame.local24 = ((Field00411417_441_unsigned*)(this))->value;
    *(RecordCopy00411417Size16*)((unsigned)&(frame.local20)) = *(const RecordCopy00411417Size16*)((frame.local24 + 20));
    finishInlineOperation();
    slot60(frame.local20, frame.local16, frame.local12, frame.local8);
    ((Target00411417_0041C063*)(((Field00411417_441_unsigned*)(this))->value))->fn00411417_0041C063(((Field00411417_257_unsigned*)(this))->value, arg2);
    fn00411417_004124B5();
    if (arg1 != 0) {
        slot61();
    }
}

#endif

#if RETAIL_ROUTINE == 0x43e912
static inline void finishInlineOperation() { return; }
struct Frame43e912 {
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0043e912_004C13A0 { unsigned fn0043e912_004C13A0(unsigned); };
struct Dispatch0043e912Slot10Args4 {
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
struct Target0043e912_0049E9EA { unsigned fn0043e912_0049E9EA(unsigned, unsigned, unsigned, unsigned); };
struct Target0043e912_004C1717 { unsigned fn0043e912_004C1717(); };
struct Field0043e912_88_unsigned { char prefix[88]; unsigned value; };
struct RecordCopy0043e912Size16 { unsigned char bytes[16]; };
extern "C" unsigned global0043e912_00533214;
struct RetailRecord0043e912 {
    void operation0043e912Void(unsigned arg1);
};
void RetailRecord0043e912::operation0043e912Void(unsigned arg1)
{
    Frame43e912 frame;
    frame.local4 = ((Target0043e912_004C13A0*)(global0043e912_00533214))->fn0043e912_004C13A0(0);
    frame.local28 = ((Field0043e912_88_unsigned*)(frame.local4))->value;
    ((Field0043e912_88_unsigned*)(frame.local4))->value = 1;
    finishInlineOperation();
    ((Dispatch0043e912Slot10Args4*)(frame.local4))->invoke((unsigned)&(frame.local8), 0, 0, 0);
    *(RecordCopy0043e912Size16*)((unsigned)&(frame.local24)) = *(const RecordCopy0043e912Size16*)((arg1 + 20));
    finishInlineOperation();
    ((Target0043e912_0049E9EA*)(frame.local4))->fn0043e912_0049E9EA(frame.local24, frame.local20, frame.local16, frame.local12);
    ((Target0043e912_004C1717*)(global0043e912_00533214))->fn0043e912_004C1717();
}

#endif

#if RETAIL_ROUTINE == 0x45edbe
struct Frame45edbe {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0045edbe_8_unsigned { char prefix[8]; unsigned value; };
struct Field0045edbe_4_unsigned { char prefix[4]; unsigned value; };
struct RecordCopy0045edbeSize12 { unsigned char bytes[12]; };
extern "C" unsigned fn0045edbe_004600B0(unsigned, unsigned);
extern "C" unsigned fn0045edbe_0044A67A(unsigned);
extern "C" unsigned fn0045edbe_0044A755(unsigned);
struct RetailRecord0045edbe {
    unsigned operation0045edbeResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0045edbe::operation0045edbeResult(unsigned arg1, unsigned arg2)
{
    Frame45edbe frame;
    frame.local8 = fn0045edbe_004600B0(0xfffffb89u, arg2);
    frame.local16 = ((Field0045edbe_8_unsigned*)(this))->value;
    frame.local12 = fn0045edbe_0044A67A(frame.local8);
    frame.local4 = fn0045edbe_0044A755(frame.local8);
    ((Field0045edbe_8_unsigned*)(this))->value = (fn0045edbe_004600B0(((Field0045edbe_8_unsigned*)(this))->value, frame.local12) - fn0045edbe_004600B0(((Field0045edbe_4_unsigned*)(this))->value, frame.local4));
    ((Field0045edbe_4_unsigned*)(this))->value = (fn0045edbe_004600B0(((Field0045edbe_4_unsigned*)(this))->value, frame.local12) + fn0045edbe_004600B0(frame.local16, frame.local4));
    *(RecordCopy0045edbeSize12*)(arg1) = *(const RecordCopy0045edbeSize12*)(this);
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x45f37d
static inline void finishInlineOperation() { return; }
struct Frame45f37d {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0045f37d_32_unsigned { char prefix[32]; unsigned value; };
struct Field0045f37d_8_unsigned { char prefix[8]; unsigned value; };
struct Field0045f37d_16_unsigned { char prefix[16]; unsigned value; };
struct Field0045f37d_4_unsigned { char prefix[4]; unsigned value; };
struct Field0045f37d_48_unsigned { char prefix[48]; unsigned value; };
struct Field0045f37d_36_unsigned { char prefix[36]; unsigned value; };
struct Field0045f37d_20_unsigned { char prefix[20]; unsigned value; };
struct Field0045f37d_52_unsigned { char prefix[52]; unsigned value; };
struct Field0045f37d_40_unsigned { char prefix[40]; unsigned value; };
struct Field0045f37d_24_unsigned { char prefix[24]; unsigned value; };
struct Field0045f37d_56_unsigned { char prefix[56]; unsigned value; };
struct Field0045f37d_44_unsigned { char prefix[44]; unsigned value; };
struct Field0045f37d_28_unsigned { char prefix[28]; unsigned value; };
struct Field0045f37d_12_unsigned { char prefix[12]; unsigned value; };
struct Field0045f37d_60_unsigned { char prefix[60]; unsigned value; };
struct RecordCopy0045f37dSize12 { unsigned char bytes[12]; };
extern "C" unsigned fn0045f37d_004600B0(unsigned, unsigned);
extern "C" unsigned fn0045f37d_004600E0(unsigned, unsigned);
struct RetailRecord0045f37d {
    unsigned operation0045f37dResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0045f37d::operation0045f37dResult(unsigned arg1, unsigned arg2)
{
    Frame45f37d frame;
    finishInlineOperation();
    frame.local12 = (((fn0045f37d_004600B0(((Field0045f37d_8_unsigned*)(this))->value, ((Field0045f37d_32_unsigned*)(arg2))->value) + fn0045f37d_004600B0(((Field0045f37d_4_unsigned*)(this))->value, ((Field0045f37d_16_unsigned*)(arg2))->value)) + fn0045f37d_004600B0(*(unsigned*)(this), *(unsigned*)(arg2))) + ((Field0045f37d_48_unsigned*)(arg2))->value);
    frame.local8 = (((fn0045f37d_004600B0(((Field0045f37d_8_unsigned*)(this))->value, ((Field0045f37d_36_unsigned*)(arg2))->value) + fn0045f37d_004600B0(((Field0045f37d_4_unsigned*)(this))->value, ((Field0045f37d_20_unsigned*)(arg2))->value)) + fn0045f37d_004600B0(*(unsigned*)(this), ((Field0045f37d_4_unsigned*)(arg2))->value)) + ((Field0045f37d_52_unsigned*)(arg2))->value);
    frame.local4 = (((fn0045f37d_004600B0(((Field0045f37d_8_unsigned*)(this))->value, ((Field0045f37d_40_unsigned*)(arg2))->value) + fn0045f37d_004600B0(((Field0045f37d_4_unsigned*)(this))->value, ((Field0045f37d_24_unsigned*)(arg2))->value)) + fn0045f37d_004600B0(*(unsigned*)(this), ((Field0045f37d_8_unsigned*)(arg2))->value)) + ((Field0045f37d_56_unsigned*)(arg2))->value);
    frame.local16 = (((fn0045f37d_004600B0(((Field0045f37d_8_unsigned*)(this))->value, ((Field0045f37d_44_unsigned*)(arg2))->value) + fn0045f37d_004600B0(((Field0045f37d_4_unsigned*)(this))->value, ((Field0045f37d_28_unsigned*)(arg2))->value)) + fn0045f37d_004600B0(*(unsigned*)(this), ((Field0045f37d_12_unsigned*)(arg2))->value)) + ((Field0045f37d_60_unsigned*)(arg2))->value);
    if (frame.local16 != 0) {
        if (frame.local16 != 65536) {
            frame.local12 = fn0045f37d_004600E0(frame.local12, frame.local16);
            frame.local8 = fn0045f37d_004600E0(frame.local8, frame.local16);
        }
    }
    *(RecordCopy0045f37dSize12*)(arg1) = *(const RecordCopy0045f37dSize12*)((unsigned)&(frame.local12));
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x4726cd
static inline void finishInlineOperation() { return; }
struct Frame4726cd {
    unsigned local40;
    unsigned local36;
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned char unused28[4];
    unsigned local8;
    unsigned local4;
};
struct Field004726cd_4_unsigned { char prefix[4]; unsigned value; };
struct RecordCopy004726cdSize16 { unsigned char bytes[16]; };
struct Field004726cd_164_unsigned { char prefix[164]; unsigned value; };
struct Field004726cd_172_unsigned { char prefix[172]; unsigned value; };
struct Field004726cd_132_unsigned { char prefix[132]; unsigned value; };
struct Field004726cd_8_unsigned { char prefix[8]; unsigned value; };
struct Field004726cd_160_unsigned { char prefix[160]; unsigned value; };
struct Field004726cd_168_unsigned { char prefix[168]; unsigned value; };
struct Field004726cd_220_unsigned { char prefix[220]; unsigned value; };
struct Field004726cd_12_unsigned { char prefix[12]; unsigned value; };
struct Field004726cd_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global004726cd_00533214;
struct RetailRecord004726cd {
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
    virtual unsigned slot47(unsigned, unsigned);
    virtual unsigned slot48(unsigned, unsigned, unsigned);
    void operation004726cdVoid();
};
void RetailRecord004726cd::operation004726cdVoid()
{
    Frame4726cd frame;
    finishInlineOperation();
    frame.local40 = ((Field004726cd_4_unsigned*)(global004726cd_00533214))->value;
    *(RecordCopy004726cdSize16*)((unsigned)&(frame.local16)) = *(const RecordCopy004726cdSize16*)((frame.local40 + 20));
    finishInlineOperation();
    finishInlineOperation();
    frame.local20 = (frame.local4 + 0xffffffffu);
    ((Field004726cd_164_unsigned*)(this))->value = frame.local20;
    finishInlineOperation();
    finishInlineOperation();
    frame.local24 = frame.local4;
    ((Field004726cd_172_unsigned*)(this))->value = frame.local24;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    frame.local28 = (frame.local8 - ((Field004726cd_8_unsigned*)(((Field004726cd_132_unsigned*)(this))->value))->value);
    ((Field004726cd_160_unsigned*)(this))->value = frame.local28;
    finishInlineOperation();
    finishInlineOperation();
    frame.local32 = frame.local8;
    ((Field004726cd_168_unsigned*)(this))->value = frame.local32;
    finishInlineOperation();
    *(RecordCopy004726cdSize16*)(((unsigned)this + 208)) = *(const RecordCopy004726cdSize16*)(((unsigned)this + 160));
    finishInlineOperation();
    finishInlineOperation();
    frame.local36 = (((Field004726cd_220_unsigned*)(this))->value - ((Field004726cd_12_unsigned*)(((Field004726cd_132_unsigned*)(this))->value))->value);
    ((Field004726cd_212_unsigned*)(this))->value = frame.local36;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((Field004726cd_160_unsigned*)(this))->value, ((Field004726cd_164_unsigned*)(this))->value);
    finishInlineOperation();
    finishInlineOperation();
    slot48(((Field004726cd_168_unsigned*)(this))->value, ((Field004726cd_172_unsigned*)(this))->value, 1);
}

#endif

#if RETAIL_ROUTINE == 0x480d80
static inline void finishInlineOperation() { return; }
struct Frame480d80 {
    unsigned local40;
    unsigned local36;
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned char tail[8];
};
extern "C" unsigned char data00480d80_522910[];
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct Dispatch00480d80Slot8Args1 {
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
struct Target00480d80_00498C5D { unsigned fn00480d80_00498C5D(unsigned); };
struct Field00480d80_1004_unsigned { char prefix[1004]; unsigned value; };
struct Field00480d80_160_unsigned { char prefix[160]; unsigned value; };
struct Field00480d80_156_unsigned { char prefix[156]; unsigned value; };
struct Field00480d80_152_unsigned { char prefix[152]; unsigned value; };
struct Field00480d80_940_unsigned { char prefix[940]; unsigned value; };
struct Field00480d80_936_unsigned { char prefix[936]; unsigned value; };
struct Field00480d80_976_unsigned { char prefix[976]; unsigned value; };
struct Field00480d80_132_unsigned { char prefix[132]; unsigned value; };
struct Field00480d80_992_unsigned { char prefix[992]; unsigned value; };
extern "C" unsigned global00480d80_00533210;
extern "C" unsigned fn00480d80_004242BB(unsigned);
extern "C" unsigned fn00480d80_004ADCBC(unsigned);
struct RetailRecord00480d80 {
    void operation00480d80Void();
};
void RetailRecord00480d80::operation00480d80Void()
{
    Frame480d80 frame;
    *(unsigned*)(this) = (unsigned)data00480d80_522910;
    if (((Field00480d80_1004_unsigned*)(this))->value != 0) {
        frame.local16 = 0;
        memset((void*)((unsigned)&(frame.local12)), 0, 12);
        if (((Field00480d80_160_unsigned*)(this))->value != 0) {
            if (((Field00480d80_156_unsigned*)(this))->value != 0) {
                frame.local24 = ((Field00480d80_156_unsigned*)(this))->value;
                frame.local20 = frame.local24;
                if (frame.local20 != 0) {
                    ((Dispatch00480d80Slot8Args1*)(frame.local20))->invoke(1);
                    finishInlineOperation();
                }
            }
        }
        if (((Field00480d80_152_unsigned*)(this))->value != 0) {
            frame.local32 = ((Field00480d80_152_unsigned*)(this))->value;
            frame.local28 = frame.local32;
            if (frame.local28 != 0) {
                ((Dispatch00480d80Slot8Args1*)(frame.local28))->invoke(1);
                finishInlineOperation();
            }
        }
        if (((Field00480d80_940_unsigned*)(this))->value == 0) {
            if (((Field00480d80_936_unsigned*)(this))->value != 0) {
                frame.local36 = ((Field00480d80_936_unsigned*)(this))->value;
                frame.local40 = frame.local36;
                fn00480d80_004242BB(frame.local40);
            }
        }
        if (((Field00480d80_940_unsigned*)(this))->value == 0) {
            if (((Field00480d80_976_unsigned*)(this))->value != 0) {
            } else {
                ((Target00480d80_00498C5D*)(global00480d80_00533210))->fn00480d80_00498C5D(((Field00480d80_132_unsigned*)(this))->value);
            }
        }
        if (((Field00480d80_992_unsigned*)(this))->value == 8) {
            fn00480d80_004ADCBC(0);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x48ce69
static inline void finishInlineOperation() { return; }
struct Frame48ce69 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct RecordCopy0048ce69Size16 { unsigned char bytes[16]; };
struct RetailRecord0048ce69 {
    unsigned operation0048ce69Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7, unsigned arg8, unsigned arg9);
};
unsigned RetailRecord0048ce69::operation0048ce69Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7, unsigned arg8, unsigned arg9)
{
    Frame48ce69 frame;
    finishInlineOperation();
    finishInlineOperation();
    if ((int)arg6 < (int)arg2) {
        finishInlineOperation();
        frame.local4 = arg6;
        arg2 = frame.local4;
        finishInlineOperation();
    }
    finishInlineOperation();
    finishInlineOperation();
    if ((int)arg8 > (int)arg4) {
        finishInlineOperation();
        frame.local8 = arg8;
        arg4 = frame.local8;
        finishInlineOperation();
    }
    finishInlineOperation();
    finishInlineOperation();
    if ((int)arg7 < (int)arg3) {
        finishInlineOperation();
        frame.local12 = arg7;
        arg3 = frame.local12;
        finishInlineOperation();
    }
    finishInlineOperation();
    finishInlineOperation();
    if ((int)arg9 > (int)arg5) {
        finishInlineOperation();
        frame.local16 = arg9;
        arg5 = frame.local16;
        finishInlineOperation();
    }
    *(RecordCopy0048ce69Size16*)(arg1) = *(const RecordCopy0048ce69Size16*)((unsigned)&(arg2));
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x494f08
static inline void finishInlineOperation() { return; }
struct Frame494f08 {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" __declspec(dllimport) unsigned __stdcall import00494f08_timeGetTime();
struct Target00494f08_004C13A0 { unsigned fn00494f08_004C13A0(unsigned); };
struct Target00494f08_004A1726 { unsigned fn00494f08_004A1726(unsigned, unsigned, unsigned, unsigned); };
struct Target00494f08_004C1717 { unsigned fn00494f08_004C1717(); };
struct Target00494f08_004C1D0B { unsigned fn00494f08_004C1D0B(unsigned, unsigned, unsigned); };
struct Field00494f08_281_unsigned { char prefix[281]; unsigned value; };
struct Field00494f08_275_unsigned { char prefix[275]; unsigned value; };
struct Field00494f08_287_unsigned { char prefix[287]; unsigned value; };
struct Field00494f08_283_unsigned { char prefix[283]; unsigned value; };
struct Field00494f08_12_unsigned { char prefix[12]; unsigned value; };
struct Field00494f08_267_unsigned { char prefix[267]; unsigned value; };
struct RecordCopy00494f08Size16 { unsigned char bytes[16]; };
struct Field00494f08_16_unsigned { char prefix[16]; unsigned value; };
struct Field00494f08_271_unsigned { char prefix[271]; unsigned value; };
extern "C" unsigned global00494f08_00533228;
extern "C" unsigned global00494f08_00533214;
extern "C" unsigned fn00494f08_0044141F(unsigned, unsigned, unsigned, unsigned);
struct RetailRecord00494f08 {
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
    virtual unsigned slot33(unsigned);
    unsigned fn00494f08_00495047();
    unsigned fn00494f08_00495D77();
    void operation00494f08Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00494f08::operation00494f08Void(unsigned arg1, unsigned arg2)
{
    Frame494f08 frame;
    finishInlineOperation();
    if (((Field00494f08_281_unsigned*)(global00494f08_00533228))->value != 0) {
        fn00494f08_00495047();
        frame.local4 = fn00494f08_0044141F(arg1, ((unsigned)this + 287), ((unsigned)this + 279), 0);
        if (frame.local4 != 0) {
            ((Field00494f08_275_unsigned*)(this))->value = 0;
            ((Field00494f08_283_unsigned*)(this))->value = ((Field00494f08_287_unsigned*)(this))->value;
            ((Field00494f08_267_unsigned*)(this))->value = ((Field00494f08_12_unsigned*)(((Field00494f08_283_unsigned*)(this))->value))->value;
            if (arg2 != 0) {
                frame.local8 = ((Target00494f08_004C13A0*)(global00494f08_00533214))->fn00494f08_004C13A0(0);
                *(RecordCopy00494f08Size16*)((unsigned)&(frame.local24)) = *(const RecordCopy00494f08Size16*)(((unsigned)this + 20));
                finishInlineOperation();
                ((Field00494f08_16_unsigned*)(this))->value = ((Target00494f08_004A1726*)(frame.local8))->fn00494f08_004A1726(frame.local24, frame.local20, frame.local16, frame.local12);
                ((Target00494f08_004C1717*)(global00494f08_00533214))->fn00494f08_004C1717();
            }
            fn00494f08_00495D77();
            ((Target00494f08_004C1D0B*)(global00494f08_00533214))->fn00494f08_004C1D0B((unsigned)this, 340, 88);
            ((Field00494f08_271_unsigned*)(this))->value = import00494f08_timeGetTime();
            slot33(340);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x50a2f3
static inline void finishInlineOperation() { return; }
struct Frame50a2f3 {
    unsigned local28;
    unsigned char unused4[8];
    unsigned local16;
    unsigned local12;
    unsigned char tail[8];
};
struct Target0050a2f3_005099B1 { unsigned fn0050a2f3_005099B1(); };
struct Field0050a2f3_4_unsigned { char prefix[4]; unsigned value; };
struct RecordCopy0050a2f3Size12 { unsigned char bytes[12]; };
extern "C" unsigned fn0050a2f3_00508AA6(unsigned, unsigned, unsigned);
struct RetailRecord0050a2f3 {
    void operation0050a2f3Void(unsigned arg1);
};
void RetailRecord0050a2f3::operation0050a2f3Void(unsigned arg1)
{
    Frame50a2f3 frame;
    if (arg1 != 0) {
        *(RecordCopy0050a2f3Size12*)((unsigned)&(frame.local12)) = *(const RecordCopy0050a2f3Size12*)((((Field0050a2f3_4_unsigned*)(this))->value + 28));
        frame.local16 = ((Target0050a2f3_005099B1*)(((Field0050a2f3_4_unsigned*)(this))->value))->fn0050a2f3_005099B1();
        *(RecordCopy0050a2f3Size12*)((unsigned)&(frame.local12)) = *(const RecordCopy0050a2f3Size12*)(fn0050a2f3_00508AA6((unsigned)&(frame.local28), (unsigned)&(frame.local12), frame.local16));
        finishInlineOperation();
        *(RecordCopy0050a2f3Size12*)(arg1) = *(const RecordCopy0050a2f3Size12*)((unsigned)&(frame.local12));
    }
}

#endif
