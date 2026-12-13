#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e7f88
struct Field004e7f88_4_unsigned { char prefix[4]; unsigned value; };
struct Field004e7f88_7718_unsigned { char prefix[7718]; unsigned value; };
struct Field004e7f88_7698_unsigned { char prefix[7698]; unsigned value; };
struct Field004e7f88_7710_unsigned { char prefix[7710]; unsigned value; };
struct Field004e7f88_7702_unsigned { char prefix[7702]; unsigned value; };
struct RetailRecord004e7f88 {
    void operation004e7f88Void();
};
void RetailRecord004e7f88::operation004e7f88Void()
{
    unsigned local4;
    unsigned local8;
    *(unsigned short*)&local4 = (unsigned short)(*(unsigned short*)(((Field004e7f88_4_unsigned*)(this))->value));
    ((Field004e7f88_4_unsigned*)(this))->value += 2;
    *(unsigned short*)&local4 = (unsigned short)((((((unsigned short)local4) >> 8) & 255) + (((unsigned short)local4) << 8)));
    if ((local4 & 65535) != 4) {
        ((Field004e7f88_7718_unsigned*)(this))->value = 10;
        return;
    }
    *(unsigned short*)&local8 = (unsigned short)(*(unsigned short*)(((Field004e7f88_4_unsigned*)(this))->value));
    ((Field004e7f88_4_unsigned*)(this))->value += 2;
    *(unsigned short*)&local8 = (unsigned short)((((((unsigned short)local8) >> 8) & 255) + (((unsigned short)local8) << 8)));
    ((Field004e7f88_7698_unsigned*)(this))->value = (local8 & 65535);
    ((Field004e7f88_7710_unsigned*)(this))->value = (local8 & 65535);
    ((Field004e7f88_7702_unsigned*)(this))->value = 208;
}

#endif

#if RETAIL_ROUTINE == 0x4fe150
struct Field004fe150_3180_unsigned { char prefix[3180]; unsigned value; };
struct Field004fe150_132_unsigned { char prefix[132]; unsigned value; };
struct RetailRecord004fe150 {
    unsigned operation004fe150Result();
};
unsigned RetailRecord004fe150::operation004fe150Result()
{
    if (((Field004fe150_3180_unsigned*)(this))->value != 0) {

        return (unsigned)(((Field004fe150_132_unsigned*)(((Field004fe150_3180_unsigned*)(this))->value))->value);
    } else {
    return (unsigned)(0);
    }
}

#endif

#if RETAIL_ROUTINE == 0x40fb0a
struct Buffer40fb0a_200 { unsigned value; unsigned char remaining[196]; };
struct Target0040fb0a_004D3628 { unsigned fn0040fb0a_004D3628(unsigned); };
struct Field0040fb0a_549_unsigned { char prefix[549]; unsigned value; };
struct Field0040fb0a_265_unsigned { char prefix[265]; unsigned value; };
extern "C" unsigned global0040fb0a_0053321C;
extern "C" unsigned fn0040fb0a_004B0D78(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
struct RetailRecord0040fb0a {
    unsigned char operation0040fb0aunsignedchar(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned char RetailRecord0040fb0a::operation0040fb0aunsignedchar(unsigned arg1, unsigned arg2, unsigned arg3)
{
    Buffer40fb0a_200 local200;
    unsigned local208;
    unsigned local204;
    --arg2;
    local204 = ((Target0040fb0a_004D3628*)(global0040fb0a_0053321C))->fn0040fb0a_004D3628((((unsigned*)(((Field0040fb0a_549_unsigned*)(this))->value))[arg1] + 13000));
    do {
        local204 = fn0040fb0a_004B0D78(local204, arg3, 0, (unsigned)&(local200.value), (unsigned)&(local208), ((Field0040fb0a_265_unsigned*)(this))->value, 1);
        ++arg2;
    } while (*(unsigned char*)(local204) != 0);
    if ((int)arg2 >= (int)12) {

        return (unsigned)(0);
    } else {
    return (unsigned)(1);
    }
}

#endif
