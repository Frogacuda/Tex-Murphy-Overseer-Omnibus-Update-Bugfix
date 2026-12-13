#pragma pack(1)
#if RETAIL_ROUTINE == 0x491c69
struct CharacterGrid
{
    char prefix[0x4df];
    char grid[10][21];
    char pad[2];
    int lastRow, row, column, unused, lengths[10];
    void MoveLeft();
};
void CharacterGrid::MoveLeft()
{
    char c;
    char *line;
    line = grid[row];
    do
    {
        --column;
        if (column < 0)
            column = lengths[row] - 1;
        c = line[column];
    } while (c == ' ');
}
#endif

#if RETAIL_ROUTINE == 0x491cf1
struct CharacterGrid
{
    char prefix[0x4df];
    char grid[10][21];
    char pad[2];
    int lastRow, row, column, unused, lengths[10];
    void MoveRight();
};
void CharacterGrid::MoveRight()
{
    char c;
    char *line;
    line = grid[row];
    do
    {
        ++column;
        if (column >= lengths[row])
            column = 0;
        c = line[column];
    } while (c == ' ');
}
#endif

#if RETAIL_ROUTINE == 0x491d7b
struct CharacterGrid
{
    char prefix[0x4df];
    char grid[10][21];
    char pad[2];
    int lastRow, row, column, unused, lengths[10];
    void MoveUp();
};
void CharacterGrid::MoveUp()
{
    char c;
    char *line;
    do
    {
        --row;
        if (row < 0)
            row = lastRow;
        line = grid[row];
        c = line[column];
    } while (!c || c == ' ');
}
#endif

#if RETAIL_ROUTINE == 0x4663a4
struct PuzzleBits;
struct PuzzleStore
{
    void Write(unsigned, char *);
};
extern "C" PuzzleStore puzzleStore;
struct PuzzleBits
{
    char prefix[0x11c];
    unsigned id;
    char bits[32];
    void Mark(int);
};
void PuzzleBits::Mark(int n)
{
    bits[n / 8] |= 1 << (n % 8);
    puzzleStore.Write(id, bits);
}
#endif

#if RETAIL_ROUTINE == 0x46c10e
extern "C" unsigned char states[25];
inline int ReadState(int i)
{
    return states[i];
}
inline void Done()
{
    return;
}
struct PuzzleProgress
{
    char prefix[0x10e];
    int marked, finished;
    void Count();
};
void PuzzleProgress::Count()
{
    int index, state;
    marked = 0;
    finished = 0;
    for (index = 0; index < 25; index++)
    {
        state = ReadState(index);
        if (state & 1)
            ++marked;
        if (state == 1)
            ++finished;
    }
}
#endif

#if RETAIL_ROUTINE == 0x4125e9
extern "C" int sceneAbs(int);
struct CropRect
{
    int l, t, r, b;
    int Width()
    {
        return sceneAbs(r - l) + 1;
    }
};
struct GameCanvas
{
    void Blit(int, int, GameCanvas *, CropRect);
};
struct CropWindow
{
    char prefix[257];
    GameCanvas *destination;
    char gap[0x57c - 261];
    GameCanvas *source;
    CropRect bounds;
    int x, y;
    void Paint();
};
void CropWindow::Paint()
{
    if (bounds.Width() > 1)
        destination->Blit(x, y, source, bounds);
}
#endif

#if RETAIL_ROUTINE == 0x4108be
struct Item
{
    char data[95];
    unsigned char flags;
};
struct SceneItems
{
    char prefix[0x4db];
    int active;
    char gap[0x5b8 - 0x4df];
    Item items[15];
    void Process(Item *);
    void Visit();
};
void SceneItems::Visit()
{
    int i;
    Item *p;
    p = items;
    for (i = 0; i < 15; i++, p++)
    {
        if (!(p->flags & 1))
            continue;
        if (p->flags & 2)
            continue;
        if (active >= 0)
            Process(p);
    }
}
#endif

#if RETAIL_ROUTINE == 0x416f0e
struct Settings
{
    char bytes[40];
};
struct Attributes
{
    char bytes[5];
};
extern "C" Settings defaultItemSettings;
extern "C" Attributes defaultItemAttributes;
struct SpriteEntry
{
    char prefix[50];
    SpriteEntry *next;
};
struct SpriteList
{
    char prefix[0x10a0];
    SpriteEntry *first;
    char gap[0x120b - 0x10a4];
    Settings settings;
    Attributes attributes;
    void Refresh(SpriteEntry *);
    void Reset(SpriteEntry *);
};
void SpriteList::Reset(SpriteEntry *skip)
{
    settings = defaultItemSettings;
    attributes = defaultItemAttributes;
    for (SpriteEntry *e = first; e; e = e->next)
    {
        if (e != skip)
            Refresh(e);
    }
}
#endif

#if RETAIL_ROUTINE == 0x44c6b6
struct ScriptMixer
{
    void Set(unsigned, unsigned);
};
extern "C" ScriptMixer *scriptMixer;
struct ScriptReader
{
    unsigned ReadWord();
    unsigned Lookup(unsigned);
    void SetValue();
};
void ScriptReader::SetValue()
{
    struct Args
    {
        unsigned value, id, target;
    } f;
    f.id = (unsigned short)ReadWord();
    f.value = (unsigned short)ReadWord();
    if (f.value & 0x8000)
    {
        f.value = ((int)f.value) | -65536;
    }
    f.target = Lookup(f.id);
    scriptMixer->Set(f.target, f.value);
}
#endif

#if RETAIL_ROUTINE == 0x443d10
inline void Mark()
{
    return;
}
struct AdjustList
{
    char prefix[0x10d];
    short amount;
    char middle[0x2001 - 0x10f];
    char dirty;
    void Adjust(short v)
    {
        amount += v;
        dirty = 1;
    }
    void Process(int, short *);
};
void AdjustList::Process(int id, short *p)
{
    for (; *p != -1; ++p)
    {
        if (*p++ == id)
        {
            Adjust(*p);
            break;
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x501521
struct TrackItem
{
    int state, a, b;
};
struct TrackData
{
    char prefix[20];
    TrackItem *records;
};
struct TrackPlayer
{
    char prefix[156];
    TrackData *track;
    void SetState(int, int);
};
void TrackPlayer::SetState(int index, int value)
{
    if (track)
    {
        if (value && !track->records[index].state)
            track->records[index].state = -1;
        else
            track->records[index].state = value;
    }
}
#endif

#if RETAIL_ROUTINE == 0x4757b3
struct Tint
{
    unsigned char r, g, b;
    void SetBlue()
    {
        b = 255;
        g = 0;
        r = 0;
    }
};
struct SceneHighlight
{
    char prefix[0x196];
    unsigned paint;
    char gap[0x1bd - 0x19a];
    unsigned surface;
    char gap2[0x4db - 0x1c1];
    int disabled;
    char gap3[0x510 - 0x4df];
    int index;
    void Prepare();
    void Paint(unsigned, int, unsigned, Tint *, int);
    void Draw();
};
void SceneHighlight::Draw()
{
    Prepare();
    if (!disabled && index >= 0)
    {
        Tint color;
        color.b = 255;
        color.g = 0;
        color.r = 0;
        Paint(surface, index, paint, &color, 0);
    }
}
#endif

#if RETAIL_ROUTINE == 0x44f728
struct Cue
{
    short a, b, c, d, e, f, g;
    int h, i, j;
    short k;
};
struct CuePlayer
{
    void Start(Cue *);
};
extern "C" CuePlayer *cuePlayer;
struct CueScript
{
    short Read();
    void Play();
};
void CueScript::Play()
{
    Cue cue;
    cue.a = Read();
    cue.c = Read();
    cue.b = Read();
    cue.e = Read();
    cue.d = cue.g = cue.h = cue.i = cue.f = cue.j = -1;
    cue.k = 0;
    cuePlayer->Start(&cue);
}
#endif
