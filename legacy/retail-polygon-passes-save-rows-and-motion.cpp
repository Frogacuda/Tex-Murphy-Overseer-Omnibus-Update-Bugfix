#pragma pack(1)
#if RETAIL_ROUTINE == 0x41fe71
inline void Field()
{
    return;
}
struct PageButton
{
    char pad[36];
    int id;
};
struct PageDialog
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
    virtual ~PageDialog();
    void Show();
    int Result();
};
struct PageFind : PageDialog
{
    char pad[315];
    PageFind(PageButton *);
};
struct PagePick : PageDialog
{
    char pad[261];
    int index;
    PagePick(PageButton *);
};
struct PageHelp : PageDialog
{
    char pad[257];
    PageHelp(PageButton *);
};
struct PageHistory
{
    char pad[755];
    int index, count;
    void Set(int i)
    {
        if (count > i)
            index = i;
        return;
    }
    void Go(int);
    int Prev();
    int Next();
};
extern "C" PageHistory *pageHistory;
struct PageLinks
{
    int Current();
    int Get(int);
};
struct PageWindow
{
    char pad[261];
    PageLinks *links;
    int gap[2];
    char changed;
    void End(int);
    void Load(int);
    void Click(PageButton *, int);
};
void PageWindow::Click(PageButton *button, int msg)
{
    int a;
    PagePick *b;
    PageFind *c;
    int d;
    PageHelp *e;
    a = 0;
    Field();
    switch (button->id)
    {
    case 2056:
        pageHistory->Go(30);
        Load(30);
        break;
    case 2057:
        c = new PageFind(button);
        c->Show();
        d = c->Result();
        if (d >= 0)
        {
            pageHistory->Go(d);
            Load(d);
        }
        delete c;
        break;
    case 2058:
        b = new PagePick(button);
        b->Show();
        changed = 0;
        d = b->Result();
        if (d >= 0)
        {
            Load(d);
            pageHistory->Set(b->index);
        }
        delete b;
        break;
    case 2059:
        d = pageHistory->Prev();
        if (d >= 0)
            Load(d);
        break;
    case 2060:
        d = pageHistory->Next();
        if (d >= 0)
            Load(d);
        break;
    case 2050:
        if (msg == 500)
        {
            d = links->Get(links->Current());
            if (d < 0)
                break;
            pageHistory->Go(d);
            Load(d);
        }
        break;
    case 2097:
        e = new PageHelp(button);
        e->Show();
        delete e;
        break;
    case 2:
        End(2);
        break;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x50594c
struct PolyVertex
{
    int pad[4];
    float u, v;
    int more[5], mask;
};
struct PolyUV
{
    float u, v;
};
struct PolyFace
{
    short count;
    unsigned short offset;
    short pad, tex;
    int flags;
};
struct PolyMesh
{
    int count;
    void *points;
    int pad;
    short *ids;
    int gap;
    PolyUV *uv;
    char more[28];
    int extra;
    void *extraPoints;
    int rest[2];
    short *extraIds;
    int other[2];
    PolyUV *extraUV;
};
extern "C" void transformPoly(PolyVertex *, void *, int, void *, void *);
struct PolyPassA
{
    char pad[32], matrix[784], view[84];
    int first;
    char gap[28];
    int state;
    char more[20];
    int *starts, *counts, index;
    PolyFace **faces;
    PolyVertex *vertices;
    int Clip(PolyVertex **, PolyVertex *, PolyFace *, short *);
    void Clipped(PolyVertex *, int, int, int);
    void Emit(PolyVertex *, int, short *, int, int);
    void Run(PolyMesh *, int, PolyFace *);
};
void PolyPassA::Run(PolyMesh *mesh, int n, PolyFace *list)
{
    int a;
    void *b;
    int c, d, e;
    PolyVertex *f;
    int g, h;
    PolyVertex *i;
    int j;
    PolyUV *k;
    short *l;
    PolyFace *m;
    int o;
    state = 0;
    m = list;
    b = mesh->points;
    transformPoly(vertices, mesh->points, mesh->count, matrix, view);
    if (mesh->extra > 0)
    {
        transformPoly(vertices + mesh->count, mesh->extraPoints, mesh->extra, matrix, view);
        j = mesh->count;
    }
    f = vertices + j;
    m = list;
    for (d = 0; n - 0 > d; d++)
    {
        if (m->flags & 0x8000)
        {
            k = mesh->extraUV + m->offset;
            l = mesh->extraIds + m->offset;
            h = j;
        }
        else
        {
            k = mesh->uv + m->offset;
            l = mesh->ids + m->offset;
            h = 0;
        }
        for (o = 0; m->count > o; o++)
        {
            e = l[o] + h;
            vertices[e].u = k->u;
            vertices[e].v = k->v;
            k++;
        }
        g = 255;
        a = 0;
        for (o = 0; m->count > o; o++)
        {
            e = l[o] + h;
            g &= vertices[e].mask;
            a |= vertices[e].mask;
        }
        if (!g)
        {
            if (a)
            {
                c = Clip(&i, vertices + h, m, l);
                if (c > 2)
                {
                    starts[index] = first;
                    counts[index] = c;
                    faces[index] = m;
                    Clipped(i, c, m->tex, 0);
                    index++;
                }
            }
            else
            {
                starts[index] = first;
                counts[index] = m->count;
                faces[index] = m;
                Emit(vertices + h, m->count, l, m->tex, 0);
                index++;
            }
        }
        m++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x505fbb
struct PolyVertex
{
    int pad[4];
    float u, v;
    int more[5], mask;
};
struct PolyUV
{
    float u, v;
};
struct PolyFace
{
    short count;
    unsigned short offset;
    short pad, tex;
    int flags;
};
struct PolyMesh
{
    int count;
    void *points;
    int pad;
    short *ids;
    int gap;
    PolyUV *uv;
    char more[28];
    int extra;
    void *extraPoints;
    int rest[2];
    short *extraIds;
    int other[2];
    PolyUV *extraUV;
};
extern "C" void transformPoly(PolyVertex *, void *, int, void *, void *);
struct PolyPassB
{
    char pad[32], matrix[784], view[84];
    int first;
    char gap[28];
    int state;
    char more[20];
    int *starts, *counts, index;
    PolyFace **faces;
    PolyVertex *vertices;
    int Clip(PolyVertex **, PolyVertex *, PolyFace *, short *);
    void Clipped(PolyVertex *, int, int, int);
    void Emit(PolyVertex *, int, short *, int, int);
    void Run(PolyMesh *, int, PolyFace *);
};
void PolyPassB::Run(PolyMesh *mesh, int n, PolyFace *list)
{
    int a;
    void *b;
    int c, d, e;
    PolyVertex *f;
    int g, h;
    PolyVertex *i;
    int j;
    PolyUV *k;
    short *l;
    PolyFace *m;
    int o;
    m = list;
    b = mesh->points;
    transformPoly(vertices, mesh->points, mesh->count, matrix, view);
    if (mesh->extra > 0)
    {
        transformPoly(vertices + mesh->count, mesh->extraPoints, mesh->extra, matrix, view);
        j = mesh->count;
    }
    f = vertices + j;
    m = list;
    for (d = 0; n - 0 > d; d++)
    {
        if (m->flags & 0x8000)
        {
            k = mesh->extraUV + m->offset;
            l = mesh->extraIds + m->offset;
            h = j;
        }
        else
        {
            k = mesh->uv + m->offset;
            l = mesh->ids + m->offset;
            h = 0;
        }
        for (o = 0; m->count > o; o++)
        {
            e = l[o] + h;
            vertices[e].u = k->u;
            vertices[e].v = k->v;
            k++;
        }
        g = 255;
        a = 0;
        for (o = 0; m->count > o; o++)
        {
            e = l[o] + h;
            g &= vertices[e].mask;
            a |= vertices[e].mask;
        }
        if (!g)
        {
            if (a)
            {
                c = Clip(&i, vertices + h, m, l);
                if (c > 2)
                {
                    starts[index] = first;
                    counts[index] = c;
                    faces[index] = m;
                    Clipped(i, c, m->tex, 0);
                    index++;
                }
            }
            else
            {
                starts[index] = first;
                counts[index] = m->count;
                faces[index] = m;
                Emit(vertices + h, m->count, l, m->tex, 0);
                index++;
            }
        }
        m++;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x466e5a
enum
{
    slotDate = 16,
    slotTime = 25,
    slotScore = 65,
    slotName = 84,
    slotDigits = 135
};
struct SaveRecord
{
    char pad[65], slot;
    short year;
    char month, day, hour, minute, second, text[149], place;
    short score;
};
struct SaveList
{
    void Add(char *, int);
};
struct SaveStrings
{
    char *Get(int, char *, int);
};
extern "C"
{
    extern SaveStrings *saveStrings;
    extern int usedSlots[];
    extern char saveFmt[], pointsFmt[];
    unsigned strlen(const char *);
    char *strcpy(char *, const char *);
    char *strncpy(char *, const char *, unsigned);
    void *memset(void *, int, unsigned);
    int sprintf(char *, const char *, ...);
    void saveDate(char *, short *);
    void saveTime(char *, char *);
    void saveLabel(SaveRecord *, char *, int);
    void AppendSave(SaveList *list, SaveRecord *rec, char *file)
    {
        char a[100], b[284];
        int c, d;
        c = strlen(file) - 3;
        d = file[c] - 48;
        c++;
        d *= 10;
        d += file[c] - 48;
        c++;
        d *= 10;
        d += file[c] - 48;
        if (d >= 0 && d <= 999)
            usedSlots[d >> 5] |= 1 << (d & 31);
        memset(b, 32, 283);
        strncpy(b + slotDigits, file + (strlen(file) - 3), 3);
        b[10] = rec->year + 32;
        b[11] = rec->month + 32;
        b[12] = rec->day + 32;
        b[13] = rec->hour + 32;
        b[14] = rec->minute + 32;
        b[15] = rec->second + 32;
        saveDate(b + slotDate, &rec->year);
        b[16 + strlen(b + slotDate)] = 32;
        saveTime(b + slotTime, &rec->hour);
        b[25 + strlen(b + slotTime)] = 32;
        c = sprintf(b + 71, saveFmt, saveStrings->Get(21, a, 100), rec->slot);
        b[c + 71] = 32;
        saveLabel(rec, b + slotName, 51);
        b[84 + strlen(b + slotName)] = 32;
        c = sprintf(b + slotScore, pointsFmt, rec->score);
        b[c + 65] = 32;
        strcpy(b + 34, saveStrings->Get(rec->place + 7000, a, 100));
        b[34 + strlen(b + 34)] = 32;
        strcpy(b + 139, rec->text);
        list->Add(b, 0);
        return;
    }
}
#endif

#if RETAIL_ROUTINE == 0x48f8a0
enum
{
    walkLoop = 0,
    walkOnce = 2,
    walkEnabled = 2,
    walkLimit = 540,
    audioDone = 3
};
inline void Field()
{
    return;
}
struct WalkStep
{
    int delay, back, forward;
};
struct Walker
{
    int type, x, unused, mode;
    char pad[12];
    int sprite;
    char rest[36];
    int count, ticks, frame;
    char sprites[13];
    int dir, flags, extra;
    Walker *next;
};
struct WalkAudio
{
    int Status(int);
};
extern "C"
{
    extern WalkAudio *walkAudio;
    extern WalkStep walkFirst[], walkSecond[], walkForward[], walkBack[];
}
struct WalkScene
{
    char pad[501];
    int timer;
    char paused;
    char gap[1451];
    Walker *head;
    char tail[16];
    int sound, playing;
    void Stop();
    void Expire();
    void Update();
    void Finish(Walker *);
    void Erase(Walker *);
    int CanMove(Walker *);
    void Draw();
    void Render();
    void Advance();
    void Tick(int);
};
void WalkScene::Tick(int msg)
{
    Walker *a;
    int b, c, d, e;
    WalkStep *f;
    int g, h, i;
    i = h = 0;
    Field();
    e = d = c = b = 0;
    Field();
    if (!msg)
    {
        if (playing)
        {
            g = walkAudio->Status(sound);
            if (!g || g == audioDone)
            {
                Stop();
                playing = 0;
            }
        }
        return;
    }
    if (paused)
        return;
    timer--;
    if (!timer)
        Expire();
    Update();
    for (a = head; a; a = a->next)
    {
        switch (a->mode)
        {
        case walkOnce:
            a->ticks--;
            if (!a->ticks)
            {
                a->frame++;
                if (a->frame - 0 == a->count)
                {
                    Finish(a);
                    break;
                }
                Erase(a);
                a->sprite = a->sprites[a->frame];
                if (!a->type)
                    f = walkFirst;
                else
                    f = walkSecond;
                f += a->frame;
                a->x += f->forward;
                a->ticks = f->delay;
            }
            break;
        case walkLoop:
            if (a->flags & walkEnabled)
            {
                if (a->ticks > 1)
                {
                    a->ticks--;
                    break;
                }
                if (!CanMove(a))
                    break;
                a->ticks--;
                if (!a->type)
                    f = walkForward;
                else
                    f = walkBack;
                f += a->frame;
                Erase(a);
                a->frame += a->dir;
                if (a->frame < 0)
                    a->frame = a->count - 1;
                else if (a->frame - 0 >= a->count)
                    a->frame = 0;
                a->sprite = a->sprites[a->frame];
                if (a->dir > 0)
                    a->x += (f->forward) * a->dir;
                else
                    a->x += (f->back) * a->dir;
                if (a->x < 0)
                    a->x = 0;
                if (!a->type && a->x > walkLimit)
                    a->x = 540;
                a->ticks = f->delay;
            }
            break;
        }
    }
    Draw();
    Render();
    Advance();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f7cd8
struct TileGrid
{
    char pad[600];
    int top, bottom, unused, left, right, gap;
    void (*tile)(int, int);
    void Edges(int, int);
};
void TileGrid::Edges(int pixels, int pitch)
{
    int col, row, dest;
    for (row = 0; top > row; row++)
        for (col = 0; col < 20; col++)
        {
            // Retail tile origin = pixels + row * 32 * pitch + col * 64.
            __asm {
mov eax,row
shl eax,5
and eax,-2
imul eax,pitch
mov ecx,eax
add eax,eax
sub eax,ecx
mov ecx,col
shl ecx,6
add eax,ecx
add eax,pixels
mov dest,eax
            }
            tile(dest, pitch);
        }
    for (row = bottom; row < 15; row++)
        for (col = 0; col < 20; col++)
        {
            // Retail tile origin = pixels + row * 32 * pitch + col * 64.
            __asm {
mov eax,row
shl eax,5
and eax,-2
imul eax,pitch
mov ecx,eax
add eax,eax
sub eax,ecx
mov ecx,col
shl ecx,6
add eax,ecx
add eax,pixels
mov dest,eax
            }
            tile(dest, pitch);
        }
    for (col = 0; left > col; col++)
        for (row = top; bottom > row; row++)
        {
            // Retail tile origin = pixels + row * 32 * pitch + col * 64.
            __asm {
mov eax,row
shl eax,5
and eax,-2
imul eax,pitch
mov ecx,eax
add eax,eax
sub eax,ecx
mov ecx,col
shl ecx,6
add eax,ecx
add eax,pixels
mov dest,eax
            }
            tile(dest, pitch);
        }
    for (col = right; col < 20; col++)
        for (row = top; bottom > row; row++)
        {
            // Retail tile origin = pixels + row * 32 * pitch + col * 64.
            __asm {
mov eax,row
shl eax,5
and eax,-2
imul eax,pitch
mov ecx,eax
add eax,eax
sub eax,ecx
mov ecx,col
shl ecx,6
add eax,ecx
add eax,pixels
mov dest,eax
            }
            tile(dest, pitch);
        }
    return;
}
#endif
