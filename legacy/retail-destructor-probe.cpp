// VC4.2 comparison probe for the scalar deleting destructors installed in
// the DVD virtual tables. Each type is a partial virtual layout. Exporting
// the layout here asks the compiler to emit its own deleting destructor.
// Only that generated function is tested. Its call to the ordinary destructor
// is resolved separately to the retail implementation.

class PriorSlots8 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
};

class PriorSlots39 : public PriorSlots8 {
public:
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
};

class __declspec(dllexport) RetailLayout51F0E0 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F0E0();
};
class __declspec(dllexport) RetailLayout51F1C0 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F1C0();
};
class __declspec(dllexport) RetailLayout51F2C8 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F2C8();
};
class __declspec(dllexport) RetailLayout51F3D0 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F3D0();
};
class __declspec(dllexport) RetailLayout51F4D8 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F4D8();
};
class __declspec(dllexport) RetailLayout51F5B8 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F5B8();
};
class __declspec(dllexport) RetailLayout51F698 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F698();
};
class __declspec(dllexport) RetailLayout51F798 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F798();
};
class __declspec(dllexport) RetailLayout51F890 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F890();
};
class __declspec(dllexport) RetailLayout51F970 : public PriorSlots39 {
public:
    virtual ~RetailLayout51F970();
};
class __declspec(dllexport) RetailLayout51FA78 : public PriorSlots39 {
public:
    virtual ~RetailLayout51FA78();
};
class __declspec(dllexport) RetailLayout51FB80 : public PriorSlots39 {
public:
    virtual ~RetailLayout51FB80();
};
class __declspec(dllexport) RetailLayout51FC78 : public PriorSlots39 {
public:
    virtual ~RetailLayout51FC78();
};
class __declspec(dllexport) RetailLayout51FD58 : public PriorSlots39 {
public:
    virtual ~RetailLayout51FD58();
};
class __declspec(dllexport) RetailLayout51FE58 : public PriorSlots39 {
public:
    virtual ~RetailLayout51FE58();
};
class __declspec(dllexport) RetailLayout51FF38 : public PriorSlots39 {
public:
    virtual ~RetailLayout51FF38();
};
class __declspec(dllexport) RetailLayout520018 : public PriorSlots39 {
public:
    virtual ~RetailLayout520018();
};
class __declspec(dllexport) RetailLayout5200F8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5200F8();
};
class __declspec(dllexport) RetailLayout5201D8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5201D8();
};
class __declspec(dllexport) RetailLayout5202D0 : public PriorSlots39 {
public:
    virtual ~RetailLayout5202D0();
};
class __declspec(dllexport) RetailLayout5203C8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5203C8();
};
class __declspec(dllexport) RetailLayout5204A8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5204A8();
};
class __declspec(dllexport) RetailLayout520588 : public PriorSlots39 {
public:
    virtual ~RetailLayout520588();
};
class __declspec(dllexport) RetailLayout520690 : public PriorSlots39 {
public:
    virtual ~RetailLayout520690();
};
class __declspec(dllexport) RetailLayout520788 : public PriorSlots39 {
public:
    virtual ~RetailLayout520788();
};
class __declspec(dllexport) RetailLayout520890 : public PriorSlots39 {
public:
    virtual ~RetailLayout520890();
};
class __declspec(dllexport) RetailLayout520998 : public PriorSlots39 {
public:
    virtual ~RetailLayout520998();
};
class __declspec(dllexport) RetailLayout520B80 : public PriorSlots39 {
public:
    virtual ~RetailLayout520B80();
};
class __declspec(dllexport) RetailLayout520C60 : public PriorSlots39 {
public:
    virtual ~RetailLayout520C60();
};
class __declspec(dllexport) RetailLayout520D68 : public PriorSlots39 {
public:
    virtual ~RetailLayout520D68();
};
class __declspec(dllexport) RetailLayout520E48 : public PriorSlots39 {
public:
    virtual ~RetailLayout520E48();
};
class __declspec(dllexport) RetailLayout520F28 : public PriorSlots39 {
public:
    virtual ~RetailLayout520F28();
};
class __declspec(dllexport) RetailLayout521068 : public PriorSlots39 {
public:
    virtual ~RetailLayout521068();
};
class __declspec(dllexport) RetailLayout521148 : public PriorSlots39 {
public:
    virtual ~RetailLayout521148();
};
class __declspec(dllexport) RetailLayout521240 : public PriorSlots39 {
public:
    virtual ~RetailLayout521240();
};
class __declspec(dllexport) RetailLayout521338 : public PriorSlots39 {
public:
    virtual ~RetailLayout521338();
};
class __declspec(dllexport) RetailLayout521418 : public PriorSlots39 {
public:
    virtual ~RetailLayout521418();
};
class __declspec(dllexport) RetailLayout5215D8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5215D8();
};
class __declspec(dllexport) RetailLayout521710 : public PriorSlots39 {
public:
    virtual ~RetailLayout521710();
};
class __declspec(dllexport) RetailLayout5217F0 : public PriorSlots39 {
public:
    virtual ~RetailLayout5217F0();
};
class __declspec(dllexport) RetailLayout5218D0 : public PriorSlots39 {
public:
    virtual ~RetailLayout5218D0();
};
class __declspec(dllexport) RetailLayout521AC0 : public PriorSlots39 {
public:
    virtual ~RetailLayout521AC0();
};
class __declspec(dllexport) RetailLayout521BA0 : public PriorSlots39 {
public:
    virtual ~RetailLayout521BA0();
};
class __declspec(dllexport) RetailLayout521CA8 : public PriorSlots39 {
public:
    virtual ~RetailLayout521CA8();
};
class __declspec(dllexport) RetailLayout521DB0 : public PriorSlots39 {
public:
    virtual ~RetailLayout521DB0();
};
class __declspec(dllexport) RetailLayout521EB8 : public PriorSlots39 {
public:
    virtual ~RetailLayout521EB8();
};
class __declspec(dllexport) RetailLayout521FB0 : public PriorSlots39 {
public:
    virtual ~RetailLayout521FB0();
};
class __declspec(dllexport) RetailLayout5220A8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5220A8();
};
class __declspec(dllexport) RetailLayout5221A0 : public PriorSlots39 {
public:
    virtual ~RetailLayout5221A0();
};
class __declspec(dllexport) RetailLayout5222A8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5222A8();
};
class __declspec(dllexport) RetailLayout522388 : public PriorSlots39 {
public:
    virtual ~RetailLayout522388();
};
class __declspec(dllexport) RetailLayout522468 : public PriorSlots39 {
public:
    virtual ~RetailLayout522468();
};
class __declspec(dllexport) RetailLayout522588 : public PriorSlots39 {
public:
    virtual ~RetailLayout522588();
};
class __declspec(dllexport) RetailLayout522668 : public PriorSlots39 {
public:
    virtual ~RetailLayout522668();
};
class __declspec(dllexport) RetailLayout522748 : public PriorSlots39 {
public:
    virtual ~RetailLayout522748();
};
class __declspec(dllexport) RetailLayout522828 : public PriorSlots39 {
public:
    virtual ~RetailLayout522828();
};
class __declspec(dllexport) RetailLayout522910 {
public:
    virtual ~RetailLayout522910();
};
class __declspec(dllexport) RetailLayout522920 : public PriorSlots39 {
public:
    virtual ~RetailLayout522920();
};
class __declspec(dllexport) RetailLayout522A30 : public PriorSlots39 {
public:
    virtual ~RetailLayout522A30();
};
class __declspec(dllexport) RetailLayout522B28 : public PriorSlots39 {
public:
    virtual ~RetailLayout522B28();
};
class __declspec(dllexport) RetailLayout522C30 : public PriorSlots39 {
public:
    virtual ~RetailLayout522C30();
};
class __declspec(dllexport) RetailLayout522D18 : public PriorSlots39 {
public:
    virtual ~RetailLayout522D18();
};
class __declspec(dllexport) RetailLayout522E10 : public PriorSlots39 {
public:
    virtual ~RetailLayout522E10();
};
class __declspec(dllexport) RetailLayout522EF0 : public PriorSlots39 {
public:
    virtual ~RetailLayout522EF0();
};
class __declspec(dllexport) RetailLayout522FD0 : public PriorSlots39 {
public:
    virtual ~RetailLayout522FD0();
};
class __declspec(dllexport) RetailLayout5230B0 : public PriorSlots39 {
public:
    virtual ~RetailLayout5230B0();
};
class __declspec(dllexport) RetailLayout5231B8 : public PriorSlots8 {
public:
    virtual ~RetailLayout5231B8();
};
class __declspec(dllexport) RetailLayout523230 : public PriorSlots8 {
public:
    virtual ~RetailLayout523230();
};
class __declspec(dllexport) RetailLayout523280 : public PriorSlots8 {
public:
    virtual ~RetailLayout523280();
};
class __declspec(dllexport) RetailLayout5232D0 : public PriorSlots8 {
public:
    virtual ~RetailLayout5232D0();
};
class __declspec(dllexport) RetailLayout523320 : public PriorSlots8 {
public:
    virtual ~RetailLayout523320();
};
class __declspec(dllexport) RetailLayout523370 : public PriorSlots8 {
public:
    virtual ~RetailLayout523370();
};
class __declspec(dllexport) RetailLayout5233C0 : public PriorSlots8 {
public:
    virtual ~RetailLayout5233C0();
};
// Dialog
class __declspec(dllexport) RetailLayout523410 : public PriorSlots39 {
public:
    virtual ~RetailLayout523410();
};
// Button
class __declspec(dllexport) RetailLayout523500 : public PriorSlots39 {
public:
    virtual ~RetailLayout523500();
};
// Entry
class __declspec(dllexport) RetailLayout5235F0 : public PriorSlots39 {
public:
    virtual ~RetailLayout5235F0();
};
// Radio
class __declspec(dllexport) RetailLayout5236D0 : public PriorSlots39 {
public:
    virtual ~RetailLayout5236D0();
};
// Checkbox
class __declspec(dllexport) RetailLayout5237B8 : public PriorSlots39 {
public:
    virtual ~RetailLayout5237B8();
};
// VScroll
class __declspec(dllexport) RetailLayout523898 : public PriorSlots39 {
public:
    virtual ~RetailLayout523898();
};
// ComboBox
class __declspec(dllexport) RetailLayout523978 : public PriorSlots39 {
public:
    virtual ~RetailLayout523978();
};
// ListBox
class __declspec(dllexport) RetailLayout523A58 : public PriorSlots39 {
public:
    virtual ~RetailLayout523A58();
};
// MsgBox
class __declspec(dllexport) RetailLayout523B38 : public PriorSlots39 {
public:
    virtual ~RetailLayout523B38();
};
// HScroll
class __declspec(dllexport) RetailLayout523CF8 : public PriorSlots39 {
public:
    virtual ~RetailLayout523CF8();
};
