#pragma pack(1)
#if RETAIL_ROUTINE == 0x47f5da
struct DialogItem
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void Hide(int);
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void SetText(char *, int);
    char pad[128];
    int enabled;
    void Enable(int e)
    {
        enabled = e;
        return;
    }
};
extern "C" int secondTextActive;
struct TextDialog
{
    char pad[0x109];
    char first[128], second[128];
    DialogItem *GetItem(int);
    void Initialize();
};
void TextDialog::Initialize()
{
    DialogItem *text = GetItem(0x817);
    text->SetText(first, 0);
    text->Enable(0);
    if (secondTextActive)
        GetItem(0x81a)->SetText(second, 0);
    else
        GetItem(0x81a)->Hide(1);
    return;
}
#endif
