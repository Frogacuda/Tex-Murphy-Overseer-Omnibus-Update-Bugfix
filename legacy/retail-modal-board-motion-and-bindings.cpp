#pragma pack(1)
#if RETAIL_ROUTINE == 0x46ffe8
inline void Field()
{
    return;
}
struct Shade
{
    unsigned char r, g, b;
};
struct EndCursor
{
    void Show(int);
    void Restore();
};
struct EndHost
{
    char pad[0xd4];
    EndCursor *cursor;
    void Pause(void *, int);
    void *Begin(int);
    void End();
};
struct EndAudio
{
    int Status(int);
};
extern "C"
{
    extern EndHost *endHost;
    extern EndAudio *endAudio;
    extern unsigned char codeSolved;
}
struct ModalBoard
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
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    char pad[0x10c8 - 4];
    void *timer;
    char gap[0x11f9 - 0x10cc];
    int slot;
    char unused, playing;
    char tail[0x1a17 - 0x11ff];
    int state;
    char more[12];
    void *clock;
    int Run();
    void Text(int, Shade);
    void Finish();
    void Close();
};
void ModalBoard::Close()
{
    struct
    {
        int status;
        void *canvas;
        int win;
    } f;
    Shade col;
    Run();
    if (clock)
        endHost->Pause(clock, 0);
    if (timer)
        endHost->Pause(timer, 0);
    if (state == 2)
    {
        codeSolved = 1;
        Field();
        Field();
        Field();
    }
    endHost->cursor->Show(1);
    Field();
    f.win = codeSolved;
    if (f.win == 1)
    {
        f.canvas = endHost->Begin(0);
        col.b = 0;
        col.g = 255;
        col.r = 0;
        Text(38, col);
        endHost->End();
    }
    if (playing)
    {
        do
        {
            f.status = endAudio->Status(slot);
        } while (f.status && f.status != 3);
    }
    endHost->cursor->Restore();
    Finish();
    v64();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43f86b
inline void Field()
{
    return;
}
struct HoverRect
{
    int l, t, r, b;
    int Contains(int x, int y)
    {
        return l <= x && x <= r && t <= y && y <= b ? 1 : 0;
    }
};
struct HoverWindow;
struct HoverHost
{
    char pad[8];
    HoverWindow *top;
};
extern "C" HoverHost *hoverHost;
struct HoverWindow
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
    char pad[16];
    HoverRect bounds;
    char gap[16];
    HoverWindow *child;
    int unused;
    HoverWindow *next;
    void Hover(int, int);
};
void HoverWindow::Hover(int x, int y)
{
    struct
    {
        HoverRect second, first;
        HoverWindow *p;
    } f;
    Field();
    if (0)
        return;
    Field();
    f.p = hoverHost->top;
    if (f.p != this)
    {
        f.first = f.p->bounds;
        Field();
        if (f.first.Contains(x, y))
            return;
    }
    Field();
    f.p = child;
    for (; f.p; Field(), f.p = f.p->next)
    {
        f.second = f.p->bounds;
        Field();
        if (f.second.Contains(x, y))
        {
            f.p->v43();
            break;
        }
    }
    if (!f.p)
        v43();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41d7d5
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
struct InputProfile
{
    void Read(char *);
};
struct Motion
{
    void X(float);
    void Y(float);
};
extern "C"
{
    extern Motion *panMotion;
    extern InputProfile panProfile;
    extern float panHundred, panZero, panMin, panMax;
}
inline void Field()
{
    return;
}
struct PanView
{
    char pad[0x90];
    int centerX, centerY;
    void Update(int, int);
};
void PanView::Update(int x, int y)
{
    struct
    {
        int slow;
        char keys[20];
        int fast;
        float dy, dx;
        int mid;
        float speed;
    } f;
    panProfile.Read(f.keys);
    f.speed = 1.0f;
    f.fast = GetAsyncKeyState(f.keys[14]);
    if (f.fast)
        f.speed = 2.0f;
    f.mid = GetAsyncKeyState(f.keys[12]);
    if (f.mid)
        f.speed = 1.5f;
    f.slow = GetAsyncKeyState(f.keys[15]);
    if (f.slow)
        f.speed = .25f;
    if ((f.dx = panZero - (x - centerX) / panHundred) < panMin)
        f.dx = -f.speed;
    if (f.dx > panMax)
        f.dx = f.speed;
    if ((f.dy = panZero - (y - centerY) / panHundred) < panMin)
        f.dy = -f.speed;
    if (f.dy > panMax)
        f.dy = f.speed;
    panMotion->X(f.dx);
    panMotion->Y(f.dy);
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x449ac9
inline void Field()
{
    return;
}
struct Point
{
    int x, y;
};
struct Rect
{
    int l, t, r, b;
};
struct Tile
{
    char pad[8];
    Rect box;
    char rest[34];
};
struct Mosaic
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
    virtual void v56();
    virtual void Update(Tile *);
    char pad[0x138];
    short coords[512];
    int count;
    char extra[8];
    Tile tiles[9];
    void Arrange();
};
void Mosaic::Arrange()
{
    struct
    {
        int i, order[9];
        short *p;
        Tile *t;
    } a;
    Point b;
    struct
    {
        Point delta;
        Rect box;
    } f;
    a.p = coords;
    a.order[0] = 4;
    a.order[1] = 9;
    a.order[2] = 8;
    a.order[3] = 11;
    a.order[4] = 7;
    a.order[5] = 3;
    a.order[6] = 6;
    a.order[7] = 5;
    a.order[8] = 10;
    b.x = b.y = 0;
    Field();
    for (a.i = 0; a.i < count; a.i++)
    {
        a.t = &tiles[a.order[a.i] - 3];
        Update(a.t);
        Field();
        b.x = *a.p++ - a.t->box.l;
        Field();
        b.y = *a.p++ - a.t->box.t;
        f.delta = b;
        a.t->box.l += f.delta.x;
        a.t->box.t += f.delta.y;
        a.t->box.r += f.delta.x;
        a.t->box.b += f.delta.y;
        f.box = a.t->box;
        Field();
        a.t++;
    }
    v45();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48782d
extern "C"
{
    int abs(int);
    int boxMagnitude(int);
    extern unsigned char codeSolved;
}
#pragma intrinsic(abs)
inline void Field()
{
    return;
}
struct Tile
{
    char pad[8];
    int l, t, r, b, x, y;
    unsigned char id;
    char rest[25];
};
struct OrderedTiles
{
    char pad[0x115];
    int tolerance, count;
    char gap[0x548 - 0x11d];
    Tile tiles[50];
    Tile *active;
    int Check(int);
    void Paint(Tile *);
    int Test();
};
int OrderedTiles::Test()
{
    struct
    {
        int order[6], i;
        Tile *p;
    } f;
    f.order[0] = 40;
    f.order[1] = 47;
    f.order[2] = 4;
    f.order[3] = 9;
    f.order[4] = 23;
    f.order[5] = 57;
    f.p = active;
    if (Check(1))
        Paint(f.p);
    f.p = tiles;
    for (f.i = 0; f.i < count; f.i++)
    {
        Field();
        Field();
        if (abs(f.p->x - f.p->l - (boxMagnitude(f.p->r - f.p->l) + 1) / 2) > (tolerance - 0))
            break;
        Field();
        if (abs(f.p->y - f.p->b) > (tolerance - 0))
            break;
        if (f.order[f.i] != f.p->id)
            break;
        f.p++;
    }
    if (f.i == count)
    {
        codeSolved = 1;
        Field();
        Field();
        Field();
        return 1;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x469413
struct Rect
{
    int l, t, r, b;
};
struct Choice
{
    char pre[8];
    Rect bounds;
    char gap[26];
    Choice *next;
};
inline void Field()
{
    return;
}
struct Ink
{
    int color;
};
struct PaintCanvas
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual Ink *Color(Ink *, int, int, int);
    char pad[90];
    unsigned short mode : 3, enabled : 1, pen : 4, reserved : 8;
    char gap[0xd4 - 0x60];
    int key;
    void Set(int, int);
    void Stamp(int, int, void *);
};
struct MenuCursor
{
    void Show(int);
};
struct ChoiceHost
{
    char pad[0xd4];
    MenuCursor *cursor;
    PaintCanvas *Begin(int);
    void End();
};
extern "C" ChoiceHost *choiceHost;
struct StampArchive
{
    int Open(char *, int);
    void Read(int, char *, void **);
    void Close(int);
};
extern "C"
{
    extern StampArchive *stampArchive;
    extern char stampPath[], stampKey[];
}
struct StampPanel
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
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    char pad[16];
    int left, top;
    char gap[0x105 - 28];
    void *canvas;
    char gap2[0x550 - 0x109];
    Rect bounds;
    char gap3[0x120b - 0x560];
    char buffer[0x1533 - 0x120b];
    int phase;
    void Prepare();
    void Frame(Rect);
    void SetUp();
    void Present();
};
void StampPanel::Present()
{
    struct
    {
        int old, value;
        Ink ink;
        PaintCanvas *surface;
        int file;
        void *data;
    } f;
    Prepare();
    Frame(bounds);
    f.file = stampArchive->Open(stampPath, 0);
    f.data = buffer;
    stampArchive->Read(f.file, stampKey, &f.data);
    stampArchive->Close(f.file);
    f.surface = choiceHost->Begin(0);
    f.old = f.surface->enabled;
    f.surface->enabled = 1;
    f.surface->Set(f.surface->pen, -1);
    Field();
    f.value = f.surface->Color(&f.ink, 252, 0, 252)->color;
    f.surface->key = f.value;
    Field();
    Field();
    Field();
    Field();
    Field();
    f.surface->Stamp(left, top, canvas);
    v60();
    choiceHost->End();
    SetUp();
    phase = 5;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x447851
inline void Field()
{
    return;
}
struct FontInk
{
    unsigned char r, g, b;
};
struct TextBox
{
    char pad[0x127];
    unsigned char mode;
    void Reset();
    void Fore(FontInk);
    void Back(FontInk);
    void Place(int, int, int, int);
};
struct MessageHost
{
    char pad[0xc4];
    TextBox *box;
};
struct MessageTimer
{
    void Stop(int, void *);
};
struct MessageSound
{
    void Stop(int);
};
extern "C"
{
    extern MessageHost *messageHost;
    extern MessageTimer *messageTimer;
    extern MessageSound *messageAudio;
    int boxMagnitude(int);
}
struct MessageDialog
{
    char pad[0x24e];
    int keep, sound;
    char gap[16];
    int index;
    char gap2[0x297 - 0x26a];
    int l, t, r, b;
    unsigned char mode;
    FontInk fore, back;
    void End(int);
    void Close();
};
void MessageDialog::Close()
{
    struct
    {
        TextBox *box;
        unsigned char mode;
        char pad[3];
    } f;
    messageTimer->Stop(10, this);
    if (index >= 0)
    {
        messageHost->box->Reset();
        f.mode = mode;
        f.box = messageHost->box;
        f.box->mode = f.mode;
        Field();
        messageHost->box->Fore(fore);
        messageHost->box->Back(back);
        Field();
        Field();
        Field();
        Field();
        messageHost->box->Place(l, t, boxMagnitude(r - l) + 1, boxMagnitude(b - t) + 1);
    }
    if (!keep)
    {
        messageAudio->Stop(sound);
        sound = -1;
    }
    End(2);
    Field();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x456732
struct KeyLabel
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
};
struct Binding
{
    KeyLabel *label;
    int code;
    short data;
    unsigned char dirty;
};
struct ControlMap
{
    char pad[76];
    unsigned char key[20];
};
struct BindMenu
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    char pad[0x101 - 4];
    ControlMap *map;
    char gap[14];
    Binding entries[20];
    int selected, count;
    void Change(Binding *);
    void Refresh();
    void Rebind(int);
};
void BindMenu::Rebind(int key)
{
    struct
    {
        int i;
        Binding *p;
    } f;
    if (selected >= 0)
    {
        if (key <= 7 || (key >= 42 && key <= 44) || (key >= 91 && key <= 93) || (key >= 112 && key <= 145) ||
            key >= 224)
        {
        }
        else
        {
            entries[selected].code = key;
            map->key[selected] = key;
            Change(&entries[selected]);
            Refresh();
            f.p = entries;
            for (f.i = 0; f.i < count; f.i++)
            {
                if (f.p->dirty)
                {
                    f.p->label->v45();
                }
                f.p->dirty = 0;
                f.p++;
            }
        }
    }
    switch (key)
    {
    case 112:
        v5();
        break;
    }
    return;
}
#endif
