#pragma pack(1)
#if RETAIL_ROUTINE == 0x43b3ad
inline void begin()
{
    return;
}
struct Selections
{
    char pad[0x2fe];
    int first, second;
    int First()
    {
        return first;
    }
    int Second()
    {
        return second;
    }
    void Remove(int);
};
extern "C"
{
    extern Selections *selections;
    void refreshScene();
}
struct ScenePanel
{
    char pad[0x90];
    int type;
    char gap[0x9c];
    int state;
    inline int Alternate()
    {
        return type == 5 || type == 6;
    }
    void Reset(void *);
    void Draw();
    void Close();
};
void ScenePanel::Close()
{
    int index;
    begin();
    if (Alternate())
        index = selections->Second();
    else
        index = selections->First();
    selections->Remove(index);
    Reset(0);
    state = 0;
    Draw();
    refreshScene();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e91e1
extern "C"
{
    extern double weight0;
    extern int channel0[256];
    extern double weight1;
    extern int channel1[256];
    extern double weight2;
    extern int channel2[256];
    extern double weight3;
    extern int channel3[256];
}
struct ColorTables
{
    void Build();
};
void ColorTables::Build()
{
    int index, value;
    for (index = 0, value = -128; index < 256; ++index, ++value)
    {
        channel0[index] = (int)(value * weight0);
        channel1[index] = (int)(value * weight1);
        channel2[index] = (int)(value * weight2);
        channel3[index] = (int)(value * weight3);
    }
    return;
}
#endif
