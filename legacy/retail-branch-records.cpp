#pragma pack(1)
#if RETAIL_ROUTINE == 0x406fc2
struct Target00406fc2_004C1D99 { unsigned fn00406fc2_004C1D99(unsigned, unsigned); };
struct Field00406fc2_228_unsigned { char prefix[228]; unsigned value; };
struct Field00406fc2_144_unsigned { char prefix[144]; unsigned value; };
extern "C" unsigned global00406fc2_00533214;
struct RetailRecord00406fc2 {
    unsigned fn00406fc2_0040487E(unsigned, unsigned);
    unsigned fn00406fc2_00405FE8(unsigned);
    void operation00406fc2Void(unsigned arg1);
};
void RetailRecord00406fc2::operation00406fc2Void(unsigned arg1)
{
    if (arg1 == 2560) {
        --((Field00406fc2_228_unsigned*)(this))->value;
        if ((int)((Field00406fc2_228_unsigned*)(this))->value <= (int)0) {
            ((Target00406fc2_004C1D99*)(global00406fc2_00533214))->fn00406fc2_004C1D99(2560, (unsigned)this);
            if (((Field00406fc2_228_unsigned*)(this))->value == 0) {
                if (((Field00406fc2_144_unsigned*)(this))->value == 3) {
                    fn00406fc2_0040487E(1, 1);
                }
            }
            ((Field00406fc2_228_unsigned*)(this))->value = 0;
        }
    } else {
        if (arg1 == 2561) {
            --((Field00406fc2_228_unsigned*)(this))->value;
            if ((int)((Field00406fc2_228_unsigned*)(this))->value <= (int)0) {
                ((Target00406fc2_004C1D99*)(global00406fc2_00533214))->fn00406fc2_004C1D99(2561, (unsigned)this);
                if (((Field00406fc2_228_unsigned*)(this))->value == 0) {
                    if (((Field00406fc2_144_unsigned*)(this))->value == 7) {
                        fn00406fc2_00405FE8(1);
                    }
                }
                ((Field00406fc2_228_unsigned*)(this))->value = 0;
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4087f1
struct Field004087f1_144_unsigned { char prefix[144]; unsigned value; };
struct RetailRecord004087f1 {
    unsigned fn004087f1_0040487E(unsigned, unsigned);
    void operation004087f1Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004087f1::operation004087f1Void(unsigned arg1, unsigned arg2)
{
    if (((Field004087f1_144_unsigned*)(this))->value == 3) {
        fn004087f1_0040487E(1, 1);
        return;
    }
}

#endif

#if RETAIL_ROUTINE == 0x41468f
struct Target0041468f_004987BB { unsigned fn0041468f_004987BB(unsigned, unsigned); };
struct Target0041468f_004995BB { unsigned fn0041468f_004995BB(unsigned, unsigned, unsigned); };
struct Target0041468f_00498C5D { unsigned fn0041468f_00498C5D(unsigned); };
extern "C" unsigned global0041468f_00533210;
struct RetailRecord0041468f {
    unsigned operation0041468fResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0041468f::operation0041468fResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = ((Target0041468f_004987BB*)(global0041468f_00533210))->fn0041468f_004987BB(arg1, 0);
    if (local4 != 0) {
        ((Target0041468f_004995BB*)(global0041468f_00533210))->fn0041468f_004995BB(local4, arg2, ((unsigned)this + 16));
        ((Target0041468f_00498C5D*)(global0041468f_00533210))->fn0041468f_00498C5D(local4);
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x414a1c
struct Field00414a1c_46_unsigned { char prefix[46]; unsigned value; };
extern "C" unsigned fn00414a1c_0041EF99(unsigned, unsigned, unsigned);
struct RetailRecord00414a1c {
    unsigned operation00414a1cResult(unsigned arg1);
};
unsigned RetailRecord00414a1c::operation00414a1cResult(unsigned arg1)
{
    unsigned local4;
    local4 = fn00414a1c_0041EF99(((unsigned)this + 50), arg1, ((Field00414a1c_46_unsigned*)(this))->value);
    if (local4 == 0) {
        return (unsigned)(0xffffffffu);
    }
    return (unsigned)(((int)((local4 - ((unsigned)this + 50))) / 2));
}

#endif

#if RETAIL_ROUTINE == 0x416e6b
struct Target00416e6b_004CE0B3 { unsigned fn00416e6b_004CE0B3(unsigned); };
struct Target00416e6b_004CD701 { unsigned fn00416e6b_004CD701(); };
struct Field00416e6b_37_unsignedchar { char prefix[37]; unsigned char value; };
struct Field00416e6b_4605_unsignedchar { char prefix[4605]; unsigned char value; };
struct Field00416e6b_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global00416e6b_00533214;
struct RetailRecord00416e6b {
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
    virtual unsigned slot41();
    unsigned fn00416e6b_00430294();
    unsigned fn00416e6b_00433F0C(unsigned, unsigned, unsigned);
    void operation00416e6bVoid();
};
void RetailRecord00416e6b::operation00416e6bVoid()
{
    unsigned local4;
    fn00416e6b_00430294();
    local4 = ((unsigned)this + 2048);
    ((Field00416e6b_37_unsignedchar*)(local4))->value = (unsigned char)(((unsigned char)(((Field00416e6b_37_unsignedchar*)(local4))->value) | 64));
    if (((unsigned char)(((Field00416e6b_4605_unsignedchar*)(this))->value) & 1) == 0) {
        slot41();
        ((Target00416e6b_004CE0B3*)(((Field00416e6b_212_unsigned*)(global00416e6b_00533214))->value))->fn00416e6b_004CE0B3(1);
        fn00416e6b_00433F0C(96, 7, 1);
        ((Target00416e6b_004CD701*)(((Field00416e6b_212_unsigned*)(global00416e6b_00533214))->value))->fn00416e6b_004CD701();
        ((Field00416e6b_4605_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field00416e6b_4605_unsignedchar*)(this))->value) | 1));
    }
}

#endif

#if RETAIL_ROUTINE == 0x439814
struct Target00439814_004C1B2F { unsigned fn00439814_004C1B2F(unsigned); };
struct Target00439814_004C13A0 { unsigned fn00439814_004C13A0(unsigned); };
struct Target00439814_004C1717 { unsigned fn00439814_004C1717(); };
struct Field00439814_324_unsigned { char prefix[324]; unsigned value; };
struct Field00439814_276_unsigned { char prefix[276]; unsigned value; };
struct Field00439814_284_unsigned { char prefix[284]; unsigned value; };
struct Field00439814_280_unsigned { char prefix[280]; unsigned value; };
extern "C" unsigned global00439814_00533214;
extern "C" unsigned global00439814_00558AC4;
struct RetailRecord00439814 {
    unsigned fn00439814_00438AFE();
    unsigned fn00439814_00438954(unsigned);
    unsigned fn00439814_00438609();
    unsigned fn00439814_00438868(unsigned);
    void operation00439814Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00439814::operation00439814Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    fn00439814_00438AFE();
    if (((Field00439814_324_unsigned*)(this))->value != 0) {
        ((Target00439814_004C1B2F*)(global00439814_00533214))->fn00439814_004C1B2F(0);
        local4 = ((Target00439814_004C13A0*)(global00439814_00533214))->fn00439814_004C13A0((unsigned)this);
        fn00439814_00438954(local4);
        if (((Field00439814_276_unsigned*)(this))->value == 1) {
            ((Field00439814_284_unsigned*)(this))->value = 0;
        } else {
            ((Field00439814_284_unsigned*)(this))->value = ((int)((((Field00439814_280_unsigned*)(this))->value * global00439814_00558AC4)) / (int)((((Field00439814_276_unsigned*)(this))->value - 1)));
        }
        fn00439814_00438609();
        fn00439814_00438868(local4);
        ((Target00439814_004C1717*)(global00439814_00533214))->fn00439814_004C1717();
        ((Field00439814_324_unsigned*)(this))->value = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x443e02
struct Block00443e02Size20 { unsigned char bytes[20]; };
extern "C" unsigned global00443e02_0053322C;
struct RetailRecord00443e02 {
    void operation00443e02Void(unsigned arg1);
};
void RetailRecord00443e02::operation00443e02Void(unsigned arg1)
{
    if (arg1 == 0) {
        arg1 = ((unsigned)this + 65);
    }
    *(Block00443e02Size20*)(arg1) = *(Block00443e02Size20*)((global00443e02_0053322C + 428));
}

#endif

#if RETAIL_ROUTINE == 0x4442a9
extern "C" unsigned fn004442a9_00444382(unsigned, unsigned char, unsigned, unsigned);
struct RetailRecord004442a9 {
    void operation004442a9Void(unsigned arg1);
};
void RetailRecord004442a9::operation004442a9Void(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    block4442b5: ;
    if ((signed char)(*(unsigned char*)(arg1)) != 0xffffffffu) {
        local4 = (signed char)(*(unsigned char*)(arg1));
        ++arg1;
        local8 = arg1;
        ++arg1;
        fn004442a9_00444382(local4, (unsigned char)(*(unsigned char*)(local8)), ((unsigned)this + 2673), ((unsigned)this + 2801));
        goto block4442b5;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4445f1
struct Target004445f1_004ED3BD { unsigned fn004445f1_004ED3BD(unsigned); };
extern "C" unsigned global004445f1_005333A4;
struct RetailRecord004445f1 {
    unsigned operation004445f1Result();
};
unsigned RetailRecord004445f1::operation004445f1Result()
{
    return (unsigned)(((Target004445f1_004ED3BD*)(global004445f1_005333A4))->fn004445f1_004ED3BD(((unsigned)this + 5008)));
}

#endif


#if RETAIL_ROUTINE == 0x4660ac
struct Target004660ac_004987BB { unsigned fn004660ac_004987BB(unsigned, unsigned); };
struct Target004660ac_004995BB { unsigned fn004660ac_004995BB(unsigned, unsigned, unsigned); };
struct Target004660ac_00498C5D { unsigned fn004660ac_00498C5D(unsigned); };
extern "C" unsigned global004660ac_00533210;
struct RetailRecord004660ac {
    unsigned operation004660acResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004660ac::operation004660acResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = ((Target004660ac_004987BB*)(global004660ac_00533210))->fn004660ac_004987BB(arg1, 0);
    if (local4 == 0) {
        return (unsigned)(0);
    }
    ((Target004660ac_004995BB*)(global004660ac_00533210))->fn004660ac_004995BB(local4, arg2, (unsigned)this);
    ((Target004660ac_00498C5D*)(global004660ac_00533210))->fn004660ac_00498C5D(local4);
    return (unsigned)(1);
}

#endif

#if RETAIL_ROUTINE == 0x46c62c
struct Target0046c62c_004C1CDD { unsigned fn0046c62c_004C1CDD(unsigned, unsigned); };
struct Target0046c62c_00420FB0 { unsigned fn0046c62c_00420FB0(unsigned, unsigned); };
struct Target0046c62c_004C1D6B { unsigned fn0046c62c_004C1D6B(unsigned, unsigned); };
extern "C" unsigned global0046c62c_00533214;
extern "C" unsigned global0046c62c_00533218;
extern "C" unsigned fn0046c62c_0040D890();
struct RetailRecord0046c62c {
    unsigned fn0046c62c_004BE596(unsigned);
    void operation0046c62cVoid(unsigned arg1);
};
void RetailRecord0046c62c::operation0046c62cVoid(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        ((Target0046c62c_004C1CDD*)(global0046c62c_00533214))->fn0046c62c_004C1CDD(0, 0xffffffffu);
        ((Target0046c62c_00420FB0*)(global0046c62c_00533218))->fn0046c62c_00420FB0((unsigned)this, 743);
        ((Target0046c62c_004C1D6B*)(global0046c62c_00533214))->fn0046c62c_004C1D6B(0, 0xffffffffu);
        break;
        case 115: 
        ((Target0046c62c_004C1CDD*)(global0046c62c_00533214))->fn0046c62c_004C1CDD(0, 0xffffffffu);
        fn0046c62c_0040D890();
        ((Target0046c62c_004C1D6B*)(global0046c62c_00533214))->fn0046c62c_004C1D6B(0, 0xffffffffu);
        break;
        default: 
        block46c6a2: ;
        fn0046c62c_004BE596(arg1);
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x46fa4e
struct Field0046fa4e_6655_unsigned { char prefix[6655]; unsigned value; };
struct Field0046fa4e_6659_unsigned { char prefix[6659]; unsigned value; };
struct RetailRecord0046fa4e {
    unsigned fn0046fa4e_0046F7D7(unsigned, unsigned, unsigned);
    void operation0046fa4eVoid(unsigned arg1);
};
void RetailRecord0046fa4e::operation0046fa4eVoid(unsigned arg1)
{
    if (((Field0046fa4e_6655_unsigned*)(this))->value != 100) {
        fn0046fa4e_0046F7D7(arg1, ((unsigned)this + 5403), ((Field0046fa4e_6655_unsigned*)(this))->value);
    }
    if (((Field0046fa4e_6659_unsigned*)(this))->value != 100) {
        fn0046fa4e_0046F7D7(arg1, ((unsigned)this + 5803), ((Field0046fa4e_6659_unsigned*)(this))->value);
    }
}

#endif

#if RETAIL_ROUTINE == 0x470b53
struct Field00470b53_6671_unsigned { char prefix[6671]; unsigned value; };
struct Field00470b53_6679_unsigned { char prefix[6679]; unsigned value; };
struct Field00470b53_6651_unsigned { char prefix[6651]; unsigned value; };
struct Field00470b53_6623_unsigned { char prefix[6623]; unsigned value; };
struct Field00470b53_6603_unsigned { char prefix[6603]; unsigned value; };
struct Field00470b53_6607_unsigned { char prefix[6607]; unsigned value; };
struct Field00470b53_6611_unsigned { char prefix[6611]; unsigned value; };
struct Field00470b53_6615_unsigned { char prefix[6615]; unsigned value; };
struct Field00470b53_6627_unsignedshort { char prefix[6627]; unsigned short value; };
struct Field00470b53_6629_unsigned { char prefix[6629]; unsigned value; };
struct Field00470b53_6633_unsignedshort { char prefix[6633]; unsigned short value; };
struct Field00470b53_6635_unsigned { char prefix[6635]; unsigned value; };
struct Field00470b53_6639_unsignedshort { char prefix[6639]; unsigned short value; };
struct Field00470b53_6641_unsigned { char prefix[6641]; unsigned value; };
struct Field00470b53_6645_unsignedshort { char prefix[6645]; unsigned short value; };
struct Field00470b53_6647_unsigned { char prefix[6647]; unsigned value; };
struct Field00470b53_6655_unsigned { char prefix[6655]; unsigned value; };
struct Field00470b53_6659_unsigned { char prefix[6659]; unsigned value; };
struct RetailRecord00470b53 {
    unsigned fn00470b53_00471191(unsigned, unsigned);
    unsigned operation00470b53Result();
};
unsigned RetailRecord00470b53::operation00470b53Result()
{
    unsigned local4;
    if (((Field00470b53_6671_unsigned*)(this))->value != 0) {
        return (unsigned)(0);
    }
    ((Field00470b53_6679_unsigned*)(this))->value = 0;
    local4 = 15;
    ((Field00470b53_6651_unsigned*)(this))->value = ((unsigned)this + 6655);
    ((Field00470b53_6623_unsigned*)(this))->value = ((unsigned)this + 5403);
    ((Field00470b53_6603_unsigned*)(this))->value = ((unsigned)this + 4808);
    ((Field00470b53_6607_unsigned*)(this))->value = ((unsigned)this + 4952);
    ((Field00470b53_6611_unsigned*)(this))->value = ((unsigned)this + 5096);
    ((Field00470b53_6615_unsigned*)(this))->value = ((unsigned)this + 5240);
    ((Field00470b53_6627_unsignedshort*)(this))->value = 2056;
    ((Field00470b53_6629_unsigned*)(this))->value = 1;
    ((Field00470b53_6633_unsignedshort*)(this))->value = 257;
    ((Field00470b53_6635_unsigned*)(this))->value = 0xfffffff0u;
    ((Field00470b53_6639_unsignedshort*)(this))->value = 514;
    ((Field00470b53_6641_unsigned*)(this))->value = 16;
    ((Field00470b53_6645_unsignedshort*)(this))->value = 1028;
    ((Field00470b53_6647_unsigned*)(this))->value = 0xffffffffu;
    *(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) = 100;
    fn00470b53_00471191(0, 3);
    if (*(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) != local4) {
        fn00470b53_00471191(0, 6);
    }
    if (*(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) != local4) {
        fn00470b53_00471191(0, 9);
    }
    if (*(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) != local4) {
        fn00470b53_00471191(0, 12);
    }
    if (((Field00470b53_6655_unsigned*)(this))->value != 100) {
        ++((Field00470b53_6679_unsigned*)(this))->value;
    }
    ((Field00470b53_6651_unsigned*)(this))->value = ((unsigned)this + 6659);
    ((Field00470b53_6623_unsigned*)(this))->value = ((unsigned)this + 5803);
    ((Field00470b53_6603_unsigned*)(this))->value = ((unsigned)this + 5348);
    ((Field00470b53_6607_unsigned*)(this))->value = ((unsigned)this + 5357);
    ((Field00470b53_6611_unsigned*)(this))->value = ((unsigned)this + 5366);
    ((Field00470b53_6615_unsigned*)(this))->value = ((unsigned)this + 5375);
    ((Field00470b53_6627_unsignedshort*)(this))->value = 514;
    ((Field00470b53_6629_unsigned*)(this))->value = 16;
    ((Field00470b53_6633_unsignedshort*)(this))->value = 1028;
    ((Field00470b53_6635_unsigned*)(this))->value = 0xffffffffu;
    ((Field00470b53_6639_unsignedshort*)(this))->value = 2056;
    ((Field00470b53_6641_unsigned*)(this))->value = 1;
    ((Field00470b53_6645_unsignedshort*)(this))->value = 257;
    ((Field00470b53_6647_unsigned*)(this))->value = 0xfffffff0u;
    *(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) = 100;
    fn00470b53_00471191(3, 0);
    if (*(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) != local4) {
        fn00470b53_00471191(6, 0);
    }
    if (*(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) != local4) {
        fn00470b53_00471191(9, 0);
    }
    if (*(unsigned*)(((Field00470b53_6651_unsigned*)(this))->value) != local4) {
        fn00470b53_00471191(12, 0);
    }
    if (((Field00470b53_6659_unsigned*)(this))->value != 100) {
        ++((Field00470b53_6679_unsigned*)(this))->value;
    }
    if (((Field00470b53_6679_unsigned*)(this))->value == 2) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x474ebd
struct Target00474ebd_004CE0B3 { unsigned fn00474ebd_004CE0B3(unsigned); };
struct Target00474ebd_004CD701 { unsigned fn00474ebd_004CD701(); };
struct Target00474ebd_004C1AF9 { unsigned fn00474ebd_004C1AF9(unsigned, unsigned); };
struct Field00474ebd_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global00474ebd_00533214;
struct RetailRecord00474ebd {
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
    virtual unsigned slot41();
    virtual void slot42();
    virtual unsigned slot43();
    unsigned fn00474ebd_0043EFC4();
    unsigned operation00474ebdResult();
};
unsigned RetailRecord00474ebd::operation00474ebdResult()
{
    fn00474ebd_0043EFC4();
    ((Target00474ebd_004CE0B3*)(((Field00474ebd_212_unsigned*)(global00474ebd_00533214))->value))->fn00474ebd_004CE0B3(1);
    slot41();
    ((Target00474ebd_004CD701*)(((Field00474ebd_212_unsigned*)(global00474ebd_00533214))->value))->fn00474ebd_004CD701();
    ((Target00474ebd_004C1AF9*)(global00474ebd_00533214))->fn00474ebd_004C1AF9((unsigned)this, 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x47a822
struct Target0047a822_004C1C81 { unsigned fn0047a822_004C1C81(unsigned, unsigned); };
struct Field0047a822_136_unsignedchar { char prefix[136]; unsigned char value; };
extern "C" unsigned global0047a822_00533214;
struct RetailRecord0047a822 {
    void operation0047a822Void();
};
void RetailRecord0047a822::operation0047a822Void()
{
    if (((unsigned char)(((Field0047a822_136_unsignedchar*)(this))->value) & 1) != 0) {
        ((Field0047a822_136_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field0047a822_136_unsignedchar*)(this))->value) & 254));
        ((Target0047a822_004C1C81*)(global0047a822_00533214))->fn0047a822_004C1C81((unsigned)this, 0);
    }
}

#endif

#if RETAIL_ROUTINE == 0x47a874
struct Dispatch0047a874Slot6Args2 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field0047a874_136_unsignedchar { char prefix[136]; unsigned char value; };
struct Field0047a874_132_unsigned { char prefix[132]; unsigned value; };
struct Field0047a874_144_unsigned { char prefix[144]; unsigned value; };
struct RetailRecord0047a874 {
    void operation0047a874Void(unsigned arg1);
};
void RetailRecord0047a874::operation0047a874Void(unsigned arg1)
{
    if (((unsigned char)(((Field0047a874_136_unsignedchar*)(this))->value) & 2) != 0) {
        return;
    }
    if (((unsigned char)(((Field0047a874_136_unsignedchar*)(this))->value) & 1) != 0) {
        if (((Field0047a874_132_unsigned*)(this))->value != 0) {
            --((Field0047a874_132_unsigned*)(this))->value;
            ((Dispatch0047a874Slot6Args2*)(((Field0047a874_144_unsigned*)(this))->value))->invoke((unsigned)this, 0);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x47a8ef
struct Target0047a8ef_004C1D0B { unsigned fn0047a8ef_004C1D0B(unsigned, unsigned, unsigned); };
struct Field0047a8ef_136_unsignedchar { char prefix[136]; unsigned char value; };
extern "C" unsigned global0047a8ef_00533214;
struct RetailRecord0047a8ef {
    void operation0047a8efVoid();
};
void RetailRecord0047a8ef::operation0047a8efVoid()
{
    if (((unsigned char)(((Field0047a8ef_136_unsignedchar*)(this))->value) & 1) == 0) {
        ((Field0047a8ef_136_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field0047a8ef_136_unsignedchar*)(this))->value) | 1));
        ((Target0047a8ef_004C1D0B*)(global0047a8ef_00533214))->fn0047a8ef_004C1D0B((unsigned)this, 0, 1000);
    }
}

#endif

#if RETAIL_ROUTINE == 0x47d17b
struct Target0047d17b_004C1D99 { unsigned fn0047d17b_004C1D99(unsigned, unsigned); };
extern "C" unsigned global0047d17b_00533214;
struct RetailRecord0047d17b {
    unsigned fn0047d17b_004BC080(unsigned);
    unsigned operation0047d17bResult();
};
unsigned RetailRecord0047d17b::operation0047d17bResult()
{
    ((Target0047d17b_004C1D99*)(global0047d17b_00533214))->fn0047d17b_004C1D99(31, (unsigned)this);
    return (unsigned)(fn0047d17b_004BC080(0xffffffffu));
}

#endif

#if RETAIL_ROUTINE == 0x4896a9
struct Target004896a9_004BAEDB { unsigned fn004896a9_004BAEDB(); };
struct Target004896a9_004C1AF9 { unsigned fn004896a9_004C1AF9(unsigned, unsigned); };
struct Field004896a9_445_unsigned { char prefix[445]; unsigned value; };
extern "C" unsigned global004896a9_00533214;
struct RetailRecord004896a9 {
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
    unsigned fn004896a9_0043EFC4();
    unsigned operation004896a9Result();
};
unsigned RetailRecord004896a9::operation004896a9Result()
{
    fn004896a9_0043EFC4();
    ((Target004896a9_004BAEDB*)(((Field004896a9_445_unsigned*)(this))->value))->fn004896a9_004BAEDB();
    ((Target004896a9_004C1AF9*)(global004896a9_00533214))->fn004896a9_004C1AF9((unsigned)this, 1);
    return (unsigned)(slot43());
}

#endif

#if RETAIL_ROUTINE == 0x48bade
extern "C" unsigned char data0048bade_533244[];
extern "C" unsigned char data0048bade_534f14[];
struct Target0048bade_004987BB { unsigned fn0048bade_004987BB(unsigned, unsigned); };
struct Target0048bade_00498F59 { unsigned fn0048bade_00498F59(unsigned, unsigned, unsigned); };
struct Target0048bade_00424A78 { unsigned fn0048bade_00424A78(unsigned); };
struct Target0048bade_00498C5D { unsigned fn0048bade_00498C5D(unsigned); };
struct Field0048bade_8206_unsignedchar { char prefix[8206]; unsigned char value; };
struct Field0048bade_346_unsigned { char prefix[346]; unsigned value; };
struct Field0048bade_7077_unsignedchar { char prefix[7077]; unsigned char value; };
extern "C" unsigned global0048bade_00533210;
extern "C" unsigned global0048bade_005300B8;
extern "C" unsigned fn0048bade_0050FF70(unsigned);
struct RetailRecord0048bade {
    unsigned operation0048badeResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0048bade::operation0048badeResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    if (((unsigned char)(*(unsigned char*)&arg3) & 1) != 0) {
        if (fn0048bade_0050FF70((unsigned)data0048bade_533244) != 0) {
            return (unsigned)(0xffffffffu);
        }
    }
    local8 = 0xffffffffu;
    ((Field0048bade_8206_unsignedchar*)(this))->value = 0;
    local4 = ((Target0048bade_004987BB*)(global0048bade_00533210))->fn0048bade_004987BB(arg1, 0);
    if (local4 != 0) {
        if (((Field0048bade_346_unsigned*)(local4))->value == 8192) {
            ((Target0048bade_00498F59*)(global0048bade_00533210))->fn0048bade_00498F59(local4, arg2, 256);
            switch (*(unsigned char*)(arg2)) {
                case 0: 
                if (global0048bade_005300B8 != 0) {
                    ((Target0048bade_00424A78*)(global0048bade_005300B8))->fn0048bade_00424A78(((unsigned)this + 4347));
                    if (((Field0048bade_7077_unsignedchar*)(this))->value != 0) {
                        ((Target0048bade_00424A78*)(global0048bade_005300B8))->fn0048bade_00424A78(((unsigned)this + 4741));
                    }
                    *(unsigned char*)(arg2) = 1;
                }
                case 1: 
                if (((unsigned char)(*(unsigned char*)&arg3) & 2) != 0) {
                    if (((Target0048bade_00498F59*)(global0048bade_00533210))->fn0048bade_00498F59(local4, ((unsigned)this + 256), 7936) == 7936) {
                        local8 = 0;
                    }
                } else {
                    local8 = 0;
                }
                break;
                default: 
                block48bc1a: ;
                ((Field0048bade_8206_unsignedchar*)(this))->value = 1;
            }
        }
        ((Target0048bade_00498C5D*)(global0048bade_00533210))->fn0048bade_00498C5D(local4);
    }
    if (((unsigned char)(*(unsigned char*)&arg3) & 1) != 0) {
        fn0048bade_0050FF70((unsigned)data0048bade_534f14);
    }
    return (unsigned)(local8);
}

#endif

#if RETAIL_ROUTINE == 0x49081d
struct Target0049081d_004EB994 { unsigned fn0049081d_004EB994(); };
struct Target0049081d_004C1C81 { unsigned fn0049081d_004C1C81(unsigned, unsigned); };
struct Target0049081d_004A1A6C { unsigned fn0049081d_004A1A6C(unsigned, unsigned, unsigned); };
struct Target0049081d_004CD701 { unsigned fn0049081d_004CD701(); };
struct Target0049081d_004C1D0B { unsigned fn0049081d_004C1D0B(unsigned, unsigned, unsigned); };
struct Field0049081d_257_unsigned { char prefix[257]; unsigned value; };
struct Field0049081d_261_unsigned { char prefix[261]; unsigned value; };
struct Field0049081d_506_unsignedchar { char prefix[506]; unsigned char value; };
struct Field0049081d_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global0049081d_005333A8;
extern "C" unsigned global0049081d_00533214;
struct RetailRecord0049081d {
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
    virtual unsigned slot45();
    unsigned fn0049081d_0048D213(unsigned);
    unsigned fn0049081d_0048D55B(unsigned);
    unsigned operation0049081dResult();
};
unsigned RetailRecord0049081d::operation0049081dResult()
{
    ((Target0049081d_004EB994*)(global0049081d_005333A8))->fn0049081d_004EB994();
    ((Target0049081d_004C1C81*)(global0049081d_00533214))->fn0049081d_004C1C81((unsigned)this, 0);
    ((Target0049081d_004A1A6C*)(((Field0049081d_261_unsigned*)(this))->value))->fn0049081d_004A1A6C(0, 0, ((Field0049081d_257_unsigned*)(this))->value);
    ((Field0049081d_506_unsignedchar*)(this))->value = 0;
    fn0049081d_0048D213(1);
    fn0049081d_0048D55B(1);
    slot45();
    ((Target0049081d_004CD701*)(((Field0049081d_212_unsigned*)(global0049081d_00533214))->value))->fn0049081d_004CD701();
    return (unsigned)(((Target0049081d_004C1D0B*)(global0049081d_00533214))->fn0049081d_004C1D0B((unsigned)this, 1, 50));
}

#endif

#if RETAIL_ROUTINE == 0x49322d
extern "C" unsigned fn0049322d_0050F420(unsigned, unsigned);
struct RetailRecord0049322d {
    unsigned operation0049322dResult();
};
unsigned RetailRecord0049322d::operation0049322dResult()
{
    if (fn0049322d_0050F420(((unsigned)this + 1247), ((unsigned)this + 1353)) == 0) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4e9f76
struct Indexed004e9f76_1_unsignedchar { char prefix[1]; unsigned char value[1]; };
struct Indexed004e9f76_2_unsignedchar { char prefix[2]; unsigned char value[1]; };
extern "C" unsigned fn004e9f76_004E9AF0();
extern "C" void operation004e9f76Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = 0;
    for (; (int)local4 < (int)arg1; ++local4) {
        *(unsigned char*)((local4 * 3) + (arg2) * 1) = (unsigned char)(fn004e9f76_004E9AF0());
        ((Indexed004e9f76_1_unsignedchar*)((local4 * 3)))->value[arg2] = (unsigned char)(fn004e9f76_004E9AF0());
        ((Indexed004e9f76_2_unsignedchar*)((local4 * 3)))->value[arg2] = (unsigned char)(fn004e9f76_004E9AF0());
    }
}

#endif

#if RETAIL_ROUTINE == 0x503370
extern "C" unsigned char data00503370_554640[];
extern "C" unsigned char data00503370_554644[];
extern "C" unsigned fn00503370_0050F340(unsigned, unsigned);
extern "C" unsigned fn00503370_005112D0(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn00503370_0050F0C0(unsigned);
struct RetailRecord00503370 {
    void operation00503370Void();
};
void RetailRecord00503370::operation00503370Void()
{
    unsigned local4;
    local4 = fn00503370_0050F340((unsigned)data00503370_554644, (unsigned)data00503370_554640);
    if (local4 != 0) {
        fn00503370_005112D0(((unsigned)this + 32), 64, 1, local4);
        fn00503370_005112D0(((unsigned)this + 96), 64, 1, local4);
        fn00503370_005112D0(((unsigned)this + 160), 64, 1, local4);
        fn00503370_005112D0(((unsigned)this + 736), 16, 5, local4);
        fn00503370_005112D0(((unsigned)this + 816), 16, 5, local4);
        fn00503370_0050F0C0(local4);
    }
}

#endif

#if RETAIL_ROUTINE == 0x50342a
extern "C" unsigned char data0050342a_554650[];
extern "C" unsigned char data0050342a_554654[];
extern "C" unsigned fn0050342a_0050F340(unsigned, unsigned);
extern "C" unsigned fn0050342a_00510F30(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn0050342a_0050F0C0(unsigned);
struct RetailRecord0050342a {
    unsigned fn0050342a_00503CD1();
    void operation0050342aVoid();
};
void RetailRecord0050342a::operation0050342aVoid()
{
    unsigned local4;
    local4 = fn0050342a_0050F340((unsigned)data0050342a_554654, (unsigned)data0050342a_554650);
    if (local4 != 0) {
        fn0050342a_00510F30(((unsigned)this + 32), 64, 1, local4);
        fn0050342a_00510F30(((unsigned)this + 96), 64, 1, local4);
        fn0050342a_00510F30(((unsigned)this + 160), 64, 1, local4);
        fn0050342a_00510F30(((unsigned)this + 736), 16, 5, local4);
        fn0050342a_00510F30(((unsigned)this + 816), 16, 5, local4);
        fn0050342a_0050F0C0(local4);
        fn0050342a_00503CD1();
    }
}

#endif

#if RETAIL_ROUTINE == 0x509341
extern "C" unsigned char data00509341_5546bc[];
struct Field00509341_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned fn00509341_00509267(unsigned, unsigned, unsigned, unsigned);
struct RetailRecord00509341 {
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
    virtual unsigned slot14(unsigned);
    unsigned operation00509341Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00509341::operation00509341Result(unsigned arg1, unsigned arg2)
{
    ((Field00509341_4_unsigned*)(this))->value = arg1;
    return (unsigned)(fn00509341_00509267((unsigned)this, (unsigned)data00509341_5546bc, arg2, slot14(arg1)));
}

#endif

#if RETAIL_ROUTINE == 0x407210
static inline void finishInlineOperation() { return; }
struct Frame407210 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00407210_004C13A0 { unsigned fn00407210_004C13A0(unsigned); };
struct Target00407210_004A1A6C { unsigned fn00407210_004A1A6C(unsigned, unsigned, unsigned); };
struct Target00407210_004C1717 { unsigned fn00407210_004C1717(); };
struct Dispatch00407210Slot8Args1 {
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
struct Target00407210_004C1D99 { unsigned fn00407210_004C1D99(unsigned, unsigned); };
struct Field00407210_144_unsigned { char prefix[144]; unsigned value; };
struct Field00407210_148_unsigned { char prefix[148]; unsigned value; };
struct Field00407210_164_unsigned { char prefix[164]; unsigned value; };
struct Field00407210_160_unsigned { char prefix[160]; unsigned value; };
struct Field00407210_172_unsigned { char prefix[172]; unsigned value; };
struct Field00407210_168_unsigned { char prefix[168]; unsigned value; };
struct Field00407210_16_unsigned { char prefix[16]; unsigned value; };
struct Field00407210_212_unsigned { char prefix[212]; unsigned value; };
struct Field00407210_208_unsigned { char prefix[208]; unsigned value; };
struct Field00407210_12_unsigned { char prefix[12]; unsigned value; };
struct Field00407210_228_unsigned { char prefix[228]; unsigned value; };
extern "C" unsigned global00407210_00533214;
extern "C" unsigned fn00407210_0047F002(unsigned);
struct RetailRecord00407210 {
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
    void operation00407210Void(unsigned arg1);
};
void RetailRecord00407210::operation00407210Void(unsigned arg1)
{
    Frame407210 frame;
    if (((Field00407210_144_unsigned*)(this))->value == 3) {
        finishInlineOperation();
        if (((Field00407210_148_unsigned*)(this))->value != 0) {
            ((Field00407210_144_unsigned*)(this))->value = 9;
            finishInlineOperation();
        } else {
            finishInlineOperation();
            finishInlineOperation();
            slot47(((Field00407210_160_unsigned*)(this))->value, ((Field00407210_164_unsigned*)(this))->value);
            finishInlineOperation();
            finishInlineOperation();
            slot48(((Field00407210_168_unsigned*)(this))->value, ((Field00407210_172_unsigned*)(this))->value, 1);
            ((Field00407210_144_unsigned*)(this))->value = 2;
            finishInlineOperation();
            if (arg1 != 0) {
                if (((Field00407210_16_unsigned*)(this))->value != 0) {
                    frame.local4 = ((Target00407210_004C13A0*)(global00407210_00533214))->fn00407210_004C13A0((unsigned)this);
                    fn00407210_0047F002(frame.local4);
                    finishInlineOperation();
                    finishInlineOperation();
                    ((Target00407210_004A1A6C*)(frame.local4))->fn00407210_004A1A6C(((Field00407210_208_unsigned*)(this))->value, ((Field00407210_212_unsigned*)(this))->value, ((Field00407210_16_unsigned*)(this))->value);
                    ((Target00407210_004C1717*)(global00407210_00533214))->fn00407210_004C1717();
                    frame.local12 = ((Field00407210_16_unsigned*)(this))->value;
                    frame.local8 = frame.local12;
                    if (frame.local8 != 0) {
                        ((Dispatch00407210Slot8Args1*)(frame.local8))->invoke(1);
                        finishInlineOperation();
                    }
                    ((Field00407210_16_unsigned*)(this))->value = 0;
                }
                ((Field00407210_12_unsigned*)(this))->value = 0;
            }
        }
        ((Field00407210_228_unsigned*)(this))->value = 0;
        ((Target00407210_004C1D99*)(global00407210_00533214))->fn00407210_004C1D99(2560, (unsigned)this);
    }
}

#endif

#if RETAIL_ROUTINE == 0x40739d
static inline void finishInlineOperation() { return; }
struct Target0040739d_004C1DC7 { unsigned fn0040739d_004C1DC7(unsigned, unsigned, unsigned); };
struct Field0040739d_144_unsigned { char prefix[144]; unsigned value; };
struct Field0040739d_228_unsigned { char prefix[228]; unsigned value; };
extern "C" unsigned global0040739d_00533214;
struct RetailRecord0040739d {
    void operation0040739dVoid();
};
void RetailRecord0040739d::operation0040739dVoid()
{
    if (((Field0040739d_144_unsigned*)(this))->value != 7) {
        ((Field0040739d_144_unsigned*)(this))->value = 7;
        finishInlineOperation();
        ((Field0040739d_228_unsigned*)(this))->value = 2;
        ((Target0040739d_004C1DC7*)(global0040739d_00533214))->fn0040739d_004C1DC7(100, 2561, (unsigned)this);
    }
}

#endif

#if RETAIL_ROUTINE == 0x4073f8
static inline void finishInlineOperation() { return; }
struct Target004073f8_004C1D99 { unsigned fn004073f8_004C1D99(unsigned, unsigned); };
struct Field004073f8_144_unsigned { char prefix[144]; unsigned value; };
struct Field004073f8_228_unsigned { char prefix[228]; unsigned value; };
extern "C" unsigned global004073f8_00533214;
struct RetailRecord004073f8 {
    void operation004073f8Void();
};
void RetailRecord004073f8::operation004073f8Void()
{
    if (((Field004073f8_144_unsigned*)(this))->value == 7) {
        ((Field004073f8_144_unsigned*)(this))->value = 5;
        finishInlineOperation();
        ((Field004073f8_228_unsigned*)(this))->value = 0;
        ((Target004073f8_004C1D99*)(global004073f8_00533214))->fn004073f8_004C1D99(2561, (unsigned)this);
    }
}

#endif

#if RETAIL_ROUTINE == 0x412c51
struct Frame412c51 {
    unsigned local32;
    unsigned local28;
    unsigned char unused8[16];
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data00412c51_52f7a0[];
extern "C" unsigned char data00412c51_52f7ac[];
struct Target00412c51_004987BB { unsigned fn00412c51_004987BB(unsigned, unsigned); };
struct Target00412c51_004995BB { unsigned fn00412c51_004995BB(unsigned, unsigned, unsigned); };
struct Target00412c51_00498C5D { unsigned fn00412c51_00498C5D(unsigned); };
struct Indexed00412c51_1247_unsigned { char prefix[1247]; unsigned value[1]; };
extern "C" unsigned global00412c51_00533210;
extern "C" unsigned fn00412c51_00424296(unsigned);
extern "C" unsigned fn00412c51_0050E460(unsigned, unsigned, unsigned);
struct RetailRecord00412c51 {
    void operation00412c51Void();
};
void RetailRecord00412c51::operation00412c51Void()
{
    Frame412c51 frame;
    frame.local4 = ((Target00412c51_004987BB*)(global00412c51_00533210))->fn00412c51_004987BB((unsigned)data00412c51_52f7a0, 0);
    frame.local32 = 0;
    for (; (int)frame.local32 < (int)3; ++frame.local32) {
        if (((Indexed00412c51_1247_unsigned*)(this))->value[frame.local32] == 0) {
            ((Indexed00412c51_1247_unsigned*)(this))->value[frame.local32] = fn00412c51_00424296(115204);
        }
        frame.local8 = ((Indexed00412c51_1247_unsigned*)(this))->value[frame.local32];
        fn00412c51_0050E460((unsigned)&(frame.local28), (unsigned)data00412c51_52f7ac, (frame.local32 + 1));
        ((Target00412c51_004995BB*)(global00412c51_00533210))->fn00412c51_004995BB(frame.local4, (unsigned)&(frame.local28), (unsigned)&(frame.local8));
    }
    ((Target00412c51_00498C5D*)(global00412c51_00533210))->fn00412c51_00498C5D(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x417125
static inline void finishInlineOperation() { return; }
struct Frame417125 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00417125_1348_unsigned { char prefix[1348]; unsigned value; };
struct Field00417125_12_unsigned { char prefix[12]; unsigned value; };
struct Field00417125_8_unsigned { char prefix[8]; unsigned value; };
struct Field00417125_20_unsigned { char prefix[20]; unsigned value; };
struct Field00417125_4252_unsigned { char prefix[4252]; unsigned value; };
extern "C" unsigned fn00417125_0050E4D0(unsigned, unsigned, unsigned);
extern "C" unsigned fn00417125_00401730(unsigned);
struct RetailRecord00417125 {
    unsigned fn00417125_0043208F(unsigned, unsigned);
    unsigned fn00417125_00416F0E(unsigned);
    unsigned fn00417125_00416AAC(unsigned, unsigned, unsigned);
    unsigned fn00417125_00416DE8(unsigned, unsigned, unsigned);
    unsigned fn00417125_00417270(unsigned, unsigned);
    unsigned fn00417125_004342E6(unsigned);
    unsigned fn00417125_004312A5(unsigned);
    unsigned fn00417125_0043300A(unsigned);
    void operation00417125Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00417125::operation00417125Void(unsigned arg1, unsigned arg2)
{
    Frame417125 frame;
    frame.local20 = ((Field00417125_1348_unsigned*)(this))->value;
    fn00417125_0043208F(arg1, arg2);
    if (frame.local20 != 0) {
        fn00417125_00416F0E(0);
        if (fn00417125_0050E4D0(((unsigned)this + 4619), *(unsigned*)(frame.local20), 40) != 0) {
            finishInlineOperation();
            frame.local8 = ((int)((((Field00417125_12_unsigned*)(frame.local20))->value - 110)) / (int)(60));
            finishInlineOperation();
            frame.local12 = ((int)((((Field00417125_8_unsigned*)(frame.local20))->value - 110)) / (int)(60));
            finishInlineOperation();
            if ((fn00417125_00401730((((Field00417125_20_unsigned*)(frame.local20))->value - ((Field00417125_12_unsigned*)(frame.local20))->value)) + 1) == 60) {
                frame.local16 = fn00417125_00416AAC(frame.local20, frame.local8, frame.local12);
            } else {
                frame.local16 = fn00417125_00416DE8(frame.local20, frame.local8, frame.local12);
            }
            if (frame.local16 == 0) {
                fn00417125_00417270(frame.local20, 0);
            }
        }
    }
    frame.local4 = ((unsigned)this + 2048);
    if (((Field00417125_4252_unsigned*)(this))->value != frame.local4) {
        fn00417125_004342E6(frame.local4);
        fn00417125_004312A5(frame.local4);
        fn00417125_0043300A(frame.local4);
    }
}

#endif

#if RETAIL_ROUTINE == 0x41eb2a
static inline void finishInlineOperation() { return; }
struct Target0041eb2a_00420FB0 { unsigned fn0041eb2a_00420FB0(unsigned, unsigned); };
extern "C" unsigned char global0041eb2a_0055B81D;
extern "C" unsigned global0041eb2a_00533218;
struct RetailRecord0041eb2a {
    void operation0041eb2aVoid();
};
void RetailRecord0041eb2a::operation0041eb2aVoid()
{
    finishInlineOperation();
    if (global0041eb2a_0055B81D == 0) {
        ((Target0041eb2a_00420FB0*)(global0041eb2a_00533218))->fn0041eb2a_00420FB0((unsigned)this, 30);
    } else {
        ((Target0041eb2a_00420FB0*)(global0041eb2a_00533218))->fn0041eb2a_00420FB0((unsigned)this, 150);
    }
}

#endif

#if RETAIL_ROUTINE == 0x41f270
static inline void finishInlineOperation() { return; }
struct Frame41f270 {
    unsigned local100;
    unsigned local96;
    unsigned local92;
    unsigned local88;
    unsigned local84;
    unsigned local80;
    unsigned char tail[76];
};
struct Dispatch0041f270Slot51Args0 {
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
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual unsigned invoke();
};
struct Dispatch0041f270Slot50Args2 {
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
    virtual void reserved48();
    virtual void reserved49();
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field0041f270_28_unsigned { char prefix[28]; unsigned value; };
struct Field0041f270_12_unsigned { char prefix[12]; unsigned value; };
struct Field0041f270_32_unsigned { char prefix[32]; unsigned value; };
struct Field0041f270_24_unsigned { char prefix[24]; unsigned value; };
struct Field0041f270_8_unsigned { char prefix[8]; unsigned value; };
struct Field0041f270_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0041f270_00533214;
extern "C" unsigned global0041f270_0053322C;
extern "C" unsigned fn0041f270_00401730(unsigned);
extern "C" unsigned fn0041f270_0050E460(unsigned, unsigned, unsigned);
struct RetailRecord0041f270 {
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
    unsigned fn0041f270_004BE535(unsigned);
    void operation0041f270Void();
};
void RetailRecord0041f270::operation0041f270Void()
{
    Frame41f270 frame;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((int)((((Field0041f270_8_unsigned*)(((Field0041f270_28_unsigned*)(global0041f270_00533214))->value))->value - (fn0041f270_00401730((((Field0041f270_28_unsigned*)(this))->value - ((Field0041f270_20_unsigned*)(this))->value)) + 1))) / 2), ((int)((((Field0041f270_12_unsigned*)(((Field0041f270_28_unsigned*)(global0041f270_00533214))->value))->value - (fn0041f270_00401730((((Field0041f270_32_unsigned*)(this))->value - ((Field0041f270_24_unsigned*)(this))->value)) + 1))) / 2));
    frame.local100 = fn0041f270_004BE535(2098);
    frame.local84 = ((Dispatch0041f270Slot51Args0*)(frame.local100))->invoke();
    finishInlineOperation();
    frame.local96 = (global0041f270_0053322C + 13);
    fn0041f270_0050E460((unsigned)&(frame.local80), frame.local84, frame.local96);
    ((Dispatch0041f270Slot50Args2*)(frame.local100))->invoke((unsigned)&(frame.local80), 0);
    frame.local100 = fn0041f270_004BE535(2099);
    frame.local88 = ((Dispatch0041f270Slot51Args0*)(frame.local100))->invoke();
    finishInlineOperation();
    frame.local92 = (global0041f270_0053322C + 21);
    fn0041f270_0050E460((unsigned)&(frame.local80), frame.local88, frame.local92);
    ((Dispatch0041f270Slot50Args2*)(frame.local100))->invoke((unsigned)&(frame.local80), 0);
}

#endif

#if RETAIL_ROUTINE == 0x42d950
static inline void finishInlineOperation() { return; }
struct Frame42d950 {
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0042d950_530698[];
struct Dispatch0042d950Slot50Args2 {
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
    virtual void reserved48();
    virtual void reserved49();
    virtual unsigned invoke(unsigned, unsigned);
};
struct Target0042d950_004CFEDC { unsigned fn0042d950_004CFEDC(unsigned); };
struct Field0042d950_28_unsigned { char prefix[28]; unsigned value; };
struct Field0042d950_12_unsigned { char prefix[12]; unsigned value; };
struct Field0042d950_32_unsigned { char prefix[32]; unsigned value; };
struct Field0042d950_24_unsigned { char prefix[24]; unsigned value; };
struct Field0042d950_8_unsigned { char prefix[8]; unsigned value; };
struct Field0042d950_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0042d950_00533214;
extern "C" unsigned fn0042d950_00401730(unsigned);
extern "C" unsigned fn0042d950_0048A162(unsigned, unsigned);
extern "C" unsigned fn0042d950_00424296(unsigned);
extern "C" unsigned fn0042d950_0048A030(unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn0042d950_004242BB(unsigned);
extern "C" unsigned fn0042d950_0041F02C(unsigned, unsigned);
struct RetailRecord0042d950 {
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
    unsigned fn0042d950_004BE535(unsigned);
    void operation0042d950Void();
};
void RetailRecord0042d950::operation0042d950Void()
{
    Frame42d950 frame;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((int)((((Field0042d950_8_unsigned*)(((Field0042d950_28_unsigned*)(global0042d950_00533214))->value))->value - (fn0042d950_00401730((((Field0042d950_28_unsigned*)(this))->value - ((Field0042d950_20_unsigned*)(this))->value)) + 1))) / 2), ((int)((((Field0042d950_12_unsigned*)(((Field0042d950_28_unsigned*)(global0042d950_00533214))->value))->value - (fn0042d950_00401730((((Field0042d950_32_unsigned*)(this))->value - ((Field0042d950_24_unsigned*)(this))->value)) + 1))) / 2));
    frame.local16 = fn0042d950_004BE535(2033);
    frame.local12 = (fn0042d950_0048A162(7100, 0xffffffffu) + 1);
    frame.local4 = fn0042d950_00424296(frame.local12);
    fn0042d950_0048A030(7100, 0xffffffffu, frame.local4, frame.local12, (unsigned)&(frame.local20));
    ((Dispatch0042d950Slot50Args2*)(frame.local16))->invoke(frame.local4, 0);
    frame.local24 = frame.local4;
    frame.local28 = frame.local24;
    fn0042d950_004242BB(frame.local28);
    frame.local16 = fn0042d950_004BE535(2008);
    ((Dispatch0042d950Slot50Args2*)(frame.local16))->invoke(((unsigned)this + 257), 0);
    frame.local8 = fn0042d950_004BE535(2401);
    ((Target0042d950_004CFEDC*)(frame.local8))->fn0042d950_004CFEDC(1);
    finishInlineOperation();
    frame.local8 = fn0042d950_004BE535(2402);
    ((Target0042d950_004CFEDC*)(frame.local8))->fn0042d950_004CFEDC(0);
    finishInlineOperation();
    fn0042d950_0041F02C((unsigned)this, (unsigned)data0042d950_530698);
}

#endif

#if RETAIL_ROUTINE == 0x438afe
static inline void finishInlineOperation() { return; }
struct Target00438afe_004C1D99 { unsigned fn00438afe_004C1D99(unsigned, unsigned); };
struct Dispatch00438afeSlot39Args1 {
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
struct Field00438afe_300_unsigned { char prefix[300]; unsigned value; };
struct Field00438afe_304_unsigned { char prefix[304]; unsigned value; };
extern "C" unsigned global00438afe_00533214;
struct RetailRecord00438afe {
    void operation00438afeVoid();
};
void RetailRecord00438afe::operation00438afeVoid()
{
    unsigned local4;
    unsigned local8;
    if (((Field00438afe_300_unsigned*)(this))->value != 0) {
        ((Target00438afe_004C1D99*)(global00438afe_00533214))->fn00438afe_004C1D99(21, (unsigned)this);
        ((Field00438afe_300_unsigned*)(this))->value = 0;
    }
    if (((Field00438afe_304_unsigned*)(this))->value != 0) {
        local8 = ((Field00438afe_304_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Dispatch00438afeSlot39Args1*)(local4))->invoke(1);
            finishInlineOperation();
        }
        ((Field00438afe_304_unsigned*)(this))->value = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x43deed
static inline void finishInlineOperation() { return; }
struct Target0043deed_004C1D99 { unsigned fn0043deed_004C1D99(unsigned, unsigned); };
struct Dispatch0043deedSlot39Args1 {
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
struct Field0043deed_276_unsigned { char prefix[276]; unsigned value; };
struct Field0043deed_280_unsigned { char prefix[280]; unsigned value; };
extern "C" unsigned global0043deed_00533214;
struct RetailRecord0043deed {
    void operation0043deedVoid();
};
void RetailRecord0043deed::operation0043deedVoid()
{
    unsigned local4;
    unsigned local8;
    if (((Field0043deed_276_unsigned*)(this))->value != 0) {
        ((Target0043deed_004C1D99*)(global0043deed_00533214))->fn0043deed_004C1D99(20, (unsigned)this);
        ((Field0043deed_276_unsigned*)(this))->value = 0;
    }
    if (((Field0043deed_280_unsigned*)(this))->value != 0) {
        local8 = ((Field0043deed_280_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Dispatch0043deedSlot39Args1*)(local4))->invoke(1);
            finishInlineOperation();
        }
        ((Field0043deed_280_unsigned*)(this))->value = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x43efc4
static inline void finishInlineOperation() { return; }
struct Target0043efc4_004C1D0B { unsigned fn0043efc4_004C1D0B(unsigned, unsigned, unsigned); };
struct Field0043efc4_28_unsigned { char prefix[28]; unsigned value; };
struct Field0043efc4_12_unsigned { char prefix[12]; unsigned value; };
struct Field0043efc4_32_unsigned { char prefix[32]; unsigned value; };
struct Field0043efc4_24_unsigned { char prefix[24]; unsigned value; };
struct Field0043efc4_441_unsigned { char prefix[441]; unsigned value; };
struct Field0043efc4_8_unsigned { char prefix[8]; unsigned value; };
struct Field0043efc4_20_unsigned { char prefix[20]; unsigned value; };
struct Field0043efc4_445_unsigned { char prefix[445]; unsigned value; };
struct Field0043efc4_405_unsignedchar { char prefix[405]; unsigned char value; };
extern "C" unsigned global0043efc4_00533214;
extern "C" unsigned fn0043efc4_00401730(unsigned);
struct RetailRecord0043efc4 {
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
    virtual unsigned slot58();
    unsigned fn0043efc4_004BE535(unsigned);
    unsigned fn0043efc4_0043ED6D();
    void operation0043efc4Void();
};
void RetailRecord0043efc4::operation0043efc4Void()
{
    unsigned local4;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    local4 = ((int)((((Field0043efc4_12_unsigned*)(((Field0043efc4_28_unsigned*)(global0043efc4_00533214))->value))->value - (fn0043efc4_00401730((((Field0043efc4_32_unsigned*)(this))->value - ((Field0043efc4_24_unsigned*)(this))->value)) + 1))) / 2);
    if (((Field0043efc4_441_unsigned*)(this))->value != 0) {
        if (local4 != 0) {
            finishInlineOperation();
            finishInlineOperation();
            if ((int)((Field0043efc4_32_unsigned*)(((Field0043efc4_441_unsigned*)(this))->value))->value >= (int)local4) {
                finishInlineOperation();
                finishInlineOperation();
                local4 = (((Field0043efc4_32_unsigned*)(((Field0043efc4_441_unsigned*)(this))->value))->value + 1);
            }
        }
    }
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((int)((((Field0043efc4_8_unsigned*)(((Field0043efc4_28_unsigned*)(global0043efc4_00533214))->value))->value - (fn0043efc4_00401730((((Field0043efc4_28_unsigned*)(this))->value - ((Field0043efc4_20_unsigned*)(this))->value)) + 1))) / 2), local4);
    ((Field0043efc4_445_unsigned*)(this))->value = fn0043efc4_004BE535(2044);
    fn0043efc4_0043ED6D();
    slot58();
    if (((unsigned char)(((Field0043efc4_405_unsignedchar*)(this))->value) & 1) != 0) {
        ((Target0043efc4_004C1D0B*)(global0043efc4_00533214))->fn0043efc4_004C1D0B((unsigned)this, 100, 500);
    }
    ((Target0043efc4_004C1D0B*)(global0043efc4_00533214))->fn0043efc4_004C1D0B((unsigned)this, 101, 1000);
    ((Target0043efc4_004C1D0B*)(global0043efc4_00533214))->fn0043efc4_004C1D0B((unsigned)this, 231, 100);
}

#endif

#if RETAIL_ROUTINE == 0x43f491
struct Frame43f491 {
    unsigned local28;
    unsigned local24;
    unsigned char unused8[16];
    unsigned local4;
};
struct Target0043f491_004987BB { unsigned fn0043f491_004987BB(unsigned, unsigned); };
struct Target0043f491_00498C5D { unsigned fn0043f491_00498C5D(unsigned); };
extern "C" unsigned global0043f491_00533210;
extern "C" unsigned fn0043f491_0050E460(unsigned, unsigned, unsigned);
struct RetailRecord0043f491 {
    unsigned fn0043f491_0043F2FB(unsigned, unsigned, unsigned);
    void operation0043f491Void(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
void RetailRecord0043f491::operation0043f491Void(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    Frame43f491 frame;
    frame.local4 = ((Target0043f491_004987BB*)(global0043f491_00533210))->fn0043f491_004987BB(arg1, 0);
    frame.local28 = arg4;
    for (; (int)(arg4 + arg3) > (int)frame.local28; ++frame.local28) {
        fn0043f491_0050E460((unsigned)&(frame.local24), arg2, frame.local28);
        fn0043f491_0043F2FB(frame.local4, (unsigned)&(frame.local24), frame.local28);
    }
    ((Target0043f491_00498C5D*)(global0043f491_00533210))->fn0043f491_00498C5D(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x444221
struct Frame444221 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field00444221_2_unsignedshort { char prefix[2]; unsigned short value; };
extern "C" unsigned fn00444221_00444382(unsigned, unsigned, unsigned, unsigned);
struct RetailRecord00444221 {
    void operation00444221Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00444221::operation00444221Void(unsigned arg1, unsigned arg2)
{
    Frame444221 frame;
    frame.local4 = ((unsigned)this + 2801);
    fn00444221_00444382(arg1, arg2, ((unsigned)this + 2673), frame.local4);
    if (*(unsigned char*)&arg2 == 1) {
        frame.local8 = (frame.local4 + 10);
        if ((short)(((Field00444221_2_unsignedshort*)(frame.local8))->value) == 0) {
            *(unsigned short*)&frame.local12 = (unsigned short)(((Field00444221_2_unsignedshort*)(frame.local8))->value);
            ((Field00444221_2_unsignedshort*)(frame.local8))->value = (unsigned short)(*(unsigned short*)(frame.local8));
            *(unsigned short*)(frame.local8) = (unsigned short)(*(unsigned short*)&frame.local12);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x449527
struct Frame449527 {
    unsigned local80;
    unsigned char tail[76];
};
extern "C" __declspec(dllimport) unsigned __stdcall import00449527_WritePrivateProfileStringA(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn00449527_0051C250(unsigned, unsigned, unsigned);
extern "C" void operation00449527Void(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    Frame449527 frame;
    fn00449527_0051C250(arg3, (unsigned)&(frame.local80), 10);
    import00449527_WritePrivateProfileStringA(arg1, arg2, (unsigned)&(frame.local80), arg4);
}

#endif

#if RETAIL_ROUTINE == 0x452963
static inline void finishInlineOperation() { return; }
struct Frame452963 {
    unsigned local44;
    unsigned local40;
    unsigned local36;
    unsigned local32;
    unsigned local28;
    unsigned local24;
    unsigned local20;
    unsigned char tail[16];
};
extern "C" unsigned char data00452963_5324e0[];
extern "C" unsigned char data00452963_5324ec[];
extern "C" unsigned char data00452963_5324f8[];
extern "C" unsigned char data00452963_532504[];
struct Target00452963_004A1A6C { unsigned fn00452963_004A1A6C(unsigned, unsigned, unsigned); };
struct Target00452963_004C13A0 { unsigned fn00452963_004C13A0(unsigned); };
struct Dispatch00452963Slot8Args1 {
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
struct Target00452963_004C1717 { unsigned fn00452963_004C1717(); };
struct Target00452963_004CE0B3 { unsigned fn00452963_004CE0B3(unsigned); };
struct Target00452963_004CD701 { unsigned fn00452963_004CD701(); };
struct Field00452963_3207_unsigned { char prefix[3207]; unsigned value; };
struct Field00452963_257_unsigned { char prefix[257]; unsigned value; };
struct Field00452963_24_unsigned { char prefix[24]; unsigned value; };
struct Field00452963_20_unsigned { char prefix[20]; unsigned value; };
struct Field00452963_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global00452963_00533214;
extern "C" unsigned fn00452963_0050E460(unsigned, unsigned, unsigned);
extern "C" unsigned fn00452963_0047EBE0(unsigned, unsigned);
extern "C" unsigned fn00452963_0041F08B(unsigned, unsigned);
struct RetailRecord00452963 {
    unsigned fn00452963_00440605(unsigned, unsigned, unsigned);
    unsigned fn00452963_004BC080(unsigned);
    void operation00452963Void();
};
void RetailRecord00452963::operation00452963Void()
{
    Frame452963 frame;
    fn00452963_0050E460((unsigned)&(frame.local20), (unsigned)data00452963_5324e0, ((Field00452963_3207_unsigned*)(this))->value);
    frame.local28 = fn00452963_0047EBE0((unsigned)data00452963_5324ec, (unsigned)&(frame.local20));
    ((Target00452963_004A1A6C*)(((Field00452963_257_unsigned*)(this))->value))->fn00452963_004A1A6C(240, 186, frame.local28);
    frame.local24 = ((Target00452963_004C13A0*)(global00452963_00533214))->fn00452963_004C13A0(0);
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00452963_004A1A6C*)(frame.local24))->fn00452963_004A1A6C((((Field00452963_20_unsigned*)(this))->value + 240), (((Field00452963_24_unsigned*)(this))->value + 186), frame.local28);
    frame.local36 = frame.local28;
    frame.local32 = frame.local36;
    if (frame.local32 != 0) {
        ((Dispatch00452963Slot8Args1*)(frame.local32))->invoke(1);
        finishInlineOperation();
    }
    fn00452963_0041F08B(1000, 0);
    frame.local28 = fn00452963_0047EBE0((unsigned)data00452963_532504, (unsigned)data00452963_5324f8);
    ((Target00452963_004A1A6C*)(((Field00452963_257_unsigned*)(this))->value))->fn00452963_004A1A6C(99, 87, frame.local28);
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00452963_004A1A6C*)(frame.local24))->fn00452963_004A1A6C((((Field00452963_20_unsigned*)(this))->value + 99), (((Field00452963_24_unsigned*)(this))->value + 87), frame.local28);
    frame.local44 = frame.local28;
    frame.local40 = frame.local44;
    if (frame.local40 != 0) {
        ((Dispatch00452963Slot8Args1*)(frame.local40))->invoke(1);
        finishInlineOperation();
    }
    ((Target00452963_004C1717*)(global00452963_00533214))->fn00452963_004C1717();
    ((Target00452963_004CE0B3*)(((Field00452963_212_unsigned*)(global00452963_00533214))->value))->fn00452963_004CE0B3(1);
    fn00452963_00440605(96, 11, 1);
    ((Target00452963_004CD701*)(((Field00452963_212_unsigned*)(global00452963_00533214))->value))->fn00452963_004CD701();
    fn00452963_004BC080(0);
}

#endif

#if RETAIL_ROUTINE == 0x45e17d
static inline void finishInlineOperation() { return; }
struct Frame45e17d {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0045e17d_004E0FA6 { unsigned fn0045e17d_004E0FA6(); };
struct Target0045e17d_004E114C { unsigned fn0045e17d_004E114C(); };
struct Target0045e17d_004E176E { unsigned fn0045e17d_004E176E(unsigned); };
struct Field0045e17d_28_unsigned { char prefix[28]; unsigned value; };
struct Field0045e17d_124_unsigned { char prefix[124]; unsigned value; };
struct Field0045e17d_68_unsigned { char prefix[68]; unsigned value; };
struct Field0045e17d_6782_unsigned { char prefix[6782]; unsigned value; };
struct Field0045e17d_6794_unsigned { char prefix[6794]; unsigned value; };
extern "C" unsigned global0045e17d_00559000;
extern "C" unsigned global0045e17d_00533214;
extern "C" unsigned fn0045e17d_004A73ED(unsigned, unsigned);
extern "C" unsigned fn0045e17d_004A7280(unsigned, unsigned);
extern "C" void operation0045e17dVoid()
{
    Frame45e17d frame;
    if (global0045e17d_00559000 != 0) {
        frame.local8 = ((Target0045e17d_004E0FA6*)(global0045e17d_00559000))->fn0045e17d_004E0FA6();
        if (frame.local8 != 0) {
            return;
        }
    }
    ((Target0045e17d_004E114C*)(global0045e17d_00559000))->fn0045e17d_004E114C();
    ((Target0045e17d_004E176E*)(global0045e17d_00559000))->fn0045e17d_004E176E((unsigned)&(frame.local4));
    finishInlineOperation();
    finishInlineOperation();
    fn0045e17d_004A73ED(frame.local4, ((Field0045e17d_124_unsigned*)(((Field0045e17d_28_unsigned*)(global0045e17d_00533214))->value))->value);
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    fn0045e17d_004A7280(((Field0045e17d_6782_unsigned*)(global0045e17d_00559000))->value, ((Field0045e17d_68_unsigned*)(((Field0045e17d_28_unsigned*)(global0045e17d_00533214))->value))->value);
    frame.local12 = global0045e17d_00559000;
    ((Field0045e17d_6794_unsigned*)(frame.local12))->value = 0;
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x4683c7
static inline void finishInlineOperation() { return; }
struct Frame4683c7 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data004683c7_55b718[];
struct Dispatch004683c7Slot53Args0 {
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
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual void reserved51();
    virtual void reserved52();
    virtual unsigned invoke();
};
struct Dispatch004683c7Slot42Args1 {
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
    virtual unsigned invoke(unsigned);
};
struct Target004683c7_004BADF2 { unsigned fn004683c7_004BADF2(); };
struct Target004683c7_0048B731 { unsigned fn004683c7_0048B731(unsigned, unsigned); };
struct Target004683c7_004DA539 { unsigned fn004683c7_004DA539(unsigned); };
struct Target004683c7_004DA4CD { unsigned fn004683c7_004DA4CD(unsigned); };
struct Target004683c7_00467580 { unsigned fn004683c7_00467580(); };
struct Target004683c7_004C1AF9 { unsigned fn004683c7_004C1AF9(unsigned, unsigned); };
struct Target004683c7_004671B7 { unsigned fn004683c7_004671B7(); };
struct Dispatch004683c7Slot45Args0 {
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
struct Field004683c7_28_unsigned { char prefix[28]; unsigned value; };
struct Field004683c7_12_unsigned { char prefix[12]; unsigned value; };
struct Field004683c7_32_unsigned { char prefix[32]; unsigned value; };
struct Field004683c7_24_unsigned { char prefix[24]; unsigned value; };
struct Field004683c7_8_unsigned { char prefix[8]; unsigned value; };
struct Field004683c7_20_unsigned { char prefix[20]; unsigned value; };
struct Field004683c7_257_unsigned { char prefix[257]; unsigned value; };
extern "C" unsigned global004683c7_00533214;
extern "C" unsigned fn004683c7_00401730(unsigned);
struct RetailRecord004683c7 {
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
    virtual unsigned slot41();
    virtual void slot42();
    virtual unsigned slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual unsigned slot47(unsigned, unsigned);
    unsigned fn004683c7_004BE535(unsigned);
    unsigned fn004683c7_00468578();
    void operation004683c7Void();
};
void RetailRecord004683c7::operation004683c7Void()
{
    Frame4683c7 frame;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((int)((((Field004683c7_8_unsigned*)(((Field004683c7_28_unsigned*)(global004683c7_00533214))->value))->value - (fn004683c7_00401730((((Field004683c7_28_unsigned*)(this))->value - ((Field004683c7_20_unsigned*)(this))->value)) + 1))) / 2), ((int)((((Field004683c7_12_unsigned*)(((Field004683c7_28_unsigned*)(global004683c7_00533214))->value))->value - (fn004683c7_00401730((((Field004683c7_32_unsigned*)(this))->value - ((Field004683c7_24_unsigned*)(this))->value)) + 1))) / 2));
    frame.local8 = fn004683c7_004BE535(2041);
    ((Dispatch004683c7Slot53Args0*)(frame.local8))->invoke();
    ((Dispatch004683c7Slot42Args1*)(frame.local8))->invoke(1);
    ((Target004683c7_004BADF2*)(frame.local8))->fn004683c7_004BADF2();
    frame.local4 = fn004683c7_004BE535(2001);
    ((Target004683c7_0048B731*)((unsigned)data004683c7_55b718))->fn004683c7_0048B731(0, frame.local4);
    finishInlineOperation();
    frame.local12 = ((Target004683c7_004DA539*)(frame.local4))->fn004683c7_004DA539(((unsigned)data004683c7_55b718 + 1));
    if (frame.local12 != 0xffffffffu) {
        ((Target004683c7_004DA4CD*)(frame.local4))->fn004683c7_004DA4CD(frame.local12);
    }
    fn004683c7_00468578();
    ((Target004683c7_00467580*)(((Field004683c7_257_unsigned*)(this))->value))->fn004683c7_00467580();
    slot43();
    slot41();
    ((Target004683c7_004C1AF9*)(global004683c7_00533214))->fn004683c7_004C1AF9((unsigned)this, 1);
    ((Target004683c7_004671B7*)(((Field004683c7_257_unsigned*)(this))->value))->fn004683c7_004671B7();
    ((Target004683c7_004C1AF9*)(global004683c7_00533214))->fn004683c7_004C1AF9(0, 0);
    frame.local16 = fn004683c7_004BE535(2002);
    ((Dispatch004683c7Slot45Args0*)(frame.local16))->invoke();
    slot43();
}

#endif

#if RETAIL_ROUTINE == 0x46c38d
static inline void finishInlineOperation() { return; }
struct Frame46c38d {
    unsigned local60;
    unsigned local56;
    unsigned local52;
    unsigned char tail[48];
};
extern "C" unsigned char data0046c38d_55cac4[];
struct Target0046c38d_004D35AA { unsigned fn0046c38d_004D35AA(unsigned, unsigned, unsigned); };
struct Target0046c38d_004DE766 { unsigned fn0046c38d_004DE766(unsigned, unsigned); };
struct Target0046c38d_004DFBED { unsigned fn0046c38d_004DFBED(); };
struct Target0046c38d_004C1D0B { unsigned fn0046c38d_004C1D0B(unsigned, unsigned, unsigned); };
struct Field0046c38d_28_unsigned { char prefix[28]; unsigned value; };
struct Field0046c38d_12_unsigned { char prefix[12]; unsigned value; };
struct Field0046c38d_32_unsigned { char prefix[32]; unsigned value; };
struct Field0046c38d_24_unsigned { char prefix[24]; unsigned value; };
struct Field0046c38d_8_unsigned { char prefix[8]; unsigned value; };
struct Field0046c38d_20_unsigned { char prefix[20]; unsigned value; };
struct Field0046c38d_148_unsigned { char prefix[148]; unsigned value; };
extern "C" unsigned global0046c38d_00533214;
extern "C" unsigned global0046c38d_0053321C;
extern "C" unsigned fn0046c38d_00401730(unsigned);
struct RetailRecord0046c38d {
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
    unsigned fn0046c38d_004BE535(unsigned);
    unsigned fn0046c38d_0046C4D7();
    void operation0046c38dVoid();
};
void RetailRecord0046c38d::operation0046c38dVoid()
{
    Frame46c38d frame;
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    slot47(((int)((((Field0046c38d_8_unsigned*)(((Field0046c38d_28_unsigned*)(global0046c38d_00533214))->value))->value - (fn0046c38d_00401730((((Field0046c38d_28_unsigned*)(this))->value - ((Field0046c38d_20_unsigned*)(this))->value)) + 1))) / 2), ((int)((((Field0046c38d_12_unsigned*)(((Field0046c38d_28_unsigned*)(global0046c38d_00533214))->value))->value - (fn0046c38d_00401730((((Field0046c38d_32_unsigned*)(this))->value - ((Field0046c38d_24_unsigned*)(this))->value)) + 1))) / 2));
    frame.local56 = fn0046c38d_004BE535(2501);
    frame.local60 = 0;
    for (; (int)frame.local60 < (int)25; ++frame.local60) {
        finishInlineOperation();
        if (((unsigned char*)data0046c38d_55cac4)[frame.local60] != 0) {
            ((Target0046c38d_004D35AA*)(global0046c38d_0053321C))->fn0046c38d_004D35AA((frame.local60 + 6000), (unsigned)&(frame.local52), 50);
            ((Target0046c38d_004DE766*)(frame.local56))->fn0046c38d_004DE766((unsigned)&(frame.local52), frame.local60);
        }
    }
    fn0046c38d_0046C4D7();
    ((Target0046c38d_004DFBED*)(frame.local56))->fn0046c38d_004DFBED();
    ((Field0046c38d_148_unsigned*)(frame.local56))->value = 23;
    finishInlineOperation();
    ((Target0046c38d_004C1D0B*)(global0046c38d_00533214))->fn0046c38d_004C1D0B((unsigned)this, 0, 400);
}

#endif

#if RETAIL_ROUTINE == 0x474220
static inline void finishInlineOperation() { return; }
struct Frame474220 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00474220_004BAEDB { unsigned fn00474220_004BAEDB(); };
struct Target00474220_004C1D0B { unsigned fn00474220_004C1D0B(unsigned, unsigned, unsigned); };
struct Field00474220_44_unsigned { char prefix[44]; unsigned value; };
extern "C" unsigned char global00474220_0055B8DF;
extern "C" unsigned global00474220_00533214;
struct RetailRecord00474220 {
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
    virtual unsigned slot41();
    unsigned fn00474220_0043EFC4();
    unsigned fn00474220_004BE535(unsigned);
    unsigned fn00474220_00473EE5(unsigned);
    unsigned fn00474220_004BC080(unsigned);
    void operation00474220Void();
};
void RetailRecord00474220::operation00474220Void()
{
    Frame474220 frame;
    fn00474220_0043EFC4();
    frame.local4 = 2200;
    for (; (int)frame.local4 <= (int)2204; ++frame.local4) {
        frame.local8 = fn00474220_004BE535(frame.local4);
        ((Target00474220_004BAEDB*)(frame.local8))->fn00474220_004BAEDB();
        finishInlineOperation();
        frame.local12 = (((Field00474220_44_unsigned*)(frame.local8))->value & 0xffffff7fu);
        ((Field00474220_44_unsigned*)(frame.local8))->value = frame.local12;
        finishInlineOperation();
    }
    fn00474220_00473EE5(0);
    finishInlineOperation();
    if (global00474220_0055B8DF == 0) {
        ((Target00474220_004C1D0B*)(global00474220_00533214))->fn00474220_004C1D0B((unsigned)this, 0, 400);
    } else {
        slot41();
        fn00474220_004BC080(0);
    }
}

#endif

#if RETAIL_ROUTINE == 0x47c85f
static inline void finishInlineOperation() { return; }
struct Frame47c85f {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0047c85f_004C1D99 { unsigned fn0047c85f_004C1D99(unsigned, unsigned); };
struct Target0047c85f_004CE0B3 { unsigned fn0047c85f_004CE0B3(unsigned); };
struct Dispatch0047c85fSlot39Args1 {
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
struct Target0047c85f_0046E4A2 { unsigned fn0047c85f_0046E4A2(); };
struct Target0047c85f_0046D3BF { unsigned fn0047c85f_0046D3BF(); };
struct Target0047c85f_004CD701 { unsigned fn0047c85f_004CD701(); };
struct Field0047c85f_212_unsigned { char prefix[212]; unsigned value; };
struct Field0047c85f_481_unsigned { char prefix[481]; unsigned value; };
struct Field0047c85f_485_unsigned { char prefix[485]; unsigned value; };
struct Indexed0047c85f_313_unsigned { char prefix[313]; unsigned value[1]; };
extern "C" unsigned global0047c85f_00533214;
extern "C" unsigned fn0047c85f_004242BB(unsigned);
struct RetailRecord0047c85f {
    void operation0047c85fVoid();
};
void RetailRecord0047c85f::operation0047c85fVoid()
{
    Frame47c85f frame;
    ((Target0047c85f_004C1D99*)(global0047c85f_00533214))->fn0047c85f_004C1D99(31, (unsigned)this);
    ((Target0047c85f_004CE0B3*)(((Field0047c85f_212_unsigned*)(global0047c85f_00533214))->value))->fn0047c85f_004CE0B3(1);
    if (((Field0047c85f_481_unsigned*)(this))->value != 0) {
        frame.local12 = ((Field0047c85f_481_unsigned*)(this))->value;
        frame.local8 = frame.local12;
        if (frame.local8 != 0) {
            ((Dispatch0047c85fSlot39Args1*)(frame.local8))->invoke(1);
            finishInlineOperation();
        }
        ((Field0047c85f_481_unsigned*)(this))->value = 0;
    }
    frame.local4 = 0;
    for (; (int)((Field0047c85f_485_unsigned*)(this))->value > (int)frame.local4; ++frame.local4) {
        if (((Indexed0047c85f_313_unsigned*)(this))->value[frame.local4] != 0) {
            ((Target0047c85f_0046E4A2*)(((Indexed0047c85f_313_unsigned*)(this))->value[frame.local4]))->fn0047c85f_0046E4A2();
            frame.local20 = ((Indexed0047c85f_313_unsigned*)(this))->value[frame.local4];
            frame.local16 = frame.local20;
            if (frame.local16 != 0) {
                ((Target0047c85f_0046D3BF*)(frame.local16))->fn0047c85f_0046D3BF();
                fn0047c85f_004242BB(frame.local16);
                finishInlineOperation();
                finishInlineOperation();
            }
            ((Indexed0047c85f_313_unsigned*)(this))->value[frame.local4] = 0;
        }
    }
    ((Field0047c85f_485_unsigned*)(this))->value = 0;
    ((Target0047c85f_004CD701*)(((Field0047c85f_212_unsigned*)(global0047c85f_00533214))->value))->fn0047c85f_004CD701();
}

#endif

#if RETAIL_ROUTINE == 0x48edb9
struct Frame48edb9 {
    unsigned local28;
    unsigned local24;
    unsigned char unused8[16];
    unsigned local4;
};
struct Target0048edb9_004987BB { unsigned fn0048edb9_004987BB(unsigned, unsigned); };
struct Target0048edb9_00498C5D { unsigned fn0048edb9_00498C5D(unsigned); };
extern "C" unsigned global0048edb9_00533210;
extern "C" unsigned fn0048edb9_0050E460(unsigned, unsigned, unsigned);
struct RetailRecord0048edb9 {
    unsigned fn0048edb9_0048EC72(unsigned, unsigned, unsigned);
    void operation0048edb9Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord0048edb9::operation0048edb9Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame48edb9 frame;
    frame.local4 = ((Target0048edb9_004987BB*)(global0048edb9_00533210))->fn0048edb9_004987BB(arg1, 0);
    frame.local28 = 0;
    for (; (int)frame.local28 < (int)arg3; ++frame.local28) {
        fn0048edb9_0050E460((unsigned)&(frame.local24), arg2, frame.local28);
        fn0048edb9_0048EC72(frame.local4, (unsigned)&(frame.local24), frame.local28);
    }
    ((Target0048edb9_00498C5D*)(global0048edb9_00533210))->fn0048edb9_00498C5D(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x48ee3c
static inline void finishInlineOperation() { return; }
struct Target0048ee3c_004CC6B3 { unsigned fn0048ee3c_004CC6B3(unsigned, unsigned); };
struct Target0048ee3c_004C1C81 { unsigned fn0048ee3c_004C1C81(unsigned, unsigned); };
struct Field0048ee3c_24_unsigned { char prefix[24]; unsigned value; };
struct Field0048ee3c_20_unsigned { char prefix[20]; unsigned value; };
struct Field0048ee3c_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global0048ee3c_00533214;
struct RetailRecord0048ee3c {
    unsigned fn0048ee3c_004BD0C8();
    void operation0048ee3cVoid();
};
void RetailRecord0048ee3c::operation0048ee3cVoid()
{
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target0048ee3c_004CC6B3*)(((Field0048ee3c_212_unsigned*)(global0048ee3c_00533214))->value))->fn0048ee3c_004CC6B3((((Field0048ee3c_20_unsigned*)(this))->value + 320), (((Field0048ee3c_24_unsigned*)(this))->value + 400));
    fn0048ee3c_004BD0C8();
    ((Target0048ee3c_004C1C81*)(global0048ee3c_00533214))->fn0048ee3c_004C1C81((unsigned)this, 1);
}

#endif

#if RETAIL_ROUTINE == 0x495047
static inline void finishInlineOperation() { return; }
struct Frame495047 {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00495047_004C1C81 { unsigned fn00495047_004C1C81(unsigned, unsigned); };
struct Target00495047_004C13A0 { unsigned fn00495047_004C13A0(unsigned); };
struct Target00495047_004A1A6C { unsigned fn00495047_004A1A6C(unsigned, unsigned, unsigned); };
struct Target00495047_004C1717 { unsigned fn00495047_004C1717(); };
struct Dispatch00495047Slot8Args1 {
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
struct Field00495047_281_unsigned { char prefix[281]; unsigned value; };
struct Field00495047_16_unsigned { char prefix[16]; unsigned value; };
struct Field00495047_295_unsignedchar { char prefix[295]; unsigned char value; };
struct Field00495047_24_unsigned { char prefix[24]; unsigned value; };
struct Field00495047_20_unsigned { char prefix[20]; unsigned value; };
struct Field00495047_287_unsigned { char prefix[287]; unsigned value; };
struct Field00495047_279_unsigned { char prefix[279]; unsigned value; };
struct Field00495047_275_unsigned { char prefix[275]; unsigned value; };
struct Field00495047_291_unsigned { char prefix[291]; unsigned value; };
extern "C" unsigned global00495047_00533228;
extern "C" unsigned global00495047_00533214;
extern "C" unsigned fn00495047_004242BB(unsigned);
struct RetailRecord00495047 {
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
    virtual unsigned slot50(unsigned, unsigned);
    void operation00495047Void();
};
void RetailRecord00495047::operation00495047Void()
{
    Frame495047 frame;
    if (global00495047_00533228 != 0) {
        finishInlineOperation();
        if (((Field00495047_281_unsigned*)(global00495047_00533228))->value != 0) {
            ((Target00495047_004C1C81*)(global00495047_00533214))->fn00495047_004C1C81((unsigned)this, 340);
            slot50(0, 0);
            if (((Field00495047_16_unsigned*)(this))->value != 0) {
                if (((unsigned char)(((Field00495047_295_unsignedchar*)(this))->value) & 4) == 0) {
                    frame.local4 = ((Target00495047_004C13A0*)(global00495047_00533214))->fn00495047_004C13A0(0);
                    finishInlineOperation();
                    finishInlineOperation();
                    ((Target00495047_004A1A6C*)(frame.local4))->fn00495047_004A1A6C(((Field00495047_20_unsigned*)(this))->value, ((Field00495047_24_unsigned*)(this))->value, ((Field00495047_16_unsigned*)(this))->value);
                    ((Target00495047_004C1717*)(global00495047_00533214))->fn00495047_004C1717();
                }
                frame.local12 = ((Field00495047_16_unsigned*)(this))->value;
                frame.local8 = frame.local12;
                if (frame.local8 != 0) {
                    ((Dispatch00495047Slot8Args1*)(frame.local8))->invoke(1);
                    finishInlineOperation();
                }
            }
            if (((Field00495047_287_unsigned*)(this))->value != 0) {
                frame.local16 = ((Field00495047_287_unsigned*)(this))->value;
                frame.local20 = frame.local16;
                fn00495047_004242BB(frame.local20);
            }
            ((Field00495047_287_unsigned*)(this))->value = 0;
            ((Field00495047_16_unsigned*)(this))->value = 0;
            ((Field00495047_279_unsigned*)(this))->value = 0;
            ((Field00495047_275_unsigned*)(this))->value = 0;
            ((Field00495047_291_unsigned*)(this))->value = 0xffffffffu;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4e9b99
struct Frame4e9b99 {
    unsigned local256;
    unsigned char tail[252];
};
extern "C" unsigned fn004e9b99_004E9B2F(unsigned);
extern "C" void operation004e9b99Void()
{
    Frame4e9b99 frame;
    block4e9ba5: ;
    if ((int)fn004e9b99_004E9B2F((unsigned)&(frame.local256)) > (int)0) {
        goto block4e9ba5;
    }
}

#endif

#if RETAIL_ROUTINE == 0x509267
struct Frame509267 {
    unsigned local256;
    unsigned char tail[252];
};
extern "C" __declspec(dllimport) unsigned __stdcall import00509267_wvsprintfA(unsigned, unsigned, unsigned);
extern "C" unsigned char data00509267_5546a0[];
extern "C" __declspec(dllimport) unsigned __stdcall import00509267_lstrcatA(unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import00509267_lstrcpyA(unsigned, unsigned);
extern "C" unsigned char data00509267_5546a4[];
extern "C" unsigned fn00509267_005092D7(unsigned, unsigned, unsigned);
extern "C" void operation00509267Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame509267 frame;
    *(unsigned char*)&frame.local256 = 0;
    import00509267_wvsprintfA((unsigned)&(frame.local256), arg2, (unsigned)&(arg3));
    import00509267_lstrcatA((unsigned)&(frame.local256), (unsigned)data00509267_5546a0);
    import00509267_lstrcpyA((arg1 + 72), (unsigned)&(frame.local256));
    fn00509267_005092D7(arg1, (unsigned)data00509267_5546a4, (arg1 + 72));
}

#endif
