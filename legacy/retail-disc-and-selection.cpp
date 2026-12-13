#pragma pack(1)
#if RETAIL_ROUTINE == 0x457a4e
struct DiscRecord
{
    unsigned char drive;
    char pad[29];
};
struct Config
{
    char pad[0x178];
    int count;
    int Count()
    {
        return count;
    }
};
extern "C"
{
    extern DiscRecord discs[];
    extern unsigned char presentDiscs;
    extern Config *discConfig;
    int discIndex(unsigned char);
}
extern "C" void markDiscPresent(unsigned short selected)
{
    unsigned char a = 1;
    int b = discIndex(selected);
    unsigned char d = discs[b - 1].drive;
    for (int c = 0; c < discConfig->Count(); ++c)
    {
        if (discs[c].drive == d)
            presentDiscs &= ~a;
        a <<= 1;
    }
    presentDiscs = (unsigned)presentDiscs | selected;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x466520
struct SelectionItem
{
    int id;
    char fields[40];
    SelectionItem();
};
struct SelectionPanel
{
    void *owner;
    SelectionItem items[6];
    SelectionPanel(void *);
    void Refresh();
};
SelectionPanel::SelectionPanel(void *parent)
{
    struct
    {
        int index;
        int ids[6];
    } locals;
    locals.ids[0] = 2031;
    locals.ids[1] = 2025;
    locals.ids[2] = 2026;
    locals.ids[3] = 2029;
    locals.ids[4] = 2030;
    locals.ids[5] = 2024;
    owner = parent;
    for (locals.index = 0; locals.index < 6; locals.index++)
        items[locals.index].id = locals.ids[locals.index];
    Refresh();
    return;
}
#endif
