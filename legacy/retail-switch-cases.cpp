#pragma pack(1)
#if RETAIL_ROUTINE == 0x452b0f
static inline void finishInlineOperation() { return; }
struct Target00452b0f_004BAEDB { unsigned fn00452b0f_004BAEDB(); };
struct Target00452b0f_004B0C81 { unsigned fn00452b0f_004B0C81(unsigned); };
struct Dispatch00452b0fSlot48Args3 {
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
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Target00452b0f_004BADF2 { unsigned fn00452b0f_004BADF2(); };
struct Target00452b0f_004C1D0B { unsigned fn00452b0f_004C1D0B(unsigned, unsigned, unsigned); };
struct Target00452b0f_004C1AF9 { unsigned fn00452b0f_004C1AF9(unsigned, unsigned); };
struct Field00452b0f_3223_unsigned { char prefix[3223]; unsigned value; };
struct Field00452b0f_406_unsigned { char prefix[406]; unsigned value; };
struct Field00452b0f_32_unsigned { char prefix[32]; unsigned value; };
struct Field00452b0f_20_unsigned { char prefix[20]; unsigned value; };
struct Field00452b0f_28_unsigned { char prefix[28]; unsigned value; };
struct Field00452b0f_3231_unsignedchar { char prefix[3231]; unsigned char value; };
struct Field00452b0f_3203_unsigned { char prefix[3203]; unsigned value; };
extern "C" unsigned global00452b0f_00533214;
extern "C" unsigned char global00452b0f_0055B8DF;
struct RetailRecord00452b0f {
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
    virtual unsigned slot43();
    unsigned fn00452b0f_0043EFC4();
    unsigned fn00452b0f_004BE535(unsigned);
    unsigned fn00452b0f_0045231B(unsigned);
    unsigned fn00452b0f_00452963();
    void operation00452b0fVoid();
};
void RetailRecord00452b0f::operation00452b0fVoid()
{
    unsigned local4;
    unsigned local8;
    fn00452b0f_0043EFC4();
    local8 = fn00452b0f_004BE535(2096);
    ((Target00452b0f_004BAEDB*)(local8))->fn00452b0f_004BAEDB();
    if ((int)((Field00452b0f_3223_unsigned*)(this))->value >= (int)0) {
        local4 = (((Target00452b0f_004B0C81*)(((Field00452b0f_406_unsigned*)(this))->value))->fn00452b0f_004B0C81(((unsigned)this + 3143)) + 8);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Dispatch00452b0fSlot48Args3*)(local8))->invoke(((((Field00452b0f_20_unsigned*)(local8))->value + local4) - 1), ((Field00452b0f_32_unsigned*)(local8))->value, 1);
    }
    ((Target00452b0f_004BADF2*)(local8))->fn00452b0f_004BADF2();
    local8 = fn00452b0f_004BE535(2095);
    ((Target00452b0f_004BAEDB*)(local8))->fn00452b0f_004BAEDB();
    if ((int)((Field00452b0f_3223_unsigned*)(this))->value >= (int)0) {
        local4 = (((Target00452b0f_004B0C81*)(((Field00452b0f_406_unsigned*)(this))->value))->fn00452b0f_004B0C81(((unsigned)this + 3173)) + 8);
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        ((Dispatch00452b0fSlot48Args3*)(local8))->invoke(((((Field00452b0f_28_unsigned*)(local8))->value - local4) + 1), ((Field00452b0f_32_unsigned*)(local8))->value, 0);
    }
    ((Target00452b0f_004BADF2*)(local8))->fn00452b0f_004BADF2();
    if (((unsigned char)(((Field00452b0f_3231_unsignedchar*)(this))->value) & 1) != 0) {
        ((Target00452b0f_004C1D0B*)(global00452b0f_00533214))->fn00452b0f_004C1D0B((unsigned)this, 0, 500);
        ((Target00452b0f_004C1AF9*)(global00452b0f_00533214))->fn00452b0f_004C1AF9((unsigned)this, 1);
        slot43();
    } else {
        switch (((Field00452b0f_3203_unsigned*)(this))->value) {
            case 0: case 1: case 2: case 3: case 6: 
            fn00452b0f_0045231B(0);
            break;
            case 4: 
            fn00452b0f_00452963();
            break;
        }
        global00452b0f_0055B8DF = 1;
        finishInlineOperation();
    }
}

#endif
