#pragma pack(1)
#if RETAIL_ROUTINE == 0x518050
extern "C"
{

    unsigned abstractControl(unsigned short word)
    {
        unsigned result = 0;
        if (word & 1)
            result |= 16;
        if (word & 4)
            result |= 8;
        if (word & 8)
            result |= 4;
        if (word & 16)
            result |= 2;
        if (word & 32)
            result |= 1;
        if (word & 2)
            result |= 524288;
        switch (word & 3072)
        {
        case 1024:
            result |= 256;
            break;
        case 2048:
            result |= 512;
            break;
        case 3072:
            result |= 768;
            break;
        }
        switch (word & 768)
        {
        case 0:
            result |= 131072;
            break;
        case 512:
            result |= 65536;
            break;
        }
        if (word & 4096)
            result |= 262144;
        return result;
    }
}
#endif

#if RETAIL_ROUTINE == 0x518100
extern "C"
{

    unsigned short hardwareControl(unsigned word)
    {
        unsigned short result = 0;
        if (word & 16)
            result |= 1;
        if (word & 8)
            result |= 4;
        if (word & 4)
            result |= 8;
        if (word & 2)
            result |= 16;
        if (word & 1)
            result |= 32;
        if (word & 524288)
            result |= 2;
        switch (word & 768)
        {
        case 256:
            result |= 1024;
            break;
        case 512:
            result |= 2048;
            break;
        case 768:
            result |= 3072;
            break;
        }
        switch (word & 196608)
        {
        case 0:
            result |= 768;
            break;
        case 65536:
            result |= 512;
            break;
        }
        if (word & 262144)
            result |= 4096;
        return result;
    }
}
#endif

#if RETAIL_ROUTINE == 0x513480
extern "C"
{
    extern char generalFormatting;
    void formatGeneralExponentBody(int a0, int a1, int a2, int a3);
    void formatGeneralExponent(int a0, int a1, int a2, int a3)
    {
        generalFormatting = 1;
        formatGeneralExponentBody(a0, a1, a2, a3);
        generalFormatting = 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x5134b0
extern "C"
{
    extern char generalFormatting;
    void formatGeneralFixedBody(int a0, int a1, int a2);
    void formatGeneralFixed(int a0, int a1, int a2)
    {
        generalFormatting = 1;
        formatGeneralFixedBody(a0, a1, a2);
        generalFormatting = 0;
    }
}
#endif

#if RETAIL_ROUTINE == 0x518640
extern "C"
{
    struct X
    {
        unsigned a, b, c;
    };
    void parseExtended(X *, char **, char *, int, int, int, int);
    int parseDoubleConvert(X *, void *);
    int parseDouble(void *dest, char *str)
    {
        char *end;
        X value;
        parseExtended(&value, &end, str, 0, 0, 0, 0);
        return parseDoubleConvert(&value, dest);
    }
}
#endif

#if RETAIL_ROUTINE == 0x518680
extern "C"
{
    struct X
    {
        unsigned a, b, c;
    };
    void parseExtended(X *, char **, char *, int, int, int, int);
    int parseFloatConvert(X *, void *);
    int parseFloat(void *dest, char *str)
    {
        char *end;
        X value;
        parseExtended(&value, &end, str, 0, 0, 0, 0);
        return parseFloatConvert(&value, dest);
    }
}
#endif

#if RETAIL_ROUTINE == 0x5172b0
extern "C"
{
    union Parts {
        double number;
        unsigned short w[4];
    };
    double setExponent(double x, int exp)
    {
        Parts out;
        out.number = x;
        out.w[3] = ((unsigned short *)&x)[3] & 0x800f | ((exp + 1022) << 4);
        return out.number;
    }
}
#endif
