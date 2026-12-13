#pragma pack(1)
struct WinMessage {
    void* window;
    unsigned message, wParam;
    long lParam;
    unsigned time;
    long x, y;
};
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(
    WinMessage*, void*, unsigned, unsigned, unsigned);

#define DRAIN_MESSAGES(name, first, last) \
extern "C" void name(void* window) { \
    struct { WinMessage message; int found; } queue; \
    do { queue.found = PeekMessageA(&queue.message, window, first, last, 1); } while (queue.found); \
}
DRAIN_MESSAGES(drainKeyboardMessagesA, 0x100, 0x108)
DRAIN_MESSAGES(drainKeyboardMessagesB, 0x100, 0x108)
DRAIN_MESSAGES(drainMouseMessagesA, 0x200, 0x209)
DRAIN_MESSAGES(drainMouseMessagesB, 0x200, 0x209)

struct FlagRecord {
    char prefix[8];
    unsigned flags;
    int hasBit1();
    int hasBit2();
    void selectBit1();
};
int FlagRecord::hasBit1() { return (flags & 2) ? 1 : 0; }
int FlagRecord::hasBit2() { return (flags & 4) ? 1 : 0; }

void FlagRecord::selectBit1() { if (flags & 1) flags = 2; }

extern "C" void processRanges(int, int, char*, char*);
struct RangeRecord {
    char prefix[0x5e7];
    char first[0x180];
    char second[0x13ac - 0x767];
    char third[0x19];
    char fourth[1];
    void processFirst(int, int);
    void processSecond(int, int);
};
void RangeRecord::processFirst(int a, int b) { processRanges(a, b, first, second); }
void RangeRecord::processSecond(int a, int b) { processRanges(a, b, third, fourth); }
