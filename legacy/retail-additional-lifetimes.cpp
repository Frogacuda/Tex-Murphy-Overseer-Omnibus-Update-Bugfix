extern "C" unsigned char surfaceTable[];
#pragma pack(1)
extern "C" int value0041f180_00533238;
struct Base0041f180 {
    Base0041f180(int arg1, int arg2, int arg3);
    virtual ~Base0041f180();
};
struct View0041f180 : Base0041f180 {
    char padding257[253];
    int field257;
    virtual ~View0041f180();
    View0041f180(int arg1);
};
View0041f180::View0041f180(int arg1) : Base0041f180(1035, 0, 0)
{
    field257 = value0041f180_00533238;
}

struct Base0041f412 {
    Base0041f412(int arg1, int arg2, int arg3);
    virtual ~Base0041f412();
};
struct View0041f412 : Base0041f412 {
    char padding269[265];
    int field269;
    void invoke004BABD8();
    virtual ~View0041f412();
    View0041f412(int arg1);
};
View0041f412::View0041f412(int arg1) : Base0041f412(1010, 0, 0)
{
    invoke004BABD8();
    field269 = -1;
}

struct Base0041f941 {
    Base0041f941(int arg1, int arg2, int arg3);
    virtual ~Base0041f941();
};
struct View0041f941 : Base0041f941 {
    char padding261[257];
    int field261;
    void invoke004BABD8();
    virtual ~View0041f941();
    View0041f941(int arg1);
};
View0041f941::View0041f941(int arg1) : Base0041f941(1009, 0, 0)
{
    invoke004BABD8();
    field261 = -1;
}

struct Base00442a12 {
    Base00442a12(int arg1, int arg2, int arg3);
    virtual ~Base00442a12();
};
struct View00442a12 : Base00442a12 {
    char padding257[253];
    int field257;
    int field261;
    int field265;
    int field269;
    int field273;
    char padding533[256];
    int field533;
    int field537;
    int field541;
    void invoke004B8B08(int arg1);
    void invoke004BABD8();
    virtual ~View00442a12();
    View00442a12(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9);
};
View00442a12::View00442a12(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9) : Base00442a12(1011, 0, 0)
{
    field257 = arg8;
    invoke004B8B08(arg1);
    invoke004BABD8();
    field537 = arg7;
    field261 = arg2;
    field265 = arg3;
    field269 = arg4;
    field273 = arg5;
    field533 = arg6;
    field541 = arg9;
}

struct Base004452cc {
    virtual ~Base004452cc();
};
struct View004452cc : Base004452cc {
    void invoke004B8DB2(int arg1);
    ~View004452cc();
};
View004452cc::~View004452cc()
{
    invoke004B8DB2(1);
}

struct Base00445710 {
    Base00445710(int arg1);
    virtual ~Base00445710();
};
struct View00445710 : Base00445710 {
    virtual ~View00445710();
    View00445710();
};
View00445710::View00445710() : Base00445710(0)
{
}

struct Base00463d90 {
    Base00463d90(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
    virtual ~Base00463d90();
};
struct View00463d90 : Base00463d90 {
    virtual ~View00463d90();
    View00463d90(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
};
View00463d90::View00463d90(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7) : Base00463d90(arg1, arg2, arg3, arg4, arg5, arg6, arg7)
{
}

struct Base00463e1d {
    Base00463e1d(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
    virtual ~Base00463e1d();
};
struct View00463e1d : Base00463e1d {
    virtual ~View00463e1d();
    View00463e1d(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
};
View00463e1d::View00463e1d(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7) : Base00463e1d(arg1, arg2, arg3, arg4, arg5, arg6, arg7)
{
}

struct Base00468f00 {
    Base00468f00(int arg1);
    virtual ~Base00468f00();
};
struct View00468f00 : Base00468f00 {
    char padding5419[5415];
    int field5419;
    int field5423;
    int field5427;
    virtual ~View00468f00();
    View00468f00();
};
View00468f00::View00468f00() : Base00468f00(8)
{
    field5419 = -1;
    field5423 = 0;
    field5427 = -1;
}

struct Base00475ee0 {
    Base00475ee0(int arg1, int arg2, int arg3);
    virtual ~Base00475ee0();
};
struct View00475ee0 : Base00475ee0 {
    void invoke004BE9A4();
    virtual ~View00475ee0();
    View00475ee0();
};
View00475ee0::View00475ee0() : Base00475ee0(1002, 0, 0)
{
    invoke004BE9A4();
}

struct Base00487550 {
    Base00487550(int arg1);
    virtual ~Base00487550();
};
struct View00487550 : Base00487550 {
    virtual ~View00487550();
    View00487550();
};
View00487550::View00487550() : Base00487550(11)
{
}

struct Base00494e98 {
    virtual ~Base00494e98();
};
struct View00494e98 : Base00494e98 {
    void invoke00495047();
    ~View00494e98();
};
View00494e98::~View00494e98()
{
    invoke00495047();
}

struct Base004b7cf0 {
    Base004b7cf0(int arg1, int arg2, int arg3);
    virtual ~Base004b7cf0();
};
struct View004b7cf0 : Base004b7cf0 {
    char padding136[132];
    int field136;
    void invoke0049DA66(int arg1, int arg2);
    virtual ~View004b7cf0();
    View004b7cf0(int arg1, int arg2);
};
View004b7cf0::View004b7cf0(int arg1, int arg2) : Base004b7cf0(arg1, arg2, 1)
{
    field136 = (int)surfaceTable;
    invoke0049DA66(0, -1);
}

struct Base004b7d84 {
    Base004b7d84(int arg1, int arg2, int arg3, int arg4);
    virtual ~Base004b7d84();
};
struct View004b7d84 : Base004b7d84 {
    char padding136[132];
    int field136;
    void invoke0049DA66(int arg1, int arg2);
    virtual ~View004b7d84();
    View004b7d84(int arg1, int arg2, int arg3);
};
View004b7d84::View004b7d84(int arg1, int arg2, int arg3) : Base004b7d84(arg1, arg2, 1, arg3)
{
    field136 = (int)surfaceTable;
    invoke0049DA66(0, -1);
}

struct Base004b7e1c {
    Base004b7e1c(int arg1, int arg2, int arg3, int arg4, int arg5);
    virtual ~Base004b7e1c();
};
struct View004b7e1c : Base004b7e1c {
    char padding136[132];
    int field136;
    void invoke0049DA66(int arg1, int arg2);
    virtual ~View004b7e1c();
    View004b7e1c(int arg1, int arg2, int arg3, int arg4);
};
View004b7e1c::View004b7e1c(int arg1, int arg2, int arg3, int arg4) : Base004b7e1c(arg1, arg2, 1, arg3, arg4)
{
    field136 = (int)surfaceTable;
    invoke0049DA66(0, -1);
}

struct Base004b7eb8 {
    Base004b7eb8(int arg1);
    virtual ~Base004b7eb8();
};
struct View004b7eb8 : Base004b7eb8 {
    char padding136[132];
    int field136;
    void invoke0049DA66(int arg1, int arg2);
    virtual ~View004b7eb8();
    View004b7eb8(int arg1);
};
View004b7eb8::View004b7eb8(int arg1) : Base004b7eb8(arg1)
{
    field136 = (int)surfaceTable;
    invoke0049DA66(0, -1);
}

struct Base004b7f46 {
    Base004b7f46(int arg1);
    virtual ~Base004b7f46();
};
struct View004b7f46 : Base004b7f46 {
    char padding136[132];
    int field136;
    void invoke0049DA66(int arg1, int arg2);
    virtual ~View004b7f46();
    View004b7f46(int arg1);
};
View004b7f46::View004b7f46(int arg1) : Base004b7f46(arg1)
{
    field136 = (int)surfaceTable;
    invoke0049DA66(0, -1);
}

struct Base004ec2fd {
    Base004ec2fd(int arg1, int arg2);
    ~Base004ec2fd();
};
struct View004ec2fd : Base004ec2fd {
    char padding16604[16604];
    int field16604;
    char padding24800[8192];
    int field24800;
    View004ec2fd(int arg1, int arg2);
};
View004ec2fd::View004ec2fd(int arg1, int arg2) : Base004ec2fd(arg1, arg2)
{
    field24800 = 0;
    field16604 = 0;
}

struct Base004f923b {
    virtual ~Base004f923b();
};
struct View004f923b : Base004f923b {
    void invoke004F92AB();
    ~View004f923b();
};
View004f923b::~View004f923b()
{
    invoke004F92AB();
}

struct Base005078b1 {
    Base005078b1();
    ~Base005078b1();
};
struct View005078b1 : Base005078b1 {
    char padding36[36];
    int field36;
    int field40;
    char padding56[12];
    int field56;
    int field60;
    int field64;
    View005078b1();
};
View005078b1::View005078b1() : Base005078b1()
{
    field36 = 0;
    field40 = 0;
    field64 = 0;
    field60 = field64;
    field56 = field60;
}

