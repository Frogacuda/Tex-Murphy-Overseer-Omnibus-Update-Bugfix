#pragma pack(1)
#if RETAIL_ROUTINE == 0x4f0b74
inline void Field()
{
    return;
}
struct WalkVec
{
    float x, y, z;
    void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
        return;
    }
    void Move(WalkVec &v)
    {
        x += ((float *)&v.x - 0 - 0)[0];
        y += ((float *)&v.y - 0 - 0)[0];
        z += ((float *)&v.z - 0 - 0)[0];
        return;
    }
    void Add(WalkVec &v)
    {
        x += ((float *)&v.x)[0];
        y += ((float *)&v.y)[0];
        z += ((float *)&v.z)[0];
        return;
    }
};
struct WalkPlane
{
    WalkVec *Slide(WalkVec *, WalkVec, WalkVec, WalkVec *);
};
struct WalkMap
{
    WalkPlane *Find(float);
};
struct WalkFloor
{
    float Step(float *, float *, float *, WalkVec, WalkVec);
};
struct WalkWorld
{
    char pad[0x9c];
    WalkMap *map;
    WalkPlane *plane;
    int gap;
    WalkFloor *floor;
    int enabled;
};
struct WalkCam
{
    char pad[0xa0];
    int matrix[16];
    void Set(float, float, float);
    void Reset(float, float, float);
    void Get(float *, float *, float *);
    void Yaw(float);
    void Pitch(float);
    void Raise(float);
};
struct WalkRate
{
    float s[5];
};
extern "C"
{
    extern WalkRate walkRates[];
    extern int walkChecks;
    extern float walkNeutral, walkLevel, walkUnit, walkHalf, walkMS, walkLow, walkMin, walkMax, walkCap, walkUp,
        walkDown, walkTurn;
    extern double walkRad;
    WalkVec *walkRotate(WalkVec *, WalkVec *, int *);
}
struct WalkControl
{
    char pad[0x114];
    WalkCam *cam;
    WalkWorld *world;
    char gap[0x920 - 0x11c];
    float x, y, z, yaw, pitch, ceiling, floor, target;
    int tilt, lift;
    float speed[5], limit[5];
    void Rotate(WalkVec &l, int *m)
    {
        WalkVec a;
        l = *walkRotate(&a, &l, m);
        return;
    }
    void Tick(unsigned);
};
void WalkControl::Tick(unsigned elapsed)
{
    float a, b;
    WalkVec c;
    float d, e;
    struct
    {
        float dt, side, pitch, pad[3];
    } f;
    int g;
    WalkVec h;
    float i;
    WalkVec j;
    struct
    {
        float pitch, height, rise, step, turn;
    } k;
    WalkVec l;
    Field();
    Field();
    f.dt = elapsed / walkMS;
    if (lift)
    {
        k.height = target - y;
        if ((lift > 0 && k.height < walkNeutral) || (lift < 0 && k.height > walkNeutral))
        {
            y = target;
            cam->Set(x, y, z);
            speed[4] = 0;
            lift = 0;
        }
        else
        {
            speed[4] = limit[4];
            if (k.height > walkLow && k.height < walkUnit)
                speed[4] /= walkHalf;
            if (k.height < walkNeutral)
                speed[4] = -speed[4];
        }
    }
    b = walkLevel - pitch;
    if (tilt)
    {
        k.pitch = walkLevel - pitch;
        if ((tilt > 0 && k.pitch < walkNeutral) || (tilt < 0 && k.pitch > walkNeutral))
        {
            cam->Reset(x, y, z);
            cam->Yaw(yaw * walkRad);
            pitch = -12;
            cam->Pitch(pitch * walkRad);
            speed[2] = 0;
            tilt = 0;
        }
        else
        {
            speed[2] = limit[2];
            if (k.pitch > walkMin && k.pitch < walkMax)
                speed[2] /= walkHalf;
            if (k.pitch < walkNeutral)
                speed[2] = -speed[2];
        }
    }
    g = 2;
    if ((a = walkRates[g].s[0] * walkCap) < limit[0])
        limit[0] = a;
    if ((a = walkRates[g].s[1] * walkCap) < limit[1])
        limit[1] = a;
    if ((a = walkRates[g].s[2] * walkCap) < limit[2])
        limit[2] = a;
    if ((a = walkRates[g].s[3] * walkCap) < limit[3])
        limit[3] = a;
    if ((a = walkRates[g].s[4] * walkCap) < limit[4])
        limit[4] = a;
    e = speed[0] * f.dt;
    f.side = speed[1] * f.dt;
    f.pitch = speed[2] * f.dt;
    k.turn = speed[3] * f.dt;
    k.rise = speed[4] * f.dt;
    Field();
    Field();
    cam->Get(&j.x, &j.y, &j.z);
    h = j;
    if (f.side != walkNeutral || ((float *)&e)[0] != walkNeutral)
    {
        l.Set(f.side, 0, e);
        Rotate(l, cam->matrix);
        if (world->plane && walkChecks)
        {
            WalkVec m;
            l = *world->plane->Slide(&m, j, l, &c);
            if (c.x != walkNeutral || c.z != walkNeutral)
            {
                WalkVec n;
                n.Set(j.x + ((float *)&l.x - 0)[0], j.y + ((float *)&l.y - 0)[0], j.z + ((float *)&l.z - 0)[0]);
                Field();
                WalkVec o;
                c = *world->plane->Slide(&o, n, c, &c);
                l.Add(c);
            }
        }
        j.Move(l);
        if (world->enabled && walkChecks)
        {
            if ((k.step = world->floor->Step(&floor, &ceiling, &target, h, j)) != walkNeutral)
            {
                j.y += k.step;
                if (world->plane)
                    world->plane = world->map->Find(floor);
            }
        }
        cam->Set(j.x, j.y, j.z);
    }
    if ((i = pitch + f.pitch) > walkUp || ((float *)&i)[0] < walkDown)
        f.pitch = 0;
    if (tilt && ((pitch - walkLevel >= walkNeutral) != (i - walkLevel >= walkNeutral)))
    {
        f.pitch = walkLevel - pitch;
        tilt = 0;
        speed[2] = 0;
    }
    cam->Pitch(f.pitch * walkRad);
    cam->Yaw(k.turn * walkRad);
    d = ((float *)&j.y)[0] + k.rise;
    if (lift && ((j.y - target >= walkNeutral) != (d - target >= walkNeutral)))
    {
        k.rise = target - j.y;
        d = j.y + k.rise;
        lift = 0;
        speed[4] = 0;
    }
    if ((floor + walkUnit <= d && d <= ceiling) || !walkChecks)
        cam->Raise(k.rise);
    cam->Get(&x, &y, &z);
    pitch += f.pitch;
    yaw += k.turn;
    if (yaw >= walkTurn)
        yaw -= walkTurn;
    else if (yaw < walkNeutral)
        yaw += walkTurn;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e609c
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl - 0 - 0 - 0 < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt - 0 - 0 - 0 < vb)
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
    void Top(int n)
    {
        t = n - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        return;
    }
    void Left(int n)
    {
        l = n - 0 - 0 - 0 - 0 - 0;
        return;
    }
    void Bottom(int n)
    {
        b = n - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        return;
    }
    void Right(int n)
    {
        r = n;
        return;
    }
    void Inset(TableRect &v)
    {
        TableRect a;
        a.Set(v.l - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 + 1,
              v.t + 1, v.r - 1, v.b - 1);
        *this = a;
        return;
    }
};
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char r, g, b;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
    TableInk();
};
struct GroupFace
{
    char pad[9], height;
};
struct GroupFont
{
    GroupFace *face;
    int Width(char *);
};
struct TablePort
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
    virtual TableInk Color(TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    GroupFont *font;
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(TableRect);
    void Text(int, int, char *);
    void Line(int, int);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    TablePoint Move(int q, int w)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = q;
        y = w;
        return a;
    }
};
struct GroupFrame;
struct GroupScreen
{
    TablePort *Lock(GroupFrame *);
    void Unlock();
    int Check(int);
};
extern "C" GroupScreen *groupScreen;
struct GroupFrame
{
    int pad[5];
    TableRect box;
    int extra;
    char *title;
    short rest;
    int flags;
    char gap[33];
    TableRGB normal, shade, light, unused[2], shadow;
    void Fill(TablePort *, TableRect);
    void Border(TablePort *, TableRect);
    void Paint();
};
void GroupFrame::Paint()
{
    TableRect a;
    TablePort *b;
    TableRect c, d;
    a = box;
    Field();
    b = groupScreen->Lock(this);
    if (flags & 2)
    {
        Field();
        Field();
        Field();
        a.Top(a.t + 2u * b->font->face->height / 3);
    }
    b->Mode(0, -1);
    if (!(flags & 2))
        Fill(b, a);
    if (flags & 1)
    {
        d.Inset(a);
        Border(b, d);
    }
    if ((flags & 2) && title)
    {
        b->Color(shade);
        Field();
        Field();
        b->Move(a.r, a.t);
        Field();
        Field();
        Field();
        b->Line(a.l + b->font->Width(title) + 5, a.t);
        Field();
        Field();
        b->Move(a.l + 5, a.t);
        Field();
        Field();
        b->Line(a.l, a.t);
        Field();
        Field();
        b->Line(a.l, a.b);
        b->Color(normal);
        Field();
        Field();
        b->Move(a.r, a.t);
        Field();
        Field();
        b->Line(a.r, a.b);
        Field();
        Field();
        b->Line(a.l, a.b);
        b->Blend();
        c = box;
        Field();
        Field();
        c.Left(a.l + 5);
        Field();
        Field();
        Field();
        c.Bottom(a.t + b->font->face->height);
        Field();
        Field();
        c.Right(a.l + b->font->Width(title));
        b->Color(normal);
        Field();
        Field();
        b->Move(c.l, c.t);
        if (groupScreen->Check(1))
        {
            b->Color(shadow);
            Field();
            Field();
            b->Move(c.l + 2, c.t + 2);
            b->Print(title, 1);
        }
        b->Color(light);
        Field();
        Field();
        b->Move(c.l + 1, c.t + 1);
        b->Print(title, 1);
    }
    groupScreen->Unlock();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x437bd0
inline void Field()
{
    return;
}
struct MenuPoint
{
    int x, y;
    MenuPoint();
    void Set(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct TravCanvas;
struct MenuWindow
{
    virtual void Run();
    char pad[16];
    int x, y;
    char gap[104];
    TravCanvas *art;
    char rest[96];
    MenuWindow(void *, int, char *, int, int, int);
    ~MenuWindow();
};
struct MenuSkin
{
    char pad[80];
    MenuSkin(MenuPoint *);
    void Place(int, int);
};
struct MenuPart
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
    char pad[156], flags, space[4];
    void Show();
    MenuPart(void *, int, int, int, int, int, MenuPoint *);
    void Hide();
};
struct NavEntry
{
    char id;
    short x, y;
    int image;
    char count, points[8];
};
struct TravCanvas
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual TravCanvas *Make(int, int);
    int unused, width, height;
    void Copy(int, int, TravCanvas *);
};
struct NavWindows
{
    int pad[7];
    TravCanvas *screen;
};
struct XY
{
    int x, y;
    void Set(int a, int b)
    {
        x = a;
        y = b;
        return;
    }
};
struct TravPanel
{
    int a, b, c, d;
    TravPanel()
    {
        d = 0;
        c = d;
        b = c;
        a = b;
        return;
    }
};
struct TravFX
{
    void Setup(void *, TravCanvas *, TravCanvas *);
};
extern "C"
{
    extern NavWindows *navWindows;
    extern NavEntry travWide[], travSmall[];
    extern char travName[], travSlide[];
    extern int travLayout[];
    extern TravFX *travFX;
    int travLoad(int, char *);
}
struct TravDialog : MenuWindow
{
    virtual void Run();
    int state[4];
    MenuPart *help;
    MenuSkin *left, *right;
    TravCanvas *image;
    int a1, a2, slide, b1, b2, b3, c1, c2, c3, d1, d2;
    TravPanel panel;
    int done;
    void Sound(int);
    void Finish();
    TravDialog(void *);
};
TravDialog::TravDialog(void *owner) : MenuWindow(owner, 2, travName, -1, -1, 0)
{
    NavEntry *a;
    MenuPart *b;
    XY c[4], d[4];
    TravCanvas *e;
    MenuPart *f;
    unsigned g;
    XY h[4];
    MenuPoint i[4];
    int j;
    XY k[4];
    k[0].Set(70, 0);
    k[1].Set(320, 0);
    k[2].Set(320, 107);
    k[3].Set(178, 107);
    d[0].Set(0, 0);
    d[1].Set(108, 0);
    d[2].Set(108, 107);
    d[3].Set(0, 107);
    h[0].Set(88, 0);
    h[1].Set(399, 0);
    h[2].Set(399, 134);
    h[3].Set(222, 134);
    c[0].Set(0, 0);
    c[1].Set(134, 0);
    c[2].Set(134, 107);
    c[3].Set(0, 134);
    Field();
    Field();
    if (navWindows->screen->width == 800)
    {
        a = travWide;
        left = new MenuSkin((MenuPoint *)h);
        right = new MenuSkin((MenuPoint *)c);
        travLayout[0] = 197;
        travLayout[4] = 480;
        travLayout[1] = 362;
        travLayout[2] = 25;
        travLayout[3] = 38;
        travLayout[5] = 283;
    }
    else
    {
        a = travSmall;
        left = new MenuSkin((MenuPoint *)k);
        right = new MenuSkin((MenuPoint *)d);
        travLayout[0] = 159;
        travLayout[4] = 382;
        travLayout[1] = 289;
        travLayout[2] = 23;
        travLayout[3] = 33;
        travLayout[5] = 223;
    }
    for (g = 0; g < 5; g++)
    {
        for (j = 0; j < 4; j++)
        {
            i[j].x = a->points[2 * j];
            i[j].y = a->points[2 * j + 1];
        }
        f = new MenuPart(this, a->id, a->x, a->y, a->image, a->count, i);
        f->Show();
        if (a->id == 2)
            b = f;
        if (a->id == 4)
            help = f;
        a++;
    }
    b->flags = b->flags | 1;
    Field();
    Sound(110);
    slide = travLoad(0, travSlide);
    b1 = 0;
    b2 = 0;
    b3 = 0;
    image = 0;
    d2 = 0;
    done = 0;
    a2 = 0;
    a1 = 0;
    state[0] = state[1] = state[2] = state[3] = 0;
    c1 = c2 = c3 = 0;
    d1 = 0;
    Field();
    e = navWindows->screen;
    Field();
    Field();
    image = e->Make(art->width, art->height);
    image->Copy(0, 0, art);
    travFX->Setup(this, image, art);
    Finish();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x404975
inline void Field()
{
    return;
}
struct SlideRect
{
    int l, t, r, b;
    void L(int n)
    {
        l = n;
        return;
    }
    void T(int n)
    {
        t = n;
        return;
    }
    void R(int n)
    {
        r = n;
        return;
    }
    void B(int n)
    {
        b = n;
        return;
    }
};
struct SlideCanvas
{
    int pad[2], w, h;
    SlideCanvas *Save(SlideRect);
    void Blit(int, int, SlideCanvas *, SlideRect);
};
struct SlidePanel;
struct SlideScreen
{
    int pad;
    SlidePanel *mode;
    SlideCanvas *Lock(void *);
    void Unlock();
};
extern "C"
{
    extern SlideScreen *slideScreen;
    void slidePrepare(SlideCanvas *);
    __declspec(dllimport) unsigned __stdcall GetTickCount();
}
struct SlidePanel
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
    virtual void Position(int, int);
    virtual void Size(int, int, int);
    int open, shown, store;
    SlideCanvas *backup;
    SlideRect bounds;
    char pad[96];
    SlideCanvas *source, *image;
    int flags, gap, partial, gap2, skip;
    char rest[48];
    SlideRect box;
    int steps;
    SlideRect Bounds()
    {
        return bounds;
    }
    void Show(int);
};
void SlidePanel::Show(int animate)
{
    SlideCanvas *a;
    SlideRect b, c;
    int d, e, f;
    unsigned g;
    SlideRect h;
    int i, j;
    b.l = b.t = b.r = b.b = 0;
    Field();
    c.l = c.t = c.r = c.b = 0;
    Field();
    Field();
    Field();
    Position(box.l, box.t);
    Field();
    Field();
    Size(box.r, box.b, 1);
    if (!open && !backup && store)
    {
        a = slideScreen->Lock(0);
        backup = a->Save(box);
        slideScreen->Unlock();
    }
    if (animate)
    {
        f = 0;
        d = 0;
        i = 0;
        h.l = h.t = h.r = h.b = 0;
        Field();
        Field();
        if (partial)
            i = skip;
        if (flags & 3)
        {
            Field();
            j = (source->w << 8) / steps;
        }
        else
        {
            Field();
            j = (source->h << 8) / steps;
        }
        Field();
        {
            h = slideScreen->mode->Bounds();
            for (e = 1; steps >= e; e++)
            {
                g = GetTickCount() + 10;
                f += j;
                d = f >> 8;
                if (i - 0 - 0 < d)
                {
                    if (steps == e)
                    {
                        if (flags & 3)
                        {
                            d = image->w;
                            Field();
                        }
                        else
                        {
                            d = image->h;
                            Field();
                        }
                    }
                    if (flags & 1)
                    {
                        c.l = 0;
                        Field();
                        c.r = d;
                        Field();
                        c.t = 0;
                        Field();
                        Field();
                        c.B(image->h);
                        Field();
                        b.L(((volatile SlideRect &)h).r + 1 - d);
                        Field();
                        b.R(((volatile SlideRect &)h).r);
                        Field();
                        b.T(box.t);
                        Field();
                        b.B(box.b);
                    }
                    else if (flags & 2)
                    {
                        Field();
                        c.L(image->w - d);
                        Field();
                        c.R(image->w);
                        c.t = 0;
                        Field();
                        Field();
                        c.B(image->h);
                        b.l = 0;
                        Field();
                        b.r = d;
                        Field();
                        Field();
                        b.T(box.t);
                        Field();
                        b.B(box.b);
                    }
                    else if (flags & 4)
                    {
                        c.l = 0;
                        Field();
                        Field();
                        c.R(image->w);
                        Field();
                        c.T(image->h - d);
                        Field();
                        c.B(image->w);
                        Field();
                        b.L(box.l);
                        Field();
                        b.R(box.r);
                        b.t = 0;
                        Field();
                        b.b = d;
                        Field();
                    }
                    else
                    {
                        c.l = 0;
                        Field();
                        Field();
                        c.R(image->w);
                        c.t = 0;
                        Field();
                        c.b = d;
                        Field();
                        Field();
                        b.L(box.l);
                        Field();
                        b.R(box.r);
                        Field();
                        b.T(((volatile SlideRect &)h).b + 1 - d);
                        Field();
                        b.B(((volatile SlideRect &)h).b);
                    }
                    a = slideScreen->Lock(this);
                    slidePrepare(a);
                    Field();
                    Field();
                    a->Blit(b.l, b.t, image, c);
                    slideScreen->Unlock();
                    while (GetTickCount() < g)
                    {
                    }
                }
            }
        }
    }
    else
    {
        c.l = 0;
        Field();
        Field();
        c.R(image->w);
        c.t = 0;
        Field();
        Field();
        c.B(image->h);
        a = slideScreen->Lock(this);
        slidePrepare(a);
        Field();
        Field();
        a->Blit(box.l, box.t, image, c);
        slideScreen->Unlock();
    }
    open = 1;
    shown = 1;
    return;
}
#endif
