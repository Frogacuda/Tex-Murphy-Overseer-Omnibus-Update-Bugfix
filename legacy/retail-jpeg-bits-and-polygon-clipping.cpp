#pragma pack(1)
#if RETAIL_ROUTINE == 0x4e7bd7
#define BIG16(v) ((((unsigned)(v) >> 8) & 255) + ((v) << 8))
extern "C" void *memcpy(void *, const void *, unsigned);
struct Counts
{
    unsigned char v[16];
};
struct HuffTable
{
    unsigned char counts[17], values[256], data[0x6e1 - 273];
};
struct JpegReader
{
    int reserved;
    unsigned char *cursor;
    char gap[0x86 - 8];
    HuffTable dc[2], ac[2];
    char rest[0x1e26 - 0x86 - 4 * 0x6e1];
    int error;
    void Huffman();
};
void JpegReader::Huffman()
{
    int selected;
    int segmentBytes;
    HuffTable *destination;
    unsigned short sum;
    int level;
    segmentBytes = 0;
    sum = *(unsigned short *)cursor;
    cursor += 2;
    sum = BIG16(sum);
    sum -= 2;
    while (sum > 0)
    {
        (unsigned char &)segmentBytes = *cursor++;
        if (segmentBytes & 16)
        {
            segmentBytes -= 16;
            destination = &ac[segmentBytes];
        }
        else
            destination = &dc[segmentBytes];
        if (segmentBytes > 1)
        {
            error = 7;
            return;
        }
        destination->counts[0] = 0;
        level = 0;
        *(Counts *)(destination->counts + 1) = *(Counts *)cursor;
        cursor += 16;
        for (selected = 1; selected <= 16; selected++)
            level += destination->counts[selected];
        sum -= 17;
        if (level > 256 || sum < level)
        {
            error = 8;
            return;
        }
        memcpy(destination->values, cursor, level);
        cursor += level;
        sum -= level;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e8208
extern "C" void *memcpy(void *, const void *, unsigned);
struct JpegReader
{
    int reserved;
    unsigned char *cursor;
    char gap[0x1e0a - 8];
    unsigned bits, available, unused, marker, atMarker;
    int ReadBits(int);
    unsigned TakeBits(unsigned, unsigned, unsigned);
};
int JpegReader::ReadBits(int n)
{
    struct
    {
        unsigned result, need;
        int got;
        unsigned char next;
    } f;
    f.result = 0;
    f.need = n;
    f.next = 0;
    if (available < f.need)
    {
        f.result = TakeBits(0, bits, available);
        f.need -= available;
        bits = 0;
        available = 0;
        do
        {
            memcpy(&bits, cursor++, 1);
            f.got = 8;
            if (!f.got)
            {
                bits <<= 24 - available;
                break;
            }
            else
                available += f.got;
            if ((bits & 255) == 255)
            {
                f.next = *cursor++;
                if (f.next && (f.next == marker || f.next == 217))
                {
                    marker++;
                    marker &= 247;
                    available -= 8;
                    bits >>= 8;
                    atMarker = 1;
                    bits <<= 32 - available;
                    available = 64;
                    break;
                }
            }
            bits <<= 8;
        } while (available < 24);
    }
    f.result = TakeBits(f.result, bits, f.need);
    bits <<= f.need;
    available -= f.need;
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x504881
extern "C" void *memcpy(void *, const void *, unsigned);
struct Vertex
{
    float x, y, z, w, u, v;
    char extra[24];
};
struct Plane
{
    float x, y, z, d;
};
extern "C" float PlaneDot(Vertex *, Plane *);
extern "C" int ClipPolygon(Vertex **dest, Vertex **source, int n, Plane *p)
{
    struct
    {
        float d0;
        int in1;
        Vertex *a;
    } left;
    int nVertex;
    struct
    {
        Vertex *out;
        int in0;
        Vertex *b;
        int filled;
        float d1, t;
    } b;
    b.filled = 0;
    left.a = *source;
    b.out = *dest;
    left.d0 = PlaneDot(left.a, p);
    if (left.d0 >= p->d)
        b.in0 = 1;
    else
        b.in0 = 0;
    for (nVertex = 0; nVertex < n; nVertex++)
    {
        if (nVertex + 1 >= n)
            b.b = *source;
        else
            b.b = left.a + 1;
        if (b.in0)
        {
            memcpy(b.out, left.a, sizeof(Vertex));
            b.out++;
            b.filled++;
        }
        b.d1 = PlaneDot(b.b, p);
        if (b.d1 >= p->d)
            left.in1 = 1;
        else
            left.in1 = 0;
        if (left.in1 + 0 != b.in0)
        {
            b.t = (p->d - left.d0) / (b.d1 - left.d0);
            b.out->x = (b.b->x - left.a->x) * b.t + left.a->x;
            b.out->y = (b.b->y - left.a->y) * b.t + left.a->y;
            b.out->z = (b.b->z - left.a->z) * b.t + left.a->z;
            b.out->u = (b.b->u - left.a->u) * b.t + left.a->u;
            b.out->v = (b.b->v - left.a->v) * b.t + left.a->v;
            b.out++;
            b.filled++;
        }
        left.d0 = b.d1;
        b.in0 = left.in1;
        left.a++;
    }
    return b.filled;
}
#endif
