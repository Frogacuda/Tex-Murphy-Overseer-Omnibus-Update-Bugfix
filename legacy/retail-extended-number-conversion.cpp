#pragma pack(1)
#if RETAIL_ROUTINE == 0x519e00
extern "C"
{
    int addLimb(unsigned, unsigned, unsigned *);
    void add96(unsigned *p, unsigned *q)
    {
        if (addLimb(p[0], q[0], p) && addLimb(p[1], 1, p + 1))
            ++p[2];
        if (addLimb(p[1], q[1], p + 1))
            ++p[2];
        addLimb(p[2], q[2], p + 2);
    }
}
#endif

#if RETAIL_ROUTINE == 0x5172f0
extern "C"
{
    union DoubleWords {
        double value;
        unsigned w[2];
        unsigned short s[4];
    };
    int specialType(DoubleWords x)
    {
        if (x.w[1] == 0x7ff00000 && x.w[0] == 0)
            return 1;
        if (x.w[1] == 0xfff00000 && x.w[0] == 0)
            return 2;
        unsigned short top = x.s[3] & 0x7ff8;
        if (top == 0x7ff8)
            return 3;
        if (top == 0x7ff0 && (x.w[1] & 0x7ffff || x.w[0]))
            return 4;
        return 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x513020
extern "C"
{
    typedef int(__stdcall *FeatureTest)(unsigned);
    __declspec(dllimport) void *__stdcall GetModuleHandleA(const char *);
    __declspec(dllimport) FeatureTest __stdcall GetProcAddress(void *, const char *);
    extern char kernelModule[], featureName[];
    int testPentiumFdiv();
    int probeProcessorFeature()
    {
        void *module = GetModuleHandleA(kernelModule);
        if (module)
        {
            FeatureTest f = GetProcAddress(module, featureName);
            if (f)
                return f(0);
        }
        return testPentiumFdiv();
    }
}
#endif

#if RETAIL_ROUTINE == 0x511e80
extern "C"
{
    struct Offset
    {
        int m, b, i;
    };
    char *adjustVirtualBase(char *object, Offset *off)
    {
        char *result = object + off->m;
        if (off->b >= 0)
        {
            result += *(int *)(*(char **)(object + off->b) + off->i);
            result += off->b;
        }
        return result;
    }
}
#endif

#if RETAIL_ROUTINE == 0x5181a0
extern "C"
{
    int isZeroMantissaTail(unsigned *words, int bit)
    {
        int i = bit / 32;
        unsigned mask = ~(0xffffffffu << (31 - bit % 32));
        if (words[i] & mask)
            return 0;
        ++i;
        for (; i < 3; ++i)
            if (words[i])
                return 0;
        return 1;
    }
}
#endif

#if RETAIL_ROUTINE == 0x518210
extern "C"
{
    int addLimb(unsigned, unsigned, unsigned *);
    void incrementMantissa(unsigned *words, int bit)
    {
        int i = bit / 32;
        unsigned mask = 1u << (31 - bit % 32);
        int carry = addLimb(words[i], mask, &words[i]);
        for (--i; i >= 0 && carry; --i)
            carry = addLimb(words[i], 1, words + i);
    }
}
#endif
