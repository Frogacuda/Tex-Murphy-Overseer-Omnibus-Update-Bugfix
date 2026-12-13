#pragma pack(1)
struct TimedDisplay;
struct TimerManager {
    char prefix[0x1c];
    void* mainWindow;
    void kill(TimedDisplay* target, int timer);
};
extern "C" TimerManager* timers;
struct TimedDisplay {
    char prefix[0xcc];
    unsigned flags;
    char gap[0xe0 - 0xd0];
    int frame;
    void stopTimer();
    void advance(int);
    void draw(void*, unsigned char);
    void incrementFrame() { ++frame; }
};
void TimedDisplay::stopTimer()
{
    if ((flags & 2) && !(flags & 0x20)) timers->kill(this, 0);
}
void TimedDisplay::advance(int)
{
    if (flags & 8) return;
    incrementFrame();
    draw(timers->mainWindow, 0);
}
struct PageEvent { int fields[7]; int id; };
struct EmbeddedControl { void dispatch(PageEvent* event); };
struct PageControls {
    char prefix[0x199];
    EmbeddedControl control;
    void onEvent(PageEvent* event);
};
void PageControls::onEvent(PageEvent* event)
{
    if (event->id == 0x9c5) control.dispatch(event);
}
struct Point3s { short x, y, z; };
struct PointService { int update(Point3s* point); };
extern "C" PointService* pointService;
struct ScenePointState {
    char prefix[0x1390];
    Point3s point;
    void setZ(short z);
};
void ScenePointState::setZ(short z)
{
    point.z = z;
    pointService->update(&point);
}

struct SceneRecord9 { unsigned char header[3], flags, middle[4], kind; };
struct SceneRecord31 { unsigned char value, remainder[30]; };
extern "C" SceneRecord9 sceneRecords[];
extern "C" SceneRecord31 sceneKinds[];
extern "C" unsigned char sceneIndex[];
struct SceneModeState { char prefix[0x17c]; int mode; };
extern "C" SceneModeState* sceneMode;
struct SceneIndexReader {
    int available(int index);
    unsigned char kindValue(int record);
};
int SceneIndexReader::available(int index)
{
    unsigned record = sceneIndex[index];
    if (sceneRecords[record].flags & 1) return 0;
    return 1;
}
inline void lookupRecord(SceneRecord9*& target, int index) { target = &sceneRecords[index]; }
unsigned char SceneIndexReader::kindValue(int record)
{
    SceneRecord9* entry; lookupRecord(entry, record);
    unsigned char kind;
    if (sceneMode->mode == 1) kind = sceneKinds[entry->kind].value;
    else kind = 1;
    return kind;
}
struct SceneItem32 { char data[32]; };
struct ItemGroup {
    char prefix[0x4db];
    SceneItem32 items[3];
    void visit(SceneItem32*);
    void visitAll();
};
void ItemGroup::visitAll()
{
    SceneItem32* item = items;
    for (int index = 0; index < 3; ++index) visit(item++);
}
struct DisplayArea { int coordinates[4]; };
struct DisplayAreaList {
    char prefix[0x256];
    int count;
    DisplayArea bounds[40];
    void add(DisplayArea area);
};
void DisplayAreaList::add(DisplayArea area)
{
    if (count < 40) {
        bounds[count] = area;
        ++count;
    }
}
