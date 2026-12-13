#pragma pack(1)
#if RETAIL_ROUTINE == 0x42f4ad
extern "C" int abs(int);
struct Target
{
    char pre[24];
    int x, y;
    unsigned char index;
};
class Waypoints
{
    char pre[0x13c];
    short coordinates[512];
    int count;

  public:
    void Nearest(Target *);
    void Locate(Target *, int *, int *);
};
void Waypoints::Nearest(Target *t)
{
    struct
    {
        int bestIndex, dy, dx, ty, tx, i, y, x, best, bestY, distance;
        short *cursor;
        int bestX;
    } f;
    f.cursor = coordinates;
    f.best = 9999;
    for (f.i = 0; f.i < count; f.i++)
    {
        f.x = *f.cursor++;
        f.y = *f.cursor++;
        Locate(t, &f.tx, &f.ty);
        f.dx = abs(f.x - f.tx);
        f.dy = abs(f.y - f.ty);
        if (f.dx * 1 > f.dy)
            f.distance = f.dx + (f.dy >> 2);
        else
            f.distance = f.dy + (f.dx >> 2);
        if (f.distance < f.best)
        {
            f.bestX = f.x;
            f.bestY = f.y;
            f.best = f.distance;
            f.bestIndex = f.i;
        }
    }
    t->x = f.bestX;
    t->y = f.bestY;
    t->index = f.bestIndex;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4198a3
inline void Field()
{
    return;
}
extern "C" int abs(int);
extern "C" int snapEnabled;
struct Marker
{
    char pad[8];
    int x, y;
    char mid[8];
    int targetX, targetY;
    char index;
    unsigned char kind;
};
struct SnapPanel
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
    virtual void Move(int, int);
    char pad[265];
    int x, y, tolerance;
    char mid[1067];
    Marker *active;
    int DeltaX()
    {
        return active->targetX - active->x;
    }
    int DeltaY()
    {
        return active->targetY - active->y;
    }
    void Accept(Marker *);
    void Check();
};
void SnapPanel::Check()
{
    struct
    {
        int dy, dx;
    } f;
    if (!active)
        return;
    if (active->kind == 2 || active->kind == 6)
    {
        Field();
        f.dx = active->targetX - active->x;
        if ((tolerance * 1) >= abs(f.dx))
        {
            Field();
            f.dy = active->targetY - active->y;
            if ((tolerance * 1) >= abs(f.dy))
            {
                Move(x + f.dx, y + f.dy);
                if (snapEnabled)
                    Accept(active);
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41d936
inline void Field()
{
    return;
}
class Layer
{
  public:
    char pad[264];
    int blocked;
    int Blocked()
    {
        return blocked;
    }
    void Enable(int);
};
struct DragState
{
    char pad[24];
    int active;
    int Active()
    {
        return active;
    }
};
struct HitMap
{
    int At(int, int);
};
struct SceneView;
extern "C"
{
    extern int modalFlag;
    extern unsigned char held;
    extern DragState *dragState;
    extern HitMap *hitMap;
    void OpenItem(SceneView *, int, int, int, int);
}
inline int Modal()
{
    return modalFlag;
}
inline DragState *Drag()
{
    return dragState;
}
inline int Held()
{
    return held;
}
struct SceneView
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
    virtual void Focus();
    char pad[148];
    int hidden;
    char gap[8];
    int command;
    char next[16];
    Layer *background;
    int unused;
    Layer *foreground;
    void Click(int, int);
};
void SceneView::Click(int x, int y)
{
    if (foreground->Blocked() || hidden || Modal() || Drag()->Active())
        return;
    Field();
    if (!held)
    {
        foreground->Enable(1);
        background->Enable(1);
        int item = hitMap->At(x, y);
        if (item >= 0)
        {
            Field();
            OpenItem(this, item, x, y, 1);
            command = 0xabcd;
            Field();
            Focus();
        }
    }
    return;
}
#endif
