#pragma pack(1)
#if RETAIL_ROUTINE == 0x465a9d
struct LetterSet
{
    char pad[0x155];
    unsigned char letters[27], sequence[8];
    int count;
    void Sort();
    void Check();
};
void LetterSet::Sort()
{
    unsigned char *a, *b, c, d;
    if (letters[0])
    {
        c = 1;
        while (c)
        {
            c = 0;
            a = letters;
            for (b = a + 1; *b; ++a, ++b)
            {
                if (*b < *a)
                {
                    d = *b;
                    *b = *a;
                    *a = d;
                    c = 1;
                }
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4644fc
extern "C" unsigned strlen(const char *);
extern "C" void *memchr(const void *, int, unsigned);
#pragma intrinsic(strlen)
struct LetterSet
{
    char pad[0x155];
    unsigned char letters[27], sequence[8];
    int count;
    void Sort();
    void Check();
};
void LetterSet::Check()
{
    unsigned char *a = sequence;
    int c = strlen((char *)letters);
    int b;
    for (b = 0; b < count; ++b)
    {
        if (*a && !memchr(letters, *a, c))
            *a = *letters;
        ++a;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f49a8
struct ChannelMask
{
    int shift, bits;
    unsigned short range;
};
extern "C" void describeChannel(ChannelMask *field, unsigned mask)
{
    int i = 32;
    unsigned j = mask;
    int k;
    field->bits = 0;
    for (k = 0; k < i; ++k)
    {
        field->bits = field->bits + (j & 1);
        j >>= 1;
    }
    field->range = 1 << (field->bits + 1);
    field->shift = 0;
    j = mask;
    while (j)
    {
        ++field->shift;
        j >>= 1;
    }
    field->shift -= field->bits;
    return;
}
#endif
