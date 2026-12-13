#pragma pack(1)
struct ThreeBytes { unsigned char bytes[3]; };
struct PairedTriples {
    char prefix[0x50];
    ThreeBytes first, second;
    void setSecond(ThreeBytes);
    void getSecond(ThreeBytes*);
    void setFirst(ThreeBytes);
    void getFirst(ThreeBytes*);
};
void PairedTriples::setSecond(ThreeBytes value) { second = value; }
void PairedTriples::getSecond(ThreeBytes* out) { *out = second; }
void PairedTriples::setFirst(ThreeBytes value) { first = value; }
void PairedTriples::getFirst(ThreeBytes* out) { *out = first; }


struct ScaledRecord { char prefix[0x53c]; int scale; void update(); void halve(); };
void ScaledRecord::halve() { update(); scale /= 2; }

struct EmptyBase { EmptyBase() {} };
struct Record5032f0 : EmptyBase { Record5032f0(); };
struct Record503310 : EmptyBase { Record503310(); };
struct Record506360 : EmptyBase { Record506360(); };
Record5032f0::Record5032f0() {}
Record503310::Record503310() {}
Record506360::Record506360() {}

struct ByteCursor { unsigned char* address; };
struct ByteRaster { virtual ByteCursor retreat(ByteCursor, int); };
ByteCursor ByteRaster::retreat(ByteCursor pos, int count) {
    pos.address -= count;
    return pos;
}

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
extern "C" double vectorMagnitude(double x, double y) { return sqrt(y*y + x*x); }
