struct WaitMessage {
    void* window;
    unsigned int id, wparam;
    long lparam;
    unsigned long time;
    long x,y;
};
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetTickCount();
__declspec(dllimport) int __stdcall PeekMessageA(WaitMessage*,void*,unsigned,unsigned,unsigned);
__declspec(dllimport) int __stdcall GetMessageA(WaitMessage*,void*,unsigned,unsigned);
__declspec(dllimport) int __stdcall TranslateMessage(const WaitMessage*);
__declspec(dllimport) long __stdcall DispatchMessageA(const WaitMessage*);
extern const unsigned* waitMessageFilters[];
void ScriptService41F08B(int duration,int mode) {
    WaitMessage msg; unsigned long expiresAt; int done; unsigned long initialTime; const unsigned* ignored;
    initialTime = GetTickCount();
    expiresAt = duration + initialTime;
    done = 0;
    while (GetTickCount() <= expiresAt && !done) {
        if (PeekMessageA(&msg,0,0,0,0) && GetMessageA(&msg,0,0,0)) {
            ignored = waitMessageFilters[mode];
            while (*ignored != (unsigned)-1) {
                if (msg.id == *ignored) break;
                ++ignored;
            }
            if (*ignored == (unsigned)-1) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
                if (mode == 3 && msg.id == 0x202) done = 1;
            }
        }
    }
    return;
}
extern unsigned char firstScriptOption;
}
static inline void WriteFirstOption(unsigned char value) { firstScriptOption = value; }
class ScriptOptionStore {
    unsigned char unknown00[0x991], option;
public:
    void SetFirst(int);
    void SetSecond(int);
};
void ScriptOptionStore::SetFirst(int value) { WriteFirstOption((unsigned char)value); }
void ScriptOptionStore::SetSecond(int value) { option = (unsigned char)value; }
struct FontArchiveFile;
class FontArchiveReader { public: void Close(FontArchiveFile*); };
extern "C" FontArchiveReader* fontArchiveReader;
struct PlaybackInfo { unsigned size, flags; float time; unsigned other[3]; };
struct VolumeInfo { unsigned size, other[4]; float gainValue; };
struct SceneVector { float x,y,z; };
struct SceneBuffer { unsigned info[2]; int length; unsigned other[7]; short samples[4096]; };
struct SceneDevice;
struct SceneDeviceMethods {
    void* unknown00[2];
    long (__stdcall *release)(SceneDevice*);
    void* unknown0c;
    long (__stdcall *getVolume)(SceneDevice*,VolumeInfo*);
    void* unknown14;
    long (__stdcall *orient)(SceneDevice*,SceneVector*,SceneVector*);
    long (__stdcall *locate)(SceneDevice*,SceneVector*);
    long (__stdcall *control8)(SceneDevice*);
    long (__stdcall *control9)(SceneDevice*);
    long (__stdcall *getInfo)(SceneDevice*,PlaybackInfo*);
    void* unknown2c;
    long (__stdcall *setVolume)(SceneDevice*,VolumeInfo*);
    void* unknown34[4];
    long (__stdcall *stop)(SceneDevice*);
    long (__stdcall *submit)(SceneDevice*,SceneBuffer*);
};
struct SceneDevice { SceneDeviceMethods* methods; };
struct SceneSlot {
    unsigned char unknown00[0x2c]; unsigned char* data; unsigned unknown30;
    int count, current, next, initial, position;
    unsigned unknown48;
    float time;
    float volume;
    SceneBuffer buffers[2];
    int state;
    unsigned char unknown40a8[0x20];
    SceneDevice* device;
    SceneDevice* device1; SceneDevice* device2; SceneDevice* device3; unsigned unknown40d8;
    FontArchiveFile* archive;
    void Queue(int mode);
    void QueueNormal(int mode);
    void ReleaseDevices();
};
class OpcodeObjectSet {
    unsigned char unknown00[8];
    SceneDevice* manager;
    SceneSlot* slots[11];
    unsigned char unknown38[0xdc-0x38]; float masterVolume; unsigned char unknowne0[0x14];
    int active;
public:
    void PlaceListener(const SceneVector*,const SceneVector*,const SceneVector*);
    void SetVolume(int index,float gain);
    void SetMasterVolume(float gain);
    int Control8();
    int Control9();
    void ResetAll();
    void Reset(int index);
    void Prepare(int index);
    void Start(int index);
    void Pause(int index);
    void Resume(int index);
    int GetState(int index);
    void PauseAll();
    void ResumeAll();
    void StopAll();
    void StartSpecial(SceneSlot* slot);
    void StartAt(SceneSlot* slot, int position);
};
void OpcodeObjectSet::ResetAll() {
    for (int index = 0; index <= 10; ++index) Reset(index);
}
void OpcodeObjectSet::Reset(int index) {
    if (index < 0 || index > 10 || !active) return;
    {
        Prepare(index);
        if (index == 10) slots[10]->state = 3;
        else slots[index]->state = 3;
    }
}

void OpcodeObjectSet::StartSpecial(SceneSlot* slot) {
    slot->state = 1;
    slot->current = 0;
    slot->next = 0;
    slot->Queue(0);
    if (slot->current < slot->count) slot->Queue(1);
}
void OpcodeObjectSet::Start(int index) {
    if (index < 0 || index > 10 || !active) return;
    SceneSlot* slot;
    if (index == 10) slot = slots[10];
    else slot = slots[index];
    if (slot->state == 3) return;
    if (slot->state == 1 || slot->state == 2) Prepare(index);
    if (index == 10) StartSpecial(slots[10]);
    else {
        slot->position = slot->initial;
        StartAt(slot,0);
    }
}
void OpcodeObjectSet::Prepare(int index) {
    if (index < 0 || index > 10 || !active) return;
    SceneSlot* slot;
    if (index == 10) slot = slots[10];
    else slot = slots[index];
    if (slot->state == 0 || slot->state == 3) return;
    slot->state = 0;
    slot->device->methods->stop(slot->device);
    if (index == 10) {
        slot->state = 3;
        fontArchiveReader->Close(slots[10]->archive);
    }
}
void OpcodeObjectSet::Resume(int index) {
    if (index < 0 || index >= 10 || !active) return;
    SceneSlot* slot = slots[index];
    if (slot->state != 2) return;
    StartAt(slot,slot->current);
}
int OpcodeObjectSet::GetState(int index) {
    if (index < 0 || index > 10 || !active) return 3;
    SceneSlot* slot;
    if (index == 10) slot = slots[10];
    else slot = slots[index];
    return slot->state;
}
void OpcodeObjectSet::PauseAll() {
    for (int i = 0; i <= 10; ++i) Pause(i);
}
void OpcodeObjectSet::ResumeAll() {
    for (int i = 0; i < 10; ++i) Resume(i);
}
void OpcodeObjectSet::StopAll() {
    for (int i = 0; i <= 10; ++i) Prepare(i);
}

void OpcodeObjectSet::StartAt(SceneSlot* slot, int position) {
    PlaybackInfo info;
    info.size = sizeof(info);
    slot->device->methods->getInfo(slot->device,&info);
    if (position == 0) slot->time = info.time;
    slot->state = 1;
    slot->current = position;
    slot->next = position;
    slot->QueueNormal(0);
    if (slot->current < slot->count) slot->QueueNormal(1);
}
void OpcodeObjectSet::Pause(int index) {
    struct { SceneSlot* slot; float elapsed; PlaybackInfo info; } local;
    if (index < 0 || index > 10 || !active) return;
    if (index == 10) { Reset(index); return; }
    local.slot = slots[index];
    if (local.slot->state != 1) return;
    local.info.size = sizeof(local.info);
    local.slot->device->methods->getInfo(local.slot->device,&local.info);
    local.slot->state = 2;
    local.slot->device->methods->stop(local.slot->device);
    local.elapsed = local.info.time - local.slot->time;
    local.slot->time -= local.info.time;
    local.slot->current = local.slot->next;
}
int OpcodeObjectSet::Control8() {
    if (!active) return 0;
    if (!manager->methods->control8(manager)) return 1;
    else return 0;
}
int OpcodeObjectSet::Control9() {
    if (!active) return 0;
    if (!manager->methods->control9(manager)) return 1;
    else return 0;
}
extern "C" {
extern unsigned char sceneQueueLock[];
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
int DecodeSceneBlock(unsigned char*,short*);
}
void SceneSlot::QueueNormal(int index) {
    struct { int compressed, decoded; } block;
    EnterCriticalSection(sceneQueueLock);
    next = current;
    block.compressed = *(int*)(data + current);
    current = current + sizeof(int);
    block.decoded = DecodeSceneBlock(data + current,buffers[index].samples);
    current += block.compressed;
    buffers[index].length = block.decoded;
    device->methods->submit(device,&buffers[index]);
    LeaveCriticalSection(sceneQueueLock);
}
void SceneSlot::ReleaseDevices() {
    if (device1) device1->methods->release(device1);
    if (device2) device2->methods->release(device2);
    device = device1 = device2 = device3 = 0;
}
void OpcodeObjectSet::PlaceListener(const SceneVector* pos,const SceneVector* front,const SceneVector* up) {
    struct { SceneVector p, f, u; } v;
    if (!active) return;
    v.p.x = pos->x; v.p.y = pos->y; v.p.z = pos->z;
    manager->methods->locate(manager,&v.p);
    v.f.x = front->x; v.f.y = front->y; v.f.z = front->z;
    v.u.x = up->x; v.u.y = up->y; v.u.z = up->z;
    manager->methods->orient(manager,&v.f,&v.u);
}

extern "C" const float minSceneVolume, maxSceneVolume;
#define APPLY_GAIN(device, info, gain) \
    (device)->methods->getVolume((device), &(info)); \
    (info).gainValue = (gain); \
    (device)->methods->setVolume((device), &(info))
void OpcodeObjectSet::SetVolume(int index,float gain) {
    struct { SceneSlot* slot; VolumeInfo info; } local;
    if (index < 0 || index > 10 || !active) return;
    if (index == 10) local.slot = slots[10];
    else local.slot = slots[index];
    if (gain < minSceneVolume) gain = 0;
    if (gain > maxSceneVolume) gain = 1;
    local.slot->volume = gain;
    local.info.size = sizeof(local.info);
    APPLY_GAIN(local.slot->device1,local.info,masterVolume * gain);
    APPLY_GAIN(local.slot->device2,local.info,masterVolume * gain);
}
void OpcodeObjectSet::SetMasterVolume(float gain) {
    struct { SceneSlot* slot; int index; VolumeInfo info; } local;
    if (!active) return;
    if (gain < minSceneVolume) gain = 0;
    if (gain > maxSceneVolume) gain = 1;
    local.info.size = sizeof(local.info);
    for (local.index = 0; local.index < 10; ++local.index) {
        local.slot = slots[local.index];
        APPLY_GAIN(local.slot->device1,local.info,local.slot->volume * gain);
        APPLY_GAIN(local.slot->device2,local.info,local.slot->volume * gain);
    }
    APPLY_GAIN(slots[10]->device1,local.info,slots[10]->volume * gain);
    APPLY_GAIN(slots[10]->device2,local.info,slots[10]->volume * gain);
    masterVolume = gain;
}
extern "C" void* __cdecl memmove(void*,const void*,unsigned);
class StreamingSceneSlot : public SceneSlot {
    unsigned char stream[8192];
    int consumed, filePosition;
public:
    void Queue(int index);
};
class StreamingArchiveReader {
public:
    int Read(FontArchiveFile*,void*,int);
};
void StreamingSceneSlot::Queue(int index) {
    struct { int blockSize, decoded, readSize; } block;
    EnterCriticalSection(sceneQueueLock);
    if (consumed < (int)sizeof(stream))
        memmove(stream,stream + consumed,sizeof(stream) - consumed);
    if (filePosition < count) {
        block.readSize = count - filePosition < consumed ? count - filePosition : consumed;
        if (((StreamingArchiveReader*)fontArchiveReader)->Read(archive,stream + sizeof(stream) - consumed,block.readSize) != block.readSize) {
            filePosition = current = count;
            return;
        }
        filePosition += block.readSize;
        consumed -= block.readSize;
    }
    block.blockSize = *(int*)stream + sizeof(int);
    block.decoded = DecodeSceneBlock(stream + sizeof(int),buffers[index].samples);
    current += block.blockSize;
    consumed = block.blockSize;
    buffers[index].length = block.decoded;
    device->methods->submit(device,&buffers[index]);
    LeaveCriticalSection(sceneQueueLock);
}

struct SceneThreadState {
    unsigned char unknown00[12];
    SceneSlot* slots[11];
    unsigned char unknown38[0x14];
    void* events[34];
};
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForMultipleObjects(unsigned long,void* const*,int,unsigned long);
extern "C" unsigned long __stdcall ScenePlaybackThread(void* parameter) {
    struct {
        SceneSlot* slot;
        StreamingSceneSlot* stream;
        int index, buffer, event;
        SceneThreadState* owner;
    } local;
    local.owner = (SceneThreadState*)parameter;
    for (;;) {
        local.event = WaitForMultipleObjects(34,local.owner->events,0,~0UL);
        if (local.event >= 0 && local.event <= 19) {
            local.index = local.event >> 1;
            local.buffer = local.event & 1;
            local.slot = local.owner->slots[local.index];
            if (local.slot->state != 1) continue;
            if (local.slot->current < local.slot->count) {
                local.slot->QueueNormal(local.buffer);
            } else {
                ((OpcodeObjectSet*)local.owner)->Prepare(local.index);
                if (local.slot->initial == -1) {
                    ((OpcodeObjectSet*)local.owner)->StartAt(local.slot,0);
                } else {
                    --local.slot->position;
                    if (local.slot->position) {
                        ((OpcodeObjectSet*)local.owner)->StartAt(local.slot,0);
                    } else {
                        if (local.slot->unknown48 != (unsigned)-1)
                            ((OpcodeObjectSet*)local.owner)->Start(local.slot->unknown48);
                        if (local.slot->unknown30 & 1) local.slot->state = 3;
                    }
                }
            }
        } else if (local.event == 20 || local.event == 21) {
            local.stream = (StreamingSceneSlot*)local.owner->slots[10];
            local.index = 10;
            local.buffer = local.event - 20;
            if (local.stream->state != 1) continue;
            if (local.stream->current < local.stream->count)
                local.stream->Queue(local.buffer);
            else ((OpcodeObjectSet*)local.owner)->Prepare(local.index);
        } else if (local.event == 33) return 0;
    }
}
