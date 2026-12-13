#pragma pack(1)
#if RETAIL_ROUTINE == 0x45e4e0
struct MemoryStatus
{
    unsigned length, load, totalPhysical, availablePhysical, totalPage, availablePage, totalVirtual, availableVirtual;
};
struct BlockRequest
{
    void **address;
    int bytes;
};
extern "C"
{
    extern BlockRequest memoryRequests[];
    extern int reservedBlockCount;
    extern double physicalMemoryFraction;
    __declspec(dllimport) void __stdcall GlobalMemoryStatus(MemoryStatus *);
    void *ReserveBlock(unsigned);
    int ReserveGameMemory();
}
int ReserveGameMemory()
{
    struct
    {
        int result, i;
        MemoryStatus status;
        int reserved;
        unsigned char failed;
        char pad[3];
        int budget;
    } f;
    f.reserved = 0x400000;
    f.result = 0;
    f.failed = 0;
    for (f.i = 0; memoryRequests[f.i].address && !f.failed; f.i++)
    {
        *memoryRequests[f.i].address = ReserveBlock(memoryRequests[f.i].bytes);
        if (!memoryRequests[f.i].address)
            f.failed = 1;
        else
            f.reserved += memoryRequests[f.i].bytes;
    }
    if (f.failed)
        return 1;
    reservedBlockCount = f.i;
    f.status.length = sizeof(f.status);
    GlobalMemoryStatus(&f.status);
    f.budget = (int)(f.status.totalPhysical * physicalMemoryFraction);
    f.budget -= -(-f.reserved);
    if (f.budget < 0x100000)
        return 2;
    return f.result;
}
#endif
