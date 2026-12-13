#pragma pack(1)
#if RETAIL_ROUTINE == 0x4ed3bd
struct Target004ed3bd_005076C3 { unsigned fn004ed3bd_005076C3(); };
struct Field004ed3bd_2336_unsigned { char prefix[2336]; unsigned value; };
struct Field004ed3bd_2340_unsigned { char prefix[2340]; unsigned value; };
struct Field004ed3bd_4_unsignedshort { char prefix[4]; unsigned short value; };
struct Field004ed3bd_2344_unsigned { char prefix[2344]; unsigned value; };
struct Field004ed3bd_2_unsignedshort { char prefix[2]; unsigned short value; };
struct Field004ed3bd_2364_unsigned { char prefix[2364]; unsigned value; };
struct Field004ed3bd_12_unsignedshort { char prefix[12]; unsigned short value; };
struct Field004ed3bd_2348_unsigned { char prefix[2348]; unsigned value; };
struct Field004ed3bd_8_unsignedshort { char prefix[8]; unsigned short value; };
struct Field004ed3bd_2352_unsigned { char prefix[2352]; unsigned value; };
struct Field004ed3bd_10_unsignedshort { char prefix[10]; unsigned short value; };
struct Field004ed3bd_2360_unsigned { char prefix[2360]; unsigned value; };
struct Field004ed3bd_14_unsigned { char prefix[14]; unsigned value; };
struct Field004ed3bd_2356_unsigned { char prefix[2356]; unsigned value; };
struct Field004ed3bd_18_unsigned { char prefix[18]; unsigned value; };
struct Field004ed3bd_280_unsigned { char prefix[280]; unsigned value; };
struct Field004ed3bd_168_unsigned { char prefix[168]; unsigned value; };
struct Field004ed3bd_26_unsignedshort { char prefix[26]; unsigned short value; };
extern "C" unsigned global004ed3bd_00524198;
extern "C" unsigned global004ed3bd_0052419C;
struct RetailRecord004ed3bd {
    unsigned operation004ed3bdResult(unsigned arg1);
};
unsigned RetailRecord004ed3bd::operation004ed3bdResult(unsigned arg1)
{
    if (arg1 == 0) {
        return (unsigned)(0x80070057u);
    }
    *(unsigned short*)(arg1) = (unsigned short)(((int)((*(float*)&(((Field004ed3bd_2336_unsigned*)(this))->value) * *(float*)&(global004ed3bd_00524198)))));
    ((Field004ed3bd_4_unsignedshort*)(arg1))->value = (unsigned short)(((int)((*(float*)&(((Field004ed3bd_2340_unsigned*)(this))->value) * *(float*)&(global004ed3bd_00524198)))));
    ((Field004ed3bd_2_unsignedshort*)(arg1))->value = (unsigned short)(((int)((*(float*)&(((Field004ed3bd_2344_unsigned*)(this))->value) * *(float*)&(global004ed3bd_00524198)))));
    ((Field004ed3bd_12_unsignedshort*)(arg1))->value = (unsigned short)(((int)((*(float*)&(((Field004ed3bd_2364_unsigned*)(this))->value) * *(float*)&(global004ed3bd_00524198)))));
    ((Field004ed3bd_8_unsignedshort*)(arg1))->value = (unsigned short)(((int)(*(float*)&(((Field004ed3bd_2348_unsigned*)(this))->value))));
    ((Field004ed3bd_10_unsignedshort*)(arg1))->value = (unsigned short)(((int)(*(float*)&(((Field004ed3bd_2352_unsigned*)(this))->value))));
    ((Field004ed3bd_14_unsigned*)(arg1))->value = ((int)((*(float*)&(((Field004ed3bd_2360_unsigned*)(this))->value) * *(float*)&(global004ed3bd_0052419C))));
    ((Field004ed3bd_18_unsigned*)(arg1))->value = ((int)((*(float*)&(((Field004ed3bd_2356_unsigned*)(this))->value) * *(float*)&(global004ed3bd_0052419C))));
    if (((Field004ed3bd_168_unsigned*)(((Field004ed3bd_280_unsigned*)(this))->value))->value != 0) {
        ((Field004ed3bd_26_unsignedshort*)(arg1))->value = (unsigned short)(((Target004ed3bd_005076C3*)(((Field004ed3bd_168_unsigned*)(((Field004ed3bd_280_unsigned*)(this))->value))->value))->fn004ed3bd_005076C3());
    } else {
        ((Field004ed3bd_26_unsignedshort*)(arg1))->value = 0;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4ed208
static inline void finishInlineOperation() { return; }
struct Frame4ed208 {
    float local12;
    float local8;
    float local4;
};
struct Field004ed208_280_unsigned { char prefix[280]; unsigned value; };
struct Field004ed208_60_unsigned { char prefix[60]; unsigned value; };
struct Field004ed208_4_unsignedshort { char prefix[4]; unsigned short value; };
struct Field004ed208_2_unsignedshort { char prefix[2]; unsigned short value; };
extern "C" unsigned global004ed208_00524198;
struct RetailRecord004ed208 {
    unsigned fn004ed208_004F1AEE(unsigned, unsigned);
    unsigned operation004ed208Result(unsigned arg1, unsigned arg2);
};
unsigned RetailRecord004ed208::operation004ed208Result(unsigned arg1, unsigned arg2)
{
    Frame4ed208 frame;
    finishInlineOperation();
    if (arg2 == 0) {
        return (unsigned)(0x80070057u);
    }
    if ((int)((Field004ed208_60_unsigned*)(((Field004ed208_280_unsigned*)(this))->value))->value <= (int)arg1) {
        fn004ed208_004F1AEE(arg1, (unsigned)&(frame.local12));
        *(unsigned short*)(arg2) = (unsigned short)(((int)((frame.local12 * *(float*)&(global004ed208_00524198)))));
        ((Field004ed208_4_unsignedshort*)(arg2))->value = (unsigned short)(((int)((frame.local8 * *(float*)&(global004ed208_00524198)))));
        ((Field004ed208_2_unsignedshort*)(arg2))->value = (unsigned short)(((int)((frame.local4 * *(float*)&(global004ed208_00524198)))));
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x5045d9
struct Frame5045d9 {
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field005045d9_16_unsigned { char prefix[16]; unsigned value; };
struct Field005045d9_24_unsigned { char prefix[24]; unsigned value; };
struct Field005045d9_12_unsigned { char prefix[12]; unsigned value; };
struct Field005045d9_28_unsigned { char prefix[28]; unsigned value; };
struct RetailRecord005045d9 {
    void operation005045d9Void(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4);
};
void RetailRecord005045d9::operation005045d9Void(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4)
{
    Frame5045d9 frame;
    frame.local4 = ((int)(*(float*)&(((Field005045d9_16_unsigned*)(this))->value)));
    frame.local12 = (((int)(*(float*)&(((Field005045d9_24_unsigned*)(this))->value))) - ((int)(frame.local4) / 2));
    frame.local8 = ((int)((*(float*)&(((Field005045d9_12_unsigned*)(this))->value) * *(float*)&(((Field005045d9_16_unsigned*)(this))->value))));
    frame.local16 = (((int)(*(float*)&(((Field005045d9_28_unsigned*)(this))->value))) - ((int)(frame.local8) / 2));
    *(unsigned*)(arg1) = frame.local12;
    *(unsigned*)(arg2) = frame.local16;
    *(unsigned*)(arg3) = frame.local4;
    *(unsigned*)(arg4) = frame.local8;
}

#endif
