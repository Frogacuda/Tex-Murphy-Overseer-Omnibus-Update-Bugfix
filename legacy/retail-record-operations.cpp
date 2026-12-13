#pragma pack(1)

// Some retail inline returns compile to a branch to the following instruction.
// Preserve these boundaries while the original inline declarations are unknown.
static inline void finishInlineOperation() { return; }
struct RetailRecord00403ace {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00403ace_004BE596(unsigned);
    void operation00403aceVoid(unsigned arg1);
};
void RetailRecord00403ace::operation00403aceVoid(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block403af5: ;
        fn00403ace_004BE596(arg1);
        break;
    }
}

struct Field004063db_152_unsigned { char prefix[152]; unsigned value; };
struct RetailRecord004063db {
    unsigned fn004063db_004BAB37(unsigned, unsigned);
    unsigned operation004063dbResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004063db::operation004063dbResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = fn004063db_004BAB37(arg1, arg2);
    if (local4 != 0) {
        if (((Field004063db_152_unsigned*)(this))->value == 0) {
            ((Field004063db_152_unsigned*)(this))->value = 1;
        }
    } else {
        if (((Field004063db_152_unsigned*)(this))->value != 0) {
            ((Field004063db_152_unsigned*)(this))->value = 0;
        }
    }
    return (unsigned)(local4);
}

struct Target0040919f_004EB8D4 { unsigned fn0040919f_004EB8D4(); };
extern "C" unsigned global0040919f_0052E20C;
extern "C" unsigned global0040919f_005333A8;
extern "C" unsigned global0040919f_0052E210;
extern "C" unsigned fn0040919f_00415258();
extern "C" unsigned fn0040919f_004151B9();
extern "C" void operation0040919fVoid()
{
    if (global0040919f_0052E20C == 0) {
        if (global0040919f_005333A8 != 0) {
            ((Target0040919f_004EB8D4*)(global0040919f_005333A8))->fn0040919f_004EB8D4();
        }
        if (fn0040919f_00415258() == 0) {
            fn0040919f_004151B9();
            global0040919f_0052E210 = 1;
        } else {
            global0040919f_0052E210 = 0;
        }
    }
    ++global0040919f_0052E20C;
}

struct Target0040925d_004EB994 { unsigned fn0040925d_004EB994(); };
extern "C" unsigned global0040925d_0052E20C;
extern "C" unsigned global0040925d_005333A8;
extern "C" unsigned global0040925d_0052E210;
extern "C" void operation0040925dVoid()
{
    if ((int)global0040925d_0052E20C > (int)0) {
        if (global0040925d_005333A8 != 0) {
            ((Target0040925d_004EB994*)(global0040925d_005333A8))->fn0040925d_004EB994();
        }
        global0040925d_0052E20C = 0;
        global0040925d_0052E210 = 0;
    }
}

extern "C" unsigned char data0040affb_52e3f8[];
struct Indexed0040affb_4317_unsigned { char prefix[4317]; unsigned value[1]; };
struct RetailRecord0040affb {
    unsigned operation0040affbResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0040affb::operation0040affbResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    return (unsigned)(((Indexed0040affb_4317_unsigned*)(this))->value[((unsigned char*)data0040affb_52e3f8)[arg1]]);
}

struct Field0040bd9a_5503_unsigned { char prefix[5503]; unsigned value; };
struct Field0040bd9a_5507_unsignedchar { char prefix[5507]; unsigned char value; };
extern "C" unsigned fn0040bd9a_0040E785(unsigned);
struct RetailRecord0040bd9a {
    void operation0040bd9aVoid(unsigned arg1);
};
void RetailRecord0040bd9a::operation0040bd9aVoid(unsigned arg1)
{
    ++((Field0040bd9a_5503_unsigned*)(this))->value;
    if (((Field0040bd9a_5507_unsignedchar*)(this))->value == 0) {
        return;
    }
    if ((((Field0040bd9a_5503_unsigned*)(this))->value - 1) == arg1) {
        fn0040bd9a_0040E785((((Field0040bd9a_5503_unsigned*)(this))->value + 624));
    } else {
        ((Field0040bd9a_5507_unsignedchar*)(this))->value = 0;
    }
}

struct RetailRecord0040d7cc {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn0040d7cc_004BE596(unsigned);
    void operation0040d7ccVoid(unsigned arg1);
};
void RetailRecord0040d7cc::operation0040d7ccVoid(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block40d7f3: ;
        fn0040d7cc_004BE596(arg1);
        break;
    }
}

struct Field0040fe2c_521_unsigned { char prefix[521]; unsigned value; };
struct Indexed0040fe2c_477_unsigned { char prefix[477]; unsigned value[1]; };
struct RetailRecord0040fe2c {
    unsigned operation0040fe2cResult();
};
unsigned RetailRecord0040fe2c::operation0040fe2cResult()
{
    ((Field0040fe2c_521_unsigned*)(this))->value -= 2;
    return (unsigned)(((Indexed0040fe2c_477_unsigned*)(this))->value[((Field0040fe2c_521_unsigned*)(this))->value]);
}

struct Field0040fe5f_521_unsigned { char prefix[521]; unsigned value; };
struct Indexed0040fe5f_477_unsigned { char prefix[477]; unsigned value[1]; };
struct RetailRecord0040fe5f {
    unsigned operation0040fe5fResult();
};
unsigned RetailRecord0040fe5f::operation0040fe5fResult()
{
    return (unsigned)(((Indexed0040fe5f_477_unsigned*)(this))->value[((Field0040fe5f_521_unsigned*)(this))->value]);
}

struct Field0040fe88_521_unsigned { char prefix[521]; unsigned value; };
struct Indexed0040fe88_481_unsigned { char prefix[481]; unsigned value[1]; };
struct RetailRecord0040fe88 {
    void operation0040fe88Void(unsigned arg1);
};
void RetailRecord0040fe88::operation0040fe88Void(unsigned arg1)
{
    ((Indexed0040fe88_481_unsigned*)(this))->value[((Field0040fe88_521_unsigned*)(this))->value] = arg1;
    ++((Field0040fe88_521_unsigned*)(this))->value;
}

struct RetailRecord0040febf {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn0040febf_004BE596(unsigned);
    void operation0040febfVoid(unsigned arg1);
};
void RetailRecord0040febf::operation0040febfVoid(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block40fee6: ;
        fn0040febf_004BE596(arg1);
        break;
    }
}

struct Target00412d14_004CE0B3 { unsigned fn00412d14_004CE0B3(unsigned); };
struct Target00412d14_004CD701 { unsigned fn00412d14_004CD701(); };
struct Field00412d14_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global00412d14_00533214;
struct RetailRecord00412d14 {
    unsigned fn00412d14_004BD0C8();
    unsigned operation00412d14Result();
};
unsigned RetailRecord00412d14::operation00412d14Result()
{
    ((Target00412d14_004CE0B3*)(((Field00412d14_212_unsigned*)(global00412d14_00533214))->value))->fn00412d14_004CE0B3(1);
    fn00412d14_004BD0C8();
    return (unsigned)(((Target00412d14_004CD701*)(((Field00412d14_212_unsigned*)(global00412d14_00533214))->value))->fn00412d14_004CD701());
}

struct RetailRecord004137ec {
    unsigned operation004137ecResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004137ec::operation004137ecResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if ((int)arg1 >= (int)420) {
        if ((int)arg2 < (int)160) {
            local4 = 5;
        } else {
            if ((int)arg2 < (int)320) {
                local4 = 6;
            } else {
                local4 = 7;
            }
        }
    } else {
        if ((int)arg1 >= (int)210) {
            if ((int)arg2 < (int)240) {
                local4 = 4;
            } else {
                local4 = 0;
            }
        } else {
            if ((int)arg2 >= (int)320) {
                local4 = 1;
            } else {
                if ((int)arg2 >= (int)160) {
                    local4 = 2;
                } else {
                    local4 = 3;
                }
            }
        }
    }
    return (unsigned)(local4);
}

struct Field00413b56_441_unsigned { char prefix[441]; unsigned value; };
struct RetailRecord00413b56 {
    unsigned fn00413b56_00411417(unsigned, unsigned);
    void operation00413b56Void(unsigned arg1);
};
void RetailRecord00413b56::operation00413b56Void(unsigned arg1)
{
    if (((Field00413b56_441_unsigned*)(this))->value == *(unsigned*)(arg1)) {
        fn00413b56_00411417(1, 3);
    }
}

struct Field00413f66_1260_unsigned { char prefix[1260]; unsigned value; };
struct RetailRecord00413f66 {
    unsigned fn00413f66_00440AC4();
    unsigned fn00413f66_004BC080(unsigned);
    void operation00413f66Void();
};
void RetailRecord00413f66::operation00413f66Void()
{
    fn00413f66_00440AC4();
    if (((Field00413f66_1260_unsigned*)(this))->value == 0) {
        fn00413f66_004BC080(0);
    }
}

struct Field0041434e_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned fn0041434e_004242BB(unsigned);
struct RetailRecord0041434e {
    unsigned operation0041434eResult();
};
unsigned RetailRecord0041434e::operation0041434eResult()
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field0041434e_16_unsigned*)(this))->value;
    local8 = local4;
    return (unsigned)(fn0041434e_004242BB(local8));
}

struct Field0041445f_20_unsigned { char prefix[20]; unsigned value; };
struct Field0041445f_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0041445f {
    unsigned operation0041445fResult();
};
unsigned RetailRecord0041445f::operation0041445fResult()
{
    unsigned local4;
    local4 = (*(unsigned short*)(((Field0041445f_20_unsigned*)(this))->value) + ((Field0041445f_16_unsigned*)(this))->value);
    ((Field0041445f_20_unsigned*)(this))->value += 2;
    return (unsigned)(local4);
}

struct RetailRecord004149d7 {
    unsigned fn004149d7_00414861(unsigned, unsigned);
    unsigned fn004149d7_00451BE2();
    unsigned operation004149d7Result(unsigned arg1);
};
unsigned RetailRecord004149d7::operation004149d7Result(unsigned arg1)
{
    if (fn004149d7_00414861((arg1 + 2), 1) != 0) {
        fn004149d7_00451BE2();
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

struct RetailRecord00416590 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00416590_004BE596(unsigned);
    void operation00416590Void(unsigned arg1);
};
void RetailRecord00416590::operation00416590Void(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block4165b7: ;
        fn00416590_004BE596(arg1);
        break;
    }
}

struct Field0041969c_28_unsigned { char prefix[28]; unsigned value; };
struct RetailRecord0041969c {
    unsigned fn0041969c_00418533();
    void operation0041969cVoid(unsigned arg1);
};
void RetailRecord0041969c::operation0041969cVoid(unsigned arg1)
{
    if (((Field0041969c_28_unsigned*)(arg1))->value == 2701) {
        fn0041969c_00418533();
    }
}

struct Field0041b2af_1271_unsigned { char prefix[1271]; unsigned value; };
struct Field0041b2af_1359_unsigned { char prefix[1359]; unsigned value; };
struct Field0041b2af_1447_unsigned { char prefix[1447]; unsigned value; };
struct Field0041b2af_437_unsigned { char prefix[437]; unsigned value; };
struct RetailRecord0041b2af {
    unsigned fn0041b2af_0044047F();
    void operation0041b2afVoid();
};
void RetailRecord0041b2af::operation0041b2afVoid()
{
    fn0041b2af_0044047F();
    ((Field0041b2af_1271_unsigned*)(this))->value = 22;
    ((Field0041b2af_1359_unsigned*)(this))->value = 14;
    ((Field0041b2af_1447_unsigned*)(this))->value = 22;
    *(unsigned char*)(((Field0041b2af_437_unsigned*)(this))->value) = 1;
}

extern "C" unsigned char data0041b9da_55b718[];
struct Target0041b9da_00443E43 { unsigned fn0041b9da_00443E43(unsigned, unsigned, unsigned); };
struct Field0041b9da_5_unsignedshort { char prefix[5]; unsigned short value; };
extern "C" void operation0041b9daVoid(unsigned arg1)
{
    unsigned local4;
    local4 = ((Target0041b9da_00443E43*)((unsigned)data0041b9da_55b718))->fn0041b9da_00443E43(arg1, 0, 0);
    ((Field0041b9da_5_unsignedshort*)(local4))->value = 0;
}

struct Field0041bf43_216_unsignedchar { char prefix[216]; unsigned char value; };
struct Field0041bf43_136_unsigned { char prefix[136]; unsigned value; };
struct Field0041bf43_1_unsignedshort { char prefix[1]; unsigned short value; };
struct Field0041bf43_152_unsigned { char prefix[152]; unsigned value; };
struct Field0041bf43_3_unsignedshort { char prefix[3]; unsigned short value; };
struct Field0041bf43_168_unsigned { char prefix[168]; unsigned value; };
struct Field0041bf43_5_unsignedshort { char prefix[5]; unsigned short value; };
struct Field0041bf43_176_unsigned { char prefix[176]; unsigned value; };
struct Field0041bf43_7_unsignedshort { char prefix[7]; unsigned short value; };
struct RetailRecord0041bf43 {
    void operation0041bf43Void(unsigned arg1);
};
void RetailRecord0041bf43::operation0041bf43Void(unsigned arg1)
{
    *(unsigned char*)(arg1) = (unsigned char)(((Field0041bf43_216_unsignedchar*)(this))->value);
    ((Field0041bf43_1_unsignedshort*)(arg1))->value = (unsigned short)(((Field0041bf43_136_unsigned*)(this))->value);
    ((Field0041bf43_3_unsignedshort*)(arg1))->value = (unsigned short)(((Field0041bf43_152_unsigned*)(this))->value);
    ((Field0041bf43_5_unsignedshort*)(arg1))->value = (unsigned short)(((Field0041bf43_168_unsigned*)(this))->value);
    ((Field0041bf43_7_unsignedshort*)(arg1))->value = (unsigned short)(((Field0041bf43_176_unsigned*)(this))->value);
}

struct Target00422ba3_004BAEDB { unsigned fn00422ba3_004BAEDB(); };
struct Target00422ba3_004BABD8 { unsigned fn00422ba3_004BABD8(); };
struct Field00422ba3_1300_unsigned { char prefix[1300]; unsigned value; };
struct Field00422ba3_1304_unsigned { char prefix[1304]; unsigned value; };
struct Field00422ba3_1315_unsigned { char prefix[1315]; unsigned value; };
struct RetailRecord00422ba3 {
    unsigned fn00422ba3_0043EFC4();
    unsigned fn00422ba3_004BE535(unsigned);
    unsigned operation00422ba3Result();
};
unsigned RetailRecord00422ba3::operation00422ba3Result()
{
    fn00422ba3_0043EFC4();
    ((Field00422ba3_1300_unsigned*)(this))->value = fn00422ba3_004BE535(2044);
    ((Target00422ba3_004BAEDB*)(((Field00422ba3_1300_unsigned*)(this))->value))->fn00422ba3_004BAEDB();
    ((Target00422ba3_004BABD8*)(((Field00422ba3_1300_unsigned*)(this))->value))->fn00422ba3_004BABD8();
    ((Field00422ba3_1304_unsigned*)(this))->value = fn00422ba3_004BE535(2049);
    ((Target00422ba3_004BAEDB*)(((Field00422ba3_1304_unsigned*)(this))->value))->fn00422ba3_004BAEDB();
    ((Target00422ba3_004BABD8*)(((Field00422ba3_1304_unsigned*)(this))->value))->fn00422ba3_004BABD8();
    ((Field00422ba3_1315_unsigned*)(this))->value = fn00422ba3_004BE535(2092);
    ((Target00422ba3_004BAEDB*)(((Field00422ba3_1315_unsigned*)(this))->value))->fn00422ba3_004BAEDB();
    return (unsigned)(((Target00422ba3_004BABD8*)(((Field00422ba3_1315_unsigned*)(this))->value))->fn00422ba3_004BABD8());
}

struct Field00426150_10_unsignedchar { char prefix[10]; unsigned char value; };
struct RetailRecord00426150 {
    unsigned fn00426150_004260E9(unsigned);
    void operation00426150Void(unsigned arg1);
};
void RetailRecord00426150::operation00426150Void(unsigned arg1)
{
    unsigned local4;
    local4 = fn00426150_004260E9(arg1);
    if (local4 != 0) {
        *(unsigned short*)(local4) = 65535;
        ((Field00426150_10_unsignedchar*)(local4))->value = 0;
    }
}

struct Field00426190_10_unsignedchar { char prefix[10]; unsigned char value; };
struct RetailRecord00426190 {
    void operation00426190Void(unsigned arg1);
};
void RetailRecord00426190::operation00426190Void(unsigned arg1)
{
    *(unsigned short*)(arg1) = 65535;
    ((Field00426190_10_unsignedchar*)(arg1))->value = 0;
}

extern "C" unsigned char data0042678d_530250[];
struct Field0042678d_210_unsigned { char prefix[210]; unsigned value; };
struct RetailRecord0042678d {
    unsigned fn0042678d_00424B0C(unsigned, unsigned);
    unsigned operation0042678dResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0042678d::operation0042678dResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = fn0042678d_00424B0C(arg1, arg2);
    if ((int)local4 < (int)0) {
        return (unsigned)(0);
    }
    ((Field0042678d_210_unsigned*)(this))->value = ((unsigned char*)data0042678d_530250)[local4];
    return (unsigned)(1);
}

struct Field00426e6e_210_unsigned { char prefix[210]; unsigned value; };
struct Field00426e6e_12_unsigned { char prefix[12]; unsigned value; };
struct RetailRecord00426e6e {
    unsigned fn00426e6e_00426D5C(unsigned, unsigned);
    void operation00426e6eVoid();
};
void RetailRecord00426e6e::operation00426e6eVoid()
{
    ((Field00426e6e_210_unsigned*)(this))->value = 0xfffffffeu;
    if (((Field00426e6e_12_unsigned*)(this))->value != 0) {
        fn00426e6e_00426D5C(0, 0xffffffffu);
    }
}

struct Target0042806e_004CEA9A { unsigned fn0042806e_004CEA9A(unsigned, unsigned); };
struct Target0042806e_004CD6CF { unsigned fn0042806e_004CD6CF(unsigned, unsigned); };
struct Field0042806e_1339_unsignedchar { char prefix[1339]; unsigned char value; };
struct Field0042806e_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global0042806e_00533214;
struct RetailRecord0042806e {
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
    virtual unsigned slot14(unsigned, unsigned);
    unsigned fn0042806e_0043F9E8(unsigned);
    void operation0042806eVoid(unsigned arg1);
};
void RetailRecord0042806e::operation0042806eVoid(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    fn0042806e_0043F9E8(arg1);
    if (arg1 == 0) {
        if (((Field0042806e_1339_unsignedchar*)(this))->value != 0) {
            if (((Target0042806e_004CEA9A*)(((Field0042806e_212_unsigned*)(global0042806e_00533214))->value))->fn0042806e_004CEA9A(0, 1) != 0) {
                ((Target0042806e_004CD6CF*)(((Field0042806e_212_unsigned*)(global0042806e_00533214))->value))->fn0042806e_004CD6CF((unsigned)&(local4), (unsigned)&(local8));
                slot14(local4, local8);
            }
        }
    }
}

extern "C" unsigned global0042860a_005303D8;
extern "C" unsigned global0042860a_005303DC;
extern "C" unsigned fn0042860a_004242BB(unsigned);
extern "C" void operation0042860aVoid()
{
    unsigned local4;
    unsigned local8;
    if (global0042860a_005303D8 != 0) {
        local4 = global0042860a_005303D8;
        local8 = local4;
        fn0042860a_004242BB(local8);
        global0042860a_005303D8 = 0;
        global0042860a_005303DC = 0;
    }
}

struct Field0042c567_654_unsigned { char prefix[654]; unsigned value; };
struct Field0042c567_658_unsigned { char prefix[658]; unsigned value; };
struct Field0042c567_674_unsigned { char prefix[674]; unsigned value; };
struct RetailRecord0042c567 {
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
    virtual unsigned slot53();
    void operation0042c567Void();
};
void RetailRecord0042c567::operation0042c567Void()
{
    slot53();
    ((Field0042c567_654_unsigned*)(this))->value = 0;
    ((Field0042c567_658_unsigned*)(this))->value = 250;
    ((Field0042c567_674_unsigned*)(this))->value = 0;
}

struct Indexed00430b1c_4317_unsigned { char prefix[4317]; unsigned value[1]; };
struct RetailRecord00430b1c {
    unsigned operation00430b1cResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord00430b1c::operation00430b1cResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    return (unsigned)(((Indexed00430b1c_4317_unsigned*)(this))->value[((arg2 * arg1) + arg3)]);
}

struct Field004312a5_4252_unsigned { char prefix[4252]; unsigned value; };
struct Field004312a5_54_unsigned { char prefix[54]; unsigned value; };
struct Field004312a5_50_unsigned { char prefix[50]; unsigned value; };
struct Field004312a5_4256_unsigned { char prefix[4256]; unsigned value; };
struct RetailRecord004312a5 {
    void operation004312a5Void(unsigned arg1);
};
void RetailRecord004312a5::operation004312a5Void(unsigned arg1)
{
    if (((Field004312a5_4252_unsigned*)(this))->value != 0) {
        ((Field004312a5_54_unsigned*)(arg1))->value = ((Field004312a5_4252_unsigned*)(this))->value;
        ((Field004312a5_50_unsigned*)(((Field004312a5_4252_unsigned*)(this))->value))->value = arg1;
        ((Field004312a5_4252_unsigned*)(this))->value = arg1;
    } else {
        ((Field004312a5_4252_unsigned*)(this))->value = arg1;
        ((Field004312a5_4256_unsigned*)(this))->value = arg1;
        ((Field004312a5_54_unsigned*)(arg1))->value = 0;
    }
    ((Field004312a5_50_unsigned*)(arg1))->value = 0;
}

struct Target0043146f_004987BB { unsigned fn0043146f_004987BB(unsigned, unsigned); };
struct Target0043146f_00498C5D { unsigned fn0043146f_00498C5D(unsigned); };
extern "C" unsigned global0043146f_00533210;
struct RetailRecord0043146f {
    unsigned fn0043146f_00431328(unsigned, unsigned, unsigned);
    unsigned operation0043146fResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0043146f::operation0043146fResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    local4 = ((Target0043146f_004987BB*)(global0043146f_00533210))->fn0043146f_004987BB(arg1, 0);
    fn0043146f_00431328(local4, arg2, arg3);
    return (unsigned)(((Target0043146f_00498C5D*)(global0043146f_00533210))->fn0043146f_00498C5D(local4));
}

struct Field004342e6_50_unsigned { char prefix[50]; unsigned value; };
struct Field004342e6_54_unsigned { char prefix[54]; unsigned value; };
struct Field004342e6_4256_unsigned { char prefix[4256]; unsigned value; };
struct Field004342e6_4252_unsigned { char prefix[4252]; unsigned value; };
struct RetailRecord004342e6 {
    void operation004342e6Void(unsigned arg1);
};
void RetailRecord004342e6::operation004342e6Void(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field004342e6_50_unsigned*)(arg1))->value;
    local8 = ((Field004342e6_54_unsigned*)(arg1))->value;
    if (local8 != 0) {
        ((Field004342e6_50_unsigned*)(local8))->value = local4;
    } else {
        ((Field004342e6_4256_unsigned*)(this))->value = local4;
    }
    if (local4 != 0) {
        ((Field004342e6_54_unsigned*)(local4))->value = local8;
    } else {
        ((Field004342e6_4252_unsigned*)(this))->value = local8;
    }
}

struct Field004376e9_1256_unsigned { char prefix[1256]; unsigned value; };
struct RetailRecord004376e9 {
    unsigned fn004376e9_004BE9C4(unsigned, unsigned);
    void operation004376e9Void(unsigned arg1, unsigned arg2);
};
void RetailRecord004376e9::operation004376e9Void(unsigned arg1, unsigned arg2)
{
    if (((Field004376e9_1256_unsigned*)(this))->value != 0) {
        return;
    }
    fn004376e9_004BE9C4(arg1, arg2);
}

struct Target004377ea_0046E015 { unsigned fn004377ea_0046E015(unsigned); };
struct Field004377ea_1256_unsigned { char prefix[1256]; unsigned value; };
struct Field004377ea_1260_unsigned { char prefix[1260]; unsigned value; };
struct RetailRecord004377ea {
    unsigned fn004377ea_0043F9E8(unsigned);
    unsigned fn004377ea_004BC080(unsigned);
    void operation004377eaVoid(unsigned arg1);
};
void RetailRecord004377ea::operation004377eaVoid(unsigned arg1)
{
    fn004377ea_0043F9E8(arg1);
    if (arg1 == 0) {
        if (((Field004377ea_1256_unsigned*)(this))->value != 0) {
            if (((Target004377ea_0046E015*)(((Field004377ea_1256_unsigned*)(this))->value))->fn004377ea_0046E015(0) == 0) {
                fn004377ea_004BC080(0);
            }
        }
        if (((Field004377ea_1260_unsigned*)(this))->value != 0) {
            ((Target004377ea_0046E015*)(((Field004377ea_1260_unsigned*)(this))->value))->fn004377ea_0046E015(0);
        }
    }
}

struct Target0043ddf8_004C22F1 { unsigned fn0043ddf8_004C22F1(unsigned); };
struct Field0043ddf8_304_unsigned { char prefix[304]; unsigned value; };
extern "C" unsigned global0043ddf8_00533214;
extern "C" unsigned fn0043ddf8_0043DBCA();
struct RetailRecord0043ddf8 {
    unsigned fn0043ddf8_0043D29E();
    void operation0043ddf8Void();
};
void RetailRecord0043ddf8::operation0043ddf8Void()
{
    fn0043ddf8_0043DBCA();
    if (((Field0043ddf8_304_unsigned*)(this))->value != 0) {
        ((Field0043ddf8_304_unsigned*)(this))->value = 0;
        fn0043ddf8_0043D29E();
        ((Target0043ddf8_004C22F1*)(global0043ddf8_00533214))->fn0043ddf8_004C22F1(5);
    }
}

struct Target0043f442_004987BB { unsigned fn0043f442_004987BB(unsigned, unsigned); };
struct Target0043f442_00498C5D { unsigned fn0043f442_00498C5D(unsigned); };
extern "C" unsigned global0043f442_00533210;
struct RetailRecord0043f442 {
    unsigned fn0043f442_0043F2FB(unsigned, unsigned, unsigned);
    unsigned operation0043f442Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0043f442::operation0043f442Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    local4 = ((Target0043f442_004987BB*)(global0043f442_00533210))->fn0043f442_004987BB(arg1, 0);
    fn0043f442_0043F2FB(local4, arg2, arg3);
    return (unsigned)(((Target0043f442_00498C5D*)(global0043f442_00533210))->fn0043f442_00498C5D(local4));
}

struct Target00440503_0041BF43 { unsigned fn00440503_0041BF43(unsigned); };
struct Field00440503_441_unsigned { char prefix[441]; unsigned value; };
struct Field00440503_429_unsigned { char prefix[429]; unsigned value; };
struct Field00440503_585_unsignedchar { char prefix[585]; unsigned char value; };
struct Field00440503_433_unsigned { char prefix[433]; unsigned value; };
struct RetailRecord00440503 {
    void operation00440503Void();
};
void RetailRecord00440503::operation00440503Void()
{
    if (((Field00440503_441_unsigned*)(this))->value != 0) {
        ((Target00440503_0041BF43*)(((Field00440503_441_unsigned*)(this))->value))->fn00440503_0041BF43(((Field00440503_429_unsigned*)(this))->value);
    }
    *(unsigned char*)(((Field00440503_433_unsigned*)(this))->value) = (unsigned char)(((Field00440503_585_unsignedchar*)(this))->value);
}

extern "C" unsigned fn004413b9_0050F6F0(unsigned, unsigned);
extern "C" unsigned fn004413b9_0050F580(unsigned, unsigned);
extern "C" unsigned fn004413b9_0050F4B0(unsigned);
extern "C" unsigned operation004413b9Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    local8 = 0;
    local4 = fn004413b9_0050F6F0(arg1, 32770);
    if (local4 != 0xffffffffu) {
        if (fn004413b9_0050F580(local4, arg2) == 0) {
            local8 = 1;
        }
        fn004413b9_0050F4B0(local4);
    }
    return (unsigned)(local8);
}

struct RetailRecord00443bf3 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual unsigned slot6(unsigned);
    unsigned fn00443bf3_004BE535(unsigned, unsigned);
    unsigned operation00443bf3Result();
};
unsigned RetailRecord00443bf3::operation00443bf3Result()
{
    return (unsigned)(slot6(fn00443bf3_004BE535(2, 100)));
}

struct Block00444106Size20 { unsigned char bytes[20]; };
struct RetailRecord00444106 {
    void operation00444106Void(unsigned arg1);
};
void RetailRecord00444106::operation00444106Void(unsigned arg1)
{
    *(Block00444106Size20*)(arg1) = *(Block00444106Size20*)((this + 65));
}

struct Target004447d2_004ED8B2 { unsigned fn004447d2_004ED8B2(unsigned); };
struct Field004447d2_5026_unsigned { char prefix[5026]; unsigned value; };
extern "C" unsigned global004447d2_005333A4;
struct RetailRecord004447d2 {
    unsigned operation004447d2Result(unsigned arg1);
};
unsigned RetailRecord004447d2::operation004447d2Result(unsigned arg1)
{
    ((Field004447d2_5026_unsigned*)(this))->value = (short)(*(unsigned short*)&arg1);
    ((Field004447d2_5026_unsigned*)(this))->value <<= 12;
    return (unsigned)(((Target004447d2_004ED8B2*)(global004447d2_005333A4))->fn004447d2_004ED8B2(arg1));
}

struct Target00444810_004ED881 { unsigned fn00444810_004ED881(unsigned); };
struct Field00444810_5022_unsigned { char prefix[5022]; unsigned value; };
extern "C" unsigned global00444810_005333A4;
struct RetailRecord00444810 {
    unsigned operation00444810Result(unsigned arg1);
};
unsigned RetailRecord00444810::operation00444810Result(unsigned arg1)
{
    ((Field00444810_5022_unsigned*)(this))->value = (short)(*(unsigned short*)&arg1);
    ((Field00444810_5022_unsigned*)(this))->value <<= 12;
    return (unsigned)(((Target00444810_004ED881*)(global00444810_005333A4))->fn00444810_004ED881(arg1));
}

struct Target0044484e_004ED8E3 { unsigned fn0044484e_004ED8E3(unsigned); };
struct Field0044484e_5020_unsignedshort { char prefix[5020]; unsigned short value; };
extern "C" unsigned global0044484e_005333A4;
struct RetailRecord0044484e {
    unsigned operation0044484eResult(unsigned arg1);
};
unsigned RetailRecord0044484e::operation0044484eResult(unsigned arg1)
{
    ((Field0044484e_5020_unsignedshort*)(this))->value = (unsigned short)(*(unsigned short*)&arg1);
    return (unsigned)(((Target0044484e_004ED8E3*)(global0044484e_005333A4))->fn0044484e_004ED8E3(arg1));
}

struct Block00444a5bSize20 { unsigned char bytes[20]; };
struct RetailRecord00444a5b {
    void operation00444a5bVoid(unsigned arg1);
};
void RetailRecord00444a5b::operation00444a5bVoid(unsigned arg1)
{
    *(Block00444a5bSize20*)((this + 65)) = *(Block00444a5bSize20*)(arg1);
}

struct RetailRecord00446606 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00446606_004BE596(unsigned);
    void operation00446606Void(unsigned arg1);
};
void RetailRecord00446606::operation00446606Void(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block44662d: ;
        fn00446606_004BE596(arg1);
        break;
    }
}

struct Field00446e16_602_unsigned { char prefix[602]; unsigned value; };
struct Field00446e16_606_unsigned { char prefix[606]; unsigned value; };
struct Field00446e16_610_unsigned { char prefix[610]; unsigned value; };
struct Field00446e16_614_unsigned { char prefix[614]; unsigned value; };
struct Field00446e16_618_unsigned { char prefix[618]; unsigned value; };
struct Field00446e16_622_unsigned { char prefix[622]; unsigned value; };
struct Field00446e16_634_unsignedchar { char prefix[634]; unsigned char value; };
struct Field00446e16_659_unsigned { char prefix[659]; unsigned value; };
struct RetailRecord00446e16 {
    unsigned fn00446e16_004BD0C8();
    unsigned operation00446e16Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7);
};
unsigned RetailRecord00446e16::operation00446e16Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7)
{
    ((Field00446e16_602_unsigned*)(this))->value = arg1;
    ((Field00446e16_606_unsigned*)(this))->value = arg2;
    ((Field00446e16_610_unsigned*)(this))->value = arg3;
    ((Field00446e16_614_unsigned*)(this))->value = arg4;
    ((Field00446e16_618_unsigned*)(this))->value = arg5;
    ((Field00446e16_622_unsigned*)(this))->value = arg6;
    ((Field00446e16_634_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&arg7);
    ((Field00446e16_659_unsigned*)(this))->value = 0;
    fn00446e16_004BD0C8();
    return (unsigned)(0);
}

struct Target004475e9_004987BB { unsigned fn004475e9_004987BB(unsigned, unsigned); };
struct Target004475e9_004992EE { unsigned fn004475e9_004992EE(unsigned, unsigned); };
struct Target004475e9_00498C5D { unsigned fn004475e9_00498C5D(unsigned); };
extern "C" unsigned global004475e9_00532094;
extern "C" unsigned global004475e9_00533210;
extern "C" unsigned fn004475e9_0051C190(unsigned);
extern "C" unsigned operation004475e9Result(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local8 = 0;
    if (arg1 != 0) {
        local4 = ((Target004475e9_004987BB*)(global004475e9_00533210))->fn004475e9_004987BB(global004475e9_00532094, 0);
        if (local4 != 0) {
            arg1 = fn004475e9_0051C190(arg1);
            if (((Target004475e9_004992EE*)(global004475e9_00533210))->fn004475e9_004992EE(local4, arg1) != 0xffffffffu) {
                local8 = 1;
            }
            ((Target004475e9_00498C5D*)(global004475e9_00533210))->fn004475e9_00498C5D(local4);
        }
    }
    return (unsigned)(local8);
}

struct Target004479ba_004C13A0 { unsigned fn004479ba_004C13A0(unsigned); };
struct Target004479ba_004A1A6C { unsigned fn004479ba_004A1A6C(unsigned, unsigned, unsigned); };
struct Target004479ba_004C1717 { unsigned fn004479ba_004C1717(); };
struct Dispatch004479baSlot45Args0 {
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
struct Field004479ba_606_unsigned { char prefix[606]; unsigned value; };
struct Field004479ba_610_unsigned { char prefix[610]; unsigned value; };
struct Field004479ba_397_unsigned { char prefix[397]; unsigned value; };
struct Field004479ba_630_unsigned { char prefix[630]; unsigned value; };
struct Field004479ba_626_unsigned { char prefix[626]; unsigned value; };
struct Field004479ba_614_unsigned { char prefix[614]; unsigned value; };
struct Field004479ba_196_unsigned { char prefix[196]; unsigned value; };
extern "C" unsigned global004479ba_00533214;
extern "C" unsigned global004479ba_00533220;
struct RetailRecord004479ba {
    unsigned fn004479ba_00447AB4();
    unsigned fn004479ba_00447FC8();
    void operation004479baVoid();
};
void RetailRecord004479ba::operation004479baVoid()
{
    unsigned local4;
    fn004479ba_00447AB4();
    if (((Field004479ba_606_unsigned*)(this))->value != 0) {
        fn004479ba_00447FC8();
    } else {
        if (((Field004479ba_610_unsigned*)(this))->value != 0) {
        } else {
            local4 = ((Target004479ba_004C13A0*)(global004479ba_00533214))->fn004479ba_004C13A0(0);
            ((Target004479ba_004A1A6C*)(local4))->fn004479ba_004A1A6C(((Field004479ba_626_unsigned*)(this))->value, ((Field004479ba_630_unsigned*)(this))->value, ((Field004479ba_397_unsigned*)(this))->value);
            ((Target004479ba_004C1717*)(global004479ba_00533214))->fn004479ba_004C1717();
            if ((int)((Field004479ba_614_unsigned*)(this))->value >= (int)0) {
                ((Dispatch004479baSlot45Args0*)(((Field004479ba_196_unsigned*)(global004479ba_00533220))->value))->invoke();
            }
        }
    }
}

extern "C" __declspec(dllimport) unsigned __stdcall import004494d3_GetPrivateProfileStringA(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned operation004494d3Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6)
{
    return (unsigned)(import004494d3_GetPrivateProfileStringA(arg1, arg2, arg3, arg4, arg5, arg6));
}

extern "C" __declspec(dllimport) unsigned __stdcall import00449501_WritePrivateProfileStringA(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned operation00449501Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    return (unsigned)(import00449501_WritePrivateProfileStringA(arg1, arg2, arg3, arg4));
}

extern "C" unsigned char data0044ec51_558d00[];
struct Target0044ec51_004890E6 { unsigned fn0044ec51_004890E6(unsigned); };
struct Field0044ec51_28_unsigned { char prefix[28]; unsigned value; };
struct RetailRecord0044ec51 {
    void operation0044ec51Void(unsigned arg1);
};
void RetailRecord0044ec51::operation0044ec51Void(unsigned arg1)
{
    if (((Field0044ec51_28_unsigned*)(arg1))->value == 2501) {
        ((Target0044ec51_004890E6*)((unsigned)data0044ec51_558d00))->fn0044ec51_004890E6(arg1);
    }
}

struct Field0045414b_3231_unsignedchar { char prefix[3231]; unsigned char value; };
struct RetailRecord0045414b {
    unsigned fn0045414b_0043FC4C();
    unsigned fn0045414b_0045440B();
    void operation0045414bVoid();
};
void RetailRecord0045414b::operation0045414bVoid()
{
    fn0045414b_0043FC4C();
    if (((unsigned char)(((Field0045414b_3231_unsignedchar*)(this))->value) & 1) != 0) {
        fn0045414b_0045440B();
    }
}

struct Field004552be_1529_unsigned { char prefix[1529]; unsigned value; };
struct RetailRecord004552be {
    unsigned fn004552be_00454914(unsigned, unsigned);
    void operation004552beVoid(unsigned arg1);
};
void RetailRecord004552be::operation004552beVoid(unsigned arg1)
{
    if (((Field004552be_1529_unsigned*)(this))->value == arg1) {
        return;
    }
    if ((int)((Field004552be_1529_unsigned*)(this))->value >= (int)0) {
        fn004552be_00454914(((Field004552be_1529_unsigned*)(this))->value, 0);
    }
    ((Field004552be_1529_unsigned*)(this))->value = arg1;
    if ((int)((Field004552be_1529_unsigned*)(this))->value >= (int)0) {
        fn004552be_00454914(arg1, 1);
    }
}

struct Field00458b25_385_unsigned { char prefix[385]; unsigned value; };
struct RetailRecord00458b25 {
    unsigned fn00458b25_004BC080(unsigned);
    void operation00458b25Void();
};
void RetailRecord00458b25::operation00458b25Void()
{
    if (((Field00458b25_385_unsigned*)(this))->value != 0) {
        fn00458b25_004BC080(2);
    }
}

struct Target0045e23f_004F0610 { unsigned fn0045e23f_004F0610(); };
struct Target0045e23f_004EB9D4 { unsigned fn0045e23f_004EB9D4(); };
struct Target0045e23f_004EB914 { unsigned fn0045e23f_004EB914(); };
extern "C" unsigned global0045e23f_005333A4;
extern "C" unsigned global0045e23f_005333A8;
extern "C" unsigned fn0045e23f_00415344();
extern "C" unsigned operation0045e23fResult()
{
    if (global0045e23f_005333A4 != 0) {
        ((Target0045e23f_004F0610*)(global0045e23f_005333A4))->fn0045e23f_004F0610();
    }
    if (global0045e23f_005333A8 != 0) {
        ((Target0045e23f_004EB9D4*)(global0045e23f_005333A8))->fn0045e23f_004EB9D4();
        ((Target0045e23f_004EB914*)(global0045e23f_005333A8))->fn0045e23f_004EB914();
    }
    return (unsigned)(fn0045e23f_00415344());
}

extern "C" unsigned char global0045e28f_0052F898;
extern "C" unsigned char global0045e28f_0052F89C;
extern "C" unsigned fn0045e28f_00415417();
extern "C" unsigned fn0045e28f_0041546A();
extern "C" void operation0045e28fVoid()
{
    if (global0045e28f_0052F898 != 0) {
        fn0045e28f_00415417();
    }
    if (global0045e28f_0052F89C != 0) {
        fn0045e28f_0041546A();
    }
}

extern "C" __declspec(dllimport) unsigned __stdcall import00461718_BitBlt(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
struct Field00461718_32_unsigned { char prefix[32]; unsigned value; };
struct Field00461718_28_unsigned { char prefix[28]; unsigned value; };
struct Field00461718_24_unsigned { char prefix[24]; unsigned value; };
extern "C" unsigned global00461718_0055B1E8;
extern "C" void operation00461718Void(unsigned arg1, unsigned arg2)
{
    switch (arg1) {
        case 2751: 
        import00461718_BitBlt(((Field00461718_24_unsigned*)(arg2))->value, ((Field00461718_28_unsigned*)(arg2))->value, ((Field00461718_32_unsigned*)(arg2))->value, 320, 102, global00461718_0055B1E8, 0, 0, 13369376);
        break;
    }
}

struct Field00462ebc_10_unsignedchar { char prefix[10]; unsigned char value; };
struct RetailRecord00462ebc {
    unsigned fn00462ebc_00462E53(unsigned);
    void operation00462ebcVoid(unsigned arg1);
};
void RetailRecord00462ebc::operation00462ebcVoid(unsigned arg1)
{
    unsigned local4;
    local4 = fn00462ebc_00462E53(arg1);
    if (local4 != 0) {
        *(unsigned short*)(local4) = 65535;
        ((Field00462ebc_10_unsignedchar*)(local4))->value = 0;
    }
}

struct Field00462efc_10_unsignedchar { char prefix[10]; unsigned char value; };
struct RetailRecord00462efc {
    void operation00462efcVoid(unsigned arg1);
};
void RetailRecord00462efc::operation00462efcVoid(unsigned arg1)
{
    *(unsigned short*)(arg1) = 65535;
    ((Field00462efc_10_unsignedchar*)(arg1))->value = 0;
}

extern "C" unsigned fn00465c8f_004242BB(unsigned);
struct RetailRecord00465c8f {
    unsigned operation00465c8fResult();
};
unsigned RetailRecord00465c8f::operation00465c8fResult()
{
    unsigned local4;
    unsigned local8;
    local4 = *(unsigned*)(this);
    local8 = local4;
    return (unsigned)(fn00465c8f_004242BB(local8));
}

extern "C" unsigned char data0046755c_55b238[];
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct RetailRecord0046755c {
    void operation0046755cVoid();
};
void RetailRecord0046755c::operation0046755cVoid()
{
    memset((void*)((unsigned)data0046755c_55b238), 0, 128);
}

struct Field00467cad_138_unsignedchar { char prefix[138]; unsigned char value; };
struct Field00467cad_24_unsignedchar { char prefix[24]; unsigned char value; };
struct Field00467cad_33_unsignedchar { char prefix[33]; unsigned char value; };
struct Field00467cad_83_unsignedchar { char prefix[83]; unsigned char value; };
struct Field00467cad_134_unsignedchar { char prefix[134]; unsigned char value; };
struct Field00467cad_282_unsignedchar { char prefix[282]; unsigned char value; };
struct Field00467cad_70_unsignedchar { char prefix[70]; unsigned char value; };
struct Field00467cad_64_unsignedchar { char prefix[64]; unsigned char value; };
struct RetailRecord00467cad {
    void operation00467cadVoid(unsigned arg1);
};
void RetailRecord00467cad::operation00467cadVoid(unsigned arg1)
{
    if (((Field00467cad_138_unsignedchar*)(arg1))->value != 0) {
        ((Field00467cad_138_unsignedchar*)(arg1))->value = 0;
        ((Field00467cad_24_unsignedchar*)(arg1))->value = 0;
        ((Field00467cad_33_unsignedchar*)(arg1))->value = 0;
        ((Field00467cad_83_unsignedchar*)(arg1))->value = 0;
        ((Field00467cad_134_unsignedchar*)(arg1))->value = 0;
        ((Field00467cad_282_unsignedchar*)(arg1))->value = 0;
        ((Field00467cad_70_unsignedchar*)(arg1))->value = 0;
        ((Field00467cad_64_unsignedchar*)(arg1))->value = 0;
    }
}

struct RetailRecord00468925 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00468925_004BE596(unsigned);
    void operation00468925Void(unsigned arg1);
};
void RetailRecord00468925::operation00468925Void(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block46894c: ;
        fn00468925_004BE596(arg1);
        break;
    }
}

struct Field0046cc95_269_unsignedchar { char prefix[269]; unsigned char value; };
struct RetailRecord0046cc95 {
    unsigned fn0046cc95_0046BAD6();
    unsigned operation0046cc95Result(unsigned arg1);
};
unsigned RetailRecord0046cc95::operation0046cc95Result(unsigned arg1)
{
    ((Field0046cc95_269_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field0046cc95_269_unsignedchar*)(this))->value) ^ 1));
    return (unsigned)(fn0046cc95_0046BAD6());
}

struct Target0046e29f_00481DE3 { unsigned fn0046e29f_00481DE3(unsigned, unsigned, unsigned); };
struct Field0046e29f_35_unsigned { char prefix[35]; unsigned value; };
struct RetailRecord0046e29f {
    unsigned operation0046e29fResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0046e29f::operation0046e29fResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    if (*(unsigned char*)(this) != 0) {
        if ((int)arg3 <= (int)256) {
            if ((int)arg2 >= (int)0) {
                if ((int)arg2 < (int)256) {
                    if ((int)(arg3 + arg2) <= (int)256) {
                        ((Target0046e29f_00481DE3*)(((Field0046e29f_35_unsigned*)(this))->value))->fn0046e29f_00481DE3(arg1, arg2, arg3);
                        return (unsigned)(1);
                    }
                }
            }
        }
    }
    return (unsigned)(0);
}

struct Dispatch0046e3fcSlot3Args1 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual unsigned invoke(unsigned);
};
struct Field0046e3fc_35_unsigned { char prefix[35]; unsigned value; };
struct RetailRecord0046e3fc {
    unsigned operation0046e3fcResult();
};
unsigned RetailRecord0046e3fc::operation0046e3fcResult()
{
    if (*(unsigned char*)(this) != 0) {
        ((Dispatch0046e3fcSlot3Args1*)(((Field0046e3fc_35_unsigned*)(this))->value))->invoke(0);
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

struct Dispatch0046e440Slot3Args1 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual unsigned invoke(unsigned);
};
struct Target0046e440_004870AE { unsigned fn0046e440_004870AE(); };
struct Field0046e440_35_unsigned { char prefix[35]; unsigned value; };
struct RetailRecord0046e440 {
    unsigned operation0046e440Result();
};
unsigned RetailRecord0046e440::operation0046e440Result()
{
    if (*(unsigned char*)(this) != 0) {
        ((Dispatch0046e440Slot3Args1*)(((Field0046e440_35_unsigned*)(this))->value))->invoke(0);
        ((Target0046e440_004870AE*)(((Field0046e440_35_unsigned*)(this))->value))->fn0046e440_004870AE();
        ((Dispatch0046e440Slot3Args1*)(((Field0046e440_35_unsigned*)(this))->value))->invoke(0);
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

struct Target0046e964_004CE0B3 { unsigned fn0046e964_004CE0B3(unsigned); };
struct Target0046e964_004CD701 { unsigned fn0046e964_004CD701(); };
struct Field0046e964_212_unsigned { char prefix[212]; unsigned value; };
struct Field0046e964_4605_unsignedchar { char prefix[4605]; unsigned char value; };
extern "C" unsigned global0046e964_00533214;
struct RetailRecord0046e964 {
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
    unsigned fn0046e964_00430294();
    unsigned fn0046e964_00433F0C(unsigned, unsigned, unsigned);
    unsigned operation0046e964Result();
};
unsigned RetailRecord0046e964::operation0046e964Result()
{
    fn0046e964_00430294();
    ((Target0046e964_004CE0B3*)(((Field0046e964_212_unsigned*)(global0046e964_00533214))->value))->fn0046e964_004CE0B3(1);
    if (((unsigned char)(((Field0046e964_4605_unsignedchar*)(this))->value) & 1) == 0) {
        slot41();
        fn0046e964_00433F0C(96, 3, 1);
        ((Field0046e964_4605_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field0046e964_4605_unsignedchar*)(this))->value) | 1));
    }
    return (unsigned)(((Target0046e964_004CD701*)(((Field0046e964_212_unsigned*)(global0046e964_00533214))->value))->fn0046e964_004CD701());
}

struct Dispatch0046e9ebSlot10Args4 {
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
struct Dispatch0046e9ebSlot12Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field0046e9eb_4619_unsigned { char prefix[4619]; unsigned value; };
struct RetailRecord0046e9eb {
    unsigned operation0046e9ebResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0046e9eb::operation0046e9ebResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    ((Dispatch0046e9ebSlot10Args4*)(((Field0046e9eb_4619_unsigned*)(this))->value))->invoke((unsigned)&(local8), 252, 0, 0);
    local4 = ((Dispatch0046e9ebSlot12Args2*)(((Field0046e9eb_4619_unsigned*)(this))->value))->invoke((arg1 - 257), (arg2 - 43));
    if ((int)local4 < (int)0) {
        local4 = 0;
    }
    return (unsigned)(local4);
}

struct Dispatch004707a3Slot45Args0 {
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
struct Field004707a3_6695_unsigned { char prefix[6695]; unsigned value; };
struct RetailRecord004707a3 {
    unsigned fn004707a3_00432498();
    unsigned operation004707a3Result();
};
unsigned RetailRecord004707a3::operation004707a3Result()
{
    fn004707a3_00432498();
    return (unsigned)(((Dispatch004707a3Slot45Args0*)(((Field004707a3_6695_unsigned*)(this))->value))->invoke());
}

struct Field00471155_4276_unsigned { char prefix[4276]; unsigned value; };
struct Field00471155_6691_unsigned { char prefix[6691]; unsigned value; };
struct RetailRecord00471155 {
    unsigned fn00471155_004339B7();
    void operation00471155Void();
};
void RetailRecord00471155::operation00471155Void()
{
    unsigned local4;
    fn00471155_004339B7();
    local4 = ((Field00471155_4276_unsigned*)(this))->value;
    *(unsigned*)(local4) = ((Field00471155_6691_unsigned*)(this))->value;
    local4 += 4;
}

struct Field00472cc3_316_unsigned { char prefix[316]; unsigned value; };
struct RetailRecord00472cc3 {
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
    unsigned fn00472cc3_00471CF6(unsigned);
    unsigned operation00472cc3Result(unsigned arg1);
};
unsigned RetailRecord00472cc3::operation00472cc3Result(unsigned arg1)
{
    ((Field00472cc3_316_unsigned*)(this))->value = arg1;
    fn00472cc3_00471CF6(1);
    return (unsigned)(slot45());
}

struct RetailRecord00472cff {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00472cff_004B90C2(unsigned);
    void operation00472cffVoid(unsigned arg1);
};
void RetailRecord00472cff::operation00472cffVoid(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block472d26: ;
        fn00472cff_004B90C2(arg1);
        break;
    }
}

struct Dispatch00474641Slot43Args0 {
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
struct Field00474641_1257_unsigned { char prefix[1257]; unsigned value; };
struct RetailRecord00474641 {
    unsigned fn00474641_0043F65B(unsigned);
    unsigned fn00474641_004BE535(unsigned);
    unsigned fn00474641_00473EE5(unsigned);
    unsigned fn00474641_00473C3F(unsigned);
    void operation00474641Void(unsigned arg1);
};
void RetailRecord00474641::operation00474641Void(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    fn00474641_0043F65B(arg1);
    switch (arg1) {
        case 39: 
        ++((Field00474641_1257_unsigned*)(this))->value;
        if ((int)((Field00474641_1257_unsigned*)(this))->value > (int)4) {
            ((Field00474641_1257_unsigned*)(this))->value = 0;
        }
        *(unsigned char*)&local4 = 1;
        break;
        case 37: 
        --((Field00474641_1257_unsigned*)(this))->value;
        if ((int)((Field00474641_1257_unsigned*)(this))->value < (int)0) {
            ((Field00474641_1257_unsigned*)(this))->value = 4;
        }
        *(unsigned char*)&local4 = 1;
        break;
        default: 
        block4746c2: ;
        *(unsigned char*)&local4 = 0;
        break;
    }
    if (*(unsigned char*)&local4 != 0) {
        local8 = fn00474641_004BE535((((Field00474641_1257_unsigned*)(this))->value + 2200));
        ((Dispatch00474641Slot43Args0*)(local8))->invoke();
        fn00474641_00473EE5(1);
        fn00474641_00473C3F(1);
    }
}

struct Field00474af9_1261_unsigned { char prefix[1261]; unsigned value; };
struct RetailRecord00474af9 {
    unsigned fn00474af9_00473C3F(unsigned);
    void operation00474af9Void(unsigned arg1);
};
void RetailRecord00474af9::operation00474af9Void(unsigned arg1)
{
    if (arg1 == 0) {
        ((Field00474af9_1261_unsigned*)(this))->value ^= 1;
        fn00474af9_00473C3F(0xffffffffu);
    }
}

struct RetailRecord004769f0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn004769f0_004BE596(unsigned);
    void operation004769f0Void(unsigned arg1);
};
void RetailRecord004769f0::operation004769f0Void(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block476a17: ;
        fn004769f0_004BE596(arg1);
        break;
    }
}

struct RetailRecord00477820 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00477820_004BE596(unsigned);
    void operation00477820Void(unsigned arg1);
};
void RetailRecord00477820::operation00477820Void(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block477847: ;
        fn00477820_004BE596(arg1);
        break;
    }
}

struct Dispatch00479d37Slot17Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00479d37_288_unsigned { char prefix[288]; unsigned value; };
extern "C" unsigned global00479d37_00533220;
struct RetailRecord00479d37 {
    void operation00479d37Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00479d37::operation00479d37Void(unsigned arg1, unsigned arg2)
{
    if (((Field00479d37_288_unsigned*)(this))->value == 0) {
        ((Dispatch00479d37Slot17Args2*)(global00479d37_00533220))->invoke(arg1, arg2);
    }
}

struct Dispatch00479d77Slot18Args2 {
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
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field00479d77_288_unsigned { char prefix[288]; unsigned value; };
extern "C" unsigned global00479d77_00533220;
struct RetailRecord00479d77 {
    void operation00479d77Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00479d77::operation00479d77Void(unsigned arg1, unsigned arg2)
{
    if (((Field00479d77_288_unsigned*)(this))->value == 0) {
        ((Dispatch00479d77Slot18Args2*)(global00479d77_00533220))->invoke(arg1, arg2);
    }
}

struct Target0047ac42_0047CA04 { unsigned fn0047ac42_0047CA04(unsigned); };
extern "C" unsigned global0047ac42_00534A24;
extern "C" void operation0047ac42Void(unsigned arg1)
{
    if (global0047ac42_00534A24 != 0) {
        ((Target0047ac42_0047CA04*)(global0047ac42_00534A24))->fn0047ac42_0047CA04(arg1);
    }
}

struct Target0047c37b_004C22F1 { unsigned fn0047c37b_004C22F1(unsigned); };
struct Field0047c37b_465_unsigned { char prefix[465]; unsigned value; };
struct Field0047c37b_469_unsigned { char prefix[469]; unsigned value; };
struct Field0047c37b_473_unsigned { char prefix[473]; unsigned value; };
struct Field0047c37b_277_unsigned { char prefix[277]; unsigned value; };
extern "C" unsigned global0047c37b_00533214;
struct RetailRecord0047c37b {
    unsigned fn0047c37b_0047AEA6();
    unsigned fn0047c37b_004BD0C8();
    unsigned operation0047c37bResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0047c37b::operation0047c37bResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    ((Field0047c37b_465_unsigned*)(this))->value = arg3;
    ((Target0047c37b_004C22F1*)(global0047c37b_00533214))->fn0047c37b_004C22F1(5);
    ((Field0047c37b_469_unsigned*)(this))->value = arg1;
    ((Field0047c37b_473_unsigned*)(this))->value = arg2;
    fn0047c37b_0047AEA6();
    fn0047c37b_004BD0C8();
    return (unsigned)(((Field0047c37b_277_unsigned*)(this))->value);
}

extern "C" unsigned fn0047d2bf_004242BB(unsigned);
struct RetailRecord0047d2bf {
    unsigned operation0047d2bfResult();
};
unsigned RetailRecord0047d2bf::operation0047d2bfResult()
{
    unsigned local4;
    unsigned local8;
    local4 = *(unsigned*)(this);
    local8 = local4;
    return (unsigned)(fn0047d2bf_004242BB(local8));
}

extern "C" void operation00480eebVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5)
{
    arg1 = 0;
    *(unsigned char*)&arg2 = 0;
    arg3 = 0;
    *(unsigned char*)&arg4 = 0;
    arg5 = 0;
}

extern "C" void operation004813edVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)(*(unsigned short*)(arg2));
    *(unsigned short*)&local4 = (unsigned short)((local4 & 31710));
    *(unsigned short*)&local4 >>= 1;
    *(unsigned short*)(arg1) = (unsigned short)(*(unsigned short*)&local4);
}

extern "C" void operation0048147dVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    local8 = *(unsigned*)(arg2);
    local4 = (local8 & 0xff000000u);
    local8 &= 16711422;
    local8 >>= 1;
    local8 += local4;
    *(unsigned*)(arg1) = local8;
}

extern "C" void operation004814bbVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = *(unsigned*)(arg2);
    local4 &= 16711422;
    local4 >>= 1;
    *(unsigned*)(arg1) = local4;
}

extern "C" void operation004814e8Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = *(unsigned*)(arg2);
    local4 &= 0xfefefe00u;
    local4 >>= 1;
    *(unsigned*)(arg1) = local4;
}

extern "C" void operation00481515Void(unsigned arg1, unsigned arg2)
{
    arg1 = 0;
    arg2 = 0;
}

struct Field0048292d_992_unsigned { char prefix[992]; unsigned value; };
extern "C" unsigned fn0048292d_004ADC20();
struct RetailRecord0048292d {
    unsigned operation0048292dResult(unsigned arg1);
};
unsigned RetailRecord0048292d::operation0048292dResult(unsigned arg1)
{
    if (((Field0048292d_992_unsigned*)(this))->value != 8) {
        ((Field0048292d_992_unsigned*)(this))->value = 8;
        fn0048292d_004ADC20();
    }
    return (unsigned)(1);
}

struct Field00486e06_984_unsigned { char prefix[984]; unsigned value; };
struct RetailRecord00486e06 {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned slot2();
    void operation00486e06Void();
};
void RetailRecord00486e06::operation00486e06Void()
{
    ((Field00486e06_984_unsigned*)(this))->value = 1;
    slot2();
    ((Field00486e06_984_unsigned*)(this))->value = 0;
}

struct Target0048aee4_004CE0B3 { unsigned fn0048aee4_004CE0B3(unsigned); };
struct Target0048aee4_004CD701 { unsigned fn0048aee4_004CD701(); };
struct Field0048aee4_4605_unsignedchar { char prefix[4605]; unsigned char value; };
struct Field0048aee4_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global0048aee4_00533214;
struct RetailRecord0048aee4 {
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
    virtual void slot61();
    virtual unsigned slot62();
    unsigned fn0048aee4_00430294();
    unsigned fn0048aee4_00433F0C(unsigned, unsigned, unsigned);
    void operation0048aee4Void();
};
void RetailRecord0048aee4::operation0048aee4Void()
{
    fn0048aee4_00430294();
    slot62();
    if (((unsigned char)(((Field0048aee4_4605_unsignedchar*)(this))->value) & 1) == 0) {
        ((Target0048aee4_004CE0B3*)(((Field0048aee4_212_unsigned*)(global0048aee4_00533214))->value))->fn0048aee4_004CE0B3(1);
        slot41();
        fn0048aee4_00433F0C(96, 14, 1);
        ((Target0048aee4_004CD701*)(((Field0048aee4_212_unsigned*)(global0048aee4_00533214))->value))->fn0048aee4_004CD701();
        ((Field0048aee4_4605_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field0048aee4_4605_unsignedchar*)(this))->value) | 1));
    }
}

extern "C" unsigned char data0048b292_533244[];
extern "C" unsigned char data0048b292_534ea8[];
extern "C" __declspec(dllimport) unsigned __stdcall import0048b292_DeleteFileA(unsigned);
extern "C" unsigned char data0048b292_534eb8[];
extern "C" unsigned fn0048b292_0050FF70(unsigned);
struct RetailRecord0048b292 {
    void operation0048b292Void();
};
void RetailRecord0048b292::operation0048b292Void()
{
    if (fn0048b292_0050FF70((unsigned)data0048b292_533244) == 0) {
        import0048b292_DeleteFileA((unsigned)data0048b292_534ea8);
        fn0048b292_0050FF70((unsigned)data0048b292_534eb8);
    }
}

extern "C" unsigned char data0048bc7a_533350[];
extern "C" unsigned char data0048bc7a_534f18[];
struct Target0048bc7a_004987BB { unsigned fn0048bc7a_004987BB(unsigned, unsigned); };
struct Target0048bc7a_00498F59 { unsigned fn0048bc7a_00498F59(unsigned, unsigned, unsigned); };
struct Target0048bc7a_00498C5D { unsigned fn0048bc7a_00498C5D(unsigned); };
extern "C" unsigned global0048bc7a_00533210;
extern "C" unsigned fn0048bc7a_0050FF70(unsigned);
struct RetailRecord0048bc7a {
    unsigned operation0048bc7aResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0048bc7a::operation0048bc7aResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    if (((unsigned char)(*(unsigned char*)&arg3) & 1) != 0) {
        if (fn0048bc7a_0050FF70((unsigned)data0048bc7a_533350) != 0) {
            return (unsigned)(0xffffffffu);
        }
    }
    local8 = 0xffffffffu;
    local4 = ((Target0048bc7a_004987BB*)(global0048bc7a_00533210))->fn0048bc7a_004987BB(arg1, 0);
    if (local4 != 0) {
        if (((Target0048bc7a_00498F59*)(global0048bc7a_00533210))->fn0048bc7a_00498F59(local4, arg2, 256) == 256) {
            if (*(unsigned char*)(arg2) == 1) {
                local8 = 0;
            }
        }
        ((Target0048bc7a_00498C5D*)(global0048bc7a_00533210))->fn0048bc7a_00498C5D(local4);
    }
    if (((unsigned char)(*(unsigned char*)&arg3) & 1) != 0) {
        fn0048bc7a_0050FF70((unsigned)data0048bc7a_534f18);
    }
    return (unsigned)(local8);
}

struct Field0048d0ee_12_unsigned { char prefix[12]; unsigned value; };
struct Field0048d0ee_97_unsigned { char prefix[97]; unsigned value; };
struct RetailRecord0048d0ee {
    unsigned fn0048d0ee_0048CD43(unsigned);
    unsigned fn0048d0ee_004904D2(unsigned, unsigned);
    void operation0048d0eeVoid(unsigned arg1);
};
void RetailRecord0048d0ee::operation0048d0eeVoid(unsigned arg1)
{
    if (((Field0048d0ee_12_unsigned*)(arg1))->value == 0) {
        fn0048d0ee_0048CD43(arg1);
        ((Field0048d0ee_97_unsigned*)(arg1))->value &= 0xfffffffdu;
        fn0048d0ee_004904D2(arg1, 1);
    }
}

struct Field0048e387_12_unsigned { char prefix[12]; unsigned value; };
struct Field0048e387_97_unsigned { char prefix[97]; unsigned value; };
struct RetailRecord0048e387 {
    unsigned fn0048e387_0048CD43(unsigned);
    unsigned fn0048e387_004904D2(unsigned, unsigned);
    void operation0048e387Void(unsigned arg1);
};
void RetailRecord0048e387::operation0048e387Void(unsigned arg1)
{
    if (((Field0048e387_12_unsigned*)(arg1))->value != 2) {
        if (((Field0048e387_12_unsigned*)(arg1))->value != 3) {
            fn0048e387_0048CD43(arg1);
            ((Field0048e387_97_unsigned*)(arg1))->value &= 0xfffffffdu;
            fn0048e387_004904D2(arg1, 2);
        }
    }
}

struct Field0048ebef_1953_unsigned { char prefix[1953]; unsigned value; };
struct Field0048ebef_109_unsigned { char prefix[109]; unsigned value; };
struct Field0048ebef_105_unsigned { char prefix[105]; unsigned value; };
struct Field0048ebef_1957_unsigned { char prefix[1957]; unsigned value; };
struct RetailRecord0048ebef {
    void operation0048ebefVoid(unsigned arg1);
};
void RetailRecord0048ebef::operation0048ebefVoid(unsigned arg1)
{
    if (((Field0048ebef_1953_unsigned*)(this))->value != 0) {
        ((Field0048ebef_109_unsigned*)(arg1))->value = ((Field0048ebef_1953_unsigned*)(this))->value;
        ((Field0048ebef_105_unsigned*)(((Field0048ebef_1953_unsigned*)(this))->value))->value = arg1;
        ((Field0048ebef_1953_unsigned*)(this))->value = arg1;
    } else {
        ((Field0048ebef_1953_unsigned*)(this))->value = arg1;
        ((Field0048ebef_1957_unsigned*)(this))->value = arg1;
        ((Field0048ebef_109_unsigned*)(arg1))->value = 0;
    }
    ((Field0048ebef_105_unsigned*)(arg1))->value = 0;
}

struct Field0048f627_505_unsignedchar { char prefix[505]; unsigned char value; };
struct Field0048f627_819_unsigned { char prefix[819]; unsigned value; };
struct Field0048f627_12_unsigned { char prefix[12]; unsigned value; };
struct Field0048f627_97_unsigned { char prefix[97]; unsigned value; };
struct RetailRecord0048f627 {
    void operation0048f627Void(unsigned arg1);
};
void RetailRecord0048f627::operation0048f627Void(unsigned arg1)
{
    if (((Field0048f627_505_unsignedchar*)(this))->value != 0) {
        return;
    }
    switch (arg1) {
        case 37: case 39: 
        if (((Field0048f627_12_unsigned*)(((Field0048f627_819_unsigned*)(this))->value))->value == 0) {
            ((Field0048f627_97_unsigned*)(((Field0048f627_819_unsigned*)(this))->value))->value &= 0xfffffffdu;
        }
        break;
    }
}

struct Field0048f808_506_unsignedchar { char prefix[506]; unsigned char value; };
struct Field0048f808_819_unsigned { char prefix[819]; unsigned value; };
struct Field0048f808_12_unsigned { char prefix[12]; unsigned value; };
struct RetailRecord0048f808 {
    unsigned fn0048f808_0049081D();
    unsigned fn0048f808_0048D0EE(unsigned);
    unsigned fn0048f808_004907DE(unsigned);
    void operation0048f808Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0048f808::operation0048f808Void(unsigned arg1, unsigned arg2)
{
    if (((Field0048f808_506_unsignedchar*)(this))->value != 0) {
        fn0048f808_0049081D();
        return;
    }
    switch (((Field0048f808_12_unsigned*)(((Field0048f808_819_unsigned*)(this))->value))->value) {
        case 0: 
        fn0048f808_0048D0EE(((Field0048f808_819_unsigned*)(this))->value);
        break;
        case 1: 
        fn0048f808_004907DE(((Field0048f808_819_unsigned*)(this))->value);
        break;
    }
}

struct Field004907de_12_unsigned { char prefix[12]; unsigned value; };
struct RetailRecord004907de {
    unsigned fn004907de_0048CD43(unsigned);
    unsigned fn004907de_004904D2(unsigned, unsigned);
    void operation004907deVoid(unsigned arg1);
};
void RetailRecord004907de::operation004907deVoid(unsigned arg1)
{
    if (((Field004907de_12_unsigned*)(arg1))->value == 1) {
        fn004907de_0048CD43(arg1);
        fn004907de_004904D2(arg1, 0);
    }
}

struct Field004908ba_105_unsigned { char prefix[105]; unsigned value; };
struct Field004908ba_109_unsigned { char prefix[109]; unsigned value; };
struct Field004908ba_1957_unsigned { char prefix[1957]; unsigned value; };
struct Field004908ba_1953_unsigned { char prefix[1953]; unsigned value; };
struct RetailRecord004908ba {
    void operation004908baVoid(unsigned arg1);
};
void RetailRecord004908ba::operation004908baVoid(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field004908ba_105_unsigned*)(arg1))->value;
    local8 = ((Field004908ba_109_unsigned*)(arg1))->value;
    if (local8 != 0) {
        ((Field004908ba_105_unsigned*)(local8))->value = local4;
    } else {
        ((Field004908ba_1957_unsigned*)(this))->value = local4;
    }
    if (local4 != 0) {
        ((Field004908ba_109_unsigned*)(local4))->value = local8;
    } else {
        ((Field004908ba_1953_unsigned*)(this))->value = local8;
    }
}

extern "C" unsigned char data00490ade_535058[];
extern "C" unsigned char data00490ade_534fb0[];
struct Field00490ade_12_unsigned { char prefix[12]; unsigned value; };
struct Field00490ade_28_unsigned { char prefix[28]; unsigned value; };
struct Field00490ade_72_unsigned { char prefix[72]; unsigned value; };
struct Field00490ade_93_unsigned { char prefix[93]; unsigned value; };
struct Field00490ade_97_unsigned { char prefix[97]; unsigned value; };
struct RetailRecord00490ade {
    unsigned fn00490ade_004907DE(unsigned);
    void operation00490adeVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord00490ade::operation00490adeVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field00490ade_12_unsigned*)(arg1))->value;
    switch (local4) {
        case 1: 
        fn00490ade_004907DE(arg1);
        case 0: 
        if (*(unsigned*)(arg1) == 0) {
            local8 = (unsigned)data00490ade_535058;
        } else {
            local8 = (unsigned)data00490ade_534fb0;
        }
        if (local4 == 1) {
            ((Field00490ade_72_unsigned*)(arg1))->value = ((unsigned*)(local8))[(((Field00490ade_28_unsigned*)(arg1))->value * 3)];
        } else {
            ((Field00490ade_72_unsigned*)(arg1))->value = 1;
        }
        ((Field00490ade_93_unsigned*)(arg1))->value = arg2;
        ((Field00490ade_97_unsigned*)(arg1))->value |= 2;
        break;
    }
}

struct RetailRecord00494caa {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned slot5();
    unsigned fn00494caa_004BE596(unsigned);
    void operation00494caaVoid(unsigned arg1);
};
void RetailRecord00494caa::operation00494caaVoid(unsigned arg1)
{
    switch (arg1) {
        case 112: 
        slot5();
        break;
        default: 
        block494cd1: ;
        fn00494caa_004BE596(arg1);
        break;
    }
}

struct Field00495bd4_85_unsignedchar { char prefix[85]; unsigned char value; };
struct Field00495bd4_84_unsignedchar { char prefix[84]; unsigned char value; };
struct Field00495bd4_83_unsignedchar { char prefix[83]; unsigned char value; };
struct RetailRecord00495bd4 {
    void operation00495bd4Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord00495bd4::operation00495bd4Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    ((Field00495bd4_85_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&arg1);
    ((Field00495bd4_84_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&arg2);
    ((Field00495bd4_83_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&arg3);
}

struct Field00495c61_82_unsignedchar { char prefix[82]; unsigned char value; };
struct Field00495c61_81_unsignedchar { char prefix[81]; unsigned char value; };
struct Field00495c61_80_unsignedchar { char prefix[80]; unsigned char value; };
struct RetailRecord00495c61 {
    void operation00495c61Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord00495c61::operation00495c61Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    ((Field00495c61_82_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&arg1);
    ((Field00495c61_81_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&arg2);
    ((Field00495c61_80_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&arg3);
}

struct RetailRecord00495cee {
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
    virtual unsigned slot42(unsigned);
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual unsigned slot47(unsigned, unsigned);
    virtual unsigned slot48(unsigned, unsigned, unsigned);
    unsigned fn00495cee_004BAC08();
    void operation00495ceeVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
void RetailRecord00495cee::operation00495ceeVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    unsigned local4;
    local4 = fn00495cee_004BAC08();
    if (local4 != 0) {
        slot42(0);
    }
    slot47(arg1, arg2);
    slot48((arg3 + arg1), (arg4 + arg2), 1);
    if (local4 != 0) {
        slot41();
    }
}

struct Target00496909_004DF25D { unsigned fn00496909_004DF25D(unsigned); };
struct Dispatch00496909Slot45Args0 {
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
struct Field00496909_257_unsigned { char prefix[257]; unsigned value; };
struct RetailRecord00496909 {
    unsigned operation00496909Result();
};
unsigned RetailRecord00496909::operation00496909Result()
{
    ((Target00496909_004DF25D*)(((Field00496909_257_unsigned*)(this))->value))->fn00496909_004DF25D(1);
    return (unsigned)(((Dispatch00496909Slot45Args0*)(((Field00496909_257_unsigned*)(this))->value))->invoke());
}

struct Target00496d08_004BAC08 { unsigned fn00496d08_004BAC08(); };
struct Dispatch00496d08Slot42Args1 {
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
struct Dispatch00496d08Slot41Args0 {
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
    virtual unsigned invoke();
};
extern "C" unsigned global00496d08_00535660;
extern "C" void operation00496d08Void()
{
    if (global00496d08_00535660 != 0) {
        if (((Target00496d08_004BAC08*)(global00496d08_00535660))->fn00496d08_004BAC08() != 0) {
            ((Dispatch00496d08Slot42Args1*)(global00496d08_00535660))->invoke(1);
        } else {
            ((Dispatch00496d08Slot41Args0*)(global00496d08_00535660))->invoke();
        }
    }
}

struct Target00496d65_004BAC08 { unsigned fn00496d65_004BAC08(); };
struct Dispatch00496d65Slot42Args1 {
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
extern "C" unsigned global00496d65_00535660;
extern "C" unsigned operation00496d65Result()
{
    if (global00496d65_00535660 != 0) {
        if (((Target00496d65_004BAC08*)(global00496d65_00535660))->fn00496d65_004BAC08() != 0) {
            ((Dispatch00496d65Slot42Args1*)(global00496d65_00535660))->invoke(1);
            return (unsigned)(1);
        }
    }
    return (unsigned)(0);
}

struct Target00496db6_004BAC08 { unsigned fn00496db6_004BAC08(); };
struct Dispatch00496db6Slot41Args0 {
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
    virtual unsigned invoke();
};
extern "C" unsigned global00496db6_00535660;
extern "C" unsigned operation00496db6Result()
{
    if (global00496db6_00535660 != 0) {
        if (((Target00496db6_004BAC08*)(global00496db6_00535660))->fn00496db6_004BAC08() == 0) {
            ((Dispatch00496db6Slot41Args0*)(global00496db6_00535660))->invoke();
            return (unsigned)(1);
        }
    }
    return (unsigned)(0);
}

struct Field00497522_4276_unsigned { char prefix[4276]; unsigned value; };
struct Field00497522_4619_unsigned { char prefix[4619]; unsigned value; };
struct RetailRecord00497522 {
    unsigned fn00497522_004339B7();
    void operation00497522Void();
};
void RetailRecord00497522::operation00497522Void()
{
    unsigned local4;
    fn00497522_004339B7();
    local4 = ((Field00497522_4276_unsigned*)(this))->value;
    *(unsigned*)(local4) = ((Field00497522_4619_unsigned*)(this))->value;
}

struct Dispatch0049df46Slot1Args3 {
    virtual void reserved0();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Field0049df46_172_unsigned { char prefix[172]; unsigned value; };
struct Field0049df46_184_unsigned { char prefix[184]; unsigned value; };
struct Field0049df46_168_unsigned { char prefix[168]; unsigned value; };
struct Field0049df46_180_unsigned { char prefix[180]; unsigned value; };
struct Field0049df46_152_unsigned { char prefix[152]; unsigned value; };
struct Field0049df46_24_unsigned { char prefix[24]; unsigned value; };
struct Field0049df46_188_unsigned { char prefix[188]; unsigned value; };
struct Field0049df46_156_unsigned { char prefix[156]; unsigned value; };
struct Field0049df46_28_unsigned { char prefix[28]; unsigned value; };
struct Field0049df46_192_unsigned { char prefix[192]; unsigned value; };
struct Field0049df46_160_unsigned { char prefix[160]; unsigned value; };
struct Field0049df46_228_unsigned { char prefix[228]; unsigned value; };
struct RetailRecord0049df46 {
    unsigned operation0049df46Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0049df46::operation0049df46Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    local4 = (((Field0049df46_172_unsigned*)(this))->value * arg2);
    local8 = (((Field0049df46_184_unsigned*)(this))->value * arg3);
    ((Field0049df46_168_unsigned*)(this))->value = (local4 & 65535);
    ((Field0049df46_180_unsigned*)(this))->value = (local8 & 65535);
    ((Field0049df46_156_unsigned*)(this))->value = ((((Field0049df46_24_unsigned*)(((Field0049df46_152_unsigned*)(this))->value))->value + ((int)local4 >> 16)) & ((Field0049df46_188_unsigned*)(this))->value);
    ((Field0049df46_160_unsigned*)(this))->value = ((((Field0049df46_28_unsigned*)(((Field0049df46_152_unsigned*)(this))->value))->value + ((int)local8 >> 16)) & ((Field0049df46_192_unsigned*)(this))->value);
    ((Field0049df46_228_unsigned*)(this))->value = (((Field0049df46_168_unsigned*)(this))->value << 16);
    ((Dispatch0049df46Slot1Args3*)(((Field0049df46_152_unsigned*)(this))->value))->invoke(arg1, ((Field0049df46_156_unsigned*)(this))->value, ((Field0049df46_160_unsigned*)(this))->value);
    return (unsigned)(arg1);
}

struct Field004a760b_144_unsigned { char prefix[144]; unsigned value; };
struct Field004a760b_212_unsigned { char prefix[212]; unsigned value; };
struct RetailRecord004a760b {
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
    virtual unsigned slot12(unsigned, unsigned);
    unsigned operation004a760bResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004a760b::operation004a760bResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field004a760b_144_unsigned*)(this))->value;
    ((Field004a760b_144_unsigned*)(this))->value = ((Field004a760b_212_unsigned*)(this))->value;
    local8 = slot12(arg1, arg2);
    ((Field004a760b_144_unsigned*)(this))->value = local4;
    return (unsigned)(local8);
}

extern "C" unsigned char data004b43a7_536c20[];
extern "C" unsigned char data004b43a7_4b8480[];
extern "C" unsigned char data004b43a7_582728[];
extern "C" unsigned global004b43a7_00537FD8;
extern "C" unsigned global004b43a7_00552BA8;
extern "C" unsigned global004b43a7_00536C18;
struct RetailRecord004b43a7 {
    void operation004b43a7Void();
};
void RetailRecord004b43a7::operation004b43a7Void()
{
    unsigned local4;
    if (global004b43a7_00537FD8 != 0) {
        return;
    }
    if (global004b43a7_00552BA8 == 0) {
        global004b43a7_00537FD8 = 1;
        return;
    }
    global004b43a7_00537FD8 = 1;
    local4 = 7940;
    ((unsigned*)data004b43a7_536c20)[global004b43a7_00536C18] = local4;
    ((unsigned*)data004b43a7_582728)[global004b43a7_00536C18] = (unsigned)data004b43a7_4b8480;
    ++global004b43a7_00536C18;
}

struct RetailRecord004b8120 {
    unsigned operation004b8120Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004b8120::operation004b8120Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    arg2 += arg3;
    *(unsigned*)(arg1) = arg2;
    return (unsigned)(arg1);
}

struct Field004b83f0_144_unsigned { char prefix[144]; unsigned value; };
struct Field004b83f0_144_unsignedchar { char prefix[144]; unsigned char value; };
struct RetailRecord004b83f0 {
    void operation004b83f0Void(unsigned arg1);
};
void RetailRecord004b83f0::operation004b83f0Void(unsigned arg1)
{
    ((Field004b83f0_144_unsigned*)(this))->value = 0;
    if (*(unsigned char*)&arg1 != 0) {
        ((Field004b83f0_144_unsignedchar*)(this))->value = 1;
    } else {
        ((Field004b83f0_144_unsignedchar*)(this))->value = 0;
    }
}

struct Field004dc190_4_unsigned { char prefix[4]; unsigned value; };
struct Field004dc190_12_unsigned { char prefix[12]; unsigned value; };
struct Field004dc190_8_unsigned { char prefix[8]; unsigned value; };
struct Field004dc190_16_unsigned { char prefix[16]; unsigned value; };
struct Field004dc190_20_unsigned { char prefix[20]; unsigned value; };
struct Field004dc190_24_unsigned { char prefix[24]; unsigned value; };
struct Field004dc190_28_unsigned { char prefix[28]; unsigned value; };
struct Field004dc190_32_unsigned { char prefix[32]; unsigned value; };
struct Field004dc190_36_unsigned { char prefix[36]; unsigned value; };
struct Field004dc190_40_unsigned { char prefix[40]; unsigned value; };
struct Field004dc190_308_unsigned { char prefix[308]; unsigned value; };
struct Field004dc190_312_unsigned { char prefix[312]; unsigned value; };
struct RetailRecord004dc190 {
    void operation004dc190Void(unsigned arg1);
};
void RetailRecord004dc190::operation004dc190Void(unsigned arg1)
{
    *(unsigned*)(this) = 1;
    ((Field004dc190_4_unsigned*)(this))->value = arg1;
    ((Field004dc190_12_unsigned*)(this))->value = 0;
    ((Field004dc190_8_unsigned*)(this))->value = 0;
    ((Field004dc190_16_unsigned*)(this))->value = 0;
    ((Field004dc190_20_unsigned*)(this))->value = 0;
    ((Field004dc190_24_unsigned*)(this))->value = 0;
    ((Field004dc190_28_unsigned*)(this))->value = 0;
    ((Field004dc190_32_unsigned*)(this))->value = 0;
    ((Field004dc190_36_unsigned*)(this))->value = 1;
    ((Field004dc190_40_unsigned*)(this))->value = 0;
    ((Field004dc190_308_unsigned*)(this))->value = 0;
    ((Field004dc190_312_unsigned*)(this))->value = 0xffffffffu;
}

struct Field004dc22e_4_unsigned { char prefix[4]; unsigned value; };
struct Field004dc22e_8_unsigned { char prefix[8]; unsigned value; };
struct Field004dc22e_12_unsigned { char prefix[12]; unsigned value; };
struct Field004dc22e_16_unsigned { char prefix[16]; unsigned value; };
struct Field004dc22e_20_unsigned { char prefix[20]; unsigned value; };
struct Field004dc22e_24_unsigned { char prefix[24]; unsigned value; };
struct Field004dc22e_28_unsigned { char prefix[28]; unsigned value; };
struct Field004dc22e_32_unsigned { char prefix[32]; unsigned value; };
struct Field004dc22e_36_unsigned { char prefix[36]; unsigned value; };
struct Field004dc22e_40_unsigned { char prefix[40]; unsigned value; };
struct Field004dc22e_44_unsigned { char prefix[44]; unsigned value; };
struct Field004dc22e_308_unsigned { char prefix[308]; unsigned value; };
struct Field004dc22e_312_unsigned { char prefix[312]; unsigned value; };
struct RetailRecord004dc22e {
    void operation004dc22eVoid(unsigned arg1);
};
void RetailRecord004dc22e::operation004dc22eVoid(unsigned arg1)
{
    *(unsigned*)(this) = *(unsigned*)(arg1);
    ((Field004dc22e_4_unsigned*)(this))->value = ((Field004dc22e_4_unsigned*)(arg1))->value;
    ((Field004dc22e_8_unsigned*)(this))->value = ((Field004dc22e_8_unsigned*)(arg1))->value;
    ((Field004dc22e_12_unsigned*)(this))->value = ((Field004dc22e_12_unsigned*)(arg1))->value;
    ((Field004dc22e_16_unsigned*)(this))->value = ((Field004dc22e_16_unsigned*)(arg1))->value;
    ((Field004dc22e_20_unsigned*)(this))->value = ((Field004dc22e_20_unsigned*)(arg1))->value;
    ((Field004dc22e_24_unsigned*)(this))->value = ((Field004dc22e_24_unsigned*)(arg1))->value;
    ((Field004dc22e_28_unsigned*)(this))->value = ((Field004dc22e_28_unsigned*)(arg1))->value;
    ((Field004dc22e_32_unsigned*)(this))->value = ((Field004dc22e_32_unsigned*)(arg1))->value;
    ((Field004dc22e_36_unsigned*)(this))->value = ((Field004dc22e_36_unsigned*)(arg1))->value;
    ((Field004dc22e_40_unsigned*)(this))->value = ((Field004dc22e_40_unsigned*)(arg1))->value;
    ((Field004dc22e_44_unsigned*)(this))->value = ((Field004dc22e_44_unsigned*)(arg1))->value;
    ((Field004dc22e_308_unsigned*)(this))->value = 0;
    ((Field004dc22e_312_unsigned*)(this))->value = 0xffffffffu;
}

extern "C" unsigned char data004e9af0_553648[];
extern "C" unsigned global004e9af0_00589364;
extern "C" unsigned fn004e9af0_004E9AE0(unsigned);
extern "C" unsigned operation004e9af0Result()
{
    unsigned local4;
    local4 = *(unsigned char*)(global004e9af0_00589364);
    ++global004e9af0_00589364;
    if (local4 == 0xffffffffu) {
        fn004e9af0_004E9AE0((unsigned)data004e9af0_553648);
    }
    return (unsigned)(local4);
}

extern "C" unsigned global004e9c09_005893A8;
extern "C" unsigned global004e9c09_005893B4;
extern "C" unsigned global004e9c09_00589388;
extern "C" unsigned global004e9c09_00589368;
extern "C" unsigned char global004e9c09_005893BC;
extern "C" unsigned global004e9c09_0058938C;
extern "C" unsigned global004e9c09_0058937C;
extern "C" unsigned global004e9c09_00589370;
extern "C" unsigned fn004e9c09_004E9BCB();
extern "C" unsigned operation004e9c09Result()
{
    global004e9c09_005893A8 = 2;
    global004e9c09_005893B4 = 0;
    global004e9c09_00589388 = 0;
    global004e9c09_00589368 = 0;
    global004e9c09_0058938C = (1 << (unsigned char)(global004e9c09_005893BC));
    global004e9c09_0058937C = (global004e9c09_0058938C + 1);
    global004e9c09_00589370 = 1;
    return (unsigned)(fn004e9c09_004E9BCB());
}

extern "C" unsigned fn004e9fde_004E9AF0();
extern "C" unsigned fn004e9fde_004E9B99();
extern "C" unsigned operation004e9fdeResult()
{
    unsigned local4;
    local4 = fn004e9fde_004E9AF0();
    return (unsigned)(fn004e9fde_004E9B99());
}

struct Dispatch004ee205Slot12Args0 {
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
    virtual unsigned invoke();
};
struct Field004ee205_272_unsigned { char prefix[272]; unsigned value; };
struct RetailRecord004ee205 {
    unsigned operation004ee205Result();
};
unsigned RetailRecord004ee205::operation004ee205Result()
{
    if (((Field004ee205_272_unsigned*)(this))->value == 0) {
        return (unsigned)(0x80070057u);
    }
    ((Dispatch004ee205Slot12Args0*)(((Field004ee205_272_unsigned*)(this))->value))->invoke();
    return (unsigned)(0);
}

struct Target004f0610_004E0FA6 { unsigned fn004f0610_004E0FA6(); };
struct Dispatch004f0610Slot13Args0 {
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
    virtual unsigned invoke();
};
struct Field004f0610_272_unsigned { char prefix[272]; unsigned value; };
extern "C" unsigned global004f0610_00559000;
struct RetailRecord004f0610 {
    unsigned fn004f0610_004EE24E();
    unsigned operation004f0610Result();
};
unsigned RetailRecord004f0610::operation004f0610Result()
{
    unsigned local4;
    local4 = ((Target004f0610_004E0FA6*)(global004f0610_00559000))->fn004f0610_004E0FA6();
    if (local4 != 0) {
        return (unsigned)(local4);
    }
    local4 = ((Dispatch004f0610Slot13Args0*)(((Field004f0610_272_unsigned*)(this))->value))->invoke();
    if (local4 != 0) {
        fn004f0610_004EE24E();
    }
    return (unsigned)(0);
}

struct Dispatch004f1772Slot6Args3 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Field004f1772_272_unsigned { char prefix[272]; unsigned value; };
struct RetailRecord004f1772 {
    unsigned operation004f1772Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004f1772::operation004f1772Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    return (unsigned)(((Dispatch004f1772Slot6Args3*)(((Field004f1772_272_unsigned*)(this))->value))->invoke(arg1, arg2, arg3));
}

extern "C" unsigned char data004f55e8_5539a4[];
struct Target004f55e8_004E13A7 { unsigned fn004f55e8_004E13A7(unsigned); };
struct Target004f55e8_004E0FA6 { unsigned fn004f55e8_004E0FA6(); };
struct Field004f55e8_528_unsigned { char prefix[528]; unsigned value; };
struct Field004f55e8_408_unsigned { char prefix[408]; unsigned value; };
struct RetailRecord004f55e8 {
    unsigned fn004f55e8_004F6089();
    unsigned fn004f55e8_00509341(unsigned, unsigned);
    unsigned operation004f55e8Result();
};
unsigned RetailRecord004f55e8::operation004f55e8Result()
{
    unsigned local4;
    if (((Field004f55e8_528_unsigned*)(this))->value != 0) {
        fn004f55e8_004F6089();
    }
    local4 = ((Target004f55e8_004E13A7*)(((Field004f55e8_408_unsigned*)(this))->value))->fn004f55e8_004E13A7(1);
    if (local4 == 0x887601c2u) {
        ((Target004f55e8_004E0FA6*)(((Field004f55e8_408_unsigned*)(this))->value))->fn004f55e8_004E0FA6();
    } else {
        if (local4 != 0) {
            fn004f55e8_00509341(local4, (unsigned)data004f55e8_5539a4);
            return (unsigned)(local4);
        }
    }
    return (unsigned)(0);
}

struct RetailRecord004f5728 {
    unsigned fn004f5728_00509116(unsigned, unsigned, unsigned);
    unsigned operation004f5728Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004f5728::operation004f5728Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    local4 = fn004f5728_00509116(arg1, arg2, arg3);
    return (unsigned)(local4);
}

struct Field004f611d_400_unsigned { char prefix[400]; unsigned value; };
struct RetailRecord004f611d {
    unsigned operation004f611dResult(unsigned arg1);
};
unsigned RetailRecord004f611d::operation004f611dResult(unsigned arg1)
{
    unsigned local4;
    local4 = arg1;
    if ((int)((Field004f611d_400_unsigned*)(this))->value <= (int)local4) {
        return (unsigned)(0xffffffffu);
    }
    return (unsigned)(local4);
}

extern "C" unsigned global004f79c1_005333F4;
struct RetailRecord004f79c1 {
    unsigned fn004f79c1_004F6997(unsigned, unsigned, unsigned, unsigned, unsigned);
    unsigned fn004f79c1_004F7A8D();
    unsigned operation004f79c1Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5);
};
unsigned RetailRecord004f79c1::operation004f79c1Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5)
{
    if ((int)arg5 > (int)0) {
        fn004f79c1_004F6997(arg1, arg2, arg3, arg4, arg5);
        if (global004f79c1_005333F4 != 0) {
            return (unsigned)(0);
        }
    }
    return (unsigned)(fn004f79c1_004F7A8D());
}

struct RetailRecord004f8e20 {
    unsigned operation004f8e20Result();
};
unsigned RetailRecord004f8e20::operation004f8e20Result()
{
    return (unsigned)(8);
}

extern "C" unsigned fn004f8f70_004242BB(unsigned);
struct RetailRecord004f8f70 {
    void operation004f8f70Void();
};
void RetailRecord004f8f70::operation004f8f70Void()
{
    unsigned local4;
    unsigned local8;
    if (*(unsigned*)(this) != 0) {
        local4 = *(unsigned*)(this);
        local8 = local4;
        fn004f8f70_004242BB(local8);
    }
}

struct RetailRecord004fa23d {
    unsigned fn004fa23d_004FB1F3(unsigned);
    unsigned operation004fa23dResult();
};
unsigned RetailRecord004fa23d::operation004fa23dResult()
{
    fn004fa23d_004FB1F3(1);
    return (unsigned)(0);
}

struct Block004fa860Size44 { unsigned char bytes[44]; };
struct RetailRecord004fa860 {
    unsigned fn004fa860_004FA61C();
    unsigned operation004fa860Result(unsigned arg1);
};
unsigned RetailRecord004fa860::operation004fa860Result(unsigned arg1)
{
    if (arg1 != 0) {
        *(Block004fa860Size44*)((this + 28)) = *(Block004fa860Size44*)(arg1);
    }
    fn004fa860_004FA61C();
    return (unsigned)(0);
}

extern "C" unsigned char data004fb16c_553dec[];
struct Target004fb16c_004E13A7 { unsigned fn004fb16c_004E13A7(unsigned); };
struct Target004fb16c_004E0FA6 { unsigned fn004fb16c_004E0FA6(); };
struct Field004fb16c_352_unsigned { char prefix[352]; unsigned value; };
struct Field004fb16c_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord004fb16c {
    unsigned fn004fb16c_004FB1F3(unsigned);
    unsigned fn004fb16c_00509341(unsigned, unsigned);
    unsigned operation004fb16cResult();
};
unsigned RetailRecord004fb16c::operation004fb16cResult()
{
    ((Field004fb16c_4_unsigned*)(this))->value = ((Target004fb16c_004E13A7*)(((Field004fb16c_352_unsigned*)(this))->value))->fn004fb16c_004E13A7(1);
    if (((Field004fb16c_4_unsigned*)(this))->value == 0x887601c2u) {
        ((Target004fb16c_004E0FA6*)(((Field004fb16c_352_unsigned*)(this))->value))->fn004fb16c_004E0FA6();
        fn004fb16c_004FB1F3(1);
    } else {
        if (((Field004fb16c_4_unsigned*)(this))->value != 0) {
            fn004fb16c_00509341(((Field004fb16c_4_unsigned*)(this))->value, (unsigned)data004fb16c_553dec);
            return (unsigned)(((Field004fb16c_4_unsigned*)(this))->value);
        }
    }
    return (unsigned)(0);
}

extern "C" unsigned char data004fb286_553e18[];
struct Field004fb286_352_unsigned { char prefix[352]; unsigned value; };
struct Field004fb286_20_unsigned { char prefix[20]; unsigned value; };
struct Field004fb286_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned fn004fb286_004E2052(unsigned, unsigned);
struct RetailRecord004fb286 {
    unsigned fn004fb286_00509341(unsigned, unsigned);
    unsigned operation004fb286Result(unsigned arg1);
};
unsigned RetailRecord004fb286::operation004fb286Result(unsigned arg1)
{
    unsigned local4;
    local4 = ((Field004fb286_20_unsigned*)(((Field004fb286_352_unsigned*)(this))->value))->value;
    ((Field004fb286_4_unsigned*)(this))->value = fn004fb286_004E2052(local4, arg1);
    if (((Field004fb286_4_unsigned*)(this))->value != 0) {
        fn004fb286_00509341(((Field004fb286_4_unsigned*)(this))->value, (unsigned)data004fb286_553e18);
        return (unsigned)(((Field004fb286_4_unsigned*)(this))->value);
    }
    return (unsigned)(0);
}

struct Field004fe260_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned fn004fe260_004242BB(unsigned);
struct RetailRecord004fe260 {
    void operation004fe260Void();
};
void RetailRecord004fe260::operation004fe260Void()
{
    unsigned local4;
    unsigned local8;
    if (((Field004fe260_8_unsigned*)(this))->value != 0) {
        local4 = ((Field004fe260_8_unsigned*)(this))->value;
        local8 = local4;
        fn004fe260_004242BB(local8);
    }
}

extern "C" unsigned char data004ffe60_555dc8[];
struct Field004ffe60_36_unsigned { char prefix[36]; unsigned value; };
struct Field004ffe60_32_unsigned { char prefix[32]; unsigned value; };
extern "C" unsigned global004ffe60_00555DC0;
struct RetailRecord004ffe60 {
    unsigned operation004ffe60Result();
};
unsigned RetailRecord004ffe60::operation004ffe60Result()
{
    ++((Field004ffe60_36_unsigned*)(this))->value;
    if ((int)((Field004ffe60_36_unsigned*)(this))->value >= (int)global004ffe60_00555DC0) {
        ((Field004ffe60_36_unsigned*)(this))->value = 0;
    }
    ((Field004ffe60_32_unsigned*)(this))->value = ((unsigned*)data004ffe60_555dc8)[((Field004ffe60_36_unsigned*)(this))->value];
    return (unsigned)(((Field004ffe60_36_unsigned*)(this))->value);
}

struct Field00502f0a_48_unsigned { char prefix[48]; unsigned value; };
struct Field00502f0a_100_unsigned { char prefix[100]; unsigned value; };
struct RetailRecord00502f0a {
    unsigned operation00502f0aResult();
};
unsigned RetailRecord00502f0a::operation00502f0aResult()
{
    if (((Field00502f0a_48_unsigned*)(this))->value != 0) {
        return (unsigned)(*(unsigned*)(((Field00502f0a_100_unsigned*)(this))->value));
    }
    return (unsigned)(0);
}

struct Field0050311c_100_unsigned { char prefix[100]; unsigned value; };
struct Field0050311c_8_unsigned { char prefix[8]; unsigned value; };
struct RetailRecord0050311c {
    void operation0050311cVoid();
};
void RetailRecord0050311c::operation0050311cVoid()
{
    ((Field0050311c_8_unsigned*)(((Field0050311c_100_unsigned*)(this))->value))->value = 1;
}

struct Field0050313f_100_unsigned { char prefix[100]; unsigned value; };
struct Field0050313f_8_unsigned { char prefix[8]; unsigned value; };
struct RetailRecord0050313f {
    void operation0050313fVoid();
};
void RetailRecord0050313f::operation0050313fVoid()
{
    ((Field0050313f_8_unsigned*)(((Field0050313f_100_unsigned*)(this))->value))->value = 0;
}

struct Field00503162_48_unsigned { char prefix[48]; unsigned value; };
struct Field00503162_100_unsigned { char prefix[100]; unsigned value; };
struct Field00503162_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord00503162 {
    void operation00503162Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00503162::operation00503162Void(unsigned arg1, unsigned arg2)
{
    if (((Field00503162_48_unsigned*)(this))->value != 0) {
        if ((int)*(unsigned*)(((Field00503162_100_unsigned*)(this))->value) > (int)arg1) {
            ((unsigned*)(((Field00503162_4_unsigned*)(((Field00503162_100_unsigned*)(this))->value))->value))[arg1] = arg2;
        }
    }
}

struct Field005079ac_56_unsigned { char prefix[56]; unsigned value; };
struct Field005079ac_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord005079ac {
    unsigned operation005079acResult();
};
unsigned RetailRecord005079ac::operation005079acResult()
{
    unsigned local4;
    local4 = ((Field005079ac_56_unsigned*)(this))->value;
    return (unsigned)(((Field005079ac_16_unsigned*)(local4))->value);
}

struct Field0040484b_132_unsigned { char prefix[132]; unsigned value; };
struct Field0040484b_136_unsigned { char prefix[136]; unsigned value; };
struct RetailRecord0040484b {
    void operation0040484bVoid();
};
void RetailRecord0040484b::operation0040484bVoid()
{
    unsigned local4;
    local4 = ((Field0040484b_132_unsigned*)(this))->value;
    ((Field0040484b_136_unsigned*)(this))->value = local4;
    finishInlineOperation();
}

struct Field00405179_52_unsigned { char prefix[52]; unsigned value; };
struct Field00405179_44_unsigned { char prefix[44]; unsigned value; };
struct Field00405179_60_unsigned { char prefix[60]; unsigned value; };
struct RetailRecord00405179 {
    void operation00405179Void();
};
void RetailRecord00405179::operation00405179Void()
{
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    local4 = ((Field00405179_52_unsigned*)(this))->value;
    block405193: ;
    if (local4 != 0) {
        finishInlineOperation();
        local8 = (((Field00405179_44_unsigned*)(local4))->value & 0xffffff7fu);
        ((Field00405179_44_unsigned*)(local4))->value = local8;
        finishInlineOperation();
        finishInlineOperation();
        local4 = ((Field00405179_60_unsigned*)(local4))->value;
        goto block405193;
    }
}

struct Field004051db_52_unsigned { char prefix[52]; unsigned value; };
struct Field004051db_44_unsigned { char prefix[44]; unsigned value; };
struct Field004051db_60_unsigned { char prefix[60]; unsigned value; };
struct RetailRecord004051db {
    void operation004051dbVoid();
};
void RetailRecord004051db::operation004051dbVoid()
{
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    local4 = ((Field004051db_52_unsigned*)(this))->value;
    block4051f5: ;
    if (local4 != 0) {
        finishInlineOperation();
        local8 = (((Field004051db_44_unsigned*)(local4))->value | 128);
        ((Field004051db_44_unsigned*)(local4))->value = local8;
        finishInlineOperation();
        finishInlineOperation();
        local4 = ((Field004051db_60_unsigned*)(local4))->value;
        goto block4051f5;
    }
}

struct Target0040523d_00405286 { unsigned fn0040523d_00405286(); };
struct Field0040523d_144_unsigned { char prefix[144]; unsigned value; };
extern "C" unsigned operation0040523dResult(unsigned arg1)
{
    unsigned local4;
    if (arg1 != 0) {
        local4 = arg1;
        ((Target0040523d_00405286*)(local4))->fn0040523d_00405286();
        ((Field0040523d_144_unsigned*)(local4))->value = 7;
        finishInlineOperation();
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

struct Field00407aad_232_unsigned { char prefix[232]; unsigned value; };
extern "C" unsigned fn00407aad_00496DB6();
struct RetailRecord00407aad {
    void operation00407aadVoid();
};
void RetailRecord00407aad::operation00407aadVoid()
{
    finishInlineOperation();
    if (((Field00407aad_232_unsigned*)(this))->value != 0) {
        fn00407aad_00496DB6();
    }
}

struct Target00407b20_00444EC4 { unsigned fn00407b20_00444EC4(unsigned, unsigned); };
struct Field00407b20_24_unsigned { char prefix[24]; unsigned value; };
struct Field00407b20_20_unsigned { char prefix[20]; unsigned value; };
struct Field00407b20_236_unsigned { char prefix[236]; unsigned value; };
struct RetailRecord00407b20 {
    void operation00407b20Void();
};
void RetailRecord00407b20::operation00407b20Void()
{
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00407b20_00444EC4*)(((Field00407b20_236_unsigned*)(this))->value))->fn00407b20_00444EC4(((Field00407b20_20_unsigned*)(this))->value, ((Field00407b20_24_unsigned*)(this))->value);
}

extern "C" unsigned global00407d73_005313B8;
extern "C" unsigned fn00407d73_0043DBCA();
struct RetailRecord00407d73 {
    void operation00407d73Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00407d73::operation00407d73Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    if (global00407d73_005313B8 != 0) {
        fn00407d73_0043DBCA();
    }
}

struct Field0041437f_32_unsignedchar { char prefix[32]; unsigned char value; };
struct Field0041437f_11_unsigned { char prefix[11]; unsigned value; };
struct Field0041437f_28_unsigned { char prefix[28]; unsigned value; };
struct Field0041437f_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned short global0041437f_0055BCDF;
extern "C" unsigned global0041437f_00533234;
struct RetailRecord0041437f {
    unsigned operation0041437fResult();
};
unsigned RetailRecord0041437f::operation0041437fResult()
{
    unsigned local4;
    unsigned local8;
    if (((Field0041437f_32_unsignedchar*)(this))->value != 0) {
        ((Field0041437f_32_unsignedchar*)(this))->value = 0;
        *(unsigned short*)&local8 = (unsigned short)(((Field0041437f_11_unsigned*)(this))->value);
        global0041437f_0055BCDF = (unsigned short)(*(unsigned short*)&local8);
        finishInlineOperation();
        local4 = global0041437f_00533234;
        ((Field0041437f_20_unsigned*)(local4))->value = ((Field0041437f_28_unsigned*)(local4))->value;
        finishInlineOperation();
        *(unsigned char*)(this) = 1;
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

struct Field004143f0_2449_unsignedchar { char prefix[2449]; unsigned char value; };
extern "C" unsigned char global004143f0_0055BACD;
struct RetailRecord004143f0 {
    unsigned operation004143f0Result();
};
unsigned RetailRecord004143f0::operation004143f0Result()
{
    unsigned local4;
    if (((Field004143f0_2449_unsignedchar*)(this))->value != 0) {
        local4 = ((Field004143f0_2449_unsignedchar*)(this))->value;
        ((Field004143f0_2449_unsignedchar*)(this))->value = 0;
        return (unsigned)(local4);
    }
    finishInlineOperation();
    local4 = global004143f0_0055BACD;
    if (local4 == 0) {
        return (unsigned)(100);
    }
    return (unsigned)(local4);
}

struct Field0041d756_168_unsigned { char prefix[168]; unsigned value; };
extern "C" unsigned char global0041d756_0055D718;
extern "C" unsigned char global0041d756_0055B81D;
extern "C" unsigned short global0041d756_0055B818;
struct RetailRecord0041d756 {
    unsigned fn0041d756_0041E7FB(unsigned);
    void operation0041d756Void();
};
void RetailRecord0041d756::operation0041d756Void()
{
    finishInlineOperation();
    if (global0041d756_0055D718 != 0) {
        finishInlineOperation();
        if (global0041d756_0055B81D == 0) {
            finishInlineOperation();
            if ((int)global0041d756_0055B818 > (int)0) {
                return;
            }
        }
    }
    if (((Field0041d756_168_unsigned*)(this))->value != 0) {
        fn0041d756_0041E7FB(0);
        ((Field0041d756_168_unsigned*)(this))->value = 0;
    }
}

struct Target0041e608_004CA396 { unsigned fn0041e608_004CA396(unsigned); };
struct Dispatch0041e608Slot30Args0 {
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
    virtual unsigned invoke();
};
struct Field0041e608_212_unsigned { char prefix[212]; unsigned value; };
struct Field0041e608_52_unsigned { char prefix[52]; unsigned value; };
struct Field0041e608_60_unsigned { char prefix[60]; unsigned value; };
extern "C" unsigned global0041e608_00533214;
struct RetailRecord0041e608 {
    void operation0041e608Void();
};
void RetailRecord0041e608::operation0041e608Void()
{
    unsigned local4;
    ((Target0041e608_004CA396*)(((Field0041e608_212_unsigned*)(global0041e608_00533214))->value))->fn0041e608_004CA396(5);
    finishInlineOperation();
    local4 = ((Field0041e608_52_unsigned*)(this))->value;
    block41e634: ;
    if (local4 != 0) {
        ((Dispatch0041e608Slot30Args0*)(local4))->invoke();
        finishInlineOperation();
        local4 = ((Field0041e608_60_unsigned*)(local4))->value;
        goto block41e634;
    }
}

struct Target0041e666_004CA396 { unsigned fn0041e666_004CA396(unsigned); };
struct Dispatch0041e666Slot29Args1 {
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
    virtual unsigned invoke(unsigned);
};
struct Dispatch0041e666Slot31Args0 {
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
    virtual unsigned invoke();
};
struct Field0041e666_212_unsigned { char prefix[212]; unsigned value; };
struct Field0041e666_168_unsigned { char prefix[168]; unsigned value; };
struct Field0041e666_180_unsigned { char prefix[180]; unsigned value; };
struct Field0041e666_52_unsigned { char prefix[52]; unsigned value; };
struct Field0041e666_60_unsigned { char prefix[60]; unsigned value; };
extern "C" unsigned global0041e666_00533214;
extern "C" unsigned char global0041e666_0055D718;
extern "C" unsigned char global0041e666_0055B81D;
struct RetailRecord0041e666 {
    void operation0041e666Void();
};
void RetailRecord0041e666::operation0041e666Void()
{
    unsigned local4;
    ((Target0041e666_004CA396*)(((Field0041e666_212_unsigned*)(global0041e666_00533214))->value))->fn0041e666_004CA396(5);
    finishInlineOperation();
    if (global0041e666_0055D718 == 0) {
        ((Field0041e666_168_unsigned*)(this))->value = 1;
        ((Dispatch0041e666Slot29Args1*)(((Field0041e666_180_unsigned*)(this))->value))->invoke(1);
    } else {
        finishInlineOperation();
        if (global0041e666_0055B81D != 0) {
            ((Field0041e666_168_unsigned*)(this))->value = 0;
            finishInlineOperation();
        }
    }
    finishInlineOperation();
    local4 = ((Field0041e666_52_unsigned*)(this))->value;
    block41e6f7: ;
    if (local4 != 0) {
        ((Dispatch0041e666Slot31Args0*)(local4))->invoke();
        finishInlineOperation();
        local4 = ((Field0041e666_60_unsigned*)(local4))->value;
        goto block41e6f7;
    }
}

struct Target0041e729_004F0674 { unsigned fn0041e729_004F0674(); };
struct Target0041e729_004CA396 { unsigned fn0041e729_004CA396(unsigned); };
struct Target0041e729_004CC6B3 { unsigned fn0041e729_004CC6B3(unsigned, unsigned); };
struct Target0041e729_004CD701 { unsigned fn0041e729_004CD701(); };
struct Target0041e729_004BAD71 { unsigned fn0041e729_004BAD71(); };
struct Field0041e729_152_unsigned { char prefix[152]; unsigned value; };
struct Field0041e729_212_unsigned { char prefix[212]; unsigned value; };
struct Field0041e729_140_unsigned { char prefix[140]; unsigned value; };
struct Field0041e729_136_unsigned { char prefix[136]; unsigned value; };
struct Field0041e729_188_unsigned { char prefix[188]; unsigned value; };
struct Field0041e729_180_unsigned { char prefix[180]; unsigned value; };
struct Field0041e729_184_unsigned { char prefix[184]; unsigned value; };
struct Field0041e729_192_unsigned { char prefix[192]; unsigned value; };
extern "C" unsigned global0041e729_005333A4;
extern "C" unsigned global0041e729_00533214;
struct RetailRecord0041e729 {
    void operation0041e729Void(unsigned arg1);
};
void RetailRecord0041e729::operation0041e729Void(unsigned arg1)
{
    if (((Field0041e729_152_unsigned*)(this))->value != 0) {
        ((Target0041e729_004F0674*)(global0041e729_005333A4))->fn0041e729_004F0674();
        ((Field0041e729_152_unsigned*)(this))->value = 0;
        finishInlineOperation();
        ((Target0041e729_004CA396*)(((Field0041e729_212_unsigned*)(global0041e729_00533214))->value))->fn0041e729_004CA396(5);
        ((Target0041e729_004CC6B3*)(((Field0041e729_212_unsigned*)(global0041e729_00533214))->value))->fn0041e729_004CC6B3(((Field0041e729_136_unsigned*)(this))->value, ((Field0041e729_140_unsigned*)(this))->value);
        ((Target0041e729_004CD701*)(((Field0041e729_212_unsigned*)(global0041e729_00533214))->value))->fn0041e729_004CD701();
        finishInlineOperation();
        if (arg1 != 0) {
            ((Target0041e729_004BAD71*)(((Field0041e729_188_unsigned*)(this))->value))->fn0041e729_004BAD71();
            ((Target0041e729_004BAD71*)(((Field0041e729_180_unsigned*)(this))->value))->fn0041e729_004BAD71();
            ((Target0041e729_004BAD71*)(((Field0041e729_184_unsigned*)(this))->value))->fn0041e729_004BAD71();
            ((Target0041e729_004BAD71*)(((Field0041e729_192_unsigned*)(this))->value))->fn0041e729_004BAD71();
        }
    }
}

struct Field0041f3c4_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord0041f3c4 {
    unsigned fn0041f3c4_004BC080(unsigned);
    void operation0041f3c4Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0041f3c4::operation0041f3c4Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    switch (((Field0041f3c4_36_unsigned*)(arg1))->value) {
        case 1: 
        fn0041f3c4_004BC080(0);
        break;
    }
}

struct Target0042dae3_004CFF1F { unsigned fn0042dae3_004CFF1F(); };
struct Field0042dae3_36_unsigned { char prefix[36]; unsigned value; };
struct Field0042dae3_289_unsigned { char prefix[289]; unsigned value; };
struct RetailRecord0042dae3 {
    unsigned fn0042dae3_004BC080(unsigned);
    unsigned fn0042dae3_004BE535(unsigned);
    void operation0042dae3Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0042dae3::operation0042dae3Void(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field0042dae3_36_unsigned*)(arg1))->value;
    finishInlineOperation();
    switch (local8) {
        case 2: 
        fn0042dae3_004BC080(0);
        ((Field0042dae3_289_unsigned*)(this))->value = 0xffffffffu;
        break;
        case 1: 
        fn0042dae3_004BC080(1);
        local4 = fn0042dae3_004BE535(2401);
        finishInlineOperation();
        if ((unsigned char)(((Target0042dae3_004CFF1F*)(local4))->fn0042dae3_004CFF1F()) != 0) {
            ((Field0042dae3_289_unsigned*)(this))->value = 0;
        } else {
            ((Field0042dae3_289_unsigned*)(this))->value = 1;
        }
        break;
    }
}

extern "C" unsigned char data0042e47d_55bcff[];
extern "C" unsigned char data0042e47d_5306bc[];
extern "C" unsigned char data0042e47d_55b718[];
struct Target0042e47d_00443D10 { unsigned fn0042e47d_00443D10(unsigned, unsigned); };
extern "C" unsigned char global0042e47d_0055D719;
struct RetailRecord0042e47d {
    void operation0042e47dVoid(unsigned arg1);
};
void RetailRecord0042e47d::operation0042e47dVoid(unsigned arg1)
{
    unsigned local4;
    *(unsigned char*)&local4 = (unsigned char)(((unsigned char*)data0042e47d_55bcff)[arg1]);
    finishInlineOperation();
    if (((unsigned char)(*(unsigned char*)&local4) & 4) == 0) {
        ((unsigned char*)data0042e47d_55bcff)[arg1] = (unsigned char)(((unsigned char)(*(unsigned char*)&local4) | 4));
        global0042e47d_0055D719 = 1;
        finishInlineOperation();
        ((Target0042e47d_00443D10*)((unsigned)data0042e47d_55b718))->fn0042e47d_00443D10(arg1, (unsigned)data0042e47d_5306bc);
    }
}

struct Target0042fd53_004CD701 { unsigned fn0042fd53_004CD701(); };
struct Target0042fd53_004CEC2E { unsigned fn0042fd53_004CEC2E(); };
struct Field0042fd53_212_unsigned { char prefix[212]; unsigned value; };
struct Field0042fd53_1348_unsigned { char prefix[1348]; unsigned value; };
extern "C" unsigned global0042fd53_00533214;
struct RetailRecord0042fd53 {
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
    virtual void slot60();
    virtual void slot61();
    virtual unsigned slot62();
    virtual void slot63();
    virtual void slot64();
    virtual unsigned slot65();
    unsigned fn0042fd53_004BC080(unsigned);
    void operation0042fd53Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0042fd53::operation0042fd53Void(unsigned arg1, unsigned arg2)
{
    slot65();
    ((Target0042fd53_004CD701*)(((Field0042fd53_212_unsigned*)(global0042fd53_00533214))->value))->fn0042fd53_004CD701();
    ((Target0042fd53_004CEC2E*)(((Field0042fd53_212_unsigned*)(global0042fd53_00533214))->value))->fn0042fd53_004CEC2E();
    finishInlineOperation();
    finishInlineOperation();
    ((Field0042fd53_1348_unsigned*)(this))->value = 0;
    if (slot62() != 0) {
        fn0042fd53_004BC080(0);
    }
}

extern "C" unsigned char data004373fb_55b718[];
struct Target004373fb_0044430E { unsigned fn004373fb_0044430E(unsigned, unsigned); };
extern "C" unsigned char global004373fb_0055B8DF;
struct RetailRecord004373fb {
    unsigned fn004373fb_004BD0C8();
    unsigned fn004373fb_004378D8();
    unsigned fn004373fb_00440A1F();
    void operation004373fbVoid();
};
void RetailRecord004373fb::operation004373fbVoid()
{
    fn004373fb_004BD0C8();
    finishInlineOperation();
    if (((unsigned char)(global004373fb_0055B8DF) & 1) != 0) {
        fn004373fb_004378D8();
        ((Target004373fb_0044430E*)((unsigned)data004373fb_55b718))->fn004373fb_0044430E(102, 2);
        ((Target004373fb_0044430E*)((unsigned)data004373fb_55b718))->fn004373fb_0044430E(107, 1);
        fn004373fb_00440A1F();
    }
}

struct Target0043854b_0042678D { unsigned fn0043854b_0042678D(unsigned, unsigned); };
struct Target0043854b_004EB59E { unsigned fn0043854b_004EB59E(unsigned); };
struct Target0043854b_00426D5C { unsigned fn0043854b_00426D5C(unsigned, unsigned); };
struct Target0043854b_004261B7 { unsigned fn0043854b_004261B7(unsigned); };
struct Field0043854b_144_unsigned { char prefix[144]; unsigned value; };
struct Field0043854b_268_unsigned { char prefix[268]; unsigned value; };
struct Field0043854b_2445_unsigned { char prefix[2445]; unsigned value; };
extern "C" unsigned global0043854b_005300B8;
extern "C" unsigned global0043854b_00533234;
extern "C" unsigned global0043854b_005333A8;
struct RetailRecord0043854b {
    unsigned fn0043854b_0040487E(unsigned, unsigned);
    unsigned fn0043854b_00438AFE();
    void operation0043854bVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0043854b::operation0043854bVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (((Field0043854b_144_unsigned*)(this))->value == 3) {
        fn0043854b_0040487E(1, 1);
        return;
    }
    fn0043854b_00438AFE();
    if (((Field0043854b_268_unsigned*)(this))->value != 0) {
        if (((Target0043854b_0042678D*)(global0043854b_005300B8))->fn0043854b_0042678D(arg1, arg2) != 0) {
            finishInlineOperation();
            ((Target0043854b_004EB59E*)(global0043854b_005333A8))->fn0043854b_004EB59E(((Field0043854b_2445_unsigned*)(global0043854b_00533234))->value);
            local4 = global0043854b_00533234;
            ((Field0043854b_2445_unsigned*)(local4))->value = 0xffffffffu;
            finishInlineOperation();
            ((Target0043854b_00426D5C*)(global0043854b_005300B8))->fn0043854b_00426D5C(1, 0xffffffffu);
            ((Target0043854b_004261B7*)(global0043854b_005300B8))->fn0043854b_004261B7(0);
        }
    }
}

struct Target00438dcd_00444EC4 { unsigned fn00438dcd_00444EC4(unsigned, unsigned); };
struct Field00438dcd_24_unsigned { char prefix[24]; unsigned value; };
struct Field00438dcd_20_unsigned { char prefix[20]; unsigned value; };
struct Field00438dcd_252_unsigned { char prefix[252]; unsigned value; };
struct RetailRecord00438dcd {
    unsigned fn00438dcd_00438609();
    void operation00438dcdVoid();
};
void RetailRecord00438dcd::operation00438dcdVoid()
{
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00438dcd_00444EC4*)(((Field00438dcd_252_unsigned*)(this))->value))->fn00438dcd_00444EC4(((Field00438dcd_20_unsigned*)(this))->value, ((Field00438dcd_24_unsigned*)(this))->value);
    fn00438dcd_00438609();
}

struct Target00439b15_0047E3BA { unsigned fn00439b15_0047E3BA(unsigned); };
struct Field00439b15_44_unsigned { char prefix[44]; unsigned value; };
struct Field00439b15_40_unsigned { char prefix[40]; unsigned value; };
struct RetailRecord00439b15 {
    void operation00439b15Void(unsigned arg1);
};
void RetailRecord00439b15::operation00439b15Void(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local4 = *(unsigned*)(arg1);
    finishInlineOperation();
    local8 = ((Field00439b15_44_unsigned*)(this))->value;
    ((Field00439b15_44_unsigned*)(this))->value = (local8 & 0xfffffdffu);
    finishInlineOperation();
    ((Target00439b15_0047E3BA*)(local4))->fn00439b15_0047E3BA(((Field00439b15_40_unsigned*)(arg1))->value);
    ((Field00439b15_44_unsigned*)(this))->value = local8;
    finishInlineOperation();
}

struct RetailRecord00439d37 {
    unsigned fn00439d37_00438AFE();
    void operation00439d37Void();
};
void RetailRecord00439d37::operation00439d37Void()
{
    finishInlineOperation();
    fn00439d37_00438AFE();
}

struct Target00439d5a_00444EC4 { unsigned fn00439d5a_00444EC4(unsigned, unsigned); };
struct Field00439d5a_24_unsigned { char prefix[24]; unsigned value; };
struct Field00439d5a_20_unsigned { char prefix[20]; unsigned value; };
struct Field00439d5a_256_unsigned { char prefix[256]; unsigned value; };
struct RetailRecord00439d5a {
    unsigned fn00439d5a_00438609();
    void operation00439d5aVoid();
};
void RetailRecord00439d5a::operation00439d5aVoid()
{
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target00439d5a_00444EC4*)(((Field00439d5a_256_unsigned*)(this))->value))->fn00439d5a_00444EC4(((Field00439d5a_20_unsigned*)(this))->value, ((Field00439d5a_24_unsigned*)(this))->value);
    fn00439d5a_00438609();
}

struct Target0043b45f_00444EC4 { unsigned fn0043b45f_00444EC4(unsigned, unsigned); };
struct Field0043b45f_24_unsigned { char prefix[24]; unsigned value; };
struct Field0043b45f_20_unsigned { char prefix[20]; unsigned value; };
struct Field0043b45f_232_unsigned { char prefix[232]; unsigned value; };
extern "C" unsigned fn0043b45f_0043D88E();
struct RetailRecord0043b45f {
    unsigned fn0043b45f_0043C8A4();
    void operation0043b45fVoid();
};
void RetailRecord0043b45f::operation0043b45fVoid()
{
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target0043b45f_00444EC4*)(((Field0043b45f_232_unsigned*)(this))->value))->fn0043b45f_00444EC4(((Field0043b45f_20_unsigned*)(this))->value, ((Field0043b45f_24_unsigned*)(this))->value);
    fn0043b45f_0043C8A4();
    fn0043b45f_0043D88E();
}

extern "C" unsigned fn0043b62a_0043DAFE();
struct RetailRecord0043b62a {
    unsigned fn0043b62a_0043DEED();
    void operation0043b62aVoid();
};
void RetailRecord0043b62a::operation0043b62aVoid()
{
    finishInlineOperation();
    fn0043b62a_0043DAFE();
    fn0043b62a_0043DEED();
}

struct Target0043b652_004635D3 { unsigned fn0043b652_004635D3(unsigned); };
struct Target0043b652_004C13A0 { unsigned fn0043b652_004C13A0(unsigned); };
struct Target0043b652_004C1717 { unsigned fn0043b652_004C1717(); };
struct Field0043b652_148_unsigned { char prefix[148]; unsigned value; };
struct Field0043b652_766_unsigned { char prefix[766]; unsigned value; };
struct Field0043b652_144_unsigned { char prefix[144]; unsigned value; };
extern "C" unsigned global0043b652_00533D48;
extern "C" unsigned global0043b652_00533214;
extern "C" unsigned fn0043b652_0043D88E();
struct RetailRecord0043b652 {
    unsigned fn0043b652_0043CD84(unsigned);
    void operation0043b652Void();
};
void RetailRecord0043b652::operation0043b652Void()
{
    unsigned local4;
    unsigned local8;
    fn0043b652_0043D88E();
    finishInlineOperation();
    finishInlineOperation();
    if (((Field0043b652_148_unsigned*)(this))->value != 0) {
        local8 = ((Field0043b652_766_unsigned*)(global0043b652_00533D48))->value;
        finishInlineOperation();
    } else {
        local8 = 0;
    }
    ((Target0043b652_004635D3*)(global0043b652_00533D48))->fn0043b652_004635D3(local8);
    finishInlineOperation();
    if (((Field0043b652_144_unsigned*)(this))->value == 9) {
        local4 = ((Target0043b652_004C13A0*)(global0043b652_00533214))->fn0043b652_004C13A0(0);
        fn0043b652_0043CD84(local4);
        ((Target0043b652_004C1717*)(global0043b652_00533214))->fn0043b652_004C1717();
    }
}

extern "C" unsigned char data0043ed37_531ef0[];
extern "C" unsigned char data0043ed37_531ef8[];
struct Target0043ed37_004BAA41 { unsigned fn0043ed37_004BAA41(unsigned, unsigned, unsigned); };
struct Field0043ed37_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global0043ed37_00533214;
struct RetailRecord0043ed37 {
    void operation0043ed37Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0043ed37::operation0043ed37Void(unsigned arg1, unsigned arg2)
{
    finishInlineOperation();
    ((Target0043ed37_004BAA41*)(((Field0043ed37_4_unsigned*)(global0043ed37_00533214))->value))->fn0043ed37_004BAA41((unsigned)data0043ed37_531ef8, (unsigned)data0043ed37_531ef0, 2);
}

extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
extern "C" unsigned char data00444903_531fe8[];
extern "C" __declspec(dllimport) unsigned __stdcall import00444903_GetTickCount();
struct Target00444903_0041498E { unsigned fn00444903_0041498E(unsigned); };
struct Target00444903_004149B3 { unsigned fn00444903_004149B3(unsigned); };
struct Target00444903_0046335B { unsigned fn00444903_0046335B(unsigned); };
struct Target00444903_0042C567 { unsigned fn00444903_0042C567(); };
struct Target00444903_00426E6E { unsigned fn00444903_00426E6E(); };
struct Field00444903_457_unsignedchar { char prefix[457]; unsigned char value; };
struct Field00444903_97_unsignedchar { char prefix[97]; unsigned char value; };
struct Field00444903_456_unsignedchar { char prefix[456]; unsigned char value; };
struct Field00444903_176_unsigned { char prefix[176]; unsigned value; };
struct Field00444903_4091_unsignedchar { char prefix[4091]; unsigned char value; };
struct Field00444903_8193_unsignedchar { char prefix[8193]; unsigned char value; };
struct Field00444903_8194_unsigned { char prefix[8194]; unsigned value; };
struct Field00444903_8198_unsigned { char prefix[8198]; unsigned value; };
struct Field00444903_8202_unsigned { char prefix[8202]; unsigned value; };
extern "C" unsigned global00444903_00533234;
extern "C" unsigned global00444903_00533D48;
extern "C" unsigned global00444903_00533220;
extern "C" unsigned global00444903_005300B8;
struct RetailRecord00444903 {
    unsigned fn00444903_004442A9(unsigned);
    unsigned fn00444903_00444221(unsigned, unsigned);
    unsigned fn00444903_0044450F(unsigned, unsigned);
    unsigned fn00444903_00444348(unsigned, unsigned);
    void operation00444903Void();
};
void RetailRecord00444903::operation00444903Void()
{
    unsigned local4;
    memset((void*)((this + 256)), 0, 7936);
    ((Field00444903_457_unsignedchar*)(this))->value = 1;
    finishInlineOperation();
    if (global00444903_00533234 != 0) {
        ((Target00444903_0041498E*)(global00444903_00533234))->fn00444903_0041498E(100);
        ((Target00444903_004149B3*)(global00444903_00533234))->fn00444903_004149B3(0);
    }
    finishInlineOperation();
    *(unsigned char*)&local4 = (unsigned char)(((Field00444903_97_unsignedchar*)(this))->value);
    ((Field00444903_456_unsignedchar*)(this))->value = (unsigned char)(*(unsigned char*)&local4);
    finishInlineOperation();
    if (global00444903_00533D48 != 0) {
        ((Target00444903_0046335B*)(global00444903_00533D48))->fn00444903_0046335B(0);
    }
    fn00444903_004442A9((unsigned)data00444903_531fe8);
    fn00444903_00444221(39, 2);
    if (global00444903_00533220 != 0) {
        ((Target00444903_0042C567*)(((Field00444903_176_unsigned*)(global00444903_00533220))->value))->fn00444903_0042C567();
    }
    fn00444903_0044450F(1, 1);
    if (global00444903_005300B8 != 0) {
        ((Target00444903_00426E6E*)(global00444903_005300B8))->fn00444903_00426E6E();
    }
    if (((Field00444903_4091_unsignedchar*)(this))->value != 2) {
        ((Field00444903_4091_unsignedchar*)(this))->value = 1;
    }
    ((Field00444903_8193_unsignedchar*)(this))->value = 1;
    finishInlineOperation();
    fn00444903_00444348(15, 1);
    ((Field00444903_8194_unsigned*)(this))->value = 0;
    ((Field00444903_8198_unsigned*)(this))->value = import00444903_GetTickCount();
    ((Field00444903_8202_unsigned*)(this))->value = 0;
    finishInlineOperation();
}


struct Field0044c4d8_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned short global0044c4d8_0055B825;
extern "C" unsigned char global0044c4d8_0055D719;
struct RetailRecord0044c4d8 {
    void operation0044c4d8Void();
};
void RetailRecord0044c4d8::operation0044c4d8Void()
{
    unsigned local4;
    unsigned local8;
    local4 = ((Field0044c4d8_20_unsigned*)(this))->value;
    ++((Field0044c4d8_20_unsigned*)(this))->value;
    finishInlineOperation();
    *(unsigned short*)&local8 = (unsigned short)((signed char)(*(unsigned char*)(local4)));
    global0044c4d8_0055B825 = (unsigned short)(((short)(global0044c4d8_0055B825) + (short)(*(unsigned short*)&local8)));
    global0044c4d8_0055D719 = 1;
    finishInlineOperation();
}

struct Target0044c91e_004F1A04 { unsigned fn0044c91e_004F1A04(unsigned); };
struct Field0044c91e_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044c91e_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned global0044c91e_005333A4;
struct RetailRecord0044c91e {
    unsigned fn0044c91e_004144C1();
    unsigned fn0044c91e_004146FA(unsigned);
    void operation0044c91eVoid();
};
void RetailRecord0044c91e::operation0044c91eVoid()
{
    unsigned local4;
    local4 = fn0044c91e_004146FA((fn0044c91e_004144C1() & 65535));
    if (local4 == 0xffffffffu) {
        ((Field0044c91e_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
        return;
    }
    if (((Target0044c91e_004F1A04*)(global0044c91e_005333A4))->fn0044c91e_004F1A04(local4) != 0) {
        ((Field0044c91e_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044c91e_20_unsigned*)(this))->value) + ((Field0044c91e_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044c91e_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

struct Target0044cffb_004F1C96 { unsigned fn0044cffb_004F1C96(unsigned); };
struct Field0044cffb_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044cffb_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned global0044cffb_005333A4;
struct RetailRecord0044cffb {
    unsigned fn0044cffb_004147A7(unsigned);
    void operation0044cffbVoid();
};
void RetailRecord0044cffb::operation0044cffbVoid()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field0044cffb_20_unsigned*)(this))->value;
    ++((Field0044cffb_20_unsigned*)(this))->value;
    finishInlineOperation();
    local4 = fn0044cffb_004147A7(*(unsigned char*)(local8));
    if (((Target0044cffb_004F1C96*)(global0044cffb_005333A4))->fn0044cffb_004F1C96(local4) != 0) {
        ((Field0044cffb_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044cffb_20_unsigned*)(this))->value) + ((Field0044cffb_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044cffb_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

extern "C" unsigned char data0044d07c_55b8df[];
struct Field0044d07c_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044d07c_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0044d07c {
    unsigned fn0044d07c_004144C1();
    void operation0044d07cVoid();
};
void RetailRecord0044d07c::operation0044d07cVoid()
{
    unsigned local4;
    unsigned local8;
    local4 = (fn0044d07c_004144C1() & 65535);
    local8 = ((Field0044d07c_20_unsigned*)(this))->value;
    ++((Field0044d07c_20_unsigned*)(this))->value;
    finishInlineOperation();
    finishInlineOperation();
    if (((unsigned char*)data0044d07c_55b8df)[local4] == *(unsigned char*)(local8)) {
        ((Field0044d07c_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044d07c_20_unsigned*)(this))->value) + ((Field0044d07c_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044d07c_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

extern "C" unsigned char data0044d293_534498[];
extern "C" unsigned short global0044d293_0055BCDF;
extern "C" unsigned char global0044d293_0055B8E2;
struct RetailRecord0044d293 {
    void operation0044d293Void();
};
void RetailRecord0044d293::operation0044d293Void()
{
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    local4 = global0044d293_0055BCDF;
    *(unsigned char*)&local8 = (unsigned char)(((unsigned char*)data0044d293_534498)[local4]);
    global0044d293_0055B8E2 = (unsigned char)(*(unsigned char*)&local8);
    finishInlineOperation();
}

extern "C" unsigned char data0044d5ab_55b8df[];
struct Field0044d5ab_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044d5ab_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0044d5ab {
    unsigned fn0044d5ab_004144C1();
    void operation0044d5abVoid();
};
void RetailRecord0044d5ab::operation0044d5abVoid()
{
    unsigned local4;
    unsigned local8;
    local4 = (fn0044d5ab_004144C1() & 65535);
    local8 = ((Field0044d5ab_20_unsigned*)(this))->value;
    ++((Field0044d5ab_20_unsigned*)(this))->value;
    finishInlineOperation();
    finishInlineOperation();
    if (((unsigned char*)data0044d5ab_55b8df)[local4] != *(unsigned char*)(local8)) {
        ((Field0044d5ab_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044d5ab_20_unsigned*)(this))->value) + ((Field0044d5ab_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044d5ab_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

struct Field0044da52_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044da52_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned fn0044da52_00415258();
struct RetailRecord0044da52 {
    void operation0044da52Void();
};
void RetailRecord0044da52::operation0044da52Void()
{
    if (fn0044da52_00415258() == 0) {
        ((Field0044da52_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044da52_20_unsigned*)(this))->value) + ((Field0044da52_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044da52_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

struct Target0044dda2_004F20C8 { unsigned fn0044dda2_004F20C8(unsigned, unsigned); };
struct Field0044dda2_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044dda2_005333A4;
struct RetailRecord0044dda2 {
    unsigned fn0044dda2_0041474A(unsigned);
    void operation0044dda2Void();
};
void RetailRecord0044dda2::operation0044dda2Void()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field0044dda2_20_unsigned*)(this))->value;
    ++((Field0044dda2_20_unsigned*)(this))->value;
    finishInlineOperation();
    local4 = fn0044dda2_0041474A(*(unsigned char*)(local8));
    ((Target0044dda2_004F20C8*)(global0044dda2_005333A4))->fn0044dda2_004F20C8(local4, 0);
}

struct Target0044ddf0_004F20C8 { unsigned fn0044ddf0_004F20C8(unsigned, unsigned); };
struct Field0044ddf0_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044ddf0_005333A4;
struct RetailRecord0044ddf0 {
    unsigned fn0044ddf0_0041474A(unsigned);
    void operation0044ddf0Void();
};
void RetailRecord0044ddf0::operation0044ddf0Void()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field0044ddf0_20_unsigned*)(this))->value;
    ++((Field0044ddf0_20_unsigned*)(this))->value;
    finishInlineOperation();
    local4 = fn0044ddf0_0041474A(*(unsigned char*)(local8));
    ((Target0044ddf0_004F20C8*)(global0044ddf0_005333A4))->fn0044ddf0_004F20C8(local4, 1);
}

extern "C" unsigned char data0044dffc_55b718[];
struct Target0044dffc_00444810 { unsigned fn0044dffc_00444810(unsigned); };
struct Target0044dffc_004447D2 { unsigned fn0044dffc_004447D2(unsigned); };
struct Target0044dffc_0044484E { unsigned fn0044dffc_0044484E(unsigned); };
struct Target0044dffc_00444883 { unsigned fn0044dffc_00444883(unsigned); };
extern "C" unsigned global0044dffc_0055CAB6;
extern "C" unsigned global0044dffc_0055CABA;
extern "C" unsigned short global0044dffc_0055CAB4;
extern "C" unsigned short global0044dffc_0055CAAC;
struct RetailRecord0044dffc {
    unsigned fn0044dffc_00414493();
    void operation0044dffcVoid();
};
void RetailRecord0044dffc::operation0044dffcVoid()
{
    unsigned local4;
    unsigned local8;
    local8 = (short)((unsigned short)(fn0044dffc_00414493()));
    finishInlineOperation();
    local4 = ((short)((unsigned short)(((int)global0044dffc_0055CAB6 >> 12))) - local8);
    ((Target0044dffc_00444810*)((unsigned)data0044dffc_55b718))->fn0044dffc_00444810(local4);
    finishInlineOperation();
    local4 = ((short)((unsigned short)(((int)global0044dffc_0055CABA >> 12))) - local8);
    ((Target0044dffc_004447D2*)((unsigned)data0044dffc_55b718))->fn0044dffc_004447D2(local4);
    finishInlineOperation();
    local4 = ((short)(global0044dffc_0055CAB4) - local8);
    ((Target0044dffc_0044484E*)((unsigned)data0044dffc_55b718))->fn0044dffc_0044484E(local4);
    finishInlineOperation();
    local4 = ((short)(global0044dffc_0055CAAC) - local8);
    ((Target0044dffc_00444883*)((unsigned)data0044dffc_55b718))->fn0044dffc_00444883(local4);
}

extern "C" unsigned char data0044e646_55b8df[];
struct Field0044e646_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044e646_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0044e646 {
    unsigned fn0044e646_004144C1();
    void operation0044e646Void();
};
void RetailRecord0044e646::operation0044e646Void()
{
    unsigned local4;
    unsigned local8;
    local4 = (fn0044e646_004144C1() & 65535);
    local8 = ((Field0044e646_20_unsigned*)(this))->value;
    ++((Field0044e646_20_unsigned*)(this))->value;
    finishInlineOperation();
    finishInlineOperation();
    if ((int)((unsigned char*)data0044e646_55b8df)[local4] > (int)*(unsigned char*)(local8)) {
        ((Field0044e646_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044e646_20_unsigned*)(this))->value) + ((Field0044e646_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044e646_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

extern "C" unsigned char data0044e6cc_55b8df[];
struct Field0044e6cc_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044e6cc_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0044e6cc {
    unsigned fn0044e6cc_004144C1();
    void operation0044e6ccVoid();
};
void RetailRecord0044e6cc::operation0044e6ccVoid()
{
    unsigned local4;
    unsigned local8;
    local4 = (fn0044e6cc_004144C1() & 65535);
    local8 = ((Field0044e6cc_20_unsigned*)(this))->value;
    ++((Field0044e6cc_20_unsigned*)(this))->value;
    finishInlineOperation();
    finishInlineOperation();
    if ((int)((unsigned char*)data0044e6cc_55b8df)[local4] < (int)*(unsigned char*)(local8)) {
        ((Field0044e6cc_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044e6cc_20_unsigned*)(this))->value) + ((Field0044e6cc_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044e6cc_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

extern "C" unsigned char data0044f41f_55b718[];
struct Target0044f41f_0048BD49 { unsigned fn0044f41f_0048BD49(); };
struct Field0044f41f_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044f41f_24_unsigned { char prefix[24]; unsigned value; };
struct RetailRecord0044f41f {
    void operation0044f41fVoid();
};
void RetailRecord0044f41f::operation0044f41fVoid()
{
    ((Field0044f41f_20_unsigned*)(this))->value += 6;
    finishInlineOperation();
    ((Target0044f41f_0048BD49*)((unsigned)data0044f41f_55b718))->fn0044f41f_0048BD49();
    ((Field0044f41f_24_unsigned*)(this))->value = ((Field0044f41f_20_unsigned*)(this))->value;
    --((Field0044f41f_24_unsigned*)(this))->value;
    *(unsigned char*)(this) = 0;
}

struct Field0044f463_2442_unsignedshort { char prefix[2442]; unsigned short value; };
extern "C" unsigned fn0044f463_00414EE3(unsigned);
struct RetailRecord0044f463 {
    unsigned fn0044f463_004144C1();
    void operation0044f463Void();
};
void RetailRecord0044f463::operation0044f463Void()
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)(fn0044f463_004144C1());
    ((Field0044f463_2442_unsignedshort*)(this))->value = (unsigned short)(*(unsigned short*)&local4);
    finishInlineOperation();
    finishInlineOperation();
    fn0044f463_00414EE3((short)(((Field0044f463_2442_unsignedshort*)(this))->value));
}

struct Target0044f8d6_004F1F29 { unsigned fn0044f8d6_004F1F29(unsigned); };
struct Field0044f8d6_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global0044f8d6_005333A4;
struct RetailRecord0044f8d6 {
    unsigned fn0044f8d6_004147A7(unsigned);
    void operation0044f8d6Void();
};
void RetailRecord0044f8d6::operation0044f8d6Void()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field0044f8d6_20_unsigned*)(this))->value;
    ++((Field0044f8d6_20_unsigned*)(this))->value;
    finishInlineOperation();
    local4 = fn0044f8d6_004147A7(*(unsigned char*)(local8));
    ((Target0044f8d6_004F1F29*)(global0044f8d6_005333A4))->fn0044f8d6_004F1F29(local4);
}

struct Target004503cd_004F1D22 { unsigned fn004503cd_004F1D22(unsigned); };
struct Field004503cd_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global004503cd_005333A4;
struct RetailRecord004503cd {
    unsigned fn004503cd_004147A7(unsigned);
    void operation004503cdVoid();
};
void RetailRecord004503cd::operation004503cdVoid()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field004503cd_20_unsigned*)(this))->value;
    ++((Field004503cd_20_unsigned*)(this))->value;
    finishInlineOperation();
    local4 = fn004503cd_004147A7(*(unsigned char*)(local8));
    ((Target004503cd_004F1D22*)(global004503cd_005333A4))->fn004503cd_004F1D22(local4);
}

struct Target0045043f_0047D869 { unsigned fn0045043f_0047D869(unsigned, unsigned, unsigned); };
struct Target0045043f_0047DC0A { unsigned fn0045043f_0047DC0A(); };
extern "C" unsigned short global0045043f_0055B81E;
extern "C" unsigned global0045043f_00533230;
struct RetailRecord0045043f {
    void operation0045043fVoid();
};
void RetailRecord0045043f::operation0045043fVoid()
{
    finishInlineOperation();
    ((Target0045043f_0047D869*)(global0045043f_00533230))->fn0045043f_0047D869(global0045043f_0055B81E, 0, 0);
    ((Target0045043f_0047DC0A*)(global0045043f_00533230))->fn0045043f_0047DC0A();
    *(unsigned char*)(this) = 0;
}

struct Target00450483_004F1F90 { unsigned fn00450483_004F1F90(unsigned); };
struct Field00450483_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned global00450483_005333A4;
struct RetailRecord00450483 {
    unsigned fn00450483_004147A7(unsigned);
    void operation00450483Void();
};
void RetailRecord00450483::operation00450483Void()
{
    unsigned local4;
    unsigned local8;
    local8 = ((Field00450483_20_unsigned*)(this))->value;
    ++((Field00450483_20_unsigned*)(this))->value;
    finishInlineOperation();
    local4 = fn00450483_004147A7(*(unsigned char*)(local8));
    ((Target00450483_004F1F90*)(global00450483_005333A4))->fn00450483_004F1F90(local4);
}

extern "C" unsigned char data00450570_558ce0[];
struct Target00450570_004ED3BD { unsigned fn00450570_004ED3BD(unsigned); };
extern "C" unsigned global00450570_005333A4;
extern "C" unsigned short global00450570_0055B818;
extern "C" unsigned short global00450570_0055B81E;
struct RetailRecord00450570 {
    void operation00450570Void();
};
void RetailRecord00450570::operation00450570Void()
{
    unsigned local4;
    ((Target00450570_004ED3BD*)(global00450570_005333A4))->fn00450570_004ED3BD((unsigned)data00450570_558ce0);
    finishInlineOperation();
    *(unsigned short*)&local4 = (unsigned short)(global00450570_0055B818);
    global00450570_0055B81E = (unsigned short)(*(unsigned short*)&local4);
    finishInlineOperation();
}

extern "C" unsigned char data00450734_55b718[];
struct Target00450734_004EF454 { unsigned fn00450734_004EF454(unsigned, unsigned); };
struct Target00450734_004445F1 { unsigned fn00450734_004445F1(); };
extern "C" unsigned char global00450734_0055B81D;
extern "C" unsigned short global00450734_0055B818;
extern "C" unsigned global00450734_005333A4;
struct RetailRecord00450734 {
    void operation00450734Void();
};
void RetailRecord00450734::operation00450734Void()
{
    finishInlineOperation();
    if (global00450734_0055B81D == 0) {
        finishInlineOperation();
        if (global00450734_0055B818 != 0) {
            ((Target00450734_004EF454*)(global00450734_005333A4))->fn00450734_004EF454(0, 0);
            ((Target00450734_004445F1*)((unsigned)data00450734_55b718))->fn00450734_004445F1();
        }
    }
}

extern "C" unsigned char data00450b66_55b718[];
struct Target00450b66_00444810 { unsigned fn00450b66_00444810(unsigned); };
struct Target00450b66_00444883 { unsigned fn00450b66_00444883(unsigned); };
extern "C" unsigned short global00450b66_0055CAAC;
struct RetailRecord00450b66 {
    unsigned fn00450b66_00414493();
    void operation00450b66Void();
};
void RetailRecord00450b66::operation00450b66Void()
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)(fn00450b66_00414493());
    ((Target00450b66_00444810*)((unsigned)data00450b66_55b718))->fn00450b66_00444810(local4);
    finishInlineOperation();
    if ((int)(short)(global00450b66_0055CAAC) < (int)(short)(*(unsigned short*)&local4)) {
        ((Target00450b66_00444883*)((unsigned)data00450b66_55b718))->fn00450b66_00444883(local4);
    }
}

extern "C" unsigned char data004517b8_55bcff[];
struct Field004517b8_20_unsigned { char prefix[20]; unsigned value; };
struct Field004517b8_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord004517b8 {
    unsigned fn004517b8_00414493();
    void operation004517b8Void();
};
void RetailRecord004517b8::operation004517b8Void()
{
    unsigned local4;
    local4 = (short)((unsigned short)(fn004517b8_00414493()));
    finishInlineOperation();
    if (((unsigned char*)data004517b8_55bcff)[local4] != 0) {
        ((Field004517b8_20_unsigned*)(this))->value = (*(unsigned short*)(((Field004517b8_20_unsigned*)(this))->value) + ((Field004517b8_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field004517b8_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

struct Field00452f1e_3300_unsignedchar { char prefix[3300]; unsigned char value; };
extern "C" unsigned char global00452f1e_0055B8DF;
struct RetailRecord00452f1e {
    unsigned fn00452f1e_004BD0C8();
    void operation00452f1eVoid();
};
void RetailRecord00452f1e::operation00452f1eVoid()
{
    fn00452f1e_004BD0C8();
    if (((Field00452f1e_3300_unsignedchar*)(this))->value != 0) {
        global00452f1e_0055B8DF = 3;
        finishInlineOperation();
    }
}

struct Field004555ba_1545_unsignedchar { char prefix[1545]; unsigned char value; };
extern "C" unsigned char global004555ba_0055B8DF;
struct RetailRecord004555ba {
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
    virtual unsigned slot59();
    unsigned fn004555ba_004BD0C8();
    unsigned fn004555ba_00440A1F();
    void operation004555baVoid();
};
void RetailRecord004555ba::operation004555baVoid()
{
    fn004555ba_004BD0C8();
    if (((Field004555ba_1545_unsignedchar*)(this))->value == 0) {
        fn004555ba_00440A1F();
    }
    slot59();
    if (((Field004555ba_1545_unsignedchar*)(this))->value != 0) {
        global004555ba_0055B8DF = 3;
        finishInlineOperation();
    }
}

struct Target0045df47_004D426A { unsigned fn0045df47_004D426A(unsigned); };
struct Target0045df47_004D42E2 { unsigned fn0045df47_004D42E2(unsigned); };
struct Target0045df47_004C2019 { unsigned fn0045df47_004C2019(); };
struct Dispatch0045df47Slot8Args1 {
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
extern "C" unsigned global0045df47_0053321C;
extern "C" unsigned global0045df47_00533214;
extern "C" unsigned global0045df47_00533238;
extern "C" unsigned global0045df47_0053323C;
extern "C" void operation0045df47Void()
{
    unsigned local4;
    unsigned local8;
    if (global0045df47_0053321C != 0) {
        if (global0045df47_00533214 != 0) {
            ((Target0045df47_004D426A*)(global0045df47_0053321C))->fn0045df47_004D426A(global0045df47_00533238);
            ((Target0045df47_004D426A*)(global0045df47_0053321C))->fn0045df47_004D426A(global0045df47_0053323C);
            ((Target0045df47_004D42E2*)(global0045df47_0053321C))->fn0045df47_004D42E2(0);
            local8 = ((Target0045df47_004C2019*)(global0045df47_00533214))->fn0045df47_004C2019();
            local4 = local8;
            if (local4 != 0) {
                ((Dispatch0045df47Slot8Args1*)(local4))->invoke(1);
                finishInlineOperation();
            }
        }
    }
}

extern "C" unsigned char data0045e127_55b718[];
struct Target0045e127_0048BD49 { unsigned fn0045e127_0048BD49(); };
struct Target0045e127_004EB8D4 { unsigned fn0045e127_004EB8D4(); };
struct Target0045e127_004EBA2C { unsigned fn0045e127_004EBA2C(); };
extern "C" unsigned char global0045e127_0055D718;
extern "C" unsigned global0045e127_005333A8;
extern "C" unsigned fn0045e127_004152A9();
extern "C" void operation0045e127Void()
{
    finishInlineOperation();
    if (global0045e127_0055D718 != 0) {
        ((Target0045e127_0048BD49*)((unsigned)data0045e127_55b718))->fn0045e127_0048BD49();
    }
    if (global0045e127_005333A8 != 0) {
        ((Target0045e127_004EB8D4*)(global0045e127_005333A8))->fn0045e127_004EB8D4();
        ((Target0045e127_004EBA2C*)(global0045e127_005333A8))->fn0045e127_004EBA2C();
    }
    fn0045e127_004152A9();
}

extern "C" unsigned char data0045e411_55b718[];
struct Target0045e411_0048B292 { unsigned fn0045e411_0048B292(); };
struct Target0045e411_004EB994 { unsigned fn0045e411_004EB994(); };
struct Field0045e411_192_unsigned { char prefix[192]; unsigned value; };
struct Field0045e411_264_unsigned { char prefix[264]; unsigned value; };
struct Field0045e411_152_unsigned { char prefix[152]; unsigned value; };
struct Field0045e411_244_unsigned { char prefix[244]; unsigned value; };
extern "C" unsigned global0045e411_00533220;
extern "C" unsigned global0045e411_00533214;
extern "C" unsigned global0045e411_005333D0;
extern "C" unsigned global0045e411_005333F0;
extern "C" unsigned global0045e411_005333A8;
extern "C" unsigned global0045e411_00558FF0;
extern "C" unsigned fn0045e411_00414D6D();
extern "C" unsigned fn0045e411_0045D396();
extern "C" unsigned fn0045e411_004240D8();
extern "C" unsigned fn0045e411_005109B0(unsigned);
extern "C" void operation0045e411Void()
{
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    local4 = ((Field0045e411_192_unsigned*)(global0045e411_00533220))->value;
    ((Field0045e411_264_unsigned*)(local4))->value = 0;
    finishInlineOperation();
    local8 = global0045e411_00533214;
    ((Field0045e411_152_unsigned*)(local8))->value = 1;
    *(unsigned*)(local8) = 1;
    finishInlineOperation();
    global0045e411_005333D0 = 1;
    global0045e411_005333F0 = 1;
    if (global0045e411_005333D0 == 0) {
        ((Target0045e411_0048B292*)((unsigned)data0045e411_55b718))->fn0045e411_0048B292();
    }
    fn0045e411_00414D6D();
    if (((Field0045e411_244_unsigned*)(global0045e411_005333A8))->value != 0) {
        ((Target0045e411_004EB994*)(global0045e411_005333A8))->fn0045e411_004EB994();
    }
    global0045e411_00558FF0 = 0;
    fn0045e411_0045D396();
    fn0045e411_004240D8();
    fn0045e411_005109B0(0);
}

extern "C" unsigned char data00465cbf_55b718[];
struct Target00465cbf_00414861 { unsigned fn00465cbf_00414861(unsigned, unsigned); };
struct Target00465cbf_00451BE2 { unsigned fn00465cbf_00451BE2(); };
struct Target00465cbf_0048BD49 { unsigned fn00465cbf_0048BD49(); };
struct Field00465cbf_20_unsigned { char prefix[20]; unsigned value; };
struct Field00465cbf_1_unsignedchar { char prefix[1]; unsigned char value; };
extern "C" unsigned global00465cbf_00533234;
extern "C" unsigned char global00465cbf_0055D719;
struct RetailRecord00465cbf {
    void operation00465cbfVoid();
};
void RetailRecord00465cbf::operation00465cbfVoid()
{
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    if (((Field00465cbf_20_unsigned*)(global00465cbf_00533234))->value != 0) {
        *(unsigned char*)&local4 = (unsigned char)(((Field00465cbf_1_unsignedchar*)(global00465cbf_00533234))->value);
        finishInlineOperation();
        ((Target00465cbf_00414861*)(global00465cbf_00533234))->fn00465cbf_00414861(1, 1);
        ((Target00465cbf_00451BE2*)(global00465cbf_00533234))->fn00465cbf_00451BE2();
        local8 = global00465cbf_00533234;
        ((Field00465cbf_1_unsignedchar*)(local8))->value = (unsigned char)(*(unsigned char*)&local4);
        finishInlineOperation();
    }
    finishInlineOperation();
    if (global00465cbf_0055D719 != 0) {
        ((Target00465cbf_0048BD49*)((unsigned)data00465cbf_55b718))->fn00465cbf_0048BD49();
    }
}

struct Dispatch0046d3bfSlot8Args1 {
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
struct Field0046d3bf_43_unsigned { char prefix[43]; unsigned value; };
struct Field0046d3bf_2_unsignedchar { char prefix[2]; unsigned char value; };
struct RetailRecord0046d3bf {
    unsigned fn0046d3bf_0046D425();
    void operation0046d3bfVoid();
};
void RetailRecord0046d3bf::operation0046d3bfVoid()
{
    unsigned local4;
    unsigned local8;
    fn0046d3bf_0046D425();
    if (((Field0046d3bf_43_unsigned*)(this))->value != 0) {
        if (((Field0046d3bf_2_unsignedchar*)(this))->value == 0) {
            local8 = ((Field0046d3bf_43_unsigned*)(this))->value;
            local4 = local8;
            if (local4 != 0) {
                ((Dispatch0046d3bfSlot8Args1*)(local4))->invoke(1);
                finishInlineOperation();
            }
        }
    }
}

struct Target0046dfb1_00486E06 { unsigned fn0046dfb1_00486E06(); };
struct Field0046dfb1_1_unsignedchar { char prefix[1]; unsigned char value; };
struct Field0046dfb1_35_unsigned { char prefix[35]; unsigned value; };
struct Field0046dfb1_136_unsigned { char prefix[136]; unsigned value; };
struct RetailRecord0046dfb1 {
    unsigned operation0046dfb1Result();
};
unsigned RetailRecord0046dfb1::operation0046dfb1Result()
{
    if (*(unsigned char*)(this) != 0) {
        if (((Field0046dfb1_1_unsignedchar*)(this))->value != 0) {
            finishInlineOperation();
            if (((Field0046dfb1_136_unsigned*)(((Field0046dfb1_35_unsigned*)(this))->value))->value == 0) {
                ((Target0046dfb1_00486E06*)(((Field0046dfb1_35_unsigned*)(this))->value))->fn0046dfb1_00486E06();
                return (unsigned)(1);
            }
        }
    }
    return (unsigned)(0);
}

struct Target0046e015_0048742D { unsigned fn0046e015_0048742D(unsigned); };
struct Dispatch0046e015Slot2Args0 {
    virtual void reserved0();
    virtual void reserved1();
    virtual unsigned invoke();
};
struct Field0046e015_1_unsignedchar { char prefix[1]; unsigned char value; };
struct Field0046e015_35_unsigned { char prefix[35]; unsigned value; };
struct Field0046e015_10_unsignedshort { char prefix[10]; unsigned short value; };
struct Field0046e015_136_unsigned { char prefix[136]; unsigned value; };
struct RetailRecord0046e015 {
    unsigned fn0046e015_0046D9D6(unsigned);
    unsigned operation0046e015Result(unsigned arg1);
};
unsigned RetailRecord0046e015::operation0046e015Result(unsigned arg1)
{
    if (*(unsigned char*)(this) != 0) {
        if (((Field0046e015_1_unsignedchar*)(this))->value == 0) {
            fn0046e015_0046D9D6(0);
        }
        finishInlineOperation();
        finishInlineOperation();
        if ((int)((Field0046e015_10_unsignedshort*)(((Field0046e015_35_unsigned*)(this))->value))->value > (int)((Field0046e015_136_unsigned*)(((Field0046e015_35_unsigned*)(this))->value))->value) {
            ((Target0046e015_0048742D*)(((Field0046e015_35_unsigned*)(this))->value))->fn0046e015_0048742D(arg1);
            ((Dispatch0046e015Slot2Args0*)(((Field0046e015_35_unsigned*)(this))->value))->invoke();
            return (unsigned)(1);
        }
    }
    return (unsigned)(0);
}

struct Dispatch0046e1e3Slot3Args1 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual unsigned invoke(unsigned);
};
struct Field0046e1e3_35_unsigned { char prefix[35]; unsigned value; };
struct Field0046e1e3_10_unsignedshort { char prefix[10]; unsigned short value; };
struct Field0046e1e3_136_unsigned { char prefix[136]; unsigned value; };
struct RetailRecord0046e1e3 {
    unsigned operation0046e1e3Result(unsigned arg1);
};
unsigned RetailRecord0046e1e3::operation0046e1e3Result(unsigned arg1)
{
    if (*(unsigned char*)(this) != 0) {
        finishInlineOperation();
        if ((int)((Field0046e1e3_10_unsignedshort*)(((Field0046e1e3_35_unsigned*)(this))->value))->value > (int)arg1) {
            ((Dispatch0046e1e3Slot3Args1*)(((Field0046e1e3_35_unsigned*)(this))->value))->invoke(arg1);
            finishInlineOperation();
            if (((Field0046e1e3_136_unsigned*)(((Field0046e1e3_35_unsigned*)(this))->value))->value == arg1) {
                return (unsigned)(1);
            }
        }
    }
    return (unsigned)(0);
}

struct Field0046e25f_35_unsigned { char prefix[35]; unsigned value; };
struct Field0046e25f_136_unsigned { char prefix[136]; unsigned value; };
struct RetailRecord0046e25f {
    unsigned operation0046e25fResult();
};
unsigned RetailRecord0046e25f::operation0046e25fResult()
{
    if (*(unsigned char*)(this) != 0) {
        finishInlineOperation();
        return (unsigned)(((Field0046e25f_136_unsigned*)(((Field0046e25f_35_unsigned*)(this))->value))->value);
    }
    return (unsigned)(0xffffffffu);
}

struct Field0046e3a5_35_unsigned { char prefix[35]; unsigned value; };
struct RetailRecord0046e3a5 {
    unsigned operation0046e3a5Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0046e3a5::operation0046e3a5Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (*(unsigned char*)(this) != 0) {
        local4 = ((Field0046e3a5_35_unsigned*)(this))->value;
        *(unsigned*)(arg1) = (local4 + 168);
        *(unsigned*)(arg2) = 256;
        finishInlineOperation();
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

extern "C" unsigned char global0046ea65_0055B8DF;
struct RetailRecord0046ea65 {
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
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual unsigned slot64();
    unsigned fn0046ea65_004BD0C8();
    unsigned fn0046ea65_0046E849();
    void operation0046ea65Void();
};
void RetailRecord0046ea65::operation0046ea65Void()
{
    unsigned local4;
    fn0046ea65_004BD0C8();
    slot64();
    finishInlineOperation();
    if (global0046ea65_0055B8DF == 3) {
        return;
    }
    *(unsigned char*)&local4 = (unsigned char)(fn0046ea65_0046E849());
    global0046ea65_0055B8DF = (unsigned char)(*(unsigned char*)&local4);
    finishInlineOperation();
}

struct Field0046eac3_4639_unsignedchar { char prefix[4639]; unsigned char value; };
struct Field0046eac3_1348_unsigned { char prefix[1348]; unsigned value; };
struct Field0046eac3_20_unsigned { char prefix[20]; unsigned value; };
struct Field0046eac3_4623_unsigned { char prefix[4623]; unsigned value; };
struct Field0046eac3_24_unsigned { char prefix[24]; unsigned value; };
struct Field0046eac3_4627_unsigned { char prefix[4627]; unsigned value; };
struct Field0046eac3_8_unsigned { char prefix[8]; unsigned value; };
struct Field0046eac3_4631_unsigned { char prefix[4631]; unsigned value; };
struct Field0046eac3_12_unsigned { char prefix[12]; unsigned value; };
struct Field0046eac3_4635_unsigned { char prefix[4635]; unsigned value; };
struct RetailRecord0046eac3 {
    unsigned fn0046eac3_00431F52(unsigned, unsigned);
    void operation0046eac3Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0046eac3::operation0046eac3Void(unsigned arg1, unsigned arg2)
{
    ((Field0046eac3_4639_unsignedchar*)(this))->value = 0;
    fn0046eac3_00431F52(arg1, arg2);
    if (((Field0046eac3_1348_unsigned*)(this))->value != 0) {
        finishInlineOperation();
        finishInlineOperation();
        ((Field0046eac3_4623_unsigned*)(this))->value = (arg1 - ((Field0046eac3_20_unsigned*)(this))->value);
        finishInlineOperation();
        finishInlineOperation();
        ((Field0046eac3_4627_unsigned*)(this))->value = (arg2 - ((Field0046eac3_24_unsigned*)(this))->value);
        finishInlineOperation();
        ((Field0046eac3_4631_unsigned*)(this))->value = ((((Field0046eac3_8_unsigned*)(((Field0046eac3_1348_unsigned*)(this))->value))->value + 8) - ((Field0046eac3_4623_unsigned*)(this))->value);
        finishInlineOperation();
        ((Field0046eac3_4635_unsigned*)(this))->value = ((((Field0046eac3_12_unsigned*)(((Field0046eac3_1348_unsigned*)(this))->value))->value + 8) - ((Field0046eac3_4627_unsigned*)(this))->value);
    }
}

struct Dispatch00472a36Slot7Args2 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual unsigned invoke(unsigned, unsigned);
};
struct Target00472a36_004A1A6C { unsigned fn00472a36_004A1A6C(unsigned, unsigned, unsigned); };
struct Field00472a36_232_unsigned { char prefix[232]; unsigned value; };
struct Field00472a36_132_unsigned { char prefix[132]; unsigned value; };
struct Field00472a36_12_unsigned { char prefix[12]; unsigned value; };
struct Field00472a36_8_unsigned { char prefix[8]; unsigned value; };
struct Field00472a36_136_unsigned { char prefix[136]; unsigned value; };
struct Field00472a36_316_unsigned { char prefix[316]; unsigned value; };
struct RetailRecord00472a36 {
    unsigned fn00472a36_00471CF6(unsigned);
    void operation00472a36Void();
};
void RetailRecord00472a36::operation00472a36Void()
{
    unsigned local4;
    if (((Field00472a36_232_unsigned*)(this))->value == 0) {
        finishInlineOperation();
        finishInlineOperation();
        ((Field00472a36_232_unsigned*)(this))->value = ((Dispatch00472a36Slot7Args2*)(((Field00472a36_132_unsigned*)(this))->value))->invoke(((Field00472a36_8_unsigned*)(((Field00472a36_132_unsigned*)(this))->value))->value, ((Field00472a36_12_unsigned*)(((Field00472a36_132_unsigned*)(this))->value))->value);
    }
    ((Target00472a36_004A1A6C*)(((Field00472a36_232_unsigned*)(this))->value))->fn00472a36_004A1A6C(0, 0, ((Field00472a36_132_unsigned*)(this))->value);
    local4 = ((Field00472a36_232_unsigned*)(this))->value;
    ((Field00472a36_136_unsigned*)(this))->value = local4;
    finishInlineOperation();
    ((Field00472a36_316_unsigned*)(this))->value = 0;
    fn00472a36_00471CF6(1);
}

extern "C" unsigned char data004742e8_55b718[];
struct Target004742e8_0044461B { unsigned fn004742e8_0044461B(unsigned); };
struct Target004742e8_004448BD { unsigned fn004742e8_004448BD(unsigned); };
struct Target004742e8_004CE0B3 { unsigned fn004742e8_004CE0B3(unsigned); };
struct Target004742e8_004CD701 { unsigned fn004742e8_004CD701(); };
struct Field004742e8_212_unsigned { char prefix[212]; unsigned value; };
struct Field004742e8_585_unsignedchar { char prefix[585]; unsigned char value; };
extern "C" unsigned char global004742e8_0055B8DF;
extern "C" unsigned global004742e8_00533214;
extern "C" unsigned fn004742e8_0041F08B(unsigned, unsigned);
struct RetailRecord004742e8 {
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
    virtual unsigned slot59();
    unsigned fn004742e8_004BD0C8();
    unsigned fn004742e8_00440A1F();
    unsigned fn004742e8_00473EE5(unsigned);
    unsigned fn004742e8_00440605(unsigned, unsigned, unsigned);
    void operation004742e8Void();
};
void RetailRecord004742e8::operation004742e8Void()
{
    fn004742e8_004BD0C8();
    fn004742e8_00440A1F();
    if (((Target004742e8_0044461B*)((unsigned)data004742e8_55b718))->fn004742e8_0044461B(4) != 0) {
        ((Target004742e8_004448BD*)((unsigned)data004742e8_55b718))->fn004742e8_004448BD(5);
    }
    slot59();
    finishInlineOperation();
    if (((unsigned char)(global004742e8_0055B8DF) & 1) != 0) {
        ((Target004742e8_004CE0B3*)(((Field004742e8_212_unsigned*)(global004742e8_00533214))->value))->fn004742e8_004CE0B3(1);
        fn004742e8_00473EE5(1);
        if (((unsigned char)(((Field004742e8_585_unsignedchar*)(this))->value) & 2) != 0) {
            fn004742e8_0041F08B(2000, 0);
        } else {
            fn004742e8_00440605(96, 13, 1);
            ((Field004742e8_585_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field004742e8_585_unsignedchar*)(this))->value) | 2));
        }
        ((Target004742e8_004CD701*)(((Field004742e8_212_unsigned*)(global004742e8_00533214))->value))->fn004742e8_004CD701();
    }
}

extern "C" unsigned char data00475dfd_55b718[];
struct Target00475dfd_0044430E { unsigned fn00475dfd_0044430E(unsigned, unsigned); };
struct Field00475dfd_4619_unsigned { char prefix[4619]; unsigned value; };
extern "C" unsigned char global00475dfd_0055B8DF;
struct RetailRecord00475dfd {
    void operation00475dfdVoid();
};
void RetailRecord00475dfd::operation00475dfdVoid()
{
    finishInlineOperation();
    if (((unsigned char)(global00475dfd_0055B8DF) & 1) != 0) {
        switch (((Field00475dfd_4619_unsigned*)(this))->value) {
            case 0: 
            ((Target00475dfd_0044430E*)((unsigned)data00475dfd_55b718))->fn00475dfd_0044430E(68, 2);
            ((Target00475dfd_0044430E*)((unsigned)data00475dfd_55b718))->fn00475dfd_0044430E(161, 1);
            break;
            case 1: 
            ((Target00475dfd_0044430E*)((unsigned)data00475dfd_55b718))->fn00475dfd_0044430E(242, 2);
            ((Target00475dfd_0044430E*)((unsigned)data00475dfd_55b718))->fn00475dfd_0044430E(74, 1);
            break;
        }
    }
}

struct Field00478d56_288_unsigned { char prefix[288]; unsigned value; };
struct RetailRecord00478d56 {
    unsigned fn00478d56_0047A05C();
    void operation00478d56Void(unsigned arg1, unsigned arg2);
};
void RetailRecord00478d56::operation00478d56Void(unsigned arg1, unsigned arg2)
{
    if (((Field00478d56_288_unsigned*)(this))->value != 0) {
        fn00478d56_0047A05C();
    } else {
        finishInlineOperation();
    }
}

struct Target00479ff1_004F0674 { unsigned fn00479ff1_004F0674(); };
struct Target00479ff1_004CEC2E { unsigned fn00479ff1_004CEC2E(); };
struct Target00479ff1_004CD701 { unsigned fn00479ff1_004CD701(); };
struct Field00479ff1_288_unsigned { char prefix[288]; unsigned value; };
struct Field00479ff1_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global00479ff1_005333A4;
extern "C" unsigned global00479ff1_00533214;
struct RetailRecord00479ff1 {
    unsigned fn00479ff1_004BA417();
    void operation00479ff1Void();
};
void RetailRecord00479ff1::operation00479ff1Void()
{
    if (((Field00479ff1_288_unsigned*)(this))->value != 0) {
        ((Field00479ff1_288_unsigned*)(this))->value = 0;
        ((Target00479ff1_004F0674*)(global00479ff1_005333A4))->fn00479ff1_004F0674();
        ((Target00479ff1_004CEC2E*)(((Field00479ff1_212_unsigned*)(global00479ff1_00533214))->value))->fn00479ff1_004CEC2E();
        ((Target00479ff1_004CD701*)(((Field00479ff1_212_unsigned*)(global00479ff1_00533214))->value))->fn00479ff1_004CD701();
        fn00479ff1_004BA417();
        finishInlineOperation();
    }
}

struct Target0047a05c_004F0674 { unsigned fn0047a05c_004F0674(); };
struct Target0047a05c_004CEC2E { unsigned fn0047a05c_004CEC2E(); };
struct Target0047a05c_004CD701 { unsigned fn0047a05c_004CD701(); };
struct Field0047a05c_288_unsigned { char prefix[288]; unsigned value; };
struct Field0047a05c_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global0047a05c_005333A4;
extern "C" unsigned global0047a05c_00533214;
struct RetailRecord0047a05c {
    unsigned fn0047a05c_004BA417();
    void operation0047a05cVoid();
};
void RetailRecord0047a05c::operation0047a05cVoid()
{
    if (((Field0047a05c_288_unsigned*)(this))->value != 0) {
        ((Field0047a05c_288_unsigned*)(this))->value = 0;
        ((Target0047a05c_004F0674*)(global0047a05c_005333A4))->fn0047a05c_004F0674();
        ((Target0047a05c_004CEC2E*)(((Field0047a05c_212_unsigned*)(global0047a05c_00533214))->value))->fn0047a05c_004CEC2E();
        ((Target0047a05c_004CD701*)(((Field0047a05c_212_unsigned*)(global0047a05c_00533214))->value))->fn0047a05c_004CD701();
        fn0047a05c_004BA417();
        finishInlineOperation();
    }
}

struct Field0047ca04_277_unsigned { char prefix[277]; unsigned value; };
struct Indexed0047ca04_281_unsigned { char prefix[281]; unsigned value[1]; };
struct Field0047ca04_273_unsigned { char prefix[273]; unsigned value; };
struct RetailRecord0047ca04 {
    unsigned fn0047ca04_0047C85F();
    unsigned fn0047ca04_004BC080(unsigned);
    void operation0047ca04Void(unsigned arg1);
};
void RetailRecord0047ca04::operation0047ca04Void(unsigned arg1)
{
    finishInlineOperation();
    if ((int)arg1 < (int)0) {
        ((Field0047ca04_277_unsigned*)(this))->value = 0xffffffffu;
    } else {
        ((Field0047ca04_277_unsigned*)(this))->value = ((Indexed0047ca04_281_unsigned*)(this))->value[arg1];
    }
    ((Field0047ca04_273_unsigned*)(this))->value = 1;
    fn0047ca04_0047C85F();
    fn0047ca04_004BC080(((Field0047ca04_277_unsigned*)(this))->value);
}

struct Target0047d2ef_004EF13C { unsigned fn0047d2ef_004EF13C(unsigned, unsigned); };
struct Target0047d2ef_00414A1C { unsigned fn0047d2ef_00414A1C(unsigned); };
extern "C" unsigned char global0047d2ef_0055D718;
extern "C" unsigned global0047d2ef_005333A4;
extern "C" unsigned global0047d2ef_00553800;
extern "C" unsigned global0047d2ef_00553804;
extern "C" unsigned global0047d2ef_00533234;
struct RetailRecord0047d2ef {
    unsigned operation0047d2efResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord0047d2ef::operation0047d2efResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    if (global0047d2ef_0055D718 == 0) {
        return (unsigned)(0xffffffffu);
    }
    local8 = ((Target0047d2ef_004EF13C*)(global0047d2ef_005333A4))->fn0047d2ef_004EF13C(arg1, arg2);
    global0047d2ef_00553800 = local8;
    if ((int)local8 < (int)0) {
        global0047d2ef_00553804 = 0xffffffffu;
        return (unsigned)(0xffffffffu);
    }
    local4 = ((Target0047d2ef_00414A1C*)(global0047d2ef_00533234))->fn0047d2ef_00414A1C(local8);
    global0047d2ef_00553804 = local4;
    return (unsigned)(local4);
}

extern "C" unsigned char data0047dacd_55b718[];
struct Target0047dacd_004EF454 { unsigned fn0047dacd_004EF454(unsigned, unsigned); };
struct Target0047dacd_004445F1 { unsigned fn0047dacd_004445F1(); };
struct Target0047dacd_00414861 { unsigned fn0047dacd_00414861(unsigned, unsigned); };
struct Target0047dacd_00451BE2 { unsigned fn0047dacd_00451BE2(); };
struct Target0047dacd_00414A75 { unsigned fn0047dacd_00414A75(); };
struct Target0047dacd_0048BD49 { unsigned fn0047dacd_0048BD49(); };
struct Field0047dacd_8_unsigned { char prefix[8]; unsigned value; };
struct Field0047dacd_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned short global0047dacd_0055B818;
extern "C" unsigned global0047dacd_005333A4;
extern "C" unsigned global0047dacd_00533234;
extern "C" unsigned char global0047dacd_0055D719;
struct RetailRecord0047dacd {
    void operation0047dacdVoid();
};
void RetailRecord0047dacd::operation0047dacdVoid()
{
    finishInlineOperation();
    if (global0047dacd_0055B818 != 0) {
        ((Target0047dacd_004EF454*)(global0047dacd_005333A4))->fn0047dacd_004EF454(0, 0);
        ((Target0047dacd_004445F1*)((unsigned)data0047dacd_55b718))->fn0047dacd_004445F1();
    }
    ((Field0047dacd_8_unsigned*)(this))->value |= 4;
    finishInlineOperation();
    if (((Field0047dacd_20_unsigned*)(global0047dacd_00533234))->value != 0) {
        ((Target0047dacd_00414861*)(global0047dacd_00533234))->fn0047dacd_00414861(1, 1);
        ((Target0047dacd_00451BE2*)(global0047dacd_00533234))->fn0047dacd_00451BE2();
    }
    ((Target0047dacd_00414A75*)(global0047dacd_00533234))->fn0047dacd_00414A75();
    finishInlineOperation();
    if (global0047dacd_0055D719 != 0) {
        ((Target0047dacd_0048BD49*)((unsigned)data0047dacd_55b718))->fn0047dacd_0048BD49();
    }
}

struct Field0048d134_12_unsigned { char prefix[12]; unsigned value; };
struct Field0048d134_489_unsigned { char prefix[489]; unsigned value; };
struct Field0048d134_493_unsigned { char prefix[493]; unsigned value; };
struct Field0048d134_819_unsigned { char prefix[819]; unsigned value; };
struct Field0048d134_4_unsigned { char prefix[4]; unsigned value; };
struct Field0048d134_497_unsigned { char prefix[497]; unsigned value; };
extern "C" unsigned char global0048d134_0055B8DF;
struct RetailRecord0048d134 {
    unsigned fn0048d134_0048CD43(unsigned);
    unsigned fn0048d134_004904D2(unsigned, unsigned);
    unsigned fn0048d134_0048E3DA();
    void operation0048d134Void(unsigned arg1);
};
void RetailRecord0048d134::operation0048d134Void(unsigned arg1)
{
    if (((Field0048d134_12_unsigned*)(arg1))->value == 2) {
        fn0048d134_0048CD43(arg1);
        fn0048d134_004904D2(arg1, 3);
        if (*(unsigned*)(arg1) == 1) {
            --((Field0048d134_489_unsigned*)(this))->value;
            ++((Field0048d134_493_unsigned*)(this))->value;
            if ((int)((Field0048d134_4_unsigned*)(((Field0048d134_819_unsigned*)(this))->value))->value > (int)440) {
                ++((Field0048d134_497_unsigned*)(this))->value;
                if ((int)((Field0048d134_497_unsigned*)(this))->value >= (int)5) {
                    if (((Field0048d134_12_unsigned*)(((Field0048d134_819_unsigned*)(this))->value))->value != 2) {
                        if (((Field0048d134_12_unsigned*)(((Field0048d134_819_unsigned*)(this))->value))->value != 3) {
                            global0048d134_0055B8DF = 1;
                            finishInlineOperation();
                            fn0048d134_0048E3DA();
                        }
                    }
                }
            }
        } else {
            global0048d134_0055B8DF = 5;
            finishInlineOperation();
            fn0048d134_0048E3DA();
        }
    }
}

struct Target00491b7b_004A1EFE { unsigned fn00491b7b_004A1EFE(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Field00491b7b_1243_unsigned { char prefix[1243]; unsigned value; };
struct Field00491b7b_257_unsigned { char prefix[257]; unsigned value; };
extern "C" unsigned global00491b7b_0055D734;
extern "C" unsigned global00491b7b_0055D730;
extern "C" unsigned global00491b7b_0055D72C;
extern "C" unsigned global00491b7b_0055D728;
struct RetailRecord00491b7b {
    void operation00491b7bVoid();
};
void RetailRecord00491b7b::operation00491b7bVoid()
{
    unsigned local4;
    unsigned local8;
    local8 = 311;
    local4 = 162;
    finishInlineOperation();
    ((Target00491b7b_004A1EFE*)(((Field00491b7b_257_unsigned*)(this))->value))->fn00491b7b_004A1EFE(local8, local4, ((Field00491b7b_1243_unsigned*)(this))->value, global00491b7b_0055D728, global00491b7b_0055D72C, global00491b7b_0055D730, global00491b7b_0055D734);
}

struct Field004926b1_1499_unsignedchar { char prefix[1499]; unsigned char value; };
extern "C" unsigned char global004926b1_0055B8DF;
struct RetailRecord004926b1 {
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
    virtual unsigned slot59();
    unsigned fn004926b1_004BD0C8();
    unsigned fn004926b1_00440A1F();
    unsigned fn004926b1_004932E3();
    void operation004926b1Void();
};
void RetailRecord004926b1::operation004926b1Void()
{
    fn004926b1_004BD0C8();
    if (((Field004926b1_1499_unsignedchar*)(this))->value == 0) {
        fn004926b1_00440A1F();
    }
    slot59();
    fn004926b1_004932E3();
    if (((Field004926b1_1499_unsignedchar*)(this))->value != 0) {
        global004926b1_0055B8DF = 3;
        finishInlineOperation();
    }
}

extern "C" unsigned char data004932e3_55b718[];
struct Target004932e3_0044430E { unsigned fn004932e3_0044430E(unsigned, unsigned); };
extern "C" unsigned char global004932e3_0055B8DF;
struct RetailRecord004932e3 {
    void operation004932e3Void();
};
void RetailRecord004932e3::operation004932e3Void()
{
    finishInlineOperation();
    if (((unsigned char)(global004932e3_0055B8DF) & 1) != 0) {
        ((Target004932e3_0044430E*)((unsigned)data004932e3_55b718))->fn004932e3_0044430E(125, 2);
        ((Target004932e3_0044430E*)((unsigned)data004932e3_55b718))->fn004932e3_0044430E(126, 1);
    }
}

struct Dispatch00496cb1Slot39Args1 {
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
extern "C" unsigned global00496cb1_00535660;
extern "C" void operation00496cb1Void()
{
    unsigned local4;
    unsigned local8;
    if (global00496cb1_00535660 != 0) {
        local8 = global00496cb1_00535660;
        local4 = local8;
        if (local4 != 0) {
            ((Dispatch00496cb1Slot39Args1*)(local4))->invoke(1);
            finishInlineOperation();
        }
        global00496cb1_00535660 = 0;
    }
}

extern "C" unsigned char global00497382_0055B8DF;
extern "C" unsigned fn00497382_0041F08B(unsigned, unsigned);
struct RetailRecord00497382 {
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
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual unsigned slot64();
    unsigned fn00497382_004BD0C8();
    unsigned fn00497382_00434358();
    unsigned fn00497382_0049755A();
    void operation00497382Void();
};
void RetailRecord00497382::operation00497382Void()
{
    fn00497382_004BD0C8();
    fn00497382_00434358();
    slot64();
    fn00497382_0049755A();
    finishInlineOperation();
    if (((unsigned char)(global00497382_0055B8DF) & 1) != 0) {
        fn00497382_0041F08B(2000, 1);
    }
}

struct Field004b80b0_72_unsigned { char prefix[72]; unsigned value; };
struct RetailRecord004b80b0 {
    unsigned operation004b80b0Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004b80b0::operation004b80b0Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    finishInlineOperation();
    local4 = (((unsigned*)(((Field004b80b0_72_unsigned*)(this))->value))[arg3] + arg2);
    *(unsigned*)(arg1) = local4;
    return (unsigned)(arg1);
}

struct Field004b8150_8_unsigned { char prefix[8]; unsigned value; };
struct RetailRecord004b8150 {
    unsigned operation004b8150Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004b8150::operation004b8150Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    finishInlineOperation();
    arg2 += (((Field004b8150_8_unsigned*)(this))->value - arg3);
    *(unsigned*)(arg1) = arg2;
    return (unsigned)(arg1);
}

struct Field004b8190_68_unsigned { char prefix[68]; unsigned value; };
extern "C" unsigned fn004b8190_004B81D0(unsigned, unsigned);
struct RetailRecord004b8190 {
    unsigned operation004b8190Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004b8190::operation004b8190Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    finishInlineOperation();
    local4 = fn004b8190_004B81D0(((Field004b8190_68_unsigned*)(this))->value, arg2);
    *(unsigned*)(arg1) = local4;
    return (unsigned)(arg1);
}

struct Target004ed0ba_0050444E { unsigned fn004ed0ba_0050444E(); };
struct Field004ed0ba_276_unsigned { char prefix[276]; unsigned value; };
extern "C" unsigned fn004ed0ba_004242BB(unsigned);
struct RetailRecord004ed0ba {
    void operation004ed0baVoid();
};
void RetailRecord004ed0ba::operation004ed0baVoid()
{
    unsigned local4;
    unsigned local8;
    if (((Field004ed0ba_276_unsigned*)(this))->value != 0) {
        local8 = ((Field004ed0ba_276_unsigned*)(this))->value;
        local4 = local8;
        if (local4 != 0) {
            ((Target004ed0ba_0050444E*)(local4))->fn004ed0ba_0050444E();
            fn004ed0ba_004242BB(local4);
            finishInlineOperation();
            finishInlineOperation();
        }
    }
}

struct Field004f566e_360_unsigned { char prefix[360]; unsigned value; };
struct Field004f566e_368_unsigned { char prefix[368]; unsigned value; };
struct Field004f566e_380_unsigned { char prefix[380]; unsigned value; };
struct Field004f566e_388_unsigned { char prefix[388]; unsigned value; };
struct RetailRecord004f566e {
    unsigned operation004f566eResult();
};
unsigned RetailRecord004f566e::operation004f566eResult()
{
    ((Field004f566e_360_unsigned*)(this))->value = 0;
    ((Field004f566e_368_unsigned*)(this))->value = 1;
    finishInlineOperation();
    ((Field004f566e_380_unsigned*)(this))->value = 0;
    ((Field004f566e_388_unsigned*)(this))->value = 1;
    finishInlineOperation();
    return (unsigned)(0);
}
