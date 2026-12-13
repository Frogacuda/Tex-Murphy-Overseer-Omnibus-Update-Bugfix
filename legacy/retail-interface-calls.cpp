#pragma pack(1)
#if RETAIL_ROUTINE == 0x4f6089
struct Interface004f6089Slot32Args2 {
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
    virtual unsigned __stdcall invoke(unsigned);
};
struct Field004f6089_528_unsigned { char prefix[528]; unsigned value; };
struct Field004f6089_416_unsigned { char prefix[416]; unsigned value; };
struct RetailRecord004f6089 {
    unsigned operation004f6089Result();
};
unsigned RetailRecord004f6089::operation004f6089Result()
{
    if (((Field004f6089_528_unsigned*)(this))->value != 0) {
        ((Interface004f6089Slot32Args2*)(((Field004f6089_416_unsigned*)(this))->value))->invoke(0);
        ((Field004f6089_528_unsigned*)(this))->value = 0;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4fa001
extern "C" unsigned char data004fa001_553b00[];
extern "C" unsigned char data004fa001_553b34[];
struct Interface004fa001Slot23Args3 {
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
    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Field004fa001_28_unsigned { char prefix[28]; unsigned value; };
struct Field004fa001_364_unsigned { char prefix[364]; unsigned value; };
struct Field004fa001_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord004fa001 {
    unsigned fn004fa001_00509341(unsigned, unsigned);
    unsigned operation004fa001Result(unsigned arg1);
};
unsigned RetailRecord004fa001::operation004fa001Result(unsigned arg1)
{
    ((Field004fa001_28_unsigned*)(this))->value = arg1;
    ((Field004fa001_4_unsigned*)(this))->value = ((Interface004fa001Slot23Args3*)(((Field004fa001_364_unsigned*)(this))->value))->invoke(7, arg1);
    if (((Field004fa001_4_unsigned*)(this))->value != 0) {
        fn004fa001_00509341(((Field004fa001_4_unsigned*)(this))->value, (unsigned)data004fa001_553b00);
        return (unsigned)(((Field004fa001_4_unsigned*)(this))->value);
    }
    ((Field004fa001_4_unsigned*)(this))->value = ((Interface004fa001Slot23Args3*)(((Field004fa001_364_unsigned*)(this))->value))->invoke(14, arg1);
    if (((Field004fa001_4_unsigned*)(this))->value != 0) {
        fn004fa001_00509341(((Field004fa001_4_unsigned*)(this))->value, (unsigned)data004fa001_553b34);
        return (unsigned)(((Field004fa001_4_unsigned*)(this))->value);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4fa0c4
extern "C" unsigned char data004fa0c4_553b6c[];
struct Interface004fa0c4Slot23Args3 {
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
    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Field004fa0c4_32_unsigned { char prefix[32]; unsigned value; };
struct Field004fa0c4_364_unsigned { char prefix[364]; unsigned value; };
struct Field004fa0c4_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord004fa0c4 {
    unsigned fn004fa0c4_00509341(unsigned, unsigned);
    unsigned operation004fa0c4Result(unsigned arg1);
};
unsigned RetailRecord004fa0c4::operation004fa0c4Result(unsigned arg1)
{
    ((Field004fa0c4_32_unsigned*)(this))->value = arg1;
    ((Field004fa0c4_4_unsigned*)(this))->value = ((Interface004fa0c4Slot23Args3*)(((Field004fa0c4_364_unsigned*)(this))->value))->invoke(23, arg1);
    if (((Field004fa0c4_4_unsigned*)(this))->value != 0) {
        fn004fa0c4_00509341(((Field004fa0c4_4_unsigned*)(this))->value, (unsigned)data004fa0c4_553b6c);
        return (unsigned)(((Field004fa0c4_4_unsigned*)(this))->value);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4fa137
extern "C" unsigned char data004fa137_553ba0[];
extern "C" unsigned char data004fa137_553bd8[];
extern "C" unsigned char data004fa137_553c18[];
struct Interface004fa137Slot23Args3 {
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
    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Field004fa137_4_unsigned { char prefix[4]; unsigned value; };
struct Field004fa137_48_unsigned { char prefix[48]; unsigned value; };
struct Field004fa137_364_unsigned { char prefix[364]; unsigned value; };
struct Field004fa137_44_unsigned { char prefix[44]; unsigned value; };
struct RetailRecord004fa137 {
    unsigned fn004fa137_00509116(unsigned, unsigned, unsigned);
    unsigned fn004fa137_00509341(unsigned, unsigned);
    unsigned operation004fa137Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004fa137::operation004fa137Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    ((Field004fa137_4_unsigned*)(this))->value = fn004fa137_00509116(arg1, arg2, arg3);
    if (((Field004fa137_4_unsigned*)(this))->value != 0) {
        fn004fa137_00509341(((Field004fa137_4_unsigned*)(this))->value, (unsigned)data004fa137_553ba0);
        return (unsigned)(((Field004fa137_4_unsigned*)(this))->value);
    }
    ((Field004fa137_4_unsigned*)(this))->value = ((Interface004fa137Slot23Args3*)(((Field004fa137_364_unsigned*)(this))->value))->invoke(17, ((Field004fa137_48_unsigned*)(this))->value);
    if (((Field004fa137_4_unsigned*)(this))->value != 0) {
        fn004fa137_00509341(((Field004fa137_4_unsigned*)(this))->value, (unsigned)data004fa137_553bd8);
        return (unsigned)(((Field004fa137_4_unsigned*)(this))->value);
    }
    ((Field004fa137_4_unsigned*)(this))->value = ((Interface004fa137Slot23Args3*)(((Field004fa137_364_unsigned*)(this))->value))->invoke(18, ((Field004fa137_44_unsigned*)(this))->value);
    if (((Field004fa137_4_unsigned*)(this))->value != 0) {
        fn004fa137_00509341(((Field004fa137_4_unsigned*)(this))->value, (unsigned)data004fa137_553c18);
        return (unsigned)(((Field004fa137_4_unsigned*)(this))->value);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4fa32d
extern "C" unsigned char data004fa32d_4fa3a5[];
extern "C" unsigned char data004fa32d_553cac[];
struct Interface004fa32dSlot9Args3 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Field004fa32d_452_unsigned { char prefix[452]; unsigned value; };
struct Field004fa32d_364_unsigned { char prefix[364]; unsigned value; };
struct Field004fa32d_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord004fa32d {
    unsigned fn004fa32d_00509341(unsigned, unsigned);
    unsigned operation004fa32dResult();
};
unsigned RetailRecord004fa32d::operation004fa32dResult()
{
    ((Field004fa32d_452_unsigned*)(this))->value = 0;
    ((Field004fa32d_4_unsigned*)(this))->value = ((Interface004fa32dSlot9Args3*)(((Field004fa32d_364_unsigned*)(this))->value))->invoke((unsigned)data004fa32d_4fa3a5, (unsigned)this);
    if (((Field004fa32d_4_unsigned*)(this))->value != 0) {
        fn004fa32d_00509341(((Field004fa32d_4_unsigned*)(this))->value, (unsigned)data004fa32d_553cac);
        return (unsigned)(((Field004fa32d_4_unsigned*)(this))->value);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4fa61c
extern "C" unsigned char data004fa61c_553cd4[];
extern "C" unsigned char data004fa61c_553d14[];
struct Interface004fa61cSlot23Args3 {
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
    virtual unsigned __stdcall invoke(unsigned, unsigned);
};
struct Field004fa61c_364_unsigned { char prefix[364]; unsigned value; };
struct Field004fa61c_36_unsigned { char prefix[36]; unsigned value; };
struct Field004fa61c_4_unsigned { char prefix[4]; unsigned value; };
struct Field004fa61c_28_unsigned { char prefix[28]; unsigned value; };
struct Field004fa61c_32_unsigned { char prefix[32]; unsigned value; };
struct Field004fa61c_416_unsigned { char prefix[416]; unsigned value; };
struct Field004fa61c_48_unsigned { char prefix[48]; unsigned value; };
struct Field004fa61c_44_unsigned { char prefix[44]; unsigned value; };
struct RetailRecord004fa61c {
    unsigned fn004fa61c_00509341(unsigned, unsigned);
    unsigned operation004fa61cResult();
};
unsigned RetailRecord004fa61c::operation004fa61cResult()
{
    if (((Field004fa61c_364_unsigned*)(this))->value == 0) {
        return (unsigned)(0x800401f0u);
    }
    ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(3, 3);
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(4, ((Field004fa61c_36_unsigned*)(this))->value);
    ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(41, 1);
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(7, ((Field004fa61c_28_unsigned*)(this))->value);
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(14, ((Field004fa61c_28_unsigned*)(this))->value);
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(23, ((Field004fa61c_32_unsigned*)(this))->value);
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(19, 2);
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(20, 1);
    if (((Field004fa61c_416_unsigned*)(this))->value == 0) {
        ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(27, 1);
    }
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(17, ((Field004fa61c_48_unsigned*)(this))->value);
    if (((Field004fa61c_4_unsigned*)(this))->value != 0) {
        fn004fa61c_00509341(((Field004fa61c_4_unsigned*)(this))->value, (unsigned)data004fa61c_553cd4);
        return (unsigned)(((Field004fa61c_4_unsigned*)(this))->value);
    }
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(18, ((Field004fa61c_44_unsigned*)(this))->value);
    if (((Field004fa61c_4_unsigned*)(this))->value != 0) {
        fn004fa61c_00509341(((Field004fa61c_4_unsigned*)(this))->value, (unsigned)data004fa61c_553d14);
        return (unsigned)(((Field004fa61c_4_unsigned*)(this))->value);
    }
    ((Field004fa61c_4_unsigned*)(this))->value = ((Interface004fa61cSlot23Args3*)(((Field004fa61c_364_unsigned*)(this))->value))->invoke(31, 1);
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4fb2f1
struct Interface004fb2f1Slot2Args1 {
    virtual void reserved0();
    virtual void reserved1();
    virtual unsigned __stdcall invoke();
};
struct Field004fb2f1_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord004fb2f1 {
    unsigned fn004fb2f1_004FC26A(unsigned, unsigned, unsigned, unsigned);
    unsigned fn004fb2f1_004FB7E8(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
    unsigned fn004fb2f1_004FCF35(unsigned, unsigned, unsigned, unsigned);
    unsigned operation004fb2f1Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004fb2f1::operation004fb2f1Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    local8 = 0;
    if ((arg1 == 0) || (arg3 == 0)) {
        return (unsigned)(0x80070057u);
    }
    ((Field004fb2f1_4_unsigned*)(this))->value = fn004fb2f1_004FC26A((unsigned)&(local4), (unsigned)&(local8), arg1, arg2);
    if (((Field004fb2f1_4_unsigned*)(this))->value == 0x80004001u) {
        local8 = 0;
        ((Field004fb2f1_4_unsigned*)(this))->value = fn004fb2f1_004FB7E8((unsigned)&(local4), 0, 64, 64, 16, 0);
        if (((Field004fb2f1_4_unsigned*)(this))->value == 0x80004001u) {
            ((Field004fb2f1_4_unsigned*)(this))->value = fn004fb2f1_004FB7E8((unsigned)&(local4), 0, 64, 64, 15, 0);
        }
    }
    if (((Field004fb2f1_4_unsigned*)(this))->value != 0) {
        return (unsigned)(((Field004fb2f1_4_unsigned*)(this))->value);
    }
    ((Field004fb2f1_4_unsigned*)(this))->value = fn004fb2f1_004FCF35(arg3, local4, local8, arg2);
    if (((Field004fb2f1_4_unsigned*)(this))->value != 0) {
        if (local4 != 0) {
            ((Interface004fb2f1Slot2Args1*)(local4))->invoke();
            local4 = 0;
        }
        return (unsigned)(((Field004fb2f1_4_unsigned*)(this))->value);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4fcaaf
struct Interface004fcaafSlot5Args5 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual unsigned __stdcall invoke(unsigned, unsigned, unsigned, unsigned);
};
struct RetailRecord004fcaaf {
    unsigned operation004fcaafResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004fcaaf::operation004fcaafResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    if (arg1 == 0) {
        return (unsigned)(0);
    }
    switch (arg2) {
        case 4: 
        local8 = 3;
        break;
        case 8: 
        local8 = 68;
        break;
        default: 
        block4fcaef: ;
        return (unsigned)(0);
    }
    ((Interface004fcaafSlot5Args5*)(arg1))->invoke(local8, arg3, (unsigned)&(local4), 0);
    return (unsigned)(local4);
}

#endif

#if RETAIL_ROUTINE == 0x4eabfe
static inline void finishInlineOperation() { return; }
struct Frame4eabfe {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" __declspec(dllimport) unsigned __stdcall import004eabfe_SetEvent(unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import004eabfe_CloseHandle(unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import004eabfe_CoUninitialize();
extern "C" unsigned char data004eabfe_5893c8[];
extern "C" __declspec(dllimport) unsigned __stdcall import004eabfe_DeleteCriticalSection(unsigned);
struct Target004eabfe_004EC387 { unsigned fn004eabfe_004EC387(); };
struct Target004eabfe_004EC17B { unsigned fn004eabfe_004EC17B(); };
struct Interface004eabfeSlot2Args1 {
    virtual void reserved0();
    virtual void reserved1();
    virtual unsigned __stdcall invoke();
};
struct Indexed004eabfe_12_unsigned { char prefix[12]; unsigned value[1]; };
struct Field004eabfe_212_unsigned { char prefix[212]; unsigned value; };
struct Field004eabfe_208_unsigned { char prefix[208]; unsigned value; };
struct Indexed004eabfe_76_unsigned { char prefix[76]; unsigned value[1]; };
struct Field004eabfe_52_unsigned { char prefix[52]; unsigned value; };
struct Field004eabfe_8_unsigned { char prefix[8]; unsigned value; };
struct Field004eabfe_4_unsigned { char prefix[4]; unsigned value; };
struct Field004eabfe_224_unsigned { char prefix[224]; unsigned value; };
struct Field004eabfe_256_unsigned { char prefix[256]; unsigned value; };
extern "C" unsigned fn004eabfe_004242BB(unsigned);
struct RetailRecord004eabfe {
    unsigned fn004eabfe_004EB67D(unsigned);
    void operation004eabfeVoid();
};
void RetailRecord004eabfe::operation004eabfeVoid()
{
    Frame4eabfe frame;
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)10; ++frame.local4) {
        if (((Indexed004eabfe_12_unsigned*)(this))->value[frame.local4] != 0) {
            fn004eabfe_004EB67D(frame.local4);
        }
    }
    if (((Field004eabfe_212_unsigned*)(this))->value != 0) {
        import004eabfe_SetEvent(((Field004eabfe_208_unsigned*)(this))->value);
        import004eabfe_CloseHandle(((Field004eabfe_212_unsigned*)(this))->value);
    }
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)34; ++frame.local4) {
        if (((Indexed004eabfe_76_unsigned*)(this))->value[frame.local4] != 0) {
            import004eabfe_CloseHandle(((Indexed004eabfe_76_unsigned*)(this))->value[frame.local4]);
        }
    }
    if (((Field004eabfe_52_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field004eabfe_52_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            ((Target004eabfe_004EC387*)(frame.local8))->fn004eabfe_004EC387();
            fn004eabfe_004242BB(frame.local8);
            finishInlineOperation();
            finishInlineOperation();
        }
        ((Field004eabfe_52_unsigned*)(this))->value = 0;
    }
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)10; ++frame.local4) {
        if (((Indexed004eabfe_12_unsigned*)(this))->value[frame.local4] != 0) {
            frame.local20 = ((Indexed004eabfe_12_unsigned*)(this))->value[frame.local4];
            frame.local16 = frame.local20;
            if (frame.local16 != 0) {
                ((Target004eabfe_004EC17B*)(frame.local16))->fn004eabfe_004EC17B();
                fn004eabfe_004242BB(frame.local16);
                finishInlineOperation();
                finishInlineOperation();
            }
        }
        ((Indexed004eabfe_12_unsigned*)(this))->value[frame.local4] = 0;
    }
    if (((Field004eabfe_8_unsigned*)(this))->value != 0) {
        ((Interface004eabfeSlot2Args1*)(((Field004eabfe_8_unsigned*)(this))->value))->invoke();
    }
    ((Field004eabfe_8_unsigned*)(this))->value = 0;
    if (*(unsigned*)(this) != 0) {
        ((Interface004eabfeSlot2Args1*)(*(unsigned*)(this)))->invoke();
    }
    *(unsigned*)(this) = 0;
    if (((Field004eabfe_4_unsigned*)(this))->value != 0) {
        ((Interface004eabfeSlot2Args1*)(((Field004eabfe_4_unsigned*)(this))->value))->invoke();
    }
    ((Field004eabfe_4_unsigned*)(this))->value = 0;
    if (((Field004eabfe_224_unsigned*)(this))->value != 0) {
        import004eabfe_CoUninitialize();
    }
    if (((Field004eabfe_256_unsigned*)(this))->value != 0) {
        import004eabfe_DeleteCriticalSection((unsigned)data004eabfe_5893c8);
    }
}

#endif

#if RETAIL_ROUTINE == 0x4eb1ee
struct Frame4eb1ee {
    unsigned local32;
    unsigned char unused4[16];
    float local12;
    unsigned local8;
    unsigned local4;
};
struct Interface004eb1eeSlot13Args2 {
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
    virtual unsigned __stdcall invoke(unsigned);
};
struct Interface004eb1eeSlot4Args2 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual unsigned __stdcall invoke(unsigned);
};
struct Interface004eb1eeSlot12Args2 {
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
    virtual unsigned __stdcall invoke(unsigned);
};
struct Target004eb1ee_00498F59 { unsigned fn004eb1ee_00498F59(unsigned, unsigned, unsigned); };
struct Field004eb1ee_244_unsigned { char prefix[244]; unsigned value; };
struct Field004eb1ee_52_unsigned { char prefix[52]; unsigned value; };
struct Field004eb1ee_16548_unsigned { char prefix[16548]; unsigned value; };
struct Field004eb1ee_16604_unsigned { char prefix[16604]; unsigned value; };
struct Field004eb1ee_48_unsigned { char prefix[48]; unsigned value; };
struct Field004eb1ee_64_unsigned { char prefix[64]; unsigned value; };
struct Field004eb1ee_68_unsigned { char prefix[68]; unsigned value; };
struct Field004eb1ee_72_unsigned { char prefix[72]; unsigned value; };
struct Field004eb1ee_56_unsigned { char prefix[56]; unsigned value; };
struct Field004eb1ee_60_unsigned { char prefix[60]; unsigned value; };
struct Field004eb1ee_80_unsigned { char prefix[80]; unsigned value; };
struct Field004eb1ee_16588_unsigned { char prefix[16588]; unsigned value; };
struct Field004eb1ee_16584_unsigned { char prefix[16584]; unsigned value; };
struct Field004eb1ee_220_unsigned { char prefix[220]; unsigned value; };
struct Field004eb1ee_4_unsigned { char prefix[4]; unsigned value; };
struct Field004eb1ee_24800_unsigned { char prefix[24800]; unsigned value; };
struct Field004eb1ee_24804_unsigned { char prefix[24804]; unsigned value; };
extern "C" unsigned global004eb1ee_00533210;
extern "C" unsigned fn004eb1ee_004EC598(unsigned, unsigned);
struct RetailRecord004eb1ee {
    unsigned fn004eb1ee_004EB67D(unsigned);
    unsigned operation004eb1eeResult(unsigned arg1);
};
unsigned RetailRecord004eb1ee::operation004eb1eeResult(unsigned arg1)
{
    Frame4eb1ee frame;
    if (((Field004eb1ee_244_unsigned*)(this))->value == 0) {
        return (unsigned)(10);
    }
    if (((Field004eb1ee_16548_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value != 3) {
        fn004eb1ee_004EB67D(10);
    }
    ((Field004eb1ee_16604_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = arg1;
    ((Field004eb1ee_48_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 1;
    ((Field004eb1ee_16548_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 0;
    ((Field004eb1ee_64_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 1;
    ((Field004eb1ee_68_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 1;
    ((Field004eb1ee_72_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 0xffffffffu;
    ((Field004eb1ee_56_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 0;
    ((Field004eb1ee_60_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 0;
    ((Field004eb1ee_80_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = 1065353216;
    ((Field004eb1ee_16584_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = ((Field004eb1ee_16588_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value;
    ((Interface004eb1eeSlot13Args2*)(((Field004eb1ee_16584_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value))->invoke(0);
    frame.local32 = 24;
    ((Interface004eb1eeSlot4Args2*)(((Field004eb1ee_16584_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value))->invoke((unsigned)&(frame.local32));
    frame.local12 = (*(float*)&(((Field004eb1ee_80_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value) * *(float*)&(((Field004eb1ee_220_unsigned*)(this))->value));
    ((Interface004eb1eeSlot12Args2*)(((Field004eb1ee_16584_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value))->invoke((unsigned)&(frame.local32));
    frame.local8 = (((Field004eb1ee_52_unsigned*)(this))->value + 24544);
    ((Target004eb1ee_00498F59*)(global004eb1ee_00533210))->fn004eb1ee_00498F59(arg1, frame.local8, 256);
    frame.local4 = fn004eb1ee_004EC598(frame.local8, ((Field004eb1ee_52_unsigned*)(this))->value);
    ((Field004eb1ee_52_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = (((Field004eb1ee_4_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value - 36);
    ((Field004eb1ee_24800_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = (frame.local4 + 7936);
    ((Field004eb1ee_24804_unsigned*)(((Field004eb1ee_52_unsigned*)(this))->value))->value = (256 - frame.local4);
    return (unsigned)(10);
}

#endif

#if RETAIL_ROUTINE == 0x4f92ab
static inline void finishInlineOperation() { return; }
struct Frame4f92ab {
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Interface004f92abSlot2Args1 {
    virtual void reserved0();
    virtual void reserved1();
    virtual unsigned __stdcall invoke();
};
struct Field004f92ab_448_unsigned { char prefix[448]; unsigned value; };
struct Field004f92ab_368_unsigned { char prefix[368]; unsigned value; };
struct Field004f92ab_364_unsigned { char prefix[364]; unsigned value; };
struct Field004f92ab_360_unsigned { char prefix[360]; unsigned value; };
struct Field004f92ab_344_unsigned { char prefix[344]; unsigned value; };
struct Field004f92ab_348_unsigned { char prefix[348]; unsigned value; };
struct Field004f92ab_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned fn004f92ab_004242BB(unsigned);
struct RetailRecord004f92ab {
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
    virtual unsigned slot12();
    void operation004f92abVoid();
};
void RetailRecord004f92ab::operation004f92abVoid()
{
    Frame4f92ab frame;
    slot12();
    if (((Field004f92ab_448_unsigned*)(this))->value != 0) {
        if (((Field004f92ab_448_unsigned*)(this))->value != 0) {
            ((Interface004f92abSlot2Args1*)(((Field004f92ab_448_unsigned*)(this))->value))->invoke();
            ((Field004f92ab_448_unsigned*)(this))->value = 0;
        }
    }
    if (((Field004f92ab_368_unsigned*)(this))->value != 0) {
        if (((Field004f92ab_368_unsigned*)(this))->value != 0) {
            ((Interface004f92abSlot2Args1*)(((Field004f92ab_368_unsigned*)(this))->value))->invoke();
            ((Field004f92ab_368_unsigned*)(this))->value = 0;
        }
    }
    if (((Field004f92ab_364_unsigned*)(this))->value != 0) {
        if (((Field004f92ab_364_unsigned*)(this))->value != 0) {
            ((Interface004f92abSlot2Args1*)(((Field004f92ab_364_unsigned*)(this))->value))->invoke();
            ((Field004f92ab_364_unsigned*)(this))->value = 0;
        }
    }
    if (((Field004f92ab_360_unsigned*)(this))->value != 0) {
        if (((Field004f92ab_360_unsigned*)(this))->value != 0) {
            ((Interface004f92abSlot2Args1*)(((Field004f92ab_360_unsigned*)(this))->value))->invoke();
            ((Field004f92ab_360_unsigned*)(this))->value = 0;
        }
    }
    if (((Field004f92ab_344_unsigned*)(this))->value != 0) {
        frame.local4 = ((Field004f92ab_344_unsigned*)(this))->value;
        frame.local16 = frame.local4;
        fn004f92ab_004242BB(frame.local16);
        ((Field004f92ab_344_unsigned*)(this))->value = 0;
    }
    if (((Field004f92ab_348_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field004f92ab_348_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            if (((Field004f92ab_8_unsigned*)(frame.local8))->value != 0) {
                frame.local20 = ((Field004f92ab_8_unsigned*)(frame.local8))->value;
                frame.local24 = frame.local20;
                fn004f92ab_004242BB(frame.local24);
            }
            finishInlineOperation();
            fn004f92ab_004242BB(frame.local8);
            finishInlineOperation();
            finishInlineOperation();
        }
        ((Field004f92ab_348_unsigned*)(this))->value = 0;
    }
}

#endif
