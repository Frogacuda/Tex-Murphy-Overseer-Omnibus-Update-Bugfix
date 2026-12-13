#pragma pack(1)
#if RETAIL_ROUTINE == 0x40ad4e
inline void Field()
{
    return;
}
extern "C"
{
    int abs(int);
    int boxMagnitude(int);
}
struct LetterDelta
{
    int x, y;
};
struct LetterRect
{
    int l, t, r, b;
};
struct LetterBlock
{
    int pad[2];
    LetterRect rect;
    int x, y;
    char extra[26];
};
struct LetterFont
{
    char pad[19];
    short height;
    int Width(int);
};
struct LetterTile
{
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
    virtual int *Color(int *, int, int, int);
    int pad, w, h;
    char gap[78];
    unsigned short low : 3, blend : 1, mode : 4, high : 8;
    int other;
    LetterFont *font;
    char extra[108];
    int ink;
    void Mode(int, int);
    void Draw(int, int, char *);
};
struct LetterGrid
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void Reset(LetterBlock *);
    char pad[0x111];
    int tolerance, count;
    char gap[0x540 - 0x11d];
    LetterFont *font;
    int unused;
    LetterBlock pieces[1];
    char after[0x10dd - 0x582];
    LetterTile *tiles[12];
    char tail[0x1537 - 0x110d];
    char *letters;
    void Init();
    void Refresh(int);
    void Check(int);
    void Setup();
};
void LetterGrid::Setup()
{
    LetterBlock *a;
    char *b;
    char c[4];
    int d;
    LetterTile *e;
    LetterDelta f;
    LetterRect h;
    int i, j;
    LetterFont *k;
    int l;
    LetterDelta m;
    int n;
    f.y = 0;
    f.x = f.y;
    Field();
    Init();
    a = pieces;
    for (d = 0; count > d; d++, a++)
    {
        Reset(a);
        Field();
        Field();
        f.x = a->x - a->rect.l - (boxMagnitude(a->rect.r - a->rect.l) + 1) / 2;
        Field();
        f.y = a->y - a->rect.b;
        if ((tolerance - 0 - 0 - 0 - 0 - 0) >= abs(f.x) && (tolerance - 0 - 0 - 0 - 0 - 0) >= abs(f.y))
        {
            m = f;
            a->rect.l += m.x;
            a->rect.t += m.y;
            a->rect.r += m.x;
            a->rect.b += m.y;
            h = a->rect;
            Field();
        }
    }
    Refresh(1);
    c[1] = 0;
    b = letters;
    for (d = 0; d < 12; d++)
    {
        if (!*b)
            b = letters;
        e = tiles[d];
        k = font;
        e->font = k;
        Field();
        n = e->blend;
        e->blend = 1;
        e->Mode(e->mode, -1);
        Field();
        l = *e->Color(&i, 252, 0, 252);
        e->ink = l;
        Field();
        e->Color(&j, 0, 0, 0);
        c[0] = *b;
        b++;
        Field();
        Field();
        e->Draw((e->w - font->Width(*(int *)c)) / 2, (e->h - font->height) / 2, c);
    }
    Check(0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4689bb
inline void Field()
{
    return;
}
struct PlayerSlot
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual int Pick();
};
struct PlayerState
{
    char pad[33], a, b, c, d, e;
};
struct PlayerHost
{
    void Commit();
    void Reset(int);
    void Clear(int);
    void Cancel(int);
    void Hide(int);
    void Restart(int);
    void Load(int, int, int);
    void Run(int, int, int);
    int pad[43];
    PlayerHost *first, *second;
};
struct PlayerData
{
    char pad, name[96], option;
    char rest[158];
    int Read(char *, char *, int);
    int Slot(int, char *, int);
    void Save();
};
extern "C"
{
    extern PlayerData playerData;
    extern PlayerState *playerState;
    extern PlayerHost *playerManager, *playerApp, *playerInventory, *playerChapter, *playerScene;
    extern char playerOption, playerMode;
    extern unsigned short playerLevel, playerRoom, playerEntry;
    void *memcpy(void *, const void *, unsigned);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
}
struct PlayerDialog
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void Finish(int);
    virtual void Redraw();
    char pad[257], saved[256];
    PlayerSlot *Child(int);
    void End(int);
    void Accept();
};
void PlayerDialog::Accept()
{
    char a[36], b[256];
    int c;
    char d[256];
    PlayerSlot *e;
    PlayerState *f, *g, *h;
    char i, j;
    e = Child(2032);
    c = e->Pick();
    if (!c)
    {
        Field();
        memcpy(&playerData, saved, 256);
        End(0);
    }
    else
    {
        Field();
        strcpy(a, playerData.name);
        strcat(a, ".plr");
        if (!playerData.Read(a, b, 1) && !playerData.Slot(c, d, 3))
        {
            Field();
            memcpy(&playerData, b, 256);
            j = d[222];
            playerOption = j;
            Field();
            Field();
            if (playerData.option != d[222])
            {
                i = d[222];
                playerData.option = i;
                Field();
                playerData.Save();
            }
            playerManager->Commit();
            f = playerState;
            f->a = 0;
            Field();
            g = playerState;
            g->b = 0;
            Field();
            h = playerState;
            h->e = 0;
            Field();
            playerApp->first->Reset(0);
            playerApp->second->Clear(0);
            playerInventory->Cancel(0);
            playerInventory->Hide(0);
            Redraw();
            playerApp->Restart(0);
            Field();
            if (playerMode)
            {
                Field();
                Field();
                playerChapter->Load(playerLevel, playerEntry, 0);
            }
            else
            {
                Field();
                playerScene->Run(playerRoom, 0, 0);
            }
            Finish(0);
            End(1);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x465dea
inline void Field()
{
    return;
}
struct ChapterPanel
{
    char pad[295], visible;
    void Init();
    void Box(int, int, int, int);
    void Stop();
};
struct ChapterUI
{
    char pad[196];
    ChapterPanel *panel;
};
struct ChapterScreen
{
    int pad[2], width;
};
struct ChapterWM
{
    int pad[7];
    ChapterScreen *screen;
};
struct ChapterFile
{
    char pad[0x34a];
    short a[200], b[200], c[200], d[200];
    int Open(char *, char *);
    void Select(int, void *);
};
extern "C"
{
    void chapterReset();
    extern ChapterPanel *chapterAudio;
    extern ChapterUI *chapterUI;
    extern ChapterWM *chapterWM;
    extern ChapterFile *chapterFile;
    extern ChapterFile chapterData;
    extern char chapterBase[], chapterNames[], chapterOn;
    extern short chapterNumber;
    char *strcpy(char *, const char *);
}
struct ChapterReader
{
    char pad[284];
    int id;
    char data[1];
    int Select(int, short *);
};
int ChapterReader::Select(int num, short *list)
{
    int a;
    char b[16];
    short *c;
    int d;
    short *e, *f, *g, *h, *i, *j;
    ChapterPanel *k;
    struct
    {
        ChapterFile *s;
        int r;
        ChapterFile *q;
        int p;
        ChapterFile *o;
        int n;
        ChapterFile *m;
        int l;
    } l;
    chapterReset();
    chapterAudio->Stop();
    chapterUI->panel->Init();
    Field();
    Field();
    if (chapterWM->screen->width == 800)
        chapterUI->panel->Box(75, 500, 580, 100);
    else
        chapterUI->panel->Box(15, 420, 580, 80);
    k = chapterUI->panel;
    k->visible = 1;
    Field();
    id = num;
    chapterNumber = (short)num;
    Field();
    chapterOn = 1;
    Field();
    c = list;
    while (*(e = c++) != -1)
        ;
    while (*(f = c++) != -1)
        ;
    a = *c;
    c++;
    strcpy(b, chapterBase);
    b[1] = a / 10 + 48;
    b[2] = a % 10 + 48;
    if (!chapterFile->Open(chapterNames, b))
        return 0;
    for (d = 0;; d++)
    {
        g = c++;
        l.l = *g;
        l.m = chapterFile;
        l.m->a[d] = (short)l.l;
        Field();
        if ((short)l.l == -1)
            break;
        h = c++;
        l.n = *h;
        l.o = chapterFile;
        l.o->b[d] = (short)l.n;
        Field();
    }
    for (d = 0;; d++)
    {
        i = c++;
        l.p = *i;
        l.q = chapterFile;
        l.q->c[d] = (short)l.p;
        Field();
        if ((short)l.p == -1)
            break;
        j = c++;
        l.r = *j;
        l.s = chapterFile;
        l.s->d[d] = (short)l.r;
        Field();
    }
    chapterData.Select(num, data);
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x423b8f
inline void Field()
{
    return;
}
struct MemPool
{
    char pad[44];
};
extern "C"
{
    extern MemPool gamePools[];
    extern int poolReady, poolSmall, poolLarge, poolCount;
    extern unsigned poolBytes;
    void poolInit();
    int poolCreate(MemPool *);
    void *poolGet(MemPool *, unsigned);
    __declspec(dllimport) void *__stdcall GlobalAlloc(unsigned, unsigned);
    __declspec(dllimport) void *__stdcall GlobalLock(void *);
    void *GameAlloc(unsigned size)
    {
        void *a, *b;
        unsigned c;
        if (!poolReady)
            poolInit();
        if (size < 4096)
        {
            a = poolGet(&gamePools[poolSmall], size);
            if (a)
                return a;
            if (!a)
            {
                if (!poolSmall)
                    poolSmall++;
                else
                    poolSmall = 0;
                while (poolSmall - 0 < poolCount)
                {
                    a = poolGet(&gamePools[poolSmall], size);
                    if (a)
                        return a;
                    poolSmall++;
                }
                if (poolCount <= 32 && poolCreate(&gamePools[poolCount]))
                {
                    poolSmall = poolCount;
                    poolCount++;
                    a = poolGet(&gamePools[poolSmall], size);
                    return a;
                }
            }
        }
        else if (size > 0x12000)
        {
            c = size & ~4095;
            c += 4096;
            poolBytes += c;
            b = GlobalLock(GlobalAlloc(2, size + 3));
            if (!b)
            {
            }
            return b;
        }
        a = poolGet(&gamePools[poolLarge], size);
        if (a)
            return a;
        poolLarge = 0;
        while (poolLarge - 0 < poolCount)
        {
            a = poolGet(&gamePools[poolLarge], size);
            if (a)
                return a;
            poolLarge++;
        }
        if (poolLarge >= 32 || !poolCreate(&gamePools[poolLarge]))
        {
            b = GlobalLock(GlobalAlloc(2, size + 3));
            if (b)
                Field();
            return b;
        }
        poolCount++;
        a = poolGet(&gamePools[poolLarge], size);
        return a;
        b = GlobalLock(GlobalAlloc(2, size + 3));
        if (b)
            Field();
        return b;
    }
}
#endif

#if RETAIL_ROUTINE == 0x43bf8a
inline void Field()
{
    return;
}
struct BagInput
{
    int Pick(int, int, int *);
    void Toggle(int);
    void Capture(void *, int);
    void Focus(int);
};
extern "C"
{
    extern BagInput *inputBag, *inputWindow;
    extern int inputDragging, inputSelected, inputSlot;
    void beginItem(int);
    void startItem(int, int);
    void notifyItem();
    void stopItem();
}
struct BagPanel
{
    char pad[20];
    int left, top;
    char gap[116];
    int mode, other;
    char extra[100];
    int count, unused, offset, anchor, start;
    char tail[12];
    int l, t, r, b, scroll, down, focus;
    int L()
    {
        return l;
    }
    int R()
    {
        return r;
    }
    int T()
    {
        return t;
    }
    int B()
    {
        return b;
    }
    int Other()
    {
        return other;
    }
    int Direct()
    {
        return mode == 5 || mode == 6 ? 1 : 0;
    }
    void Close(int, int);
    void Clear();
    int Hit(int, int);
    void Show();
    void Press(int, int);
};
void BagPanel::Press(int x, int y)
{
    int a, b, c, d, e;
    if (mode == 3)
    {
        Close(1, 1);
        return;
    }
    Clear();
    if (count > 0 && L() < x && R() > x && T() < y && B() > y)
    {
        scroll = 1;
        inputWindow->Capture(this, 1);
        anchor = y;
        start = offset;
        return;
    }
    if (!inputDragging)
    {
        Field();
        Field();
        Field();
        Field();
        b = inputBag->Pick(x - left, y - top, &a);
        if (b != -1)
        {
            inputSelected = b;
            inputSlot = a;
            beginItem(b);
            if (Direct() || Other())
                d = 1;
            else
                d = 0;
            inputBag->Toggle(d);
            startItem(x, y);
            notifyItem();
        }
        else if (Hit(x, y))
        {
            down = 1;
            Show();
            inputWindow->Focus(focus);
        }
    }
    else
    {
        Field();
        Field();
        Field();
        Field();
        c = inputBag->Pick(x - left, y - top, &a);
        if (c == inputSelected)
        {
            stopItem();
            if (Direct() || Other())
                e = 1;
            else
                e = 0;
            inputBag->Toggle(e);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x476148
inline void Field()
{
    return;
}
struct RemovePlayerList
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    int Index();
    void Name(int, char *);
    void Remove(int);
    void Set(char *, int);
};
struct PlayerRecord
{
    char pad, name[32];
    void Delete(char *);
};
struct PlayerPrompt
{
    int pad;
    PlayerPrompt *owner;
    char *Text(int, char *, int);
    int Ask(char *, char *, int);
};
extern "C"
{
    extern PlayerPrompt *playerWM, *playerText;
    extern PlayerRecord playerRecord;
    extern char playerRunning;
    char *strcpy(char *, const char *);
    int strcmp(const char *, const char *);
}
inline char *CurrentName()
{
    return playerRecord.name;
}
struct RemoveDialog
{
    char pad[257], name[32];
    RemovePlayerList *Child(int);
    void Delete();
};
void RemoveDialog::Delete()
{
    char a[200];
    RemovePlayerList *b;
    char c[100];
    int d;
    RemovePlayerList *e;
    int f;
    char g[32];
    b = Child(2001);
    f = b->Index();
    if (f != -1)
        b->Name(f, g);
    else
        g[0] = 0;
    do
    {
        if (!g[0])
        {
            Field();
            playerWM->owner->Ask(playerText->Text(14, a, 200), playerText->Text(15, c, 100), 2);
            break;
        }
        Field();
        if (playerRunning && !strcmp(g, CurrentName()))
        {
            Field();
            playerWM->owner->Ask(playerText->Text(16, a, 200), playerText->Text(15, c, 100), 2);
            break;
        }
        Field();
        d = playerWM->owner->Ask(playerText->Text(17, a, 200), playerText->Text(15, c, 100), 4);
        if (d == 6)
        {
            playerRecord.Delete(g);
            b->Remove(f);
            b->v45();
            Field();
            if (!strcmp(playerRecord.name, g))
            {
                if (0)
                    strcpy(playerRecord.name, 0);
                else
                    playerRecord.name[0] = 0;
                Field();
            }
            Field();
            strcpy(name, playerRecord.name);
            e = Child(2008);
            e->Set(name, 1);
        }
    } while (0);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x426471
inline void Field()
{
    return;
}
extern "C"
{
    int abs(int);
    int boxMagnitude(int);
}
struct LetterDelta
{
    int x, y;
};
struct LetterRect
{
    int l, t, r, b;
};
struct LetterBlock
{
    int pad[2];
    LetterRect rect;
    int x, y;
    char extra[26];
};
struct LetterFont
{
    char pad[19];
    short height;
    int Measure(char *);
};
struct LetterTile
{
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
    virtual int *Color(int *, int, int, int);
    int pad, w, h;
    char gap[78];
    unsigned short low : 3, blend : 1, mode : 4, high : 8;
    int other;
    LetterFont *font;
    char extra[108];
    int ink;
    void Mode(int, int);
    void Draw(int, int, char *);
};
struct CaptionHost
{
    void Get(int, char *, int);
};
extern "C"
{
    extern CaptionHost *captionWords;
    void *memset(void *, int, unsigned);
}
struct CaptionPair
{
    int pad[2];
    LetterTile *second, *first;
    void *owner;
    char gap[8], slots[13], more[0xe6 - 41];
    LetterFont *font;
    int extra[4], l, t, r;
    void Setup(void *, LetterTile *, LetterTile *);
};
void CaptionPair::Setup(void *p, LetterTile *u, LetterTile *v)
{
    char a[80];
    int b, c, d, e, f, g, h, i;
    LetterFont *j;
    int k, l;
    LetterFont *m;
    int n;
    struct
    {
        int v, u;
    } o;
    owner = p;
    first = u;
    second = v;
    captionWords->Get(50, a, 80);
    Field();
    Field();
    b = this->l + (boxMagnitude(r - this->l) + 1 - font->Measure(a)) / 2;
    i = *u->Color(&c, 0, 0, 0);
    u->ink = i;
    Field();
    o.u = u->blend;
    u->blend = 1;
    u->Mode(u->mode, -1);
    Field();
    j = font;
    u->font = j;
    Field();
    u->Color(&d, 224, 224, 224);
    Field();
    u->Draw(b, this->t - 20, a);
    k = *u->Color(&e, 252, 0, 252);
    u->ink = k;
    Field();
    l = *v->Color(&f, 0, 0, 0);
    v->ink = l;
    Field();
    o.v = v->blend;
    v->blend = 1;
    v->Mode(v->mode, -1);
    Field();
    m = font;
    v->font = m;
    Field();
    v->Color(&g, 224, 224, 224);
    Field();
    v->Draw(b, this->t - 20, a);
    n = *v->Color(&h, 252, 0, 252);
    v->ink = n;
    Field();
    memset(slots, -1, 13);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e9ffe
extern "C"
{
    struct GifInfo
    {
        int width, height, colors, aspect;
        char palette[768];
    };
    extern GifInfo gifInfo;
    extern char *gifCursor, *gifSuffix, *gifDecodeStack, *gifBuffer;
    extern short *gifPrefix;
    extern int gifCode, gifInterlace, gifWidth, gifHeight;
    extern void (*gifOutput)();
    void gifLinear();
    void gifRows();
    void gifError(char *, ...);
    int gifByte();
    void gifSkip();
    void gifReset();
    void gifPalette(int, char *);
    void *memcpy(void *, const void *, unsigned);
    int strncmp(const char *, const char *, unsigned);
    extern char gifStart[], gifMagic[], gifBad[], gifScreen[], gifEnd[], gifImage[], gifDecodeSize[];
    GifInfo *ReadGif(char *p)
    {
        int a;
        char b[12];
        char *c, *d, *e;
        gifCursor = p;
        memcpy(b, gifCursor, 6);
        gifCursor += 6;
        c = gifCursor;
        if (!c)
            gifError(gifStart);
        if (strncmp(b, gifMagic, 3))
            gifError(gifBad);
        memcpy(b, gifCursor, 7);
        gifCursor += 7;
        d = gifCursor;
        if (!d)
            gifError(gifScreen);
        gifInfo.width = (b[1] << 8) | (b[0] & 255);
        gifInfo.height = (b[3] << 8) | (b[2] & 255);
        gifInfo.colors = 2 << (b[4] & 7);
        gifInfo.aspect = b[6];
        if (b[4] & 128)
            gifPalette(gifInfo.colors, gifInfo.palette);
        for (;;)
        {
            a = gifByte();
            if (a == 59)
                gifError(gifEnd);
            if (a == 33)
            {
                gifSkip();
                continue;
            }
            if (a != 44)
                continue;
            memcpy(b, gifCursor, 9);
            gifCursor += 9;
            e = gifCursor;
            if (!e)
                gifError(gifImage);
            gifInfo.width = (b[5] << 8) | (b[4] & 255);
            gifInfo.height = ((b[7] - 0) << 8) | (b[6] & 255);
            gifInterlace = b[8] & 64;
            gifInfo.colors = 2 << (b[8] & 7);
            if (b[8] & 128)
                gifPalette(gifInfo.colors, gifInfo.palette);
            gifCode = gifByte();
            if (gifCode < 2 || gifCode >= 12)
                gifError(gifDecodeSize, gifCode);
            break;
        }
        gifPrefix = new short[4096];
        gifSuffix = new char[4096];
        gifDecodeStack = new char[4096];
        gifReset();
        gifWidth = gifInfo.width;
        gifHeight = gifInfo.height;
        gifOutput = gifLinear;
        if (gifInterlace)
        {
            gifBuffer = new char[gifInfo.width * gifInfo.height];
            gifOutput = gifRows;
        }
        gifInfo.colors = 256;
        return &gifInfo;
    }
}
#endif
