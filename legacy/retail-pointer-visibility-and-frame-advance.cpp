#pragma pack(1)
#if RETAIL_ROUTINE == 0x4ce0b3
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
    TableRect *Init(int, int, int, int, int);
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 > vt)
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
struct TablePort
{
    int pad[2], w, h, more[4];
    TableRect box, clip;
    void Blit(int, int, TablePort *, TableRect);
    TableRect Bounds()
    {
        return box;
    }
    TableRect Limit()
    {
        return clip;
    }
    void Reset()
    {
        TableRect a;
        a.Size(0, 0, w - 1, h - 1);
        clip = a;
        box = clip;
        return;
    }
    TableRect Restore(TableRect e)
    {
        TableRect a = clip;
        TableRect b, c, d;
        b.Size(0, 0, w - 1, h - 1);
        clip = *e.Intersect(&c, b);
        box = *box.Intersect(&d, clip);
        return a;
    }
    TableRect Clip(TableRect e)
    {
        TableRect a = box;
        TableRect *b;
        TableRect c;
        TableRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        return a;
    }
};
struct MouseImage
{
    int type, pad, count, spare, dx, dy, w, h, period, pixels, mode;
    char gap[0x108];
    int timer, frame;
    TablePort *saved;
    int more[2], valid;
    void Draw(TablePort *, int, int);
    int Advance()
    {
        int a;
        if (mode || frame)
        {
            timer--;
            if (timer <= 0)
            {
                timer = period;
                a = frame;
                a++;
                if (count <= a)
                {
                    if (!mode)
                        a = 0;
                    else if (mode == 1)
                        a = 0;
                    else if (mode == 2)
                        a = 0 - count + 2;
                }
                frame = a;
                Field();
                return 1;
            }
        }
        return 0;
    }
    int Native()
    {
        return type == 129 ? 1 : 0;
    }
    int Active()
    {
        return type == 130 ? 1 : 0;
    }
    void Erase(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Size(0, 0, w - 1, h - 1);
            p->Blit(x - dx, y - dy, q, a);
        }
        return;
    }
    void Capture(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Init(x - dx, y - dy, x - dx + w - 1, y - dy + h - 1, 1);
            q->Blit(0, 0, p, a);
            valid = 1;
            return;
        }
        valid = 0;
        return;
    }
};
struct MouseScreen
{
    int Lock();
    void Unlock();
};
extern "C"
{
    extern MouseScreen *mouseScreen;
    __declspec(dllimport) int __stdcall ShowCursor(int);
    __declspec(dllimport) void __stdcall Sleep(unsigned long);
    extern int cursorEnabled;
}
struct MouseView
{
    int pad[3], hide, show, busy, animating, setting;
    TablePort *p;
    int more[4], visible;
    MouseImage img;
    struct Pos
    {
        int x, y;
    } pos;
    void Hide(int restore);
};
void MouseView::Hide(int restore)
{
    TableRect a, b;
    a.l = a.t = a.r = a.b = 0;
    Field();
    b.l = b.t = b.r = b.b = 0;
    Field();
    hide = 1;
    visible--;
    if (!cursorEnabled)
        return;
    if (visible == 0)
    {
        Field();
        if (img.Native())
            ShowCursor(0);
        else
        {
            Field();
            if (img.Active())
            {
                if (img.valid && restore)
                {
                    while (busy || animating)
                        Sleep(1);
                    if (mouseScreen->Lock())
                    {
                        a = p->Bounds();
                        b = p->Limit();
                        p->Reset();
                        p->Clip(p->Limit());
                        img.Erase(p, img.saved, pos.x, pos.y);
                        p->Restore(b);
                        p->Clip(a);
                    }
                    mouseScreen->Unlock();
                }
                img.valid = 0;
            }
        }
    }
    hide = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4cd701
// clang-format off
inline void Field(){return;}struct TableRect{int l,t,r,b;TableRect*Intersect(TableRect*,TableRect);TableRect*Init(int,int,int,int,int);void Size(int vl,int vt,int vr,int vb){if(1){if(vl-0-0-0<vr){l=vl;r=vr;}else{l=vr;r=vl;}if(vt-0-0-0<vb){t=vt;b=vb;}else{t=vb;b=vt;}}else{l=vl;r=vr;t=vt;b=vb;}return;}};
struct Ink{int data;};
struct TablePort{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual Ink Color(int,int,int);int pad[1],w,h,more[4];TableRect box,clip;char space[30];unsigned short low:3,keyed:1,mode:4,high:8;char skip[116];Ink ink;Ink Key(){return ink;}void Set(int v){ink.data=v;return;}int Keyed(){return keyed;}int Enable(){int a=keyed;keyed=1;Raster(mode,-1);return a;}void Raster(int,int);void Keyed(int);void Blit(int,int,TablePort*,TableRect);TableRect Bounds(){return box;}TableRect Limit(){return clip;}void Reset(){TableRect a;clip=*a.Init(0,0,w-1,h-1,1);box=clip;return;}TableRect Restore(TableRect e){TableRect a=clip;TableRect b,c,d;clip=*e.Intersect(&c,*b.Init(0,0,w-0-0-0-0-0-0-1,h-1,1));box=*box.Intersect(&d,clip);return a;}TableRect Clip(TableRect e){TableRect a=box;TableRect*b;TableRect c;TableRect*d;if(1)b=e.Intersect(&c,clip);else b=&e;d=b;box=*d;return a;}};
struct MouseImage{int type,pad[3],dx,dy,w,h,period,pixels;char gap[0x110];int frame;TablePort*saved;int more[2],valid;void Draw(TablePort*p,int x,int y){TableRect a;int b;Ink c;int d;if(pixels){c=p->Key();d=p->Keyed();b=frame*w;if(b<0)b=0-b;p->Set(p->Color(255,0,255).data);p->Enable();a.Init(b,0,b+w-1,h-1,1);p->Blit(x-dx,y-dy,(TablePort*)pad[2],a);p->Keyed(d);p->Set(*(int*)&c);}return;}int Native(){return type==129?1:0;}int Active(){return type==130?1:0;}void Erase(TablePort*p,TablePort*q,int x,int y){TableRect a;if(pixels){a.Init(0,0,w-1,h-1,1);p->Blit(x-dx,y-dy,q,a);}return;}void Capture(TablePort*p,TablePort*q,int x,int y){TableRect a;if(pixels){a.Size(x-dx,y-dy,x-dx+w-1,y-dy+h-1);q->Blit(0,0,p,a);valid=1;return;}valid=0;return;}};
struct MouseScreen{int Lock();void Unlock();};extern "C"{extern MouseScreen*mouseScreen;__declspec(dllimport) int __stdcall GetCursorPos(void*);__declspec(dllimport) int __stdcall ShowCursor(int);__declspec(dllimport) void __stdcall Sleep(unsigned long);extern int cursorEnabled;}struct MouseView{int pad[4],show,busy,animating,setting;TablePort*p;int more[4],visible;MouseImage img;struct Pos{int x,y;}pos;void Show();};
// clang-format on
void MouseView::Show()
{
    TableRect a, b;
    a.l = a.t = a.r = a.b = 0;
    Field();
    b.l = b.t = b.r = b.b = 0;
    Field();
    show = 1;
    visible++;
    if (!cursorEnabled)
        return;
    if (visible == 1)
    {
        Field();
        if (img.Native())
            ShowCursor(1);
        else
        {
            Field();
            if (img.Active())
            {
                GetCursorPos(&pos);
                while (busy || animating)
                    Sleep(1);
                if (mouseScreen->Lock())
                {
                    a = p->Bounds();
                    b = p->Limit();
                    p->Reset();
                    p->Clip(p->Limit());
                    img.Capture(p, img.saved, pos.x, pos.y);
                    img.Draw(p, pos.x, pos.y);
                    p->Restore(b);
                    p->Clip(a);
                }
                mouseScreen->Unlock();
            }
        }
    }
    show = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ceee7
#define CURSOR_EXTENT(v)                                                                                               \
    ((v) - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - \
     0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
    TableRect *Init(int, int, int, int, int);
    void Size(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 > vt)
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
struct TablePort
{
    int pad[2], w, h, more[4];
    TableRect box, clip;
    void Blit(int, int, TablePort *, TableRect);
    TableRect Bounds()
    {
        return box;
    }
    TableRect Limit()
    {
        return clip;
    }
    void Reset()
    {
        TableRect a;
        clip = *a.Init(0, 0, w - 1, h - 1, 1);
        box = clip;
        return;
    }
    TableRect Restore(TableRect e)
    {
        TableRect a = clip;
        TableRect b, c, d;
        clip =
            *e.Intersect(&c, *b.Init(0, 0, CURSOR_EXTENT(w) - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 1, h - 1, 1));
        box = *box.Intersect(&d, clip);
        return a;
    }
    TableRect Clip(TableRect e)
    {
        TableRect a = box;
        TableRect *b;
        TableRect c;
        TableRect *d;
        if (1)
            b = e.Intersect(&c, clip);
        else
            b = &e;
        d = b;
        box = *d;
        return a;
    }
};
struct MouseImage
{
    int type, pad, count, spare, dx, dy, w, h, period, pixels, mode;
    char gap[0x108];
    int timer, frame;
    TablePort *saved;
    int more[2], valid;
    void Draw(TablePort *, int, int);
    int Advance()
    {
        int a;
        if (mode || frame)
        {
            timer--;
            if (timer <= 0)
            {
                timer = period;
                a = frame;
                a++;
                if (count <= a)
                {
                    if (!mode)
                        a = 0;
                    else if (mode == 1)
                        a = 0;
                    else if (mode == 2)
                        a = 0 - count + 2;
                }
                frame = a;
                Field();
                return 1;
            }
        }
        return 0;
    }
    int Active()
    {
        return type == 130 ? 1 : 0;
    }
    void Erase(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Init(0, 0, CURSOR_EXTENT(w) - 1, h - 1, 1);
            p->Blit(x - dx, y - dy, q, a);
        }
        return;
    }
    void Capture(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Init(CURSOR_EXTENT(x) - dx, y - dy, x - dx + w - 1, y - dy + h - 1, 1);
            q->Blit(0, 0, p, a);
            valid = 1;
            return;
        }
        valid = 0;
        return;
    }
};
struct MouseScreen
{
    int Lock();
    void Unlock();
};
extern "C"
{
    extern MouseScreen *mouseScreen;
    __declspec(dllimport) int __stdcall GetCursorPos(void *);
}
struct MouseView
{
    int pad[3], hide, show, busy, animating, setting;
    TablePort *p;
    int more[4], visible;
    MouseImage img;
    struct Pos
    {
        int x, y;
    } pos;
    void Animate();
};
void MouseView::Animate()
{
    TableRect a, b;
    a.l = a.t = a.r = a.b = 0;
    Field();
    b.l = b.t = b.r = b.b = 0;
    Field();
    animating = 1;
    if (setting)
    {
        animating = 0;
        return;
    }
    if (show)
    {
        animating = 0;
        return;
    }
    if (hide)
    {
        animating = 0;
        return;
    }
    if (busy)
    {
        animating = 0;
        return;
    }
    Field();
    if (img.Active() && visible > 0 && img.Advance())
    {
        if (mouseScreen->Lock())
        {
            a = p->Bounds();
            b = p->Limit();
            p->Reset();
            p->Clip(p->Limit());
            if (img.valid)
                img.Erase(p, img.saved, pos.x, pos.y);
            GetCursorPos(&pos);
            img.Capture(p, img.saved, pos.x, pos.y);
            img.Draw(p, pos.x, pos.y);
            p->Restore(b);
            p->Clip(a);
        }
        mouseScreen->Unlock();
    }
    animating = 0;
    return;
}
#undef CURSOR_EXTENT

#endif
