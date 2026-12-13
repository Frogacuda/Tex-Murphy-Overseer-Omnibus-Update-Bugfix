#pragma pack(1)
#if RETAIL_ROUTINE == 0x4131a5
struct RetailRecord004131a5 {
    unsigned fn004131a5_004123FC(unsigned, unsigned, unsigned);
    unsigned operation004131a5Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
unsigned RetailRecord004131a5::operation004131a5Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    unsigned local4;
    if (((int)arg1 < (int)0) || ((int)arg1 >= (int)640) || ((int)arg2 < (int)0) || ((int)arg2 >= (int)480)) {
        *(unsigned*)(arg3) = 0xffffffffu;
        return (unsigned)(1);
    }
    if (*(unsigned*)(arg3) == 0xffffffffu) {
        local4 = (unsigned char)(fn004131a5_004123FC(*(unsigned*)(arg3), arg1, arg2));
        if (local4 == 0) {
            return (unsigned)(1);
        }
        if (local4 == 5) {
            *(unsigned*)(arg3) = 0;
            *(unsigned char*)(arg4) = 5;
            return (unsigned)(1);
        }
        return (unsigned)(0);
    }
    local4 = (unsigned char)(fn004131a5_004123FC(*(unsigned*)(arg3), arg1, arg2));
    if ((local4 == 0) || (local4 == 4)) {
        if (*(unsigned char*)(arg4) == 5) {
            *(unsigned*)(arg3) = 0xffffffffu;
            return (unsigned)(1);
        }
        return (unsigned)(0);
    }
    if (((int)local4 <= (int)3) || (local4 == 5)) {
        *(unsigned char*)(arg4) = (unsigned char)(*(unsigned char*)&local4);
        return (unsigned)(1);
    }
    if (local4 == 6) {
        if ((int)*(unsigned*)(arg3) < (int)2) {
            ++*(unsigned*)(arg3);
        }
    }
    if (local4 == 7) {
        if ((int)*(unsigned*)(arg3) >= (int)0) {
            --*(unsigned*)(arg3);
        }
    }
    *(unsigned char*)(arg4) = (unsigned char)(fn004131a5_004123FC(*(unsigned*)(arg3), arg1, arg2));
    return (unsigned)(1);
}

#endif

#if RETAIL_ROUTINE == 0x413f9e
struct Field00413f9e_1243_unsigned { char prefix[1243]; unsigned value; };
struct Field00413f9e_1331_unsignedchar { char prefix[1331]; unsigned char value; };
struct Field00413f9e_1327_unsigned { char prefix[1327]; unsigned value; };
struct Field00413f9e_1323_unsigned { char prefix[1323]; unsigned value; };
struct Indexed00413f9e_1332_unsigned { char prefix[1332]; unsigned value[1]; };
struct Indexed00413f9e_1336_unsigned { char prefix[1336]; unsigned value[1]; };
struct Indexed00413f9e_1340_unsigned { char prefix[1340]; unsigned value[1]; };
extern "C" unsigned fn00413f9e_0050EA10(unsigned, unsigned, unsigned);
struct RetailRecord00413f9e {
    void operation00413f9eVoid(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord00413f9e::operation00413f9eVoid(unsigned arg1, unsigned arg2, unsigned arg3)
{
    if (((Field00413f9e_1243_unsigned*)(this))->value == 0xffffffffu) {
        ((Field00413f9e_1331_unsignedchar*)(this))->value = 0;
        ((Field00413f9e_1327_unsigned*)(this))->value = 0;
        ((Field00413f9e_1323_unsigned*)(this))->value = 1;
        return;
    }
    --((Field00413f9e_1323_unsigned*)(this))->value;
    if (((Field00413f9e_1243_unsigned*)(this))->value == 0) {
        if ((((Field00413f9e_1331_unsignedchar*)(this))->value == 0) || ((int)((Field00413f9e_1323_unsigned*)(this))->value <= (int)0)) {
            if (((Field00413f9e_1327_unsigned*)(this))->value == 4) {
                fn00413f9e_0050EA10(((unsigned)this + 1332), ((unsigned)this + 1344), 36);
                --((Field00413f9e_1327_unsigned*)(this))->value;
            }
            ((Indexed00413f9e_1332_unsigned*)(this))->value[(((Field00413f9e_1327_unsigned*)(this))->value * 3)] = arg1;
            ((Indexed00413f9e_1336_unsigned*)(this))->value[(((Field00413f9e_1327_unsigned*)(this))->value * 3)] = arg2;
            ((Indexed00413f9e_1340_unsigned*)(this))->value[(((Field00413f9e_1327_unsigned*)(this))->value * 3)] = arg3;
            ++((Field00413f9e_1327_unsigned*)(this))->value;
            ((Field00413f9e_1331_unsignedchar*)(this))->value = 1;
            ((Field00413f9e_1323_unsigned*)(this))->value = 100;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x442188
struct Target00442188_00444FB1 { unsigned fn00442188_00444FB1(unsigned, unsigned); };
struct Indexed00442188_12_unsigned { char prefix[12]; unsigned value[1]; };
struct Field00442188_32_unsigned { char prefix[32]; unsigned value; };
struct Field00442188_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord00442188 {
    unsigned operation00442188Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord00442188::operation00442188Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    local4 = 0;
    for (; (int)local4 < (int)5; ++local4) {
        if (((Target00442188_00444FB1*)(((Indexed00442188_12_unsigned*)(this))->value[local4]))->fn00442188_00444FB1(arg1, arg2) != 0) {
            break;
        }
    }
    if ((local4 == 5) || (((Field00442188_32_unsigned*)(this))->value == local4)) {
        return (unsigned)(0xffffffffu);
    }
    ((Field00442188_36_unsigned*)(this))->value = local4;
    return (unsigned)(((Field00442188_36_unsigned*)(this))->value);
}

#endif

#if RETAIL_ROUTINE == 0x455620
struct Target00455620_004CD6CF { unsigned fn00455620_004CD6CF(unsigned, unsigned); };
struct Field00455620_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global00455620_00533214;
struct RetailRecord00455620 {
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
    unsigned fn00455620_0043F516(unsigned);
    unsigned operation00455620Result(unsigned arg1);
};
unsigned RetailRecord00455620::operation00455620Result(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    if ((arg1 == 32) || (arg1 == 13)) {
        ((Target00455620_004CD6CF*)(((Field00455620_212_unsigned*)(global00455620_00533214))->value))->fn00455620_004CD6CF((unsigned)&(local4), (unsigned)&(local8));
        slot14(local4, local8);
    }
    return (unsigned)(fn00455620_0043F516(arg1));
}

#endif

#if RETAIL_ROUTINE == 0x4b226e
struct Field004b226e_8_unsigned { char prefix[8]; unsigned value; };
struct Field004b226e_12_unsigned { char prefix[12]; unsigned value; };
struct Field004b226e_144_unsignedchar { char prefix[144]; unsigned char value; };
struct RetailRecord004b226e {
    unsigned fn004b226e_0049E71F(unsigned, unsigned, unsigned);
    unsigned operation004b226eResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004b226e::operation004b226eResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    if (((int)arg1 < (int)0) || ((int)((Field004b226e_8_unsigned*)(this))->value <= (int)arg1) || ((int)arg2 < (int)0) || ((int)((Field004b226e_12_unsigned*)(this))->value <= (int)arg2)) {
        return (unsigned)(0xffffffffu);
    }
    local4 = *(unsigned*)(fn004b226e_0049E71F((unsigned)&(local8), arg1, arg2));
    if (((Field004b226e_144_unsignedchar*)(this))->value == *(unsigned char*)&local4) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4b22ff
struct Field004b22ff_8_unsigned { char prefix[8]; unsigned value; };
struct Field004b22ff_12_unsigned { char prefix[12]; unsigned value; };
struct Field004b22ff_212_unsignedchar { char prefix[212]; unsigned char value; };
struct RetailRecord004b22ff {
    unsigned fn004b22ff_0049E71F(unsigned, unsigned, unsigned);
    unsigned operation004b22ffResult(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004b22ff::operation004b22ffResult(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    if (((int)arg1 < (int)0) || ((int)((Field004b22ff_8_unsigned*)(this))->value <= (int)arg1) || ((int)arg2 < (int)0) || ((int)((Field004b22ff_12_unsigned*)(this))->value <= (int)arg2)) {
        return (unsigned)(0xffffffffu);
    }
    local4 = *(unsigned*)(fn004b22ff_0049E71F((unsigned)&(local8), arg1, arg2));
    if (((Field004b22ff_212_unsignedchar*)(this))->value == *(unsigned char*)&local4) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4f1805
struct Dispatch004f1805Slot18Args1 {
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
    virtual unsigned invoke(unsigned);
};
struct Dispatch004f1805Slot17Args3 {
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
    virtual unsigned invoke(unsigned, unsigned, unsigned);
};
struct Field004f1805_280_unsigned { char prefix[280]; unsigned value; };
struct Field004f1805_124_unsigned { char prefix[124]; unsigned value; };
struct Field004f1805_20_unsigned { char prefix[20]; unsigned value; };
struct Field004f1805_6_unsignedshort { char prefix[6]; unsigned short value; };
struct Field004f1805_272_unsigned { char prefix[272]; unsigned value; };
struct RetailRecord004f1805 {
    unsigned operation004f1805Result(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004f1805::operation004f1805Result(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    if ((((Field004f1805_280_unsigned*)(this))->value == 0) || (arg2 == 0) || (arg3 == 0)) {
        return (unsigned)(0x80070057u);
    }
    local4 = (short)(((Field004f1805_6_unsignedshort*)(((Field004f1805_20_unsigned*)(((unsigned*)(((Field004f1805_124_unsigned*)(((Field004f1805_280_unsigned*)(this))->value))->value))[arg1]))->value))->value);
    local8 = ((Dispatch004f1805Slot18Args1*)(((Field004f1805_272_unsigned*)(this))->value))->invoke(local4);
    if ((int)local8 < (int)0) {
        return (unsigned)(0x887600ffu);
    }
    ((Dispatch004f1805Slot17Args3*)(((Field004f1805_272_unsigned*)(this))->value))->invoke(local8, arg2, arg3);
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4f5581
struct Field004f5581_4_unsigned { char prefix[4]; unsigned value; };
struct Block004f5581Size44 { unsigned char bytes[44]; };
struct RetailRecord004f5581 {
    unsigned operation004f5581Result(unsigned arg1);
};
unsigned RetailRecord004f5581::operation004f5581Result(unsigned arg1)
{
    if (arg1 != 0) {
        if ((((Field004f5581_4_unsigned*)(arg1))->value == 1) || (((Field004f5581_4_unsigned*)(arg1))->value == 2)) {
            *(Block004f5581Size44*)(((unsigned)this + 28)) = *(Block004f5581Size44*)(arg1);
            return (unsigned)(0);
        } else {
            return (unsigned)(0x89000003u);
        }
    }
    return (unsigned)(0x89000001u);
}

#endif

#if RETAIL_ROUTINE == 0x4f56e7
struct Field004f56e7_32_unsigned { char prefix[32]; unsigned value; };
struct RetailRecord004f56e7 {
    unsigned operation004f56e7Result(unsigned arg1);
};
unsigned RetailRecord004f56e7::operation004f56e7Result(unsigned arg1)
{
    if ((arg1 == 1) || (arg1 == 2)) {
        ((Field004f56e7_32_unsigned*)(this))->value = arg1;
        return (unsigned)(0);
    }
    return (unsigned)(0x89000003u);
}

#endif

#if RETAIL_ROUTINE == 0x4fa25f
extern "C" unsigned char data004fa25f_553c58[];
extern "C" unsigned char data004fa25f_553c88[];
struct Target004fa25f_004E0AC1 { unsigned fn004fa25f_004E0AC1(unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Field004fa25f_416_unsigned { char prefix[416]; unsigned value; };
struct Field004fa25f_352_unsigned { char prefix[352]; unsigned value; };
struct Field004fa25f_4_unsigned { char prefix[4]; unsigned value; };
struct RetailRecord004fa25f {
    unsigned fn004fa25f_00509341(unsigned, unsigned);
    unsigned operation004fa25fResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004fa25f::operation004fa25fResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    local4 = 0;
    if (((Field004fa25f_416_unsigned*)(this))->value != 0) {
        local4 = 2048;
    } else {
        local4 = 16384;
    }
    ((Field004fa25f_4_unsigned*)(this))->value = ((Target004fa25f_004E0AC1*)(((Field004fa25f_352_unsigned*)(this))->value))->fn004fa25f_004E0AC1(arg3, arg1, arg2, local4, 0);
    if (((Field004fa25f_4_unsigned*)(this))->value != 0) {
        if ((((Field004fa25f_4_unsigned*)(this))->value == 0x8007000eu) || (((Field004fa25f_4_unsigned*)(this))->value == 0x8876017cu)) {
            fn004fa25f_00509341(((Field004fa25f_4_unsigned*)(this))->value, (unsigned)data004fa25f_553c58);
        } else {
            fn004fa25f_00509341(((Field004fa25f_4_unsigned*)(this))->value, (unsigned)data004fa25f_553c88);
        }
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4323c1
static inline void finishInlineOperation() { return; }
struct Target004323c1_004C1C81 { unsigned fn004323c1_004C1C81(unsigned, unsigned); };
struct Target004323c1_004EB860 { unsigned fn004323c1_004EB860(unsigned); };
struct Field004323c1_4597_unsigned { char prefix[4597]; unsigned value; };
struct Field004323c1_4601_unsigned { char prefix[4601]; unsigned value; };
struct Field004323c1_4605_unsignedchar { char prefix[4605]; unsigned char value; };
struct Field004323c1_4606_unsignedchar { char prefix[4606]; unsigned char value; };
extern "C" unsigned global004323c1_00533214;
extern "C" unsigned global004323c1_005333A8;
struct RetailRecord004323c1 {
    void operation004323c1Void(unsigned arg1);
};
void RetailRecord004323c1::operation004323c1Void(unsigned arg1)
{
    unsigned local4;
    switch (arg1) {
        finishInlineOperation();
        case 231: 
        ((Target004323c1_004C1C81*)(global004323c1_00533214))->fn004323c1_004C1C81((unsigned)this, 231);
        break;
        case 101: 
        if (((Field004323c1_4597_unsigned*)(this))->value != 0) {
            local4 = ((Target004323c1_004EB860*)(global004323c1_005333A8))->fn004323c1_004EB860(((Field004323c1_4601_unsigned*)(this))->value);
            if ((local4 == 0) || (local4 == 3)) {
                ((Field004323c1_4597_unsigned*)(this))->value = 0;
                ((Field004323c1_4605_unsignedchar*)(this))->value = (unsigned char)(((unsigned char)(((Field004323c1_4605_unsignedchar*)(this))->value) | ((Field004323c1_4606_unsignedchar*)(this))->value));
                ((Field004323c1_4606_unsignedchar*)(this))->value = 0;
            }
        }
        break;
    }
}

#endif

#if RETAIL_ROUTINE == 0x439b73
static inline void finishInlineOperation() { return; }
struct Frame439b73 {
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00439b73_0049179E { unsigned fn00439b73_0049179E(unsigned); };
struct Target00439b73_00426D5C { unsigned fn00439b73_00426D5C(unsigned, unsigned); };
struct Field00439b73_214_unsigned { char prefix[214]; unsigned value; };
struct Field00439b73_276_unsigned { char prefix[276]; unsigned value; };
struct Field00439b73_280_unsigned { char prefix[280]; unsigned value; };
struct Field00439b73_284_unsigned { char prefix[284]; unsigned value; };
struct Field00439b73_260_unsigned { char prefix[260]; unsigned value; };
struct Field00439b73_136_unsigned { char prefix[136]; unsigned value; };
struct Field00439b73_144_unsigned { char prefix[144]; unsigned value; };
struct Field00439b73_148_unsigned { char prefix[148]; unsigned value; };
extern "C" unsigned global00439b73_005333B4;
extern "C" unsigned short global00439b73_0055C813;
extern "C" unsigned global00439b73_005300B8;
extern "C" unsigned short global00439b73_0055C815;
extern "C" unsigned global00439b73_00558AC4;
struct RetailRecord00439b73 {
    unsigned fn00439b73_00438954(unsigned);
    unsigned fn00439b73_00438609();
    unsigned fn00439b73_00438868(unsigned);
    void operation00439b73Void();
};
void RetailRecord00439b73::operation00439b73Void()
{
    Frame439b73 frame;
    finishInlineOperation();
    ((Target00439b73_0049179E*)(global00439b73_005333B4))->fn00439b73_0049179E(1);
    finishInlineOperation();
    finishInlineOperation();
    ((Field00439b73_276_unsigned*)(this))->value = ((short)(global00439b73_0055C813) - ((Field00439b73_214_unsigned*)(global00439b73_005300B8))->value);
    ++((Field00439b73_276_unsigned*)(this))->value;
    finishInlineOperation();
    ((Field00439b73_280_unsigned*)(this))->value = (short)(global00439b73_0055C815);
    if ((int)((Field00439b73_276_unsigned*)(this))->value <= (int)0) {
        ((Field00439b73_276_unsigned*)(this))->value = 0;
        ((Field00439b73_280_unsigned*)(this))->value = 0;
    } else {
        if ((int)((Field00439b73_276_unsigned*)(this))->value <= (int)((Field00439b73_280_unsigned*)(this))->value) {
            ((Field00439b73_280_unsigned*)(this))->value = (((Field00439b73_276_unsigned*)(this))->value - 1);
        }
    }
    frame.local8 = ((Field00439b73_280_unsigned*)(this))->value;
    global00439b73_0055C815 = (unsigned short)(frame.local8);
    finishInlineOperation();
    fn00439b73_00438954(0);
    if ((int)((Field00439b73_276_unsigned*)(this))->value > (int)1) {
        ((Field00439b73_284_unsigned*)(this))->value = ((int)((((Field00439b73_280_unsigned*)(this))->value * global00439b73_00558AC4)) / (int)((((Field00439b73_276_unsigned*)(this))->value - 1)));
    } else {
        ((Field00439b73_284_unsigned*)(this))->value = (((Field00439b73_280_unsigned*)(this))->value * global00439b73_00558AC4);
    }
    frame.local4 = ((Field00439b73_260_unsigned*)(this))->value;
    ((Field00439b73_136_unsigned*)(this))->value = frame.local4;
    finishInlineOperation();
    finishInlineOperation();
    if ((((Field00439b73_144_unsigned*)(this))->value == 5) || (((Field00439b73_144_unsigned*)(this))->value == 6)) {
        frame.local12 = 1;
    } else {
        frame.local12 = 0;
    }
    finishInlineOperation();
    ((Target00439b73_00426D5C*)(global00439b73_005300B8))->fn00439b73_00426D5C((((Field00439b73_148_unsigned*)(this))->value | frame.local12), 0xffffffffu);
    fn00439b73_00438609();
    fn00439b73_00438868(0);
}

#endif

#if RETAIL_ROUTINE == 0x47c99e
static inline void finishInlineOperation() { return; }
struct Field0047c99e_465_unsigned { char prefix[465]; unsigned value; };
struct Field0047c99e_477_unsigned { char prefix[477]; unsigned value; };
struct RetailRecord0047c99e {
    unsigned fn0047c99e_0047CEA2(unsigned, unsigned);
    unsigned fn0047c99e_0047CA04(unsigned);
    void operation0047c99eVoid(unsigned arg1, unsigned arg2);
};
void RetailRecord0047c99e::operation0047c99eVoid(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    if (((Field0047c99e_465_unsigned*)(this))->value != 0) {
        local4 = fn0047c99e_0047CEA2(arg1, arg2);
        if (((int)((Field0047c99e_477_unsigned*)(this))->value >= (int)3) || ((int)local4 >= (int)0)) {
            fn0047c99e_0047CA04(local4);
            finishInlineOperation();
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x47f06d
struct Frame47f06d {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" __declspec(dllimport) unsigned __stdcall import0047f06d_GetCursorPos(unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import0047f06d_GetAsyncKeyState(unsigned);
struct Target0047f06d_004C0B3F { unsigned fn0047f06d_004C0B3F(unsigned, unsigned); };
struct Dispatch0047f06dSlot23Args2 {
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
struct Dispatch0047f06dSlot14Args2 {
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
struct Dispatch0047f06dSlot15Args2 {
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
extern "C" unsigned global0047f06d_00533214;
extern "C" unsigned global0047f06d_0055B308;
extern "C" unsigned global0047f06d_0055B30C;
extern "C" unsigned short global0047f06d_0055B310;
extern "C" unsigned short global0047f06d_0055B300;
extern "C" void operation0047f06dVoid()
{
    Frame47f06d frame;
    import0047f06d_GetCursorPos((unsigned)&(frame.local16));
    frame.local4 = ((Target0047f06d_004C0B3F*)(global0047f06d_00533214))->fn0047f06d_004C0B3F(frame.local16, frame.local12);
    if ((global0047f06d_0055B308 != global0047f06d_0055B308) || (global0047f06d_0055B30C != global0047f06d_0055B30C)) {
        ((Dispatch0047f06dSlot23Args2*)(frame.local4))->invoke(frame.local16, frame.local12);
    }
    if (frame.local4 != 0) {
        *(unsigned short*)&frame.local8 = (unsigned short)(import0047f06d_GetAsyncKeyState(1));
        if ((short)(*(unsigned short*)&frame.local8) != 0) {
            ((Dispatch0047f06dSlot14Args2*)(frame.local4))->invoke(frame.local16, frame.local12);
        } else {
            if ((short)(global0047f06d_0055B310) != 0) {
                ((Dispatch0047f06dSlot15Args2*)(frame.local4))->invoke(frame.local16, frame.local12);
            }
        }
        global0047f06d_0055B310 = (unsigned short)(*(unsigned short*)&frame.local8);
        *(unsigned short*)&frame.local8 = (unsigned short)(import0047f06d_GetAsyncKeyState(2));
        if ((short)(*(unsigned short*)&frame.local8) != 0) {
            ((Dispatch0047f06dSlot14Args2*)(frame.local4))->invoke(frame.local16, frame.local12);
        } else {
            if ((short)(global0047f06d_0055B300) != 0) {
                ((Dispatch0047f06dSlot15Args2*)(frame.local4))->invoke(frame.local16, frame.local12);
            }
        }
        global0047f06d_0055B300 = (unsigned short)(*(unsigned short*)&frame.local8);
    }
    global0047f06d_0055B308 = frame.local16;
    global0047f06d_0055B30C = frame.local12;
}

#endif
