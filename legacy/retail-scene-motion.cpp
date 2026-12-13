// Partial layouts for the 3D scene controller and its animated objects.
struct MotionRates { float forward, sideways, pitch, yaw, height; };
extern "C" {
MotionRates sceneMotionPresets[] = {
    { 4, 4, 30, 30, 4 },
    { 8, 8, 45, 45, 5 },
    { 12, 12, 50, 50, 6 }
};
}
class SceneDisplay {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void SetSwitch(int value);
    virtual void SetMode(int mode);
};

class AnimatedModel {
    unsigned char unknown00[0x90];
public:
    int frame;
    unsigned char unknown94[0x14];
    int frameCount;
    void SetDuration(unsigned milliseconds);
};

class SceneTrack {
public:
    int frame;
    AnimatedModel* model;
    unsigned char unknown08[0xC];
    int playing, loop, wrap, resumeFrame, targetFrame, frameCount;
    void PlayTo(int frame);
    void SetFrame(int frame);
    void Stop();
    int GetFrameCount();
    int GetFrame();
    void SetDuration(unsigned milliseconds);
    void GetPosition(float* position);
};

class SceneAnimations {
public:
    unsigned char unknown00[0x3c];
    int firstGroupCount, secondGroupCount;
    unsigned char unknown44[0x1c];
    int itemCount;
    unsigned char unknown64[0x1c];
    SceneTrack* tracks;
    unsigned char unknown84[0x10];
    void** items;
    void PlayTo(int object, int frame);
    void SetFrame(int object, int frame);
    int IsPlaying(int object);
    void Stop(int object);
    int GetFrameCount(int object);
    int GetFrame(int object);
    void SetDuration(int object, unsigned milliseconds);
    void GetPosition(int object, float* position);
};

class SceneView {
    int displaySwitch, displayMode;
    unsigned char unknown08[0x108];
    SceneDisplay* display;
    void* camera;
    SceneAnimations* scene;
    unsigned char unknown11C[0x920 - 0x11c];
    float x, y, z, yaw, pitch;
    unsigned char unknown934[8];
    float restHeight;
    int centerPitch, centerHeight;
    MotionRates velocity, scale;
    unsigned char unknown970[0x18];
    int motionChanged;
public:
    void StopMotion();
    void MoveForwardPositive(float amount);
    void MoveForwardNegative(float amount);
    void MoveSidewaysNegative(float amount);
    void MoveSidewaysPositive(float amount);
    void MoveHeightPositive(float amount);
    void MoveHeightNegative(float amount);
    void MovePitchPositive(float amount);
    void MovePitchNegative(float amount);
    void MoveYawPositive(float amount);
    void MoveYawNegative(float amount);
    void SetForwardRate(float amount);
    void SetSidewaysRate(float amount);
    void SetPitchRate(float amount);
    void SetYawRate(float amount);
    void SetHeightRate(float amount);
    void CenterPitch();
    void CenterHeight();
    void SetMotionPreset(int index);
    void ToggleDisplay();
    void CycleDisplayMode();
    void* GetItem(int index);
    void PlayTo(int object, int frame);
    void SetFrame(int object, int frame);
    int IsPlaying(int object);
    void Stop(int object);
    int GetFrameCount(int object);
    int GetFrame(int object);
    void SetDuration(int object, unsigned milliseconds);
    void GetPosition(int object, float* position);
    int IsStopped(int object);
};

void SceneView::StopMotion()
{
    velocity.forward = 0;
    velocity.sideways = 0;
    velocity.pitch = 0;
    velocity.yaw = 0;
    velocity.height = 0;
}

void SceneView::MoveForwardPositive(float amount)
{
    SetForwardRate(amount);
    motionChanged = 1;
}

void SceneView::MoveForwardNegative(float amount)
{
    SetForwardRate(-amount);
    motionChanged = 1;
}

void SceneView::MoveSidewaysNegative(float amount)
{
    SetSidewaysRate(-amount);
    motionChanged = 1;
}

void SceneView::MoveSidewaysPositive(float amount)
{
    SetSidewaysRate(amount);
    motionChanged = 1;
}

void SceneView::MoveHeightPositive(float amount)
{
    SetHeightRate(amount);
    motionChanged = 1;
}

void SceneView::MoveHeightNegative(float amount)
{
    SetHeightRate(-amount);
    motionChanged = 1;
}

void SceneView::MovePitchPositive(float amount)
{
    SetPitchRate(amount);
    motionChanged = 1;
}

void SceneView::MovePitchNegative(float amount)
{
    SetPitchRate(-amount);
    motionChanged = 1;
}

void SceneView::MoveYawPositive(float amount)
{
    SetYawRate(amount);
    motionChanged = 1;
}

void SceneView::MoveYawNegative(float amount)
{
    SetYawRate(-amount);
    motionChanged = 1;
}

void SceneView::SetForwardRate(float amount)
{
    velocity.forward = scale.forward * amount;
}

void SceneView::SetSidewaysRate(float amount)
{
    velocity.sideways = scale.sideways * amount;
}

void SceneView::SetPitchRate(float amount)
{
    if (amount > 2.0f) amount = 2.0f;
    centerPitch = 0;
    velocity.pitch = scale.pitch * amount;
}

void SceneView::SetYawRate(float amount)
{
    if (amount > 2.0f) amount = 2.0f;
    velocity.yaw = scale.yaw * amount;
}

void SceneView::SetHeightRate(float amount)
{
    centerHeight = 0;
    velocity.height = scale.height * amount;
}

void SceneView::CenterPitch()
{
    float delta = -12.0f - pitch;
    if (delta == 0.0f) return;
    if (delta > 0.0f) centerPitch = 1;
    else centerPitch = -1;
}

void SceneView::CenterHeight()
{
    float delta = restHeight - y;
    if (delta == 0.0f) return;
    if (delta > 0.0f) centerHeight = 1;
    else centerHeight = -1;
}

void SceneView::SetMotionPreset(int index)
{
    scale.forward = sceneMotionPresets[index].forward;
    scale.sideways = sceneMotionPresets[index].sideways;
    scale.pitch = sceneMotionPresets[index].pitch;
    scale.yaw = sceneMotionPresets[index].yaw;
    scale.height = sceneMotionPresets[index].height;
}

void SceneView::ToggleDisplay()
{
    if (!displaySwitch) displaySwitch = 1;
    else displaySwitch = 0;
    display->SetSwitch(displaySwitch);
}

void SceneView::CycleDisplayMode()
{
    ++displayMode;
    if (displayMode > 8) displayMode = 1;
    display->SetMode(displayMode);
}

void* SceneView::GetItem(int index)
{
    if (index >= 0 && index < scene->itemCount) return scene->items[index];
    else return 0;
}

void SceneView::PlayTo(int object, int frame)
{
    scene->PlayTo(object, frame);
}

void SceneAnimations::PlayTo(int object, int frame)
{
    int index = object - firstGroupCount - secondGroupCount;
    if (index < 0) return;
    tracks[index].PlayTo(frame);
}

void SceneView::SetFrame(int object, int frame)
{
    scene->SetFrame(object, frame);
}

void SceneAnimations::SetFrame(int object, int frame)
{
    int index = object - firstGroupCount - secondGroupCount;
    if (index < 0) return;
    tracks[index].SetFrame(frame);
}

void SceneTrack::SetFrame(int frame)
{
    if (frame < 0) return;
    playing = 0;
    this->frame = frame > model->frameCount - 1 ? model->frameCount - 1 : frame;
    model->frame = this->frame;
}

int SceneView::IsPlaying(int object)
{
    return scene->IsPlaying(object);
}

void SceneView::Stop(int object)
{
    scene->Stop(object);
}

void SceneAnimations::Stop(int object)
{
    int index = object - firstGroupCount - secondGroupCount;
    if (index < 0) return;
    tracks[index].Stop();
}

void SceneTrack::Stop()
{
    playing = 0;
}

int SceneView::GetFrameCount(int object)
{
    return scene->GetFrameCount(object);
}

int SceneAnimations::GetFrameCount(int object)
{
    int index = object - firstGroupCount - secondGroupCount;
    if (index < 0) return -1;
    return tracks[index].GetFrameCount();
}

int SceneTrack::GetFrameCount()
{
    return frameCount;
}

int SceneView::GetFrame(int object)
{
    return scene->GetFrame(object);
}

int SceneTrack::GetFrame()
{
    return frame;
}

void SceneView::SetDuration(int object, unsigned milliseconds)
{
    scene->SetDuration(object, milliseconds);
}

void SceneAnimations::SetDuration(int object, unsigned milliseconds)
{
    int index = object - firstGroupCount - secondGroupCount;
    if (index < 0) return;
    tracks[index].SetDuration(milliseconds);
}

void SceneTrack::SetDuration(unsigned milliseconds)
{
    model->SetDuration(milliseconds);
}

void SceneView::GetPosition(int object, float* position)
{
    scene->GetPosition(object, position);
}

void SceneAnimations::GetPosition(int object, float* position)
{
    int index = object - firstGroupCount - secondGroupCount;
    if (index < 0) return;
    tracks[index].GetPosition(position);
}

int SceneView::IsStopped(int object)
{
    return !scene->IsPlaying(object);
}

