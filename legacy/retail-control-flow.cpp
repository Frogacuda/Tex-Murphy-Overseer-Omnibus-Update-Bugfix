#pragma pack(1)
#if RETAIL_ROUTINE == 0x409205
struct Target00409205_004EB914 { unsigned fn00409205_004EB914(); };
extern "C" unsigned global00409205_0052E20C;
extern "C" unsigned global00409205_0052E210;
extern "C" unsigned global00409205_005333A8;
extern "C" unsigned fn00409205_0041522A();
extern "C" unsigned fn00409205_00415125();
extern "C" void operation00409205Void()
{
    if ((int)global00409205_0052E20C > (int)0) {
        if (--global00409205_0052E20C == 0) {
            if (global00409205_0052E210 != 0) {
                fn00409205_0041522A();
                fn00409205_00415125();
            }
            if (global00409205_005333A8 != 0) {
                ((Target00409205_004EB914*)(global00409205_005333A8))->fn00409205_004EB914();
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4b2aef
struct Field004b2aef_148_unsigned { char prefix[148]; unsigned value; };
struct Indexed004b2aef_2_unsignedchar { char prefix[2]; unsigned char value[1]; };
struct Indexed004b2aef_1_unsignedchar { char prefix[1]; unsigned char value[1]; };
struct Indexed004b2aef_3_unsignedchar { char prefix[3]; unsigned char value[1]; };
extern "C" unsigned fn004b2aef_00424296(unsigned);
struct RetailRecord004b2aef {
    void operation004b2aefVoid(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord004b2aef::operation004b2aefVoid(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    if (((Field004b2aef_148_unsigned*)(this))->value == 0) {
        ((Field004b2aef_148_unsigned*)(this))->value = fn004b2aef_00424296(1024);
    }
    local4 = arg2;
    for (; (int)(arg3 + arg2) > (int)local4; ++local4) {
        *(unsigned char*)((((Field004b2aef_148_unsigned*)(this))->value) + (local4) * 4 + 2) = (unsigned char)((*(unsigned char*)((local4 * 3) + (arg1) * 1) * 4 + 0));
        *(unsigned char*)((((Field004b2aef_148_unsigned*)(this))->value) + (local4) * 4 + 1) = (unsigned char)((((Indexed004b2aef_1_unsignedchar*)((local4 * 3)))->value[arg1] * 4 + 0));
        *(unsigned char*)(((Field004b2aef_148_unsigned*)(this))->value + (local4) * 4) = (unsigned char)((((Indexed004b2aef_2_unsignedchar*)((local4 * 3)))->value[arg1] * 4 + 0));
        *(unsigned char*)((((Field004b2aef_148_unsigned*)(this))->value) + (local4) * 4 + 3) = 0;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4b375f
struct Field004b375f_148_unsigned { char prefix[148]; unsigned value; };
struct Indexed004b375f_2_unsignedchar { char prefix[2]; unsigned char value[1]; };
struct Indexed004b375f_1_unsignedchar { char prefix[1]; unsigned char value[1]; };
extern "C" unsigned fn004b375f_00424296(unsigned);
struct RetailRecord004b375f {
    void operation004b375fVoid(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord004b375f::operation004b375fVoid(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    if (((Field004b375f_148_unsigned*)(this))->value == 0) {
        ((Field004b375f_148_unsigned*)(this))->value = fn004b375f_00424296(1024);
    }
    local4 = arg2;
    for (; (int)(arg3 + arg2) > (int)local4; ++local4) {
        *(unsigned char*)((((Field004b375f_148_unsigned*)(this))->value) + (local4) * 4 + 2) = (unsigned char)((*(unsigned char*)((local4 * 3) + (arg1) * 1) * 4 + 0));
        *(unsigned char*)((((Field004b375f_148_unsigned*)(this))->value) + (local4) * 4 + 1) = (unsigned char)((((Indexed004b375f_1_unsignedchar*)((local4 * 3)))->value[arg1] * 4 + 0));
        *(unsigned char*)(((Field004b375f_148_unsigned*)(this))->value + (local4) * 4) = (unsigned char)((((Indexed004b375f_2_unsignedchar*)((local4 * 3)))->value[arg1] * 4 + 0));
    }
}

#endif

#if RETAIL_ROUTINE == 0x457330
static inline void finishInlineOperation() { return; }
struct Frame457330 {
    unsigned local164;
    unsigned char unused4[76];
    unsigned local84;
    unsigned char unused84[76];
    unsigned local4;
};
extern "C" char* __cdecl strcpy(char*,const char*);
#pragma intrinsic(strcpy)
struct Target00457330_004987BB { unsigned fn00457330_004987BB(unsigned, unsigned); };
struct Target00457330_00458254 { unsigned fn00457330_00458254(unsigned); };
struct Target00457330_004583B6 { unsigned fn00457330_004583B6(unsigned, unsigned); };
struct Target00457330_0045857D { unsigned fn00457330_0045857D(); };
extern "C" unsigned global00457330_00533210;
extern "C" unsigned fn00457330_0045780C(unsigned, unsigned);
extern "C" unsigned operation00457330Result(unsigned arg1, unsigned arg2)
{
    Frame457330 frame;
    if ((int)arg1 > (int)97) {
        frame.local4 = ((Target00457330_004987BB*)(global00457330_00533210))->fn00457330_004987BB(arg1, 0);
        strcpy((char*)((unsigned)&(frame.local84)), (const char*)(arg1));
    } else {
        *(unsigned char*)&frame.local164 = 0;
        finishInlineOperation();
        if (((Target00457330_00458254*)((unsigned)&(frame.local164)))->fn00457330_00458254(arg1) != 0) {
            ((Target00457330_004583B6*)((unsigned)&(frame.local164)))->fn00457330_004583B6(arg1, arg2);
            frame.local4 = ((Target00457330_0045857D*)((unsigned)&(frame.local164)))->fn00457330_0045857D();
            strcpy((char*)((unsigned)&(frame.local84)), (const char*)((unsigned)&(frame.local164)));
            finishInlineOperation();
        } else {
            return (unsigned)(0);
        }
    }
    fn00457330_0045780C(frame.local4, (unsigned)&(frame.local84));
    return (unsigned)(frame.local4);
}

#endif

#if RETAIL_ROUTINE == 0x45741e
static inline void finishInlineOperation() { return; }
struct Frame45741e {
    unsigned local80;
    unsigned char tail[76];
};
extern "C" char* __cdecl strcpy(char*,const char*);
#pragma intrinsic(strcpy)
struct Target0045741e_00458254 { unsigned fn0045741e_00458254(unsigned); };
struct Target0045741e_004583B6 { unsigned fn0045741e_004583B6(unsigned, unsigned); };
extern "C" unsigned operation0045741eResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame45741e frame;
    *(unsigned char*)&frame.local80 = 0;
    finishInlineOperation();
    *(unsigned char*)(arg3) = 0;
    if ((int)arg1 <= (int)97) {
        if (((Target0045741e_00458254*)((unsigned)&(frame.local80)))->fn0045741e_00458254(arg1) != 0) {
            ((Target0045741e_004583B6*)((unsigned)&(frame.local80)))->fn0045741e_004583B6(arg1, arg2);
            strcpy((char*)(arg3), (const char*)((unsigned)&(frame.local80)));
            finishInlineOperation();
            return (unsigned)(1);
        }
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x45780c
static inline void finishInlineOperation() { return; }
struct Frame45780c {
    unsigned local160;
    unsigned char unused4[76];
    unsigned local80;
    unsigned char tail[76];
};
extern "C" char* __cdecl strcpy(char*,const char*);
#pragma intrinsic(strcpy)
struct Target0045780c_004D3628 { unsigned fn0045780c_004D3628(unsigned); };
struct Target0045780c_004BAA41 { unsigned fn0045780c_004BAA41(unsigned, unsigned, unsigned); };
struct Field0045780c_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global0045780c_0053321C;
extern "C" unsigned global0045780c_00533214;
extern "C" unsigned fn0045780c_0050E460(unsigned, unsigned, unsigned);
extern "C" void operation0045780cVoid(unsigned arg1, unsigned arg2)
{
    Frame45780c frame;
    if (arg1 == 0) {
        strcpy((char*)((unsigned)&(frame.local80)), (const char*)(((Target0045780c_004D3628*)(global0045780c_0053321C))->fn0045780c_004D3628(37)));
        fn0045780c_0050E460((unsigned)&(frame.local160), (unsigned)&(frame.local80), arg2);
        finishInlineOperation();
        ((Target0045780c_004BAA41*)(((Field0045780c_4_unsigned*)(global0045780c_00533214))->value))->fn0045780c_004BAA41((unsigned)&(frame.local160), ((Target0045780c_004D3628*)(global0045780c_0053321C))->fn0045780c_004D3628(36), 2);
    }
}

#endif

#if RETAIL_ROUTINE == 0x4645a2
static inline void finishInlineOperation() { return; }
struct Frame4645a2 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004645a2_289_unsigned { char prefix[289]; unsigned value; };
struct Field004645a2_28_unsigned { char prefix[28]; unsigned value; };
struct Field004645a2_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned global004645a2_00533214;
struct RetailRecord004645a2 {
    unsigned fn004645a2_00464600(unsigned, unsigned, unsigned, unsigned);
    void operation004645a2Void();
};
void RetailRecord004645a2::operation004645a2Void()
{
    Frame4645a2 frame;
    ++((Field004645a2_289_unsigned*)(this))->value;
    do {
        --((Field004645a2_289_unsigned*)(this))->value;
        fn004645a2_00464600((unsigned)&(frame.local8), (unsigned)&(frame.local12), (unsigned)&(frame.local4), (unsigned)&(frame.local16));
        finishInlineOperation();
        finishInlineOperation();
    } while ((int)((Field004645a2_8_unsigned*)(((Field004645a2_28_unsigned*)(global004645a2_00533214))->value))->value < (int)frame.local4);
}

#endif
