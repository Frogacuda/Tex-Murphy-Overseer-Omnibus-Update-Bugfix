#pragma pack(1)
#if RETAIL_ROUTINE == 0x508aa6
struct Vec3
{
    float x, y, z;
    Vec3()
    {
    }
};
extern "C" Vec3 transformPosition(const Vec3 *in, const float *m)
{
    Vec3 v;
    v.x = m[0] * in->x + (((const volatile float &)m[4]) * in->y + ((const volatile float &)m[8]) * in->z) + m[12];
    v.y = m[1] * in->x + ((double)(m[5] * in->y) + m[9] * in->z) + m[13];
    v.z = m[2] * in->x + (((const volatile float &)m[6]) * in->y + (double)(((const volatile float &)m[10]) * in->z)) +
          m[14];
    return v;
}
#endif

#if RETAIL_ROUTINE == 0x41ed09
struct SizeSettings
{
    char pad[0x121];
    int level;
    int Level()
    {
        return level;
    }
    void Set(const int &value)
    {
        if (value >= 0 && value <= 8)
            level = value;
        return;
    }
    void Dimensions(int *, int *, int *, int *);
};
struct SizeRenderer
{
    void Apply(int, int, int, int);
};
struct SizeCanvas
{
    char pad[8];
    int width;
    int Width()
    {
        return width;
    }
};
struct ScreenService
{
    char pad[28];
    SizeCanvas *canvas;
    SizeCanvas *Canvas()
    {
        return canvas;
    }
};
extern "C" ScreenService *screenService;
extern "C" SizeSettings *sizeSettings;
extern "C" SizeRenderer *sizeRenderer;
struct ScreenSize
{
    void Smaller();
    void Larger();
};
void ScreenSize::Larger()
{
    int height;
    struct
    {
        int top, left, level, available, width;
    } region1;
    region1.available = screenService->Canvas()->Width();
    region1.level = sizeSettings->Level();
    ++region1.level;
    if (region1.level > 8)
        region1.level = 8;
    sizeSettings->Set(region1.level);
    sizeSettings->Dimensions(&region1.left, &region1.top, &region1.width, &height);
    if (region1.available < region1.width)
    {
        --region1.level;
        sizeSettings->Set(region1.level);
        sizeSettings->Dimensions(&region1.left, &region1.top, &region1.width, &height);
    }
    sizeRenderer->Apply(region1.left, region1.top, height, region1.width);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fdb60
struct Dimensions
{
    int height, width, stride;
};
extern "C" void paintChecker16(unsigned char *dest, Dimensions size, int mask)
{
    struct
    {
        unsigned char *pixels;
        unsigned short light;
        short pad1;
    } state;
    int column;
    struct
    {
        int index;
        unsigned short *current;
    } fill;
    struct
    {
        int pixelSize;
        int y;
        unsigned short dark;
        short pad2;
    } rowData;
    rowData.dark = 0x7fff;
    state.light = 15;
    if (mask)
    {
        rowData.dark = 0xfffe;
        state.light = 240;
    }
    rowData.pixelSize = 2;
    state.pixels = dest;
    for (rowData.y = 0; size.height > rowData.y; ++rowData.y)
    {
        for (column = 0; size.width > column; ++column)
        {
            fill.index = column + (rowData.y % 2);
            fill.current = (unsigned short *)state.pixels;
            if (fill.index % 2)
            {
                *fill.current = rowData.dark;
                state.pixels += 2;
            }
            else
            {
                *fill.current = state.light;
                state.pixels += 2;
            }
        }
        state.pixels += size.stride - (size.width * rowData.pixelSize);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44641b
static inline void finishInlineOperation()
{
    return;
}
struct Frame44641b
{
    unsigned local432;
    unsigned local428;
    unsigned local424;
    unsigned local420;
    unsigned char unused20[139];
    unsigned char local277;
    unsigned local276;
    unsigned local272;
    unsigned char unused168[32];
    unsigned local236;
    unsigned char unused204[96];
    unsigned local136;
    unsigned char unused304[32];
    unsigned local100;
    unsigned char tail[96];
};
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy)
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
extern "C" unsigned char data0044641b_532088[];
extern "C" unsigned char data0044641b_533244[];
extern "C" unsigned char data0044641b_532090[];
extern "C" unsigned char data0044641b_55b718[];
struct Target0044641b_004C9701
{
    unsigned ReadEntry0044641b(unsigned, unsigned);
};
struct Target0044641b_004D35AA
{
    unsigned GetString0044641b(unsigned, unsigned, unsigned);
};
struct Target0044641b_004BAA41
{
    unsigned MessageBox0044641b(unsigned, unsigned, unsigned);
};
struct Target0044641b_0048BDA2
{
    unsigned WriteSave0044641b(unsigned, unsigned);
};
struct Field0044641b_4_unsigned
{
    char prefix[4];
    unsigned value;
};
struct SavedGame
{
    char bytes[101];
};
extern "C" SavedGame savedGame;
extern "C" unsigned global0044641b_0053321C;
extern "C" unsigned global0044641b_00533214;
extern "C" unsigned ParseSlotNumber0044641b(unsigned);
extern "C" unsigned FormatText0044641b(unsigned, unsigned, unsigned);
extern "C" unsigned ChangeDirectory0044641b(unsigned);
extern "C" unsigned FileStatus0044641b(unsigned, unsigned);
struct SaveDialog
{
    unsigned GetDlgItem0044641b(unsigned);
    unsigned SaveSlot();
};
unsigned SaveDialog::SaveSlot()
{
    Frame44641b frame;
    frame.local428 = GetDlgItem0044641b(2023);
    ((Target0044641b_004C9701 *)(frame.local428))->ReadEntry0044641b((unsigned)&(frame.local100), 4);
    if (*(unsigned char *)&frame.local100 == 0)
    {
        frame.local432 = 0;
    }
    else
    {
        frame.local432 = ParseSlotNumber0044641b((unsigned)&(frame.local100));
    }
    finishInlineOperation();
    strcpy((char *)((unsigned)&(frame.local136)), (const char *)((unsigned)(&savedGame.bytes[1])));
    frame.local424 = strlen((const char *)((unsigned)&(frame.local136)));
    FormatText0044641b((unsigned)&(*(unsigned *)((unsigned char *)&(frame.local136) + (frame.local424) * 1)),
                       (unsigned)data0044641b_532088, frame.local432);
    frame.local276 = 6;
    if (ChangeDirectory0044641b((unsigned)data0044641b_533244) == 0)
    {
        if (FileStatus0044641b((unsigned)&(frame.local136), (unsigned)&(frame.local272)) == 0)
        {
            FormatText0044641b((unsigned)&(frame.local100),
                               ((Target0044641b_004D35AA *)(global0044641b_0053321C))
                                   ->GetString0044641b(20, (unsigned)&(frame.local236), 100),
                               (unsigned)&(frame.local136));
            finishInlineOperation();
            frame.local276 =
                ((Target0044641b_004BAA41 *)(((Field0044641b_4_unsigned *)(global0044641b_00533214))->value))
                    ->MessageBox0044641b((unsigned)&(frame.local100),
                                         ((Target0044641b_004D35AA *)(global0044641b_0053321C))
                                             ->GetString0044641b(15, (unsigned)&(frame.local236), 100),
                                         4);
        }
        ChangeDirectory0044641b((unsigned)data0044641b_532090);
    }
    if (frame.local276 == 6)
    {
        frame.local428 = GetDlgItem0044641b(2007);
        ((Target0044641b_004C9701 *)(frame.local428))->ReadEntry0044641b((unsigned)&(frame.local420), 144);
        frame.local277 = 0;
        ((Target0044641b_0048BDA2 *)((unsigned)data0044641b_55b718))
            ->WriteSave0044641b((unsigned)&(frame.local136), (unsigned)&(frame.local420));
        return (unsigned)(0);
    }
    return (unsigned)(0xffffffffu);
}

#endif

#if RETAIL_ROUTINE == 0x414861
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
static inline void finishInlineOperation()
{
    return;
}
struct Frame414861
{
    unsigned local216;
    unsigned char unused8[96];
    unsigned local116;
    unsigned char unused108[96];
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data00414861_52f874[];
struct Target00414861_004D35AA
{
    unsigned GetString00414861(unsigned, unsigned, unsigned);
};
struct Target00414861_004BAA41
{
    unsigned MessageBox00414861(unsigned, unsigned, unsigned);
};
struct Field00414861_16_unsigned
{
    char prefix[16];
    unsigned value;
};
struct Field00414861_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct Field00414861_4_unsignedshort
{
    char prefix[4];
    unsigned short value;
};
struct Field00414861_4_unsigned
{
    char prefix[4];
    unsigned value;
};
extern "C" unsigned global00414861_0053321C;
extern "C" unsigned global00414861_00533214;
extern "C" unsigned FindCharacter00414861(unsigned, unsigned);
extern "C" unsigned FormatText00414861(unsigned, unsigned, unsigned);
struct OffsetDirectory
{
    unsigned SelectEntry(unsigned arg1, unsigned arg2);
};
unsigned OffsetDirectory::SelectEntry(unsigned arg1, unsigned arg2)
{
    Frame414861 frame;
    if ((int)(short)(*(unsigned short *)(((Field00414861_16_unsigned *)(this))->value)) > (int)arg1)
    {
        frame.local16 = (((Field00414861_16_unsigned *)(this))->value + 16);
        *(unsigned short *)&frame.local8 = (unsigned short)(*(unsigned short *)(frame.local16 + (arg1) * 2));
        if ((frame.local8 & 65535) != 65535)
        {
            ((Field00414861_20_unsigned *)(this))->value =
                ((frame.local8 & 65535) + ((Field00414861_16_unsigned *)(this))->value);
            return (unsigned)(1);
        }
    }
    ((Field00414861_20_unsigned *)(this))->value = 0;
    if (*(unsigned char *)&arg2 != 0)
    {
        ((Target00414861_004D35AA *)(global00414861_0053321C))->GetString00414861(7, (unsigned)&(frame.local116), 100);
        frame.local4 = FindCharacter00414861((unsigned)&(frame.local116), 42);
        memset((void *)frame.local4, 32, 6);
        frame.local12 = FormatText00414861(frame.local4, (unsigned)data00414861_52f874, arg1);
        *(unsigned char *)(1 * frame.local12 + (frame.local4)) = 32;
        finishInlineOperation();
        ((Target00414861_004BAA41 *)(((Field00414861_4_unsigned *)(global00414861_00533214))->value))
            ->MessageBox00414861((unsigned)&(frame.local116),
                                 ((Target00414861_004D35AA *)(global00414861_0053321C))
                                     ->GetString00414861(6, (unsigned)&(frame.local216), 100),
                                 2);
        *(unsigned char *)(frame.local4) = 42;
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x45533b

static inline void finishInlineOperation()
{
    return;
}
struct Frame45533b
{
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target0045533b_004C976F
{
    unsigned SetEntry0045533b(unsigned, unsigned);
};
struct Dispatch0045533bSlot43Args0
{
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
    virtual unsigned invoke();
};
struct Target0045533b_004BAEDB
{
    unsigned SetOwnerDraw0045533b();
};
struct Target0045533b_004CE0B3
{
    unsigned fn0045533b_004CE0B3(unsigned);
};
struct Target0045533b_004CD701
{
    unsigned fn0045533b_004CD701();
};
struct Field0045533b_136_unsigned
{
    char prefix[136];
    unsigned value;
};
struct Field0045533b_585_unsignedchar
{
    char prefix[585];
    unsigned char value;
};
struct Field0045533b_212_unsigned
{
    char prefix[212];
    unsigned value;
};
struct Field0045533b_1537_unsigned
{
    char prefix[1537];
    unsigned value;
};
extern "C" unsigned global0045533b_00533214;
extern "C" unsigned char global0045533b_0055B8DF;
struct EntryDialog
{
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
    virtual unsigned slot41();
    virtual void slot42();
    virtual unsigned slot43();
    unsigned fn0045533b_0043EFC4();
    unsigned GetDlgItem0045533b(unsigned);
    unsigned fn0045533b_004554FD(unsigned);
    unsigned fn0045533b_004552BE(unsigned);
    unsigned fn0045533b_00454D00(unsigned);
    unsigned fn0045533b_00440605(unsigned, unsigned, unsigned);
    unsigned fn0045533b_00455ABE();
    void RefreshEntries();
};
void EntryDialog::RefreshEntries()
{
    Frame45533b frame;
    fn0045533b_0043EFC4();
    frame.local12 = 0;
    for (; (int)frame.local12 < (int)5; ++frame.local12)
    {
        frame.local4 = GetDlgItem0045533b((frame.local12 + 2350));
        ((Field0045533b_136_unsigned *)(frame.local4))->value = 25;
        finishInlineOperation();
        ((Target0045533b_004C976F *)(frame.local4))
            ->SetEntry0045533b(((frame.local12 * 26 + ((unsigned)this)) + 1399), 1);
        fn0045533b_004554FD(frame.local4);
        ((Dispatch0045533bSlot43Args0 *)(frame.local4))->invoke();
    }
    slot43();
    frame.local12 = 2700;
    for (; (int)frame.local12 < (int)2705; ++frame.local12)
    {
        frame.local8 = GetDlgItem0045533b(frame.local12);
        ((Target0045533b_004BAEDB *)(frame.local8))->SetOwnerDraw0045533b();
    }
    if (((unsigned char)(((Field0045533b_585_unsignedchar *)(((unsigned)this)))->value) & 1) == 0)
    {
        ((Target0045533b_004CE0B3 *)(((Field0045533b_212_unsigned *)(global0045533b_00533214))->value))
            ->fn0045533b_004CE0B3(1);
        slot41();
        fn0045533b_004552BE(((Field0045533b_1537_unsigned *)(((unsigned)this)))->value);
        fn0045533b_00454D00(((Field0045533b_1537_unsigned *)(((unsigned)this)))->value);
        fn0045533b_00440605(96, 15, 1);
        ((Field0045533b_585_unsignedchar *)(((unsigned)this)))->value =
            (unsigned char)(((unsigned char)(((Field0045533b_585_unsignedchar *)(((unsigned)this)))->value) | 1));
        ((Target0045533b_004CD701 *)(((Field0045533b_212_unsigned *)(global0045533b_00533214))->value))
            ->fn0045533b_004CD701();
    }
    else
    {
        slot41();
        fn0045533b_004552BE(((Field0045533b_1537_unsigned *)(((unsigned)this)))->value);
        fn0045533b_00454D00(((Field0045533b_1537_unsigned *)(((unsigned)this)))->value);
    }
    if (fn0045533b_00455ABE() != 0)
    {
        global0045533b_0055B8DF = 1;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x46fac4
struct Cell
{
    signed char depth;
    volatile unsigned short flags;
};
struct Field0046fac4_6663_unsigned
{
    char prefix[6663];
    unsigned value;
};
struct Field0046fac4_6651_unsigned
{
    char prefix[6651];
    unsigned value;
};
struct Field0046fac4_1_unsignedshort
{
    char prefix[1];
    unsigned short value;
};
struct Field0046fac4_6619_unsigned
{
    char prefix[6619];
    unsigned value;
};
struct Field0046fac4_6663_unsignedchar
{
    char prefix[6663];
    unsigned char value;
};
struct Field0046fac4_6627_unsignedshort
{
    char prefix[6627];
    unsigned short value;
};
struct Field0046fac4_6629_unsigned
{
    char prefix[6629];
    unsigned value;
};
struct Field0046fac4_6633_unsignedshort
{
    char prefix[6633];
    unsigned short value;
};
struct Field0046fac4_6635_unsigned
{
    char prefix[6635];
    unsigned value;
};
struct Field0046fac4_6639_unsignedshort
{
    char prefix[6639];
    unsigned short value;
};
struct Field0046fac4_6641_unsigned
{
    char prefix[6641];
    unsigned value;
};
struct Field0046fac4_6645_unsignedshort
{
    char prefix[6645];
    unsigned short value;
};
struct Field0046fac4_6647_unsigned
{
    char prefix[6647];
    unsigned value;
};
extern "C" unsigned global0046fac4_0055B2B8;
struct PathSearch
{
    unsigned fn0046fac4_0046F72C(unsigned);
    unsigned VisitNeighbor0046fac4(unsigned);
    void VisitCell(unsigned arg1);
};
void PathSearch::VisitCell(unsigned arg1)
{
    if ((int)(((Field0046fac4_6663_unsigned *)(this))->value + 1) >=
        (int)*(unsigned *)(((Field0046fac4_6651_unsigned *)(this))->value))
    {
        return;
    }
    if (((int)(((Cell *)arg1)->flags) & 32) != 0)
    {
        if ((int)(signed char)(*(unsigned char *)(arg1)) <= (int)((Field0046fac4_6663_unsigned *)(this))->value)
        {
            return;
        }
    }
    *(unsigned *)(((Field0046fac4_6619_unsigned *)(this))->value) = arg1;
    ((Field0046fac4_6619_unsigned *)(this))->value += 4;
    *(unsigned char *)(arg1) = (unsigned char)(((Field0046fac4_6663_unsignedchar *)(this))->value);
    ++((Field0046fac4_6663_unsigned *)(this))->value;
    ((Cell *)arg1)->flags |= 32;
    ++global0046fac4_0055B2B8;
    if (((int)(((Cell *)arg1)->flags) & 16) != 0)
    {
        fn0046fac4_0046F72C(arg1);
    }
    if ((((Cell *)arg1)->flags & ((Field0046fac4_6627_unsignedshort *)(this))->value) != 0)
    {
        VisitNeighbor0046fac4(((((Field0046fac4_6629_unsigned *)(this))->value * 3) + arg1));
    }
    if ((((Cell *)arg1)->flags & ((Field0046fac4_6633_unsignedshort *)(this))->value) != 0)
    {
        VisitNeighbor0046fac4(((((Field0046fac4_6635_unsigned *)(this))->value * 3) + arg1));
    }
    if ((((Cell *)arg1)->flags & ((Field0046fac4_6639_unsignedshort *)(this))->value) != 0)
    {
        VisitNeighbor0046fac4(((((Field0046fac4_6641_unsigned *)(this))->value * 3) + arg1));
    }
    if ((((Cell *)arg1)->flags & ((Field0046fac4_6645_unsignedshort *)(this))->value) != 0)
    {
        VisitNeighbor0046fac4(((((Field0046fac4_6647_unsigned *)(this))->value * 3) + arg1));
    }
    ((Field0046fac4_6619_unsigned *)(this))->value -= 4;
    --((Field0046fac4_6663_unsigned *)(this))->value;
}

#endif

#if RETAIL_ROUTINE == 0x4237b1
struct Frame4237b1
{
    unsigned local24;
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Field004237b1_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field004237b1_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct Field004237b1_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field004237b1_4_unsigned
{
    char prefix[4];
    unsigned value;
};
struct Field004237b1_24_unsigned
{
    char prefix[24];
    unsigned value;
};
struct Field004237b1_16_unsigned
{
    char prefix[16];
    unsigned value;
};
extern "C" unsigned global004237b1_0052FFE4;
extern "C" unsigned global004237b1_0052FFFC;
extern "C" unsigned fn004237b1_00423754(unsigned, unsigned);
extern "C" unsigned operation004237b1Result(unsigned arg1, unsigned arg2)
{
    Frame4237b1 frame;
    ++global004237b1_0052FFE4;
    frame.local24 = arg2;
    arg2 += 3;
    frame.local24 = arg2;
    if ((((Field004237b1_12_unsigned *)(arg1))->value - ((Field004237b1_20_unsigned *)(arg1))->value) <
        ((frame.local24 * 1) + 16))
    {
        return (unsigned)(0);
    }
    if (((Field004237b1_8_unsigned *)(arg1))->value != 0)
    {
        frame.local8 = ((Field004237b1_8_unsigned *)(arg1))->value;
    }
    else
    {
        frame.local8 = *(unsigned *)(arg1);
    }
    if ((frame.local24 & 3) != 0)
    {
        frame.local24 += (4 - (frame.local24 & 3));
    }
    global004237b1_0052FFFC += frame.local24;
block423837:;
    if (((Field004237b1_4_unsigned *)(arg1))->value > frame.local8)
    {
        if (((Field004237b1_8_unsigned *)(frame.local8))->value == 0)
        {
            if (((Field004237b1_12_unsigned *)(frame.local8))->value >= frame.local24)
            {
                if (((frame.local24 * 1) + 80) >= ((Field004237b1_12_unsigned *)(frame.local8))->value)
                {
                    if (((Field004237b1_8_unsigned *)(arg1))->value == frame.local8)
                    {
                        ((Field004237b1_8_unsigned *)(arg1))->value =
                            fn004237b1_00423754(arg1, ((Field004237b1_8_unsigned *)(arg1))->value);
                    }
                    ((Field004237b1_8_unsigned *)(frame.local8))->value = 0xed0c11a0u;
                    ((Field004237b1_4_unsigned *)(frame.local8))->value = frame.local4;
                    ((Field004237b1_20_unsigned *)(arg1))->value +=
                        ((((Field004237b1_12_unsigned *)(frame.local8))->value * 1) + 20);
                    ++((Field004237b1_24_unsigned *)(arg1))->value;
                    frame.local12 = ((frame.local8 * 1) + 20);
                    return (unsigned)(((frame.local8 * 1) + 20));
                }
                else
                {
                    frame.local20 = (((((Field004237b1_12_unsigned *)(frame.local8))->value * 1) + frame.local8) + 20);
                    frame.local16 = (((frame.local24 * 1) + frame.local8) + 20);
                    *(unsigned *)(frame.local16) = 0xbebaad1bu;
                    ((Field004237b1_8_unsigned *)(frame.local16))->value = 0;
                    ((Field004237b1_12_unsigned *)(frame.local16))->value =
                        ((((Field004237b1_12_unsigned *)(frame.local8))->value - frame.local24) - 20);
                    ((Field004237b1_16_unsigned *)(frame.local16))->value = ((frame.local24 * 1) + 20);
                    ((Field004237b1_8_unsigned *)(arg1))->value = frame.local16;
                    if (((Field004237b1_4_unsigned *)(arg1))->value > frame.local20)
                    {
                        ((Field004237b1_16_unsigned *)(frame.local20))->value =
                            ((((Field004237b1_12_unsigned *)(frame.local16))->value * 1) + 20);
                    }
                    ((Field004237b1_8_unsigned *)(frame.local8))->value = 0xed0c11a0u;
                    ((Field004237b1_4_unsigned *)(frame.local8))->value = frame.local4;
                    ((Field004237b1_12_unsigned *)(frame.local8))->value = frame.local24;
                    ((Field004237b1_20_unsigned *)(arg1))->value += ((frame.local24 * 1) + 20);
                    ++((Field004237b1_24_unsigned *)(arg1))->value;
                    frame.local12 = ((frame.local8 * 1) + 20);
                    return (unsigned)(((frame.local8 * 1) + 20));
                }
            }
        }
        frame.local8 += ((((Field004237b1_12_unsigned *)(frame.local8))->value * 1) + 20);
        goto block423837;
    }
    ((Field004237b1_8_unsigned *)(arg1))->value = 0;
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x4635d3
static inline void finishInlineOperation()
{
    return;
}
extern "C" unsigned char data004635d3_55b718[];
struct Field004635d3_2_unsignedshort
{
    char prefix[2];
    unsigned short value;
};
struct Indexed004635d3_10_unsigned
{
    char prefix[10];
    unsigned value[1];
};
struct RetailRecord004635d3
{
    void operation004635d3Void(unsigned arg1);
};
void RetailRecord004635d3::operation004635d3Void(unsigned arg1)
{
    unsigned local12;
    unsigned local20;
    unsigned local16;
    unsigned local24;
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    local24 = ((unsigned)data004635d3_55b718 + 1895);
    local16 = (short)(*(unsigned short *)(local24));
    local8 = ((short)(((Field004635d3_2_unsignedshort *)(local24))->value) + arg1);
    local20 = (unsigned)&((unsigned short *)((char *)local24 + 10))[local8];
    local12 = local20;
    local4 = local8;
    for (; (int)local4 < (int)local16; ++local4)
    {
        if ((short)(*(unsigned short *)(local20)) != 0xffffffffu)
        {
            *(unsigned short *)(local12) = (unsigned short)(*(unsigned short *)(local20));
            local12 += 2;
        }
        else
        {
            --*(unsigned short *)(local24);
        }
        local20 += 2;
    }
}

#endif

#if RETAIL_ROUTINE == 0x4f1b1c
static inline void finishInlineOperation()
{
    return;
}
struct Frame4f1b1c
{
    unsigned local20;
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target004f1b1c_004FFEB1
{
    unsigned fn004f1b1c_004FFEB1();
};
struct Target004f1b1c_005079D1
{
    unsigned fn004f1b1c_005079D1(unsigned, unsigned);
};
struct Field004f1b1c_337_unsigned
{
    char prefix[337];
    unsigned value;
};
struct Field004f1b1c_280_unsigned
{
    char prefix[280];
    unsigned value;
};
struct Field004f1b1c_136_unsigned
{
    char prefix[136];
    unsigned value;
};
struct Field004f1b1c_92_unsigned
{
    char prefix[92];
    unsigned value;
};
struct Field004f1b1c_36_unsignedchar
{
    char prefix[36];
    unsigned value;
};
struct Field004f1b1c_4_unsigned
{
    char prefix[4];
    unsigned value;
};
struct Field004f1b1c_36_unsigned
{
    char prefix[36];
    unsigned value;
};
extern "C" unsigned global004f1b1c_00533228;
struct RetailRecord004f1b1c
{
    unsigned fn004f1b1c_004F1C96(unsigned);
    void operation004f1b1cVoid(unsigned arg1);
};
void RetailRecord004f1b1c::operation004f1b1cVoid(unsigned arg1)
{
    Frame4f1b1c frame;
    finishInlineOperation();
    if (((Field004f1b1c_337_unsigned *)(global004f1b1c_00533228))->value != 0)
    {
        frame.local12 =
            ((Field004f1b1c_136_unsigned *)(((Field004f1b1c_280_unsigned *)(((unsigned)this)))->value))->value;
        frame.local4 = (((unsigned)this) + 2448);
        frame.local20 = ((Target004f1b1c_004FFEB1 *)(((Field004f1b1c_280_unsigned *)(((unsigned)this)))->value))
                            ->fn004f1b1c_004FFEB1();
        frame.local16 = 0;
        for (; (int)((Field004f1b1c_92_unsigned *)(((Field004f1b1c_280_unsigned *)(((unsigned)this)))->value))->value >
               (int)frame.local16;
             ++frame.local16)
        {
            if ((((Field004f1b1c_36_unsignedchar *)(frame.local12))->value & 4) == 0)
            {
                frame.local8 = 0;
                ((Field004f1b1c_4_unsigned *)(frame.local4))->value -= -((-arg1));
            block4f1bb2:;
                if ((int)((Field004f1b1c_4_unsigned *)(frame.local4))->value <= (int)0)
                {
                    ++frame.local8;
                    ((Field004f1b1c_4_unsigned *)(frame.local4))->value += *(unsigned *)(frame.local4);
                    goto block4f1bb2;
                }
                if (frame.local8 != 0)
                {
                    ((Target004f1b1c_005079D1 *)(frame.local12))->fn004f1b1c_005079D1(frame.local20, 1);
                }
            }
            if ((((Field004f1b1c_36_unsignedchar *)(frame.local12))->value & 2) != 0)
            {
                if (fn004f1b1c_004F1C96(frame.local16) != 0)
                {
                    ((Field004f1b1c_36_unsigned *)(frame.local12))->value &= 4;
                }
            }
            frame.local12 += 464;
            frame.local4 += 8;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x458154
struct Frame458154
{
    unsigned local28;
    unsigned char unused4[12];
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data00458154_532578[];
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
extern "C" unsigned char data00458154_532596[];
extern "C" unsigned fn00458154_00457684();
extern "C" unsigned fn00458154_0050FB30(unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn00458154_00457952(unsigned, unsigned);
extern "C" unsigned operation00458154Result(unsigned arg1, unsigned arg2)
{
    Frame458154 frame;
    *(unsigned char *)&frame.local12 = 1;
    if (arg1 == 0)
    {
        return (unsigned)(0);
    }
    fn00458154_00457684();
    fn00458154_0050FB30(arg1, 0, 0, (unsigned)&(frame.local28), 0);
    frame.local4 = 0;
    for (; (int)frame.local4 <= (int)97; ++frame.local4)
    {
        if (strcmp((const char *)((unsigned)&(frame.local28)),
                   (const char *)((unsigned)&(*(unsigned *)(data00458154_532578 + ((frame.local4 * 31)) * 1)))) == 0)
        {
            *(unsigned char *)&frame.local12 =
                (unsigned char)(((unsigned char *)data00458154_532596)[(frame.local4 * 31)]);
            break;
        }
    }
    *(unsigned char *)&frame.local8 = (unsigned char)(fn00458154_00457952(frame.local12, arg2));
    if (*(unsigned char *)&frame.local8 != 0)
    {
        *(unsigned char *)(arg1) = (unsigned char)(*(unsigned char *)&frame.local8);
        return (unsigned)(1);
    }
    return (unsigned)(0);
}

#endif

#if RETAIL_ROUTINE == 0x463239
static inline void finishInlineOperation()
{
    return;
}
extern "C" unsigned char data00463239_55b718[];
struct Field00463239_10_unsignedchar
{
    char prefix[10];
    unsigned char value;
};
struct Field00463239_2_unsignedshort
{
    char prefix[2];
    unsigned short value;
};
struct Indexed00463239_10_unsigned
{
    char prefix[10];
    unsigned value[1];
};
struct Field00463239_770_unsigned
{
    char prefix[770];
    unsigned value;
};
struct RetailRecord00463239
{
    unsigned fn00463239_00462E53(unsigned);
    void operation00463239Void();
};
void RetailRecord00463239::operation00463239Void()
{
    unsigned local12;
    unsigned local20;
    unsigned local16;
    unsigned local24;
    unsigned local4;
    unsigned local8;
    local12 = (((unsigned)this) + 362);
    local4 = 0;
    for (; (int)local4 < (int)36; ++local4)
    {
        if (((unsigned char)(((Field00463239_10_unsignedchar *)(local12))->value) & 2) == 0)
        {
            ((Field00463239_10_unsignedchar *)(local12))->value =
                (unsigned char)(((unsigned char)(((Field00463239_10_unsignedchar *)(local12))->value) & 254));
        }
        local12 += 11;
    }
    finishInlineOperation();
    local24 = ((unsigned)data00463239_55b718 + 1895);
    local16 = (short)(*(unsigned short *)(local24));
    local8 = (short)(((Field00463239_2_unsignedshort *)(local24))->value);
    if (((int)local8 * 1) < (int)local16)
    {
        local16 -= -((-local8));
        local20 = (unsigned)&((unsigned short *)((char *)local24 + 10))[local8];
        if ((int)((Field00463239_770_unsigned *)(((unsigned)this)))->value < (int)local16)
        {
            local16 = ((Field00463239_770_unsigned *)(((unsigned)this)))->value;
        }
        for (; local16 != 0; --local16)
        {
            if ((short)(*(unsigned short *)(local20)) != 0xffffffffu)
            {
                local12 = fn00463239_00462E53((short)(*(unsigned short *)(local20)));
                if (local12 != 0)
                {
                    ((Field00463239_10_unsignedchar *)(local12))->value =
                        (unsigned char)(((unsigned char)(((Field00463239_10_unsignedchar *)(local12))->value) | 1));
                }
            }
            local20 += 2;
        }
    }
}

#endif

#if RETAIL_ROUTINE == 0x433bf2
static inline void finishInlineOperation()
{
    return;
}
struct Field00433bf2_37_unsignedchar
{
    char prefix[37];
    unsigned char value;
};
struct Field00433bf2_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct Field00433bf2_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field00433bf2_16_unsigned
{
    char prefix[16];
    unsigned value;
};
struct Field00433bf2_8_unsigned
{
    char prefix[8];
    unsigned value;
};
extern "C" unsigned fn00433bf2_00401730(unsigned);
struct RetailRecord00433bf2
{
    void operation00433bf2Void(unsigned arg1, unsigned arg2, unsigned arg3);
};
void RetailRecord00433bf2::operation00433bf2Void(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    local4 = ((Field00433bf2_37_unsignedchar *)(arg1))->value;
    if ((local4 & 8) != 0)
    {
        *(unsigned *)(arg3) = ((Field00433bf2_20_unsigned *)(arg1))->value;
        finishInlineOperation();
    }
    else
    {
        if ((local4 & 16) != 0)
        {
            finishInlineOperation();
            finishInlineOperation();
            *(unsigned *)(arg3) = (((Field00433bf2_12_unsigned *)(arg1))->value +
                                   ((int)((fn00433bf2_00401730((((Field00433bf2_20_unsigned *)(arg1))->value -
                                                                ((Field00433bf2_12_unsigned *)(arg1))->value)) +
                                           1)) /
                                    2));
        }
        else
        {
            *(unsigned *)(arg3) = ((Field00433bf2_12_unsigned *)(arg1))->value;
            finishInlineOperation();
        }
    }
    if ((local4 & 32) != 0)
    {
        finishInlineOperation();
        finishInlineOperation();
        *(unsigned *)(arg2) = (((Field00433bf2_8_unsigned *)(arg1))->value +
                               ((int)((fn00433bf2_00401730((((Field00433bf2_16_unsigned *)(arg1))->value -
                                                            ((Field00433bf2_8_unsigned *)(arg1))->value)) +
                                       1)) /
                                2));
    }
    else
    {
        *(unsigned *)(arg2) = ((Field00433bf2_8_unsigned *)(arg1))->value;
        finishInlineOperation();
    }
}

#endif

#if RETAIL_ROUTINE == 0x4ac8db
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
struct Field004ac8db_2_unsignedshort
{
    char prefix[2];
    unsigned short value;
};
struct Field004ac8db_6_unsignedshort
{
    char prefix[6];
    unsigned short value;
};
struct Field004ac8db_8_unsignedshort
{
    char prefix[8];
    unsigned short value;
};
struct Field004ac8db_12_unsignedshort
{
    char prefix[12];
    unsigned short value;
};
struct Field004ac8db_4_unsignedshort
{
    char prefix[4];
    unsigned short value;
};
struct Field004ac8db_10_unsignedshort
{
    char prefix[10];
    unsigned short value;
};
struct RetailRecord004ac8db
{
    unsigned operation004ac8dbResult(unsigned arg1, unsigned arg2, unsigned arg3);
};
unsigned RetailRecord004ac8db::operation004ac8dbResult(unsigned arg1, unsigned arg2, unsigned arg3)
{
    unsigned local4;
    unsigned local8;
    local4 = arg1;
    local8 = 0;
block4ac8f4:;
    if (((int)arg2 * 1) > (int)local8)
    {
        if ((short)(((Field004ac8db_2_unsignedshort *)(local4))->value) == arg3)
        {
            --arg2;
            memcpy((void *)(local4), (const void *)((local4 + 16)), ((arg2 - local8) << 4));
        }
        else
        {
            *(unsigned short *)(local4) = (unsigned short)((
                (short)(((Field004ac8db_6_unsignedshort *)(local4))->value) + (short)(*(unsigned short *)(local4))));
            ((Field004ac8db_12_unsignedshort *)(local4))->value =
                (unsigned short)(((short)(((Field004ac8db_8_unsignedshort *)(local4))->value) +
                                  (short)(((Field004ac8db_12_unsignedshort *)(local4))->value)));
            if ((int)(short)(((Field004ac8db_4_unsignedshort *)(local4))->value) <
                (int)(short)(((Field004ac8db_12_unsignedshort *)(local4))->value))
            {
                *(unsigned short *)(local4) =
                    (unsigned short)(((short)(((Field004ac8db_10_unsignedshort *)(local4))->value) +
                                      (short)(*(unsigned short *)(local4))));
                ((Field004ac8db_12_unsignedshort *)(local4))->value =
                    (unsigned short)(((short)(((Field004ac8db_12_unsignedshort *)(local4))->value) -
                                      (short)(((Field004ac8db_4_unsignedshort *)(local4))->value)));
            }
            ++local8;
            local4 = (local4 + 16);
        }
        goto block4ac8f4;
    }
    return (unsigned)(arg2);
}

#endif

#if RETAIL_ROUTINE == 0x46dcb3
struct CanvasShape
{
    char pad[8];
    int width, height;
    const int &Width()
    {
        return width;
    }
    const int &Height()
    {
        return height;
    }
};
static inline void finishInlineOperation()
{
    return;
}
struct Frame46dcb3
{
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Dispatch0046dcb3Slot8Args1
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual unsigned invoke(unsigned);
};
struct Field0046dcb3_1_unsignedchar
{
    char prefix[1];
    unsigned char value;
};
struct Field0046dcb3_43_unsigned
{
    char prefix[43];
    unsigned value;
};
struct Field0046dcb3_11_unsigned
{
    char prefix[11];
    unsigned value;
};
struct Field0046dcb3_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field0046dcb3_15_unsigned
{
    char prefix[15];
    unsigned value;
};
struct Field0046dcb3_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field0046dcb3_35_unsigned
{
    char prefix[35];
    unsigned value;
};
struct Field0046dcb3_164_unsigned
{
    char prefix[164];
    unsigned value;
};
struct Field0046dcb3_2_unsignedchar
{
    char prefix[2];
    unsigned char value;
};
struct RetailRecord0046dcb3
{
    char header[11];
    int width, height;
    char gap[24];
    CanvasShape *canvas;
    CanvasShape *Canvas()
    {
        return canvas;
    }
    unsigned operation0046dcb3Result(unsigned arg1);
};
unsigned RetailRecord0046dcb3::operation0046dcb3Result(unsigned arg1)
{
    Frame46dcb3 frame;
    if (*(unsigned char *)(this) == 0)
    {
        return (unsigned)(0);
    }
    ((Field0046dcb3_1_unsignedchar *)(this))->value = 0;
    if (((Field0046dcb3_43_unsigned *)(this))->value != 0)
    {

        if (Canvas()->width != width || Canvas()->height != height)
        {
            frame.local8 = ((Field0046dcb3_43_unsigned *)(this))->value;
            frame.local4 = frame.local8;
            if (frame.local4 != 0)
            {
                ((Dispatch0046dcb3Slot8Args1 *)(frame.local4))->invoke(1);
                finishInlineOperation();
            }
            ((Field0046dcb3_43_unsigned *)(this))->value = 0;
        }
    }
    if (((Field0046dcb3_43_unsigned *)(this))->value == 0)
    {
        ((Field0046dcb3_43_unsigned *)(this))->value = arg1;
    }
    if (((Field0046dcb3_43_unsigned *)(this))->value == 0)
    {
        return (unsigned)(0);
    }
    if (((Field0046dcb3_43_unsigned *)(this))->value != 0)
    {
        frame.local12 = ((Field0046dcb3_43_unsigned *)(this))->value;
        frame.local16 = ((Field0046dcb3_35_unsigned *)(this))->value;
        ((Field0046dcb3_164_unsigned *)(frame.local16))->value = frame.local12;
        finishInlineOperation();
    }
    ((Field0046dcb3_1_unsignedchar *)(this))->value = 1;
    ((Field0046dcb3_2_unsignedchar *)(this))->value = 1;
    return (unsigned)(1);
}

#endif

#if RETAIL_ROUTINE == 0x406260
static inline void finishInlineOperation()
{
    return;
}
struct Frame406260
{

    unsigned local12;
    unsigned local8;
    unsigned local4;
};
struct Target00406260_004C13A0
{
    unsigned fn00406260_004C13A0(unsigned);
};
struct Target00406260_004A1A6C
{
    unsigned fn00406260_004A1A6C(unsigned, unsigned, unsigned);
};
struct Target00406260_004C1717
{
    unsigned fn00406260_004C1717();
};
struct Dispatch00406260Slot8Args1
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual unsigned invoke(unsigned);
};
struct Dispatch00406260Slot43Args0
{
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
    virtual unsigned invoke();
};
struct Field00406260_144_unsigned
{
    char prefix[144];
    unsigned value;
};
struct Field00406260_164_unsigned
{
    char prefix[164];
    unsigned value;
};
struct Field00406260_160_unsigned
{
    char prefix[160];
    unsigned value;
};
struct Field00406260_172_unsigned
{
    char prefix[172];
    unsigned value;
};
struct Field00406260_168_unsigned
{
    char prefix[168];
    unsigned value;
};
struct Field00406260_16_unsigned
{
    char prefix[16];
    unsigned value;
};
struct Field00406260_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field00406260_212_unsigned
{
    char prefix[212];
    unsigned value;
};
struct Field00406260_208_unsigned
{
    char prefix[208];
    unsigned value;
};
struct Field00406260_48_unsigned
{
    char prefix[48];
    unsigned value;
};
struct Field00406260_148_unsigned
{
    char prefix[148];
    unsigned value;
};
extern "C" unsigned global00406260_00533214;
struct RetailRecord00406260
{
    Dispatch00406260Slot43Args0 *Window()
    {
        return (Dispatch00406260Slot43Args0 *)(((Field00406260_48_unsigned *)((unsigned)this))->value);
    }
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
    virtual unsigned slot47(unsigned, unsigned);
    virtual unsigned slot48(unsigned, unsigned, unsigned);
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
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual unsigned slot64();
    void operation00406260Void(unsigned arg1);
};
void RetailRecord00406260::operation00406260Void(unsigned arg1)
{
    Frame406260 frame;
    if (arg1 == 0)
    {
        if (((Field00406260_144_unsigned *)(((unsigned)this)))->value == 9)
        {
            finishInlineOperation();
            finishInlineOperation();
            slot47(((Field00406260_160_unsigned *)(((unsigned)this)))->value,
                   ((Field00406260_164_unsigned *)(((unsigned)this)))->value);
            finishInlineOperation();
            finishInlineOperation();
            slot48(((Field00406260_168_unsigned *)(((unsigned)this)))->value,
                   ((Field00406260_172_unsigned *)(((unsigned)this)))->value, 1);
            slot64();
            if (((Field00406260_16_unsigned *)(((unsigned)this)))->value != 0)
            {
                if (((Field00406260_12_unsigned *)(((unsigned)this)))->value != 0)
                {
                    frame.local4 = ((Target00406260_004C13A0 *)(global00406260_00533214))->fn00406260_004C13A0(0);
                    finishInlineOperation();
                    finishInlineOperation();
                    ((Target00406260_004A1A6C *)(frame.local4))
                        ->fn00406260_004A1A6C(((Field00406260_208_unsigned *)(((unsigned)this)))->value,
                                              ((Field00406260_212_unsigned *)(((unsigned)this)))->value,
                                              ((Field00406260_16_unsigned *)(((unsigned)this)))->value);
                    ((Target00406260_004C1717 *)(global00406260_00533214))->fn00406260_004C1717();
                }
                frame.local12 = ((Field00406260_16_unsigned *)(((unsigned)this)))->value;
                frame.local8 = frame.local12;
                if (frame.local8 != 0)
                {
                    ((Dispatch00406260Slot8Args1 *)(frame.local8))->invoke(1);
                    finishInlineOperation();
                }
                ((Field00406260_16_unsigned *)(((unsigned)this)))->value = 0;
            }
            ((Field00406260_12_unsigned *)(((unsigned)this)))->value = 0;
            Window()->invoke();
            ((Field00406260_144_unsigned *)(((unsigned)this)))->value = 2;
            finishInlineOperation();
        }
    }
    ((Field00406260_148_unsigned *)(((unsigned)this)))->value = arg1;
}

#endif

#if RETAIL_ROUTINE == 0x504667
struct Field00504667_900_unsigned
{
    char prefix[900];
    unsigned value;
};
struct Field00504667_904_unsigned
{
    char prefix[904];
    unsigned value;
};
struct Field00504667_912_unsigned
{
    char prefix[912];
    unsigned value;
};
struct Field00504667_928_unsigned
{
    char prefix[928];
    unsigned value;
};
struct Field00504667_920_unsigned
{
    char prefix[920];
    unsigned value;
};
struct Field00504667_924_unsigned
{
    char prefix[924];
    unsigned value;
};
struct Field00504667_932_unsigned
{
    char prefix[932];
    unsigned value;
};
struct Field00504667_964_unsigned
{
    char prefix[964];
    unsigned value;
};
struct Field00504667_976_unsigned
{
    char prefix[976];
    unsigned value;
};
struct Field00504667_988_unsigned
{
    char prefix[988];
    unsigned value;
};
struct Field00504667_984_unsigned
{
    char prefix[984];
    unsigned value;
};
struct Field00504667_12_unsigned
{
    char prefix[12];
    unsigned value;
};
struct Field00504667_980_unsigned
{
    char prefix[980];
    unsigned value;
};
struct Field00504667_16_unsigned
{
    char prefix[16];
    unsigned value;
};
struct Field00504667_20_unsigned
{
    char prefix[20];
    unsigned value;
};
struct Field00504667_992_unsigned
{
    char prefix[992];
    unsigned value;
};
struct Field00504667_24_unsigned
{
    char prefix[24];
    unsigned value;
};
struct Field00504667_996_unsigned
{
    char prefix[996];
    unsigned value;
};
struct Field00504667_28_unsigned
{
    char prefix[28];
    unsigned value;
};
struct Field00504667_892_unsigned
{
    char prefix[892];
    unsigned value;
};
struct Field00504667_940_unsigned
{
    char prefix[940];
    unsigned value;
};
struct Field00504667_944_unsigned
{
    char prefix[944];
    unsigned value;
};
struct Field00504667_936_unsigned
{
    char prefix[936];
    unsigned value;
};
extern "C" unsigned global00504667_00524334;
extern "C" unsigned global00504667_00524320;
extern "C" unsigned global00504667_00524338;
struct RetailRecord00504667
{
    unsigned fn00504667_00503AF7();
    unsigned fn00504667_00503CD1();
    void operation00504667Void();
};
void RetailRecord00504667::operation00504667Void()
{
    ((Field00504667_900_unsigned *)(this))->value = 0;
    ((Field00504667_904_unsigned *)(this))->value = 0;
    ((Field00504667_912_unsigned *)(this))->value = 0;
    ((Field00504667_928_unsigned *)(this))->value = 0;
    ((Field00504667_920_unsigned *)(this))->value = 0;
    ((Field00504667_924_unsigned *)(this))->value = 0;
    ((Field00504667_932_unsigned *)(this))->value = 0;
    ((Field00504667_964_unsigned *)(this))->value = 0;
    if (((Field00504667_976_unsigned *)(this))->value != 0)
    {
        ((Field00504667_976_unsigned *)(this))->value = 0;
        *(float *)&(((Field00504667_12_unsigned *)(this))->value) =
            (*(float *)&(((Field00504667_988_unsigned *)(this))->value) /
             *(float *)&(((Field00504667_984_unsigned *)(this))->value));
        *(float *)&(*(unsigned *)(this)) = *(float *)&(((Field00504667_980_unsigned *)(this))->value);
        *(float *)&(((Field00504667_16_unsigned *)(this))->value) =
            *(float *)&(((Field00504667_984_unsigned *)(this))->value);
        *(float *)&(((Field00504667_20_unsigned *)(this))->value) =
            (*(float *)&(((Field00504667_984_unsigned *)(this))->value) * *(float *)&(global00504667_00524334));
        *(float *)&(((Field00504667_24_unsigned *)(this))->value) =
            ((*(float *)&(((Field00504667_984_unsigned *)(this))->value) / *(float *)&(global00504667_00524320)) +
             *(float *)&(((Field00504667_992_unsigned *)(this))->value));
        *(float *)&(((Field00504667_28_unsigned *)(this))->value) =
            ((*(float *)&(((Field00504667_988_unsigned *)(this))->value) / *(float *)&(global00504667_00524320)) +
             *(float *)&(((Field00504667_996_unsigned *)(this))->value));
        fn00504667_00503AF7();
        fn00504667_00503CD1();
    }
    *(float *)&(((Field00504667_940_unsigned *)(this))->value) =
        (*(float *)&(global00504667_00524338) / *(float *)&(((Field00504667_892_unsigned *)(this))->value));
    *(float *)&(((Field00504667_936_unsigned *)(this))->value) =
        (*(float *)&(global00504667_00524338) /
         (*(float *)&(((Field00504667_940_unsigned *)(this))->value) -
          (*(float *)&(global00504667_00524338) / *(float *)&(((Field00504667_944_unsigned *)(this))->value))));
}

#endif

#if RETAIL_ROUTINE == 0x4f4a53
struct ColorChannel
{
    int shift, bits;
    unsigned short overflow;
};
extern "C" void packRGB(unsigned short *dest, const ColorChannel *channels, unsigned char r, unsigned char g,
                        unsigned char b)
{
    struct
    {
        int i;
        unsigned short value;
        char pad[2];
        unsigned char rgb[4];
    } f;
    f.rgb[0] = r;
    f.rgb[1] = g;
    f.rgb[2] = b;
    dest[0] = 0;
    for (f.i = 0; f.i < 3; ++f.i)
    {
        f.value = f.rgb[f.i];
        f.value >>= 8 - channels[f.i].bits - 1;
        f.value = f.value + 1;
        if (f.value & channels[f.i].overflow)
            f.value = f.value - 1;
        f.value >>= 1;
        f.value <<= channels[f.i].shift;
        dest[0] = (dest[0]) | (f.value);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x46c195
static inline void finishInlineOperation()
{
    return;
}
struct Frame46c195
{
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" unsigned char data0046c195_534260[];
extern "C" unsigned char data0046c195_534261[];
struct Target0046c195_004DE5C2
{
    unsigned fn0046c195_004DE5C2();
};
struct Target0046c195_004DF0B0
{
    unsigned fn0046c195_004DF0B0(unsigned);
};
struct Target0046c195_00466114
{
    unsigned fn0046c195_00466114(unsigned, unsigned, unsigned);
};
struct Target0046c195_00495CEE
{
    unsigned fn0046c195_00495CEE(unsigned, unsigned, unsigned, unsigned);
};
struct Target0046c195_00495C61
{
    unsigned fn0046c195_00495C61(unsigned, unsigned, unsigned);
};
struct Field0046c195_28_unsigned
{
    char prefix[28];
    unsigned value;
};
struct Field0046c195_8_unsigned
{
    char prefix[8];
    unsigned value;
};
struct Field0046c195_196_unsigned
{
    char prefix[196];
    unsigned value;
};
struct Field0046c195_295_unsignedchar
{
    char prefix[295];
    unsigned char value;
};
extern "C" unsigned global0046c195_00533224;
extern "C" unsigned global0046c195_00533214;
extern "C" unsigned global0046c195_00533220;
extern "C" unsigned char global0046c195_0055BAE7;
struct RetailRecord0046c195
{
    unsigned fn0046c195_004BE535(unsigned);
    unsigned fn0046c195_004BC080(unsigned);
    void operation0046c195Void();
};
void RetailRecord0046c195::operation0046c195Void()
{
    Frame46c195 frame;
    frame.local4 = fn0046c195_004BE535(2501);
    frame.local8 = ((Target0046c195_004DE5C2 *)(frame.local4))->fn0046c195_004DE5C2();
    if ((int)frame.local8 < (int)0)
    {
        return;
    }
    frame.local8 = ((Target0046c195_004DF0B0 *)(frame.local4))->fn0046c195_004DF0B0(frame.local8);
    if ((signed char)(*(unsigned char *)(data0046c195_534260 + (frame.local8) * 2)) == 0xffffffffu)
    {
        return;
    }
    ((Target0046c195_00466114 *)(global0046c195_00533224))
        ->fn0046c195_00466114((signed char)(*(unsigned char *)(data0046c195_534260 + (frame.local8) * 2)),
                              (unsigned char)(*(unsigned char *)(data0046c195_534261 + (frame.local8) * 2)), 1);
    finishInlineOperation();
    finishInlineOperation();
    if (((Field0046c195_8_unsigned *)(((Field0046c195_28_unsigned *)(global0046c195_00533214))->value))->value == 800)
    {
        ((Target0046c195_00495CEE *)(((Field0046c195_196_unsigned *)(global0046c195_00533220))->value))
            ->fn0046c195_00495CEE(110, 440, 580, 80);
    }
    else
    {
        ((Target0046c195_00495CEE *)(((Field0046c195_196_unsigned *)(global0046c195_00533220))->value))
            ->fn0046c195_00495CEE(30, 380, 580, 80);
    }
    ((Target0046c195_00495C61 *)(((Field0046c195_196_unsigned *)(global0046c195_00533220))->value))
        ->fn0046c195_00495C61(0, 0, 0);
    frame.local12 = ((Field0046c195_196_unsigned *)(global0046c195_00533220))->value;
    ((Field0046c195_295_unsignedchar *)(frame.local12))->value = 5;
    finishInlineOperation();
    global0046c195_0055BAE7 = 1;
    finishInlineOperation();
    fn0046c195_004BC080(0);
}

#endif

#if RETAIL_ROUTINE == 0x475829
struct Frame475829
{
    unsigned local16;
    unsigned local12;
    unsigned local8;
    unsigned local4;
};
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
struct Field00475829_1292_unsigned
{
    char prefix[1292];
    unsigned value;
};
struct Field00475829_1243_unsigned
{
    char prefix[1243];
    unsigned value;
};
extern "C" unsigned fn00475829_0050E4D0(unsigned, unsigned, unsigned);
struct RetailRecord00475829
{
    unsigned operation00475829Result();
};
unsigned RetailRecord00475829::operation00475829Result()
{
    Frame475829 frame;
    if (((Field00475829_1292_unsigned *)(this))->value == 0)
    {
        if (strcmp((const char *)(((unsigned)this + 1247)), (const char *)(((unsigned)this + 273))) == 0)
        {
            return (unsigned)(1);
        }
    }
    if (((Field00475829_1292_unsigned *)(this))->value == 1)
    {
        if (((Field00475829_1243_unsigned *)(this))->value != 3)
        {
            return (unsigned)(0);
        }
        frame.local4 = ((unsigned)this + 273);
        frame.local8 = frame.local4;
        ++frame.local4;
        if (fn00475829_0050E4D0(((unsigned)this + 1247), (unsigned char)(*(unsigned char *)(frame.local8)),
                                ((Field00475829_1243_unsigned *)(this))->value) != 0)
        {
            frame.local12 = frame.local4;
            ++frame.local4;
            if (fn00475829_0050E4D0(((unsigned)this + 1247), (unsigned char)(*(unsigned char *)(frame.local12)),
                                    ((Field00475829_1243_unsigned *)(this))->value) != 0)
            {
                frame.local16 = frame.local4;
                ++frame.local4;
                if (fn00475829_0050E4D0(((unsigned)this + 1247), (unsigned char)(*(unsigned char *)(frame.local16)),
                                        ((Field00475829_1243_unsigned *)(this))->value) != 0)
                {
                    return (unsigned)(1);
                }
            }
        }
    }
    return (unsigned)(0);
}

#endif
