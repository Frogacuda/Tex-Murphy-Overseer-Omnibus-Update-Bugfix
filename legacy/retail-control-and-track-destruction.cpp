#pragma pack(1)
#if RETAIL_ROUTINE == 0x443c90
struct Control443c90Base
{
    virtual ~Control443c90Base();
};
struct Control443c90 : Control443c90Base
{
    Control443c90();
};
Control443c90::Control443c90()
{
}
#endif

#if RETAIL_ROUTINE == 0x4e33e0
struct Control4e33e0Base
{
    virtual ~Control4e33e0Base();
};
struct Control4e33e0 : Control4e33e0Base
{
    Control4e33e0();
};
Control4e33e0::Control4e33e0()
{
}
#endif

#if RETAIL_ROUTINE == 0x4e6870
struct Control4e6870Base
{
    virtual ~Control4e6870Base();
};
struct Control4e6870 : Control4e6870Base
{
    Control4e6870();
};
Control4e6870::Control4e6870()
{
}
#endif

#if RETAIL_ROUTINE == 0x4f53dd
class TrackBase
{
    char fields[0x158];

  public:
    virtual ~TrackBase();
};
struct TrackFrames
{
    char data[20];
    ~TrackFrames();
};
struct TrackTextures
{
    char data[24];
    ~TrackTextures();
};
class RenderTrack : public TrackBase
{
    char *frames;
    TrackFrames frameArray;
    TrackTextures textureArray;
    char *textures;
    void Shutdown();

  public:
    virtual ~RenderTrack();
};
RenderTrack::~RenderTrack()
{
    Shutdown();
    if (textures)
        delete[] textures;
    if (frames)
        delete[] frames;
    return;
}
#endif
