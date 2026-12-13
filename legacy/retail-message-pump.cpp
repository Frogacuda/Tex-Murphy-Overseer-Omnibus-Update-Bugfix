struct QueuedMessage {
    void* window;
    unsigned message, wParam;
    long lParam;
    unsigned time;
    long x, y;
};
struct PumpState { QueuedMessage message; int status; };
extern "C" {
    __declspec(dllimport) int __stdcall PeekMessageA(QueuedMessage*, void*, unsigned, unsigned, unsigned);
    __declspec(dllimport) int __stdcall GetMessageA(QueuedMessage*, void*, unsigned, unsigned);
    __declspec(dllimport) int __stdcall TranslateMessage(const QueuedMessage*);
    __declspec(dllimport) long __stdcall DispatchMessageA(const QueuedMessage*);
    __declspec(dllimport) void __stdcall Sleep(unsigned);
    __declspec(dllimport) unsigned __stdcall timeGetTime();
    int filterInput(QueuedMessage*);
    int filterTrackedInput(QueuedMessage*);
}
extern "C" int pumpOrYield()
{
    PumpState queue;
    queue.status = PeekMessageA(&queue.message, 0, 0, 0, 0);
    if (queue.status) {
        if (!GetMessageA(&queue.message, 0, 0, 0)) return queue.message.wParam;
        TranslateMessage(&queue.message);
        DispatchMessageA(&queue.message);
    } else Sleep(0);
    return queue.status;
}
extern "C" int pumpOnce()
{
    PumpState queue;
    queue.status = PeekMessageA(&queue.message, 0, 0, 0, 0);
    if (queue.status) {
        if (!GetMessageA(&queue.message, 0, 0, 0)) return queue.message.wParam;
        TranslateMessage(&queue.message);
        DispatchMessageA(&queue.message);
    }
    return queue.status;
}
#define FILTERED_PUMP(name, filter) \
extern "C" int name() { \
    PumpState queue; \
    while (1) { \
        if (PeekMessageA(&queue.message, 0, 0, 0, 0)) { \
            if (!GetMessageA(&queue.message, 0, 0, 0)) return queue.message.wParam; \
            queue.status = filter(&queue.message); \
            if (queue.status == 0x8000) { \
                TranslateMessage(&queue.message); \
                DispatchMessageA(&queue.message); \
            } \
        } else break; \
    } \
    return 0; \
}
FILTERED_PUMP(pumpFiltered, filterInput)
FILTERED_PUMP(pumpTracked, filterTrackedInput)
extern "C" int pumpUntil(unsigned duration)
{
    PumpState queue;
    duration += timeGetTime();
    while (timeGetTime() < duration) {
        if (PeekMessageA(&queue.message, 0, 0, 0, 0)) {
            if (!GetMessageA(&queue.message, 0, 0, 0)) return queue.message.wParam;
            queue.status = filterTrackedInput(&queue.message);
            if (queue.status == 0x8000) {
                TranslateMessage(&queue.message);
                DispatchMessageA(&queue.message);
            }
        }
    }
    return 0;
}
extern "C" int filterCancelableInput(QueuedMessage*);
extern "C" int pumpCancelable(int limit)
{
    struct { QueuedMessage message; int result, running, remaining; } queue;
    queue.running = 1;
    queue.remaining = limit;
    do {
        if (PeekMessageA(&queue.message, 0, 0, 0, 0)) {
            if (!GetMessageA(&queue.message, 0, 0, 0)) return 0;
            queue.result = filterCancelableInput(&queue.message);
            switch (queue.result) {
                case 0x8000:
                    TranslateMessage(&queue.message);
                    DispatchMessageA(&queue.message);
                    break;
                case 0x8002:
                    return -1;
            }
        } else break;
        if (limit < 0) queue.running = 1;
        else if (--queue.remaining > 0) queue.running = 1;
        else queue.running = 0;
    } while (queue.running);
    return 0;
}
extern "C" int filterInput(QueuedMessage* msg)
{
    if (!msg) return 1002;
    switch (msg->message) {
        case 0x100: case 0x101: case 0x102:
        case 0x200: case 0x201: case 0x202: case 0x203:
        case 0x204: case 0x205: case 0x206:
            return 0x8001;
    }
    return 0x8000;
}

class PumpCursor {
public:
    void move(unsigned x, unsigned y);
};
struct PumpManager { char prefix[0xd4]; PumpCursor* cursor; };
extern "C" PumpManager* pumpManager;

extern "C" int filterTrackedInput(QueuedMessage* msg)
{
    if (!msg) return 1002;
    switch (msg->message) {
        case 0x200:
            pumpManager->cursor->move((unsigned short)msg->lParam, ((unsigned)msg->lParam >> 16) & 0xffff);
            return 0x8001;
        case 0x100: case 0x101: case 0x102:
        case 0x201: case 0x202: case 0x203:
        case 0x204: case 0x205: case 0x206:
            return 0x8001;
    }
    return 0x8000;
}

extern "C" int filterCancelableInput(QueuedMessage* msg)
{
    if (!msg) return 1002;
    switch (msg->message) {
        case 0x200:
            pumpManager->cursor->move((unsigned short)msg->lParam, ((unsigned)msg->lParam >> 16) & 0xffff);
            return 0x8001;
        case 0x101: {
            unsigned key = msg->wParam;
            switch (key) {
                case 27: case 32:
                    return 0x8002;
            }
        }
        case 0x100: case 0x102:
        case 0x201: case 0x202: case 0x203: case 0x204: case 0x206:
            return 0x8001;
    }
    return 0x8000;
}
