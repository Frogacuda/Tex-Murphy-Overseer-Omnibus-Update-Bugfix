#pragma pack(1)
#if RETAIL_ROUTINE == 0x40b028
extern "C" unsigned __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct Target0040b028_004D35AA { unsigned fn0040b028_004D35AA(unsigned, unsigned, unsigned); };
struct Field0040b028_5431_unsigned { char prefix[5431]; unsigned value; };
struct Field0040b028_5423_unsigned { char prefix[5423]; unsigned value; };
struct Field0040b028_5427_unsigned { char prefix[5427]; unsigned value; };
struct Indexed0040b028_5435_unsigned { char prefix[5435]; unsigned value[1]; };
struct Indexed0040b028_5467_unsigned { char prefix[5467]; unsigned value[1]; };
extern "C" unsigned global0040b028_0053321C;
struct RetailRecord0040b028 {
    void operation0040b028Void();
};
void RetailRecord0040b028::operation0040b028Void()
{
    unsigned local4;
    unsigned local8;
    local4 = (((unsigned)this) + 5123);
    ((Field0040b028_5431_unsigned*)(((unsigned)this)))->value = local4;
    ((Target0040b028_004D35AA*)(global0040b028_0053321C))->fn0040b028_004D35AA(400, local4, 7);
    local4 += (strlen((const char*)(local4)) + 1);
    ((Field0040b028_5423_unsigned*)(((unsigned)this)))->value = local4;
    ((Target0040b028_004D35AA*)(global0040b028_0053321C))->fn0040b028_004D35AA(401, local4, 40);
    local4 += (strlen((const char*)(local4)) + 1);
    ((Field0040b028_5427_unsigned*)(((unsigned)this)))->value = local4;
    ((Target0040b028_004D35AA*)(global0040b028_0053321C))->fn0040b028_004D35AA(402, local4, 40);
    local4 += (strlen((const char*)(local4)) + 1);
    local8 = 0;
    for (; (int)local8 < (int)8; ++local8) {
        ((Indexed0040b028_5435_unsigned*)(((unsigned)this)))->value[local8] = local4;
        ((Target0040b028_004D35AA*)(global0040b028_0053321C))->fn0040b028_004D35AA((local8 + 403), local4, 10);
        local4 += (strlen((const char*)(local4)) + 1);
    }
    local8 = 0;
    for (; (int)local8 < (int)9; ++local8) {
        ((Indexed0040b028_5467_unsigned*)(((unsigned)this)))->value[local8] = local4;
        ((Target0040b028_004D35AA*)(global0040b028_0053321C))->fn0040b028_004D35AA((local8 + 411), local4, 10);
        local4 += (strlen((const char*)(local4)) + 1);
    }
}

#endif

#if RETAIL_ROUTINE == 0x453cf8
struct Target00453cf8_004C1AF9 { unsigned fn00453cf8_004C1AF9(unsigned, unsigned); };
struct Target00453cf8_004C12ED { unsigned fn00453cf8_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00453cf8Slot14Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00453cf8_3231_unsignedchar { char prefix[3231]; unsigned char value; };
extern "C" unsigned global00453cf8_00533214;
struct RetailRecord00453cf8 {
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
    void operation00453cf8Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00453cf8::operation00453cf8Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (((unsigned char)(((Field00453cf8_3231_unsignedchar*)(((unsigned)this)))->value) & 1) != 0) {
        ((Target00453cf8_004C1AF9*)(global00453cf8_00533214))->fn00453cf8_004C1AF9(0, 0);
        local4 = ((Target00453cf8_004C12ED*)(global00453cf8_00533214))->fn00453cf8_004C12ED((unsigned)((unsigned)this), arg1, arg2);
        if (local4 != 0) {
            if (local4 != ((unsigned)this)) {
                ((Dispatch00453cf8Slot14Args2*)(local4))->invoke(arg1, arg2);
            }
        }
        ((Target00453cf8_004C1AF9*)(global00453cf8_00533214))->fn00453cf8_004C1AF9((unsigned)((unsigned)this), 1);
        slot43();
    }
}

#endif

#if RETAIL_ROUTINE == 0x4561dc
struct Field004561dc_499_unsigned { char prefix[499]; unsigned value; };
struct RetailRecord004561dc {
    unsigned operation004561dcResult(unsigned arg1);
};
unsigned RetailRecord004561dc::operation004561dcResult(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local4 = (((unsigned)this) + 275);
    local8 = 0;
    for (; (int)((Field004561dc_499_unsigned*)(((unsigned)this)))->value > (int)local8; ++local8) {
        if (*(unsigned*)(local4) == arg1) {
            break;
        }
        local4 += 11;
    }
    if (((Field004561dc_499_unsigned*)(((unsigned)this)))->value == local8) {
        return (unsigned)(0xffffffffu);
    }
    return (unsigned)(local8);
}

#endif

#if RETAIL_ROUTINE == 0x456e31
extern "C" unsigned char data00456e31_55b718[];
struct Target00456e31_00443E02 { unsigned fn00456e31_00443E02(unsigned); };
struct Dispatch00456e31Slot45Args0 {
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
struct Field00456e31_257_unsigned { char prefix[257]; unsigned value; };
struct Field00456e31_499_unsigned { char prefix[499]; unsigned value; };
struct Indexed00456e31_76_unsignedchar { char prefix[76]; unsigned char value[1]; };
struct Field00456e31_4_unsigned { char prefix[4]; unsigned value; };
struct Field00456e31_8_unsignedchar { char prefix[8]; unsigned char value; };
struct Field00456e31_10_unsignedchar { char prefix[10]; unsigned char value; };
struct RetailRecord00456e31 {
    unsigned fn00456e31_004563AB(unsigned);
    unsigned fn00456e31_00455FBF();
    void operation00456e31Void();
};
void RetailRecord00456e31::operation00456e31Void()
{
    unsigned local4;
    unsigned local8;
    ((Target00456e31_00443E02*)((unsigned)data00456e31_55b718))->fn00456e31_00443E02((((Field00456e31_257_unsigned*)(((unsigned)this)))->value + 76));
    local4 = (((unsigned)this) + 275);
    local8 = 0;
    for (; (int)((Field00456e31_499_unsigned*)(((unsigned)this)))->value > (int)local8; ++local8) {
        if (((Indexed00456e31_76_unsignedchar*)(((Field00456e31_257_unsigned*)(((unsigned)this)))->value))->value[local8] != ((Field00456e31_4_unsigned*)(local4))->value) {
            ((Field00456e31_4_unsigned*)(local4))->value = ((Indexed00456e31_76_unsignedchar*)(((Field00456e31_257_unsigned*)(((unsigned)this)))->value))->value[local8];
            ((Field00456e31_8_unsignedchar*)(local4))->value = 1;
            fn00456e31_004563AB(local4);
        }
        local4 += 11;
    }
    fn00456e31_00455FBF();
    local4 = (((unsigned)this) + 275);
    local8 = 0;
    for (; (int)((Field00456e31_499_unsigned*)(((unsigned)this)))->value > (int)local8; ++local8) {
        if (((Field00456e31_10_unsignedchar*)(local4))->value != 0) {
            ((Dispatch00456e31Slot45Args0*)(*(unsigned*)(local4)))->invoke();
        }
        ((Field00456e31_10_unsignedchar*)(local4))->value = 0;
        local4 += 11;
    }
}

#endif

#if RETAIL_ROUTINE == 0x462f23
struct Field00462f23_20_unsigned { char prefix[20]; unsigned value; };
struct Field00462f23_16_unsigned { char prefix[16]; unsigned value; };
struct Field00462f23_12_unsigned { char prefix[12]; unsigned value; };
struct Field00462f23_770_unsigned { char prefix[770]; unsigned value; };
struct Field00462f23_2_unsignedchar { char prefix[2]; unsigned char value; };
struct RetailRecord00462f23 {
    void operation00462f23Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord00462f23::operation00462f23Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    ((Field00462f23_20_unsigned*)(((unsigned)this)))->value = arg1;
    ((Field00462f23_16_unsigned*)(((unsigned)this)))->value = arg2;
    ((Field00462f23_12_unsigned*)(((unsigned)this)))->value = arg3;
    local4 = (((unsigned)this) + 32);
    local8 = 0;
    for (; (int)((Field00462f23_770_unsigned*)(((unsigned)this)))->value > (int)local8; ++local8) {
        *(unsigned short*)(local4) = 65535;
        ((Field00462f23_2_unsignedchar*)(local4))->value = 0;
        local4 += 3;
    }
}

#endif

#if RETAIL_ROUTINE == 0x471191
struct Field00471191_1_unsignedshort { char prefix[1]; unsigned short value; };
struct Field00471191_6663_unsigned { char prefix[6663]; unsigned value; };
struct Field00471191_6619_unsigned { char prefix[6619]; unsigned value; };
extern "C" unsigned global00471191_0055B2B8;
struct RetailRecord00471191 {
    unsigned fn00471191_0046FAC4(unsigned);
    unsigned operation00471191Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00471191::operation00471191Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    local4 = (((unsigned)this) + 4619);
    local8 = 0;
    for (; (int)local8 < (int)256; ++local8) {
        ((Field00471191_1_unsignedshort*)(local4))->value = (unsigned short)((((Field00471191_1_unsignedshort*)(local4))->value & 0xffffffdfu));
        *(unsigned char*)(local4) = 255;
        local4 += 3;
    }
    ((Field00471191_6663_unsigned*)(((unsigned)this)))->value = 0;
    global00471191_0055B2B8 = 0;
    ((Field00471191_6619_unsigned*)(((unsigned)this)))->value = (((unsigned)this) + 6203);
    return (unsigned)(fn00471191_0046FAC4((((((arg2 << 4) + arg1) * 3) + ((unsigned)this)) + 4619)));
}

#endif

#if RETAIL_ROUTINE == 0x4755ce
struct Target004755ce_004C1AF9 { unsigned fn004755ce_004C1AF9(unsigned, unsigned); };
struct Target004755ce_004C12ED { unsigned fn004755ce_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch004755ceSlot14Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field004755ce_1308_unsigned { char prefix[1308]; unsigned value; };
extern "C" unsigned global004755ce_00533214;
struct RetailRecord004755ce {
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
    unsigned operation004755ceResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004755ce::operation004755ceResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    ((Target004755ce_004C1AF9*)(global004755ce_00533214))->fn004755ce_004C1AF9(0, 0);
    local4 = ((Target004755ce_004C12ED*)(global004755ce_00533214))->fn004755ce_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            ((Dispatch004755ceSlot14Args2*)(local4))->invoke(arg1, arg2);
            ((Field004755ce_1308_unsigned*)(((unsigned)this)))->value = local4;
        }
    }
    ((Target004755ce_004C1AF9*)(global004755ce_00533214))->fn004755ce_004C1AF9((unsigned)((unsigned)this), 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x475663
struct Target00475663_004C1AF9 { unsigned fn00475663_004C1AF9(unsigned, unsigned); };
struct Target00475663_004C12ED { unsigned fn00475663_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00475663Slot15Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00475663_1308_unsigned { char prefix[1308]; unsigned value; };
extern "C" unsigned global00475663_00533214;
struct RetailRecord00475663 {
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
    unsigned operation00475663Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00475663::operation00475663Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    ((Target00475663_004C1AF9*)(global00475663_00533214))->fn00475663_004C1AF9(0, 0);
    local4 = ((Target00475663_004C12ED*)(global00475663_00533214))->fn00475663_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            ((Dispatch00475663Slot15Args2*)(local4))->invoke(arg1, arg2);
            ((Field00475663_1308_unsigned*)(((unsigned)this)))->value = local4;
        }
    }
    ((Target00475663_004C1AF9*)(global00475663_00533214))->fn00475663_004C1AF9((unsigned)((unsigned)this), 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x489c6e
struct Target00489c6e_004C1AF9 { unsigned fn00489c6e_004C1AF9(unsigned, unsigned); };
struct Target00489c6e_004C12ED { unsigned fn00489c6e_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00489c6eSlot14Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00489c6e_1251_unsigned { char prefix[1251]; unsigned value; };
extern "C" unsigned global00489c6e_00533214;
struct RetailRecord00489c6e {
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
    unsigned operation00489c6eResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00489c6e::operation00489c6eResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    ((Target00489c6e_004C1AF9*)(global00489c6e_00533214))->fn00489c6e_004C1AF9(0, 0);
    local4 = ((Target00489c6e_004C12ED*)(global00489c6e_00533214))->fn00489c6e_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            ((Dispatch00489c6eSlot14Args2*)(local4))->invoke(arg1, arg2);
            ((Field00489c6e_1251_unsigned*)(((unsigned)this)))->value = local4;
        }
    }
    ((Target00489c6e_004C1AF9*)(global00489c6e_00533214))->fn00489c6e_004C1AF9((unsigned)((unsigned)this), 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x489d03
struct Target00489d03_004C1AF9 { unsigned fn00489d03_004C1AF9(unsigned, unsigned); };
struct Target00489d03_004C12ED { unsigned fn00489d03_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00489d03Slot15Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00489d03_1251_unsigned { char prefix[1251]; unsigned value; };
extern "C" unsigned global00489d03_00533214;
struct RetailRecord00489d03 {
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
    unsigned operation00489d03Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00489d03::operation00489d03Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    ((Target00489d03_004C1AF9*)(global00489d03_00533214))->fn00489d03_004C1AF9(0, 0);
    local4 = ((Target00489d03_004C12ED*)(global00489d03_00533214))->fn00489d03_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            ((Dispatch00489d03Slot15Args2*)(local4))->invoke(arg1, arg2);
            ((Field00489d03_1251_unsigned*)(((unsigned)this)))->value = local4;
        }
    }
    ((Target00489d03_004C1AF9*)(global00489d03_00533214))->fn00489d03_004C1AF9((unsigned)((unsigned)this), 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x489d98
struct Target00489d98_004C1AF9 { unsigned fn00489d98_004C1AF9(unsigned, unsigned); };
struct Target00489d98_004C12ED { unsigned fn00489d98_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch00489d98Slot23Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00489d98_1251_unsigned { char prefix[1251]; unsigned value; };
extern "C" unsigned global00489d98_00534BD8;
extern "C" unsigned global00489d98_00533214;
struct RetailRecord00489d98 {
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
    void operation00489d98Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00489d98::operation00489d98Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (global00489d98_00534BD8 != 0) {
        return;
    }
    ((Target00489d98_004C1AF9*)(global00489d98_00533214))->fn00489d98_004C1AF9(0, 0);
    local4 = ((Target00489d98_004C12ED*)(global00489d98_00533214))->fn00489d98_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            global00489d98_00534BD8 = 1;
            ((Dispatch00489d98Slot23Args2*)(local4))->invoke(arg1, arg2);
            global00489d98_00534BD8 = 0;
            ((Field00489d98_1251_unsigned*)(((unsigned)this)))->value = local4;
        }
    }
    ((Target00489d98_004C1AF9*)(global00489d98_00533214))->fn00489d98_004C1AF9((unsigned)((unsigned)this), 1);
    slot43();
}

#endif

#if RETAIL_ROUTINE == 0x48ef93
struct Field0048ef93_5_unsignedchar { char prefix[5]; unsigned char value; };
struct Field0048ef93_4_unsignedchar { char prefix[4]; unsigned char value; };
struct Field0048ef93_2_unsignedshort { char prefix[2]; unsigned short value; };
struct RetailRecord0048ef93 {
    unsigned operation0048ef93Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0048ef93::operation0048ef93Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    local4 = (((unsigned)this) + 519);
    local8 = 0;
    for (; (int)local8 < (int)30; ++local8) {
        if (((Field0048ef93_5_unsignedchar*)(local4))->value == 0) {
            ((Field0048ef93_4_unsignedchar*)(local4))->value = (unsigned char)(*(unsigned char*)&arg3);
            *(unsigned short*)(local4) = (unsigned short)(arg1);
            ((Field0048ef93_2_unsignedshort*)(local4))->value = (unsigned short)(arg2);
            ((Field0048ef93_5_unsignedchar*)(local4))->value = 5;
            break;
        }
        local4 += 10;
    }
    if ((int)local8 < (int)30) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x48f6a5
struct Target0048f6a5_004C1AF9 { unsigned fn0048f6a5_004C1AF9(unsigned, unsigned); };
struct Target0048f6a5_004C12ED { unsigned fn0048f6a5_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch0048f6a5Slot14Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field0048f6a5_506_unsignedchar { char prefix[506]; unsigned char value; };
struct Field0048f6a5_505_unsignedchar { char prefix[505]; unsigned char value; };
struct Field0048f6a5_819_unsigned { char prefix[819]; unsigned value; };
extern "C" unsigned global0048f6a5_00533214;
struct RetailRecord0048f6a5 {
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
    unsigned fn0048f6a5_0049081D();
    unsigned fn0048f6a5_00490694(unsigned);
    unsigned operation0048f6a5Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0048f6a5::operation0048f6a5Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (((Field0048f6a5_506_unsignedchar*)(((unsigned)this)))->value != 0) {
        return (unsigned)(fn0048f6a5_0049081D());
    }
    ((Target0048f6a5_004C1AF9*)(global0048f6a5_00533214))->fn0048f6a5_004C1AF9(0, 0);
    local4 = ((Target0048f6a5_004C12ED*)(global0048f6a5_00533214))->fn0048f6a5_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            ((Dispatch0048f6a5Slot14Args2*)(local4))->invoke(arg1, arg2);
        }
    }
    if (((Field0048f6a5_505_unsignedchar*)(((unsigned)this)))->value == 0) {
        if (local4 == ((unsigned)this)) {
            fn0048f6a5_00490694(((Field0048f6a5_819_unsigned*)(((unsigned)this)))->value);
        }
    }
    ((Target0048f6a5_004C1AF9*)(global0048f6a5_00533214))->fn0048f6a5_004C1AF9((unsigned)((unsigned)this), 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x48f77f
struct Target0048f77f_004C1AF9 { unsigned fn0048f77f_004C1AF9(unsigned, unsigned); };
struct Target0048f77f_004C12ED { unsigned fn0048f77f_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch0048f77fSlot15Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
extern "C" unsigned global0048f77f_00533214;
struct RetailRecord0048f77f {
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
    unsigned operation0048f77fResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0048f77f::operation0048f77fResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    ((Target0048f77f_004C1AF9*)(global0048f77f_00533214))->fn0048f77f_004C1AF9(0, 0);
    local4 = ((Target0048f77f_004C12ED*)(global0048f77f_00533214))->fn0048f77f_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            ((Dispatch0048f77fSlot15Args2*)(local4))->invoke(arg1, arg2);
        }
    }
    ((Target0048f77f_004C1AF9*)(global0048f77f_00533214))->fn0048f77f_004C1AF9((unsigned)((unsigned)this), 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x49306b
struct Target0049306b_004C1AF9 { unsigned fn0049306b_004C1AF9(unsigned, unsigned); };
struct Target0049306b_004C12ED { unsigned fn0049306b_004C12ED(unsigned, unsigned, unsigned); };
struct Dispatch0049306bSlot15Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
extern "C" unsigned global0049306b_00533214;
struct RetailRecord0049306b {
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
    unsigned operation0049306bResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0049306b::operation0049306bResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    ((Target0049306b_004C1AF9*)(global0049306b_00533214))->fn0049306b_004C1AF9(0, 0);
    local4 = ((Target0049306b_004C12ED*)(global0049306b_00533214))->fn0049306b_004C12ED((unsigned)((unsigned)this), arg1, arg2);
    if (local4 != 0) {
        if (local4 != ((unsigned)this)) {
            ((Dispatch0049306bSlot15Args2*)(local4))->invoke(arg1, arg2);
        }
    }
    ((Target0049306b_004C1AF9*)(global0049306b_00533214))->fn0049306b_004C1AF9((unsigned)((unsigned)this), 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x4931b2
struct Target004931b2_004C1C81 { unsigned fn004931b2_004C1C81(unsigned, unsigned); };
struct Field004931b2_1471_unsigned { char prefix[1471]; unsigned value; };
extern "C" unsigned global004931b2_00533214;
struct RetailRecord004931b2 {
    unsigned fn004931b2_0049213A(unsigned);
    void operation004931b2Void(unsigned arg1);
};
void RetailRecord004931b2::operation004931b2Void(unsigned arg1)
{
    switch (arg1) {
        case 0: 
        ((Field004931b2_1471_unsigned*)(((unsigned)this)))->value ^= 1;
        fn004931b2_0049213A(0xffffffffu);
        break;
        goto inlineEnd16;
        inlineEnd16: ;
        case 231: 
        ((Target004931b2_004C1C81*)(global004931b2_00533214))->fn004931b2_004C1C81(((unsigned)this), 231);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4fcb3d
struct Field004fcb3d_11376_unsigned { char prefix[11376]; unsigned value; };
struct Field004fcb3d_4_unsigned { char prefix[4]; unsigned value; };
struct Block004fcb3dSize32 { unsigned char bytes[32]; };
struct Field004fcb3d_16_unsigned { char prefix[16]; unsigned value; };
struct Indexed004fcb3d_11380_unsigned { char prefix[11380]; unsigned value[1]; };
struct RetailRecord004fcb3d {
    unsigned operation004fcb3dResult(unsigned arg1);
};
unsigned RetailRecord004fcb3d::operation004fcb3dResult(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    if (arg1 == 0) {
        return (unsigned)(0xffffffffu);
    }
    if ((int)((Field004fcb3d_11376_unsigned*)(((unsigned)this)))->value >= (int)256) {
        return (unsigned)(0xfffffffeu);
    }
    local4 = (((unsigned)this) + 3184);
    local8 = 0;
    for (; (int)local8 < (int)256; ++local8) {
        if (((Field004fcb3d_4_unsigned*)(local4))->value == 0) {
            *(Block004fcb3dSize32*)(local4) = *(Block004fcb3dSize32*)(arg1);
            ((Indexed004fcb3d_11380_unsigned*)(((unsigned)this)))->value[*(unsigned*)(arg1)] = ((Field004fcb3d_16_unsigned*)(arg1))->value;
            ++((Field004fcb3d_11376_unsigned*)(((unsigned)this)))->value;
            return (unsigned)(local8);
        }
        local4 += 32;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x402939
static inline void finishInlineOperation() { return; }
struct Target00402939_004CC6B3 { unsigned fn00402939_004CC6B3(unsigned, unsigned); };
struct Target00402939_00441DC3 { unsigned fn00402939_00441DC3(unsigned); };
struct Field00402939_8_unsigned { char prefix[8]; unsigned value; };
struct Field00402939_48_unsigned { char prefix[48]; unsigned value; };
struct Field00402939_32_unsigned { char prefix[32]; unsigned value; };
struct Field00402939_24_unsigned { char prefix[24]; unsigned value; };
struct Field00402939_28_unsigned { char prefix[28]; unsigned value; };
struct Field00402939_20_unsigned { char prefix[20]; unsigned value; };
struct Field00402939_212_unsigned { char prefix[212]; unsigned value; };
struct Field00402939_265_unsigned { char prefix[265]; unsigned value; };
extern "C" unsigned global00402939_00533214;
extern "C" unsigned fn00402939_00401730(unsigned);
struct RetailRecord00402939 {
    unsigned fn00402939_004BE5E5(unsigned);
    unsigned fn00402939_004BC080(unsigned);
    void operation00402939Void(unsigned arg1);
};
void RetailRecord00402939::operation00402939Void(unsigned arg1)
{
    unsigned local4;
    switch (arg1) {
        case 9: 
        fn00402939_004BE5E5(arg1);
        finishInlineOperation();
        local4 = ((Field00402939_8_unsigned*)(global00402939_00533214))->value;
        finishInlineOperation();
        if (((Field00402939_48_unsigned*)(local4))->value == ((unsigned)this)) {
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            ((Target00402939_004CC6B3*)(((Field00402939_212_unsigned*)(global00402939_00533214))->value))->fn00402939_004CC6B3((((Field00402939_20_unsigned*)(local4))->value + ((int)((fn00402939_00401730((((Field00402939_28_unsigned*)(local4))->value - ((Field00402939_20_unsigned*)(local4))->value)) + 1)) / 2)), (((Field00402939_24_unsigned*)(local4))->value + ((int)((fn00402939_00401730((((Field00402939_32_unsigned*)(local4))->value - ((Field00402939_24_unsigned*)(local4))->value)) + 1)) / 2)));
        }
        break;
        case 27: 
        ((Target00402939_00441DC3*)(((Field00402939_265_unsigned*)(((unsigned)this)))->value))->fn00402939_00441DC3(1);
        fn00402939_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x40bbd2
static inline void finishInlineOperation() { return; }
struct Field0040bbd2_5095_unsigned { char prefix[5095]; unsigned value; };
struct Field0040bbd2_5099_unsigned { char prefix[5099]; unsigned value; };
struct Field0040bbd2_12_unsigned { char prefix[12]; unsigned value; };
struct Field0040bbd2_24_unsigned { char prefix[24]; unsigned value; };
struct Field0040bbd2_8_unsigned { char prefix[8]; unsigned value; };
struct Field0040bbd2_20_unsigned { char prefix[20]; unsigned value; };
struct Field0040bbd2_5107_unsigned { char prefix[5107]; unsigned value; };
struct Field0040bbd2_5103_unsigned { char prefix[5103]; unsigned value; };
struct Field0040bbd2_5111_unsigned { char prefix[5111]; unsigned value; };
struct Field0040bbd2_5119_unsigned { char prefix[5119]; unsigned value; };
struct Field0040bbd2_5115_unsigned { char prefix[5115]; unsigned value; };
struct Indexed0040bbd2_4951_unsignedchar { char prefix[4951]; unsigned char value[1]; };
struct RetailRecord0040bbd2 {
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
    virtual unsigned slot23(unsigned, unsigned);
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
    virtual void slot60();
    virtual unsigned slot61(unsigned, unsigned, unsigned);
    unsigned fn0040bbd2_0042FD53(unsigned, unsigned);
    unsigned fn0040bbd2_0040A540(unsigned, unsigned);
    void operation0040bbd2Void();
};
void RetailRecord0040bbd2::operation0040bbd2Void()
{
    if ((int)((Field0040bbd2_5095_unsigned*)(((unsigned)this)))->value < (int)0) {
        return;
    }
    if (((Field0040bbd2_5099_unsigned*)(((unsigned)this)))->value != 0) {
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        slot61(((Field0040bbd2_5099_unsigned*)(((unsigned)this)))->value, (((Field0040bbd2_8_unsigned*)(((Field0040bbd2_5099_unsigned*)(((unsigned)this)))->value))->value + ((Field0040bbd2_20_unsigned*)(((unsigned)this)))->value), (((Field0040bbd2_12_unsigned*)(((Field0040bbd2_5099_unsigned*)(((unsigned)this)))->value))->value + ((Field0040bbd2_24_unsigned*)(((unsigned)this)))->value));
        slot23(((Field0040bbd2_5103_unsigned*)(((unsigned)this)))->value, ((Field0040bbd2_5107_unsigned*)(((unsigned)this)))->value);
        fn0040bbd2_0042FD53(((Field0040bbd2_5103_unsigned*)(((unsigned)this)))->value, ((Field0040bbd2_5107_unsigned*)(((unsigned)this)))->value);
        ((Field0040bbd2_5099_unsigned*)(((unsigned)this)))->value = 0;
    }
    if (((Field0040bbd2_5111_unsigned*)(((unsigned)this)))->value != 0) {
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        slot61(((Field0040bbd2_5111_unsigned*)(((unsigned)this)))->value, (((Field0040bbd2_8_unsigned*)(((Field0040bbd2_5111_unsigned*)(((unsigned)this)))->value))->value + ((Field0040bbd2_20_unsigned*)(((unsigned)this)))->value), (((Field0040bbd2_12_unsigned*)(((Field0040bbd2_5111_unsigned*)(((unsigned)this)))->value))->value + ((Field0040bbd2_24_unsigned*)(((unsigned)this)))->value));
        slot23(((Field0040bbd2_5115_unsigned*)(((unsigned)this)))->value, ((Field0040bbd2_5119_unsigned*)(((unsigned)this)))->value);
        fn0040bbd2_0042FD53(((Field0040bbd2_5115_unsigned*)(((unsigned)this)))->value, ((Field0040bbd2_5119_unsigned*)(((unsigned)this)))->value);
        ((Field0040bbd2_5111_unsigned*)(((unsigned)this)))->value = 0;
    }
    ((Indexed0040bbd2_4951_unsignedchar*)(((Field0040bbd2_5095_unsigned*)(((unsigned)this)))->value))->value[((unsigned)this)] = 1;
    fn0040bbd2_0040A540(((Field0040bbd2_5095_unsigned*)(((unsigned)this)))->value, 1);
    ((Field0040bbd2_5095_unsigned*)(((unsigned)this)))->value = 0xffffffffu;
}

#endif

#if RETAIL_ROUTINE == 0x41624e
static inline void finishInlineOperation() { return; }
struct Target0041624e_004CC6B3 { unsigned fn0041624e_004CC6B3(unsigned, unsigned); };
struct Target0041624e_00441DC3 { unsigned fn0041624e_00441DC3(unsigned); };
struct Field0041624e_8_unsigned { char prefix[8]; unsigned value; };
struct Field0041624e_48_unsigned { char prefix[48]; unsigned value; };
struct Field0041624e_32_unsigned { char prefix[32]; unsigned value; };
struct Field0041624e_24_unsigned { char prefix[24]; unsigned value; };
struct Field0041624e_28_unsigned { char prefix[28]; unsigned value; };
struct Field0041624e_20_unsigned { char prefix[20]; unsigned value; };
struct Field0041624e_212_unsigned { char prefix[212]; unsigned value; };
struct Field0041624e_265_unsigned { char prefix[265]; unsigned value; };
extern "C" unsigned global0041624e_00533214;
extern "C" unsigned fn0041624e_00401730(unsigned);
struct RetailRecord0041624e {
    unsigned fn0041624e_004BE5E5(unsigned);
    unsigned fn0041624e_004BC080(unsigned);
    void operation0041624eVoid(unsigned arg1);
};
void RetailRecord0041624e::operation0041624eVoid(unsigned arg1)
{
    unsigned local4;
    switch (arg1) {
        case 9: 
        fn0041624e_004BE5E5(arg1);
        finishInlineOperation();
        local4 = ((Field0041624e_8_unsigned*)(global0041624e_00533214))->value;
        finishInlineOperation();
        if (((Field0041624e_48_unsigned*)(local4))->value == ((unsigned)this)) {
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            ((Target0041624e_004CC6B3*)(((Field0041624e_212_unsigned*)(global0041624e_00533214))->value))->fn0041624e_004CC6B3((((Field0041624e_20_unsigned*)(local4))->value + ((int)((fn0041624e_00401730((((Field0041624e_28_unsigned*)(local4))->value - ((Field0041624e_20_unsigned*)(local4))->value)) + 1)) / 2)), (((Field0041624e_24_unsigned*)(local4))->value + ((int)((fn0041624e_00401730((((Field0041624e_32_unsigned*)(local4))->value - ((Field0041624e_24_unsigned*)(local4))->value)) + 1)) / 2)));
        }
        break;
        case 27: 
        ((Target0041624e_00441DC3*)(((Field0041624e_265_unsigned*)(((unsigned)this)))->value))->fn0041624e_00441DC3(1);
        fn0041624e_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x416de8
static inline void finishInlineOperation() { return; }
struct Field00416de8_20_unsigned { char prefix[20]; unsigned value; };
struct Field00416de8_12_unsigned { char prefix[12]; unsigned value; };
struct Indexed00416de8_4619_unsignedchar { char prefix[4619]; unsigned char value[1]; };
extern "C" unsigned fn00416de8_00401730(unsigned);
struct RetailRecord00416de8 {
    unsigned operation00416de8Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord00416de8::operation00416de8Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    finishInlineOperation();
    local4 = ((int)((fn00416de8_00401730((((Field00416de8_20_unsigned*)(arg1))->value - ((Field00416de8_12_unsigned*)(arg1))->value)) + 1)) / (int)(60));
    if ((local4 + arg2) == 5) {
        return (unsigned)(1);
    }
    if ((signed char)(((Indexed00416de8_4619_unsignedchar*)((((local4 + arg2) << 3) + arg3)))->value[((unsigned)this)]) != 0xffffffffu) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x424995
static inline void finishInlineOperation() { return; }
struct Frame424995 {
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00424995_004D41F2 { unsigned fn00424995_004D41F2(unsigned); };
struct Dispatch00424995Slot8Args1 {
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
struct Field00424995_230_unsigned { char prefix[230]; unsigned value; };
struct Field00424995_4_unsigned { char prefix[4]; unsigned value; };
struct Field00424995_148_unsigned { char prefix[148]; unsigned value; };
struct Field00424995_24_unsigned { char prefix[24]; unsigned value; };
struct Field00424995_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global00424995_0053321C;
extern "C" unsigned fn00424995_004242BB(unsigned);
struct RetailRecord00424995 {
    unsigned fn00424995_00426190(unsigned);
    void operation00424995Void();
};
void RetailRecord00424995::operation00424995Void()
{
    Frame424995 frame;
    ((Target00424995_004D41F2*)(global00424995_0053321C))->fn00424995_004D41F2(((Field00424995_230_unsigned*)(((unsigned)this)))->value);
    frame.local4 = (((unsigned)this) + 41);
    frame.local8 = 0;
    for (; (int)frame.local8 < (int)15; ++frame.local8) {
        if ((short)(*(unsigned short*)(frame.local4)) != 0xffffffffu) {
            fn00424995_00426190(frame.local4);
        }
        frame.local4 += 11;
    }
    ((Field00424995_148_unsigned*)(((Field00424995_4_unsigned*)(((unsigned)this)))->value))->value = *(unsigned*)(((unsigned)this));
    frame.local16 = ((Field00424995_4_unsigned*)(((unsigned)this)))->value;
    frame.local12 = frame.local16;
    if (frame.local12 != 0) {
        ((Dispatch00424995Slot8Args1*)(frame.local12))->invoke(1);
        finishInlineOperation();
    }
    frame.local20 = ((Field00424995_24_unsigned*)(((unsigned)this)))->value;
    frame.local28 = frame.local20;
    fn00424995_004242BB(frame.local28);
    frame.local24 = ((Field00424995_20_unsigned*)(((unsigned)this)))->value;
    frame.local32 = frame.local24;
    fn00424995_004242BB(frame.local32);
}

#endif

#if RETAIL_ROUTINE == 0x4260e9
struct Frame4260e9 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct RetailRecord004260e9 {
    unsigned operation004260e9Result(unsigned arg1);
};
unsigned RetailRecord004260e9::operation004260e9Result(unsigned arg1)
{
    Frame4260e9 frame;
    frame.local8 = 0;
    frame.local4 = (((unsigned)this) + 41);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)15; ++frame.local12) {
        if ((short)(*(unsigned short*)(frame.local4)) == arg1) {
            frame.local8 = frame.local4;
            break;
        }
        frame.local4 += 11;
    }
    return (unsigned)(frame.local8);
}

#endif


#if RETAIL_ROUTINE == 0x4280f6
struct Frame4280f6 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004280f6_437_unsigned { char prefix[437]; unsigned value; };
struct Field004280f6_1340_unsigned { char prefix[1340]; unsigned value; };
struct Field004280f6_28_unsigned { char prefix[28]; unsigned value; };
struct RetailRecord004280f6 {
    unsigned fn004280f6_0044047F();
    void operation004280f6Void();
};
void RetailRecord004280f6::operation004280f6Void()
{
    Frame4280f6 frame;
    fn004280f6_0044047F();
    frame.local8 = ((Field004280f6_437_unsigned*)(((unsigned)this)))->value;
    ((Field004280f6_1340_unsigned*)(((unsigned)this)))->value = *(unsigned*)(frame.local8);
    frame.local8 += 4;
    frame.local4 = (((unsigned)this) + 1243);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)3; ++frame.local12) {
        ((Field004280f6_28_unsigned*)(frame.local4))->value = *(unsigned*)(frame.local8);
        frame.local8 += 4;
        frame.local4 += 32;
    }
}

#endif

#if RETAIL_ROUTINE == 0x42816e
struct Frame42816e {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field0042816e_437_unsigned { char prefix[437]; unsigned value; };
struct Field0042816e_1340_unsigned { char prefix[1340]; unsigned value; };
struct Field0042816e_28_unsigned { char prefix[28]; unsigned value; };
struct RetailRecord0042816e {
    unsigned fn0042816e_00440503();
    void operation0042816eVoid();
};
void RetailRecord0042816e::operation0042816eVoid()
{
    Frame42816e frame;
    fn0042816e_00440503();
    frame.local8 = ((Field0042816e_437_unsigned*)(((unsigned)this)))->value;
    *(unsigned*)(frame.local8) = ((Field0042816e_1340_unsigned*)(((unsigned)this)))->value;
    frame.local8 += 4;
    frame.local4 = (((unsigned)this) + 1243);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)3; ++frame.local12) {
        *(unsigned*)(frame.local8) = ((Field0042816e_28_unsigned*)(frame.local4))->value;
        frame.local8 += 4;
        frame.local4 += 32;
    }
}

#endif

#if RETAIL_ROUTINE == 0x43786a
struct Frame43786a {
    unsigned local4;
};
struct Indexed0043786a_1243_unsignedchar { char prefix[1243]; unsigned char value[1]; };
struct RetailRecord0043786a {
    void operation0043786aVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0043786a::operation0043786aVoid(unsigned arg1, unsigned arg2)
{
    Frame43786a frame;
    frame.local4 = 0;
    for (; (int)frame.local4 < (int)9; ++frame.local4) {
        if (((Indexed0043786a_1243_unsignedchar*)(frame.local4))->value[((unsigned)this)] != *(unsigned char*)(frame.local4 + (arg1) * 1)) {
            ((Indexed0043786a_1243_unsignedchar*)(frame.local4))->value[((unsigned)this)] = (unsigned char)(*(unsigned char*)(frame.local4 + (arg1) * 1));
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x454c89
static inline void finishInlineOperation() { return; }
struct Frame454c89 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00454c89_004C976F { unsigned fn00454c89_004C976F(unsigned, unsigned); };
struct Field00454c89_156_unsigned { char prefix[156]; unsigned value; };
struct RetailRecord00454c89 {
    unsigned fn00454c89_004BE535(unsigned);
    void operation00454c89Void();
};
void RetailRecord00454c89::operation00454c89Void()
{
    Frame454c89 frame;
    frame.local4 = (((unsigned)this) + 1269);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)5; ++frame.local12) {
        frame.local8 = fn00454c89_004BE535((frame.local12 + 2350));
        ((Field00454c89_156_unsigned*)(frame.local8))->value = 0;
        finishInlineOperation();
        ((Target00454c89_004C976F*)(frame.local8))->fn00454c89_004C976F(frame.local4, 1);
        frame.local4 += 26;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4564fc
static inline void finishInlineOperation() { return; }
struct Target004564fc_004CC6B3 { unsigned fn004564fc_004CC6B3(unsigned, unsigned); };
struct Target004564fc_00441DC3 { unsigned fn004564fc_00441DC3(unsigned); };
struct Field004564fc_8_unsigned { char prefix[8]; unsigned value; };
struct Field004564fc_48_unsigned { char prefix[48]; unsigned value; };
struct Field004564fc_32_unsigned { char prefix[32]; unsigned value; };
struct Field004564fc_24_unsigned { char prefix[24]; unsigned value; };
struct Field004564fc_28_unsigned { char prefix[28]; unsigned value; };
struct Field004564fc_20_unsigned { char prefix[20]; unsigned value; };
struct Field004564fc_212_unsigned { char prefix[212]; unsigned value; };
struct Field004564fc_257_unsigned { char prefix[257]; unsigned value; };
extern "C" unsigned global004564fc_00533214;
extern "C" unsigned fn004564fc_00401730(unsigned);
struct RetailRecord004564fc {
    unsigned fn004564fc_004BE5E5(unsigned);
    unsigned fn004564fc_004BC080(unsigned);
    void operation004564fcVoid(unsigned arg1);
};
void RetailRecord004564fc::operation004564fcVoid(unsigned arg1)
{
    unsigned local4;
    switch (arg1) {
        case 9: 
        fn004564fc_004BE5E5(arg1);
        finishInlineOperation();
        local4 = ((Field004564fc_8_unsigned*)(global004564fc_00533214))->value;
        finishInlineOperation();
        if (((Field004564fc_48_unsigned*)(local4))->value == ((unsigned)this)) {
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            finishInlineOperation();
            ((Target004564fc_004CC6B3*)(((Field004564fc_212_unsigned*)(global004564fc_00533214))->value))->fn004564fc_004CC6B3((((Field004564fc_20_unsigned*)(local4))->value + ((int)((fn004564fc_00401730((((Field004564fc_28_unsigned*)(local4))->value - ((Field004564fc_20_unsigned*)(local4))->value)) + 1)) / 2)), (((Field004564fc_24_unsigned*)(local4))->value + ((int)((fn004564fc_00401730((((Field004564fc_32_unsigned*)(local4))->value - ((Field004564fc_24_unsigned*)(local4))->value)) + 1)) / 2)));
        }
        break;
        case 27: 
        ((Target004564fc_00441DC3*)(((Field004564fc_257_unsigned*)(((unsigned)this)))->value))->fn004564fc_00441DC3(1);
        fn004564fc_004BC080(0);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x45f5a8
struct Frame45f5a8 {
    unsigned local72;
    unsigned local68;
    unsigned local64;
    unsigned char tail[60];
};
struct Target0045f5a8_0045F52F { unsigned fn0045f5a8_0045F52F(); };
struct Indexed0045f5a8_48_unsigned { char prefix[48]; unsigned value[1]; };
struct Indexed0045f5a8_12_unsigned { char prefix[12]; unsigned value[1]; };
struct Indexed0045f5a8_32_unsigned { char prefix[32]; unsigned value[1]; };
struct Indexed0045f5a8_8_unsigned { char prefix[8]; unsigned value[1]; };
struct Indexed0045f5a8_16_unsigned { char prefix[16]; unsigned value[1]; };
struct Indexed0045f5a8_4_unsigned { char prefix[4]; unsigned value[1]; };
struct Block0045f5a8Size64 { unsigned char bytes[64]; };
extern "C" unsigned fn0045f5a8_004600B0(unsigned, unsigned);
struct RetailRecord0045f5a8 {
    unsigned operation0045f5a8Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0045f5a8::operation0045f5a8Result(unsigned arg1, unsigned arg2)
{
    Frame45f5a8 frame;
    ((Target0045f5a8_0045F52F*)((unsigned)&(frame.local64)))->fn0045f5a8_0045F52F();
    frame.local68 = 0;
    for (; (int)frame.local68 < (int)4; ++frame.local68) {
        frame.local72 = 0;
        for (; (int)frame.local72 < (int)4; ++frame.local72) {
            *(unsigned*)((unsigned char*)&(frame.local64) + ((unsigned)&(((unsigned*)((frame.local68 << 4)))[frame.local72])) * 1) = (((fn0045f5a8_004600B0(*(unsigned*)(((frame.local68 << 4)) + (((unsigned)this)) * 1 + 12), ((Indexed0045f5a8_48_unsigned*)(arg2))->value[frame.local72]) + fn0045f5a8_004600B0(*(unsigned*)(((frame.local68 << 4)) + (((unsigned)this)) * 1 + 8), ((Indexed0045f5a8_32_unsigned*)(arg2))->value[frame.local72])) + fn0045f5a8_004600B0(*(unsigned*)(((frame.local68 << 4)) + (((unsigned)this)) * 1 + 4), ((Indexed0045f5a8_16_unsigned*)(arg2))->value[frame.local72])) + fn0045f5a8_004600B0(*(unsigned*)((frame.local68 << 4) + (((unsigned)this)) * 1), ((unsigned*)(arg2))[frame.local72]));
        }
    }
    *(Block0045f5a8Size64*)(((unsigned)this)) = *(Block0045f5a8Size64*)((unsigned)&(frame.local64));
    *(Block0045f5a8Size64*)(arg1) = *(Block0045f5a8Size64*)(((unsigned)this));
    return (unsigned)(arg1);
}

#endif

#if RETAIL_ROUTINE == 0x46221a
static inline void finishInlineOperation() { return; }
struct Frame46221a {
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
struct Dispatch0046221aSlot8Args1 {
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
struct Field0046221a_8_unsigned { char prefix[8]; unsigned value; };
struct Field0046221a_4_unsigned { char prefix[4]; unsigned value; };
struct Field0046221a_148_unsigned { char prefix[148]; unsigned value; };
struct Field0046221a_28_unsigned { char prefix[28]; unsigned value; };
struct Field0046221a_24_unsigned { char prefix[24]; unsigned value; };
extern "C" unsigned fn0046221a_004242BB(unsigned);
struct RetailRecord0046221a {
    unsigned fn0046221a_00462EFC(unsigned);
    void operation0046221aVoid();
};
void RetailRecord0046221a::operation0046221aVoid()
{
    Frame46221a frame;
    frame.local4 = (((unsigned)this) + 362);
    frame.local8 = 0;
    for (; (int)frame.local8 < (int)36; ++frame.local8) {
        if ((short)(*(unsigned short*)(frame.local4)) != 0xffffffffu) {
            fn0046221a_00462EFC(frame.local4);
        }
        frame.local4 += 11;
    }
    if (((Field0046221a_8_unsigned*)(((unsigned)this)))->value != 0) {
        frame.local16 = ((Field0046221a_8_unsigned*)(((unsigned)this)))->value;
        frame.local12 = frame.local16;
        if (frame.local12 != 0) {
            ((Dispatch0046221aSlot8Args1*)(frame.local12))->invoke(1);
            finishInlineOperation();
        }
    }
    if (((Field0046221a_4_unsigned*)(((unsigned)this)))->value != 0) {
        frame.local44 = *(unsigned*)(((unsigned)this));
        frame.local48 = ((Field0046221a_4_unsigned*)(((unsigned)this)))->value;
        ((Field0046221a_148_unsigned*)(frame.local48))->value = frame.local44;
        finishInlineOperation();
        frame.local24 = ((Field0046221a_4_unsigned*)(((unsigned)this)))->value;
        frame.local20 = frame.local24;
        if (frame.local20 != 0) {
            ((Dispatch0046221aSlot8Args1*)(frame.local20))->invoke(1);
            finishInlineOperation();
        }
    }
    frame.local28 = ((Field0046221a_28_unsigned*)(((unsigned)this)))->value;
    frame.local36 = frame.local28;
    fn0046221a_004242BB(frame.local36);
    frame.local32 = ((Field0046221a_24_unsigned*)(((unsigned)this)))->value;
    frame.local40 = frame.local32;
    fn0046221a_004242BB(frame.local40);
}

#endif

#if RETAIL_ROUTINE == 0x462e53
struct Frame462e53 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct RetailRecord00462e53 {
    unsigned operation00462e53Result(unsigned arg1);
};
unsigned RetailRecord00462e53::operation00462e53Result(unsigned arg1)
{
    Frame462e53 frame;
    frame.local8 = 0;
    frame.local4 = (((unsigned)this) + 362);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)36; ++frame.local12) {
        if ((short)(*(unsigned short*)(frame.local4)) == arg1) {
            frame.local8 = frame.local4;
            break;
        }
        frame.local4 += 11;
    }
    return (unsigned)(frame.local8);
}

#endif

#if RETAIL_ROUTINE == 0x4703e4
struct Frame4703e4 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004703e4_1_unsignedshort { char prefix[1]; unsigned short value; };
struct Field004703e4_281_unsigned { char prefix[281]; unsigned value; };
struct RetailRecord004703e4 {
    unsigned fn004703e4_00470146(unsigned, unsigned);
    void operation004703e4Void();
};
void RetailRecord004703e4::operation004703e4Void()
{
    Frame4703e4 frame;
    frame.local8 = (((unsigned)this) + 4619);
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)256; ++frame.local12) {
        ((Field004703e4_1_unsignedshort*)(frame.local8))->value = (unsigned short)((((Field004703e4_1_unsignedshort*)(frame.local8))->value & 0xfffff0ffu));
        frame.local8 += 3;
    }
    frame.local4 = (((unsigned)this) + 1352);
    frame.local12 = 0;
    for (; (int)((Field004703e4_281_unsigned*)(((unsigned)this)))->value > (int)frame.local12; ++frame.local12) {
        frame.local16 = frame.local4;
        frame.local4 += 58;
        fn004703e4_00470146(frame.local16, frame.local12);
    }
}

#endif

#if RETAIL_ROUTINE == 0x4fd58f
struct Frame4fd58f {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004fd58f_11376_unsigned { char prefix[11376]; unsigned value; };
struct Indexed004fd58f_3200_unsigned { char prefix[3200]; unsigned value[1]; };
struct Field004fd58f_4_unsigned { char prefix[4]; unsigned value; };
struct Indexed004fd58f_3184_unsigned { char prefix[3184]; unsigned value[1]; };
struct RetailRecord004fd58f {
    unsigned operation004fd58fResult(unsigned arg1);
};
unsigned RetailRecord004fd58f::operation004fd58fResult(unsigned arg1)
{
    Frame4fd58f frame;
    frame.local8 = 0xffffffffu;
    frame.local12 = 0;
    for (; (int)((Field004fd58f_11376_unsigned*)(((unsigned)this)))->value > (int)frame.local12; ++frame.local12) {
        if (*(unsigned*)(((frame.local12 << 5)) + (((unsigned)this)) * 1 + 3200) == arg1) {
            frame.local8 = frame.local12;
            break;
        }
    }
    if (frame.local8 == 0xffffffffu) {
        ((Field004fd58f_4_unsigned*)(((unsigned)this)))->value = 0x80070057u;
        return (unsigned)(0xffffffffu);
    }
    frame.local4 = *(unsigned*)(((frame.local8 << 5)) + (((unsigned)this)) * 1 + 3184);
    return (unsigned)(frame.local4);
}

#endif
