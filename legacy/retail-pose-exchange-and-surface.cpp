#pragma pack(1)
#if RETAIL_ROUTINE == 0x4904d2
inline void Field()
{
    return;
}
struct Surface
{
    int pad[2], width, height;
};
struct SpriteInfo
{
    int resource;
    char kind;
};
struct Pose
{
    Surface *image;
    int frames, rate, next;
    SpriteInfo info;
};
struct Motion
{
    int step, reserved, delta;
};
extern "C" Pose actorPosesA[], actorPosesB[];
extern "C" Motion jumpA, jumpB, fallA, fallB;
struct SpriteActor
{
    int side, x, y, mode;
    char gap[12];
    int rate;
    Surface *image;
    char gap2[16];
    int left, top, right, bottom, next, step, tick;
    SpriteInfo info;
};
struct ActionPanel
{
    char pad[0x1ed];
    int falls;
    void SetPose(SpriteActor *, int);
};
void ActionPanel::SetPose(SpriteActor *a, int mode)
{
    struct
    {
        int h, w;
        Motion *m;
        Pose *p;
    } f;
    if (a->side == 1)
        f.p = &actorPosesA[mode];
    else
        f.p = &actorPosesB[mode];
    a->mode = mode;
    a->image = f.p->image;
    a->rate = f.p->rate;
    a->next = f.p->next;
    a->info = f.p->info;
    a->tick = 0;
    switch (mode)
    {
    case 3:
        if (a->side == 0)
            f.m = &fallB;
        else
        {
            f.m = &fallA;
            falls++;
        }
        a->x += f.m->delta;
        a->step = f.m->step;
        break;
    case 2:
        if (a->side == 0)
            f.m = &jumpB;
        else
            f.m = &jumpA;
        a->x += f.m->delta;
        a->step = f.m->step;
        break;
    }
    a->left = 0;
    Field();
    a->top = 0;
    Field();
    Field();
    f.w = a->image->width / f.p->frames - 1;
    a->right = f.w;
    Field();
    Field();
    f.h = a->image->height - 1;
    a->bottom = f.h;
    Field();
    Field();
    a->y = 292 - a->image->height + 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x496a63
struct Message
{
    char header[12];
    unsigned kind, unused;
    char body[1];
};
struct StatusControl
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
    virtual void Clear();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void Set(char *, int);
    void Reset()
    {
        Clear();
        return;
    }
};
extern "C" char *statusRequest, *statusYield, *statusWaiting, *statusReady;
struct ExchangeDialog
{
    char gap[0x10d];
    StatusControl *status;
    int unused, state;
    void Dispatch(int, Message *);
    void Append(char *, int);
};
void ExchangeDialog::Dispatch(int sender, Message *m)
{
    if (m)
    {
        switch (m->kind)
        {
        case 0x1004:
            Append(m->body, 0);
            break;
        case 0x2006:
            state = 1;
            status->Reset();
            status->Set(statusYield, 0);
            break;
        case 0x2007:
            state = 3;
            status->Set(statusWaiting, 0);
            break;
        case 0x2008:
            state = 2;
            break;
        case 0x2005:
            Append(m->body, 0);
            status->Set(statusRequest, 0);
            break;
        case 0x2009:
            status->Set(statusReady, 0);
            break;
        default:
            break;
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a506a
#define BUILD_RECT(dst, x1, y1, x2, y2, normalize, xAscending, yAscending)                                             \
    {                                                                                                                  \
        if (normalize)                                                                                                 \
        {                                                                                                              \
            if (xAscending)                                                                                            \
            {                                                                                                          \
                dst.l = x1;                                                                                            \
                dst.r = x2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.l = x2;                                                                                            \
                dst.r = x1;                                                                                            \
            }                                                                                                          \
            if (yAscending)                                                                                            \
            {                                                                                                          \
                dst.t = y1;                                                                                            \
                dst.b = y2;                                                                                            \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                dst.t = y2;                                                                                            \
                dst.b = y1;                                                                                            \
            }                                                                                                          \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            dst.l = x1;                                                                                                \
            dst.r = x2;                                                                                                \
            dst.t = y1;                                                                                                \
            dst.b = y2;                                                                                                \
        }                                                                                                              \
        Field();                                                                                                       \
    }
struct Rect
{
    int l, t, r, b;
};
inline void Field()
{
    return;
}
struct RasterSurface
{
    char pad[8];
    int width, height, bpp, pitch;
    char gap[8];
    Rect bounds, clip;
    char more[8];
    int *scanlines;
    void Resize(int, int);
};
void RasterSurface::Resize(int w, int h)
{
    struct
    {
        int offset;
        Rect frame;
        int row, stride;
        int *p;
    } f;
    width = w;
    height = h;
    f.p = scanlines;
    f.offset = 0;
    f.stride = ((bpp + 7) >> 3) * w;
    for (f.row = h; f.row; f.row--)
    {
        *f.p++ = f.offset;
        f.offset += f.stride;
    }
    pitch = f.stride;
    BUILD_RECT(f.frame, 0, 0, w - 1, h - 1, 1, 0 < w - 1, 0 < h - 1);
    bounds = f.frame;
    clip = f.frame;
    return;
}
#endif
