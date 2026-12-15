namespace controls
{
// Arrows are secondary movement keys unless the player gives one an
// explicit assignment. Use the same movement code for either binding.
template<class Held>
void arrows(Keys &keys, Held held)
{
    constexpr unsigned char secondary[] = {VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT};
    constexpr int action[] = {0,1,7,8};
    for (int i=0;i<4;++i)
        if (held(secondary[i]) && std::find(keys.begin(),keys.end(),secondary[i]) == keys.end())
            keys[action[i]]=secondary[i];
}
struct Motion
{
    bool pending=false, pressed=false, lowering=false, moving=false, looking=false;
    POINT anchor{};
    bool anchored=false;
    void reset()
    {
        *this={};
    }
    void height(P scene, unsigned ms, bool crouch, bool manual)
    {
        bool toggle=crouch && !pressed;
        pressed=crouch;
        if (manual) moving=false;
        if (manual || (!toggle && !moving)) return;

        // Measure eye height from the local floor, preserving room clearance.
        const float floorY=at<float>(scene,0x940), ceiling=at<float>(scene,0x93c);
        const float low=floorY+1.f;
        if (ceiling<low) { moving=false; return; }
        const float standing=std::clamp(at<float>(scene,0x944),low,ceiling);
        const float crouched=std::max(low,floorY+.30f*(standing-floorY));
        if (toggle)
        {
            lowering=moving ? !lowering : at<float>(scene,0x92c)>(crouched+standing)*.5f;
            moving=true;
        }
        if (!ms) return;
        const float target=lowering ? crouched : standing;
        float distance=target-at<float>(scene,0x92c);
        float speed=std::abs(at<float>(scene,0x978));
        at<int>(scene,0x94c)=0;
        float seconds=ms*.001f;
        if (std::abs(distance)<.0001f || speed==0) { moving=false; at<float>(scene,0x964)=0; return; }
        at<int>(scene,0x994)=1;
        at<float>(scene,0x964)=std::clamp(distance/seconds,-speed,speed);
    }
};
Motion motion;
// Retain taps shorter than a simulation step. Ignore auto-repeat.
}
METHOD RoomRightDown(P root, void *, int x, int y);
namespace {
bool controlKey(UINT msg, WPARAM key, LPARAM flags, Display &d)
{
    using namespace controls;
    if (msg==WM_KILLFOCUS)
    {
        motion.pending=motion.anchored=false;
        return false;
    }
    if (!d.roomInput() || !motionEnabled() || !current().modern)
        return false;
    bool repeat = (flags & (1L<<30)) != 0;
    if (key && key==current().keys[movementToggle])
    {
        POINT p{};
        if (!repeat && GetCursorPos(&p) && ScreenToClient(d.window,&p))
        {
            p=d.logical(p);
            RoomRightDown(*game<P *>(0x53e848),nullptr,p.x,p.y);
        }
        return true;
    }
    if (!repeat && key==current().keys[4])
        motion.pending=true;
    return false;
}
}
namespace controls {
bool down(int key) { return (GetAsyncKeyState(key)&0x8000)!=0; }

void look(P scene, unsigned ms, LONG dx, LONG dy)
{
    if (!ms || (!dx && !dy)) return;
    // Mouse travel is angular displacement. Convert once to the velocity
    // consumed by the retail tick, independent of the current walk preset.
    constexpr float sensitivity=.084f;
    float seconds=ms*.001f;
    auto &yaw=at<float>(scene,0x960), &pitch=at<float>(scene,0x95c);
    // Ask the room loop to clear these one-tick velocities after integration.
    at<int>(scene,0x994)=1;
    yaw-=dx*sensitivity/seconds;
    if (dy)
    {
        float angle=at<float>(scene,0x938);
        if (at<int>(scene,0x948)) pitch=0;
        at<int>(scene,0x948)=0;
        pitch=std::clamp(pitch*seconds-dy*sensitivity,-90.f-angle,90.f-angle)/seconds;
    }
}
void tick(P scene, unsigned ms, Display &d)
{
    P root=*game<P *>(0x53e848);
    if (!root || !motionEnabled() || !d.roomInput() || GetForegroundWindow()!=d.window)
    {
        motion.pending=motion.anchored=false;
        return;
    }
    auto &keys=current().keys;
    motion.height(scene,ms,motion.pending || (GetKeyState(keys[4])&0x8000),down(keys[2])||down(keys[3]));
    motion.pending=false;
    if (!motion.looking || !at<int>(root,0x98))
    {
        motion.anchored=motion.looking=false;
        return;
    }
    if (!ms) return;
    POINT pt{},center=d.physical({LONG(d.w/2),LONG(d.h/2)});
    if (!ClientToScreen(d.window,&center) || !GetCursorPos(&pt)) return;
    if (motion.anchored && center.x==motion.anchor.x && center.y==motion.anchor.y)
        look(scene,ms,pt.x-center.x,pt.y-center.y);
    motion.anchor=center;
    motion.anchored=(pt.x==center.x && pt.y==center.y) || SetCursorPos(center.x,center.y);
}
}
METHOD NavBindings(P profile, void *, P keys)
{
    auto &layout=controls::current();
    if (layout.modern) memcpy(keys,layout.keys.data(),layout.keys.size());
    else game<void(__thiscall *)(P,P)>(0x446526)(profile,keys);
    return 0;
}
METHOD MotionBindings(P profile, void *, P keys)
{
    NavBindings(profile,nullptr,keys);
    if (controls::current().modern)
    {
        auto active=controls::current().keys;
        controls::arrows(active,controls::down);
        active[4]=0; // Crouch is edge-triggered instead of continuous descent.
        memcpy(keys,active.data(),active.size());
    }
    return 0;
}
METHOD RoomRightDown(P root, void *, int x, int y)
{
    auto &m=controls::motion;
    if (controls::current().modern && at<int>(root,0x98))
    {
        game<void(__thiscall *)(P,int,int)>(0x41df88)(root,x,y);
        m.looking=m.anchored=false;
        return 0;
    }
    game<void(__thiscall *)(P,int,int)>(0x41ddbe)(root,x,y);
    m.looking=controls::current().modern && at<int>(root,0x98);
    m.anchored=false;
    return 0;
}
METHOD RoomRightUp(P root, void *, int x, int y)
{
    if (!controls::current().modern)
        game<void(__thiscall *)(P,int,int)>(0x41df88)(root,x,y);
    return 0;
}
METHOD RoomPointer(P root, void *, int x, int y)
{
    if (!controls::current().modern || !at<int>(root,0x98))
        game<void(__thiscall *)(P,int,int)>(0x41e084)(root,x,y);
    return 0;
}
