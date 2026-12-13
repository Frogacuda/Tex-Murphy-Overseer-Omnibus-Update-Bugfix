#pragma pack(1)
#if RETAIL_ROUTINE == 0x454185
static inline void endInline(){ return; }
struct Target00454185_004C13A0 { unsigned fn00454185_004C13A0(unsigned); };
struct Allocation179At00454185 { char storage[179]; Allocation179At00454185(); ~Allocation179At00454185(); };
struct Target00454185_00498C5D { unsigned fn00454185_00498C5D(unsigned); };
struct Target00454185_0046D4E4 { unsigned fn00454185_0046D4E4(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); };
struct Target00454185_0046D9D6 { unsigned fn00454185_0046D9D6(unsigned); };
struct Target00454185_004C1D0B { unsigned fn00454185_004C1D0B(unsigned, unsigned, unsigned); };
struct Target00454185_004C0A6E { unsigned fn00454185_004C0A6E(); };
struct Target00454185_004C1C81 { unsigned fn00454185_004C1C81(unsigned, unsigned); };
struct Target00454185_004C1717 { unsigned fn00454185_004C1717(); };
struct Target00454185_0046D3BF { unsigned fn00454185_0046D3BF(); };
struct Field00454185_3301_unsigned { char prefix[3301]; unsigned value; };
struct Field00454185_3305_unsigned { char prefix[3305]; unsigned value; };
struct Field00454185_24_unsigned { char prefix[24]; unsigned value; };
struct Field00454185_20_unsigned { char prefix[20]; unsigned value; };
struct Field00454185_3309_unsignedchar { char prefix[3309]; unsigned char value; };
struct Field00454185_132_unsigned { char prefix[132]; unsigned value; };
extern "C" unsigned global00454185_00533214;
extern "C" unsigned global00454185_00533210;
extern "C" unsigned global00454185_00558DC4;
extern "C" unsigned global00454185_00558DC8;
extern "C" unsigned global00454185_00558DC0;
extern "C" unsigned fn00454185_00457330(unsigned, unsigned);
extern "C" unsigned fn00454185_0045741E(unsigned, unsigned, unsigned);
extern "C" unsigned fn00454185_00401730(unsigned);
extern "C" unsigned fn00454185_0041F08B(unsigned, unsigned);
extern "C" unsigned fn00454185_004242BB(unsigned);
struct RetailRecord00454185 {
    unsigned fn00454185_00452124(unsigned);
    unsigned fn00454185_0045231B(unsigned);
    void operation00454185Void();
};
void RetailRecord00454185::operation00454185Void()
{
    struct { unsigned surface; char path[80]; unsigned archive; } frame;
    frame.surface = ((Target00454185_004C13A0*)(global00454185_00533214))->fn00454185_004C13A0(0);
    fn00454185_00452124(frame.surface);
    ((Field00454185_3301_unsigned*)(this))->value = (unsigned)(new Allocation179At00454185());
    frame.archive = fn00454185_00457330(66, 99);
    if (frame.archive == 0) {
        ((Field00454185_3305_unsigned*)(this))->value = 100000;
        fn00454185_0045231B(1);
        return;
    }
    ((Target00454185_00498C5D*)(global00454185_00533210))->fn00454185_00498C5D(frame.archive);
    fn00454185_0045741E(66, 99, (unsigned)&(frame.path));
    endInline();
    endInline();
    endInline();
    endInline();
    endInline();
    endInline();
    endInline();
    if (((Target00454185_0046D4E4*)(((Field00454185_3301_unsigned*)(this))->value))->fn00454185_0046D4E4((unsigned)&(frame.path), 0, frame.surface, ((((Field00454185_20_unsigned*)(this))->value + ((int)((fn00454185_00401730((global00454185_00558DC8 - global00454185_00558DC0)) - 389)) / 2)) + global00454185_00558DC0), (((Field00454185_24_unsigned*)(this))->value + global00454185_00558DC4), 256, 0) != 0) {
        ((Target00454185_0046D9D6*)(((Field00454185_3301_unsigned*)(this))->value))->fn00454185_0046D9D6(1);
        ((Target00454185_004C1D0B*)(global00454185_00533214))->fn00454185_004C1D0B((unsigned)this, 1, 52);
        ((Field00454185_3309_unsignedchar*)(this))->value = 0;
        block454312: ;
        if (((Field00454185_132_unsigned*)(this))->value == 0) {
            if (((Field00454185_3309_unsignedchar*)(this))->value == 0) {
                ((Target00454185_004C0A6E*)(global00454185_00533214))->fn00454185_004C0A6E();
                goto block454312;
            }
        }
        ((Target00454185_004C1C81*)(global00454185_00533214))->fn00454185_004C1C81((unsigned)this, 1);
    }
    if (((Field00454185_132_unsigned*)(this))->value == 0) {
        fn00454185_0041F08B(2000, 0);
    }
    ((Target00454185_004C1717*)(global00454185_00533214))->fn00454185_004C1717();
    delete (Allocation179At00454185*)(((Field00454185_3301_unsigned*)(this))->value);
    if (((Field00454185_132_unsigned*)(this))->value == 0) {
        fn00454185_0045231B(1);
        ((Field00454185_3305_unsigned*)(this))->value = 10;
    }
}

#endif
