#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e9c6d
extern "C"
{
    extern volatile int gifBit;
    extern int gifCodeWidth;
    extern int gifLimit, gifDone, gifEndCode, gifSize;
    extern unsigned char gifBlock[260];
    int ReadGifBlock(unsigned char *);
    int NextGifCode();
}
int NextGifCode()
{
    struct
    {
        int bits, result, offset, n;
    } f;
    if ((int)((unsigned)gifBit + (unsigned)gifCodeWidth) > gifLimit)
    {
        if (gifDone)
            return gifEndCode;
        gifBlock[0] = gifBlock[gifSize - 2];
        gifBlock[1] = gifBlock[gifSize - 1];
        f.n = ReadGifBlock(gifBlock + 2);
        if (!f.n)
        {
            gifDone = 1;
            return gifEndCode;
        }
        gifBit += 0 - gifLimit + 16;
        gifSize = f.n + 2;
        gifLimit = gifSize * 8;
    }
    f.offset = gifBit >> 3;
    f.bits = gifBlock[f.offset + 2];
    f.bits <<= 8;
    f.bits |= gifBlock[f.offset + 1];
    f.bits <<= 8;
    f.bits |= gifBlock[f.offset];
    f.bits >>= gifBit & 7;
    f.result = f.bits & ((1 << gifCodeWidth) - 1);
    gifBit += gifCodeWidth;
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x4ffecd
extern "C" __declspec(dllimport) long __stdcall _llseek(int, long, int);
extern "C" __declspec(dllimport) unsigned __stdcall _lread(int, void *, unsigned);
struct PaletteEntry
{
    unsigned char blue, green, red, flags;
};
struct FrameRef
{
    int a, b, index, c, d;
};
struct FrameResource
{
    char data[28];
    long paletteOffset;
    int unused;
};
struct FrameArchive
{
    int file;
    char pad[28];
    unsigned char *gamma;
    char gap[0x58 - 0x24];
    int last;
    char more[0x84 - 0x5c];
    FrameResource *records;
    int unused;
    FrameRef *frames;
    void ReadPalette(int, PaletteEntry *);
};
void FrameArchive::ReadPalette(int frame, PaletteEntry *out)
{
    int lookup;
    struct
    {
        FrameRef *ref;
        int i;
        PaletteEntry *entry;
        FrameResource *record;
    } args;
    if (!file)
        return;
    if (frame < 0 || frame > last)
        return;
    args.ref = frames + frame;
    lookup = args.ref->index;
    args.record = records + lookup;
    if (_llseek(file, args.record->paletteOffset, 0) == -1)
        return;
    if (!_lread(file, out, 1024))
        return;
    args.entry = out;
    for (args.i = 0; args.i < 256; args.i++)
    {
        args.entry->blue = gamma[args.entry->blue];
        args.entry->green = gamma[args.entry->green];
        args.entry->red = gamma[args.entry->red];
        args.entry++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50017e
struct Stream
{
    char pad[16];
    int fd;
};
extern "C"
{
    Stream *fopen(const char *, const char *);
    long _filelength(int);
    void *AllocateResource(unsigned);
    unsigned fread(void *, unsigned, unsigned, Stream *);
    int fclose(Stream *);
    void *memcpy(void *, const void *, unsigned);
    extern const char archiveOpenMode[];
}
struct Header
{
    int reserved[2], count, pad[5], tableOffset, rest[7];
};
struct Record
{
    int size;
    char *payload;
};
struct ArchiveReader
{
    char pad[20];
    char *base;
    char gap[0x60 - 24];
    int count;
    char more[0x94 - 0x64];
    Record **records;
    void Load(const char *);
};
void ArchiveReader::Load(const char *path)
{
    struct
    {
        int i, bytes;
        Stream *stream;
        Header header;
    } f;
    f.stream = fopen(path, archiveOpenMode);
    if (!f.stream)
        return;
    f.bytes = _filelength(f.stream->fd);
    base = (char *)AllocateResource(f.bytes);
    if (!fread(base, 1, f.bytes, f.stream))
        return;
    fclose(f.stream);
    memcpy(&f.header, base, sizeof(Header));
    count = f.header.count;
    records = (Record **)(base + f.header.tableOffset);
    for (f.i = 0; f.i < f.header.count + 0; f.i++)
        records[f.i] = (Record *)(base + (int)records[f.i]);
    for (f.i = 0; f.i < f.header.count + 0; f.i++)
        records[f.i]->payload = base + (int)records[f.i]->payload;
    return;
}
#endif
