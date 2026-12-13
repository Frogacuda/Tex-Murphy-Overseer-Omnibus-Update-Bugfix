#pragma pack(1)
#if RETAIL_ROUTINE == 0x472af0
struct ChoiceControl
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Paint();
    int pending;
    char gap[36];
    unsigned style;
    char gap2[96];
    int mode;
    int HasFocusMode()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    int Enabled()
    {
        return (style & 8) ? 0 : 1;
    }
    void Select(int);
    void UpdateFocus(int);
};
void ChoiceControl::UpdateFocus(int flag)
{
    if (flag && HasFocusMode())
        Paint();
}
#endif

#if RETAIL_ROUTINE == 0x472c2e
struct ChoiceControl
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Paint();
    int pending;
    char gap[36];
    unsigned style;
    char gap2[96];
    int mode;
    int HasFocusMode()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    int Enabled()
    {
        return (style & 8) ? 0 : 1;
    }
    void Select(int);
    void UpdateState(int);
};
void ChoiceControl::UpdateState(int flag)
{
    if (!flag)
        pending = 0;
    if (HasFocusMode() && Enabled())
        Select(0);
}
#endif

#if RETAIL_ROUTINE == 0x47f8a0
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy)
struct TextPair
{
    char prefix[265];
    char first[128], second[128];
    void Set(char *, char *);
};
void TextPair::Set(char *one, char *two)
{
    first[0] = 0;
    if (one)
        strcpy(first, one);
    second[0] = 0;
    if (two)
        strcpy(second, two);
}
#endif

#if RETAIL_ROUTINE == 0x47e1ee
inline void FinishAccessor()
{
    return;
}
struct HitRegion
{
    int Hit(int, int);
};
struct HitWindow
{
    char prefix[20];
    int left, top;
    char gap[133];
    HitRegion *region;
    int BaseHit(int, int);
    int Hit(int, int);
};
int HitWindow::Hit(int x, int y)
{
    if (region && BaseHit(x, y))
    {
        FinishAccessor();
        FinishAccessor();
        FinishAccessor();
        FinishAccessor();
        return region->Hit(x - left, y - top);
    }
    else
        return BaseHit(x, y);
}
#endif

#if RETAIL_ROUTINE == 0x473baf
struct Control
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Paint();
};
struct SettingsPanel
{
    char prefix[1243];
    unsigned char states[5];
    Control *Find(int);
    void Update(unsigned char *, int);
};
void SettingsPanel::Update(unsigned char *values, int reserved)
{
    struct Locals
    {
        int i;
        Control *item;
    } f;
    for (f.i = 0; f.i <= 4; f.i++)
    {
        if (states[f.i] != values[f.i])
        {
            states[f.i] = values[f.i];
            f.item = Find(f.i + 2200);
            f.item->Paint();
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x50bc2d
struct Vec
{
    float x, y, z;
};
struct Mark
{
    short a, b, type;
    Vec point;
};
struct Marks
{
    char prefix[100];
    unsigned count;
    Mark *items;
    unsigned Add(int, Vec *);
};
unsigned Marks::Add(int type, Vec *p)
{
    unsigned index = count++;
    items[index].b = 0;
    items[index].a = 0;
    items[index].point = *p;
    items[index].type = type;
    return index | 0x8000;
}
#endif

#if RETAIL_ROUTINE == 0x44f7e3
struct SoundList
{
    void Choose(int, int, char);
    void Start();
};
extern "C" SoundList *sceneSound;
struct SoundScript
{
    char active;
    char prefix[19];
    unsigned char *at;
    void Read(unsigned char *&p, char &out)
    {
        p = at;
        ++at;
        out = *p;
    }
    void Next(unsigned char *&p)
    {
        p = at;
        ++at;
    }
    void Play();
};
void SoundScript::Play()
{
    struct Parameters
    {
        unsigned char *last, *second, *first;
        char a, pad[3], b;
    } f;
    Read(f.first, f.a);
    Read(f.second, f.b);
    Next(f.last);
    sceneSound->Choose(f.a, f.b, *f.last);
    sceneSound->Start();
    active = 0;
}
#endif
