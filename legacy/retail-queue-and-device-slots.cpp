#pragma pack(1)
#if RETAIL_ROUTINE == 0x4ac681
struct SortItem
{
    short key;
    char data[14];
};
struct RenderQueue
{
    void Sort(SortItem *, int);
};
void RenderQueue::Sort(SortItem *a, int n)
{
    struct
    {
        int i, j;
        SortItem item;
    } f;
    for (f.i = 1; f.i < (n * 1); ++f.i)
    {
        f.item = a[f.i];
        for (f.j = f.i; f.j; --f.j)
        {
            if (f.item.key < a[f.j - 1].key)
                a[f.j] = a[f.j - 1];
            else
                break;
        }
        a[f.j] = f.item;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47473e
struct Rect
{
    int l, t, r, b;
    int Contains(int x, int y)
    {
        return (l <= x && r >= x && t <= y && b >= y) ? 1 : 0;
    }
};
class Window
{
  public:
    char pad[0x14];
    Rect box;
};
class Dialog
{
  public:
    Window *GetDlgItem(int);
};
inline void Field()
{
    return;
}
class DialChooser : public Dialog
{
    char pad[0x4e9];
    int selection;

  public:
    void SelectAt(int, int);
    void Select(int);
    void Refresh(int);
};
void DialChooser::SelectAt(int x, int y)
{
    struct
    {
        Rect box;
        Window *w;
        int i;
    } f;
    for (f.i = 0; f.i <= 4; ++f.i)
    {
        f.w = GetDlgItem(f.i + 2200);
        f.box = f.w->box;
        Field();
        if (f.box.Contains(x, y))
        {
            if (selection == f.i)
                break;
            selection = f.i;
            Select(1);
            Refresh(1);
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fcd0c
struct Interface
{
    virtual void __stdcall Query() = 0;
    virtual unsigned __stdcall AddRef() = 0;
    virtual unsigned __stdcall Release() = 0;
};
struct Slot
{
    int key;
    Interface *a, *b, *c;
    int state;
    int reserved[3];
};
struct DeviceSlots
{
    char pad[0xc70];
    Slot records[256];
    int enabled;
    int lookup[256];
    int ReleaseSlot(int);
};
int DeviceSlots::ReleaseSlot(int i)
{
    Slot *s = records + i;
    if (enabled)
    {
        lookup[s->key] = 0;
        if (s->c)
        {
            s->c->Release();
            s->c = 0;
        }
        if (s->b)
        {
            s->b->Release();
            s->b = 0;
        }
        if (s->a)
        {
            s->a->Release();
            s->a = 0;
        }
        s->key = 0;
        s->state = 0;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x450e2d
struct Region
{
    short l, t, r, b;
    unsigned char type, flags;
};
struct RegionScript
{
    char pad[20];
    unsigned char *cursor;
    unsigned char *Next()
    {
        return cursor++;
    }
    void Advance(int n)
    {
        cursor += n;
        return;
    }
    void ReadRegion();
};
void RegionScript::ReadRegion()
{
    struct
    {
        Region temp[10];
        int i;
        Region *p;
    } f;
    f.i = *Next();
    if (f.i < 5)
    {
        f.p = &f.temp[f.i];
        *f.p = *(Region *)cursor;
        if (f.p->l > f.p->r)
        {
            f.i = f.p->l;
            f.p->l = f.p->r;
            f.p->r = f.i;
        }
        if (f.p->b < f.p->t)
        {
            f.i = f.p->t;
            f.p->t = f.p->b;
            f.p->b = f.i;
        }
        f.p->flags |= 128;
    }
    Advance(10);
    return;
}
#endif
