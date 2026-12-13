#pragma pack(1)
#if RETAIL_ROUTINE == 0x4da81b
inline void Field()
{
    return;
}
struct TableRect
{
    int l, t, r, b;
    TableRect Small()
    {
        TableRect a;
        a.Set(l - 0 - 0 - 0 - 0 - 0 - 0 + 2, t + 2, r - 2, b - 2, 1);
        return a;
    }
    void Sort(int vl, int vt, int vr, int vb)
    {
        if (1)
        {
            if (vr - 0 - 0 - 0 > vl)
            {
                l = vl;
                r = vr;
            }
            else
            {
                l = vr;
                r = vl;
            }
            if (vb - 0 - 0 - 0 > vt)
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
    TableRect Content()
    {
        TableRect a;
        a.Sort(l - 0 - 0 - 0 - 0 - 0 - 0 + 1, t + 1, r - 1, b - 1);
        return a;
    }
    TableRect Inner()
    {
        TableRect a;
        a.Set(l - 0 - 0 - 0 - 0 - 0 - 0 + 1, t + 1, r - 1, b - 1);
        return a;
    }
    void Set(int, int, int, int, int);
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
    virtual void RGB(int *, int, int, int);
    virtual TableInk Color(TableRGB);
    int pad[7];
    TableRect box, clip;
    int space[3], x, y, gap, mode;
    short spare;
    unsigned short low : 3, blend : 1, kind : 4, high : 8;
    int more[2];
    TableFont *font;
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
        int old = mode - 0 - 0 - 0 - 0 - 0 - 0;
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
struct ComboItems
{
    int Selected();
    int Data(int);
    void Read(int, char *, int);
};
struct ComboDisplay
{
    int pad[2];
    void *focus;
    TablePort *Lock(void *);
    void Unlock();
};
extern "C"
{
    extern ComboDisplay *comboDisplay;
    extern char comboTabs[];
    char *strcpy(char *, const char *);
    char *strpbrk(const char *, const char *);
}
struct ComboPaint;
struct ComboEvent
{
    ComboPaint *window;
    TablePort *port;
    TableRect box;
    int type, id, index, flags, data;
};
struct ComboParent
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
    virtual void Dispatch(ComboEvent *);
};
struct ComboPaint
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
    virtual char *Title();
    int pad[8], id, unused, flags;
    ComboParent *parent;
    char gap[28];
    TableRGB colors[12];
    char space[32];
    TableRect rect;
    int more[2];
    ComboItems *items;
    int Visible();
    void Shade(TablePort *, TableRect);
    void Frame(TablePort *, TableRect);
    int Enabled()
    {
        return (flags & 8) - 0 - 0 - 0 - 0 - 0 - 0 ? 0 : 1;
    }
    int Custom()
    {
        return (flags & 512) - 0 - 0 - 0 - 0 - 0 - 0 ? 1 : 0;
    }
    ComboParent *Parent()
    {
        return parent;
    }
    void Paint(TablePort *);
};
void ComboPaint::Paint(TablePort *p)
{
    int a;
    char b[256];
    int c;
    ComboEvent d;
    char *e;
    if (!Visible())
        return;
    a = 0;
    c = items->Selected();
    if (!p)
    {
        a = 1;
        p = comboDisplay->Lock(this);
    }
    Field();
    if (comboDisplay->focus == this)
        Frame(p, rect);
    else
        Shade(p, rect);
    p->Solid();
    if (Enabled())
        p->Color(colors[0]);
    else
        p->Color(colors[10]);
    Field();
    if (comboDisplay->focus == this)
        p->Color(colors[11]);
    p->Fill(rect.Inner());
    if (c >= 0 || Title())
    {
        if (Custom())
        {
            d.box.l = d.box.t = d.box.r = d.box.b = 0;
            Field();
            Field();
            d.window = this;
            d.port = p;
            d.box = rect.Content();
            p->Clip(d.box);
            d.type = 133;
            d.id = id;
            Field();
            d.index = items->Selected();
            d.flags = 32;
            if (!Enabled())
                d.flags += 4;
            Field();
            if (comboDisplay->focus == this)
                d.flags += 16;
            d.data = items->Data(d.index);
            Parent()->Dispatch(&d);
        }
        else
        {
            if (c < 0 && Title())
                strcpy(b, Title());
            else
                items->Read(c, b, 256);
            if (!Enabled())
                p->Color(colors[9]);
            else
            {
                Field();
                if (comboDisplay->focus == this)
                    p->Color(colors[7]);
                else
                    p->Color(colors[4]);
            }
            p->Clip(rect.Small());
            Field();
            Field();
            p->Move(rect.l + 2, rect.t + 2);
            e = strpbrk(b, comboTabs);
            if (e)
                *e = 0;
            p->Print(b, 0);
            if (e)
                *e = 9;
        }
    }
    if (a)
        comboDisplay->Unlock();
    return;
}
#endif

#if RETAIL_ROUTINE == 0x442f44
inline void Field()
{
    return;
}
struct FileControl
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
    virtual void Paint();
    char pad[32];
    int id;
    int Choice();
    void Current(int, char *);
    int Selected();
    void Name(int, char *);
    void Set(char *, int);
    void Read(char *, int);
    int Find(char *);
    void Select(int);
};
struct FileOwner
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Notify(void *, int);
};
struct FileUI
{
    void Help(void *, int);
    void Cursor(int);
    char *String(int);
};
extern "C"
{
    extern FileUI *fileApp, *fileScreen, *fileStrings;
    extern char lastFolder[], rootPath1[], fullPath1[], rootPath2[], fullPath2[];
    int sprintf(char *, const char *, ...);
    int validFile(char *);
    void splitPath(char *, char *, char *, char *, char *);
    char *strcat(char *, const char *);
    unsigned strlen(const char *);
    __declspec(dllimport) int __stdcall setFolder(char *);
    __declspec(dllimport) int __stdcall getFolder(int, char *);
    __declspec(dllimport) int formatFile(char *, char *, ...);
}
struct FileDialog
{
    char pad[48];
    FileOwner *owner;
    char gap[205];
    int help, more[2];
    char *output, *ext;
    char original[256];
    void (**callback)(char *);
    int notify;
    FileOwner *Parent()
    {
        return owner;
    }
    FileControl *Item(int);
    void Message(char *, char *, int);
    void Close(int);
    void Update();
    void Event(FileControl *, int);
};
void FileDialog::Event(FileControl *from, int event)
{
    char a[256];
    FileControl *b;
    char c[256];
    FileControl *d;
    char e[60];
    FileControl *g;
    int h;
    char i[256], j[256], k[4], l[256], m[256];
    Field();
    switch (from->id)
    {
    case 9:
        fileApp->Help(this, help);
        break;
    case 0x812:
        if (event != 502)
            break;
        b = Item(0x811);
        b->Current(b->Choice(), c);
        setFolder(c);
        g = Item(0x812);
        h = g->Selected();
        g->Name(h, c);
        setFolder(c);
        Update();
        g->Paint();
        g = Item(0x813);
        g->Paint();
        break;
    case 0x813:
        if (event != 502)
        {
            g = Item(0x813);
            g->Name(g->Selected(), c);
            d = Item(0x814);
            d->Set(c, 1);
            if (notify && Parent())
                Parent()->Notify(this, 10000);
        }
        if (event == 502)
        {
            g = Item(0x813);
            g->Name(g->Selected(), c);
            d = Item(0x814);
            d->Set(c, 1);
            goto ok;
        }
        break;
    case 0x811:
        if (event != 700)
            break;
        getFolder(256, original);
        b = Item(0x811);
        b->Current(b->Choice(), c);
        fileScreen->Cursor(6);
        if (!setFolder(c))
        {
            fileScreen->Cursor(5);
            formatFile(e, fileStrings->String(15100), c);
            Message(e, fileStrings->String(25), 2);
            splitPath(original, c, 0, 0, 0);
            b->Select(b->Find(c));
            setFolder(c);
        }
        fileScreen->Cursor(5);
        Update();
        g = Item(0x812);
        g->Paint();
        g = Item(0x813);
        g->Paint();
        break;
    case 1:
    ok:
        d = Item(0x814);
        d->Read(c, 256);
        if (!*c)
        {
            Message(fileStrings->String(15101), fileStrings->String(25), 2);
            break;
        }
        if (!validFile(c))
        {
            Message(fileStrings->String(15102), fileStrings->String(25), 2);
            break;
        }
        splitPath(c, k, j, a, i);
        if (!*i)
            strcat(c, ext + 1);
        getFolder(256, l);
        if (strlen(l) == 3 && l[2] == 92)
            sprintf(output, rootPath1, l, c);
        else
            sprintf(output, fullPath1, l, c);
        getFolder(256, lastFolder);
        setFolder(original);
        Close(1);
        break;
    case 2:
        setFolder(original);
        Field();
        Close(from->id);
        break;
    case 0x80d:
        d = Item(0x814);
        d->Read(c, 256);
        if (!*c)
        {
            Message(fileStrings->String(15103), fileStrings->String(25), 2);
            break;
        }
        getFolder(256, m);
        if (strlen(m) == 3 && m[2] == 92)
            sprintf(output, rootPath2, m, c);
        else
            sprintf(output, fullPath2, m, c);
        (*callback)(output);
        break;
    }
}
#endif

#if RETAIL_ROUTINE == 0x4646c5
struct IniChoice
{
    char *name;
    int value;
};
extern "C"
{
    void readNumber(char *, char *, int, int *, char *);
    void readDisplay(char *, char *, int, int *, char *);
    void readString(char *, char *, char *, char *, int, char *);
    void detectDrives(char *);
    void *memset(void *, int, unsigned);
    int strcmp(const char *, const char *);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int sprintf(char *, const char *, ...);
    void iniString(char *, char *, char *, char *);
    void iniNumber(char *, char *, int, char *);
    void iniDisplay(char *, char *, int, char *);
    extern char iniDir[], iniSlash[], debugValues[][10], masterValues[][10], writeKeyVERSIONINFO[], writeKeyVersion[],
        fallbackfirst[], writeKeyBuild[], fallbacksecond[], writeKeyDIGI[], writeKeyVolume[], writeKeyMute[],
        fallbackmute[], writeKeyReverseStereo[], fallbackreverse[], writeKeyStreamVolume[], writeKeyMovieVolume[],
        writeKeyRSXDeviceType[], fallbackrsx[], writeKeyMIDI[], fallbacksilent[], writeKeyDriverName[],
        fallbackdriver[], writeKeySYSTEM[], writeKeyLastPlayer[], fallbackplayer[], writeKeyPass[], writeKeyVideoMode[],
        writeKeyMasterVolume[], fallbackquiet[], writeKeyVideoAPI[], writeKeyDebugMode[], fallbacka[], writeKeyMaster[],
        fallbacka2[], writeKeyLockVideo[], writeKeyPREF[], writeKeyCaptioning[], fallbackcaptions[], writeKeyHints[],
        fallbackhints[], writeKeyKEYBOARD[], writeKeyVWORLD[], writeKeySize[], writeKeyWalkingSpeed[], fallbackspeed[],
        writeKeyLoRes[], fallbacklow[], writeKeyFPSDisplay[], writeKeyRasterMode[], writeKeyBilinear[],
        writeKeyTrilinear[], writeKeyMipMap[], writeKey3DSound[], writeKeyEnvironSound[], writeKeyTextureDetail[],
        writeKeyRastSWMode[], writeKeyAnimTextures[], writeKeyDiskd[], writeKeyCDMAP[], writeKeyVIDEO[],
        writeKeyVIDTYPE[], writeKeySMKPLAY[], writeKeyMCIDISPLAY[], writeKeyMCIMPEG2[], fallbackmpeg[],
        writeKeyMCIDEFAULT[], iniBackslash[], emptyDrive[];
    extern IniChoice keyDefaults[], muteValues[], prefValues[], speedValues[];
}
struct IniReader
{
    char filename[13], first[8], second[8];
    int volume, mute, reverse, stream, movie;
    char rsx[80];
    int midi, silent;
    char driver[80], player[32];
    int mode, pass, master, quiet, api, debug, level, locked, captions, hints, size, speed, low, fps, raster, bilinear,
        trilinear, mipmap, sound3d, ambience, detail, software, animated;
    char pad[27], drives[8];
    int discs, type, smk, display;
    char mpeg[32];
    int defaults;
    char bindings[20];
    int Lookup(char *, IniChoice *, int);
    void Check();
    void Setup();
    void Read(int);
};
void IniReader::Read(int start)
{
    IniChoice *p;
    {
        char a[52], c[272];
        int d, e;
        char f[16], g[32];
        int h, i;
        strcpy(c, iniDir);
        strcat(c, "\\");
        strcat(c, filename);
        readString(writeKeyVERSIONINFO, writeKeyVersion, fallbackfirst, first, 8, c);
        readString(writeKeyVERSIONINFO, writeKeyBuild, fallbacksecond, second, 8, c);
        readNumber(writeKeyDIGI, writeKeyVolume, 100, &volume, c);
        readString(writeKeyDIGI, writeKeyMute, fallbackmute, a, 50, c);
        mute = Lookup(a, muteValues, 0);
        readString(writeKeyDIGI, writeKeyReverseStereo, fallbackreverse, a, 50, c);
        reverse = Lookup(a, muteValues, 0);
        readNumber(writeKeyDIGI, writeKeyStreamVolume, 80, &stream, c);
        readNumber(writeKeyDIGI, writeKeyMovieVolume, 100, &movie, c);
        readString(writeKeyDIGI, writeKeyRSXDeviceType, fallbackrsx, rsx, 80, c);
        readNumber(writeKeyMIDI, writeKeyVolume, 75, &midi, c);
        readString(writeKeyMIDI, writeKeyMute, fallbacksilent, a, 50, c);
        silent = Lookup(a, muteValues, 0);
        readString(writeKeyMIDI, writeKeyDriverName, fallbackdriver, driver, 80, c);
        readString(writeKeySYSTEM, writeKeyLastPlayer, fallbackplayer, player, 32, c);
        readNumber(writeKeySYSTEM, writeKeyPass, 0, &pass, c);
        readNumber(writeKeySYSTEM, writeKeyVideoMode, 0, &mode, c);
        if (mode > 8)
            mode = 8;
        readNumber(writeKeySYSTEM, writeKeyMasterVolume, 50, &master, c);
        readString(writeKeySYSTEM, writeKeyMute, fallbackquiet, a, 50, c);
        quiet = Lookup(a, muteValues, 0);
        readNumber(writeKeySYSTEM, writeKeyVideoAPI, 0, &api, c);
        readString(writeKeySYSTEM, writeKeyDebugMode, fallbacka, a, 50, c);
        debug = 0;
        if (*a)
            for (e = 0; e < 6; e++)
                if (!strcmp(a, debugValues[e]))
                {
                    debug = e;
                    break;
                }
        readString(writeKeySYSTEM, writeKeyMaster, fallbacka2, a, 50, c);
        if (*a)
        {
            level = -1;
            for (e = 0; e < 2; e++)
                if (!strcmp(a, masterValues[e]))
                {
                    level = e;
                    break;
                }
            if (level == -1)
                level = 1;
        }
        else
            level = 0;
        readNumber(writeKeySYSTEM, writeKeyLockVideo, 0, &locked, c);
        readString(writeKeyPREF, writeKeyCaptioning, fallbackcaptions, a, 50, c);
        captions = Lookup(a, prefValues, 1);
        readString(writeKeyPREF, writeKeyHints, fallbackhints, a, 50, c);
        hints = Lookup(a, prefValues, 1);
        if (start == 1)
        {
            memset(bindings, 0, 20);
            p = keyDefaults;
            for (e = 0; e < 17u; e++)
            {
                readNumber(writeKeyKEYBOARD, p->name, p->value, &d, c);
                bindings[e] = d;
                p++;
            }
        }
        readNumber(writeKeyVWORLD, writeKeySize, 0, &size, c);
        readString(writeKeyVWORLD, writeKeyWalkingSpeed, fallbackspeed, a, 50, c);
        speed = Lookup(a, speedValues, 1);
        readString(writeKeyVWORLD, writeKeyLoRes, fallbacklow, a, 50, c);
        low = Lookup(a, muteValues, 0);
        readNumber(writeKeyVWORLD, writeKeyFPSDisplay, 0, &fps, c);
        readNumber(writeKeyVWORLD, writeKeyRasterMode, 1, &raster, c);
        if (raster == 3 && mode > 6)
            mode = 6;
        readNumber(writeKeyVWORLD, writeKeyBilinear, 0, &bilinear, c);
        readNumber(writeKeyVWORLD, writeKeyTrilinear, 0, &trilinear, c);
        readNumber(writeKeyVWORLD, writeKeyMipMap, 0, &mipmap, c);
        readNumber(writeKeyVWORLD, writeKey3DSound, 3, &sound3d, c);
        readNumber(writeKeyVWORLD, writeKeyEnvironSound, 1, &ambience, c);
        readNumber(writeKeyVWORLD, writeKeyTextureDetail, 100, &detail, c);
        readNumber(writeKeyVWORLD, writeKeyRastSWMode, 0, &software, c);
        if (raster != 3)
            software = 0;
        readNumber(writeKeyVWORLD, writeKeyAnimTextures, 1, &animated, c);
        if (!*pad)
            detectDrives(pad);
        Check();
        h = 1;
        for (i = 1; i <= 8; i++)
        {
            sprintf(g, writeKeyDiskd, i);
            readString(writeKeyCDMAP, g, emptyDrive, f, 16, c);
            drives[i - 1] = *f;
            if (*f)
                h = i;
        }
        if (!discs)
            discs = h;
        if (!start)
            Setup();
        readNumber(writeKeyVIDEO, writeKeyVIDTYPE, 0, &type, c);
        readNumber(writeKeyVIDEO, writeKeySMKPLAY, 0, &smk, c);
        readDisplay(writeKeyVIDEO, writeKeyMCIDISPLAY, 0, &display, c);
        readString(writeKeyVIDEO, writeKeyMCIMPEG2, fallbackmpeg, mpeg, 32, c);
        readNumber(writeKeyVIDEO, writeKeyMCIDEFAULT, -2, &defaults, c);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4f9497
inline void Field()
{
    return;
}
struct RenderMode
{
    int w, h, bits;
};
struct RenderHost
{
    char a[20];
    void *target;
    char b[0x187a - 24];
    int current;
    RenderMode modes[32];
    int Memory(int *, int *, int *);
};
struct RenderCaps
{
    int size, flags, pad[31], textures, more[17];
};
struct RenderMemory
{
    unsigned size, load, total, rest[5];
};
struct RenderView
{
    int size, x, y, w, h;
    float left, top, right, bottom, nearZ, farZ;
};
struct RenderMaterial
{
    int size, pad[18], flags;
};
struct RenderObject
{
    virtual int __stdcall Query(char *, RenderObject **);
    virtual int __stdcall v1();
    virtual int __stdcall Release();
    virtual int __stdcall Caps(RenderCaps *, RenderCaps *);
    virtual int __stdcall v4();
    virtual int __stdcall Material(RenderObject **, int);
    virtual int __stdcall View(RenderObject **, int);
    virtual int __stdcall v7();
    virtual int __stdcall Create(char *, void *, RenderObject **);
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall Activate(RenderObject *);
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall SetView(RenderView *);
};
struct RenderDevice : RenderObject
{
    virtual int __stdcall Add(RenderObject *);
};
struct RenderOps
{
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall Set(RenderMaterial *);
    virtual int __stdcall v4();
    virtual int __stdcall Handle(RenderObject *, int *);
    virtual int __stdcall Add(RenderObject *);
    virtual int __stdcall v7();
    virtual int __stdcall Background(int);
};
struct RenderFormat
{
    char pad[108];
    int valid, rest[5], depth;
};
struct RenderCache
{
    int count, size;
    void **items;
    RenderCache()
    {
        count = 5000;
        size = 157;
        items = new void *[size];
        for (int i = 0; i < size; i++)
            items[i] = 0;
        return;
    }
};
extern "C"
{
    void *memset(void *, int, unsigned);
    extern char renderApi[], renderHW[], renderSW[], renderError0[], renderError1[], renderError2[], renderError3[],
        renderError4[], renderError5[], renderError6[], renderError7[], renderError8[];
    extern int renderOrder[];
    extern double renderScale;
    extern float renderHalf;
    __declspec(dllimport) void __stdcall renderMemory(RenderMemory *);
}
struct RenderSetup
{
    int pad, error, gap[3], vertices, triangles;
    char rest[0x154 - 28];
    unsigned available;
    char *storage;
    RenderCache *cache;
    RenderHost *host;
    RenderObject *draw, *api, *device, *view;
    RenderView vp;
    int hardware, unused, w, h, bits, more[3];
    RenderObject *material;
    int count, index;
    RenderFormat formats[20], *selected;
    char space[0x2c74 - 0xc70];
    int slots[256], hasTextures;
    void Report(int, char *);
    int Buffers(int, int, int);
    int States();
    int Formats();
    int Start();
};
int RenderSetup::Start()
{
    unsigned a;
    int b;
    RenderMode *c;
    RenderCaps d;
    RenderMemory e;
    int f, g, h, i, j;
    RenderMaterial k;
    int l, m;
    RenderCaps n;
    error = draw->Query(renderApi, &api);
    if (error)
    {
        Report(error, renderError0);
        return error;
    }
    Field();
    c = &host->modes[host->current];
    w = c->w;
    this->h = c->h;
    bits = c->bits;
    error = Buffers(w, this->h, 16);
    if (error)
    {
        Report(error, renderError1);
        return error;
    }
    l = 0;
    b = 0;
    h = 0x20000000;
    error = host->Memory(&h, &l, &b);
    if (error)
    {
        Report(error, renderError2);
        return error;
    }
    available = b;
    e.size = 32;
    renderMemory(&e);
    a = e.total / 2;
    if (available > a)
        available = a;
    if (hardware)
        error = api->Create(renderHW, host->target, &device);
    else
        error = api->Create(renderSW, host->target, &device);
    if (error)
    {
        Report(error, renderError3);
        return error;
    }
    n.size = 204;
    d.size = 204;
    device->Caps(&n, &d);
    hasTextures = 0;
    if ((n.flags & 64) && (n.textures & 32))
        hasTextures = 1;
    error = api->View(&view, 0);
    if (error)
    {
        Report(error, renderError4);
        return error;
    }
    error = ((RenderOps *)device)->Add(view);
    if (error)
    {
        Report(error, renderError5);
        return error;
    }
    memset(&vp, 0, 44);
    vp.size = 44;
    vp.x = 0;
    vp.y = 0;
    vp.w = w;
    vp.h = this->h;
    vp.left = -1.0f;
    vp.right = 2.0f;
    vp.bottom = renderScale * this->h / w;
    vp.top = vp.bottom / renderHalf;
    vp.nearZ = 0;
    vp.farZ = 3000;
    error = view->SetView(&vp);
    if (error)
    {
        Report(error, renderError6);
        return error;
    }
    api->Material(&material, 0);
    if (error)
    {
        Report(error, renderError7);
        return error;
    }
    memset(&k, 0, 80);
    k.size = 80;
    k.flags = 1;
    ((RenderOps *)material)->Set(&k);
    ((RenderOps *)material)->Handle(device, &i);
    ((RenderOps *)view)->Background(i);
    device->Activate(view);
    error = States();
    if (error)
        return error;
    vertices = 768;
    triangles = 256;
    error = Formats();
    if (error)
    {
        if (device)
        {
            device->Release();
            device = 0;
        }
        return error;
    }
    selected = 0;
    index = -1;
    for (j = 0; j < 3 && !selected; j++)
    {
        g = renderOrder[j];
        for (m = 0; m < count; m++)
        {
            if (formats[m].depth == g)
            {
                if (formats[m].valid != 1 && g == 8)
                    continue;
                index = m;
                selected = &formats[m];
                break;
            }
        }
    }
    if (!selected)
    {
        error = 0x80004001;
        Report(error, renderError8);
    }
    if (!storage)
        storage = new char[144000];
    if (!cache)
        cache = new RenderCache;
    for (f = 0; f < 256; f++)
        slots[f] = 0;
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x447fc8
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
        t = n - 0 - 0 - 0 - 0 - 0;
        return;
    }
    void Left(int n)
    {
        l = n - 0;
        return;
    }
    void Bottom(int n)
    {
        b = n - 0 - 0 - 0;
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
    int slot[9], ink;
    void Set(int v)
    {
        ink = v;
        return;
    }
    void Font(GroupFont *v)
    {
        font = v;
        return;
    }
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
struct InfoScreen
{
    TablePort *Lock(void *);
    void Unlock();
    char *String(int);
};
extern "C"
{
    extern InfoScreen *infoScreen, *infoStrings;
    extern GroupFont *infoFont, *infoHeading;
    extern int infoBlack, infoPaper;
    extern char infoMarker[], infoLabel[], noteLabel[];
    char *wrapInfo(char *, int, int, char *, int *, GroupFont *, int);
    int compareInfo(char *, char *, int);
}
struct InfoPage
{
    char gap[401];
    char *source;
    char pad[197];
    int type;
    int more[5];
    int x, y;
    void Paint();
};
void InfoPage::Paint()
{
    TablePort *a;
    int b;
    GroupFont *c, *d;
    int e;
    char *f;
    int g;
    char h[256];
    TableRect i;
    int j, k;
    TableRect l;
    GroupFont *m;
    m = infoFont;
    d = infoHeading;
    b = 0;
    e = 0;
    i.Set(x + 150, (volatile int &)y, x + 490, y + 480);
    a = infoScreen->Lock(0);
    a->Solid();
    a->Mode(0, -1);
    Field();
    c = a->font;
    a->Font(d);
    l.Set((volatile int &)x, (volatile int &)y, x + 640, y + 480);
    a->Set(infoBlack);
    a->Fill(l);
    a->Set(infoPaper);
    a->Fill(i);
    a->Set(infoBlack);
    b = x + 165;
    e = y + 30;
    if (type == 32)
    {
        f = source;
        while (*f != 10)
            f++;
        a->Font(m);
        *h = 0;
        b += 25;
        while (*f)
        {
            f = wrapInfo(f, 280, 1, h, &k, m, 1);
            if (*h)
            {
                a->Print(h, 0);
                Field();
                e = m->face->height + (e + 0u);
                a->Move(b, e);
            }
        }
        a->Font(c);
        infoScreen->Unlock();
        return;
    }
    a->Move(b, e);
    a->Print(infoStrings->String(9100), 0);
    Field();
    e = d->face->height + (e + 0u);
    a->Move(b, e);
    a->Line(x + 475, e);
    e += 20;
    a->Font(m);
    *h = 0;
    a->Move(b, e);
    g = 0;
    for (f = source; *f; f++)
        if (*f == 58)
        {
            g = 1;
            break;
        }
    for (; *f != 32 && source < f; f--)
        ;
    f++;
    if (g == 1)
    {
        j = 0;
        while (*f != 126)
        {
            h[j] = *f;
            j++;
            f++;
        }
        h[j] = 0;
        a->Print(h, 0);
        Field();
        e = m->face->height * 2 + (e + 0u);
        a->Move(b, e);
        while (compareInfo(infoMarker, f, 5) && *f)
            f++;
        f++;
        if (*f)
        {
            a->Print(infoLabel, 0);
            f += 6;
            b += 25;
            Field();
            e = m->face->height * 2 + (e + 0u);
            a->Move(b, e);
            while (*f)
            {
                f = wrapInfo(f, 280, 1, h, &k, m, 1);
                a->Print(h, 0);
                Field();
                e = m->face->height + (e + 0u);
                a->Move(b, e);
            }
        }
    }
    else if (g == 2)
    {
        a->Print(noteLabel, 0);
        f += 6;
        b += 25;
        Field();
        e = m->face->height * 2 + (e + 0u);
        a->Move(b, e);
        while (*f)
        {
            f = wrapInfo(f, 280, 1, h, &k, m, 1);
            a->Print(h, 0);
            Field();
            e = m->face->height + (e + 0u);
            a->Move(b, e);
        }
    }
    a->Font(c);
    infoScreen->Unlock();
    return;
}
#endif
