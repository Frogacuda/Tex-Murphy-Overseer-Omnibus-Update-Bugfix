#pragma pack(1)
struct AnimationClip {
    char prefix[12];
    int lastFrame;
};

struct AnimationTrack {
    char prefix[0x24];
    unsigned flags;
    int frame;
    char gap[12];
    AnimationClip* clip;
    char tail[0x1d0 - 0x3c];
    void advance(unsigned context, int frames);
};

struct AnimationData {
    char prefix[0x5c];
    int trackCount;
    char gap[0x88 - 0x60];
    AnimationTrack* tracks;
    unsigned context();
};

struct TrackTime { int current, previous; };

struct AnimationPlayer {
    char prefix[0x118];
    AnimationData* data;
    char gap[0x990 - 0x11c];
    TrackTime times[1];

    int frame(int);
    int finished(int);
    void start(int);
    void setFrame(int, int);
    void setMode(int, int);
    void pause(int);
    void resume(int);
    void restart(int);
};

#if RETAIL_ROUTINE == 0x4f1c2e
int AnimationPlayer::frame(int index)
{
    if (index < 0 || data->trackCount <= index) return 0;
    AnimationTrack* track = data->tracks + index;
    return track->frame;
}
#endif

#if RETAIL_ROUTINE == 0x4f1d22
void AnimationPlayer::start(int index)
{
    if (index < 0 || data->trackCount <= index) return;
    AnimationTrack* track = data->tracks + index;
    track->frame = 0;
    track->advance(data->context(), 1);
    times[index].previous = times[index].current;
}
#endif

#if RETAIL_ROUTINE == 0x4f1f29
void AnimationPlayer::pause(int index)
{
    if (index < 0 || data->trackCount <= index) return;
    AnimationTrack* track = data->tracks + index;
    track->flags |= 4;
}
#endif

#if RETAIL_ROUTINE == 0x4f1f90
void AnimationPlayer::resume(int index)
{
    if (index < 0 || data->trackCount <= index) return;
    AnimationTrack* track = data->tracks + index;
    track->flags &= ~4;
    times[index].previous = times[index].current;
}
#endif

#if RETAIL_ROUTINE == 0x4f2011
void AnimationPlayer::restart(int index)
{
    if (index < 0 || data->trackCount <= index) return;
    AnimationTrack* track = data->tracks + index;
    start(index);
    track->flags &= ~4;
    times[index].previous = times[index].current;
}
#endif

#if RETAIL_ROUTINE == 0x4f1dbf
void AnimationPlayer::setFrame(int index, int value)
{
    if (index < 0 || data->trackCount <= index) return;
    AnimationTrack* track = data->tracks + index;
    track->flags |= 4;
    if (track->frame == value) return;
    if (track->frame<value) track->advance(data->context(),value-track->frame);
    else {start(index);
     track->advance(data->context(),value);
    }
}
#endif

#if RETAIL_ROUTINE == 0x4f1e96
void AnimationPlayer::setMode(int index, int value)
{
    if (index < 0 || data->trackCount <= index) return;
    AnimationTrack* active = data->tracks + index;
    unsigned paused = active->flags & 4;
    if (value == 2) active->flags = paused | 2;
    else active->flags = paused | 1;
}
#endif

#if RETAIL_ROUTINE == 0x4f1c96
int AnimationPlayer::finished(int index)
{
    if (index < 0 || data->trackCount <= index) return 1;
    AnimationTrack* zzTrack = data->tracks + index;
    AnimationClip* zclip = zzTrack->clip;
    if (zzTrack->frame == zclip->lastFrame) return 1;
    return 0;
}
#endif

