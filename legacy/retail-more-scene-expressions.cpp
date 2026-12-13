#pragma pack(1)
#if RETAIL_ROUTINE == 0x46281c
static inline void finishInlineOperation() { return; }
struct Frame46281c {
    int local12;
    int local8;
    int local4;
};
extern "C" unsigned char data0046281c_55b718[];
struct Field0046281c_770_unsigned { char prefix[770]; unsigned value; };
struct Field0046281c_4_unsignedshort { char prefix[4]; unsigned short value; };
struct Field0046281c_2_unsignedshort { char prefix[2]; unsigned short value; };
struct Field0046281c_6_unsignedshort { char prefix[6]; unsigned short value; };
struct RetailRecord0046281c {
    unsigned operation0046281cResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord0046281c::operation0046281cResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Frame46281c frame;
    frame.local4 = (((unsigned)this) + 122);
    frame.local12 = 0;
    for (; (int)((Field0046281c_770_unsigned*)(((unsigned)this)))->value > (int)frame.local12; ++frame.local12) {
        if ((int)(short)(*(unsigned short*)(frame.local4)) <= (int)arg1) {
            if ((int)(short)(((Field0046281c_4_unsignedshort*)(frame.local4))->value) >= (int)arg1) {
                if ((int)(short)(((Field0046281c_2_unsignedshort*)(frame.local4))->value) <= (int)arg2) {
                    if ((int)(short)(((Field0046281c_6_unsignedshort*)(frame.local4))->value) >= (int)arg2) {
                        break;
                    }
                }
            }
        }
        frame.local4 += 8;
    }
    if ((int)((Field0046281c_770_unsigned*)(((unsigned)this)))->value > (int)frame.local12) {
        finishInlineOperation();
        frame.local8 = ((unsigned)data0046281c_55b718 + 1895);
        *(unsigned*)(arg3) = ((short)(((Field0046281c_2_unsignedshort*)(frame.local8))->value) + frame.local12);
        if ((int)(short)(*(unsigned short*)(frame.local8)) <= (int)*(unsigned*)(arg3)) {
            return (unsigned)(0xffffffffu);
        }
        frame.local4 = ((unsigned)&(*(unsigned*)((frame.local12 * 2) + ((short)(((Field0046281c_2_unsignedshort*)(frame.local8))->value)) * 2)) + (frame.local8 + 10));
        return (unsigned)((short)(*(unsigned short*)(frame.local4)));
    }
    return (unsigned)(0xffffffffu);
}

#endif

#if RETAIL_ROUTINE == 0x4b19fc
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct Field004b19fc_112_unsigned { char prefix[112]; unsigned value; };
struct Field004b19fc_148_unsigned { char prefix[148]; unsigned value; };
struct Field004b19fc_64_unsigned { char prefix[64]; unsigned value; };
struct Indexed004b19fc_1_unsignedchar { char prefix[1]; unsigned char value[1]; };
struct Indexed004b19fc_2_unsignedchar { char prefix[2]; unsigned char value[1]; };
struct Indexed004b19fc_128_unsignedchar { char prefix[128]; unsigned char value[1]; };
struct Indexed004b19fc_129_unsignedchar { char prefix[129]; unsigned char value[1]; };
struct Indexed004b19fc_130_unsignedchar { char prefix[130]; unsigned char value[1]; };
struct Field004b19fc_992_unsignedchar { char prefix[992]; unsigned char value; };
struct Field004b19fc_993_unsignedchar { char prefix[993]; unsigned char value; };
struct Field004b19fc_994_unsignedchar { char prefix[994]; unsigned char value; };
struct Field004b19fc_996_unsignedchar { char prefix[996]; unsigned char value; };
struct Field004b19fc_997_unsignedchar { char prefix[997]; unsigned char value; };
struct Field004b19fc_998_unsignedchar { char prefix[998]; unsigned char value; };
struct Field004b19fc_1000_unsignedchar { char prefix[1000]; unsigned char value; };
struct Field004b19fc_1001_unsignedchar { char prefix[1001]; unsigned char value; };
struct Field004b19fc_1002_unsignedchar { char prefix[1002]; unsigned char value; };
struct Field004b19fc_1004_unsignedchar { char prefix[1004]; unsigned char value; };
struct Field004b19fc_1005_unsignedchar { char prefix[1005]; unsigned char value; };
struct Field004b19fc_1006_unsignedchar { char prefix[1006]; unsigned char value; };
struct Field004b19fc_1008_unsignedchar { char prefix[1008]; unsigned char value; };
struct Field004b19fc_1009_unsignedchar { char prefix[1009]; unsigned char value; };
struct Field004b19fc_1010_unsignedchar { char prefix[1010]; unsigned char value; };
struct Field004b19fc_1012_unsignedchar { char prefix[1012]; unsigned char value; };
struct Field004b19fc_1013_unsignedchar { char prefix[1013]; unsigned char value; };
struct Field004b19fc_1014_unsignedchar { char prefix[1014]; unsigned char value; };
struct Field004b19fc_1016_unsignedchar { char prefix[1016]; unsigned char value; };
struct Field004b19fc_1017_unsignedchar { char prefix[1017]; unsigned char value; };
struct Field004b19fc_1018_unsignedchar { char prefix[1018]; unsigned char value; };
struct Field004b19fc_1020_unsignedchar { char prefix[1020]; unsigned char value; };
struct Field004b19fc_1021_unsignedchar { char prefix[1021]; unsigned char value; };
struct Field004b19fc_1022_unsignedchar { char prefix[1022]; unsigned char value; };
extern "C" unsigned fn004b19fc_00424296(unsigned);
struct RetailRecord004b19fc {
    void operation004b19fcVoid();
};
void RetailRecord004b19fc::operation004b19fcVoid()
{
    unsigned local4;
    ((Field004b19fc_112_unsigned*)(this))->value = 18;
    if (((Field004b19fc_148_unsigned*)(this))->value == 0) {
        ((Field004b19fc_148_unsigned*)(this))->value = fn004b19fc_00424296(1024);
        memset((void*)(((Field004b19fc_148_unsigned*)(this))->value), 0, 1024);
        ((Field004b19fc_64_unsigned*)(this))->value &= 0xfffffffbu;
    }
    local4 = 0;
    for (; (int)local4 < (int)32; ++local4) {
        *(unsigned char*)(((Field004b19fc_148_unsigned*)(this))->value + (local4) * 4) = (unsigned char)((local4 * 2));
        *(unsigned char*)((((Field004b19fc_148_unsigned*)(this))->value) + (local4) * 4 + 1) = (unsigned char)((local4 * 2));
        *(unsigned char*)((((Field004b19fc_148_unsigned*)(this))->value) + (local4) * 4 + 2) = (unsigned char)((local4 * 2));
    }
    local4 = 0;
    for (; (int)local4 < (int)216; ++local4) {
        *(unsigned char*)((((Field004b19fc_148_unsigned*)(this))->value) + (local4) * 4 + 128) = (unsigned char)((((((int)(local4) / (int)(36)) * 3) << 2) + 2));
        *(unsigned char*)((((Field004b19fc_148_unsigned*)(this))->value) + (local4) * 4 + 129) = (unsigned char)((((((int)(local4) / (int)(6)) * 3) << 2) + 2));
        *(unsigned char*)((((Field004b19fc_148_unsigned*)(this))->value) + (local4) * 4 + 130) = (unsigned char)((((((int)(local4) % (int)(6)) * 3) << 2) + 2));
    }
    ((Field004b19fc_992_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 1;
    ((Field004b19fc_993_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 1;
    ((Field004b19fc_994_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 1;
    ((Field004b19fc_996_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_997_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_998_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1000_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1001_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1002_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1004_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1005_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1006_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1008_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1009_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1010_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1012_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1013_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1014_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1016_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1017_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1018_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 0;
    ((Field004b19fc_1020_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1021_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
    ((Field004b19fc_1022_unsignedchar*)(((Field004b19fc_148_unsigned*)(this))->value))->value = 63;
}

#endif

#if RETAIL_ROUTINE == 0x4970ca
static inline void finishInlineOperation() { return; }
struct Frame4970ca {
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004970ca_8_unsigned { char prefix[8]; unsigned value; };
struct Field004970ca_12_unsigned { char prefix[12]; unsigned value; };
struct Field004970ca_24_unsigned { char prefix[24]; unsigned value; };
struct Field004970ca_28_unsigned { char prefix[28]; unsigned value; };
struct Field004970ca_32_unsignedchar { char prefix[32]; unsigned char value; };
struct RetailRecord004970ca {
    void operation004970caVoid(unsigned arg1);
};
void RetailRecord004970ca::operation004970caVoid(unsigned arg1)
{
    Frame4970ca frame;
    frame.local8 = ((Field004970ca_8_unsigned*)(arg1))->value;
    finishInlineOperation();
    frame.local12 = ((Field004970ca_12_unsigned*)(arg1))->value;
    finishInlineOperation();
    frame.local4 = 0;
    if (((int)frame.local4 * 1) < (int)frame.local8) {
        frame.local16 = ((int)((frame.local8 - frame.local4)) / (int)(18));
        frame.local20 = ((int)((frame.local8 - frame.local4)) % (int)(18));
        frame.local8 = (((frame.local16 * 2) * 9) + frame.local4);
        if ((int)frame.local20 >= (int)9) {
            frame.local8 += 18;
        }
    }
    frame.local4 = 17;
    if (((int)frame.local4 * 1) < (int)frame.local12) {
        frame.local16 = ((int)((frame.local12 - frame.local4)) / (int)(18));
        frame.local20 = ((int)((frame.local12 - frame.local4)) % (int)(18));
        frame.local12 = (((frame.local16 * 2) * 9) + frame.local4);
        if ((int)frame.local20 >= (int)9) {
            frame.local12 += 18;
        }
    }
    ((Field004970ca_24_unsigned*)(arg1))->value = frame.local8;
    ((Field004970ca_28_unsigned*)(arg1))->value = frame.local12;
    ((Field004970ca_32_unsignedchar*)(arg1))->value = 0;
}

#endif
