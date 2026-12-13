#pragma pack(1)
#if RETAIL_ROUTINE == 0x4311ed
static inline void finishInlineOperation() { return; }
struct Target004311ed_004CEBF4 { unsigned fn004311ed_004CEBF4(unsigned, unsigned, unsigned, unsigned); };
struct Field004311ed_4292_unsigned { char prefix[4292]; unsigned value; };
struct Field004311ed_20_unsigned { char prefix[20]; unsigned value; };
struct Field004311ed_273_unsigned { char prefix[273]; unsigned value; };
struct Field004311ed_4288_unsigned { char prefix[4288]; unsigned value; };
struct Field004311ed_16_unsigned { char prefix[16]; unsigned value; };
struct Field004311ed_269_unsigned { char prefix[269]; unsigned value; };
struct Field004311ed_4284_unsigned { char prefix[4284]; unsigned value; };
struct Field004311ed_12_unsigned { char prefix[12]; unsigned value; };
struct Field004311ed_4280_unsigned { char prefix[4280]; unsigned value; };
struct Field004311ed_8_unsigned { char prefix[8]; unsigned value; };
struct Field004311ed_212_unsigned { char prefix[212]; unsigned value; };
extern "C" unsigned global004311ed_00533214;
struct RetailRecord004311ed {
    void operation004311edVoid(unsigned arg1);
};
void RetailRecord004311ed::operation004311edVoid(unsigned arg1)
{
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    finishInlineOperation();
    ((Target004311ed_004CEBF4*)(((Field004311ed_212_unsigned*)(global004311ed_00533214))->value))->fn004311ed_004CEBF4(((((Field004311ed_269_unsigned*)(this))->value + ((Field004311ed_4280_unsigned*)(this))->value) - ((Field004311ed_8_unsigned*)(arg1))->value), (((((Field004311ed_273_unsigned*)(this))->value * 1) + ((Field004311ed_4284_unsigned*)(this))->value) - ((Field004311ed_12_unsigned*)(arg1))->value), (((Field004311ed_4288_unsigned*)(this))->value - (((Field004311ed_16_unsigned*)(arg1))->value - ((Field004311ed_269_unsigned*)(this))->value)), (((Field004311ed_4292_unsigned*)(this))->value - (((Field004311ed_20_unsigned*)(arg1))->value - ((Field004311ed_273_unsigned*)(this))->value)));
}

#endif

#if RETAIL_ROUTINE == 0x50c6f2
struct Field0050c6f2_4_unsigned { char prefix[4]; unsigned value; };
struct Field0050c6f2_8_unsigned { char prefix[8]; unsigned value; };
struct Field0050c6f2_24_unsigned { char prefix[24]; unsigned value; };
struct Field0050c6f2_20_unsigned { char prefix[20]; unsigned value; };
struct Field0050c6f2_16_unsigned { char prefix[16]; unsigned value; };
struct Field0050c6f2_40_unsigned { char prefix[40]; unsigned value; };
struct Field0050c6f2_36_unsigned { char prefix[36]; unsigned value; };
struct Field0050c6f2_32_unsigned { char prefix[32]; unsigned value; };
extern "C" void operation0050c6f2Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    *(float*)&(*(unsigned*)(arg1)) = ((((*(float*)&(((Field0050c6f2_4_unsigned*)(arg3))->value) * *(float*)&(((Field0050c6f2_4_unsigned*)(arg2))->value)) * 1) + (*(float*)&(((Field0050c6f2_8_unsigned*)(arg3))->value) * *(float*)&(((Field0050c6f2_8_unsigned*)(arg2))->value))) + (*(float*)&(*(unsigned*)(arg3)) * *(float*)&(*(unsigned*)(arg2))));
    *(float*)&(((Field0050c6f2_4_unsigned*)(arg1))->value) = (((*(float*)&(((Field0050c6f2_24_unsigned*)(arg3))->value) * *(float*)&(((Field0050c6f2_8_unsigned*)(arg2))->value)) + (*(float*)&(((Field0050c6f2_20_unsigned*)(arg3))->value) * *(float*)&(((Field0050c6f2_4_unsigned*)(arg2))->value))) + (*(float*)&(((Field0050c6f2_16_unsigned*)(arg3))->value) * *(float*)&(*(unsigned*)(arg2))));
    *(float*)&(((Field0050c6f2_8_unsigned*)(arg1))->value) = (((*(float*)&(((Field0050c6f2_40_unsigned*)(arg3))->value) * *(float*)&(((Field0050c6f2_8_unsigned*)(arg2))->value)) + (*(float*)&(((Field0050c6f2_36_unsigned*)(arg3))->value) * *(float*)&(((Field0050c6f2_4_unsigned*)(arg2))->value))) + (*(float*)&(((Field0050c6f2_32_unsigned*)(arg3))->value) * *(float*)&(*(unsigned*)(arg2))));
}

#endif

#if RETAIL_ROUTINE == 0x4a4e34
struct Field004a4e34_8_unsigned { char prefix[8]; unsigned value; };
struct Field004a4e34_12_unsigned { char prefix[12]; unsigned value; };
struct Field004a4e34_68_unsigned { char prefix[68]; unsigned value; };
struct RetailRecord004a4e34 {
    unsigned fn004a4e34_004A4E88(unsigned, unsigned);
    unsigned operation004a4e34Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004a4e34::operation004a4e34Result(unsigned arg1, unsigned arg2)
{
    if ((int)((((Field004a4e34_8_unsigned*)(arg1))->value * 1) * ((Field004a4e34_12_unsigned*)(arg1))->value) < (int)(((Field004a4e34_8_unsigned*)(this))->value * ((Field004a4e34_12_unsigned*)(this))->value)) {
        return (unsigned)(0);
    }
    return (unsigned)(fn004a4e34_004A4E88(((Field004a4e34_68_unsigned*)(arg1))->value, arg2));
}

#endif

#if RETAIL_ROUTINE == 0x434358
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data00434358_55b718[];
struct Target00434358_0044461B { unsigned fn00434358_0044461B(unsigned); };
struct Target00434358_0041B998 { unsigned fn00434358_0041B998(); };
struct Target00434358_004448BD { unsigned fn00434358_004448BD(unsigned); };
struct Field00434358_289_unsigned { char prefix[289]; unsigned value; };
struct Field00434358_4296_unsigned { char prefix[4296]; unsigned value; };
struct Field00434358_4305_unsigned { char prefix[4305]; unsigned value; };
extern "C" unsigned char global00434358_0055B8DF;
extern "C" unsigned short global00434358_0055B825;
extern "C" unsigned char global00434358_0055D719;
struct RetailRecord00434358 {
    void operation00434358Void();
};
void RetailRecord00434358::operation00434358Void()
{
    unsigned local4;
    unsigned local8;
    local4 = (((Field00434358_289_unsigned*)(this))->value + 32);
    finishInlineOperation();
    if (global00434358_0055B8DF == 1) {
        if (((Target00434358_0044461B*)((unsigned)data00434358_55b718))->fn00434358_0044461B(local4) == 0) {
            if (((Field00434358_4296_unsigned*)(this))->value != 0) {
                ((Target00434358_0041B998*)(((Field00434358_4296_unsigned*)(this))->value))->fn00434358_0041B998();
            }
            *(unsigned short*)&local8 = (unsigned short)(((Field00434358_4305_unsigned*)(this))->value);
            global00434358_0055B825 = (unsigned short)((((short)(global00434358_0055B825) * 1) + (short)(*(unsigned short*)&local8)));
            global00434358_0055D719 = 1;
            finishInlineOperation();
            ((Target00434358_004448BD*)((unsigned)data00434358_55b718))->fn00434358_004448BD(local4);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x440a1f
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data00440a1f_55b718[];
struct Target00440a1f_0044461B { unsigned fn00440a1f_0044461B(unsigned); };
struct Target00440a1f_0041B998 { unsigned fn00440a1f_0041B998(); };
struct Target00440a1f_004448BD { unsigned fn00440a1f_004448BD(unsigned); };
struct Field00440a1f_261_unsigned { char prefix[261]; unsigned value; };
struct Field00440a1f_441_unsigned { char prefix[441]; unsigned value; };
struct Field00440a1f_449_unsigned { char prefix[449]; unsigned value; };
extern "C" unsigned char global00440a1f_0055B8DF;
extern "C" unsigned short global00440a1f_0055B825;
extern "C" unsigned char global00440a1f_0055D719;
struct RetailRecord00440a1f {
    void operation00440a1fVoid();
};
void RetailRecord00440a1f::operation00440a1fVoid()
{
    unsigned local4;
    finishInlineOperation();
    if (global00440a1f_0055B8DF == 1) {
        if (((Target00440a1f_0044461B*)((unsigned)data00440a1f_55b718))->fn00440a1f_0044461B(((Field00440a1f_261_unsigned*)(this))->value) == 0) {
            if (((Field00440a1f_441_unsigned*)(this))->value != 0) {
                ((Target00440a1f_0041B998*)(((Field00440a1f_441_unsigned*)(this))->value))->fn00440a1f_0041B998();
            }
            *(unsigned short*)&local4 = (unsigned short)(((Field00440a1f_449_unsigned*)(this))->value);
            global00440a1f_0055B825 = (unsigned short)((((short)(global00440a1f_0055B825) * 1) + (short)(*(unsigned short*)&local4)));
            global00440a1f_0055D719 = 1;
            finishInlineOperation();
            ((Target00440a1f_004448BD*)((unsigned)data00440a1f_55b718))->fn00440a1f_004448BD(((Field00440a1f_261_unsigned*)(this))->value);
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x50c4e4
struct Field0050c4e4_4_unsigned { char prefix[4]; unsigned value; };
struct Field0050c4e4_8_unsigned { char prefix[8]; unsigned value; };
extern "C" double operation0050c4e4double(unsigned arg1, unsigned arg2)
{
    return ((((*(float*)&(((Field0050c4e4_4_unsigned*)(arg2))->value) * 1) * *(float*)&(((Field0050c4e4_4_unsigned*)(arg1))->value)) + ((*(float*)&(((Field0050c4e4_8_unsigned*)(arg2))->value) * 1) * *(float*)&(((Field0050c4e4_8_unsigned*)(arg1))->value))) + ((*(float*)&(*(unsigned*)(arg2)) * 1) * *(float*)&(*(unsigned*)(arg1))));
}

#endif

#if RETAIL_ROUTINE == 0x451b98
static inline void finishInlineOperation() { return; }
extern "C" unsigned short global00451b98_0055B823;
extern "C" unsigned char global00451b98_0055D719;
struct RetailRecord00451b98 {
    void operation00451b98Void();
};
void RetailRecord00451b98::operation00451b98Void()
{
    unsigned local4;
    finishInlineOperation();
    *(unsigned short*)&local4 = (unsigned short)((0 - (short)(global00451b98_0055B823)));
    global00451b98_0055B823 = (unsigned short)(((global00451b98_0055B823 * 1) + (short)(*(unsigned short*)&local4)));
    global00451b98_0055D719 = 1;
    finishInlineOperation();
}

#endif

#if RETAIL_ROUTINE == 0x50bdb8
struct Frame50bdb8 {
    unsigned local40;
    unsigned local36;
    unsigned local32;
    unsigned local28;
    unsigned char unused16[8];
    unsigned local16;
    unsigned char unused28[8];
    unsigned local4;
};
struct Field0050bdb8_44_unsigned { char prefix[44]; unsigned value; };
struct Field0050bdb8_28_unsigned { char prefix[28]; unsigned value; };
struct Field0050bdb8_2_unsignedshort { char prefix[2]; unsigned short value; };
struct Field0050bdb8_4_unsignedshort { char prefix[4]; unsigned short value; };
struct RetailRecord0050bdb8 {
    unsigned fn0050bdb8_0050AF6F(unsigned, unsigned, unsigned, unsigned);
    unsigned fn0050bdb8_0050BDB8(unsigned, unsigned);
    unsigned fn0050bdb8_0050BCC1(unsigned, unsigned);
    unsigned fn0050bdb8_0050BC2D(unsigned, unsigned);
    void operation0050bdb8Void(unsigned arg1, unsigned arg2);
};
void RetailRecord0050bdb8::operation0050bdb8Void(unsigned arg1, unsigned arg2)
{
    Frame50bdb8 frame;
    frame.local4 = ((((Field0050bdb8_44_unsigned*)(this))->value * 1) + ((arg1 << 2) * 9));
    frame.local32 = ((((short)(*(unsigned short*)(frame.local4)) << 2) * 5) + ((Field0050bdb8_28_unsigned*)(this))->value);
    frame.local40 = (unsigned)&(frame.local28);
    frame.local36 = (unsigned)&(frame.local16);
    fn0050bdb8_0050AF6F(arg2, frame.local32, (unsigned)&(frame.local40), (unsigned)&(frame.local36));
    if (frame.local40 != 0) {
        if ((int)(short)(((Field0050bdb8_2_unsignedshort*)(frame.local4))->value) > (int)0) {
            fn0050bdb8_0050BDB8((short)(((Field0050bdb8_2_unsignedshort*)(frame.local4))->value), frame.local40);
        } else {
            if ((short)(((Field0050bdb8_2_unsignedshort*)(frame.local4))->value) != 0) {
                fn0050bdb8_0050BCC1((short)(((Field0050bdb8_2_unsignedshort*)(frame.local4))->value), frame.local40);
            } else {
                ((Field0050bdb8_2_unsignedshort*)(frame.local4))->value = (unsigned short)(fn0050bdb8_0050BC2D(arg1, frame.local40));
            }
        }
    }
    if (frame.local36 != 0) {
        if ((int)(short)(((Field0050bdb8_4_unsignedshort*)(frame.local4))->value) > (int)0) {
            fn0050bdb8_0050BDB8((short)(((Field0050bdb8_4_unsignedshort*)(frame.local4))->value), frame.local36);
        } else {
            if ((short)(((Field0050bdb8_4_unsignedshort*)(frame.local4))->value) != 0) {
                fn0050bdb8_0050BCC1((short)(((Field0050bdb8_4_unsignedshort*)(frame.local4))->value), frame.local36);
            } else {
                ((Field0050bdb8_4_unsignedshort*)(frame.local4))->value = (unsigned short)(fn0050bdb8_0050BC2D(arg1, frame.local36));
            }
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x45f966
struct Target0045f966_0045F804 { unsigned fn0045f966_0045F804(double, double, double); };
struct Field0045f966_8_unsigned { char prefix[8]; unsigned value; };
struct Field0045f966_16_unsigned { char prefix[16]; unsigned value; };
struct RetailRecord0045f966 {
    unsigned operation0045f966Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7);
};
unsigned RetailRecord0045f966::operation0045f966Result(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned arg6, unsigned arg7)
{
    ((Target0045f966_0045F804*)(arg1))->fn0045f966_0045F804((double)(((*(double*)&(((Field0045f966_8_unsigned*)(this))->value) * *(double*)&(arg6)) - (*(double*)&(((Field0045f966_16_unsigned*)(this))->value) * *(double*)&(arg4)))), (double)(((*(double*)&(((Field0045f966_16_unsigned*)(this))->value) * *(double*)&(arg2)) - (*(double*)&(*(unsigned*)(this)) * *(double*)&(arg6)))), (double)((((*(double*)&(arg4) * 1) * *(double*)&(*(unsigned*)(this))) - (*(double*)&(((Field0045f966_8_unsigned*)(this))->value) * *(double*)&(arg2)))));
    return (unsigned)(arg1);
}

#endif
