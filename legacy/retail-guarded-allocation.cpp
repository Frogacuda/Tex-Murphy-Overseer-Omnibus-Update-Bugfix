#pragma pack(1)
#if RETAIL_ROUTINE == 0x420fb0
struct DialogCleanup {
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
    virtual ~DialogCleanup();
};
static inline void endInline(){ return; }
struct Target00420fb0_004D3628 { unsigned fn00420fb0_004D3628(unsigned); };
struct Target00420fb0_004BAA41 { unsigned fn00420fb0_004BAA41(unsigned, unsigned, unsigned); };
struct Target00420fb0_0049179E { unsigned fn00420fb0_0049179E(unsigned); };
struct Allocation286At00420fb0 { char storage[286]; Allocation286At00420fb0(unsigned, unsigned, unsigned, unsigned); };
struct Target00420fb0_004BD0C8 { unsigned fn00420fb0_004BD0C8(); };
struct Dispatch00420fb0Slot43Args0 {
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
    virtual unsigned invoke();
};
struct Dispatch00420fb0Slot39Args1 {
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
struct Field00420fb0_550_unsignedchar { char prefix[550]; unsigned char value; };
extern "C" unsigned global00420fb0_0053321C;
extern "C" unsigned global00420fb0_005333B4;
extern "C" unsigned fn00420fb0_0040919F();
extern "C" unsigned fn00420fb0_00409205();
struct RetailRecord00420fb0 {
    unsigned fn00420fb0_00420E14();
    unsigned fn00420fb0_00421186(unsigned);
    unsigned fn00420fb0_00421454(unsigned);
    unsigned fn00420fb0_004213F3();
    unsigned fn00420fb0_00421411();
    unsigned fn00420fb0_00421430();
    unsigned fn00420fb0_00420EF6();
    unsigned operation00420fb0Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00420fb0::operation00420fb0Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    fn00420fb0_0040919F();
    if (((Field00420fb0_550_unsignedchar*)(this))->value == 0) {
        if (fn00420fb0_00420E14() == 0) {
            ((Target00420fb0_004BAA41*)(arg1))->fn00420fb0_004BAA41(((Target00420fb0_004D3628*)(global00420fb0_0053321C))->fn00420fb0_004D3628(15001), ((Target00420fb0_004D3628*)(global00420fb0_0053321C))->fn00420fb0_004D3628(15000), 2);
            fn00420fb0_00409205();
            return (unsigned)(0);
        }
    }
    if (fn00420fb0_00421186(arg2) != 0) {
        fn00420fb0_00421454(arg2);
    } else {
        ((Target00420fb0_004BAA41*)(arg1))->fn00420fb0_004BAA41(((Target00420fb0_004D3628*)(global00420fb0_0053321C))->fn00420fb0_004D3628(15002), ((Target00420fb0_004D3628*)(global00420fb0_0053321C))->fn00420fb0_004D3628(15000), 2);
        fn00420fb0_00409205();
        return (unsigned)(0);
    }
    ((Target00420fb0_0049179E*)(global00420fb0_005333B4))->fn00420fb0_0049179E(1);
    local4 = (unsigned)(new Allocation286At00420fb0(arg1, fn00420fb0_00421430(), fn00420fb0_00421411(), fn00420fb0_004213F3()));
    ((Target00420fb0_004BD0C8*)(local4))->fn00420fb0_004BD0C8();
    ((Dispatch00420fb0Slot43Args0*)(arg1))->invoke();
    delete (DialogCleanup*)local4;
    local4 = 0;
    fn00420fb0_00420EF6();
    fn00420fb0_00409205();
    return (unsigned)(1);
}

#endif

#if RETAIL_ROUTINE == 0x4eceb0
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct Allocation1000At004eceb0 { char storage[1000]; Allocation1000At004eceb0(); };
struct Field004eceb0_272_unsigned { char prefix[272]; unsigned value; };
struct Field004eceb0_8_unsignedchar { char prefix[8]; unsigned char value; };
struct Field004eceb0_268_unsigned { char prefix[268]; unsigned value; };
struct Field004eceb0_280_unsigned { char prefix[280]; unsigned value; };
struct Field004eceb0_276_unsigned { char prefix[276]; unsigned value; };
struct Field004eceb0_2336_unsigned { char prefix[2336]; unsigned value; };
struct Field004eceb0_2340_unsigned { char prefix[2340]; unsigned value; };
struct Field004eceb0_2344_unsigned { char prefix[2344]; unsigned value; };
struct Field004eceb0_2348_unsigned { char prefix[2348]; unsigned value; };
struct Field004eceb0_2352_unsigned { char prefix[2352]; unsigned value; };
struct Field004eceb0_2356_unsigned { char prefix[2356]; unsigned value; };
struct Field004eceb0_2360_unsigned { char prefix[2360]; unsigned value; };
struct Field004eceb0_2364_unsigned { char prefix[2364]; unsigned value; };
struct Field004eceb0_2376_unsigned { char prefix[2376]; unsigned value; };
struct Field004eceb0_2380_unsigned { char prefix[2380]; unsigned value; };
struct Field004eceb0_2384_unsigned { char prefix[2384]; unsigned value; };
struct Field004eceb0_2388_unsigned { char prefix[2388]; unsigned value; };
struct Field004eceb0_2392_unsigned { char prefix[2392]; unsigned value; };
struct Field004eceb0_2368_unsigned { char prefix[2368]; unsigned value; };
struct Field004eceb0_2372_unsigned { char prefix[2372]; unsigned value; };
struct Field004eceb0_2416_unsigned { char prefix[2416]; unsigned value; };
struct Field004eceb0_2420_unsigned { char prefix[2420]; unsigned value; };
struct Field004eceb0_2424_unsigned { char prefix[2424]; unsigned value; };
struct Field004eceb0_2428_unsigned { char prefix[2428]; unsigned value; };
struct Field004eceb0_4_unsigned { char prefix[4]; unsigned value; };
struct Field004eceb0_2440_unsigned { char prefix[2440]; unsigned value; };
extern "C" unsigned global004eceb0_005893E0;
struct RetailRecord004eceb0 {
    unsigned fn004eceb0_004F09BD(unsigned);
    RetailRecord004eceb0();
};
RetailRecord004eceb0::RetailRecord004eceb0()
{
    ((Field004eceb0_272_unsigned*)(this))->value = 0;
    ((Field004eceb0_8_unsignedchar*)(this))->value = 0;
    ((Field004eceb0_268_unsigned*)(this))->value = 0;
    ((Field004eceb0_280_unsigned*)(this))->value = 0;
    ((Field004eceb0_276_unsigned*)(this))->value = (unsigned)(new Allocation1000At004eceb0());
    ((Field004eceb0_2336_unsigned*)(this))->value = 0;
    ((Field004eceb0_2340_unsigned*)(this))->value = 0;
    ((Field004eceb0_2344_unsigned*)(this))->value = 0;
    ((Field004eceb0_2348_unsigned*)(this))->value = 0;
    ((Field004eceb0_2352_unsigned*)(this))->value = 0xc1400000u;
    ((Field004eceb0_2356_unsigned*)(this))->value = 0;
    ((Field004eceb0_2360_unsigned*)(this))->value = 0;
    ((Field004eceb0_2364_unsigned*)(this))->value = 0;
    ((Field004eceb0_2376_unsigned*)(this))->value = 0;
    ((Field004eceb0_2380_unsigned*)(this))->value = 0;
    ((Field004eceb0_2384_unsigned*)(this))->value = 0;
    ((Field004eceb0_2388_unsigned*)(this))->value = 0;
    ((Field004eceb0_2392_unsigned*)(this))->value = 0;
    ((Field004eceb0_2368_unsigned*)(this))->value = 0;
    ((Field004eceb0_2372_unsigned*)(this))->value = 0;
    fn004eceb0_004F09BD(1);
    ((Field004eceb0_2416_unsigned*)(this))->value = 0;
    ((Field004eceb0_2420_unsigned*)(this))->value = 0;
    ((Field004eceb0_2424_unsigned*)(this))->value = 0;
    ((Field004eceb0_2428_unsigned*)(this))->value = 0;
    *(unsigned*)(this) = 1;
    ((Field004eceb0_4_unsigned*)(this))->value = 4;
    memset((void*)(((unsigned)this + 288)), 0, 2048);
    ((Field004eceb0_2440_unsigned*)(this))->value = 0;
    global004eceb0_005893E0 = 0;

}

#endif
