#pragma pack(1)
#if RETAIL_ROUTINE == 0x46f72c
extern "C" void* __cdecl memcpy(void*, const void*, unsigned);
#pragma intrinsic(memcpy)
struct Indexed0046f72c_6603_unsigned { char prefix[6603]; unsigned value[1]; };
struct Field0046f72c_6651_unsigned { char prefix[6651]; unsigned value; };
struct Field0046f72c_6663_unsigned { char prefix[6663]; unsigned value; };
struct Field0046f72c_6623_unsigned { char prefix[6623]; unsigned value; };
struct RetailRecord0046f72c {
    void operation0046f72cVoid(unsigned arg1);
};
void RetailRecord0046f72c::operation0046f72cVoid(unsigned arg1)
{
    unsigned local4;
    local4 = 0;
    for (; (int)local4 < (int)4; ++local4) {
        if (((Indexed0046f72c_6603_unsigned*)(this))->value[local4] == arg1) {
            if ((int)*(unsigned*)(((Field0046f72c_6651_unsigned*)(this))->value) > (int)((Field0046f72c_6663_unsigned*)(this))->value) {
                memcpy((void*)(((Field0046f72c_6623_unsigned*)(this))->value), (const void*)(((unsigned)this + 6203)), (((Field0046f72c_6663_unsigned*)(this))->value << 2));
                *(unsigned*)(((Field0046f72c_6651_unsigned*)(this))->value) = ((Field0046f72c_6663_unsigned*)(this))->value;
            }
            break;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x49092c
struct DisplayArea {int coordinates[4]; };
struct DialogAreaList {
    char prefix[0x131];
    int count;
    DisplayArea bounds[10];
    void add(DisplayArea area);
};
void DialogAreaList::add(DisplayArea area)
{
    if (count < 10) {
        bounds[count] = area;
        ++count;
    }
}
#endif
