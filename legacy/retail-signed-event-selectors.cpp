#pragma pack(1)
#if RETAIL_ROUTINE == 0x42e3c7
extern "C" unsigned char data0042e3c7_5306c0[];
struct Target0042e3c7_004987BB { unsigned fn0042e3c7_004987BB(unsigned, unsigned); };
struct Target0042e3c7_00498F59 { unsigned fn0042e3c7_00498F59(unsigned, unsigned, unsigned); };
struct Target0042e3c7_0049926A { unsigned fn0042e3c7_0049926A(unsigned, unsigned, unsigned); };
struct Target0042e3c7_00498C5D { unsigned fn0042e3c7_00498C5D(unsigned); };
struct Field0042e3c7_774_unsigned { char prefix[774]; unsigned value; };
extern "C" unsigned global0042e3c7_00533210;
struct RetailRecord0042e3c7 {
    unsigned operation0042e3c7Result(unsigned arg1);
};
unsigned RetailRecord0042e3c7::operation0042e3c7Result(unsigned arg1)
{
    unsigned local16;
    unsigned local15;
    
    unsigned char local8[8];
    *(unsigned char*)&local15 = 0;
    local16 = ((Target0042e3c7_004987BB*)(global0042e3c7_00533210))->fn0042e3c7_004987BB((unsigned)data0042e3c7_5306c0, 0);
    if (local16 != 0) {
        ((Target0042e3c7_00498F59*)(global0042e3c7_00533210))->fn0042e3c7_00498F59(local16, (unsigned)&(local8), 8);
        if ((int)*(short*)(local8+1) > (int)arg1) {
            ((Target0042e3c7_0049926A*)(global0042e3c7_00533210))->fn0042e3c7_0049926A(local16, ((arg1 << 2) * 5), 1);
            ((Target0042e3c7_00498F59*)(global0042e3c7_00533210))->fn0042e3c7_00498F59(local16, ((unsigned)this + 778), 20);
            ((Field0042e3c7_774_unsigned*)(this))->value = arg1;
            *(unsigned char*)&local15 = 1;
        }
        ((Target0042e3c7_00498C5D*)(global0042e3c7_00533210))->fn0042e3c7_00498C5D(local16);
    }
    return (unsigned)(*(unsigned char*)&local15);
}

#endif

#if RETAIL_ROUTINE == 0x41f722
static inline void finishInlineOperation() { return; }
struct Frame41f722 {
    unsigned local68;
    unsigned char unused4[60];
    unsigned local4;
};
extern "C" unsigned char data0041f722_52fe48[];
struct Target0041f722_004C9701 { unsigned fn0041f722_004C9701(unsigned, unsigned); };
struct Target0041f722_004DEDD2 { unsigned fn0041f722_004DEDD2(unsigned); };
struct Target0041f722_004DF0B0 { unsigned fn0041f722_004DF0B0(unsigned); };
struct Target0041f722_004DE5FD { unsigned fn0041f722_004DE5FD(unsigned); };
struct Target0041f722_004DE6B8 { unsigned fn0041f722_004DE6B8(unsigned); };
struct Target0041f722_004DE5C2 { unsigned fn0041f722_004DE5C2(); };
struct Target0041f722_004DF0ED { unsigned fn0041f722_004DF0ED(unsigned, unsigned); };
struct Field0041f722_36_unsigned { char prefix[36]; unsigned value; };
struct Field0041f722_257_unsigned { char prefix[257]; unsigned value; };
struct Field0041f722_261_unsigned { char prefix[261]; unsigned value; };
struct Field0041f722_269_unsigned { char prefix[269]; unsigned value; };
struct RetailRecord0041f722 {
    unsigned fn0041f722_004BC080(unsigned);
    void operation0041f722Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0041f722::operation0041f722Void(unsigned arg1, unsigned arg2)
{
    Frame41f722 frame;
    finishInlineOperation();
    switch ((int)((Field0041f722_36_unsigned*)(arg1))->value) {
        case 2051: 
        if (arg2 == 601) {
            ((Target0041f722_004C9701*)(((Field0041f722_257_unsigned*)(this))->value))->fn0041f722_004C9701((unsigned)&(frame.local68), 64);
            frame.local4 = ((Target0041f722_004DEDD2*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DEDD2((unsigned)&(frame.local68));
            if ((int)frame.local4 >= (int)0) {
                ((Field0041f722_269_unsigned*)(this))->value = ((Target0041f722_004DF0B0*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DF0B0(frame.local4);
                ((Target0041f722_004DE5FD*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DE5FD(frame.local4);
                ((Target0041f722_004DE6B8*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DE6B8(frame.local4);
            }
        }
        break;
        case 2054: 
        ((Target0041f722_004DF0ED*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DF0ED(((Target0041f722_004DE5C2*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DE5C2(), (unsigned)data0041f722_52fe48);
        fn0041f722_004BC080(((Field0041f722_269_unsigned*)(this))->value);
        break;
        case 2052: 
        ((Field0041f722_269_unsigned*)(this))->value = ((Target0041f722_004DF0B0*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DF0B0(((Target0041f722_004DE5C2*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DE5C2());
        if (arg2 == 502) {
            ((Target0041f722_004DF0ED*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DF0ED(((Target0041f722_004DE5C2*)(((Field0041f722_261_unsigned*)(this))->value))->fn0041f722_004DE5C2(), (unsigned)data0041f722_52fe48);
            fn0041f722_004BC080(((Field0041f722_269_unsigned*)(this))->value);
        }
        break;
        case 2: 
        fn0041f722_004BC080(0xffffffffu);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x41fba7
static inline void finishInlineOperation() { return; }
struct Target0041fba7_004DF25D { unsigned fn0041fba7_004DF25D(unsigned); };
struct Target0041fba7_004DE5C2 { unsigned fn0041fba7_004DE5C2(); };
struct Target0041fba7_004DF0B0 { unsigned fn0041fba7_004DF0B0(unsigned); };
struct Field0041fba7_36_unsigned { char prefix[36]; unsigned value; };
struct Field0041fba7_261_unsigned { char prefix[261]; unsigned value; };
struct Field0041fba7_759_unsigned { char prefix[759]; unsigned value; };
struct Field0041fba7_755_unsigned { char prefix[755]; unsigned value; };
struct Field0041fba7_257_unsigned { char prefix[257]; unsigned value; };
struct Field0041fba7_265_unsigned { char prefix[265]; unsigned value; };
extern "C" unsigned global0041fba7_00533218;
struct RetailRecord0041fba7 {
    unsigned fn0041fba7_004BC080(unsigned);
    void operation0041fba7Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0041fba7::operation0041fba7Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    finishInlineOperation();
    switch ((int)((Field0041fba7_36_unsigned*)(arg1))->value) {
        case 2054: 
        fn0041fba7_004BC080(((Field0041fba7_261_unsigned*)(this))->value);
        break;
        case 2055: 
        local4 = global0041fba7_00533218;
        ((Field0041fba7_759_unsigned*)(local4))->value = 0;
        ((Field0041fba7_755_unsigned*)(local4))->value = 0xffffffffu;
        finishInlineOperation();
        ((Target0041fba7_004DF25D*)(((Field0041fba7_257_unsigned*)(this))->value))->fn0041fba7_004DF25D(1);
        break;
        case 2: 
        fn0041fba7_004BC080(0xffffffffu);
        break;
        case 2053: 
        ((Field0041fba7_265_unsigned*)(this))->value = ((Target0041fba7_004DE5C2*)(((Field0041fba7_257_unsigned*)(this))->value))->fn0041fba7_004DE5C2();
        ((Field0041fba7_261_unsigned*)(this))->value = ((Target0041fba7_004DF0B0*)(((Field0041fba7_257_unsigned*)(this))->value))->fn0041fba7_004DF0B0(((Field0041fba7_265_unsigned*)(this))->value);
        if (arg2 == 502) {
            fn0041fba7_004BC080(((Field0041fba7_261_unsigned*)(this))->value);
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4462f7
static inline void finishInlineOperation() { return; }
struct Target004462f7_004669FD { unsigned fn004462f7_004669FD(); };
struct Field004462f7_36_unsigned { char prefix[36]; unsigned value; };
struct Field004462f7_264_unsigned { char prefix[264]; unsigned value; };
struct RetailRecord004462f7 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn004462f7_004BC080(unsigned);
    unsigned fn004462f7_0044641B();
    void operation004462f7Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004462f7::operation004462f7Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field004462f7_36_unsigned*)(arg1))->value) {
        case 2: 
        fn004462f7_004BC080(0);
        break;
        case 1: 
        if (fn004462f7_0044641B() == 0) {
            fn004462f7_004BC080(0);
        }
        break;
        case 9: 
        slot5();
        break;
        case 2004: 
        ((Target004462f7_004669FD*)(((Field004462f7_264_unsigned*)(this))->value))->fn004462f7_004669FD();
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x456611
static inline void finishInlineOperation() { return; }
struct Target00456611_00441DC3 { unsigned fn00456611_00441DC3(unsigned); };
struct Dispatch00456611Slot38Args0 {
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
struct Target00456611_004BA417 { unsigned fn00456611_004BA417(); };
struct Field00456611_36_unsigned { char prefix[36]; unsigned value; };
struct Field00456611_257_unsigned { char prefix[257]; unsigned value; };
struct Field00456611_144_unsignedchar { char prefix[144]; unsigned char value; };
struct RetailRecord00456611 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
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
    virtual unsigned slot43();
    unsigned fn00456611_004BC080(unsigned);
    unsigned fn00456611_00456409();
    unsigned fn00456611_00456E31();
    void operation00456611Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00456611::operation00456611Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    finishInlineOperation();
    switch ((int)((Field00456611_36_unsigned*)(arg1))->value) {
        case 2: 
        ((Target00456611_00441DC3*)(((Field00456611_257_unsigned*)(this))->value))->fn00456611_00441DC3(1);
        fn00456611_004BC080(0);
        break;
        case 1: 
        if (fn00456611_00456409() == 0) {
            ((Target00456611_00441DC3*)(((Field00456611_257_unsigned*)(this))->value))->fn00456611_00441DC3(0);
            fn00456611_004BC080(0);
        }
        break;
        case 9: 
        slot5();
        break;
        case 2048: 
        fn00456611_00456E31();
        break;
    }
    if (((Dispatch00456611Slot38Args0*)(arg1))->invoke() == 4) {
        local4 = arg1;
        finishInlineOperation();
        if (((Field00456611_144_unsignedchar*)(local4))->value != 0) {
            ((Target00456611_004BA417*)(local4))->fn00456611_004BA417();
        }
        slot43();
    }
}

#endif

#if RETAIL_ROUTINE == 0x41915f
static inline void finishInlineOperation() { return; }
struct Target0041915f_0047A2CB { unsigned fn0041915f_0047A2CB(unsigned); };
struct Field0041915f_36_unsigned { char prefix[36]; unsigned value; };
struct Field0041915f_4728_unsigned { char prefix[4728]; unsigned value; };
struct Field0041915f_132_unsigned { char prefix[132]; unsigned value; };
struct RetailRecord0041915f {
    unsigned fn0041915f_004BC080(unsigned);
    void operation0041915fVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0041915f::operation0041915fVoid(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field0041915f_36_unsigned*)(arg1))->value) {
        case 5000: 
        ((Target0041915f_0047A2CB*)(((Field0041915f_4728_unsigned*)(this))->value))->fn0041915f_0047A2CB(0);
        finishInlineOperation();
        if (((Field0041915f_132_unsigned*)(((Field0041915f_4728_unsigned*)(this))->value))->value == 0) {
            fn0041915f_004BC080(0);
        }
        break;
        case 1: case 2: 
        fn0041915f_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x45aaa7
static inline void finishInlineOperation() { return; }
struct Field0045aaa7_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord0045aaa7 {
    unsigned fn0045aaa7_004BC080(unsigned);
    void operation0045aaa7Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0045aaa7::operation0045aaa7Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field0045aaa7_36_unsigned*)(arg1))->value) {
        case 1: case 2: 
        fn0045aaa7_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x47048b
static inline void finishInlineOperation() { return; }
struct Target0047048b_0047A2CB { unsigned fn0047048b_0047A2CB(unsigned); };
struct Field0047048b_36_unsigned { char prefix[36]; unsigned value; };
struct Field0047048b_6691_unsigned { char prefix[6691]; unsigned value; };
struct Field0047048b_6695_unsigned { char prefix[6695]; unsigned value; };
struct Field0047048b_132_unsigned { char prefix[132]; unsigned value; };
struct RetailRecord0047048b {
    unsigned fn0047048b_004BC080(unsigned);
    void operation0047048bVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0047048b::operation0047048bVoid(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field0047048b_36_unsigned*)(arg1))->value) {
        case 5000: 
        ++((Field0047048b_6691_unsigned*)(this))->value;
        ((Target0047048b_0047A2CB*)(((Field0047048b_6695_unsigned*)(this))->value))->fn0047048b_0047A2CB(0);
        finishInlineOperation();
        if (((Field0047048b_132_unsigned*)(((Field0047048b_6695_unsigned*)(this))->value))->value == 0) {
            fn0047048b_004BC080(0);
        }
        break;
        case 1: case 2: 
        fn0047048b_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x48f321
static inline void finishInlineOperation() { return; }
struct Field0048f321_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord0048f321 {
    unsigned fn0048f321_004BC080(unsigned);
    void operation0048f321Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0048f321::operation0048f321Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field0048f321_36_unsigned*)(arg1))->value) {
        case 1: case 2: 
        if (arg2 == 100) {
            fn0048f321_004BC080(0);
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x492dc1
static inline void finishInlineOperation() { return; }
struct Field00492dc1_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord00492dc1 {
    unsigned fn00492dc1_004BC080(unsigned);
    void operation00492dc1Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00492dc1::operation00492dc1Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field00492dc1_36_unsigned*)(arg1))->value) {
        case 1: case 2: 
        if (arg2 == 100) {
            fn00492dc1_004BC080(0);
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4497a0
extern "C" __declspec(dllimport) unsigned __stdcall import004497a0_WritePrivateProfileStringA(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn004497a0_0051C250(unsigned, unsigned, unsigned);
extern "C" void operation004497a0Void(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    unsigned char text[80];
    *(unsigned char*)&text[0] = 48;
    text[1] = 120;
    fn004497a0_0051C250(arg3, (unsigned)&(text[2]), 16);
    import004497a0_WritePrivateProfileStringA(arg1, arg2, (unsigned)&(text[0]), arg4);
}

#endif

#if RETAIL_ROUTINE == 0x4f5e83
struct Interface004f5e83Slot25Args5 {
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
    virtual unsigned __stdcall invoke(unsigned, unsigned, unsigned, unsigned);
};
struct Interface004f5e83Slot27Args1 {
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
    virtual unsigned __stdcall invoke();
};
struct Field004f5e83_420_unsigned { char prefix[420]; unsigned value; };
struct Field004f5e83_528_unsigned { char prefix[528]; unsigned value; };
struct Field004f5e83_416_unsigned { char prefix[416]; unsigned value; };
struct Field004f5e83_344_unsigned { char prefix[344]; unsigned value; };
struct RetailRecord004f5e83 {
    unsigned operation004f5e83Result();
};
unsigned RetailRecord004f5e83::operation004f5e83Result()
{
    unsigned local4;
    unsigned local8;
    ((Field004f5e83_420_unsigned*)(this))->value = 108;
    if (((Field004f5e83_528_unsigned*)(this))->value == 0) {
        local4 = ((Interface004f5e83Slot25Args5*)(((Field004f5e83_416_unsigned*)(this))->value))->invoke(0, ((unsigned)this + 420), 0, 0);
        if (local4 != 0) {
            switch ((int)local4) {
                case -2005532542: 
                ((Field004f5e83_344_unsigned*)(this))->value = 0x89000005u;
                return (unsigned)(0x89000004u);
                case -2147024809: 
                ((Field004f5e83_344_unsigned*)(this))->value = 0x89000006u;
                return (unsigned)(0x89000004u);
                case -2147024882: 
                ((Field004f5e83_344_unsigned*)(this))->value = 0x89000008u;
                return (unsigned)(0x89000004u);
                case -2005532242: case -2005532132: 
                local8 = ((Interface004f5e83Slot25Args5*)(((Field004f5e83_416_unsigned*)(this))->value))->invoke(0, ((unsigned)this + 420), 1, 0);
                if (local8 != 0) {
                    ((Field004f5e83_344_unsigned*)(this))->value = 0x89000007u;
                    return (unsigned)(0x89000004u);
                }
                case -2005532222: 
                local8 = ((Interface004f5e83Slot27Args1*)(((Field004f5e83_416_unsigned*)(this))->value))->invoke();
                if (local8 != 0) {
                    ((Field004f5e83_344_unsigned*)(this))->value = 0x89000009u;
                    return (unsigned)(0x89000004u);
                }
                local8 = ((Interface004f5e83Slot25Args5*)(((Field004f5e83_416_unsigned*)(this))->value))->invoke(0, ((unsigned)this + 420), 1, 0);
                if (local8 != 0) {
                    ((Field004f5e83_344_unsigned*)(this))->value = 0x89000007u;
                    return (unsigned)(0x89000004u);
                }
            }
        }
        ((Field004f5e83_528_unsigned*)(this))->value = 1;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x453420
static inline void finishInlineOperation() { return; }
struct Field00453420_36_unsigned { char prefix[36]; unsigned value; };
struct Field00453420_3231_unsignedchar { char prefix[3231]; unsigned char value; };
struct Field00453420_3211_unsigned { char prefix[3211]; unsigned value; };
struct Field00453420_3215_unsigned { char prefix[3215]; unsigned value; };
struct RetailRecord00453420 {
    unsigned fn00453420_004BC080(unsigned);
    unsigned fn00453420_0045231B(unsigned);
    void operation00453420Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00453420::operation00453420Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch ((int)((Field00453420_36_unsigned*)(arg1))->value) {
        case 1: case 2: 
        fn00453420_004BC080(0);
        break;
        case 2096: 
        if (((unsigned char)(((Field00453420_3231_unsignedchar*)(this))->value) & 1) != 0) {
            break;
        }
        if ((int)((Field00453420_3211_unsigned*)(this))->value > (int)0) {
            --((Field00453420_3211_unsigned*)(this))->value;
            fn00453420_0045231B(1);
        }
        break;
        case 2095: 
        if (((unsigned char)(((Field00453420_3231_unsignedchar*)(this))->value) & 1) != 0) {
            break;
        }
        if ((int)((Field00453420_3211_unsigned*)(this))->value < (int)((Field00453420_3215_unsigned*)(this))->value) {
            ++((Field00453420_3211_unsigned*)(this))->value;
            fn00453420_0045231B(1);
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x46c6dd
static inline void finishInlineOperation() { return; }
struct Field0046c6dd_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord0046c6dd {
    unsigned fn0046c6dd_0046C2CC();
    unsigned fn0046c6dd_004BC080(unsigned);
    unsigned fn0046c6dd_0046C55A();
    unsigned fn0046c6dd_0046C195();
    void operation0046c6ddVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0046c6dd::operation0046c6ddVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = ((Field0046c6dd_36_unsigned*)(arg1))->value;
    finishInlineOperation();
    switch ((int)local4) {
        case 1: case 2: 
        if (arg2 == 100) {
            fn0046c6dd_0046C2CC();
            fn0046c6dd_004BC080(0);
        }
        break;
        case 2201: 
        fn0046c6dd_0046C55A();
        break;
        case 2202: 
        fn0046c6dd_0046C195();
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x40b842
struct Field0040b842_5095_unsigned { char prefix[5095]; unsigned value; };
struct Indexed0040b842_4951_unsignedchar { char prefix[4951]; unsigned char value[1]; };
struct RetailRecord0040b842 {
    unsigned fn0040b842_0040BBD2();
    unsigned fn0040b842_0040A540(unsigned, unsigned);
    unsigned fn0040b842_0040B1B2(unsigned, unsigned, unsigned);
    void operation0040b842Void(unsigned arg1);
};
void RetailRecord0040b842::operation0040b842Void(unsigned arg1)
{
    if ((int)((Field0040b842_5095_unsigned*)(((unsigned)this)))->value >= (int)0) {
        if (((Field0040b842_5095_unsigned*)(((unsigned)this)))->value == arg1) {
            fn0040b842_0040BBD2();
            return;
        }
        fn0040b842_0040BBD2();
    }
    ((Field0040b842_5095_unsigned*)(((unsigned)this)))->value = arg1;
    ((Indexed0040b842_4951_unsignedchar*)(this))->value[arg1] = 2;
    fn0040b842_0040A540(arg1, 1);
    fn0040b842_0040B1B2(0, 0, arg1);
}

#endif

#if RETAIL_ROUTINE == 0x44450f
static inline void finishInlineOperation() { return; }
struct Frame44450f {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0044450f_00426746 { unsigned fn0044450f_00426746(unsigned); };
struct Field0044450f_2_unsignedshort { char prefix[2]; unsigned short value; };
struct Indexed0044450f_4219_unsignedchar { char prefix[4219]; unsigned char value[1]; };
extern "C" unsigned global0044450f_005300B8;
extern "C" unsigned char global0044450f_0055D719;
extern "C" unsigned fn0044450f_00444382(unsigned, unsigned, unsigned, unsigned);
struct RetailRecord0044450f {
    void operation0044450fVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0044450f::operation0044450fVoid(unsigned arg1, unsigned arg2)
{
    Frame44450f frame;
    frame.local4 = ((unsigned)((unsigned)this) + 4347);
    if (((Target0044450f_00426746*)(global0044450f_005300B8))->fn0044450f_00426746(arg1) != 0) {
        fn0044450f_00444382(arg1, arg2, ((unsigned)((unsigned)this) + 4219), frame.local4);
        if (*(unsigned char*)&arg2 == 1) {
            frame.local8 = (frame.local4 + 10);
            if ((short)(((Field0044450f_2_unsignedshort*)(frame.local8))->value) == 1) {
                *(unsigned short*)&frame.local12 = (unsigned short)(((Field0044450f_2_unsignedshort*)(frame.local8))->value);
                ((Field0044450f_2_unsignedshort*)(frame.local8))->value = (unsigned short)(*(unsigned short*)(frame.local8));
                *(unsigned short*)(frame.local8) = (unsigned short)(*(unsigned short*)&frame.local12);
            }
        }
    } else {
        if (*(unsigned char*)&arg2 == 8) {
            ((Indexed0044450f_4219_unsignedchar*)(this))->value[arg1] = 0;
        } else {
            ((Indexed0044450f_4219_unsignedchar*)(this))->value[arg1] = (unsigned char)(*(unsigned char*)&arg2);
        }
        global0044450f_0055D719 = 1;
        finishInlineOperation();
    }
}

#endif
