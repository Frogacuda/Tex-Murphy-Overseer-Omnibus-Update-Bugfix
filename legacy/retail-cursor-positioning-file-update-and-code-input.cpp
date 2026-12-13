#pragma pack(1)
#if RETAIL_ROUTINE == 0x4cc6b3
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
        clip = *e.Intersect(&c, *b.Init(0, 0,
                                        w - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                                            0 - 0 - 0 - 0 - 1,
                                        h - 1, 1));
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
    int type, pad[3], dx, dy, w, h, unused, pixels;
    char gap[0x114];
    TablePort *saved;
    int more[2], valid;
    void Draw(TablePort *, int, int);
    int Active()
    {
        return type == 130 ? 1 : 0;
    }
    void Erase(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Init(0, 0, w - 1, h - 1, 1);
            p->Blit(x - dx, y - dy, q, a);
        }
        return;
    }
    void Capture(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Size(x - dx, y - dy, x - dx + w - 1, y - dy + h - 1);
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
    __declspec(dllimport) int __stdcall SetCursorPos(int, int);
}
struct MouseView
{
    int pad[5], busy, space[2];
    TablePort *p;
    int more[4], visible;
    MouseImage img;
    int x, y;
    void Position(int, int);
};
void MouseView::Position(int u, int v)
{
    TableRect a, b;
    a.l = a.t = a.r = a.b = 0;
    Field();
    b.l = b.t = b.r = b.b = 0;
    Field();
    SetCursorPos(u, v);
    Field();
    if (img.Active() && visible > 0)
    {
        if (mouseScreen->Lock())
        {
            a = p->Bounds();
            b = p->Limit();
            p->Reset();
            p->Clip(p->Limit());
            if (img.valid)
                img.Erase(p, img.saved, x, y);
            x = u;
            y = v;
            img.Capture(p, img.saved, u, v);
            img.Draw(p, u, v);
            p->Restore(b);
            p->Clip(a);
        }
        mouseScreen->Unlock();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4ccea6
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
        clip = *e.Intersect(&c, *b.Init(0, 0, w - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 1, h - 1, 1));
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
    int type, pad[3], dx, dy, w, h, unused, pixels;
    char gap[0x114];
    TablePort *saved;
    int more[2], valid;
    void Draw(TablePort *, int, int);
    int Active()
    {
        return type == 130 ? 1 : 0;
    }
    void Erase(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Init(0, 0, w - 1, h - 1, 1);
            p->Blit(x - dx, y - dy, q, a);
        }
        return;
    }
    void Capture(TablePort *p, TablePort *q, int x, int y)
    {
        TableRect a;
        if (pixels)
        {
            a.Size(x - dx, y - dy, x - dx + w - 1, y - dy + h - 1);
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
    __declspec(dllimport) int __stdcall SetCursorPos(int, int);
}
struct MouseView
{
    int pad[5], busy, space[2];
    TablePort *p;
    int more[4], visible;
    MouseImage img;
    int x, y;
    void MoveCursor(int, int);
};
void MouseView::MoveCursor(int u, int v)
{
    TableRect a, b;
    a.l = a.t = a.r = a.b = 0;
    Field();
    b.l = b.t = b.r = b.b = 0;
    Field();
    busy = 1;
    Field();
    if (img.Active() && (x != u || y != v))
    {
        if (visible > 0)
        {
            if (mouseScreen->Lock())
            {
                a = p->Bounds();
                b = p->Limit();
                p->Reset();
                p->Clip(p->Limit());
                if (img.valid)
                    img.Erase(p, img.saved, x, y);
                img.Capture(p, img.saved, u, v);
                img.Draw(p, u, v);
                p->Restore(b);
                p->Clip(a);
            }
            mouseScreen->Unlock();
        }
        x = u;
        y = v;
    }
    busy = 0;
    return;
}
#endif

#if RETAIL_ROUTINE == 0x48a250
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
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
struct TableFont
{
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
    virtual TableInk RGB(int, int, int);
    virtual TableInk Color(TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
    void SetFont(TableFont *f)
    {
        font = f;
        return;
    }
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(TableRect);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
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
struct PatchFile
{
    char *name;
    int pad[2], mask;
};
struct PatchStatus
{
    int pad[5], size, atime, time, ctime;
};
struct PatchScreen
{
    TablePort *Lock(int);
    void Unlock();
};
struct PatchFiles
{
    void Close(int);
};
extern "C"
{
    extern char *patchDir, *patchWarning, *patchSummary, *patchProgress, patchExe[], patchCheck[], patchLocal[];
    extern int patchHandle;
    extern PatchFile patchList[];
    extern PatchScreen *patchScreen;
    extern PatchFiles *patchFiles;
    extern TableFont *patchFont;
    char *strcpy(char *, const char *);
    unsigned strlen(const char *);
    int sprintf(char *, const char *, ...);
    int _stat(char *, PatchStatus *);
    int _access(char *, int);
    int _chmod(char *, int);
    void patchClear(TablePort *);
    void patchReopen();
    void patchPause(int, int);
    __declspec(dllimport) int __stdcall CopyFileA(char *, char *, int);
    __declspec(dllimport) int __stdcall GetTickCount();
    void patchCopy(int flags)
    {
        PatchFile *a;
        int b;
        char c[80], d[40];
        TablePort *e;
        int f;
        char g;
        PatchStatus h;
        int i, j, k, l;
        PatchStatus m;
        e = 0;
        strcpy(d, patchDir);
        l = strlen(d);
        b = 0;
        strcpy(d + l, patchExe);
        if (_access(d, 0) == -1)
            return;
        patchFiles->Close(patchHandle);
        patchHandle = 0;
        a = patchList;
        k = 17;
        for (i = 0; k > i; i++, a++)
        {
            if (flags & a->mask)
                continue;
            strcpy(d + l, a->name);
            if (_stat(d, &m))
                continue;
            g = 0;
            if (_stat(a->name, &h))
                g = 1;
            else if (h.size != m.size || h.time != m.time)
                g = 1;
            if (g)
            {
                if (!e)
                {
                    e = patchScreen->Lock(0);
                    e->SetFont(patchFont);
                }
                patchClear(e);
                e->Blend();
                e->RGB(255, 255, 255);
                sprintf(c, patchProgress, a->name);
                e->Move(0, 0);
                e->Print(c, 0);
                f = GetTickCount();
                _chmod(a->name, 384);
                if (CopyFileA(d, a->name, 0))
                    b++;
                _chmod(a->name, 384);
                j = GetTickCount() - f;
                if (j < 500)
                    patchPause(500 - j, 0);
                f = GetTickCount();
            }
        }
        patchReopen();
        if (b)
        {
            patchClear(e);
            sprintf(c, patchSummary, b);
            e->RGB(255, 255, 255);
            e->Blend();
            e->Move(0, 0);
            e->Print(c, 0);
            patchPause(1500, 0);
            patchClear(e);
        }
        if (!(flags & 1))
        {
            strcpy(d + l, patchCheck);
            if (!_stat(d, &m) && !_stat(patchLocal, &h) && (h.size != m.size || h.time != m.time))
            {
                if (!e)
                {
                    e = patchScreen->Lock(0);
                    e->SetFont(patchFont);
                }
                patchClear(e);
                e->Blend();
                e->RGB(255, 0, 0);
                e->Move(0, 0);
                e->Print(patchWarning, 0);
                patchPause(3000, 0);
                patchClear(e);
            }
        }
        if (e)
        {
            e->Blend();
            patchScreen->Unlock();
        }
        return;
    }
}
#endif

#if RETAIL_ROUTINE == 0x453527
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect *Intersect(TableRect *, TableRect);
    void Set(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vl < vr)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vt < vb)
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
struct TablePoint
{
    int x, y;
};
struct TableRGB
{
    char r, h, b;
};
struct TableColors
{
    TableRGB normal, rest[15];
};
struct TableInk
{
    int value;
};
struct CodeFont
{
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
    virtual TableInk *RGB(TableInk *, int, int, int);
    virtual TableInk Color(TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more;
    CodeFont *font;
    int gap2[27], color;
    void Ink(int i)
    {
        color = i;
        return;
    }
    void Opaque()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 0;
        Mode(kind, -1);
        return;
    }
    void SetFont(CodeFont *f)
    {
        font = f;
        return;
    }
    void Mode(int, int);
    void Blend()
    {
        int old = blend - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 -
                  0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0;
        blend = 1;
        Mode(kind, -1);
        return;
    }
    void Fill(int, int, int, int);
    void Text(int, int, char *);
    void Print(char *, int);
    void Solid()
    {
        int old = mode;
        mode = 1;
        return;
    }
    TablePoint Move(int u, int v)
    {
        TablePoint a;
        int b = y, c = x;
        a.x = c;
        a.y = b;
        Field();
        x = u;
        y = v;
        return a;
    }
    TableRect Bounds()
    {
        return box;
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
struct PatchFile
{
    char *name;
    int pad[2], mask;
};
struct PatchStatus
{
    int pad[5], size, atime, time, ctime;
};
struct PatchScreen
{
    TablePort *Lock(int);
    void Unlock();
    void Flush(int, int);
};
struct CodeMessages
{
    void Get(int, char *, int);
};
extern "C"
{
    extern char codeSolved;
    extern CodeMessages *codeMessages;
    extern PatchScreen *patchScreen;
    int _stricmp(char *, char *);
    void patchPause(int, int);
    void *memset(void *, int, unsigned);
}
struct CodeKeys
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
    virtual void Cursor(int);
    int pad[4], x, y;
    char space[0x196 - 28];
    CodeFont *font;
    char more[0xc83 - 0x19a];
    int kind;
    char unused[24], active;
    int left, top, start, bottom, cursor, pos, width;
    char password[20], entry[20], gap[5];
    int step;
    void Help(int);
    void Paint(TablePort *);
    void Advance(int);
    void Special();
    void Close(int);
    void Restart();
    void Key(int);
    void Origin(TablePoint &p)
    {
        int b = y, c = x;
        p.x = c;
        p.y = b;
        return;
    }
    void Area(TableRect &r, TablePoint &p, TableRect &src)
    {
        struct
        {
            TablePoint pt;
            int x, y, r, b;
        } s;
        s.pt = p;
        s.b = s.pt.y + src.b;
        s.r = (src.r - 0 - 0 - 0 - 0 - 0 - 0 - 0) + s.pt.x;
        s.y = src.t + s.pt.y;
        s.x = src.l + s.pt.x;
        r.Set(s.x, s.y, s.r, s.b);
        return;
    }
};
void CodeKeys::Key(int key)
{
    TablePort *a;
    int b, c;
    TablePoint d;
    TableRect e;
    char f[80];
    TableInk g;
    TableRect h;
    TableInk i, j;
    Field();
    Field();
    Field();
    Field();
    Origin(d);
    if (key == 112 || key == 115)
        Help(key);
    if (!(active & 1))
        return;
    switch (key)
    {
    case 8:
    case 46:
        if (pos)
        {
            if (cursor)
                (Cursor(0));
            Field();
            c = (start - 0 - 0 - 0 - 0) + width + 4;
            if (!entry[pos])
            {
                pos--;
                entry[pos] = 0;
            }
            else
                entry[pos] = 0;
            width = font->Width(entry);
            Field();
            b = (start - 0 - 0 - 0 - 0) + width + 5;
            Field();
            Field();
            e.Set(b, top, c, bottom);
            a = patchScreen->Lock(0);
            a->Solid();
            a->Opaque();
            a->RGB(&g, 0, 0, 0);
            Area(h, d, e);
            a->Fill(h.l, h.t, h.r, h.b);
            a->Blend();
            patchScreen->Unlock();
        }
        break;
    case 13:
        if (!_stricmp(entry, password))
        {
            codeSolved = 1;
            Field();
            active = 0;
            patchScreen->Flush(0, 0);
            switch (kind)
            {
            case 0:
            case 2:
            case 3:
            case 6:
                Advance(1);
                break;
            case 1:
                Advance(1);
                step = 10;
                break;
            case 4:
                a = patchScreen->Lock(0);
                Paint(a);
                patchScreen->Unlock();
                Special();
                break;
            default:
                codeSolved = 1;
                Field();
                Close(0);
                break;
            }
        }
        else
        {
            if (cursor)
                Cursor(0);
            active = 1;
            codeMessages->Get(71, f, 80);
            a = patchScreen->Lock(0);
            a->Ink(a->RGB(&i, 252, 0, 252)->value);
            a->Blend();
            a->SetFont(font);
            a->RGB(&j, 208, 208, 208);
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            a->Text((x - 0 - 0 - 0 - 0) + left, y + bottom + 3, f);
            patchPause(2000, 2);
            Paint(a);
            patchScreen->Unlock();
            memset(entry, 0, 20);
            pos = 0;
            width = 0;
            Restart();
        }
        break;
    }
    return;
}
#endif
