#pragma pack(1)
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct Field004fcef3_11376_unsigned { char prefix[11376]; unsigned value; };
struct RetailRecord004fcef3 {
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
    virtual unsigned slot12();
    unsigned operation004fcef3Result();
};
unsigned RetailRecord004fcef3::operation004fcef3Result()
{
    slot12();
    ((Field004fcef3_11376_unsigned*)(this))->value = 0;
    memset((void*)(((unsigned char*)this + 3184)), 0, 8192);
    return (unsigned)(0);
}
