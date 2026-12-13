#pragma pack(1)
#if RETAIL_ROUTINE == 0x504a37
extern "C" const float viewBoundZero, viewBoundRight, viewBoundBottom;
struct Point3
{
    float x, y, z;
};
struct Projection
{
    char head[16];
    float sx, sy, cx, cy;
    char data[0x380 - 32];
    float depth;
};
extern "C" void CheckProjectedPoint(Point3 *p, Projection *c)
{
    struct
    {
        int outside;
        float scale, y, x;
    } f;
    f.scale = c->depth / p->z;
    f.x = f.scale * ((float)(double)c->sx * (double)((const volatile float &)p->x)) + c->cx;
    f.y = f.scale * ((float)(double)c->sy * (double)((const volatile float &)p->y)) + c->cy;
    if (f.x < viewBoundZero || f.x >= viewBoundRight || f.y < viewBoundZero || f.y >= viewBoundBottom)
        f.outside = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x451843
extern "C"
{
    extern short playerX, playerY;
    double sqrt(double);
}
#pragma intrinsic(sqrt)
inline void Field()
{
    return;
}
struct DistanceScript
{
    char data[20];
    unsigned char *cursor;
    short Next();
    void ReadDistance();
};
void DistanceScript::ReadDistance()
{
    struct
    {
        unsigned short offset;
        char pad0[2];
        short value;
        char pad1[2];
        unsigned char index;
        char pad2[3];
        int distance;
        unsigned short divisor;
        char pad3[2];
        int y, dy, x, dx;
    } f;
    f.x = Next();
    f.y = Next();
    f.divisor = Next();
    {
        unsigned char *p = cursor++;
        f.index = *p;
        Field();
    }
    f.offset = Next(); /* The retail build skips the distance calculation unconditionally. */
    if (1)
    {
    }
    else
    {
        Field();
        f.dx = playerX - f.x;
        Field();
        f.dy = playerY - f.y;
        f.distance = (int)sqrt(f.dy * f.dy + f.dx * f.dx);
        f.value = f.distance / f.divisor + f.offset;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x449c2a
struct Rect
{
    int l, t, r, b;
};
struct Layer
{
    void Draw(int, int, void *, Rect);
};
struct Mouse
{
    void Show(int);
    void Refresh();
};
struct ScreenManager
{
    char pad[0xd4];
    Mouse *mouse;
};
extern "C" ScreenManager *markScreen;
struct MarkDialog
{
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int v30();
    virtual int v31();
    virtual int v32();
    virtual int v33();
    virtual int v34();
    virtual int v35();
    virtual int v36();
    virtual int v37();
    virtual int v38();
    virtual int v39();
    virtual int v40();
    virtual int v41();
    virtual int v42();
    virtual int v43();
    virtual int v44();
    virtual int v45();
    virtual int v46();
    virtual int v47();
    virtual int v48();
    virtual int v49();
    virtual int v50();
    virtual int v51();
    virtual int v52();
    virtual int v53();
    virtual int v54();
    virtual int v55();
    virtual int v56();
    virtual int v57();
    virtual int v58();
    virtual int v59();
    virtual int v60();
    virtual int v61();
    virtual int v62();
    char pad[0xfd];
    Layer *layer;
    char gap[0x14];
    int count;
    char gap2[0x1f];
    short points[2];
    char gap3[0x120b - 0x140];
    void *image;
    Rect bounds;
    void Prepare();
    void End(int);
    void Display();
};
void MarkDialog::Display()
{
    struct
    {
        int i, y, x;
        short *p;
    } f;
    Prepare();
    f.p = points;
    for (f.i = 0; (f.i - 0) < (count - 0); ++f.i)
    {
        f.x = *f.p++;
        f.y = *f.p++;
        layer->Draw(f.x - 15, f.y, image, bounds);
    }
    markScreen->mouse->Show(1);
    v41();
    if (v62())
        End(0);
    markScreen->mouse->Refresh();
    return;
}
#endif
