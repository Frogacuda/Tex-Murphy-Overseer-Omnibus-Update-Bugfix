#pragma pack(1)
#if RETAIL_ROUTINE == 0x500e45
struct Link
{
    char pad[8];
    int source;
    char tail[8];
};
struct Source
{
    char pad[0x14];
    unsigned flags;
    int target;
    int gap;
    int value;
};
struct Target
{
    char pad[0x14];
    unsigned flags;
    char gap[8];
    int value;
    char tail[0x1ac];
};
struct SceneLinks
{
    char pre[0x58];
    int count, active;
    char gap[0x24];
    Source *sources;
    Target *targets;
    Link *links;
    void Apply();
};
void SceneLinks::Apply()
{
    struct
    {
        Target *target;
        Link *link;
        int i;
        Source *source;
    } f;
    if (!active)
        return;
    f.link = links;
    for (f.i = 0; f.i < count; ++f.i)
    {
        f.source = &sources[f.link->source];
        if (f.source->flags & 2)
        {
            f.target = &targets[f.source->target];
            f.target->flags |= f.source->flags;
            f.target->value = f.source->value;
        }
        ++f.link;
    }
    return;
}
#endif
