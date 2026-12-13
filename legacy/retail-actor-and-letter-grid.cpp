#pragma pack(1)
#if RETAIL_ROUTINE == 0x49257c
inline void Field()
{
    return;
}
struct Glyph
{
    char pad[9];
    unsigned char height;
};
struct LetterGrid
{
    char pad[20];
    int x, y;
    char gap[0x19a - 28];
    Glyph **font;
    char more[0x4df - 0x19e];
    unsigned char text[5][21];
    char rest[0x5b7 - 0x4df - 105];
    int selectedRow, selectedCol;
    void Highlight(int);
    void Click(int, int);
};
void LetterGrid::Click(int px, int py)
{
    struct
    {
        unsigned char letter;
        char pad[3];
        int col, row;
    } f;
    Field();
    Field();
    Field();
    f.row = py - y - (195 - (*font)->height);
    Field();
    Field();
    f.col = px - x - 330;
    if (f.row < 0 || f.col < 0)
        return;
    if (f.col % 15 >= 13)
        return;
    f.row /= 36;
    f.col /= 15;
    if (f.row >= 5 || f.col >= 20)
        return;
    f.letter = text[f.row][f.col];
    if (!f.letter || f.letter == 32)
        return;
    Highlight(0);
    selectedRow = f.row;
    selectedCol = f.col;
    Highlight(1);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4138bd
extern "C" int rand();
extern "C" void *memset(void *, int, unsigned);
struct Spawn
{
    short x, y;
    char type;
};
extern "C" Spawn spawnPoints[44];
struct Actor
{
    int index, x, y, frame;
    char reserved[5];
    int speed;
    char type;
    int lifetime;
    char gap[56];
    int target, owner;
    char pad;
    unsigned char flags;
};
struct ActorPool
{
    char gap[0x5b4];
    int count;
    Actor actors[15];
    Actor *Add(int);
};
Actor *ActorPool::Add(int which)
{
    struct
    {
        int i, n;
        Spawn *s;
        Actor *a;
    } f;
    if (count == 15)
        return 0;
    f.a = actors;
    for (f.i = 0; f.i < 15; f.i++, f.a++)
    {
        if (f.a->flags & 1)
            continue;
        memset(f.a, 0, sizeof(Actor));
        f.a->index = f.i;
        f.n = sizeof(spawnPoints) / sizeof(Spawn);
        if (which == -1)
            f.s = spawnPoints + (1 + rand() % (f.n - 1));
        else
            f.s = spawnPoints + which;
        f.a->x = f.s->x;
        f.a->y = f.s->y;
        f.a->type = f.s->type;
        f.a->frame = 0;
        f.a->speed = (rand() & 3) + 2;
        f.a->lifetime = 20000;
        f.a->target = -1;
        f.a->owner = -1;
        f.a->flags = 3;
        break;
    }
    count++;
    return f.a;
}
#endif

#if RETAIL_ROUTINE == 0x415a38
extern "C" int strcmp(const char *, const char *);
extern "C" unsigned char keypadSolved;
inline void Field()
{
    return;
}
struct Window
{
    char pad[0x24];
    int id;
};
class Dialog
{
  public:
    void EndDialog(int);
};
struct KeySequence : Dialog
{
    char pad[0x111];
    char expected[0x4e3 - 0x111];
    int count;
    char text[20];
    void Click(Window *, int);
    void Update();
};
void KeySequence::Click(Window *w, int event)
{
    struct
    {
        int id, digit;
    } f;
    f.id = w->id;
    Field();
    switch (f.id)
    {
    case 1:
    case 2:
        if (event == 100)
            EndDialog(0);
        break;
    default:
        f.digit = f.id - 2200;
        if (f.digit < 0 || f.digit > 5)
            break;
        if (count < 19)
        {
            text[count] = f.digit + 48;
            count++;
            if (!strcmp(expected, text))
            {
                keypadSolved = 1;
                Field();
                EndDialog(0);
            }
            Update();
        }
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x490694
struct ActorState
{
    int side, x, y, mode, count;
    char gap[32];
    int left, top, right;
};
extern "C" int ChooseOffset(int);
inline void Field()
{
    return;
}
struct Stage
{
    char pad[0xc];
    int mode;
};
struct ActionPanel
{
    char pad[0x333];
    Stage *stage;
    void Apply(ActorState *);
    int Place(int, int, int);
    void Animate(int, int);
};
void ActionPanel::Apply(ActorState *a)
{
    struct
    {
        int direction, y, x, side;
    } f;
    if (stage->mode == 3)
        return;
    if (!a->count)
        return;
    switch (a->mode)
    {
    case 2:
    case 3:
        break;
    case 0:
    case 1:
        if (a->side == 0)
        {
            Field();
            f.x = a->x + ChooseOffset(a->right - a->left) + 16;
            f.y = a->y + 9;
            f.direction = 1;
            f.side = 1;
        }
        else
        {
            f.x = a->x - 15;
            if (a->mode == 1)
                f.y = a->y + 22;
            else
                f.y = a->y + 20;
            f.direction = -1;
            f.side = 0;
        }
        if (Place(f.x, f.y, f.direction))
            a->count--;
        Animate(f.side, 0);
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x492e23
class GridBase
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Type(int);
    void Key(int);
};
class LetterGrid : public GridBase
{
    char pad[0x5b3 - 4];
    int last, row, col, reserved, widths[5], accept;

  public:
    void Key(int);
    void Highlight(int);
    void Right();
    void Left();
    void Up();
    void Down();
};
void LetterGrid::Key(int key)
{
    GridBase::Key(key);
    Highlight(0);
    switch (key)
    {
    case 39:
        Right();
        break;
    case 8:
    case 46:
        accept = 0;
        Type(32);
        accept = 1;
        Left();
        break;
    case 37:
        Left();
        break;
    case 38:
        Up();
        break;
    case 40:
        Down();
        break;
    case 36:
        col = 0;
        break;
    case 35:
        col = widths[row] - 1;
        break;
    case 33:
        row = 0;
        col = 0;
        break;
    case 34:
        col = widths[last] - 1;
        row = last;
        break;
    }
    Highlight(1);
    return;
}
#endif
