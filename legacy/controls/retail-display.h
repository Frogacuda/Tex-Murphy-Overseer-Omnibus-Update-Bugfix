#ifndef OVERSEER_RETAIL_DISPLAY_H
#define OVERSEER_RETAIL_DISPLAY_H

struct DirectDrawSurface;
struct SurfacePixelFormat {
    unsigned long size, flags, fourCC, bitsPerPixel;
    unsigned long redMask, greenMask, blueMask, alphaMask;
};

struct SurfaceDescription {
    unsigned long size;
    unsigned long flags;
    unsigned long height;
    unsigned long width;
    long pitch;
    unsigned long backBufferCount;
    union {
        unsigned long mipMapCount;
        unsigned long zBufferBitDepth;
    };
    unsigned char unknown1C[8];
    void* pixels;
    unsigned char unknown28[0x20];
    SurfacePixelFormat format;
    unsigned long caps;
};

struct DirectDrawSurfaceVtable {
    long (__stdcall *queryInterface)(DirectDrawSurface*, const void*, void*);
    void* unknown04;
    unsigned long (__stdcall *release)(DirectDrawSurface*);
    long (__stdcall *addAttachedSurface)(DirectDrawSurface*, DirectDrawSurface*);
    void* unknown10[7];
    long (__stdcall *flip)(DirectDrawSurface*, DirectDrawSurface*, unsigned long);
    long (__stdcall *getAttachedSurface)(DirectDrawSurface*, unsigned long*, DirectDrawSurface**);
    void* unknown34[4];
    long (__stdcall *getDC)(DirectDrawSurface*, void**);
    void* unknown48[3];
    long (__stdcall *getPixelFormat)(DirectDrawSurface*, SurfacePixelFormat*);
    long (__stdcall *getDescription)(DirectDrawSurface*, SurfaceDescription*);
    void* unknown5C;
    long (__stdcall *isLost)(DirectDrawSurface*);
    long (__stdcall *lock)(DirectDrawSurface*, void*, SurfaceDescription*, unsigned long, void*);
    long (__stdcall *releaseDC)(DirectDrawSurface*, void*);
    long (__stdcall *restore)(DirectDrawSurface*);
    void* unknown70[4];
    long (__stdcall *unlock)(DirectDrawSurface*, void*);
    void* unknown84[6];
    long (__stdcall *setDescription)(DirectDrawSurface*, SurfaceDescription*, unsigned long);
};

struct DirectDrawSurface {
    DirectDrawSurfaceVtable* vtable;
};

struct DirectDrawDevice;
struct DirectDrawPalette;
struct PaletteEntry {
    unsigned char red, green, blue, flags;
};
typedef int (__stdcall *DisplayModeCallback)(SurfaceDescription*, void*);
struct DriverCaps {
    unsigned long size;
    unsigned long caps;
    unsigned char unknown08[0x7C];
    unsigned long surfaceCaps;
    unsigned char unknown88[0xE4];
};
struct DisplayAdapterId {
    unsigned long data1;
    unsigned short data2, data3;
    unsigned char data4[8];
};
typedef int (__stdcall *AdapterCallback)(const DisplayAdapterId*, const char*, const char*, void*);

struct DirectDrawDeviceVtable {
    long (__stdcall *queryInterface)(DirectDrawDevice*, const void*, void*);
    void* unknown04;
    unsigned long (__stdcall *release)(DirectDrawDevice*);
    void* unknown0C[2];
    long (__stdcall *createPalette)(DirectDrawDevice*, unsigned long, PaletteEntry*, DirectDrawPalette**, void*);
    long (__stdcall *createSurface)(DirectDrawDevice*, SurfaceDescription*, DirectDrawSurface**, void*);
    void* unknown1C;
    long (__stdcall *enumDisplayModes)(DirectDrawDevice*, unsigned long, SurfaceDescription*, void*, DisplayModeCallback);
    void* unknown24[2];
    long (__stdcall *getCaps)(DirectDrawDevice*, DriverCaps*, DriverCaps*);
    void* unknown30[2];
    long (__stdcall *getGdiSurface)(DirectDrawDevice*, DirectDrawSurface**);
    void* unknown3C[5];
    long (__stdcall *setCooperativeLevel)(DirectDrawDevice*, void*, unsigned long);
    long (__stdcall *setDisplayMode)(DirectDrawDevice*, unsigned long, unsigned long,
        unsigned long, unsigned long, unsigned long);
    void* unknown58;
    long (__stdcall *getAvailableVideoMemory)(DirectDrawDevice*, unsigned long*, unsigned long*, unsigned long*);
};

struct DirectDrawDevice {
    DirectDrawDeviceVtable* vtable;
};

#pragma pack(push, 1)
class DDVideo {
    struct DisplayEntry {
        DisplayAdapterId* identifier;
        char driver[255];
        char description[255];
        DriverCaps hardware;
        DriverCaps emulation;
    };
    struct DisplayMode {
        unsigned long width;
        unsigned long height;
        unsigned long bitsPerPixel;
    };
    void* window;
    DirectDrawDevice* rootDevice;
    DirectDrawDevice* displayDevice;
    DirectDrawSurface* surface;
    unsigned char unknown10[4];
    DirectDrawSurface* backBuffer;
    DirectDrawSurface* auxiliarySurface;
    int backBufferInVideoMemory;
    unsigned char unknown20[4];
    int auxiliaryInVideoMemory;
    int requireEnumeratedMode;
    int displayEntryCount;
    int selectedAdapter;
    DisplayEntry displayEntries[5];
    int displayModeCount;
    int displayModeIndex;
    DisplayMode displayModes[40];
    unsigned long colorBits;
    unsigned long redBits, greenBits, blueBits;
    unsigned long redMask, greenMask, blueMask;
    unsigned long unknown1A7A;
public:
    void* primaryPixels;
private:
    void* backBufferPixels;
    int swapPixelPointers;
    int flipProbed;

public:
    DDVideo();
    ~DDVideo();
    long GetSurface(DirectDrawSurface** value);
    long GetRootDevice(DirectDrawDevice** value);
    long GetDisplayDevice(DirectDrawDevice** value);
    long GetGdiSurface(DirectDrawSurface** value);
    long GetBackBuffer(DirectDrawSurface** value);
    long GetAuxiliarySurface(DirectDrawSurface** value);
    long RefreshSurfacePointers();
    long ApplyDisplayMode();
    long SetDisplayMode(unsigned long width, unsigned long height, unsigned long bitsPerPixel,
        unsigned long refreshRate, unsigned long flags);
    long SetCooperativeLevel(unsigned long flags);
    long CreateSurface(SurfaceDescription* description, DirectDrawSurface** value, void* outer);
    long CreateStandardSurface(SurfaceDescription* description, DirectDrawSurface** value, void* outer);
    long CreatePrimarySurface(DirectDrawSurface** value, unsigned long options);
    long CreateAuxiliarySurface(unsigned long depth, unsigned long width, unsigned long height,
        unsigned long caps, DirectDrawSurface** value);
    long CreateMipmappedTexture(DirectDrawSurface** value, SurfaceDescription* description, unsigned long levels);
    long CreateMipmappedTextureFromMemory(DirectDrawSurface** value, SurfaceDescription* description, unsigned long levels);
    long ReadPixelFormat();
    unsigned long RedMask();
    unsigned long GreenMask();
    unsigned long BlueMask();
    int SelectAdapter(unsigned long preferredFlags, unsigned long fallbackFlags);
    long Open(void* owner, unsigned long preferredFlags, unsigned long fallbackFlags, unsigned long cooperation);
    static int __stdcall CollectAdapter(const DisplayAdapterId* identifier, const char* description,
        const char* driver, void* context);
    static int __stdcall CollectDisplayMode(SurfaceDescription* description, void* context);
    long GetAvailableVideoMemory(unsigned long* caps, unsigned long* total, unsigned long* free);
    long PrimarySurfacePitch();
    long FillSurface(DirectDrawSurface* target);
    long ProbeFlippedPointers();
    long Flip(unsigned long flags);
    long FlipToGdi(unsigned long flags);
    long RestorePrimarySurface();
    void ReleaseDisplay();
};
#pragma pack(pop)

#endif
