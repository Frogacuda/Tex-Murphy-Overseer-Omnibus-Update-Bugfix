#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e9d94
extern "C"
{
    struct gifStackBaseField
    {
        unsigned char *value;
    };
    extern gifStackBaseField gifStackBase;
    struct gifNextEntryField
    {
        int value;
    };
    extern gifNextEntryField gifNextEntry;
    struct OutputStack
    {
        unsigned char *value;
    };
    extern OutputStack gifStack;
    int NextGifCode();
    void ResetLzw();
    void FinishBlocks();
    extern int firstGifRead, gifClearCode, gifOldCode, gifFirstValue, gifEndCode, gifDone, gifCodeLimit, gifCodeWidth;
    extern unsigned char *gifSuffix;
    extern unsigned short *gifPrefix;
    int ReadGifPixel();
}
int ReadGifPixel()
{
    struct
    {
        int code, saved;
    } f;
    if (firstGifRead)
    {
        firstGifRead = 0;
        do
        {
            f.code = NextGifCode();
        } while (f.code == gifClearCode);
        gifFirstValue = gifOldCode = f.code;
        return f.code;
    }
    if ((gifStack.value + 0) > gifStackBase.value)
        return *--gifStack.value;
    f.code = NextGifCode();
    if (f.code == gifClearCode)
    {
        ResetLzw();
        do
        {
            f.code = NextGifCode();
        } while (f.code == gifClearCode);
        gifFirstValue = gifOldCode = f.code;
        return f.code;
    }
    if (f.code == gifEndCode)
    {
        if (!gifDone)
            FinishBlocks();
        return -1;
    }
    f.saved = f.code;
    if (f.code >= gifNextEntry.value)
    {
        *gifStack.value++ = (unsigned char)gifFirstValue;
        f.code = gifOldCode;
    }
    while (f.code >= gifClearCode)
    {
        *gifStack.value++ = gifSuffix[f.code];
        f.code = gifPrefix[f.code];
    }
    gifFirstValue = f.code;
    f.code = gifNextEntry.value;
    if (f.code < 4096)
    {
        gifPrefix[f.code] = (unsigned short)gifOldCode;
        gifSuffix[f.code] = (unsigned char)gifFirstValue;
        gifNextEntry.value++;
        if (gifNextEntry.value >= gifCodeLimit && gifCodeWidth < 12)
        {
            gifCodeWidth++;
            gifCodeLimit <<= 1;
        }
    }
    gifOldCode = f.saved;
    return gifFirstValue;
}
#endif

#if RETAIL_ROUTINE == 0x4fda23
extern "C" void MakeCheckerTexture(unsigned char *dest, int height, int width, int pitch, int alpha)
{
    enum
    {
        dark = 16,
        bright = 255
    };
    struct
    {
        unsigned char *p;
        short greyG, p0;
        int phase;
        short greyB, p1, alpha1, p2;
        int x;
        short greyR, p3, blue, p4, alpha2, p5;
    } state;
    int components;
    struct
    {
        short red, p6;
        int y;
        short green, p7;
    } rest;
    state.alpha1 = 0;
    rest.green = 0;
    rest.red = 0;
    state.blue = bright;
    state.alpha2 = 0;
    state.greyB = dark;
    state.greyG = dark;
    state.greyR = dark;
    components = 3;
    if (alpha)
        components = 4;
    state.p = dest;
    for (rest.y = 0; rest.y < height; rest.y++)
    {
        for (state.x = 0; state.x < width; state.x++)
        {
            state.phase = state.x + (rest.y % 2);
            if (state.phase % 2)
            {
                *state.p++ = bright;
                *state.p++ = 0;
                *state.p++ = 0;
                if (alpha)
                    *state.p++ = 0;
            }
            else
            {
                *state.p++ = dark;
                *state.p++ = dark;
                *state.p++ = dark;
                if (alpha)
                    *state.p++ = 0;
            }
        }
        state.p += pitch - width * components;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ea4bf
extern "C"
{
    extern struct WidthField
    {
        int value;
    } gifWidth;
    extern int gifRow, gifPass2, gifPass3, gifPass4;
    extern unsigned char *gifPixels;
}
extern "C" void ReadInterlacedRow(unsigned char *out)
{
    struct
    {
        unsigned char *src;
        int row;
        unsigned char *base;
        unsigned value;
        unsigned char *dst;
        int count;
    } f;
    f.dst = out;
    switch (gifRow & 7)
    {
    case 0:
        f.row = gifRow >> 3;
        break;
    case 4:
        f.row = (gifRow >> 3) + gifPass2;
        break;
    case 2:
    case 6:
        f.row = (gifRow >> 2) + gifPass3;
        break;
    default:
        f.row = (gifRow >> 1) + gifPass4;
        break;
    }
    f.base = gifPixels + (f.row * (gifWidth.value + 0));
    f.src = f.base;
    for (f.count = gifWidth.value; f.count > 0; f.count--)
    {
        f.value = *f.src++;
        *f.dst++ = (unsigned char)f.value;
    }
    gifRow++;
    return;
}
#endif
