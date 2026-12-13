#pragma pack(1)
#if RETAIL_ROUTINE == 0x41ec6d
struct ModeSource
{
    char pad[0x121];
    int level;
    int Get()
    {
        return level;
    }
    void Set(int v)
    {
        if (v >= 0 && v <= 8)
            level = v;
        return;
    }
    void Bounds(int *, int *, int *, int *);
};
struct View
{
    void Set(int, int, int, int);
};
extern "C"
{
    extern ModeSource *modes;
    extern View *viewPort;
}
struct ModeCommand
{
    void Previous();
};
void ModeCommand::Previous()
{
    int a, b, c, d, e;
    b = modes->Get();
    if (--b < 0)
        b = 0;
    modes->Set(b);
    modes->Bounds(&c, &d, &a, &e);
    viewPort->Set(c, d, e, a);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x444ec4
struct Point
{
    int x, y;
};
struct Quad
{
    Point corners[4];
    void Draw();
    void ShiftDraw(int, int);
};
void Quad::ShiftDraw(int x, int y)
{
    int i;
    for (i = 0; i < 4; ++i)
    {
        corners[i].x += x;
        corners[i].y += y;
    }
    Draw();
    for (i = 0; i < 4; ++i)
    {
        corners[i].x -= x;
        corners[i].y -= y;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x414220
inline void barrier()
{
    return;
}
struct Action
{
    void (*invoke)(int, int);
    unsigned char flags;
};
struct Screen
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
    virtual void Update(int);
};
extern "C"
{
    extern Action actions[];
    extern char flagFormat[];
    extern unsigned char sceneFlag;
    extern Screen *activeScreen;
    int sprintf(char *, const char *, ...);
    void changeFlag(int);
}
struct ActionService
{
    void Dispatch(unsigned, int, int);
};
void ActionService::Dispatch(unsigned id, int x, int y)
{
    Action *a;
    char name[40];
    a = &actions[id];
    if (id < 32)
    {
        a->invoke(x, y);
    }
    barrier();
    sprintf(name, flagFormat, sceneFlag);
    if (!(a->flags & 2))
        changeFlag(0);
    if (a->flags & 1)
        activeScreen->Update(1);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x47eac8
struct MousePanel
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void LeftDown(int, int);
    virtual void LeftUp(int, int);
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual int Hit(int, int);
    char pad[0x84];
    int active;
    void Handle(int, int);
};
struct CursorState
{
    int Down(int, int);
};
struct Manager
{
    char pad[0xd4];
    CursorState *cursor;
};
extern "C" Manager *mouseManager;
void MousePanel::Handle(int x, int y)
{
    if (active && !Hit(x, y))
        LeftUp(x, y);
    else if (!active && mouseManager->cursor->Down(0, 1))
        LeftDown(x, y);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x492fcd
struct MouseWindow
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void Down(int, int);
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void Finish();
    void Local(int, int);
    void Route(int, int);
};
struct WinManager
{
    void Capture(MouseWindow *, int);
    MouseWindow *At(MouseWindow *, int, int);
};
extern "C" WinManager *mouseWindows;
void MouseWindow::Route(int x, int y)
{
    mouseWindows->Capture(0, 0);
    MouseWindow *target = mouseWindows->At(this, x, y);
    if (target && target != this)
        target->Down(x, y);
    else
        Local(x, y);
    mouseWindows->Capture(this, 1);
    Finish();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f2d40
// Each row contains 32 packed 16-bit pixels. The original blitter embeds pixel pairs as immediate operands.
#define DRAW_ROW(p0,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12,p13,p14,p15) __asm mov dword ptr [edi+0], p0 \
__asm mov dword ptr [edi+4], p1 \
__asm mov dword ptr [edi+8], p2 \
__asm mov dword ptr [edi+12], p3 \
__asm mov dword ptr [edi+16], p4 \
__asm mov dword ptr [edi+20], p5 \
__asm mov dword ptr [edi+24], p6 \
__asm mov dword ptr [edi+28], p7 \
__asm mov dword ptr [edi+32], p8 \
__asm mov dword ptr [edi+36], p9 \
__asm mov dword ptr [edi+40], p10 \
__asm mov dword ptr [edi+44], p11 \
__asm mov dword ptr [edi+48], p12 \
__asm mov dword ptr [edi+52], p13 \
__asm mov dword ptr [edi+56], p14 \
__asm mov dword ptr [edi+60], p15
extern "C" void drawPackedTileA(void *output,int pitch) {
__asm mov eax,pitch
__asm mov edi,output
DRAW_ROW(0x0c641065, 0x0c641064, 0x10840c64, 0x0c640c64, 0x10851065, 0x10840c65, 0x10641064, 0x10840c64, 0x10841064, 0x10641064, 0x10641064, 0x10641064, 0x10851064, 0x0c640c64, 0x10650c64, 0x10851064)
__asm add edi,eax
DRAW_ROW(0x14841065, 0x14641084, 0x14851084, 0x106414a5, 0x14861486, 0x14851085, 0x14a51064, 0x14841063, 0x10641084, 0x10841084, 0x14841484, 0x14840c63, 0x14851484, 0x10841485, 0x10651064, 0x10851086)
__asm add edi,eax
DRAW_ROW(0x10650c64, 0x18a514a5, 0x18a618a5, 0x18a61485, 0x18a614a6, 0x18c91cc9, 0x188418a6, 0x18a51884, 0x148418a5, 0x18a514a4, 0x188518a5, 0x18a518a5, 0x18c61484, 0x14a614a5, 0x14a61486, 0x10861085)
__asm add edi,eax
DRAW_ROW(0x10641064, 0x0c631085, 0x0c630c43, 0x0c430c63, 0x0c641064, 0x0c630c63, 0x10641064, 0x0c631084, 0x10640c64, 0x0c421063, 0x10631063, 0x10631063, 0x0c631063, 0x0c640c64, 0x10640c63, 0x10851485)
__asm add edi,eax
DRAW_ROW(0x10840c43, 0x0c421486, 0x0c430c63, 0x0c430c63, 0x10640c63, 0x10850c43, 0x10641063, 0x10640c64, 0x10641086, 0x0c420c63, 0x10630c62, 0x10630c63, 0x10641064, 0x0c640c64, 0x0c640c63, 0x10641485)
__asm add edi,eax
DRAW_ROW(0x10640c63, 0x0c421486, 0x10640c42, 0x0c420843, 0x0c631064, 0x10641064, 0x10640c63, 0x10841063, 0x10641064, 0x10831063, 0x10630c42, 0x10841063, 0x0c640c64, 0x0c630c63, 0x10640c63, 0x10841485)
__asm add edi,eax
DRAW_ROW(0x10840c64, 0x0c621484, 0x0c421063, 0x0c430c43, 0x10630c42, 0x10631063, 0x10851063, 0x10840842, 0x10631063, 0x10631063, 0x0c421063, 0x10641063, 0x0c631064, 0x0c631065, 0x0c640c62, 0x10651484)
__asm add edi,eax
DRAW_ROW(0x14851084, 0x104314a6, 0x0c430c42, 0x10630c43, 0x10630842, 0x0c631063, 0x10631084, 0x08421063, 0x10631063, 0x10630c63, 0x10631063, 0x10631063, 0x10641084, 0x0c631064, 0x10840c43, 0x14a514a5)
__asm add edi,eax
DRAW_ROW(0x10630c63, 0x084318a4, 0x0c431064, 0x10630c63, 0x08410c43, 0x10851063, 0x10431063, 0x0c421063, 0x10631084, 0x10631063, 0x0c631064, 0x10651063, 0x10631084, 0x10640c63, 0x10630c64, 0x10631484)
__asm add edi,eax
DRAW_ROW(0x14841063, 0x0c4214a5, 0x14640c63, 0x10630c63, 0x10630c43, 0x10640863, 0x10631064, 0x10640c62, 0x10631064, 0x10841464, 0x10631084, 0x14841064, 0x10831063, 0x0c631064, 0x10631083, 0x148418a5)
__asm add edi,eax
DRAW_ROW(0x10631043, 0x0c4218a5, 0x0c420c42, 0x0c421484, 0x10631064, 0x10641063, 0x10631484, 0x10631063, 0x10631063, 0x14841063, 0x0c421063, 0x10641083, 0x10631084, 0x0c431063, 0x10641043, 0x10631884)
__asm add edi,eax
DRAW_ROW(0x10641063, 0x084314a5, 0x10630c43, 0x14850c43, 0x10630c43, 0x10631484, 0x10630c43, 0x14641463, 0x0c631063, 0x14841483, 0x10631484, 0x14840842, 0x0c431485, 0x0c631063, 0x14840c42, 0x14841484)
__asm add edi,eax
DRAW_ROW(0x14841063, 0x0c4314a4, 0x0c430843, 0x10630c63, 0x10631484, 0x0c431484, 0x10631063, 0x10641064, 0x106314a5, 0x10840c62, 0x14851485, 0x0c621063, 0x10641063, 0x0c631063, 0x10630c43, 0x14841885)
__asm add edi,eax
DRAW_ROW(0x14841063, 0x0c4314a5, 0x0c430c43, 0x10630c43, 0x10630c43, 0x0c631063, 0x10641464, 0x14641063, 0x14631485, 0x0c431484, 0x14841064, 0x0c421083, 0x10630c63, 0x0c430c63, 0x10630c43, 0x148414a5)
__asm add edi,eax
DRAW_ROW(0x10641063, 0x0c431484, 0x0c430c63, 0x0c631043, 0x0c630c43, 0x0c630c43, 0x10640c43, 0x10631484, 0x10631063, 0x14841063, 0x10841485, 0x10831484, 0x10630c63, 0x0c630c63, 0x10630c43, 0x14841084)
__asm add edi,eax
DRAW_ROW(0x10641063, 0x0c631064, 0x0c430c42, 0x10441063, 0x0c631063, 0x10640c64, 0x14641064, 0x10631063, 0x10631064, 0x10641464, 0x10641484, 0x14851063, 0x0c421063, 0x0c631063, 0x14630c42, 0x14841484)
__asm add edi,eax
DRAW_ROW(0x10841063, 0x104318a5, 0x0c430843, 0x0c631064, 0x14841064, 0x04221084, 0x0c631064, 0x14641044, 0x08421064, 0x10641063, 0x10841063, 0x10641064, 0x10631084, 0x0c621064, 0x10631064, 0x10841484)
__asm add edi,eax
DRAW_ROW(0x14841463, 0x0c431484, 0x0c631042, 0x10430c43, 0x10631064, 0x10641064, 0x14640842, 0x0c631064, 0x14641464, 0x14840c63, 0x10641484, 0x10631064, 0x10631063, 0x10641063, 0x10841062, 0x18841485)
__asm add edi,eax
DRAW_ROW(0x10630c42, 0x0c431884, 0x10630c63, 0x10640c63, 0x10641063, 0x10631064, 0x08420c42, 0x10631064, 0x10641484, 0x10841064, 0x10641084, 0x10631083, 0x10631063, 0x0c621064, 0x0c631063, 0x0c421484)
__asm add edi,eax
DRAW_ROW(0x14851063, 0x0c631484, 0x0c430841, 0x0c631485, 0x10631044, 0x0c421063, 0x14841464, 0x14840c43, 0x10840c43, 0x14841464, 0x10631084, 0x10851083, 0x0c631064, 0x0c631063, 0x10841062, 0x148414a4)
__asm add edi,eax
DRAW_ROW(0x10841063, 0x0c6218a5, 0x0c421063, 0x10640c63, 0x10641063, 0x10631063, 0x10630c63, 0x0c431484, 0x14841484, 0x10841484, 0x10851483, 0x10851064, 0x10641084, 0x0c631083, 0x10631063, 0x108414a6)
__asm add edi,eax
DRAW_ROW(0x14a71064, 0x104218c8, 0x08411064, 0x10631485, 0x10631464, 0x10640c43, 0x10641042, 0x14640421, 0x10631063, 0x10841084, 0x10851064, 0x0c631485, 0x14861064, 0x10630c63, 0x10650c64, 0x14a518a8)
__asm add edi,eax
DRAW_ROW(0x14861064, 0x0c6314a8, 0x0c630c43, 0x14850c63, 0x10641063, 0x0c421484, 0x0c621064, 0x10631084, 0x10841064, 0x10841484, 0x10851064, 0x14861084, 0x10861065, 0x10841064, 0x10640c65, 0x148618c8)
__asm add edi,eax
DRAW_ROW(0x14861086, 0x0c4314a5, 0x08421063, 0x0c631485, 0x14841485, 0x10631063, 0x10640c42, 0x10641464, 0x14840c63, 0x14841084, 0x10641485, 0x10851065, 0x0c641065, 0x10851084, 0x10841086, 0x14a614a6)
__asm add edi,eax
DRAW_ROW(0x14851064, 0x10631486, 0x10640c64, 0x10641484, 0x14840c64, 0x10841485, 0x14841484, 0x14841485, 0x0c631485, 0x10851064, 0x10851065, 0x0c641085, 0x10651065, 0x10640c64, 0x10851063, 0x10851485)
__asm add edi,eax
DRAW_ROW(0x10651063, 0x0c631485, 0x10641084, 0x10841084, 0x0c431485, 0x10850842, 0x10851084, 0x14851084, 0x10851064, 0x10851085, 0x10641485, 0x10841065, 0x10640864, 0x0c630c64, 0x10640c43, 0x10841486)
__asm add edi,eax
DRAW_ROW(0x14a50c63, 0x0c631485, 0x0c640c64, 0x10841063, 0x14850c64, 0x10640c64, 0x14850843, 0x10640c64, 0x14851085, 0x0c441485, 0x10851085, 0x10641084, 0x0c431064, 0x10640c63, 0x10640c63, 0x14851485)
__asm add edi,eax
DRAW_ROW(0x10851084, 0x108514a5, 0x0c640c65, 0x10851065, 0x0c431084, 0x0c431084, 0x0c640c64, 0x08431486, 0x10651064, 0x14a51084, 0x10640c43, 0x10640843, 0x10640c64, 0x0c630c63, 0x10650c64, 0x14a51485)
__asm add edi,eax
DRAW_ROW(0x10650c63, 0x0c441085, 0x10850c64, 0x10651065, 0x0c641065, 0x14a61064, 0x10851064, 0x10850843, 0x0c640c63, 0x10851085, 0x0c631485, 0x0c631085, 0x10640c63, 0x0c630c63, 0x0c641064, 0x10841485)
__asm add edi,eax
DRAW_ROW(0x10650c63, 0x10641485, 0x0c640c63, 0x10640c64, 0x10851064, 0x10641064, 0x0c631064, 0x0c631063, 0x10631063, 0x10630c43, 0x14841064, 0x10630c43, 0x0c620c63, 0x0c640c64, 0x10640c63, 0x14841485)
__asm add edi,eax
DRAW_ROW(0x10850c63, 0x14a514a5, 0x18a618a5, 0x18a61485, 0x18a618a6, 0x18c91cc9, 0x188418a6, 0x18a51484, 0x148418a5, 0x18a51484, 0x188518a5, 0x18a51ca5, 0x18c51484, 0x14a614a5, 0x14861486, 0x14841085)
__asm add edi,eax
DRAW_ROW(0x10840c63, 0x14641084, 0x14851084, 0x10641485, 0x148614a6, 0x14a51085, 0x14a51064, 0x14851063, 0x10641084, 0x10841464, 0x14841484, 0x14841063, 0x14851484, 0x10841485, 0x10651064, 0x10841086)
return;
}
#undef DRAW_ROW
#endif

#if RETAIL_ROUTINE == 0x4f3b74
// Each row contains 32 packed 16-bit pixels. The original blitter embeds pixel pairs as immediate operands.
#define DRAW_ROW(p0,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12,p13,p14,p15) __asm mov dword ptr [edi+0], p0 \
__asm mov dword ptr [edi+4], p1 \
__asm mov dword ptr [edi+8], p2 \
__asm mov dword ptr [edi+12], p3 \
__asm mov dword ptr [edi+16], p4 \
__asm mov dword ptr [edi+20], p5 \
__asm mov dword ptr [edi+24], p6 \
__asm mov dword ptr [edi+28], p7 \
__asm mov dword ptr [edi+32], p8 \
__asm mov dword ptr [edi+36], p9 \
__asm mov dword ptr [edi+40], p10 \
__asm mov dword ptr [edi+44], p11 \
__asm mov dword ptr [edi+48], p12 \
__asm mov dword ptr [edi+52], p13 \
__asm mov dword ptr [edi+56], p14 \
__asm mov dword ptr [edi+60], p15
extern "C" void drawPackedTileB(void *output,int pitch) {
__asm mov eax,pitch
__asm mov edi,output
DRAW_ROW(0x18c420c5, 0x18c420c4, 0x210418c4, 0x18c418c4, 0x210520c5, 0x210418c5, 0x20c420c4, 0x210418c4, 0x210420c4, 0x20c420c4, 0x20c420c4, 0x20c420c4, 0x210520c4, 0x18c418c4, 0x20c518c4, 0x210520c4)
__asm add edi,eax
DRAW_ROW(0x290420c5, 0x28c42104, 0x29052104, 0x20c42945, 0x29062906, 0x29052105, 0x294520c4, 0x290420c3, 0x20c42104, 0x21042104, 0x29042904, 0x290418c3, 0x29052904, 0x21042905, 0x20c520c4, 0x21052106)
__asm add edi,eax
DRAW_ROW(0x20c518c4, 0x31452945, 0x31463145, 0x31462905, 0x31462946, 0x31893989, 0x31043146, 0x31453104, 0x29043145, 0x31452944, 0x31053145, 0x31453145, 0x31862904, 0x29462945, 0x29462906, 0x21062105)
__asm add edi,eax
DRAW_ROW(0x20c420c4, 0x18c32105, 0x18c31883, 0x188318c3, 0x18c420c4, 0x18c318c3, 0x20c420c4, 0x18c32104, 0x20c418c4, 0x188220c3, 0x20c320c3, 0x20c320c3, 0x18c320c3, 0x18c418c4, 0x20c418c3, 0x21052905)
__asm add edi,eax
DRAW_ROW(0x21041883, 0x18822906, 0x188318c3, 0x188318c3, 0x20c418c3, 0x21051883, 0x20c420c3, 0x20c418c4, 0x20c42106, 0x188218c3, 0x20c318c2, 0x20c318c3, 0x20c420c4, 0x18c418c4, 0x18c418c3, 0x20c42905)
__asm add edi,eax
DRAW_ROW(0x20c418c3, 0x18822906, 0x20c41882, 0x18821083, 0x18c320c4, 0x20c420c4, 0x20c418c3, 0x210420c3, 0x20c420c4, 0x210320c3, 0x20c31882, 0x210420c3, 0x18c418c4, 0x18c318c3, 0x20c418c3, 0x21042905)
__asm add edi,eax
DRAW_ROW(0x210418c4, 0x18c22904, 0x188220c3, 0x18831883, 0x20c31882, 0x20c320c3, 0x210520c3, 0x21041082, 0x20c320c3, 0x20c320c3, 0x188220c3, 0x20c420c3, 0x18c320c4, 0x18c320c5, 0x18c418c2, 0x20c52904)
__asm add edi,eax
DRAW_ROW(0x29052104, 0x20832946, 0x18831882, 0x20c31883, 0x20c31082, 0x18c320c3, 0x20c32104, 0x108220c3, 0x20c320c3, 0x20c318c3, 0x20c320c3, 0x20c320c3, 0x20c42104, 0x18c320c4, 0x21041883, 0x29452945)
__asm add edi,eax
DRAW_ROW(0x20c318c3, 0x10833144, 0x188320c4, 0x20c318c3, 0x10811883, 0x210520c3, 0x208320c3, 0x188220c3, 0x20c32104, 0x20c320c3, 0x18c320c4, 0x20c520c3, 0x20c32104, 0x20c418c3, 0x20c318c4, 0x20c32904)
__asm add edi,eax
DRAW_ROW(0x290420c3, 0x18822945, 0x28c418c3, 0x20c318c3, 0x20c31883, 0x20c410c3, 0x20c320c4, 0x20c418c2, 0x20c320c4, 0x210428c4, 0x20c32104, 0x290420c4, 0x210320c3, 0x18c320c4, 0x20c32103, 0x29043145)
__asm add edi,eax
DRAW_ROW(0x20c32083, 0x18823145, 0x18821882, 0x18822904, 0x20c320c4, 0x20c420c3, 0x20c32904, 0x20c320c3, 0x20c320c3, 0x290420c3, 0x188220c3, 0x20c42103, 0x20c32104, 0x188320c3, 0x20c42083, 0x20c33104)
__asm add edi,eax
DRAW_ROW(0x20c420c3, 0x10832945, 0x20c31883, 0x29051883, 0x20c31883, 0x20c32904, 0x20c31883, 0x28c428c3, 0x18c320c3, 0x29042903, 0x20c32904, 0x29041082, 0x18832905, 0x18c320c3, 0x29041882, 0x29042904)
__asm add edi,eax
DRAW_ROW(0x290420c3, 0x18832944, 0x18831083, 0x20c318c3, 0x20c32904, 0x18832904, 0x20c320c3, 0x20c420c4, 0x20c32945, 0x210418c2, 0x29052905, 0x18c220c3, 0x20c420c3, 0x18c320c3, 0x20c31883, 0x29043105)
__asm add edi,eax
DRAW_ROW(0x290420c3, 0x18832945, 0x18831883, 0x20c31883, 0x20c31883, 0x18c320c3, 0x20c428c4, 0x28c420c3, 0x28c32905, 0x18832904, 0x290420c4, 0x18822103, 0x20c318c3, 0x188318c3, 0x20c31883, 0x29042945)
__asm add edi,eax
DRAW_ROW(0x20c420c3, 0x18832904, 0x188318c3, 0x18c32083, 0x18c31883, 0x18c31883, 0x20c41883, 0x20c32904, 0x20c320c3, 0x290420c3, 0x21042905, 0x21032904, 0x20c318c3, 0x18c318c3, 0x20c31883, 0x29042104)
__asm add edi,eax
DRAW_ROW(0x20c420c3, 0x18c320c4, 0x18831882, 0x208420c3, 0x18c320c3, 0x20c418c4, 0x28c420c4, 0x20c320c3, 0x20c320c4, 0x20c428c4, 0x20c42904, 0x290520c3, 0x188220c3, 0x18c320c3, 0x28c31882, 0x29042904)
__asm add edi,eax
DRAW_ROW(0x210420c3, 0x20833145, 0x18831083, 0x18c320c4, 0x290420c4, 0x08422104, 0x18c320c4, 0x28c42084, 0x108220c4, 0x20c420c3, 0x210420c3, 0x20c420c4, 0x20c32104, 0x18c220c4, 0x20c320c4, 0x21042904)
__asm add edi,eax
DRAW_ROW(0x290428c3, 0x18832904, 0x18c32082, 0x20831883, 0x20c320c4, 0x20c420c4, 0x28c41082, 0x18c320c4, 0x28c428c4, 0x290418c3, 0x20c42904, 0x20c320c4, 0x20c320c3, 0x20c420c3, 0x210420c2, 0x31042905)
__asm add edi,eax
DRAW_ROW(0x20c31882, 0x18833104, 0x20c318c3, 0x20c418c3, 0x20c420c3, 0x20c320c4, 0x10821882, 0x20c320c4, 0x20c42904, 0x210420c4, 0x20c42104, 0x20c32103, 0x20c320c3, 0x18c220c4, 0x18c320c3, 0x18822904)
__asm add edi,eax
DRAW_ROW(0x290520c3, 0x18c32904, 0x18831081, 0x18c32905, 0x20c32084, 0x188220c3, 0x290428c4, 0x29041883, 0x21041883, 0x290428c4, 0x20c32104, 0x21052103, 0x18c320c4, 0x18c320c3, 0x210420c2, 0x29042944)
__asm add edi,eax
DRAW_ROW(0x210420c3, 0x18c23145, 0x188220c3, 0x20c418c3, 0x20c420c3, 0x20c320c3, 0x20c318c3, 0x18832904, 0x29042904, 0x21042904, 0x21052903, 0x210520c4, 0x20c42104, 0x18c32103, 0x20c320c3, 0x21042946)
__asm add edi,eax
DRAW_ROW(0x294720c4, 0x20823188, 0x108120c4, 0x20c32905, 0x20c328c4, 0x20c41883, 0x20c42082, 0x28c40841, 0x20c320c3, 0x21042104, 0x210520c4, 0x18c32905, 0x290620c4, 0x20c318c3, 0x20c518c4, 0x29453148)
__asm add edi,eax
DRAW_ROW(0x290620c4, 0x18c32948, 0x18c31883, 0x290518c3, 0x20c420c3, 0x18822904, 0x18c220c4, 0x20c32104, 0x210420c4, 0x21042904, 0x210520c4, 0x29062104, 0x210620c5, 0x210420c4, 0x20c418c5, 0x29063188)
__asm add edi,eax
DRAW_ROW(0x29062106, 0x18832945, 0x108220c3, 0x18c32905, 0x29042905, 0x20c320c3, 0x20c41882, 0x20c428c4, 0x290418c3, 0x29042104, 0x20c42905, 0x210520c5, 0x18c420c5, 0x21052104, 0x21042106, 0x29462946)
__asm add edi,eax
DRAW_ROW(0x290520c4, 0x20c32906, 0x20c418c4, 0x20c42904, 0x290418c4, 0x21042905, 0x29042904, 0x29042905, 0x18c32905, 0x210520c4, 0x210520c5, 0x18c42105, 0x20c520c5, 0x20c418c4, 0x210520c3, 0x21052905)
__asm add edi,eax
DRAW_ROW(0x20c520c3, 0x18c32905, 0x20c42104, 0x21042104, 0x18832905, 0x21051082, 0x21052104, 0x29052104, 0x210520c4, 0x21052105, 0x20c42905, 0x210420c5, 0x20c410c4, 0x18c318c4, 0x20c41883, 0x21042906)
__asm add edi,eax
DRAW_ROW(0x294518c3, 0x18c32905, 0x18c418c4, 0x210420c3, 0x290518c4, 0x20c418c4, 0x29051083, 0x20c418c4, 0x29052105, 0x18842905, 0x21052105, 0x20c42104, 0x188320c4, 0x20c418c3, 0x20c418c3, 0x29052905)
__asm add edi,eax
DRAW_ROW(0x21052104, 0x21052945, 0x18c418c5, 0x210520c5, 0x18832104, 0x18832104, 0x18c418c4, 0x10832906, 0x20c520c4, 0x29452104, 0x20c41883, 0x20c41083, 0x20c418c4, 0x18c318c3, 0x20c518c4, 0x29452905)
__asm add edi,eax
DRAW_ROW(0x20c518c3, 0x18842105, 0x210518c4, 0x20c520c5, 0x18c420c5, 0x294620c4, 0x210520c4, 0x21051083, 0x18c418c3, 0x21052105, 0x18c32905, 0x18c32105, 0x20c418c3, 0x18c318c3, 0x18c420c4, 0x21042905)
__asm add edi,eax
DRAW_ROW(0x20c518c3, 0x20c42905, 0x18c418c3, 0x20c418c4, 0x210520c4, 0x20c420c4, 0x18c320c4, 0x18c320c3, 0x20c320c3, 0x20c31883, 0x290420c4, 0x20c31883, 0x18c218c3, 0x18c418c4, 0x20c418c3, 0x29042905)
__asm add edi,eax
DRAW_ROW(0x210518c3, 0x29452945, 0x31463145, 0x31462905, 0x31463146, 0x31893989, 0x31043146, 0x31452904, 0x29043145, 0x31452904, 0x31053145, 0x31453945, 0x31852904, 0x29462945, 0x29062906, 0x29042105)
__asm add edi,eax
DRAW_ROW(0x210418c3, 0x28c42104, 0x29052104, 0x20c42905, 0x29062946, 0x29452105, 0x294520c4, 0x290520c3, 0x20c42104, 0x210428c4, 0x29042904, 0x290420c3, 0x29052904, 0x21042905, 0x20c520c4, 0x21042106)
return;
}
#undef DRAW_ROW
#endif

#if RETAIL_ROUTINE == 0x432d4c
struct SoundEngine
{
    int Open(void *, int, int);
    void Start(int);
    int State(int);
};
extern "C" SoundEngine *soundEngine;
struct Cue
{
    void *data;
    int reserved;
};
struct SoundList432d4c
{
    char pad[4477];
    Cue entries[15];
    char space[10];
    unsigned activeMask;
    void Play(int, int);
};
void SoundList432d4c::Play(int index, int wait)
{
    if (index >= 15)
        return;
    void *data = entries[index].data;
    if (!data)
        return;
    int id = soundEngine->Open(data, 1, -1);
    if (id >= 0)
    {
        if (id < 31)
            activeMask |= 1 << id;
        soundEngine->Start(id);
        if (wait)
            while (soundEngine->State(id) && soundEngine->State(id) != 3)
                ;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4403af
struct SoundEngine
{
    int Open(void *, int, int);
    void Start(int);
    int State(int);
};
extern "C" SoundEngine *soundEngine;
struct Cue
{
    void *data;
    int reserved;
};
struct SoundList4403af
{
    char pad[457];
    Cue entries[15];
    char space[10];
    unsigned activeMask;
    void Play(int, int);
};
void SoundList4403af::Play(int index, int wait)
{
    if (index >= 15)
        return;
    void *data = entries[index].data;
    if (!data)
        return;
    int id = soundEngine->Open(data, 1, -1);
    if (id >= 0)
    {
        if (id < 31)
            activeMask |= 1 << id;
        soundEngine->Start(id);
        if (wait)
            while (soundEngine->State(id) && soundEngine->State(id) != 3)
                ;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x490289
struct SoundEngine
{
    int Open(void *, int, int);
    void Start(int);
    int State(int);
};
extern "C" SoundEngine *soundEngine;
struct Cue
{
    void *data;
    int reserved;
};
struct SoundList490289
{
    char pad[1961];
    Cue entries[2];
    char space[8];
    unsigned activeMask;
    void Play(int, int);
};
void SoundList490289::Play(int index, int wait)
{
    if (index >= 2)
        return;
    void *data = entries[index].data;
    if (!data)
        return;
    int id = soundEngine->Open(data, 1, -1);
    if (id >= 0)
    {
        if (id < 31)
            activeMask |= 1 << id;
        soundEngine->Start(id);
        if (wait)
            while (soundEngine->State(id) && soundEngine->State(id) != 3)
                ;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x44f652
extern "C"
{
    extern unsigned char digitBank, activeDigit, digitTable[256][10], flag44f652;
}
struct Script44f652
{
    char pad[20];
    unsigned char *p;
    unsigned char Read()
    {
        return *p++;
    }
    void Select();
};
void Script44f652::Select()
{
    unsigned char digit;
    digit = Read();
    if (((unsigned char *)digitTable)[digitBank * 10 + digit] == 1)
    {
        activeDigit = digit + digitBank * 10;
    }
    else
    {
        switch (digit)
        {
        case 0:
        case 8:
        case 9:
            activeDigit = digit;
            digitBank = 0;
            break;
        default:
            activeDigit = digitBank * 10 + 1;
            break;
        }
    }
    flag44f652 = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x450a90
extern "C"
{
    extern unsigned char digitBank, activeDigit, digitTable[256][10], flag450a90;
}
struct Script450a90
{
    char pad[20];
    unsigned char *p;
    unsigned char Read()
    {
        return *p++;
    }
    void Select();
};
void Script450a90::Select()
{
    unsigned char digit;
    digit = Read();
    if (((unsigned char *)digitTable)[digitBank * 10 + digit] == 1)
    {
        activeDigit = digit + digitBank * 10;
    }
    else
    {
        switch (digit)
        {
        case 0:
        case 8:
        case 9:
            activeDigit = digit;
            digitBank = 0;
            break;
        default:
            activeDigit = digitBank * 10 + 1;
            break;
        }
    }
    flag450a90 = 1;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x450bbc
extern "C"
{
    extern unsigned char digitBank, activeDigit, digitTable[256][10], flag450bbc;
}
struct Script450bbc
{
    char pad[20];
    unsigned char *p;
    unsigned char Read()
    {
        return *p++;
    }
    void Select();
};
void Script450bbc::Select()
{
    unsigned char digit;
    digit = Read();
    if (((unsigned char *)digitTable)[digitBank * 10 + digit] == 1)
    {
        activeDigit = digit + digitBank * 10;
    }
    else
    {
        switch (digit)
        {
        case 0:
        case 8:
        case 9:
            activeDigit = digit;
            digitBank = 0;
            break;
        default:
            activeDigit = digitBank * 10 + 1;
            break;
        }
    }
    flag450bbc = 1;
    return;
}
#endif
