#pragma pack(1)
#if RETAIL_ROUTINE == 0x5019c0
inline void Field()
{
    return;
}
struct WorldBits
{
    int count, words, *mask;
    WorldBits(int n)
    {
        int a;
        count = n;
        words = (n + 31) / 32;
        mask = new int[words];
        for (a = 0; words > a; a++)
            mask[a] = 0;
        return;
    }
    WorldBits(int n, int active)
    {
        int a;
        count = n;
        words = (n + 31) / 32;
        mask = new int[words];
        for (a = 0; words > a; a++)
            mask[a - 0] = 0;
        return;
    }
};
struct WorldGraph
{
    int pad[34];
    WorldBits *bits;
    void Set(WorldBits *p)
    {
        bits = p;
        return;
    }
};
struct WorldTransform
{
    int pad[36];
    WorldTransform();
};
extern "C"
{
    void _splitpath(char *, char *, char *, char *, char *);
    void _makepath(char *, char *, char *, char *, char *);
    extern int worldDefault;
    extern char suffixXYZ[];
    extern char suffixGZA[];
    extern char suffixBSP[];
    extern char suffixMAP[];
    extern char suffixATM[];
    extern char suffixSND[];
    extern char suffixCLS[];
    extern char suffixSTR[];
}
struct WorldScene
{
    int file, pad[6], active, distance, quality, flags, detail, fallback, extra, count, data[30];
    WorldGraph *graph;
    int gap[22];
    WorldBits *first, *second;
    struct View
    {
        int pad[17];
        View()
        {
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            Field();
            return;
        }
    };
    View setup;
    struct ViewMatrix
    {
        WorldTransform value;
        ViewMatrix()
        {
            Field();
            Field();
            Field();
            Field();
            return;
        }
    };
    ViewMatrix view;
    WorldTransform camera;
    WorldScene(char *, int, int, int);
    void Build();
    void Detail();
    void LoadXYZ(char *);
    int LoadGZA(char *);
    void LoadBSP(char *);
    void LoadMAP(char *, int, int);
    void LoadATM(char *);
    void LoadSND(char *);
    void LoadCLS(char *);
    void LoadSTR(char *);
};
WorldScene::WorldScene(char *name, int arg, int options, int last)
{
    char a[256], b[256], c[256], d[4], e[260];
    Field();
    Field();
    file = 0;
    data[16] = 0;
    data[17] = 0;
    data[18] = 0;
    data[19] = 0;
    data[22] = 0;
    data[20] = 0;
    active = 0;
    quality = 3;
    distance = worldDefault;
    count = 0;
    data[7] = 0;
    data[8] = 0;
    data[4] = 0;
    data[3] = 0;
    data[5] = 0;
    data[9] = 0;
    data[10] = 0;
    fallback = 0;
    first = 0;
    second = 0;
    data[12] = 0;
    data[11] = 0;
    data[13] = 0;
    pad[3] = 0;
    pad[2] = 0;
    pad[4] = 0;
    pad[5] = 0;
    data[23] = 0;
    data[24] = 0;
    data[25] = 0;
    data[27] = 0;
    data[28] = 0;
    data[29] = 0x43960000;
    graph = 0;
    flags = options & 6;
    if (options & 1)
        detail = 1;
    else
        detail = 0;
    _splitpath(name, d, b, c, a);
    _makepath(e, d, b, c, suffixXYZ);
    LoadXYZ(e);
    _makepath(e, d, b, c, suffixGZA);
    if (!LoadGZA(e))
        fallback = 1;
    _makepath(e, d, b, c, suffixBSP);
    LoadBSP(e);
    _makepath(e, d, b, c, suffixMAP);
    LoadMAP(e, arg, last);
    extra = 0;
    if (detail)
        Detail();
    _makepath(e, d, b, c, suffixATM);
    LoadATM(e);
    _makepath(e, d, b, c, suffixSND);
    LoadSND(e);
    _makepath(e, d, b, c, suffixCLS);
    LoadCLS(e);
    _makepath(e, d, b, c, suffixSTR);
    LoadSTR(e);
    Build();
    second = new WorldBits(count);
    first = new WorldBits(count, 1);
    graph->Set(first);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4a7666
inline void Field()
{
    return;
}
struct OvalPixel
{
    int p;
};
extern "C" int boxMagnitude(int);
struct OvalPort
{
    virtual void v0();
    virtual OvalPixel At(int, int);
    int pad[21], mode;
    OvalPixel Plot(OvalPixel, OvalPixel, int);
    void Draw(int, int, int, int);
};
void OvalPort::Draw(int left, int top, int right, int bottom)
{
    int a;
    OvalPixel b;
    int c, d, e, f, g, h, i, j, k, l, m, n;
    struct
    {
        int rx, last;
    } o;
    Field();
    o.rx = (boxMagnitude(right - left) + 1) / 2;
    Field();
    a = (boxMagnitude(bottom - top) + 1) / 2;
    Field();
    d = (left - 0) + o.rx;
    Field();
    f = (top - 0) + a;
    l = o.rx * o.rx;
    c = a * a;
    k = l * 2;
    e = c * 2;
    if (mode)
    {
        n = 0;
        i = a;
        j = 0;
        m = (k - 0 - 0) * a;
        h = l / 4 - (l - 0 - 0) * a;
        for (;;)
        {
            if ((h += j + c) >= 0)
            {
                g = n;
                o.last = i;
                b = At(d - n, f - i);
                Plot(b, b, n * 2 + 1);
                b = At(d - n, i + f);
                Plot(b, b, n * 2 + 1);
                m -= k;
                h -= m;
                i--;
            }
            j += e;
            n++;
            if (m - 0 <= j)
                break;
        }
        b = At(d - o.rx, f);
        Plot(b, b, o.rx * 2 + 1);
        n = o.rx;
        i = 0;
        j = (e - 0 - 0) * o.rx;
        m = 0;
        h = c / 4 - (c - 0 - 0) * o.rx;
        for (;;)
        {
            if ((h += m + l) >= 0)
            {
                j -= e;
                h -= j;
                n--;
            }
            m += k;
            i++;
            if (o.last != i)
            {
                b = At(d - n, f - i);
                Plot(b, b, n * 2 + 1);
                b = At(d - n, i + f);
                Plot(b, b, n * 2 + 1);
            }
            if (j < m)
                break;
        }
    }
    else
    {
        b = At(d, f + a);
        Plot(b, b, 1);
        b = At(d, f - a);
        Plot(b, b, 1);
        n = 0;
        i = a;
        j = 0;
        m = (k - 0 - 0) * a;
        h = l / 4 - (l - 0 - 0) * a;
        for (;;)
        {
            if ((h += j + c) >= 0)
            {
                m -= k;
                h -= m;
                i--;
            }
            j += e;
            n++;
            if (m - 0 <= j)
                break;
            g = n;
            o.last = i;
            b = At((n - 0) + d, f - i);
            Plot(b, b, 1);
            b = At(d - n, f - i);
            Plot(b, b, 1);
            b = At((n - 0) + d, i + f);
            Plot(b, b, 1);
            b = At(d - n, i + f);
            Plot(b, b, 1);
        }
        b = At((d - 0 - 0) + o.rx, f);
        Plot(b, b, 1);
        b = At(d - o.rx, f);
        Plot(b, b, 1);
        n = o.rx;
        i = 0;
        j = (e - 0 - 0) * o.rx;
        m = 0;
        h = c / 4 - (c - 0 - 0) * o.rx;
        for (;;)
        {
            if ((h += m + l) >= 0)
            {
                j -= e;
                h -= j;
                n--;
            }
            m += k;
            i++;
            if (j < m)
                break;
            if (o.last != i)
            {
                b = At((n - 0) + d, f - i);
                Plot(b, b, 1);
                b = At(d - n, f - i);
                Plot(b, b, 1);
                b = At((n - 0) + d, i + f);
                Plot(b, b, 1);
                b = At(d - n, i + f);
                Plot(b, b, 1);
            }
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x465306
struct IniChoice
{
    char *name;
    int value;
};
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int sprintf(char *, const char *, ...);
    void iniString(char *, char *, char *, char *);
    void iniNumber(char *, char *, int, char *);
    void iniDisplay(char *, char *, int, char *);
    extern char iniDir[], iniSlash[], debugValues[][10], masterValues[][10], writeKeyDIGI[], writeKeyVolume[],
        writeKeyMute[], writeKeyReverseStereo[], writeKeyStreamVolume[], writeKeyMovieVolume[], writeKeyRSXDeviceType[],
        writeKeyMIDI[], writeKeyDriverName[], writeKeySYSTEM[], writeKeyLastPlayer[], writeKeyPass[],
        writeKeyVideoMode[], writeKeyMasterVolume[], writeKeyVideoAPI[], writeKeyDebugMode[], writeKeyMaster[],
        writeKeyLockVideo[], writeKeyPREF[], writeKeyCaptioning[], writeKeyHints[], writeKeyVWORLD[], writeKeySize[],
        writeKeyWalkingSpeed[], writeKeyLoRes[], writeKeyFPSDisplay[], writeKeyRasterMode[], writeKeyBilinear[],
        writeKeyTrilinear[], writeKeyMipMap[], writeKey3DSound[], writeKeyEnvironSound[], writeKeyTextureDetail[],
        writeKeyRastSWMode[], writeKeyAnimTextures[], writeKeyDiskd[], writeKeyCDMAP[], writeKeyVIDEO[],
        writeKeyVIDTYPE[], writeKeySMKPLAY[], writeKeyMCIDISPLAY[], writeKeyMCIMPEG2[], writeKeyMCIDEFAULT[];
    extern IniChoice muteValues[], prefValues[], speedValues[];
}
struct IniWriter
{
    char filename[29];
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
    void Save();
};
void IniWriter::Save()
{
    char a[52], b[272], c[8];
    int d;
    char e[8];
    strcpy(b, iniDir);
    strcat(b, "\\");
    strcat(b, filename);
    iniNumber(writeKeyDIGI, writeKeyVolume, volume, b);
    iniString(writeKeyDIGI, writeKeyMute, muteValues[mute].name, b);
    iniString(writeKeyDIGI, writeKeyReverseStereo, muteValues[reverse].name, b);
    iniNumber(writeKeyDIGI, writeKeyStreamVolume, stream, b);
    iniNumber(writeKeyDIGI, writeKeyMovieVolume, movie, b);
    iniString(writeKeyDIGI, writeKeyRSXDeviceType, rsx, b);
    iniNumber(writeKeyMIDI, writeKeyVolume, midi, b);
    iniString(writeKeyMIDI, writeKeyMute, muteValues[silent].name, b);
    iniString(writeKeyMIDI, writeKeyDriverName, driver, b);
    iniString(writeKeySYSTEM, writeKeyLastPlayer, player, b);
    iniNumber(writeKeySYSTEM, writeKeyPass, pass, b);
    iniNumber(writeKeySYSTEM, writeKeyVideoMode, mode, b);
    iniNumber(writeKeySYSTEM, writeKeyMasterVolume, master, b);
    iniString(writeKeySYSTEM, writeKeyMute, muteValues[quiet].name, b);
    iniNumber(writeKeySYSTEM, writeKeyVideoAPI, api, b);
    if (debug > 0 && debug < 6)
    {
        strcpy(a, debugValues[debug]);
        iniString(writeKeySYSTEM, writeKeyDebugMode, a, b);
    }
    if (level > 0 && level < 2)
    {
        strcpy(a, masterValues[level]);
        iniString(writeKeySYSTEM, writeKeyMaster, a, b);
    }
    iniNumber(writeKeySYSTEM, writeKeyLockVideo, locked, b);
    iniString(writeKeyPREF, writeKeyCaptioning, prefValues[captions].name, b);
    iniString(writeKeyPREF, writeKeyHints, prefValues[hints].name, b);
    iniNumber(writeKeyVWORLD, writeKeySize, size, b);
    iniString(writeKeyVWORLD, writeKeyWalkingSpeed, speedValues[speed].name, b);
    iniString(writeKeyVWORLD, writeKeyLoRes, muteValues[low].name, b);
    iniNumber(writeKeyVWORLD, writeKeyFPSDisplay, fps, b);
    iniNumber(writeKeyVWORLD, writeKeyRasterMode, raster, b);
    iniNumber(writeKeyVWORLD, writeKeyBilinear, bilinear, b);
    iniNumber(writeKeyVWORLD, writeKeyTrilinear, trilinear, b);
    iniNumber(writeKeyVWORLD, writeKeyMipMap, mipmap, b);
    iniNumber(writeKeyVWORLD, writeKey3DSound, sound3d, b);
    iniNumber(writeKeyVWORLD, writeKeyEnvironSound, ambience, b);
    iniNumber(writeKeyVWORLD, writeKeyTextureDetail, detail, b);
    iniNumber(writeKeyVWORLD, writeKeyRastSWMode, software, b);
    iniNumber(writeKeyVWORLD, writeKeyAnimTextures, animated, b);
    c[1] = 0;
    for (d = 0; discs > d; d++)
    {
        sprintf(e, writeKeyDiskd, d + 1);
        c[0] = drives[d];
        iniString(writeKeyCDMAP, e, c, b);
    }
    iniNumber(writeKeyVIDEO, writeKeyVIDTYPE, type, b);
    iniNumber(writeKeyVIDEO, writeKeySMKPLAY, smk, b);
    iniDisplay(writeKeyVIDEO, writeKeyMCIDISPLAY, display, b);
    iniString(writeKeyVIDEO, writeKeyMCIMPEG2, mpeg, b);
    iniNumber(writeKeyVIDEO, writeKeyMCIDEFAULT, defaults, b);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4e8815
extern "C"
{
    extern float jpegRoot, jpegCos, jpegPlus, jpegMinus;
}
struct DecodeBlocks
{
    char header[42];
    int blocks, pad[3];
    short *data;
    int components[10];
    struct Component
    {
        char id, mode, table, extra[5];
    } component[10];
    char rest[0x1c0a - 0x68 - 78];
    float quant[4][64];
    void Transform();
};
void DecodeBlocks::Transform()
{
    float a, b, c, d, e, *f, g, h, i, j, k, l, *m;
    struct
    {
        float t5, t4, t3, t2, t1, t0;
        short *src, *dst;
        int col, block, value;
        float work[64];
    } n;
    for (n.block = 0; blocks > n.block; n.block++)
    {
        n.src = (data - 0 - 0 - 0) + 64 * n.block;
        f = quant[component[components[n.block]].table];
        m = n.work;
        for (n.col = 8; n.col > 0; n.col--)
        {
            n.t0 = n.src[0] * f[0];
            n.t1 = n.src[16] * f[16];
            n.t2 = n.src[32] * f[32];
            n.t3 = n.src[48] * f[48];
            b = n.t0 + ((float *)&n.t2)[0];
            e = n.t0 - n.t2;
            k = n.t1 + ((float *)&n.t3)[0];
            h = (n.t1 - n.t3) * jpegRoot - k;
            n.t0 = b + ((float *)&k)[0];
            n.t3 = b - k;
            n.t1 = e + h;
            n.t2 = e - h;
            n.t4 = n.src[8] * f[8];
            n.t5 = n.src[24] * f[24];
            a = n.src[40] * f[40];
            c = n.src[56] * f[56];
            l = n.t5 + ((float *)&a - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)[0];
            d = a - n.t5;
            g = n.t4 + ((float *)&c - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)[0];
            i = n.t4 - c;
            c = l + g;
            e = (g - l) * jpegRoot;
            j = (d + i) * jpegCos;
            b = i * jpegPlus - j;
            h = d * jpegMinus + j;
            a = h - c;
            n.t5 = e - a;
            n.t4 = b + ((float *)&n.t5)[0];
            m[0] = n.t0 + ((float *)&c - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)[0];
            m[56] = n.t0 - c;
            m[8] = n.t1 + ((float *)&a - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)[0];
            m[48] = n.t1 - a;
            m[16] = n.t2 + ((float *)&n.t5)[0];
            m[40] = n.t2 - n.t5;
            m[32] = n.t3 + n.t4;
            m[24] = n.t3 - n.t4;
            n.src++;
            f++;
            m++;
        }
        m = n.work;
        n.dst = (data - 0 - 0 - 0) + 64 * n.block;
        for (n.col = 0; n.col < 8; n.col++, n.dst += 8)
        {
            b = m[0] + m[4];
            e = m[0] - m[4];
            k = m[2] + m[6];
            h = (m[2] - m[6]) * jpegRoot - k;
            n.t0 = b + ((float *)&k)[0];
            n.t3 = b - k;
            n.t1 = e + h;
            n.t2 = e - h;
            l = m[3] + m[5];
            d = m[5] - m[3];
            g = m[7] + ((float *)&m[1] - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)[0];
            i = m[1] - m[7];
            c = l + g;
            e = (g - l) * jpegRoot;
            j = (d + i) * jpegCos;
            b = i * jpegPlus - j;
            h = d * jpegMinus + j;
            a = h - c;
            n.t5 = e - a;
            n.t4 = b + ((float *)&n.t5)[0];
            n.value = (((int)(n.t0 + ((float *)&c - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)[0]) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[0] = n.value < 255 ? n.value : 255;
            else
                n.dst[0] = 0;
            n.value = (((int)(n.t0 - c) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[7] = n.value < 255 ? n.value : 255;
            else
                n.dst[7] = 0;
            n.value = (((int)(n.t1 + ((float *)&a - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0 - 0)[0]) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[1] = n.value < 255 ? n.value : 255;
            else
                n.dst[1] = 0;
            n.value = (((int)(n.t1 - a) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[6] = n.value < 255 ? n.value : 255;
            else
                n.dst[6] = 0;
            n.value = (((int)(n.t2 + ((float *)&n.t5)[0]) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[2] = n.value < 255 ? n.value : 255;
            else
                n.dst[2] = 0;
            n.value = (((int)(n.t2 - n.t5) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[5] = n.value < 255 ? n.value : 255;
            else
                n.dst[5] = 0;
            n.value = (((int)(n.t3 + n.t4) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[4] = n.value < 255 ? n.value : 255;
            else
                n.dst[4] = 0;
            n.value = (((int)(n.t3 - n.t4) + 4) >> 3) + 128;
            if (n.value >= 0)
                n.dst[3] = n.value < 255 ? n.value : 255;
            else
                n.dst[3] = 0;
            m += 8;
        }
    }
    return;
}
#endif
