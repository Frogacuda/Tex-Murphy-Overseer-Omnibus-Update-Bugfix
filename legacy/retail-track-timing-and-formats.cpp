#pragma pack(1)
#if RETAIL_ROUTINE == 0x509690
struct TimingFrame
{
    float time;
    char data[28];
};
class ChannelTrack
{
    char pad[108];
    int count;
    TimingFrame *frames;

  public:
    void SetTiming(unsigned);
};
void ChannelTrack::SetTiming(unsigned ms)
{
    if (!ms)
        return;
    struct
    {
        TimingFrame *frame;
        int i;
        float step, time;
    } f;
    f.step = (float)ms / (float)(count * 1000);
    f.time = f.step;
    f.frame = frames;
    for (f.i = 0; f.i < count; ++f.i)
    {
        f.frame->time = f.time;
        f.time = (double)(*(volatile float *)&f.time) + f.step;
        ++f.frame;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50990d
struct TimingFrame
{
    float time;
    char data[28];
};
class SpatialTrack
{
    char pad[168];
    int count;
    TimingFrame *frames;

  public:
    void SetTiming(unsigned);
};
void SpatialTrack::SetTiming(unsigned ms)
{
    if (!ms)
        return;
    struct
    {
        TimingFrame *frame;
        int i;
        float step, time;
    } f;
    f.step = (float)ms / (float)(count * 1000);
    f.time = f.step;
    f.frame = frames;
    for (f.i = 0; f.i < (count * 1); ++f.i)
    {
        f.frame->time = f.time;
        f.time = (double)(*(volatile float *)&f.time) + f.step;
        ++f.frame;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fd956
extern "C" unsigned channelsForAudioFormat(unsigned format)
{
    switch (format)
    {
    case 1:
        return 16384;
    case 2:
        return 8192;
    case 4:
        return 4096;
    case 8:
        return 2048;
    case 16:
        return 1024;
    case 24:
        return 512;
    case 32:
        return 256;
    default:
        return -100;
    }
}
#endif
