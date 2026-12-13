#pragma pack(1)
#if RETAIL_ROUTINE == 0x47d1c2
struct KeyboardPanel
{
    void OnKey(int);
    void Forward(int);
};
void KeyboardPanel::OnKey(int key)
{
    switch (key)
    {
    case 112:
        break;
    default:
        Forward(key);
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x45e82c
extern "C" int fixedDotProduct(int, int);
struct FixedVector3
{
    unsigned x, y, z;
    int Dot(int xValue, int yValue, int zValue);
};
int FixedVector3::Dot(int xValue, int yValue, int zValue)
{
    return fixedDotProduct((int)(unsigned)x, (int)(unsigned)xValue) + fixedDotProduct(y + 0, yValue + 0) +
           fixedDotProduct(z + 0, zValue + 0);
}
#endif

#if RETAIL_ROUTINE == 0x47db6f
struct Entry
{
    int x, y;
    char name[20];
};
struct EntryService
{
    void Lookup(void *);
};
extern "C" EntryService *entryService;
struct EntryTable
{
    int *records;
    void Lookup(int);
};
void EntryTable::Lookup(int index)
{
    void *name = &((Entry *)(records + 2))[index];
    entryService->Lookup(name);
}
#endif
