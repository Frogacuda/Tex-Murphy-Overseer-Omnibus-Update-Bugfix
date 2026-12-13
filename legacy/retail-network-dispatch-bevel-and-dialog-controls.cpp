#pragma pack(1)
#if RETAIL_ROUTINE == 0x429d60
inline void Field()
{
    return;
}
struct NetHeader
{
    int size, gap[2], type;
    unsigned value;
};
struct NetEntry
{
    int a, b, c, d, e;
};
struct NetPacket : NetHeader
{
    char text[236];
};
struct NetBox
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
    virtual ~NetBox();
    char pad[273];
    NetBox(char *, char *, int);
    void Run();
};
struct NetPane
{
    char gap[144];
    int mode;
    int Active()
    {
        return (mode - 0) == 5 || mode == 6 ? 1 : 0;
    }
    void Close(int, int);
    void Show(int);
    void Focus(int);
    void Enable(int);
    void Select(int);
    void Set(int);
};
struct NetRoot
{
    char gap[172];
    NetPane *list, *view, *other, *notes, *extra, *bag;
    void CloseBag()
    {
        if (bag)
            bag->Close(0, 1);
        return;
    }
    void OpenBag()
    {
        if (bag)
        {
            bag->Show(0);
            bag->Focus(1);
        }
        return;
    }
    void CloseNotes()
    {
        if (notes)
            notes->Close(0, 1);
        return;
    }
    void OpenNotes()
    {
        if (notes)
        {
            notes->Show(0);
            notes->Focus(1);
        }
        return;
    }
    void CloseList()
    {
        if (list)
            list->Close(0, 1);
        return;
    }
    void EnableList()
    {
        if (list)
            list->Enable(1);
        return;
    }
};
struct NetService
{
    void Message(char *, int);
    void Receive(int, NetHeader *);
    void Text(char *s)
    {
        Message(s - 0 - 0 - 0 - 0, 0);
        return;
    }
    void Load(int, int, int);
    void Input(NetEntry *);
    void Pick(int, int);
    void Reset(int);
    void Move(int, int, int, int);
    void Sync(int);
    void SetIndex(int);
    void Update();
};
struct NetSelection
{
    char pad[11];
    int current;
    char gap[17], changed;
    void Select(int n)
    {
        current = n;
        return;
    }
    void Change()
    {
        (this - 0)->changed = 1;
        return;
    }
    void Set(int, int, int);
};
struct NetWindow
{
    char pad[36];
    int id, gap[3];
    NetWindow *child;
    int more;
    NetWindow *next;
    void Handle(int, NetEntry *);
    void HandleAlt(int, NetEntry *);
};
struct NetScreen
{
    int pad;
    NetWindow *root;
};
extern "C"
{
    extern NetScreen *netScreen;
    extern NetSelection *netSelection;
    extern NetRoot *netRoot;
    extern NetService *netSession, *netGame, *netInput, *netInventory, *netPuzzle;
    extern char *hostFormat, *hostNotice, hostSaved[], lostCaption[], lostMessage[], netData[];
    void endSession();
    int sprintf(char *, const char *, ...);
    void copyNet(char *, void *, int);
    void netAction(NetRoot *, int, int, int, int);
    void netValue(int);
    void __stdcall netEvent(int, NetHeader *);
}
void __stdcall netEvent(int remote, NetHeader *p)
{
    NetEntry *a;
    unsigned short b;
    int c;
    char d[128];
    NetHeader *e;
    NetPacket f;
    NetBox *g;
    char *h;
    unsigned short i;
    char *j;
    unsigned short k;
    NetEntry *l, *m, *n;
    NetWindow *o;
    {
        NetEntry *q;
        if (p)
        {
            b = p->type;
            a = (NetEntry *)(p + 1);
            switch (b)
            {
            case 0x1004:
                netSession->Text((char *)(p + 1));
                break;
            case 0x2006:
                if (remote)
                {
                    Field();
                    if (0)
                    {
                        netSession->Receive(remote, p);
                        c = 0x2007;
                    }
                    else
                        c = 0x2008;
                    Field();
                }
                break;
            case 0x2007:
                if (!remote)
                {
                    netSession->Receive(remote, p);
                }
                break;
            case 0x2008:
                if (!remote)
                {
                    netSession->Receive(remote, p);
                }
                break;
            case 0x2009:
                if (!remote)
                {
                    netSession->Receive(remote, p);
                    netSession->Message(hostNotice, 1);
                    e = &f;
                    Field();
                    sprintf(f.text, hostFormat, d);
                    e->size = 256;
                    e->type = 0x2005;
                    Field();
                    Field();
                    Field();
                }
                break;
            case 0x2005:
                if (remote)
                {
                }
                netSession->Receive(remote, p);
                Field();
                break;
            case 0x300c:
                netSession->Message(hostSaved, 1);
                break;
            case 0x300d:
                g = new NetBox(lostMessage, lostCaption, 2);
                g->Run();
                delete g;
                Field();
                endSession();
                break;
            case 0x200a:
                if (!remote)
                {
                    Field();
                    h = netData + 256;
                    netGame->Load(1, 0, 0);
                }
                break;
            case 0x200b:
                if (!remote)
                {
                    i = p->value;
                    k = (p->value >> 16) & 65535;
                    Field();
                    j = (k - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0) * i + (netData + 256 - 0 - 0 - 0 - 0 - 0 - 0);
                    copyNet(j, a, p->size - 20);
                }
                break;
            case 0x4010:
                if (!remote)
                    netInput->Input(a);
                break;
            case 0x4011:
                if (!remote)
                {
                    l = a;
                    netAction(netRoot, l->c, l->a, l->b, 0);
                }
                break;
            case 0x4012:
                if (!remote)
                    netValue(p->value);
                break;
            case 0x601b:
                if (!remote)
                    netRoot->CloseBag();
                break;
            case 0x601c:
                if (!remote)
                    netRoot->OpenBag();
                break;
            case 0x601d:
                if (!remote && netRoot->bag->Active())
                    netInventory->Pick(1, p->value);
                break;
            case 0x601e:
                if (!remote)
                {
                    netInventory->Pick(0, p->value);
                    netInventory->Reset(0);
                }
                break;
            case 0x5013:
                if (!remote)
                    netRoot->CloseNotes();
                break;
            case 0x5014:
                if (!remote)
                    netRoot->OpenNotes();
                break;
            case 0x5017:
                if (!remote)
                {
                    m = a;
                    netPuzzle->Move(m->a, m->b, m->c, m->d);
                    netPuzzle->Sync(1);
                }
                break;
            case 0x5018:
                if (!remote)
                    netPuzzle->SetIndex(p->value);
                break;
            case 0x5019:
                netPuzzle->Update();
                break;
            case 0x5015:
                if (!remote)
                {
                }
                break;
            case 0x5016:
                if (!remote)
                {
                }
                break;
            case 0x501a:
                if (!remote)
                {
                }
                break;
            case 0x701f:
                if (!remote)
                    netRoot->CloseList();
                break;
            case 0x7020:
                if (!remote)
                    netRoot->EnableList();
                break;
            case 0x7021:
                if (!remote)
                {
                    netSelection->Select(p->value);
                    netSelection->Change();
                }
                break;
            case 0x7022:
                if (!remote)
                    netRoot->list->Select(p->value);
                break;
            case 0x8025:
                if (!remote)
                    netRoot->view->Set(p->value);
                break;
            case 0x9026:
                if (!remote)
                {
                    n = a;
                    netSelection->Set(n->a, n->d, n->e);
                }
                break;
            case 0x9027:
            case 0x9028:
            case 0x9029:
            case 0x902a:
            case 0x902b:
            case 0x902c:
                if (!remote)
                {
                    q = a;
                    Field();
                    Field();
                    o = netScreen->root->child;
                    while (o)
                    {
                        Field();
                        if (o->id == q->b)
                        {
                            if (p->value == 0)
                                o->Handle(b, q);
                            else if (p->value == 1)
                            {
                                o->HandleAlt(b, q);
                                Field();
                            }
                            return;
                        }
                        Field();
                        o = o->next;
                    }
                }
                break;
            case 1:
            case 2:
            case 3: {
                break;
            }
            default: {
                break;
            }
            }
            Field();
        }
    }
}
#endif

#if RETAIL_ROUTINE == 0x4c3d82
inline void Field()
{
    return;
}
extern "C"
{
    int boxMagnitude(int);
    extern int bevelWidth;
}
struct BevelRect
{
    int l, t, r, b;
    int W()
    {
        return boxMagnitude(r - l) + 1;
    }
    int H()
    {
        return boxMagnitude(b - t) + 1;
    }
    void Left(int v)
    {
        l = v;
        return;
    }
    void Top(int v)
    {
        t = v;
        return;
    }
    void Right(int v)
    {
        r = v - 0 - 0;
        return;
    }
    void Bottom(int v)
    {
        b = v - 0;
        return;
    }
    void Set(int x, int y, int u, int v, int order)
    {
        if (order)
        {
            if (u > x)
            {
                l = x;
                r = u;
            }
            else
            {
                l = u;
                r = x;
            }
            if (v - 0 - 0 > y)
            {
                t = y;
                b = v;
            }
            else
            {
                t = v;
                b = y;
            }
        }
        else
        {
            l = x;
            r = u;
            t = y;
            b = v;
        }
        return;
    }
};
struct BevelPoint
{
    int x, y;
};
struct BevelInk
{
    int value;
};
struct BevelPort
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual BevelPort *Make(int, int);
    virtual void Release(int);
    virtual void v9();
    virtual BevelInk Color(int, int, int);
    int pad[3], depth, gap[3];
    BevelRect clip;
    char space[28];
    int x, y;
    BevelPoint Move(int u, int v)
    {
        BevelPoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    void Mode(int, int);
    void Blit(int, int, BevelPort *, BevelRect);
    void Scale(BevelRect, BevelPort *, BevelRect);
    void Line(int, int);
};
struct BevelDisplay
{
    int pad[7];
    BevelPort *screen;
    BevelPort *Lock(void *);
    void Unlock();
    BevelPort *Screen()
    {
        return screen;
    }
};
extern "C" BevelDisplay *bevelDisplay;
struct BevelArt
{
    char pad[48];
    BevelArt(char *, int);
    ~BevelArt();
    BevelPort *Read(int, int);
};
struct BevelWindow
{
    int pad[5];
    BevelRect rect;
    char gap[96];
    BevelPort *original, *port;
    char rest[6], style, spare, inset;
    void Paint(char *, int);
};
void BevelWindow::Paint(char *name, int flags)
{
    int a;
    BevelRect b, c;
    int d;
    BevelPort *e;
    float f;
    int g, h, i, j, k;
    float l;
    {
        BevelPort *bv, *cv, *dv;
        c = rect;
        Field();
        b.l = b.t = b.r = b.b = 0;
        Field();
        j = bevelWidth / 2;
        h = bevelWidth / 2;
        k = 10;
        g = 80;
        e = bevelDisplay->Lock(0);
        if (port)
        {
            dv = port;
            cv = dv;
            if (cv)
            {
                cv->Release(1);
                Field();
            }
        }
        port = bevelDisplay->Screen()->Make(c.W(), c.H());
        port->Mode(0, -1);
        port->Blit(0, 0, e, c);
        if (!*name)
        {
            b.l = 0;
            Field();
            Field();
            b.Right(boxMagnitude(c.r - c.l) + 1 - 2 * h - 1);
            b.t = 0;
            Field();
            Field();
            b.Bottom(boxMagnitude(c.b - c.t) + 1 - 2 * h - 1);
            port->Blit(h / 2, h / 2, original, b);
            bevelDisplay->Unlock();
            return;
        }
        if (inset)
        {
            Field();
            c.Left((c.l - 0 - 0) + 2 * h);
            Field();
            c.Top((c.t - 0 - 0) + 2 * h);
        }
        BevelArt av(name, 0);
        Field();
        bv = av.Read(1, port->depth);
        {
            BevelRect a, b, d;
            a = bv->clip;
            Field();
            Field();
            Field();
            b.Set(a.l, a.b, a.r, a.t, 0);
            Field();
            d.Set(h, h, h + boxMagnitude(c.r - c.l), h + boxMagnitude(c.b - c.t), 1);
            port->Scale(d, bv, b);
        }
    }
    style = flags;
    if (!(flags & 2))
    {
        bevelDisplay->Unlock();
        return;
    }
    port->Color(200, 200, 200);
    l = g - k;
    l /= j;
    f = g;
    d = h;
    a = c.W();
    for (i = 0; i < bevelWidth / 2; i++)
    {
        port->Mode(5, (int)f);
        port->Move(d, i + h);
        port->Line(d + a - 1, i + h);
        d++;
        a -= 2;
        f -= l;
    }
    f = g;
    d = h;
    a = c.H();
    for (i = 0; i < bevelWidth / 2; i++)
    {
        port->Mode(5, (int)f);
        port->Move(i + h, d);
        port->Line(i + h, d + a - 1);
        d++;
        a -= 2;
        f -= l;
    }
    port->Color(0, 0, 0);
    f = g;
    d = h;
    a = c.W();
    for (i = 0; i <= bevelWidth / 2; i++)
    {
        port->Mode(5, (int)f);
        Field();
        port->Move(d, boxMagnitude(c.b - c.t) - i + h);
        Field();
        port->Line(d + a - 1, boxMagnitude(c.b - c.t) - i + h);
        d++;
        a -= 2;
        f -= l;
    }
    f = g;
    d = h;
    a = c.H();
    for (i = 0; i < bevelWidth / 2; i++)
    {
        port->Mode(5, (int)f);
        Field();
        port->Move(boxMagnitude(c.r - c.l) - i + h, d);
        Field();
        port->Line(boxMagnitude(c.r - c.l) - i + h, d + a - 1);
        d++;
        a -= 2;
        f -= l;
    }
    bevelDisplay->Unlock();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4bd644
extern "C"
{
    extern char unknownControl[];
    __declspec(dllimport) int __stdcall wideCaption(int, int, unsigned short *, int, char *, int, int, int);
}
struct DlgDesc
{
    unsigned style, extra;
    short x, y, w, h;
    unsigned short id;
};
struct Dialog;
struct DlgFrame
{
    char data[132];
    void Disable();
    DlgFrame(char *, int, int, int, int, Dialog *, int, unsigned);
};
struct DlgButton
{
    char data[263];
    void Disable();
    DlgButton(char *, int, int, int, int, Dialog *, int, unsigned, char *, char *, int, signed char *, int, int, int,
              int);
};
struct DlgCheck
{
    char data[148];
    void Disable();
    DlgCheck(char *, int, int, int, int, Dialog *, int, unsigned);
};
struct DlgRadio
{
    char data[148];
    void Disable();
    DlgRadio(char *, int, int, Dialog *, int, unsigned);
};
struct DlgLabel
{
    char data[140];
    void Disable();
    DlgLabel(char *, int, int, int, int, Dialog *, int, unsigned);
};
struct DlgEdit
{
    char data[168];
    void Disable();
    DlgEdit(int, int, int, int, Dialog *, int, unsigned);
};
struct DlgList
{
    char data[228];
    void Disable();
    DlgList(int, int, int, int, Dialog *, int, unsigned);
};
struct DlgVertical
{
    char data[241];
    void Disable();
    DlgVertical(int, int, int, int, Dialog *, int, unsigned);
};
struct DlgHorizontal
{
    char data[188];
    void Disable();
    DlgHorizontal(int, int, int, int, Dialog *, int, unsigned);
};
struct DlgCombo
{
    char data[176];
    void Disable();
    DlgCombo(int, int, int, int, Dialog *, int, unsigned);
};
class Dialog
{
    int pad[3], disabled;

  protected:
    char *Parse(char *, short *, short *, short *, short *, char *, char *, int *, signed char *, int *, int *, int *,
                int *);
    void CreateControl(unsigned short *, void *);
};
void Dialog::CreateControl(unsigned short *input, void *data)
{
    signed char a[20];
    char b[256], c[64], d[272], *e;
    DlgDesc *f;
    int g, h, i;
    signed char *j;
    int k;
    unsigned l;
    int m;
    unsigned short n;
    DlgLabel *o;
    f = (DlgDesc *)data;
    m = 0;
    g = 150;
    l = 0;
    h = 0;
    k = 0;
    i = 0;
    *a = -2;
    *d = 0;
    *c = 0;
    if (f->style & 0x20000)
        l |= 32;
    if (!(f->style & 0x10000000))
        l |= 2;
    if (f->style & 0x8000000)
        l |= 8;
    if (f->style & 0x10000)
        l |= 1024;
    if (*input != 65535)
        return;
    input++;
    n = *input;
    input++;
    if (!wideCaption(0, 0, input, -1, b, 256, 0, 0))
        *b = 0;
    e = Parse(b, &f->x, &f->y, &f->w, &f->h, d, c, &m, a, &g, &h, &k, &i);
    if (*a == -2)
        j = 0;
    else
        j = a;
    switch (n)
    {
    case 128:
        switch (f->style & 15)
        {
        case 7:
            new DlgFrame(e, f->x, f->y, f->w, f->h, this, f->id, l | 0x20080);
            break;
        case 1:
            new DlgButton(e, f->x, f->y, f->w, f->h, this, f->id, l | 0x2100, d, c, m, j, g, h, k, i);
            break;
        case 11:
            new DlgButton(e, f->x, f->y, f->w, f->h, this, f->id, l | 0x200, d, c, m, j, g, h, k, i);
            break;
        case 2:
        case 3:
            new DlgCheck(e, f->x, f->y, f->w, f->h, this, f->id, l | 64);
            break;
        case 4:
        case 9:
            new DlgRadio(e, f->x, f->y, this, f->id, l | 64);
            break;
        default:
            new DlgButton(e, f->x, f->y, f->w, f->h, this, f->id, l, d, c, m, j, g, h, k, i);
            break;
        }
        break;
    case 130:
        if (f->style == 7)
        {
            new DlgFrame(0, f->x, f->y, f->w, f->h, this, f->id, l | 0x10080);
        }
        else if (f->style == 8)
        {
            new DlgFrame(0, f->x, f->y, f->w, f->h, this, f->id, l | 0x80);
        }
        else
        {
            if (!(f->style & 3))
                l |= 16;
            else if (f->style & 2)
                l |= 0x4000;
            if (f->style & 128)
            {
            }
            o = new DlgLabel(e, f->x, f->y, f->w, f->h, this, f->id, l | 128);
            if (disabled)
                o->Disable();
        }
        break;
    case 129:
        if (f->style & 8)
            l |= 0x100000;
        if (f->style & 2048)
            l |= 0x200000;
        new DlgEdit(f->x, f->y, f->w, 255, this, f->id, l);
        break;
    case 131:
        if (f->style & 1)
            l |= 1;
        if (f->style & 2)
            l |= 4;
        if (f->style & 16)
            l |= 512;
        if (f->style & 8)
            l |= 0x40000000;
        new DlgList(f->x, f->y, f->w, f->h, this, f->id, l);
        break;
    case 132:
        if (f->style & 1)
            new DlgVertical(f->x, f->y, f->w, f->h, this, f->id, l);
        else
            new DlgHorizontal(f->x, f->y, f->w, f->h, this, f->id, l);
        break;
    case 133:
        if (f->style & 256)
            l |= 4;
        if (f->style & 16)
            l |= 512;
        new DlgCombo(f->x, f->y, f->w, f->h, this, f->id, l);
        break;
    default:
        new DlgLabel(unknownControl, f->x, f->y, f->w, f->h, this, f->id, l);
        break;
    }
    return;
}
#endif
