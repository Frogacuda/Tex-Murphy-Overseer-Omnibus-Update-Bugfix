struct RetailPair {
    int first, second;
    RetailPair();
};

struct RetailTransform {
    float components[12];
    RetailTransform();
};

RetailPair pairs581AA8[400];
RetailPair pairs580820[400];
RetailPair pairs57B9B0[16];
RetailPair pairs57BB20[16];
RetailPair pairs57BA30[16];
RetailTransform transforms58A768[104];
RetailTransform transforms5893E8[104];
RetailPair::RetailPair() { first = second = 0; }

struct RetailBounds {
    int left, top, right, bottom;
    RetailBounds();
};
RetailBounds::RetailBounds() { left = top = right = bottom = 0; }

extern "C" void* allocateBuffer(unsigned);
struct RetailBuffer {
    void* data;
    int index, size;
    RetailBuffer();
};
RetailBuffer::RetailBuffer() { data = allocateBuffer(2048); index = -1; size = 0; }

struct RetailRecord4F2AD1 {
    char prefix[72];
    int count, position;
    void* source;
    RetailRecord4F2AD1(void*);
};
RetailRecord4F2AD1::RetailRecord4F2AD1(void* value) { count = 0; position = 0; source = value; }

struct RetailRange {
    int first, last, count;
    RetailRange();
};
RetailRange::RetailRange() { first = -1; last = -1; count = 0; }

struct RetailRecord4F2190 { RetailRecord4F2190(); };
struct RetailRecord4F2B1F { RetailRecord4F2B1F(); };
struct RetailRecord4F8EC0 { RetailRecord4F8EC0(); };
struct RetailRecord5032D0 { RetailRecord5032D0(); };
RetailRecord4F2190::RetailRecord4F2190() {}
RetailRecord4F2B1F::RetailRecord4F2B1F() {}
RetailRecord4F8EC0::RetailRecord4F8EC0() {}
RetailRecord5032D0::RetailRecord5032D0() {}


