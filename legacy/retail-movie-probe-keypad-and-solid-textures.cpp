#pragma pack(1)
#if RETAIL_ROUTINE == 0x42160a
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
            if (vb > vt)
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
struct MoviePort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~MoviePort();
    int unused, w, h;
    char gap[78];
    unsigned short low : 3, key : 1, blend : 4;
    int Key()
    {
        int a = key;
        key = 0;
        Mode(blend, -1);
        return a;
    }
    void Mode(int, int);
    MoviePort *Extract(Rect);
    void Blit(int, int, MoviePort *);
};
struct MovieHost
{
    int pad, window;
    char gap[20];
    MoviePort *screen;
    MoviePort *Begin(int);
    void End();
};
struct MovieSettings
{
    char pad[281];
    int volume;
};
struct MovieFolder
{
    char path[80];
    MovieFolder()
    {
        path[0] = 0;
        return;
    }
    int Locate(int);
};
struct MovieEngine
{
    void Open(char *, int, int, int);
    void Play(int);
};
struct MovieLibrary
{
    void Stop();
};
struct MovieEntry
{
    char pad[20], name[260];
};
extern "C"
{
    extern MovieHost *movieHost;
    extern MovieSettings *movieSettings;
    extern MovieEngine *movieEngine;
    extern MovieLibrary movieLibrary;
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int _findfirst(const char *, MovieEntry *);
    void ProbeMovie(int id, char *name)
    {
        MovieEntry a;
        MovieFolder b;
        char c[128], d[128];
        MoviePort *e, *f;
        Rect g;
        char *h;
        if (!name || !id)
            return;
        movieLibrary.Stop();
        if (b.Locate(0))
        {
            Field();
            Field();
            Field();
            Field();
            g.Set(0, 0, movieHost->screen->w, movieHost->screen->h);
            Field();
            e = movieHost->Begin(movieHost->window);
            f = e->Extract(g);
            movieHost->End();
            strcpy(c, b.path);
            Field();
            strcat(c, name);
            strcpy(d, c);
            strcat(d, ".*");
            if (_findfirst(d, &a) != -1)
            {
                h = a.name;
                while (*h != 46)
                {
                    if (!*h)
                        return;
                    h++;
                }
                strcat(c, h);
                Field();
                movieEngine->Open(c, movieSettings->volume, 0, 1);
                movieEngine->Play(0);
                Field();
                e = movieHost->Begin(movieHost->window);
                e->Mode(0, -1);
                e->Key();
                Field();
                Field();
                e->Blit(g.l, g.t, f);
                movieHost->End();
            }
            delete f;
            f = 0;
        }
        return;
    }
}
#endif

#if RETAIL_ROUTINE == 0x418bc7
inline void Field()
{
    return;
}
struct LampXY
{
    int x, y;
};
struct Rect
{
    int l, t, r, b;
    void Top(int y)
    {
        t = y;
        return;
    }
    Rect Add(LampXY p)
    {
        LampXY q = p;
        l += q.x;
        t += q.y;
        r += q.x;
        b += q.y;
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
            if (vb > vt)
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
struct PanelPort
{
    void Copy(int, int, PanelPort *, Rect);
    void Blit(int, int, PanelPort *);
};
struct PanelItem
{
    int id;
    PanelPort *image;
    Rect box;
    char gap[14];
    PanelPort *mask;
    char pad[8];
    PanelItem *next;
};
struct PanelText
{
    char *Get(int, char *, int);
};
struct PanelUI
{
    PanelPort *Begin(int);
    void End();
};
extern "C"
{
    extern PanelUI *panelUI;
    extern PanelText *panelText;
    void panelDelay(int, int);
    void panelSound(int);
    int boxMagnitude(int);
    char *_strupr(char *);
    unsigned strlen(const char *);
}
struct PanelLamp
{
    char pad[20];
    int x, y;
    char gap[229];
    PanelPort *back, *front;
    char more[3991];
    PanelItem *head;
    char end[391], states[16];
    int id;
    char tail[34], name[43];
    int len;
    void Clear(Rect);
    void Update(Rect);
    void Refresh(int);
    void Reset();
    void Done();
    void Remove(PanelItem *);
};
void PanelLamp::Remove(PanelItem *item)
{
    LampXY a;
    PanelItem *b;
    Rect c;
    PanelPort *d;
    int e;
    d = panelUI->Begin(0);
    a.x = 1000;
    a.y = 1000;
    Field();
    Field();
    Field();
    c.Set(0, 0, boxMagnitude(item->box.r - item->box.l), boxMagnitude(item->box.b - item->box.t));
    Field();
    Field();
    front->Copy(item->box.l, item->box.t, back, item->box);
    for (b = head; b; b = b->next)
        if (b - 0 != item)
        {
            Field();
            Field();
            front->Blit(b->box.l, b->box.t, b->image);
        }
    Clear(item->box);
    do
    {
        Field();
        c.Top(c.t + 3);
        Update(item->box);
        Field();
        Field();
        if (c.t - 0 <= c.b)
        {
            Field();
            Field();
            front->Copy(item->box.l, item->box.t, item->mask, c);
        }
        Field();
        Field();
        Field();
        Field();
        Field();
        Field();
        d->Copy((x - 0 - 0) + item->box.l, (y - 0 - 0) + item->box.t, front, item->box);
        panelDelay(40, 0);
        Field();
        Field();
    } while (c.t - 0 <= c.b);
    panelUI->End();
    item->box.Add(a);
    id = item->id;
    panelSound(id * 2 + 654);
    states[id] = 2;
    Refresh(1);
    Reset();
    Done();
    panelText->Get(id + 500, name, 15);
    _strupr(name);
    for (e = strlen(name); len > e; e++)
        name[e] = 32;
    name[len] = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x464111
extern "C"
{
    char *strcpy(char *, const char *);
    void *memmove(void *, const void *, unsigned);
}
struct DiscRecord
{
    char name[13];
    char date[8];
    char time[8];
    int i0;
    int i1;
    int i2;
    int i3;
    int i4;
    char title[80];
    int j0;
    int j1;
    char path[80];
    char label[32];
    int k0;
    int k1;
    int k2;
    int k3;
    int k4;
    int k5;
    int k6;
    int k7;
    int k8;
    int k9;
    int k10;
    int k11;
    int k12;
    int k13;
    int k14;
    int k15;
    int k16;
    int k17;
    int k18;
    int k19;
    int k20;
    int k21;
    int k22;
    char data[27];
    char flags[8];
    int v0;
    int v1;
    int v2;
    int v3;
    char bits[32];
    int u0;
    char header[20];
    DiscRecord &operator=(const DiscRecord &);
};
DiscRecord &DiscRecord::operator=(const DiscRecord &s)
{
    strcpy(name, s.name);
    memmove(header, s.header, 20);
    strcpy(date, s.date);
    strcpy(time, s.time);
    i0 = s.i0;
    i1 = s.i1;
    i2 = s.i2;
    i3 = s.i3;
    i4 = s.i4;
    strcpy(title, s.title);
    j0 = s.j0;
    j1 = s.j1;
    strcpy(path, s.path);
    strcpy(label, s.label);
    k0 = s.k0;
    k1 = s.k1;
    k2 = s.k2;
    k3 = s.k3;
    k4 = s.k4;
    k5 = s.k5;
    k6 = s.k6;
    k7 = s.k7;
    k8 = s.k8;
    k9 = s.k9;
    k10 = s.k10;
    k11 = s.k11;
    k12 = s.k12;
    k13 = s.k13;
    k14 = s.k14;
    k15 = s.k15;
    k16 = s.k16;
    k17 = s.k17;
    k18 = s.k18;
    k19 = s.k19;
    k20 = s.k20;
    k21 = s.k21;
    k22 = s.k22;
    memmove(data, s.data, 27);
    memmove(flags, s.flags, 8);
    v0 = s.v0;
    v1 = s.v1;
    v2 = s.v2;
    v3 = s.v3;
    memmove(bits, s.bits, 32);
    u0 = s.u0;
    return *this;
}
#endif

#if RETAIL_ROUTINE == 0x4751d8
inline void Field()
{
    return;
}
struct PinInk
{
    char b, g, r;
};
struct PinButton
{
    char pad[20];
    int x, y, skip[2], id;
};
struct PinPort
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
    virtual int *Color(int *, PinInk);
    void Write(int, int, char *);
};
struct PinUI
{
    PinPort *Begin(int);
    void End();
};
extern "C"
{
    extern PinUI *pinUI;
    extern char codeSolved;
    void panelDelay(int, int);
    void *memset(void *, int, unsigned);
}
struct PinPad
{
    char pad[0x196];
    int font;
    char skip[35];
    PinButton *field;
    char gap[0x4db - 449];
    int pos;
    char text[21];
    int index, limit, mask, x, y, step, unused, empty, yes, no;
    void End(int);
    int Check();
    void Draw(PinButton *, int, int, PinInk *, int);
    void Erase(PinButton *);
    void Key(PinButton *, int);
};
void PinPad::Key(PinButton *p, int msg)
{
    char a[2];
    PinPort *b;
    int c;
    PinInk d;
    int e, f, g;
    if (msg != 100)
        return;
    d.r = 255;
    d.g = 0;
    d.b = 0;
    f = p->id;
    Field();
    if (!pos && f != 2210)
        Erase(field);
    switch (f)
    {
    case 1:
    case 2:
        End(0);
        break;
    case 2211:
        if (Check())
        {
            if (yes >= 0)
            {
                Draw(field, yes, font, &d, 0);
                panelDelay(2000, 2);
            }
            codeSolved = 1;
            Field();
            End(0);
            break;
        }
        else if (no >= 0)
        {
            Draw(field, no, font, &d, 0);
            panelDelay(170, 2);
            for (e = 0; e < 6; e++)
            {
                Erase(field);
                panelDelay(170, 2);
                Draw(field, no, font, &d, 0);
                panelDelay(170, 2);
            }
        }
    case 2210:
        pos = 0;
        memset(text, 0, 21);
        if (empty >= 0)
            Draw(field, empty, font, &d, 0);
        else
            Erase(field);
        index = 0;
        break;
    default:
        c = f - 2200;
        if (c < 0 || c > 9)
            break;
        if (index < limit && mask >= 0)
        {
            if (!mask)
                a[0] = c + 48;
            else
                a[0] = mask;
            a[1] = 0;
            b = pinUI->Begin(0);
            b->Color(&g, d);
            Field();
            Field();
            Field();
            Field();
            b->Write(index * step + field->x + x, field->y + y, a);
            pinUI->End();
            index++;
        }
        if (pos < 19)
        {
            text[pos] = c + 48;
            pos++;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fbe66
struct SolidDesc
{
    int size, flags, height, width, pitch, pad[4];
    void *pixels;
    int more[16], caps;
};
struct SolidFmt
{
    SolidDesc desc;
    int skip[4], alpha, unused, depth;
};
struct SolidSurface;
struct SolidOps
{
    void *skip[25];
    int(__stdcall *Lock)(SolidSurface *, int, SolidDesc *, int, int);
    void *gap[5];
    int(__stdcall *Set)(SolidSurface *, int);
    int(__stdcall *Unlock)(SolidSurface *, int);
};
struct SolidSurface
{
    SolidOps *ops;
};
struct SolidDevice
{
    int Create(SolidDesc *, SolidSurface **, int);
};
extern "C"
{
    extern char solidE0[], solidE1[], solidE2[], solidE3[], solidE4[], solidE5[];
    void fillSolid8(void *, int, int, int, int);
    void fillSolid16(void *, int, int, int, int);
    int solidPalette(int, int, int);
}
struct SolidDriver
{
    int pad, result;
    char gap[344];
    SolidDevice *dev;
    int dd;
    char more[92];
    int count, unused;
    SolidFmt formats[1];
    void Report(int, char *);
    int Load(SolidSurface **, int *, int, int, int);
};
int SolidDriver::Load(SolidSurface **out, int *palette, int h, int w, int depth)
{
    SolidSurface *a;
    SolidDesc b, c;
    int d;
    SolidFmt *e;
    int f, g;
    if (!out)
    {
        result = 0x80070057;
        Report(result, solidE0);
        return result;
    }
    if (!palette && (depth == 8 || depth == 4))
    {
        result = 0x80070057;
        Report(result, solidE1);
        return result;
    }
    e = 0;
    for (f = 0; f < count; f++)
        if (formats[f].depth == depth)
        {
            if (formats[f].skip[0] != 1 && depth == 8)
                continue;
            e = &formats[f];
            break;
        }
    if (!e)
    {
        result = 0x80004001;
        return result;
    }
    c = e->desc;
    c.flags |= 7;
    if (c.caps & 0x4000)
    {
        c.caps -= 0x4000;
    }
    c.caps |= 0x1800;
    c.height = h;
    c.width = w;
    result = dev->Create(&c, &a, 0);
    if (result)
    {
        Report(result, solidE2);
        return result;
    }
    b.size = 108;
    result = a->ops->Lock(a, 0, &b, 0, 0);
    if (result)
    {
        Report(result, solidE3);
        return result;
    }
    g = 0;
    if (e->alpha)
        g = 1;
    switch (depth)
    {
    case 8:
        fillSolid8(b.pixels, b.height, b.width, b.pitch, 0);
        d = solidPalette(dd, depth, 0);
        if (!d)
        {
            result = 1;
            Report(result, solidE4);
            return result;
        }
        result = a->ops->Set(a, d);
        if (result)
        {
            Report(result, solidE5);
            return result;
        }
        *palette = d;
        break;
    case 16:
        fillSolid16(b.pixels, b.height, b.width, b.pitch, g);
        break;
    }
    a->ops->Unlock(a, 0);
    *out = a;
    return 0;
}
#endif
