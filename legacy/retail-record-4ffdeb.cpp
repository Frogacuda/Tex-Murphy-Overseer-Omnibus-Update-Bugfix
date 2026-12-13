#pragma pack(1)
extern "C" unsigned char data004ffdeb_555dc8[];
struct Field004ffdeb_36_unsigned { char prefix[36]; unsigned value; };
struct Field004ffdeb_32_unsigned { char prefix[32]; unsigned value; };
extern "C" unsigned global004ffdeb_00555DC0;
struct RetailRecord004ffdeb {
    void operation004ffdebVoid(unsigned arg1);
};
void RetailRecord004ffdeb::operation004ffdebVoid(unsigned arg1)
{
    if ((int)arg1 >= (int)global004ffdeb_00555DC0) {
        arg1 = (global004ffdeb_00555DC0 - 1);
    }
    if ((int)arg1 < (int)0) {
        arg1 = 0;
    }
    ((Field004ffdeb_36_unsigned*)(this))->value = arg1;
    ((Field004ffdeb_32_unsigned*)(this))->value = ((unsigned*)data004ffdeb_555dc8)[arg1];
}
