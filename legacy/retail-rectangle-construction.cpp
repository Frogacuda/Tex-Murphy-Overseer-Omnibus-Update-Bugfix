#pragma pack(1)
#if RETAIL_ROUTINE == 0x449820
static inline void finishInlineOperation() { return; }
struct Rect00449820 { unsigned left, top, right, bottom; Rect00449820() { left = top = right = bottom = 0; } };
struct Base00449820 {
    virtual ~Base00449820();
    Base00449820(unsigned);
};
extern "C" unsigned char data00449820_532120[];
extern "C" unsigned char data00449820_532130[];
struct Field00449820_4619_unsigned { char prefix[4619]; unsigned value; };
struct Field00449820_4618_unsignedchar { char prefix[4618]; unsigned char value; };
struct Field00449820_4623_unsigned { char prefix[4623]; unsigned value; };
struct Field00449820_4627_unsigned { char prefix[4627]; unsigned value; };
struct Field00449820_8_unsigned { char prefix[8]; unsigned value; };
struct Field00449820_4631_unsigned { char prefix[4631]; unsigned value; };
struct Field00449820_12_unsigned { char prefix[12]; unsigned value; };
struct Field00449820_4635_unsigned { char prefix[4635]; unsigned value; };
extern "C" unsigned fn00449820_0047EBE0(unsigned, unsigned);
struct RetailRecord00449820 : Base00449820 {
    char gap4623[4619];
    Rect00449820 bounds4623;

    virtual ~RetailRecord00449820();
    RetailRecord00449820();
};
RetailRecord00449820::RetailRecord00449820() : Base00449820(1)
{
    unsigned local4;
    unsigned local8;
    ((Field00449820_4619_unsigned*)(this))->value = 0;
    if (((Field00449820_4618_unsignedchar*)(this))->value != 0) {
        return;
    }
    ((Field00449820_4619_unsigned*)(this))->value = fn00449820_0047EBE0((unsigned)data00449820_532130, (unsigned)data00449820_532120);
    ((Field00449820_4623_unsigned*)(this))->value = 0;
    finishInlineOperation();
    ((Field00449820_4627_unsigned*)(this))->value = 0;
    finishInlineOperation();
    finishInlineOperation();
    local4 = (((Field00449820_8_unsigned*)(((Field00449820_4619_unsigned*)(this))->value))->value - 1);
    ((Field00449820_4631_unsigned*)(this))->value = local4;
    finishInlineOperation();
    finishInlineOperation();
    local8 = (((int)(((Field00449820_12_unsigned*)(((Field00449820_4619_unsigned*)(this))->value))->value) / 2) - 1);
    ((Field00449820_4635_unsigned*)(this))->value = local8;
    finishInlineOperation();
}

#endif
