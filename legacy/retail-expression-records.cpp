#pragma pack(1)
#if RETAIL_ROUTINE == 0x40e5e3
static inline void finishInlineOperation() { return; }
struct Frame40e5e3 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0040e5e3_55c713[];
extern "C" unsigned char data0040e5e3_52f170[];
extern "C" unsigned char data0040e5e3_55c313[];
extern "C" unsigned char global0040e5e3_0055D719;
extern "C" unsigned fn0040e5e3_0040E6E2(unsigned);
struct RetailRecord0040e5e3 {
    void operation0040e5e3Void();
};
void RetailRecord0040e5e3::operation0040e5e3Void()
{
    Frame40e5e3 frame;
    frame.local12 = 0;
    for (; frame.local12 < 81; ++frame.local12) {
        finishInlineOperation();
        if (((unsigned char*)data0040e5e3_55c713)[frame.local12] == 1) {
            frame.local4 = ((unsigned*)data0040e5e3_52f170)[frame.local12];
            if (frame.local4 != 0) {
                frame.local16 = 0;
                *(unsigned char*)&frame.local8 = 0;
                for (; (((unsigned*)(frame.local4))[frame.local16] != 0xffffffffu) && (*(unsigned char*)&frame.local8 == 0); ++frame.local16) {
                        finishInlineOperation();
                        if (((unsigned char)(((unsigned char*)data0040e5e3_55c313)[((unsigned*)(frame.local4))[frame.local16]]) & 1) == 0) {
                            *(unsigned char*)&frame.local8 = 1;
                        }

                }
                if (*(unsigned char*)&frame.local8 == 0) {
                    if (((unsigned char*)data0040e5e3_55c713)[frame.local12] != 2) {
                        ((unsigned char*)data0040e5e3_55c713)[frame.local12] = 2;
                    }
                    global0040e5e3_0055D719 = 1;
                    finishInlineOperation();
                    fn0040e5e3_0040E6E2(frame.local12);
                }
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4578d1
extern "C" unsigned operation004578d1Result(unsigned arg1)
{
    unsigned local4;
    unsigned local8;
    local4 = 0;
    local8 = 0;
    for (; (*(unsigned char*)&arg1 != 0) && (local4 == 0); ++local8) {
            if (((unsigned char)(*(unsigned char*)&arg1) & 1) != 0) {
                local4 = 1;
            }
            *(unsigned char*)&arg1 = (unsigned char)(((int)*(unsigned char*)&arg1 >> 1));

    }
    return (unsigned)(local8);
}

#endif

#if RETAIL_ROUTINE == 0x48b440
struct Frame48b440 {
        unsigned local256;
    unsigned char tail[252];
};
extern "C" unsigned char data0048b440_534ea8[];
struct RetailRecord0048b440 {
    unsigned fn0048b440_0048BADE(unsigned, unsigned, unsigned);
    unsigned operation0048b440Result();
};
unsigned RetailRecord0048b440::operation0048b440Result()
{
    Frame48b440 frame;
    if (fn0048b440_0048BADE((unsigned)data0048b440_534ea8, (unsigned)&(frame.local256), 1) == 0) {
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x43e824
static inline void finishInlineOperation() { return; }
struct Field0043e824_265_unsigned { char prefix[265]; unsigned value; };
struct Field0043e824_269_unsigned { char prefix[269]; unsigned value; };
struct Field0043e824_449_unsigned { char prefix[449]; unsigned value; };
struct Field0043e824_453_unsigned { char prefix[453]; unsigned value; };
extern "C" unsigned char global0043e824_0055B779;
extern "C" unsigned char global0043e824_0055B8DF;
struct RetailRecord0043e824 {
    unsigned fn0043e824_004BC080(unsigned);
    void operation0043e824Void(unsigned arg1);
};
void RetailRecord0043e824::operation0043e824Void(unsigned arg1)
{
    finishInlineOperation();
    if (global0043e824_0055B779 == 1) {
        return;
    }
    if (*(unsigned char*)(1 * ((Field0043e824_265_unsigned*)(this))->value + (((Field0043e824_269_unsigned*)(this))->value)) == arg1) {
        ++((Field0043e824_265_unsigned*)(this))->value;
    } else {
        if (*(unsigned char*)(((Field0043e824_269_unsigned*)(this))->value) == arg1) {
            ((Field0043e824_265_unsigned*)(this))->value = 1;
        } else {
            ((Field0043e824_265_unsigned*)(this))->value = 0;
        }
    }
    if (*(unsigned char*)(1 * ((Field0043e824_265_unsigned*)(this))->value + (((Field0043e824_269_unsigned*)(this))->value)) == 0) {
        global0043e824_0055B8DF = 3;
        finishInlineOperation();
        ((Field0043e824_449_unsigned*)(this))->value = 0;
        ((Field0043e824_453_unsigned*)(this))->value = 0;
        finishInlineOperation();
        finishInlineOperation();
        fn0043e824_004BC080(0);
    }
}

#endif

#if RETAIL_ROUTINE == 0x471909
static inline void finishInlineOperation() { return; }
extern "C" unsigned __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct Target00471909_004ADEEC { unsigned fn00471909_004ADEEC(unsigned); };
struct Field00471909_236_unsigned { char prefix[236]; unsigned value; };
struct Field00471909_9_unsignedchar { char prefix[9]; unsigned char value; };
struct RetailRecord00471909 {
    unsigned operation00471909Result(unsigned arg1);
};
unsigned RetailRecord00471909::operation00471909Result(unsigned arg1)
{
    unsigned local4;
    finishInlineOperation();
    local4 = ((unsigned)((((Field00471909_9_unsignedchar*)(*(unsigned*)(((Field00471909_236_unsigned*)(this))->value)))->value)) / (unsigned)((3)));
    return (unsigned)((((Target00471909_004ADEEC*)(((Field00471909_236_unsigned*)(this))->value))->fn00471909_004ADEEC(arg1) - (strlen((const char*)(arg1)) * local4)));
}

#endif

#if RETAIL_ROUTINE == 0x48cc6f
static inline void finishInlineOperation() { return; }
struct Field0048cc6f_507_unsigned { char prefix[507]; unsigned value; };
struct Field0048cc6f_511_unsigned { char prefix[511]; unsigned value; };
extern "C" unsigned char global0048cc6f_0055B779;
extern "C" unsigned char global0048cc6f_0055B8DF;
struct RetailRecord0048cc6f {
    unsigned fn0048cc6f_004BC080(unsigned);
    void operation0048cc6fVoid(unsigned arg1);
};
void RetailRecord0048cc6f::operation0048cc6fVoid(unsigned arg1)
{
    finishInlineOperation();
    if (global0048cc6f_0055B779 == 1) {
        return;
    }
    if (*(unsigned char*)(1 * ((Field0048cc6f_507_unsigned*)(this))->value + (((Field0048cc6f_511_unsigned*)(this))->value)) == arg1) {
        ++((Field0048cc6f_507_unsigned*)(this))->value;
    } else {
        if (*(unsigned char*)(((Field0048cc6f_511_unsigned*)(this))->value) == arg1) {
            ((Field0048cc6f_507_unsigned*)(this))->value = 1;
        } else {
            ((Field0048cc6f_507_unsigned*)(this))->value = 0;
        }
    }
    if (*(unsigned char*)(1 * ((Field0048cc6f_507_unsigned*)(this))->value + (((Field0048cc6f_511_unsigned*)(this))->value)) == 0) {
        global0048cc6f_0055B8DF = 3;
        finishInlineOperation();
        finishInlineOperation();
        finishInlineOperation();
        fn0048cc6f_004BC080(0);
    }
}

#endif

#if RETAIL_ROUTINE == 0x44d3c5
static inline void finishInlineOperation() { return; }
struct Frame44d3c5 {
        unsigned local152;
    unsigned char unused8[48];
    unsigned local100;
    unsigned char tail[96];
};
struct Target0044d3c5_0041E729 { unsigned fn0044d3c5_0041E729(unsigned); };
struct Target0044d3c5_0047A05C { unsigned fn0044d3c5_0047A05C(); };
struct Target0044d3c5_004D35AA { unsigned fn0044d3c5_004D35AA(unsigned, unsigned, unsigned); };
struct Target0044d3c5_004BAA41 { unsigned fn0044d3c5_004BAA41(unsigned, unsigned, unsigned); };
struct Field0044d3c5_188_unsigned { char prefix[188]; unsigned value; };
struct Field0044d3c5_4_unsigned { char prefix[4]; unsigned value; };
struct Field0044d3c5_20_unsigned { char prefix[20]; unsigned value; };
struct Field0044d3c5_16_unsigned { char prefix[16]; unsigned value; };
extern "C" unsigned global0044d3c5_00533220;
extern "C" unsigned global0044d3c5_0053321C;
extern "C" unsigned global0044d3c5_00533214;
struct RetailRecord0044d3c5 {
    void operation0044d3c5Void();
};
void RetailRecord0044d3c5::operation0044d3c5Void()
{
    Frame44d3c5 frame;
    ((Target0044d3c5_0041E729*)(global0044d3c5_00533220))->fn0044d3c5_0041E729(1);
    ((Target0044d3c5_0047A05C*)(((Field0044d3c5_188_unsigned*)(global0044d3c5_00533220))->value))->fn0044d3c5_0047A05C();
    ((Target0044d3c5_004D35AA*)(global0044d3c5_0053321C))->fn0044d3c5_004D35AA(10, (unsigned)&(frame.local100), 100);
    ((Target0044d3c5_004D35AA*)(global0044d3c5_0053321C))->fn0044d3c5_004D35AA(9, (unsigned)&(frame.local152), 50);
    finishInlineOperation();
    if (((Target0044d3c5_004BAA41*)(((Field0044d3c5_4_unsigned*)(global0044d3c5_00533214))->value))->fn0044d3c5_004BAA41((unsigned)&(frame.local100), (unsigned)&(frame.local152), 4) == 6) {
        ((Field0044d3c5_20_unsigned*)(this))->value = (*(unsigned short*)(((Field0044d3c5_20_unsigned*)(this))->value) + ((Field0044d3c5_16_unsigned*)(this))->value);
        finishInlineOperation();
    } else {
        ((Field0044d3c5_20_unsigned*)(this))->value += 2;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x41f509
static inline void finishInlineOperation() { return; }
struct Frame41f509 {
        unsigned local272;
    unsigned local268;
    unsigned local264;
    unsigned local260;
    unsigned local256;
    unsigned char tail[252];
};
extern "C" unsigned char data0041f509_52ff4c[];
extern "C" unsigned char data0041f509_52ff50[];
extern "C" unsigned char data0041f509_52fe48[];
struct Target0041f509_0042131F { unsigned fn0041f509_0042131F(unsigned, unsigned); };
struct Target0041f509_004DE766 { unsigned fn0041f509_004DE766(unsigned, unsigned); };
struct Target0041f509_004DF062 { unsigned fn0041f509_004DF062(unsigned, unsigned); };
struct Target0041f509_004DEEB4 { unsigned fn0041f509_004DEEB4(unsigned); };
struct Target0041f509_004DE5FD { unsigned fn0041f509_004DE5FD(unsigned); };
struct Target0041f509_004DE6B8 { unsigned fn0041f509_004DE6B8(unsigned); };
struct Target0041f509_004C976F { unsigned fn0041f509_004C976F(unsigned, unsigned); };
struct Target0041f509_004DF23E { unsigned fn0041f509_004DF23E(); };
struct Dispatch0041f509Slot43Args0 {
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
struct Field0041f509_257_unsigned { char prefix[257]; unsigned value; };
struct Field0041f509_261_unsigned { char prefix[261]; unsigned value; };
struct Field0041f509_15_unsigned { char prefix[15]; unsigned value; };
extern "C" unsigned global0041f509_00533218;
extern "C" unsigned char global0041f509_0052FE48;
extern "C" unsigned fn0041f509_0050EEE0(unsigned, unsigned);
struct RetailRecord0041f509 {
    unsigned fn0041f509_004BE535(unsigned);
    void operation0041f509Void();
};
void RetailRecord0041f509::operation0041f509Void()
{
    Frame41f509 frame;
    ((Field0041f509_257_unsigned*)(this))->value = fn0041f509_004BE535(2051);
    ((Field0041f509_261_unsigned*)(this))->value = fn0041f509_004BE535(2052);
    frame.local264 = ((Field0041f509_15_unsigned*)(global0041f509_00533218))->value;
    finishInlineOperation();
    frame.local268 = 500;
    for (; (int)frame.local268 < (int)frame.local264; ++frame.local268) {
        if (((Target0041f509_0042131F*)(global0041f509_00533218))->fn0041f509_0042131F(frame.local268, (unsigned)&(frame.local256)) != 0) {
            frame.local260 = fn0041f509_0050EEE0((unsigned)&(frame.local256), (unsigned)data0041f509_52ff4c);
            block41f5c8: ;
            if (frame.local260 != 0) {
                ((Target0041f509_004DF062*)(((Field0041f509_261_unsigned*)(this))->value))->fn0041f509_004DF062(((Target0041f509_004DE766*)(((Field0041f509_261_unsigned*)(this))->value))->fn0041f509_004DE766(frame.local260, 0), frame.local268);
                frame.local260 = fn0041f509_0050EEE0(0, (unsigned)data0041f509_52ff50);
                goto block41f5c8;
            }
        }
    }
    if (global0041f509_0052FE48 != 0) {
        frame.local272 = ((Target0041f509_004DEEB4*)(((Field0041f509_261_unsigned*)(this))->value))->fn0041f509_004DEEB4((unsigned)data0041f509_52fe48);
        if ((int)frame.local272 > (int)0xffffffffu) {
            ((Target0041f509_004DE5FD*)(((Field0041f509_261_unsigned*)(this))->value))->fn0041f509_004DE5FD(frame.local272);
            ((Target0041f509_004DE6B8*)(((Field0041f509_261_unsigned*)(this))->value))->fn0041f509_004DE6B8(frame.local272);
            ((Target0041f509_004C976F*)(((Field0041f509_257_unsigned*)(this))->value))->fn0041f509_004C976F((unsigned)data0041f509_52fe48, 1);
        }
    } else {
        if (((Target0041f509_004DF23E*)(((Field0041f509_261_unsigned*)(this))->value))->fn0041f509_004DF23E() != 0) {
            ((Target0041f509_004DE5FD*)(((Field0041f509_261_unsigned*)(this))->value))->fn0041f509_004DE5FD(0);
        }
    }
    ((Dispatch0041f509Slot43Args0*)(((Field0041f509_261_unsigned*)(this))->value))->invoke();
    ((Dispatch0041f509Slot43Args0*)(((Field0041f509_257_unsigned*)(this))->value))->invoke();
}

#endif
