#pragma pack(1)
#if RETAIL_ROUTINE == 0x50a3b0
struct Frame50a3b0 {
    unsigned local64;
    unsigned local60;
    unsigned local56;
    unsigned local52;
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
static inline void finishInlineOperation() { return; }
extern "C" unsigned char data0050a3b0_555e0c[];
struct Field0050a3b0_108_unsigned { char prefix[108]; unsigned value; };
struct Field0050a3b0_4_unsigned { char prefix[4]; unsigned value; };
struct Field0050a3b0_8_unsigned { char prefix[8]; unsigned value; };
struct Field0050a3b0_12_unsigned { char prefix[12]; unsigned value; };
struct Field0050a3b0_16_unsigned { char prefix[16]; unsigned value; };
struct Field0050a3b0_20_unsigned { char prefix[20]; unsigned value; };
struct Field0050a3b0_24_unsigned { char prefix[24]; unsigned value; };
struct Field0050a3b0_28_unsigned { char prefix[28]; unsigned value; };
struct Field0050a3b0_32_unsigned { char prefix[32]; unsigned value; };
struct Field0050a3b0_36_unsigned { char prefix[36]; unsigned value; };
struct Field0050a3b0_40_unsigned { char prefix[40]; unsigned value; };
struct Field0050a3b0_44_unsigned { char prefix[44]; unsigned value; };
struct Field0050a3b0_56_unsigned { char prefix[56]; unsigned value; };
struct Field0050a3b0_68_unsigned { char prefix[68]; unsigned value; };
struct Field0050a3b0_92_unsigned { char prefix[92]; unsigned value; };
struct Field0050a3b0_104_unsigned { char prefix[104]; unsigned value; };
extern "C" unsigned fn0050a3b0_0050F340(unsigned, unsigned);
extern "C" unsigned fn0050a3b0_00510F30(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn0050a3b0_00424296(unsigned);
extern "C" unsigned fn0050a3b0_0050F0C0(unsigned);
struct RetailRecord0050a3b0 {
    RetailRecord0050a3b0(unsigned arg1);
};
RetailRecord0050a3b0::RetailRecord0050a3b0(unsigned arg1)
{
    Frame50a3b0 frame;
    finishInlineOperation();
    ((Field0050a3b0_108_unsigned*)(this))->value = 0;
    frame.local64 = fn0050a3b0_0050F340(arg1, (unsigned)data0050a3b0_555e0c);
    fn0050a3b0_00510F30((unsigned)&(frame.local60), 56, 1, frame.local64);
    ((Field0050a3b0_108_unsigned*)(this))->value = fn0050a3b0_00424296((frame.local56 - 56));
    fn0050a3b0_00510F30(((Field0050a3b0_108_unsigned*)(this))->value, (frame.local56 - 56), 1, frame.local64);
    fn0050a3b0_0050F0C0(frame.local64);
    frame.local4 = (((Field0050a3b0_108_unsigned*)(this))->value - 56);
    *(unsigned*)(this) = ((frame.local48) / (12));
    ((Field0050a3b0_4_unsigned*)(this))->value = (frame.local52 + frame.local4);
    ((Field0050a3b0_8_unsigned*)(this))->value = (frame.local40 >> 1);
    ((Field0050a3b0_12_unsigned*)(this))->value = (frame.local44 + frame.local4);
    ((Field0050a3b0_16_unsigned*)(this))->value = (frame.local32 >> 3);
    ((Field0050a3b0_20_unsigned*)(this))->value = (frame.local36 + frame.local4);
    ((Field0050a3b0_24_unsigned*)(this))->value = ((frame.local24) / (20));
    ((Field0050a3b0_28_unsigned*)(this))->value = (frame.local28 + frame.local4);
    ((Field0050a3b0_32_unsigned*)(this))->value = ((frame.local16) / (12));
    ((Field0050a3b0_36_unsigned*)(this))->value = (frame.local20 + frame.local4);
    ((Field0050a3b0_40_unsigned*)(this))->value = ((frame.local8) / (36));
    ((Field0050a3b0_44_unsigned*)(this))->value = (frame.local12 + frame.local4);
    ((Field0050a3b0_56_unsigned*)(this))->value = 0;
    ((Field0050a3b0_68_unsigned*)(this))->value = 0;
    ((Field0050a3b0_92_unsigned*)(this))->value = 0;
    ((Field0050a3b0_104_unsigned*)(this))->value = 0;
}

#endif
