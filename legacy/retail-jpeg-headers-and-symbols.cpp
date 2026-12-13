#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e78f0
#define BIG16(v) ((((unsigned)(v) >> 8) & 255) + ((v) << 8))
struct FrameHeader
{
    unsigned char precision;
    unsigned short height, width;
    unsigned char count;
};
struct ComponentID
{
    unsigned char id, sampling, quant;
};
struct Component
{
    ComponentID info;
    unsigned char tables, dcHigh, dcLow, acHigh, acLow;
};
struct JpegReader
{
    unsigned reserved;
    unsigned char *cursor;
    char pre[20];
    FrameHeader header;
    char gap[0x66 - 0x22];
    Component components[4];
    char rest[0x1e22 - 0x86];
    int haveFrame, error;
    void Frame();
    void Scan();
};
void JpegReader::Frame()
{
    unsigned short length;
    int index;
    length = *(unsigned short *)cursor;
    cursor += 2;
    length = BIG16(length);
    header = *(FrameHeader *)cursor;
    cursor += 6;
    header.height = BIG16(header.height);
    header.width = BIG16(header.width);
    length -= 8;
    if (header.count * 3 != length)
    {
        error = 3;
        return;
    }
    for (index = 0; index < header.count; index++)
    {
        components[index].info = *(ComponentID *)cursor;
        cursor += 3;
    }
    haveFrame = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e7a3d
#define BIG16(v) ((((unsigned)(v) >> 8) & 255) + ((v) << 8))
struct FrameHeader
{
    unsigned char precision;
    unsigned short height, width;
    unsigned char count;
};
struct ComponentID
{
    unsigned char id, sampling, quant;
};
struct Component
{
    ComponentID info;
    unsigned char tables;
    int predictor;
};
struct JpegReader
{
    unsigned reserved;
    unsigned char *cursor;
    char pre[20];
    FrameHeader header;
    char gap[0x66 - 0x22];
    Component components[4];
    char rest[0x1e22 - 0x86];
    int haveFrame, error;
    void Frame();
    void Scan();
};
void JpegReader::Scan()
{
    struct
    {
        int count, j;
        Component *c;
        int i;
        unsigned short length, pad;
        int id, tables;
    } f;
    f.count = 0;
    f.tables = 0;
    f.id = 0;
    f.length = *(unsigned short *)cursor;
    cursor += 2;
    f.length = BIG16(f.length);
    (unsigned char &)f.count = *cursor++;
    if (f.count * 2 + 6 != f.length || f.count < 1 || f.count > 4)
    {
        error = 4;
        return;
    }
    if (header.count < f.count)
    {
        error = 5;
        return;
    }
    for (f.i = 0; f.count + 0 > (int &)f.i; f.i++)
    {
        (unsigned char &)f.id = *cursor++;
        (unsigned char &)f.tables = *cursor++;
        for (f.j = 0, f.c = components; f.j < header.count; f.j++, f.c++)
        {
            if (f.c->info.id == f.id)
            {
                f.c->tables = (unsigned char)f.tables;
                f.c->predictor = 0;
                break;
            }
        }
        if (f.j >= header.count)
        {
            error = 6;
            return;
        }
    }
    cursor += 3;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e7d9b
#define BIG16(v) ((((unsigned)(v) >> 8) & 255) + ((v) << 8))
extern "C" int zigZagOrder[64];
extern "C" double dctScale[8];
struct JpegReader
{
    int reserved;
    unsigned char *cursor;
    char gap[0x1c0a - 8];
    float quant[2][64];
    char tail[0x1e26 - 0x1e0a];
    int error;
    void Quantize();
};
void JpegReader::Quantize()
{
    struct
    {
        int table, col, row, i, wide;
        float *dest;
        unsigned short length, pad;
        float *p;
        unsigned value;
    } f;
    f.table = 0;
    f.value = 0;
    f.length = *(unsigned short *)cursor;
    cursor += 2;
    f.length = BIG16(f.length);
    f.length -= 2;
    while (f.length > 0)
    {
        (unsigned char &)f.table = *cursor++;
        f.wide = f.table >> 4;
        f.table &= 15;
        if (f.table >= 2)
        {
            error = 9;
            return;
        }
        f.dest = quant[f.table];
        for (f.i = 0; f.i < 64; f.i++)
        {
            if (f.wide)
            {
                (unsigned short &)f.value = *(unsigned short *)cursor;
                cursor += 2;
            }
            else
            {
                (unsigned char &)f.value = *cursor++;
            }
            f.dest[zigZagOrder[f.i]] = (float)f.value;
        }
        f.length -= 65;
        if (f.wide)
            f.length -= 64;
    }
    for (f.i = 0; f.i < 2; f.i++)
    {
        f.p = quant[f.i];
        for (f.row = 0; f.row < 8; f.row++)
            for (f.col = 0; f.col < 8; f.col++, f.p++)
                *f.p = (float)(*f.p * (dctScale[f.col] * dctScale[f.row]));
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e83ef
struct HuffTable
{
    unsigned char counts[17], values[256];
    int minimum[17], maximum[18], base[17], quickLength[256];
    unsigned char quickValue[256];
};
struct JpegReader
{
    char data[0x1e0a];
    unsigned bits, available;
    int ReadBits(int);
    unsigned RestoreBits(unsigned, int, int);
    int DecodeSymbol(HuffTable *);
};
int JpegReader::DecodeSymbol(HuffTable *t)
{
    struct
    {
        int code;
        unsigned length;
        int used, lookahead, result;
    } f;
    f.code = 0;
    f.lookahead = 8;
    f.code = ReadBits(8);
    if (available >= 0 && (f.used = t->quickLength[f.code]) != 0)
    {
        f.result = t->quickValue[f.code];
        bits = RestoreBits(bits, f.code, 8 - f.used);
        available += 8 - f.used;
    }
    else
    {
        f.length = 9;
        f.code <<= 1;
        f.code |= ReadBits(1);
        while (f.code > t->maximum[f.length])
        {
            f.code <<= 1;
            f.code |= ReadBits(1);
            f.length++;
        }
        if (f.length > 16)
            f.result = 0;
        else
            f.result = t->values[f.code - t->minimum[f.length] + t->base[f.length]];
    }
    return f.result;
}
#endif
