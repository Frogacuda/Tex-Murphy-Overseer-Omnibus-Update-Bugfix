#pragma pack(1)
#if RETAIL_ROUTINE == 0x48ab00
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data0048ab00_534e60[];
extern "C" unsigned char data0048ab00_534e6c[];
struct Target0048ab00_004987BB { unsigned fn0048ab00_004987BB(unsigned, unsigned); };
struct Field0048ab00_28_unsigned { char prefix[28]; unsigned value; };
struct Field0048ab00_8_unsigned { char prefix[8]; unsigned value; };
extern "C" unsigned global0048ab00_00559004;
extern "C" unsigned global0048ab00_00533214;
extern "C" unsigned global0048ab00_00533210;
extern "C" void operation0048ab00Void()
{
    if (global0048ab00_00559004 == 0) {
        finishInlineOperation();
        finishInlineOperation();
        if (((Field0048ab00_8_unsigned*)(((Field0048ab00_28_unsigned*)(global0048ab00_00533214))->value))->value == 640) {
            global0048ab00_00559004 = ((Target0048ab00_004987BB*)(global0048ab00_00533210))->fn0048ab00_004987BB((unsigned)data0048ab00_534e60, 0);
        } else {
            global0048ab00_00559004 = ((Target0048ab00_004987BB*)(global0048ab00_00533210))->fn0048ab00_004987BB((unsigned)data0048ab00_534e6c, 0);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x4669fd
static inline void finishInlineOperation() { return; }
struct Frame4669fd {
        unsigned local216;
    unsigned local212;
    unsigned local208;
    unsigned local204;
    unsigned char unused20[96];
    unsigned local104;
    unsigned local100;
    unsigned char tail[96];
};
extern "C" unsigned char data004669fd_533244[];
extern "C" __declspec(dllimport) unsigned __stdcall import004669fd_DeleteFileA(unsigned);
extern "C" unsigned char data004669fd_534168[];
struct Target004669fd_004BE535 { unsigned fn004669fd_004BE535(unsigned); };
struct Dispatch004669fdSlot51Args0 {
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
struct Target004669fd_004D35AA { unsigned fn004669fd_004D35AA(unsigned, unsigned, unsigned); };
struct Target004669fd_004BAA41 { unsigned fn004669fd_004BAA41(unsigned, unsigned, unsigned); };
struct Target004669fd_004DE5C2 { unsigned fn004669fd_004DE5C2(); };
struct Target004669fd_004DEFBF { unsigned fn004669fd_004DEFBF(unsigned); };
struct Dispatch004669fdSlot45Args0 {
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
struct Field004669fd_4_unsigned { char prefix[4]; unsigned value; };
extern "C" unsigned global004669fd_0053321C;
extern "C" unsigned global004669fd_00533214;
extern "C" unsigned fn004669fd_0050E460(unsigned, unsigned, unsigned);
extern "C" unsigned fn004669fd_0050FF70(unsigned);
struct RetailRecord004669fd {
    unsigned fn004669fd_00466B98(unsigned);
    void operation004669fdVoid();
};
void RetailRecord004669fd::operation004669fdVoid()
{
    Frame4669fd frame;
    frame.local216 = ((Target004669fd_004BE535*)(*(unsigned*)(this)))->fn004669fd_004BE535(2032);
    frame.local208 = ((Dispatch004669fdSlot51Args0*)(frame.local216))->invoke();
    if (frame.local208 == 0) {
        finishInlineOperation();
        ((Target004669fd_004BAA41*)(((Field004669fd_4_unsigned*)(global004669fd_00533214))->value))->fn004669fd_004BAA41(((Target004669fd_004D35AA*)(global004669fd_0053321C))->fn004669fd_004D35AA(22, (unsigned)&(frame.local100), 100), ((Target004669fd_004D35AA*)(global004669fd_0053321C))->fn004669fd_004D35AA(15, (unsigned)&(frame.local204), 100), 2);
        return;
    }
    frame.local104 = ((Target004669fd_004BE535*)(*(unsigned*)(this)))->fn004669fd_004BE535(2002);
    frame.local212 = ((Target004669fd_004DE5C2*)(frame.local104))->fn004669fd_004DE5C2();
    if (frame.local212 != 0xffffffffu) {
        ((Target004669fd_004D35AA*)(global004669fd_0053321C))->fn004669fd_004D35AA(80, (unsigned)&(frame.local204), 100);
        fn004669fd_0050E460((unsigned)&(frame.local100), (unsigned)&(frame.local204), frame.local208);
        ((Target004669fd_004D35AA*)(global004669fd_0053321C))->fn004669fd_004D35AA(82, (unsigned)&(frame.local204), 100);
        finishInlineOperation();
        if (((Target004669fd_004BAA41*)(((Field004669fd_4_unsigned*)(global004669fd_00533214))->value))->fn004669fd_004BAA41((unsigned)&(frame.local100), (unsigned)&(frame.local204), 4) != 6) {
            return;
        }
        if (fn004669fd_0050FF70((unsigned)data004669fd_533244) == 0) {
            import004669fd_DeleteFileA(frame.local208);
            ((Target004669fd_004DEFBF*)(frame.local104))->fn004669fd_004DEFBF(frame.local212);
            ((Dispatch004669fdSlot45Args0*)(frame.local104))->invoke();
            fn004669fd_00466B98(0);
            fn004669fd_0050FF70((unsigned)data004669fd_534168);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x5037c5
static inline void finishInlineOperation() { return; }
struct Frame5037c5 {
        unsigned local256;
    unsigned char unused8[60];
    unsigned local192;
    unsigned char unused72[44];
    unsigned local144;
    unsigned local140;
    unsigned local136;
    unsigned char unused128[4];
    unsigned local128;
    unsigned char unused136[44];
    unsigned local80;
    unsigned local76;
    unsigned local72;
    unsigned char unused192[4];
    unsigned local64;
    unsigned char tail[60];
};
extern "C" double fabs(double);
#pragma intrinsic(fabs)
struct Target005037c5_00507B40 { unsigned fn005037c5_00507B40(); };
struct Target005037c5_0050852A { unsigned fn005037c5_0050852A(unsigned); };
struct Block005037c5Size64 { unsigned char bytes[64]; };
struct Field005037c5_144_unsigned { char prefix[144]; unsigned value; };
struct Field005037c5_148_unsigned { char prefix[148]; unsigned value; };
struct Field005037c5_152_unsigned { char prefix[152]; unsigned value; };
extern "C" unsigned global005037c5_00524318;
extern "C" unsigned fn005037c5_005080DE(unsigned, unsigned, unsigned);
extern "C" unsigned fn005037c5_0050C51A(unsigned);
struct RetailRecord005037c5 {
    unsigned fn005037c5_00503CD1();
    void operation005037c5Void(unsigned arg1);
};
void RetailRecord005037c5::operation005037c5Void(unsigned arg1)
{
    Frame5037c5 frame;
    finishInlineOperation();
    finishInlineOperation();
    if (fabs(*(float*)&(arg1)) < *(float*)&(global005037c5_00524318)) {
        return;
    }
    ((Target005037c5_00507B40*)((unsigned)&(frame.local64)))->fn005037c5_00507B40();
    finishInlineOperation();
    ((Target005037c5_00507B40*)((unsigned)&(frame.local128)))->fn005037c5_00507B40();
    finishInlineOperation();
    ((Target005037c5_00507B40*)((unsigned)&(frame.local192)))->fn005037c5_00507B40();
    finishInlineOperation();
    ((Target005037c5_0050852A*)((unsigned)&(frame.local64)))->fn005037c5_0050852A(arg1);
    *(Block005037c5Size64*)((unsigned)&(frame.local128)) = *(Block005037c5Size64*)(((unsigned)this + 96));
    frame.local80 = 0;
    frame.local76 = 0;
    frame.local72 = 0;
    *(Block005037c5Size64*)((unsigned)&(frame.local192)) = *(Block005037c5Size64*)(fn005037c5_005080DE((unsigned)&(frame.local256), (unsigned)&(frame.local64), (unsigned)&(frame.local128)));
    frame.local144 = ((Field005037c5_144_unsigned*)(this))->value;
    frame.local140 = ((Field005037c5_148_unsigned*)(this))->value;
    frame.local136 = ((Field005037c5_152_unsigned*)(this))->value;
    *(Block005037c5Size64*)(((unsigned)this + 96)) = *(Block005037c5Size64*)((unsigned)&(frame.local192));
    fn005037c5_0050C51A(((unsigned)this + 96));
    fn005037c5_00503CD1();
}

#endif

#if RETAIL_ROUTINE == 0x503646
static inline void finishInlineOperation() { return; }
struct Frame503646 {
        unsigned local320;
    unsigned char unused8[60];
    unsigned local256;
    unsigned char unused72[60];
    unsigned local192;
    unsigned char unused136[44];
    unsigned local144;
    unsigned local140;
    unsigned local136;
    unsigned char unused192[4];
    unsigned local128;
    unsigned char unused200[44];
    unsigned local80;
    unsigned local76;
    unsigned local72;
    unsigned char unused256[4];
    unsigned local64;
    unsigned char tail[60];
};
extern "C" double fabs(double);
#pragma intrinsic(fabs)
struct Target00503646_00507B40 { unsigned fn00503646_00507B40(); };
struct Target00503646_005085A2 { unsigned fn00503646_005085A2(float); };
struct Block00503646Size64 { unsigned char bytes[64]; };
struct Field00503646_144_unsigned { char prefix[144]; unsigned value; };
struct Field00503646_148_unsigned { char prefix[148]; unsigned value; };
struct Field00503646_152_unsigned { char prefix[152]; unsigned value; };
extern "C" unsigned global00503646_00524318;
extern "C" unsigned fn00503646_005080DE(unsigned, unsigned, unsigned);
extern "C" unsigned fn00503646_0050C51A(unsigned);
struct RetailRecord00503646 {
    unsigned fn00503646_00503CD1();
    void operation00503646Void(unsigned arg1);
};
void RetailRecord00503646::operation00503646Void(unsigned arg1)
{
    Frame503646 frame;
    finishInlineOperation();
    finishInlineOperation();
    if (fabs(*(float*)&(arg1)) < *(float*)&(global00503646_00524318)) {
        return;
    }
    ((Target00503646_00507B40*)((unsigned)&(frame.local64)))->fn00503646_00507B40();
    finishInlineOperation();
    ((Target00503646_00507B40*)((unsigned)&(frame.local128)))->fn00503646_00507B40();
    finishInlineOperation();
    ((Target00503646_00507B40*)((unsigned)&(frame.local192)))->fn00503646_00507B40();
    finishInlineOperation();
    ((Target00503646_005085A2*)((unsigned)&(frame.local64)))->fn00503646_005085A2((float)(-(*(float*)&(arg1))));
    *(Block00503646Size64*)((unsigned)&(frame.local128)) = *(Block00503646Size64*)(((unsigned)this + 96));
    frame.local80 = 0;
    frame.local76 = 0;
    frame.local72 = 0;
    *(Block00503646Size64*)((unsigned)&(frame.local192)) = *(Block00503646Size64*)(fn00503646_005080DE((unsigned)&(frame.local256), (unsigned)&(frame.local128), (unsigned)&(frame.local64)));
    frame.local144 = ((Field00503646_144_unsigned*)(this))->value;
    frame.local140 = ((Field00503646_148_unsigned*)(this))->value;
    frame.local136 = ((Field00503646_152_unsigned*)(this))->value;
    *(Block00503646Size64*)(((unsigned)this + 96)) = *(Block00503646Size64*)((unsigned)&(frame.local192));
    fn00503646_0050C51A(((unsigned)this + 96));
    *(Block00503646Size64*)(((unsigned)this + 160)) = *(Block00503646Size64*)(fn00503646_005080DE((unsigned)&(frame.local320), (unsigned)&(frame.local64), ((unsigned)this + 160)));
    fn00503646_0050C51A(((unsigned)this + 160));
    fn00503646_00503CD1();
}

#endif
