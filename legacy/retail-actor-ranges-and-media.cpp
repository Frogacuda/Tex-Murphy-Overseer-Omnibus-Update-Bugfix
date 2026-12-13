#pragma pack(1)
#if RETAIL_ROUTINE == 0x44ca4a
struct Actors
{
    int Value(int);
};
extern "C" Actors *actorGroup;
struct RangeScript
{
    char prefix[16];
    unsigned char *start, *cursor;
    unsigned short Word();
    int Find(int);
    void Skip(int bytes)
    {
        cursor += bytes;
        return;
    }
    void Jump()
    {
        cursor = start + *(unsigned short *)cursor;
        return;
    }
    void TestRange();
    void TestWrapped();
};
void RangeScript::TestRange()
{
    struct
    {
        int lo, tmp, id, hi, value;
    } f;
    f.id = Find(Word());
    if (f.id == -1)
    {
        Skip(4);
        return;
    }
    f.lo = Word();
    f.hi = Word();
    if (f.hi < f.lo)
    {
        f.tmp = f.lo;
        f.lo = f.hi;
        f.hi = f.tmp;
    }
    f.value = actorGroup->Value(f.id);
    if (f.value >= f.lo && (f.value * 1) <= f.hi)
        Jump();
    else
        Skip(2);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44d17c
struct Actors
{
    int Value(int);
};
extern "C" Actors *actorGroup;
struct RangeScript
{
    char prefix[16];
    unsigned char *start, *cursor;
    unsigned short Word();
    int Find(int);
    void Skip(int bytes)
    {
        cursor += bytes;
        return;
    }
    void Jump()
    {
        cursor = start + *(unsigned short *)cursor;
        return;
    }
    void TestRange();
    void TestWrapped();
};
void RangeScript::TestWrapped()
{
    struct
    {
        int lo, value, id, hi;
    } f;
    f.id = Find(Word());
    if (f.id == -1)
    {
        Skip(6);
        return;
    }
    f.value = actorGroup->Value(f.id);
    f.lo = Word();
    f.hi = Word();
    if (f.hi >= f.lo)
    {
        if ((f.lo * 1) <= f.value && (f.hi * 1) >= f.value)
            Jump();
        else
            Skip(2);
    }
    else
    {
        if ((f.lo * 1) <= f.value || (f.hi * 1) >= f.value)
            Jump();
        else
            Skip(2);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44d6d7
struct Position
{
    short x, y, z;
};
extern "C"
{
    extern short worldX, worldY, worldZ;
}
inline void ReadField()
{
    return;
}
struct Actors
{
    void PositionFor(int, Position *);
};
extern "C" Actors *actorGroup;
struct RangeScript
{
    char prefix[16];
    unsigned char *start, *cursor;
    unsigned short Word();
    int Find(int);
    void Skip(int bytes)
    {
        cursor += bytes;
        return;
    }
    void Jump()
    {
        cursor = start + *(unsigned short *)cursor;
        return;
    }
    short Signed();
    void InBox();
    void TestWrapped();
};
void RangeScript::InBox()
{
    struct
    {
        short farZ, pad0, nearZ, pad1;
        int id;
        Position center;
        short gap, worldY, pad2, worldZ, pad3, farX, pad4, worldX, pad5, nearX, pad6, farY, pad7, nearY, pad8;
    } f;
    f.id = Find(Word());
    if (f.id == -1)
    {
        Skip(14);
        return;
    }
    f.nearX = Signed();
    f.farX = Signed();
    f.nearZ = Signed();
    f.farZ = Signed();
    f.nearY = Signed();
    f.farY = Signed();
    actorGroup->PositionFor(f.id, &f.center);
    f.worldX = worldX;
    ReadField();
    f.worldZ = worldZ;
    ReadField();
    f.worldY = worldY;
    ReadField();
    if (f.center.x - f.nearX < f.worldX && f.center.x + f.farX > f.worldX && f.center.z - f.nearZ < f.worldZ &&
        f.center.z + f.farZ > f.worldZ && f.center.y - f.nearY < f.worldY && f.center.y + f.farY > f.worldY)
        Jump();
    else
        Skip(2);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4584b0
typedef unsigned char Byte;
extern "C"
{
    extern Byte availableDrives, mediaDrive;
    Byte CurrentMask(int);
}
inline int Drive()
{
    return mediaDrive;
}
struct MediaSelector
{
    Byte Select(Byte);
};
Byte MediaSelector::Select(Byte mask)
{
    struct
    {
        Byte bit;
        char pad[3];
        Byte result;
        char end[3];
    } f;
    f.result = availableDrives & (mask * 1);
    if (!f.result)
    {
        f.result = (Byte)CurrentMask(Drive()) & mask;
        if (!f.result)
        {
            f.bit = 1;
            do
            {
                f.result = f.bit & (mask * 1);
                f.bit = (int)f.bit << 1;
            } while (!f.result);
        }
    }
    else
    {
        mask = f.result;
        f.result = 0;
        f.bit = 1;
        do
        {
            f.result = f.bit & (mask * 1);
            f.bit = (int)f.bit << 1;
        } while (!f.result);
    }
    return f.result;
}
#endif

#if RETAIL_ROUTINE == 0x4411a8
struct Frame4411a8
{
    unsigned local192;
    unsigned local188;
    unsigned local184;
    unsigned local180;
    unsigned local176;
    unsigned local172;
    unsigned local168;
    unsigned local164;
    unsigned local160;
    unsigned local156;
    unsigned local152;
    unsigned char unused44[8];
    unsigned local140;
    unsigned local136;
    unsigned char tail[132];
};
extern "C" __declspec(dllimport) unsigned __stdcall import004411a8_OpenFile(unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import004411a8__llseek(unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import004411a8__lread(unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import004411a8__lwrite(unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) unsigned __stdcall import004411a8__lclose(unsigned);
extern "C" unsigned fn004411a8_00440DA7(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn004411a8_00424296(unsigned);
extern "C" unsigned fn004411a8_004242BB(unsigned);
extern "C" unsigned fn004411a8_004413B9(unsigned, unsigned);
extern "C" unsigned operation004411a8Result(unsigned arg1, unsigned arg2)
{
    Frame4411a8 frame;
    frame.local140 = 0;
    if (arg1 != 0)
    {
        frame.local160 = import004411a8_OpenFile(arg1, (unsigned)&(frame.local136), 18);
        if (frame.local160 != 0xffffffffu)
        {
            if (fn004411a8_00440DA7(frame.local160, arg2, (unsigned)&(frame.local156), (unsigned)&(frame.local164)) !=
                0)
            {
                if (frame.local164 != 0)
                {
                    frame.local172 = fn004411a8_00424296(512);
                    if (frame.local172 != 0)
                    {
                        frame.local180 = import004411a8__llseek(frame.local160, 0, 1);
                        frame.local176 = (frame.local152 + frame.local180);
                        frame.local184 = import004411a8__llseek(frame.local160, 0, 2);
                        do
                        {
                            import004411a8__llseek(frame.local160, frame.local176, 0);
                            import004411a8__lread(frame.local160, frame.local172, 512);
                            import004411a8__llseek(frame.local160, frame.local180, 0);
                            import004411a8__lwrite(frame.local160, frame.local172, 512);
                            frame.local176 += 512;
                            frame.local180 += 512;
                        } while ((frame.local184 * 1) > (frame.local176));
                        frame.local188 = frame.local172;
                        frame.local192 = frame.local188;
                        fn004411a8_004242BB(frame.local192);
                    }
                    else
                    {
                        import004411a8__lclose(frame.local160);
                        return (unsigned)(0);
                    }
                }
                frame.local168 = import004411a8__llseek(frame.local160, 0, 1);
                import004411a8__lclose(frame.local160);
                if (fn004411a8_004413B9(arg1, frame.local168) != 0)
                {
                    frame.local140 = 1;
                }
                return (unsigned)(frame.local140);
            }
            import004411a8__lclose(frame.local160);
        }
    }
    return (unsigned)(frame.local140);
}

#endif
