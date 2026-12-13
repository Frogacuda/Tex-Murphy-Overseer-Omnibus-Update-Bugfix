#pragma pack(1)
#if RETAIL_ROUTINE == 0x5014d8
struct SceneEntry { unsigned value; unsigned rest[2]; };
struct SceneTable { char prefix[20]; SceneEntry* entries; };
struct SceneIndex { char prefix[0x9c]; SceneTable* table; unsigned lookup(int); };
unsigned SceneIndex::lookup(int index) { if(table) return table->entries[index].value; else return 0; }
#endif

#if RETAIL_ROUTINE == 0x4f60db
struct SceneRow { unsigned value, reserved, detail; char rest[20]; };
struct SceneArray { char prefix[0x18c]; SceneRow* rows; unsigned value(int, unsigned*); };
unsigned SceneArray::value(int index,unsigned* detail) { *detail=rows[index].detail;return rows[index].value; }
#endif

#if RETAIL_ROUTINE == 0x473423
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct BoardCells { char prefix[0x4e3]; char cells[8]; void refresh(int);void reset(unsigned); };
void BoardCells::reset(unsigned) { memset(cells,0xfe,8); refresh(1); }
#endif

#if RETAIL_ROUTINE == 0x4b82c0
struct Rgb {unsigned char first; unsigned short rest;};
struct ColorTable {Rgb black(unsigned);};
Rgb ColorTable::black(unsigned) { Rgb c; c.first=0;c.rest=0;return c; }
#endif

#if RETAIL_ROUTINE == 0x50a809
struct Vector3 { float x,y,z; };
struct Camera { char prefix[8];Vector3 position,aim; };
struct Viewer {int set(Vector3,Vector3); void useCamera(Camera*); };
void Viewer::useCamera(Camera* camera) { if(!set(camera->position,camera->aim)) return; }
#endif

#if RETAIL_ROUTINE == 0x427472
struct Field00427472_28_unsigned { char prefix[28]; unsigned value; };
struct Field00427472_1339_unsignedchar { char prefix[1339]; unsigned char value; };
struct RetailRecord00427472 {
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
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual unsigned slot61();
    unsigned fn00427472_004279DD(unsigned);
    unsigned fn00427472_004403AF(unsigned, unsigned);
    void operation00427472Void(unsigned arg1);
};
void RetailRecord00427472::operation00427472Void(unsigned arg1)
{
    ++((Field00427472_28_unsigned*)(arg1))->value;
    if ((int)((Field00427472_28_unsigned*)(arg1))->value >= (int)24) {
        ((Field00427472_28_unsigned*)(arg1))->value = 0;
    }
    fn00427472_004279DD(arg1);
    fn00427472_004403AF(0, (unsigned)(((Field00427472_1339_unsignedchar*)(this))->value != 0));
    slot61();
}

#endif

#if RETAIL_ROUTINE == 0x4274dd
struct Field004274dd_28_unsigned { char prefix[28]; unsigned value; };
struct Field004274dd_1339_unsignedchar { char prefix[1339]; unsigned char value; };
struct RetailRecord004274dd {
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
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual unsigned slot61();
    unsigned fn004274dd_004279DD(unsigned);
    unsigned fn004274dd_004403AF(unsigned, unsigned);
    void operation004274ddVoid(unsigned arg1);
};
void RetailRecord004274dd::operation004274ddVoid(unsigned arg1)
{
    --((Field004274dd_28_unsigned*)(arg1))->value;
    if ((int)((Field004274dd_28_unsigned*)(arg1))->value < (int)0) {
        ((Field004274dd_28_unsigned*)(arg1))->value = 23;
    }
    fn004274dd_004279DD(arg1);
    fn004274dd_004403AF(0, (unsigned)(((Field004274dd_1339_unsignedchar*)(this))->value != 0));
    slot61();
}

#endif
