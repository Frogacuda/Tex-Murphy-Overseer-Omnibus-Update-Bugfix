#pragma pack(1)
#if RETAIL_ROUTINE == 0x50cc7e
struct CodeRange
{
    unsigned first, last;
    unsigned short *symbols;
};
extern "C"
{
    extern int huffSize;
    extern unsigned huffFirst, huffLast, huffCode;
    extern unsigned short *huffSymbols, *huffCursor;
    extern CodeRange *huffRanges;
}
extern "C" int ReadHuffmanRanges(signed char *data, CodeRange *table)
{
    unsigned i;
    huffSize = *(int *)data;
    data += 4;
    huffFirst = *data++;
    huffLast = *data++;
    huffSymbols = (unsigned short *)data;
    huffRanges = table + huffFirst;
    huffCode = 0;
    huffCursor = huffSymbols;
    for (i = huffFirst; i <= huffLast; i++, huffCursor += *huffCursor + 1, huffCode <<= 1)
    {
        table[i].first = huffCode;
        huffCode += *huffCursor;
        table[i].last = huffCode - 1;
        table[i].symbols = huffCursor + 1;
    }
    return huffSize + 4;
}
#endif

#if RETAIL_ROUTINE == 0x4e80b9
union Marker {
    unsigned value;
    unsigned short word;
    unsigned char bytes[4];
};
struct JpegReader
{
    int reserved;
    unsigned char *cursor;
    char data[0x1e26 - 8];
    int error;
    unsigned char ReadMarker();
    void Frame();
    void Scan();
    void Huffman();
    void Quantize();
    void Restart();
    void Skip();
};
unsigned char JpegReader::ReadMarker()
{
    Marker m;
    m.value = 0;
    m.word = *(unsigned short *)cursor;
    cursor += 2;
    if ((m.value & 0xff) ^ 0xff)
    {
        error = 11;
        return m.bytes[1];
    }
    switch (m.value >> 8)
    {
    case 0xc0:
        Frame();
        break;
    case 0xda:
        Scan();
        break;
    case 0xc4:
        Huffman();
        break;
    case 0xdb:
        Quantize();
        break;
    case 0xdd:
        Restart();
        break;
    case 0xdc:
    case 0xfe:
    case 225:
    case 226:
    case 227:
    case 228:
    case 229:
    case 230:
    case 231:
    case 232:
    case 233:
    case 234:
    case 235:
    case 236:
    case 237:
    case 238:
    case 239:
        Skip();
        break;
    default:
        error = 12;
        return m.bytes[1];
    }
    return m.bytes[1];
}
#endif
