#pragma pack(1)
struct Target004563ab_004D35AA { unsigned fn004563ab_004D35AA(unsigned, unsigned, unsigned); };
struct Dispatch004563abSlot50Args2 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void reserved35();
    virtual void reserved36();
    virtual void reserved37();
    virtual void reserved38();
    virtual void reserved39();
    virtual void reserved40();
    virtual void reserved41();
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual void reserved48();
    virtual void reserved49();
    virtual unsigned invoke(unsigned, unsigned);
};
struct Field004563ab_4_unsigned { char prefix[4]; unsigned value; };
struct Field004563ab_10_unsignedchar { char prefix[10]; unsigned char value; };
extern "C" unsigned global004563ab_0053321C;
struct RetailRecord004563ab {
    void operation004563abVoid(unsigned arg1);
};
void RetailRecord004563ab::operation004563abVoid(unsigned arg1)
{
    unsigned char local28[28];
    ((Target004563ab_004D35AA*)(global004563ab_0053321C))->fn004563ab_004D35AA((((Field004563ab_4_unsigned*)(arg1))->value + 8000), (unsigned)&(local28), 25);
    ((Dispatch004563abSlot50Args2*)(*(unsigned*)(arg1)))->invoke((unsigned)&(local28), 0);
    ((Field004563ab_10_unsignedchar*)(arg1))->value = (unsigned char)(((unsigned char)(((Field004563ab_10_unsignedchar*)(arg1))->value) | 1));
}
