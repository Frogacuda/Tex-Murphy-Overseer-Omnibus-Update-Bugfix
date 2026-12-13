#pragma pack(1)
#if RETAIL_ROUTINE == 0x4a1a6c
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect *Intersect(Rect *, Rect);
    int Valid()
    {
        if (l == -1 && r == -1 && t == -1 && b == -1)
            return 0;
        return 1;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 - 0 - 0 - 0 < vb)
            {
                t = vt;
                b = vb;
            }
            else
            {
                t = vb;
                b = vt;
            }
        }
        else
        {
            l = vl;
            r = vr;
            t = vt;
            b = vb;
        }
        return;
    }
};
extern "C"
{
    int boxMagnitude(int);
    int ratioFixed(int, int);
}
struct BlitPort
{
    virtual void v0();
    virtual int *Pixel(int *, int, int);
    virtual void v2();
    virtual int *Skip(int *, int, int);
    virtual int *Next(int *, int, int);
    int unused, w, h, bits, pitch, x, y;
    Rect box;
    char pad[20];
    int pixels;
    char gap[80];
    BlitPort *source;
    int tmp[2], sx, unused1, dx, sy, unused2, dy;
    char more[32];
    int fraction, whole;
    void Source(BlitPort *);
    int *Plot(int *, int, int, int);
    void Scale(int u, int v)
    {
        sx = u;
        sy = v;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Restore(int u, int v)
    {
        u += 0;
        v += 0;
        sx = u;
        sy = v;
        if (!sx)
            dx = 0;
        else
            dx = ratioFixed(65536, sx);
        if (!sy)
            dy = 0;
        else
            dy = ratioFixed(65536, sy);
        whole = dx >> 16;
        fraction = dx << 16;
        return;
    }
    void Blit(int, int, BlitPort *);
};
void BlitPort::Blit(int u, int v, BlitPort *p)
{
    int a, b;
    Rect c;
    int d, e, f;
    BlitPort *g;
    int h, i;
    Rect j;
    int k, l, m, n;
    struct
    {
        int next, x, y, step, skip, src;
    } o;
    Field();
    g = source;
    o.y = sy;
    o.x = sx;
    b = o.x;
    a = o.y;
    Field();
    Field();
    if (!pixels)
        return;
    if (this == p)
        return;
    u += x;
    v += y;
    Field();
    Field();
    j.Set(u, v, p->w + u - 1, p->h + v - 1);
    box.Intersect(&c, j);
    if (c.Valid())
    {
        Source(p);
        Scale(65536, 65536);
        d = boxMagnitude(c.r - c.l) + 1;
        Field();
        e = boxMagnitude(c.b - c.t) + 1;
        Field();
        Field();
        Field();
        i = *Pixel(&k, c.l, c.t);
        h = *p->Pixel(&l, 0, 0);
        Field();
        if (c.t > v)
        {
            Field();
            h = *p->Pixel(&m, 0, c.t - v);
        }
        Field();
        if (c.l > u)
        {
            Field();
            h = *p->Skip(&n, h, c.l - u);
        }
        for (f = 0; f - 0 < e;
             f++, o.next = h, o.next += p->pitch, o.src = o.next, Field(), h = o.src, i = *Next(&o.skip, i, d))
            i = *Plot(&o.step, h, i, d);
        Source(g);
        Restore(b, a);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ff20c
struct UnpackRef
{
    int count, base, ids[3];
};
struct UnpackImage
{
    int w, h, pad[5], pos, unused;
};
struct UnpackUV
{
    float u, v;
};
struct UnpackColor
{
    char r, g, b, a;
};
extern "C"
{
    __declspec(dllimport) int __stdcall _llseek(int, int, int);
    __declspec(dllimport) int __stdcall _lread(int, void *, int);
    void unpackImage(int, int, char *, void *, void *, int, int, int, int);
}
struct UnpackSet
{
    int file, unused, *offsets, pad[4];
    char *buffer, *gamma;
    int skip, mode, scaled, tmp;
    UnpackUV *scale;
    char gap[32];
    int count;
    char more[40];
    UnpackImage *images;
    int spare;
    UnpackRef *refs;
    int Get(int, int, short *, int);
};
int UnpackSet::Get(int id, int index, short *dest, int flags)
{
    UnpackColor a[256];
    int b, c;
    short *d;
    char e[0x2040];
    UnpackImage *f;
    char g[0x11800];
    int h, i, j;
    char *k;
    int l;
    UnpackRef *m;
    int n;
    struct
    {
        int num;
        char *src;
        short table[256];
        int x;
    } o;
    if (id < 0 || count < id || !dest || !file)
        return 0;
    m = &refs[id];
    if (m->count <= index)
        return 0;
    o.num = m->ids[index];
    f = &(images - 0 - 0 - 0 - 0 - 0)[o.num];
    if (_llseek(file, f->pos, 0) == -1)
        return 0;
    if (!_lread(file, a, 1024))
        return 0;
    k = (char *)a;
    for (l = 0; l < 256; l++)
    {
        k[0] = gamma[k[0]];
        k[1] = gamma[k[1]];
        k[2] = gamma[k[2]];
        k += 4;
    }
    unpackImage(file, (offsets - 0 - 0 - 0 - 0 - 0)[o.num], buffer, e, g, 0, 0, 0, 0);
    if (mode == 4)
    {
        for (l = 0; l < 256; l++)
        {
            i = a[l].r >> 3;
            c = a[l].g >> 2;
            n = a[l].b >> 3;
            o.table[l] = (c << 5) | (i << 11) | n;
        }
    }
    else
    {
        for (l = 0; l < 256; l++)
        {
            i = a[l].r >> 3;
            c = a[l].g >> 3;
            n = a[l].b >> 3;
            o.table[l] = (c << 5) | (i << 10) | n;
        }
    }
    j = 0;
    h = f->w;
    b = f->h;
    if (scaled)
    {
        h = (int)(h * scale[id].u);
        b = (int)(b * scale[id].v);
        j = f->w - h;
    }
    o.src = buffer;
    d = dest;
    for (l = 0; b - 0 - 0 - 0 - 0 - 0 > l; l++)
    {
        for (o.x = 0; h - 0 - 0 - 0 - 0 - 0 > o.x; o.x++)
        {
            *d = o.table[*o.src];
            d++;
            o.src++;
        }
        d += j;
    }
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x491092
inline void Field()
{
    return;
}
struct FilmEntry
{
    char *name;
    float rate, offset;
};
struct FilmMouse
{
    void Hide(int);
    void Show();
};
struct FilmSurface
{
    char pad[68];
    int pixels;
};
struct FilmUI
{
    int pad[7];
    FilmSurface *screen;
    char gap[180];
    FilmMouse *mouse;
};
struct FilmScene
{
    void Start();
    void Pause();
    void Resume();
    void Done();
};
struct FilmConfig
{
    char skip[281];
    int mode;
    char gap[95];
    int smk, big;
    void Set(int v)
    {
        smk = v;
        return;
    }
    void Save();
};
struct FilmApp
{
    char pad[0x1a7e];
    int buffer;
};
struct FilmDisk
{
    int Open(char *, int);
    void Read(int, void *, int);
    void Close(int);
};
extern "C"
{
    extern FilmDisk *filmDisk;
    extern FilmConfig *filmConfig;
    extern FilmApp *filmApp;
    extern FilmScene *filmScene;
    extern FilmUI *filmUI;
    extern FilmEntry filmRates[];
    extern char filmSkip;
    int filmExists(char *);
    int filmFind(char *, int);
    int filmQuiet();
    void filmPause();
    void filmResume();
    void filmReset();
    int filmMCI(char *, int, int, int, float, int, float);
    int filmSMK(char *, int, int, float, int, float);
    void filmCopy(int, int);
    unsigned strlen(const char *);
    int strcmp(const char *, const char *);
}
struct FilmPlayer
{
    int pad[4], enabled, type, playing;
    void Set(int);
    int Ready();
    void AVI(int);
    int Play(char *, int, int, int);
};
int FilmPlayer::Play(char *path, int u, int v, int opt)
{
    float a;
    int b, c;
    float d;
    unsigned e;
    char *f;
    int g;
    char h[16];
    c = 0;
    b = 0;
    if (!path)
        return 0;
    if (!filmExists(path) && !filmFind(path, 1))
        return 0;
    playing = 1;
    filmUI->mouse->Hide(1);
    a = 0.93f;
    d = 0;
    f = path + (strlen(path) - 7);
    for (e = 0; e < 64; e++)
        if (!strcmp(filmRates[e].name, f))
        {
            a = filmRates[e].rate;
            d = filmRates[e].offset;
            break;
        }
    if (filmScene)
    {
        filmScene->Start();
        filmScene->Pause();
    }
    if (!filmQuiet())
    {
        filmPause();
        b = 1;
    }
retry:
    switch (type)
    {
    case 1:
        if (enabled)
        {
            Set(0);
            if (Ready())
            {
                c = filmMCI(path, 6, u, v, a, opt, d);
                Field();
                Field();
                Field();
                filmCopy(filmApp->buffer, filmUI->screen->pixels);
            }
            Field();
            if (!filmSkip)
                Set(0);
            Field();
        }
        break;
    case 2:
        if (enabled)
        {
            if (Ready())
            {
                AVI(1);
                c = filmMCI(path, 2, u, 1, (float)opt, 0, 0);
                Field();
                Field();
                Field();
                filmCopy(filmApp->buffer, filmUI->screen->pixels);
            }
            Field();
        }
        break;
    case 3:
        Field();
        Field();
        c = filmSMK(path, filmConfig->mode, filmConfig->big ? 0x200000 : 0x100000, a, opt, d);
        break;
    default:
        g = filmDisk->Open(path, 0);
        if (g)
        {
            filmDisk->Read(g, h, 16);
            filmDisk->Close(g);
            if (h[0] == 83 && h[1] == 77 && h[2] == 75 && h[3] == 50)
            {
                filmConfig->Set(1);
                filmConfig->Save();
                type = 3;
            }
            else if (h[9] == 65 && h[10] == 86 && h[11] == 73)
                type = 2;
            else
            {
                filmConfig->Set(0);
                filmConfig->Save();
                type = 1;
            }
            goto retry;
        }
        break;
    }
    __asm { fninit }
    if (b)
    {
        filmResume();
        filmReset();
    }
    if (filmScene)
    {
        filmScene->Resume();
        filmScene->Done();
    }
    filmUI->mouse->Show();
    playing = 0;
    return c;
}
#endif

#if RETAIL_ROUTINE == 0x409ff4
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 < vb)
            {
                t = vt;
                b = vb;
            }
            else
            {
                t = vb;
                b = vt;
            }
        }
        else
        {
            l = vl;
            r = vr;
            t = vt;
            b = vb;
        }
        return;
    }
};
struct MovePort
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
    virtual void RGB(int *, int, int, int);
    char pad[96];
    int font;
    void Copy(int, int, MovePort *, Rect);
    void Text(int, int, char *);
};
struct MoveUI
{
    MovePort *Begin(int);
    void End();
};
extern "C"
{
    extern MoveUI *moveUI;
    extern int moveRows[], moveRight, moveBottom, moveLeft, moveTop;
}
struct MoveSlot
{
    int id, text, value;
    char state;
};
struct MoveList
{
    char pad[20];
    int x, y;
    char gap[229];
    MovePort *back, *front;
    char tmp[0x540 - 0x109];
    int font;
    char unused[0x1337 - 0x544];
    short *data;
    char extra[28], visible[8], skip[20], active[8];
    int mask;
    MoveSlot slots[8];
    char tail[0x155b - 0x13e7];
    char *names[9];
    void Reset();
    void Show(int, int);
    void Update(int, int);
    void Render(int);
};
void MoveList::Render(int refresh)
{
    int a;
    struct
    {
        int x, y;
    } b;
    int c;
    short *d;
    int e;
    short f[8];
    struct
    {
        int x, y;
    } g;
    char h[8];
    Rect i;
    MovePort *j;
    int k, l, m, n;
    struct
    {
        int left, top, right, bottom;
        MovePort *front;
        int f2;
        MovePort *back;
        int f1;
    } o;
    h[0] = 5;
    h[1] = 1;
    h[2] = 6;
    h[3] = 2;
    h[4] = 3;
    h[5] = 0;
    h[6] = 7;
    h[7] = 4;
    g.x = g.y = 0;
    Field();
    b.x = b.y = 0;
    Field();
    Reset();
    o.f1 = font;
    o.back = back;
    o.back->font = o.f1;
    Field();
    o.f2 = font;
    o.front = front;
    o.front->font = o.f2;
    Field();
    d = data;
    mask = *d++;
    for (e = 0; e < 8; e++)
        if (mask & (1 << e))
            f[e] = *d++;
    for (e = 0; e < 8; e++)
    {
        a = h[e];
        slots[e].id = a;
        if (a == 4 && (mask & 256))
            c = 8;
        else
            c = a;
        if (mask & (1 << a))
        {
            slots[e].text = c;
            slots[e].value = f[a];
            slots[e].state = 1;
            visible[e] = 1;
            active[e] = 1;
            Show(e, 0);
            Update(e, 0);
            back->RGB(&k, 224, 224, 224);
            front->RGB(&l, 224, 224, 224);
        }
        else
        {
            visible[e] = 0;
            active[e] = 0;
            Show(e, 0);
            Update(e, 0);
            if (slots[e].state == 2)
                continue;
            slots[e].state = 0;
            back->RGB(&m, 64, 64, 64);
            front->RGB(&n, 64, 64, 64);
        }
        back->Text(476, moveRows[e] + 1, names[c]);
        front->Text(476, moveRows[e] + 1, names[c]);
    }
    if (refresh)
    {
        j = moveUI->Begin(0);
        Field();
        Field();
        Field();
        Field();
        o.bottom = moveBottom;
        o.right = moveRight;
        o.top = moveTop;
        o.left = moveLeft;
        i.Set(o.left, o.top, o.right - 0, o.bottom);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        j->Copy(x + i.l, y + i.t, front, i);
        moveUI->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x449d1d
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Grow()
    {
        l -= 2;
        t -= 2;
        r += 2;
        b += 2;
        return *this;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt < vb)
            {
                t = vt;
                b = vb;
            }
            else
            {
                t = vb;
                b = vt;
            }
        }
        else
        {
            l = vl;
            r = vr;
            t = vt;
            b = vb;
        }
        return;
    }
};
struct SlotPort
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
    virtual int *RGB(int *, int, int, int);
    char pad[64];
    int pixels;
    char gap[16];
    int mode;
    short unused;
    unsigned short low : 3, key : 1, blend : 4;
    char rest[48];
    int ink, palette;
    char more[60];
    int mask;
    void Key()
    {
        int old = key;
        key = 1;
        Mode(blend, -1);
        return;
    }
    void Mode(int, int);
    void Copy(int, int, SlotPort *, Rect);
    void Blit(int, int, SlotPort *);
    void Box(Rect);
};
struct MarkXY
{
    int x, y;
};
struct MarkItem
{
    int pad[2];
    Rect box;
    char gap[34];
};
struct MarkUI
{
    SlotPort *Begin(int);
    void End();
};
extern "C"
{
    extern MarkUI *markUI;
    int boxMagnitude(int);
}
struct MarkPanel
{
    char pad[20];
    int x, y;
    char gap[0x582 - 28];
    MarkItem items[6];
    char other[0x120b - 0x582 - 348];
    SlotPort *image;
    Rect box;
    void Show(int);
};
void MarkPanel::Show(int active)
{
    MarkItem *a;
    SlotPort *b;
    MarkXY c;
    int d;
    Rect e, f, g;
    int h;
    Rect i;
    MarkXY j;
    Rect k;
    MarkXY l;
    Rect m;
    MarkXY n;
    c.x = 0;
    c.y = 0;
    Field();
    if (active)
    {
        c.y = boxMagnitude(box.b - box.t) + 1;
        Field();
    }
    b = markUI->Begin(0);
    h = *b->RGB(&d, 252, 0, 252);
    b->mask = h;
    Field();
    b->Key();
    a = &items[0];
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    j = c;
    i.b = box.b + j.y;
    i.r = box.r + j.x;
    i.t = box.t + j.y;
    i.l = box.l + j.x;
    e.Set(i.l - 0, i.t, i.r, i.b - 0 - 0);
    Field();
    b->Copy((x - 0 - 0) + a->box.l - 15, (y - 0 - 0) + a->box.t, image, e);
    a = &items[4];
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    l = c;
    k.b = box.b + l.y;
    k.r = box.r + l.x;
    k.t = box.t + l.y;
    k.l = box.l + l.x;
    f.Set(k.l - 0, k.t - 0, k.r, k.b);
    Field();
    b->Copy((x - 0 - 0) + a->box.l - 15, (y - 0 - 0) + a->box.t, image, f);
    a = &items[5];
    Field();
    Field();
    Field();
    Field();
    Field();
    Field();
    n = c;
    m.b = box.b + n.y;
    m.r = box.r + n.x;
    m.t = box.t + n.y;
    m.l = box.l + n.x;
    g.Set(m.l - 0, m.t - 0, m.r, m.b);
    Field();
    b->Copy((x - 0 - 0) + a->box.l - 15, (y - 0 - 0) + a->box.t, image, g);
    markUI->End();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x452f5b
struct WordFont
{
    int Width(char *);
};
inline void Field()
{
    return;
}
struct Rect
{
    int l, t, r, b;
    Rect Grow()
    {
        l -= 2;
        t -= 2;
        r += 2;
        b += 2;
        return *this;
    }
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 < vb)
            {
                t = vt;
                b = vb;
            }
            else
            {
                t = vb;
                b = vt;
            }
        }
        else
        {
            l = vl;
            r = vr;
            t = vt;
            b = vb;
        }
        return;
    }
};
struct SlotPort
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
    virtual int *RGB(int *, int, int, int);
    char pad[64];
    int pixels;
    char gap[16];
    int mode;
    short unused;
    unsigned short low : 3, key : 1, blend : 4;
    char rest[4];
    WordFont *font;
    char more[108];
    void Text(int, int, char *);
    int mask;
    void Mode(int, int);
    void Copy(int, int, SlotPort *, Rect);
    void Blit(int, int, SlotPort *);
    void Box(Rect);
};
struct WordXY
{
    int x, y;
};
struct WordUI
{
    SlotPort *Begin(int);
    void End();
};
extern "C"
{
    extern WordUI *wordUI;
    extern char codeSolved;
    int padCompare(char *, char *);
    int padChar(int);
    void *memcpy(void *, const void *, unsigned);
}
struct WordLock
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
    virtual void Submit(int);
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
    virtual void Hide(int);
    char gap[16];
    int x, y;
    char pad[104];
    int first, skip[4], second;
    char more[109];
    int input;
    char before[137];
    WordFont *font;
    char fill[0xc9f - 0x19a], flags;
    Rect box;
    int cursor, pos, width;
    char answer[20], text[20], done;
    void Base(int);
    void Key(int);
};
void WordLock::Key(int ch)
{
    SlotPort *a;
    int b;
    WordXY c;
    int d;
    Rect e;
    int f;
    Rect g;
    int h;
    WordFont *i;
    int j, k, l, o;
    Rect m;
    WordXY n;
    Field();
    Field();
    Field();
    Field();
    k = y;
    l = x;
    c.x = l;
    c.y = k;
    Field();
    if ((flags & 1) && padChar(ch))
    {
        a = wordUI->Begin(0);
        if (text[pos])
        {
            d = font->Width(text + pos);
            Field();
            b = box.r + width + 5 - d;
            Field();
            Field();
            e.Set(b, box.t, (b - 0 - 0 - 0) + d - 1, box.b);
            j = a->mode;
            a->mode = 1;
            Field();
            a->RGB(&f, 0, 0, 0);
            n = c;
            m.b = n.y + e.b;
            m.r = e.r + n.x;
            m.t = n.y + e.t;
            m.l = n.x + e.l;
            g.Set(m.l - 0, m.t - 0, m.r, m.b);
            Field();
            a->Box(g);
        }
        text[pos] = ch;
        if (cursor)
            Hide(0);
        o = a->key;
        a->key = 1;
        a->Mode(a->blend, -1);
        Field();
        i = font;
        a->font = i;
        Field();
        a->RGB(&h, 208, 208, 208);
        width = font->Width(text);
        d = font->Width(text + pos);
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        a->Text((x - 0 - 0 - 0 - 0 - 0 - 0 - 0) + box.r + width + 5 - d, (y - 0 - 0 - 0 - 0 - 0 - 0 - 0) + box.t,
                text + pos);
        wordUI->End();
        if (pos < 18)
            pos++;
        if (!padCompare(text, answer))
            Submit(13);
    }
    if (!(flags & 1))
        input = 0;
    Base(ch);
    if (flags & 1)
    {
        Field();
        if (codeSolved == 3)
        {
            second = 0;
            first = 0;
            done = 1;
            memcpy(text, answer, 20);
            Submit(13);
        }
    }
    return;
}
#endif
