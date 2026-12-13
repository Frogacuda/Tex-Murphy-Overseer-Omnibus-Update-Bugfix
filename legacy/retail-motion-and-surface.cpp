#pragma pack(1)
#if RETAIL_ROUTINE == 0x507091
struct MotionKey { float time; char remainder[44]; };
struct MotionPath { int count; char gap[12]; MotionKey* keys; MotionKey* at(float); };
MotionKey* MotionPath::at(float time) { MotionKey* zkey=keys; for(int index=0; index < count; ++index, ++zkey) { if(time <= zkey->time) return zkey; } return zkey-1; }
#endif

#if RETAIL_ROUTINE == 0x48d8ce
struct SceneObject { int state; char gap[0x69-4]; SceneObject* next; };
struct SceneObjectList { char prefix[0x1e9]; unsigned enabled; char gap[0x7a5-0x1ed]; SceneObject* first; void updateOne(SceneObject*); void update(); };
void SceneObjectList::update() { if(enabled) { for(SceneObject* object=first; object; object=object->next) { if(object->state==1) updateOne(object); } } }
#endif

#if RETAIL_ROUTINE == 0x4e9b2f
extern "C" int remainingBytes();
extern "C" unsigned char* inputBuffer;
extern "C" char nullBufferMessage[];
extern "C" void reportBufferError(char*);
extern "C" void* memcpy(void*, const void*, unsigned);
#pragma intrinsic(memcpy)
extern "C" int readRemaining(void* destination) { unsigned zlength=remainingBytes(); if((int)zlength>0) { memcpy(destination,inputBuffer,zlength); inputBuffer+=zlength; unsigned char* next=inputBuffer; if(!next) reportBufferError(nullBufferMessage); } return zlength; }
#endif

#if RETAIL_ROUTINE == 0x42f6ac
struct Area { int x,y,w,h; };
struct PaintEvent { char prefix[8];Area area; };
struct Surface { void copy(int,int,Surface*,Area); };
struct PaintWindow {char prefix[0x101];Surface* back;Surface* front;void paint(PaintEvent*);};
static inline void finishInline() { return; }
void PaintWindow::paint(PaintEvent* event) { finishInline();finishInline();front->copy(event->area.x,event->area.y,back,event->area); }
#endif
