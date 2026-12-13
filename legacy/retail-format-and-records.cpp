#pragma pack(1)
#if RETAIL_ROUTINE == 0x41eedd
extern "C" unsigned char data0041eedd_52fe28[];
struct Field0041eedd_3_unsignedchar { char prefix[3]; unsigned char value; };
struct Field0041eedd_2_unsignedchar { char prefix[2]; unsigned char value; };
extern "C" unsigned fn0041eedd_0050E460(unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned operation0041eeddResult(unsigned arg1, unsigned arg2)
{
    return (unsigned)(fn0041eedd_0050E460(arg1, (unsigned)data0041eedd_52fe28, (((Field0041eedd_2_unsignedchar*)(arg2))->value + 1), ((Field0041eedd_3_unsignedchar*)(arg2))->value, ((int)((short)(*(unsigned short*)(arg2))) % (int)(100))));
}

#endif
#if RETAIL_ROUTINE == 0x41ef20
extern "C" unsigned char data0041ef20_52fe38[];
struct Field0041ef20_1_unsignedchar { char prefix[1]; unsigned char value; };
extern "C" unsigned fn0041ef20_0050E460(unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned operation0041ef20Result(unsigned arg1, unsigned arg2)
{
    unsigned local4;
    unsigned local8;
    local4 = ((int)(*(unsigned char*)(arg2)) % (int)(12));
    if (local4 == 0) {
        local4 = 12;
    }
    if ((int)*(unsigned char*)(arg2) >= (int)12) {
        *(unsigned char*)&local8 = 80;
    } else {
        *(unsigned char*)&local8 = 65;
    }
    return (unsigned)(fn0041ef20_0050E460(arg1, (unsigned)data0041ef20_52fe38, local4, ((Field0041ef20_1_unsignedchar*)(arg2))->value, *(unsigned char*)&local8));
}

#endif
#if RETAIL_ROUTINE == 0x4f18be
struct Field004f18be_280_unsigned { char prefix[280]; unsigned value; };
struct Field004f18be_140_unsigned { char prefix[140]; unsigned value; };
struct Indexed004f18be_4_unsigned { char prefix[4]; unsigned value[1]; };
struct Indexed004f18be_8_unsigned { char prefix[8]; unsigned value[1]; };
struct Field004f18be_132_unsigned { char prefix[132]; unsigned value; };
struct RetailRecord004f18be {
    unsigned operation004f18beResult(unsigned arg1);
};
unsigned RetailRecord004f18be::operation004f18beResult(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    if ((int)arg1 >= (int)0) {
        local8 = *(unsigned*)((((*(unsigned*)((((Field004f18be_140_unsigned*)(((Field004f18be_280_unsigned*)(this))->value))->value) + (((arg1 << 2) * 5)) * 1 + 4) << 2) + ((Field004f18be_140_unsigned*)(((Field004f18be_280_unsigned*)(this))->value))->value)) + (((arg1 << 2) * 5)) * 1 + 8);
        local4 = (((Field004f18be_132_unsigned*)(((Field004f18be_280_unsigned*)(this))->value))->value + ((local8 << 2) * 9));
    } else {
        local4 = 0;
    }
    return (unsigned)(local4);
}

#endif
#if RETAIL_ROUTINE == 0x41b998
static inline void finishInlineOperation() { return; }
struct Field0041b998_136_unsigned { char prefix[136]; unsigned value; };
extern "C" unsigned short global0041b998_0055B825;
extern "C" unsigned char global0041b998_0055D719;
struct RetailRecord0041b998 {
    void operation0041b998Void();
};
void RetailRecord0041b998::operation0041b998Void()
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)(((Field0041b998_136_unsigned*)(this))->value);
    global0041b998_0055B825 = (unsigned short)(((short)(global0041b998_0055B825) + (short)(*(unsigned short*)&local4)));
    global0041b998_0055D719 = 1;
    finishInlineOperation();
}

#endif
#if RETAIL_ROUTINE == 0x450239
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data00450239_55b718[];
struct Target00450239_004447D2 { unsigned fn00450239_004447D2(unsigned); };
struct Target00450239_00444810 { unsigned fn00450239_00444810(unsigned); };
struct Target00450239_0044484E { unsigned fn00450239_0044484E(unsigned); };
struct Target00450239_00444883 { unsigned fn00450239_00444883(unsigned); };
extern "C" unsigned global00450239_0055CABA;
extern "C" unsigned global00450239_0055CAB6;
extern "C" unsigned short global00450239_0055CAB4;
extern "C" unsigned short global00450239_0055CAAC;
struct RetailRecord00450239 {
    unsigned fn00450239_00414493();
    void operation00450239Void();
};
void RetailRecord00450239::operation00450239Void()
{
    unsigned local4;
    unsigned local8;
    *(unsigned short*)&local8 = (unsigned short)(fn00450239_00414493());
    finishInlineOperation();
    *(unsigned short*)&local4 = (unsigned short)(((short)((unsigned short)(((int)global00450239_0055CABA >> 12))) + (short)(*(unsigned short*)&local8)));
    ((Target00450239_004447D2*)((unsigned)data00450239_55b718))->fn00450239_004447D2(local4);
    finishInlineOperation();
    *(unsigned short*)&local4 = (unsigned short)(((short)((unsigned short)(((int)global00450239_0055CAB6 >> 12))) + (short)(*(unsigned short*)&local8)));
    ((Target00450239_00444810*)((unsigned)data00450239_55b718))->fn00450239_00444810(local4);
    finishInlineOperation();
    *(unsigned short*)&local4 = (unsigned short)(((short)(global00450239_0055CAB4) + (short)(*(unsigned short*)&local8)));
    ((Target00450239_0044484E*)((unsigned)data00450239_55b718))->fn00450239_0044484E(local4);
    finishInlineOperation();
    *(unsigned short*)&local4 = (unsigned short)(((short)(global00450239_0055CAAC) + (short)(*(unsigned short*)&local8)));
    ((Target00450239_00444883*)((unsigned)data00450239_55b718))->fn00450239_00444883(local4);
}

#endif
#if RETAIL_ROUTINE == 0x450957
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data00450957_55b718[];
struct Target00450957_004447D2 { unsigned fn00450957_004447D2(unsigned); };
struct Target00450957_00444883 { unsigned fn00450957_00444883(unsigned); };
extern "C" unsigned short global00450957_0055CAAC;
struct RetailRecord00450957 {
    unsigned fn00450957_00414493();
    void operation00450957Void();
};
void RetailRecord00450957::operation00450957Void()
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)(fn00450957_00414493());
    ((Target00450957_004447D2*)((unsigned)data00450957_55b718))->fn00450957_004447D2(local4);
    finishInlineOperation();
    if ((int)(short)(global00450957_0055CAAC) > (int)(short)(*(unsigned short*)&local4)) {
        ((Target00450957_00444883*)((unsigned)data00450957_55b718))->fn00450957_00444883(local4);
    }
}

#endif
#if RETAIL_ROUTINE == 0x45dfd3
static inline void finishInlineOperation() { return; }
struct Target0045dfd3_00451BE2 { unsigned fn0045dfd3_00451BE2(); };
struct Target0045dfd3_0041437F { unsigned fn0045dfd3_0041437F(); };
struct Target0045dfd3_00465CBF { unsigned fn0045dfd3_00465CBF(); };
struct Target0045dfd3_0047DACD { unsigned fn0045dfd3_0047DACD(); };
struct Field0045dfd3_152_unsigned { char prefix[152]; unsigned value; };
struct Field0045dfd3_192_unsigned { char prefix[192]; unsigned value; };
struct Field0045dfd3_264_unsigned { char prefix[264]; unsigned value; };
extern "C" unsigned global0045dfd3_005333F0;
extern "C" unsigned global0045dfd3_00533214;
extern "C" unsigned global0045dfd3_00533220;
extern "C" unsigned global0045dfd3_005333D0;
extern "C" unsigned char global0045dfd3_0055D718;
extern "C" unsigned global0045dfd3_00533234;
extern "C" unsigned short global0045dfd3_005537F0;
extern "C" unsigned char global0045dfd3_0055B81D;
extern "C" unsigned global0045dfd3_00533224;
extern "C" unsigned global0045dfd3_00533230;
extern "C" unsigned fn0045dfd3_0042944F(unsigned);
extern "C" void operation0045dfd3Void()
{
    unsigned local4;
    unsigned local8;
    block45dfdc: ;
    if (global0045dfd3_005333F0 == 0) {
        fn0045dfd3_0042944F(0xffffffffu);
        finishInlineOperation();
        if (((Field0045dfd3_152_unsigned*)(global0045dfd3_00533214))->value != 0) {
            finishInlineOperation();
            local4 = ((Field0045dfd3_192_unsigned*)(global0045dfd3_00533220))->value;
            ((Field0045dfd3_264_unsigned*)(local4))->value = 0;
            finishInlineOperation();
            local8 = global0045dfd3_00533214;
            ((Field0045dfd3_152_unsigned*)(local8))->value = 1;
            *(unsigned*)(local8) = 1;
            finishInlineOperation();
            global0045dfd3_005333D0 = 1;
            global0045dfd3_005333F0 = 1;
            goto block45dfdc;
        }
        finishInlineOperation();
        if (global0045dfd3_0055D718 != 0) {
            finishInlineOperation();
            if (*(unsigned char*)(global0045dfd3_00533234) != 0) {
                ++global0045dfd3_005537F0;
                global0045dfd3_005537F0 = (unsigned short)(((int)((short)(global0045dfd3_005537F0)) % (int)(10)));
                ((Target0045dfd3_00451BE2*)(global0045dfd3_00533234))->fn0045dfd3_00451BE2();
            }
        }
        finishInlineOperation();
        if (global0045dfd3_0055D718 == 0) {
            goto block45dfdc;
        }
        finishInlineOperation();
        if (global0045dfd3_0055B81D != 0) {
            if (((Target0045dfd3_0041437F*)(global0045dfd3_00533234))->fn0045dfd3_0041437F() == 0) {
                ((Target0045dfd3_00465CBF*)(global0045dfd3_00533224))->fn0045dfd3_00465CBF();
            }
        } else {
            ((Target0045dfd3_0047DACD*)(global0045dfd3_00533230))->fn0045dfd3_0047DACD();
        }
        goto block45dfdc;
    }
}

#endif
#if RETAIL_ROUTINE == 0x4dc0aa
static inline void finishInlineOperation() { return; }
struct Field004dc0aa_12_unsigned { char prefix[12]; unsigned value; };
struct Field004dc0aa_8_unsigned { char prefix[8]; unsigned value; };
struct Field004dc0aa_24_unsigned { char prefix[24]; unsigned value; };
struct Field004dc0aa_28_unsigned { char prefix[28]; unsigned value; };
struct Field004dc0aa_16_unsigned { char prefix[16]; unsigned value; };
struct Field004dc0aa_20_unsigned { char prefix[20]; unsigned value; };
struct Field004dc0aa_32_unsigned { char prefix[32]; unsigned value; };
struct Field004dc0aa_40_unsigned { char prefix[40]; unsigned value; };
struct Field004dc0aa_44_unsigned { char prefix[44]; unsigned value; };
struct Field004dc0aa_4_unsigned { char prefix[4]; unsigned value; };
struct Field004dc0aa_36_unsigned { char prefix[36]; unsigned value; };
struct RetailRecord004dc0aa {
    void operation004dc0aaVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7);
};
void RetailRecord004dc0aa::operation004dc0aaVoid(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7)
{
    if (arg1 != 0) {
        ((Field004dc0aa_12_unsigned*)(this))->value = arg1;
        ((Field004dc0aa_8_unsigned*)(this))->value = arg2;
        finishInlineOperation();
        ((Field004dc0aa_24_unsigned*)(this))->value = ((int)(((Field004dc0aa_8_unsigned*)(((Field004dc0aa_12_unsigned*)(this))->value))->value) / (int)(((Field004dc0aa_8_unsigned*)(this))->value));
        ((Field004dc0aa_28_unsigned*)(this))->value = ((Field004dc0aa_12_unsigned*)(((Field004dc0aa_12_unsigned*)(this))->value))->value;
        finishInlineOperation();
        ((Field004dc0aa_16_unsigned*)(this))->value = arg3;
        ((Field004dc0aa_20_unsigned*)(this))->value = arg4;
        ((Field004dc0aa_32_unsigned*)(this))->value = arg5;
        ((Field004dc0aa_40_unsigned*)(this))->value = arg6;
        if (((Field004dc0aa_8_unsigned*)(this))->value == 1) {
            ((Field004dc0aa_40_unsigned*)(this))->value = 0;
        }
        ((Field004dc0aa_44_unsigned*)(this))->value = arg7;
        *(unsigned*)(this) = 2;
        ((Field004dc0aa_4_unsigned*)(this))->value = 0;
        ((Field004dc0aa_36_unsigned*)(this))->value = 1;
    } else {
        ((Field004dc0aa_12_unsigned*)(this))->value = 0;
        *(unsigned*)(this) = 0;
        ((Field004dc0aa_36_unsigned*)(this))->value = 0;
    }
}

#endif