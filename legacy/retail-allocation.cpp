struct HeapBlock {
    unsigned signature;
    unsigned unknown4;
    unsigned flags;
    unsigned size;
    unsigned previousSpan;
};

struct HeapSegment {
    HeapBlock* base;
    void* end;
    void* cursor;
    unsigned size;
    int invalidBlock;
    unsigned usedBytes;
    int liveBlocks;
    int unknown28[3];
    int unknown40;
};

extern "C" HeapBlock* NextAvailableBlock(HeapSegment* segment, HeapBlock* block) {
    block = (HeapBlock*)((char*)block + (block->size + sizeof(HeapBlock)));
    HeapBlock* end = (HeapBlock*)segment->end;
    while (end > block) {
        if (!block->flags)
            return block;
        block = (HeapBlock*)((char*)block + (block->size + sizeof(HeapBlock)));
    }
    return block;
}

extern "C" {
extern HeapSegment heapSegments[];
extern int heapFlagA, heapFlagB, segmentCount, heapInitialized;
int CreateHeapSegment(HeapSegment*);
void* AllocateGameMemory(unsigned);
void FreeGameMemory(void*);
__declspec(dllimport) void* __stdcall GlobalHandle(void*);
__declspec(dllimport) int __stdcall GlobalUnlock(void*);
__declspec(dllimport) void* __stdcall GlobalFree(void*);

int InitializeGameHeap() {
    heapFlagA = 0;
    heapFlagB = 0;
    segmentCount = 1;
    CreateHeapSegment(heapSegments);
    heapInitialized = 1;
    return 1;
}

void ReleaseTrailingSegments() {
    int i = segmentCount - 1;
    while (i && !heapSegments[i].liveBlocks) {
        GlobalUnlock(GlobalHandle(heapSegments[i].base));
        GlobalFree(GlobalHandle(heapSegments[i].base));
        --segmentCount;
        --i;
    }
    heapFlagA = 1;
    heapFlagB = 1;
}
}

void* operator new(unsigned size) {
    void* allocation = AllocateGameMemory(size);
    return allocation;
}

void operator delete(void* allocation) {
    FreeGameMemory(allocation);
}

extern "C" {
extern unsigned heapReservedBytes;
__declspec(dllimport) void* __stdcall GlobalAlloc(unsigned flags, unsigned bytes);
__declspec(dllimport) void* __stdcall GlobalLock(void* handle);
void* __cdecl memset(void*, int, unsigned);
#pragma intrinsic(memset)

int CreateHeapSegment(HeapSegment* segment) {
    enum { capacity = 0x80000 };
    unsigned bytes = capacity;
    segment->base = (HeapBlock*)GlobalLock(GlobalAlloc(2, capacity));
    if (!segment->base)
        return 0;

    heapReservedBytes += capacity;
    memset(segment->base, 0xcd, bytes);
    segment->base->signature = 0xbebaad1b;
    segment->base->flags = 0;
    segment->base->size = bytes - sizeof(HeapBlock);
    segment->base->previousSpan = 0;
    segment->end = (char*)segment->base + bytes;
    segment->cursor = segment->base;
    segment->size = capacity;
    segment->unknown40 = 0;
    return 1;
}
}
extern "C" void ValidateSegmentBlocks(HeapSegment* segment) {
    char* prev = 0;
    HeapBlock* current;
    current = segment->base;
    while (segment->end > current) {
        if (current->signature != 0xbebaad1b) {
            segment->invalidBlock = 1;
            return;
        }
        prev = (char*)current;
        current = (HeapBlock*)((char*)current + (current->size + sizeof(HeapBlock)));
    }
}



extern "C" void ReleaseSegmentBlock(HeapSegment* segment, void* allocation) {
    struct { HeapBlock *following, *next, *previous, *block; } walk;
    walk.block = (HeapBlock*)allocation - 1;
    heapReservedBytes -= walk.block->size;
    segment->usedBytes -= (walk.block->size + sizeof(HeapBlock));
    --segment->liveBlocks;
    walk.block->flags = 0;

    walk.previous = (HeapBlock*)((char*)walk.block - walk.block->previousSpan);
    walk.next = (HeapBlock*)((char*)walk.block + walk.block->size + sizeof(HeapBlock));
    if (walk.block->previousSpan && !walk.previous->flags) {
        walk.previous->size += walk.block->size + sizeof(HeapBlock);
        if (segment->end > walk.next)
            walk.next->previousSpan += walk.block->previousSpan;
        if (segment->cursor == walk.block)
            segment->cursor = walk.previous;
        walk.block = walk.previous;
    }
    if (segment->end > walk.next && !walk.next->flags) {
        if (segment->cursor == walk.next)
            segment->cursor = walk.block;
        walk.following = (HeapBlock*)((char*)walk.next + walk.next->size + sizeof(HeapBlock));
        if (segment->end > walk.following)
            walk.following->previousSpan += walk.next->previousSpan;
        walk.block->size += walk.next->size + sizeof(HeapBlock);
    }
    allocation = 0;
}
// These four entry points have no surviving names. The shutdown path calls
// the last one. Neither query reads the heap in the retail build.
extern "C" void HeapHook423AFB() {}

extern "C" int HeapQuery423B0B() {
    int result = 0;
    return result;
}

extern "C" int HeapQuery423B28() {
    int result = 0;
    return result;
}

extern "C" void HeapShutdownHook() {}
