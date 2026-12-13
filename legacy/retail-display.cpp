// Recovery of the retail DirectDraw and GDI display code.
#include "retail-display.h"
#include "window-layout.h"

extern "C" {
    void* __cdecl memset(void*, int, unsigned int);
    unsigned int __cdecl strlen(const char*);
    char* __cdecl strncpy(char*, const char*, unsigned int);
    int __cdecl _stricmp(const char*, const char*);
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char*);
    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
    void __cdecl BuildRasterKernel();
}
#pragma intrinsic(strlen, memset)

extern int rasterCacheCount;
extern unsigned int rasterCacheKeys[];
extern void* rasterCacheKernels[];
extern unsigned char rasterCacheLock[];

extern "C" {
    long __stdcall DirectDrawCreate(const DisplayAdapterId*, DirectDrawDevice**, void*);
    long __stdcall DirectDrawEnumerateA(AdapterCallback, void*);
}

unsigned char surfaceInterfaceId[16] = {
    0x00, 0x4E, 0x04, 0xDA, 0xB2, 0x69, 0xD0, 0x11, 0xA1, 0xD5, 0, 0xAA, 0, 0xB8, 0xDF, 0xBB
};
unsigned char deviceInterfaceId[16] = {
    0xE0, 0xF3, 0xA6, 0xB3, 0x43, 0x2B, 0xCF, 0x11, 0xA2, 0xDE, 0, 0xAA, 0, 0xB9, 0x33, 0x56
};
char preferred3dfxDriver[] = "mm3dfx";
char preferredRenditionDriver[] = "R3D";
char missingBitmapMessage[] = "handle is null\n";
char bitmapCopyFailedMessage[] = "ddcopybitmap failed\n";
char bitmapDcFailedMessage[] = "createcompatible dc failed\n";
char paletteResourceFailedMessage[] = "lock resource failed\n";

extern "C" {
    __declspec(dllimport) void* __stdcall LoadImageA(void*, const char*, unsigned int, int, int, unsigned int);
    __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*);
    __declspec(dllimport) int __stdcall DeleteObject(void*);
    __declspec(dllimport) int __stdcall DeleteDC(void*);
    __declspec(dllimport) void* __stdcall SelectObject(void*, void*);
    __declspec(dllimport) void* __stdcall CreateCompatibleDC(void*);
    __declspec(dllimport) int __stdcall GetObjectA(void*, int, void*);
    __declspec(dllimport) int __stdcall StretchBlt(void*, int, int, int, int, void*, int, int, int, int, unsigned long);
    __declspec(dllimport) void* __stdcall FindResourceA(void*, const char*, const char*);
    __declspec(dllimport) void* __stdcall LoadResource(void*, void*);
    __declspec(dllimport) void* __stdcall LockResource(void*);
    __declspec(dllimport) int __stdcall _lopen(const char*, int);
    __declspec(dllimport) unsigned int __stdcall _lread(int, void*, unsigned int);
    __declspec(dllimport) int __stdcall _lclose(int);
}

struct BitmapInfoHeader {
    unsigned long size;
    long width, height;
    unsigned short planes, bitsPerPixel;
    unsigned long compression, imageSize;
    long xPixelsPerMeter, yPixelsPerMeter;
    unsigned long colorsUsed, colorsImportant;
};

struct BitmapColor {
    unsigned char blue, green, red, reserved;
};

DirectDrawPalette* LoadSurfacePalette(DirectDrawDevice* device, const char* bitmapName)
{
    struct {
        unsigned char swap;
        unsigned char padding[3];
        BitmapInfoHeader fileHeader;
        unsigned char filePrefix[14];
        unsigned char unused[2];
        int colors;
        PaletteEntry entries[256];
        BitmapInfoHeader* resourceHeader;
        int index;
        DirectDrawPalette* palette;
        void* resource;
        int file;
        BitmapColor* resourceColors;
    } source;
    for (source.index = 0; source.index < 256; ++source.index) {
        source.entries[source.index].red = (int)(((unsigned int)source.index >> 5) & 7) * 255 / 7;
        source.entries[source.index].green = (int)(((unsigned int)source.index >> 2) & 7) * 255 / 7;
        source.entries[source.index].blue = (source.index & 3) * 255 / 3;
        source.entries[source.index].flags = 0;
    }
    if (bitmapName && (source.resource = FindResourceA(0, bitmapName, (const char*)2))) {
        source.resourceHeader = (BitmapInfoHeader*)LockResource(LoadResource(0, source.resource));
        if (!source.resourceHeader) {
            OutputDebugStringA(paletteResourceFailedMessage);
        }
        source.resourceColors = (BitmapColor*)((char*)source.resourceHeader + source.resourceHeader->size);
        if (!source.resourceHeader || source.resourceHeader->size < sizeof(BitmapInfoHeader)) {
            source.colors = 0;
        } else if (source.resourceHeader->bitsPerPixel > 8) {
            source.colors = 0;
        } else if (!source.resourceHeader->colorsUsed) {
            source.colors = 1 << source.resourceHeader->bitsPerPixel;
        } else {
            source.colors = source.resourceHeader->colorsUsed;
        }
        for (source.index = 0; source.index < (source.colors & -1); ++source.index) {
            source.entries[source.index].red = source.resourceColors[source.index].red;
            source.entries[source.index].green = source.resourceColors[source.index].green;
            source.entries[source.index].blue = source.resourceColors[source.index].blue;
            source.entries[source.index].flags = 0;
        }
    } else if (bitmapName) {
        source.file = _lopen(bitmapName, 0);
        if (source.file != -1) {
            _lread(source.file, source.filePrefix, sizeof(source.filePrefix));
            _lread(source.file, &source.fileHeader, sizeof(source.fileHeader));
            _lread(source.file, source.entries, sizeof(source.entries));
            _lclose(source.file);
            if (source.fileHeader.size != sizeof(BitmapInfoHeader)) {
                source.colors = 0;
            } else if (source.fileHeader.bitsPerPixel > 8) {
                source.colors = 0;
            } else if (!source.fileHeader.colorsUsed) {
                source.colors = 1 << source.fileHeader.bitsPerPixel;
            } else {
                source.colors = source.fileHeader.colorsUsed;
            }
            for (source.index = 0; source.index < (source.colors & -1); ++source.index) {
                source.swap = source.entries[source.index].red;
                source.entries[source.index].red = source.entries[source.index].blue;
                source.entries[source.index].blue = source.swap;
            }
        }
    }
    device->vtable->createPalette(device, 4, source.entries, &source.palette, 0);
    return source.palette;
}

struct BitmapDescription {
    long type, width, height, widthBytes;
    unsigned short planes, bitsPerPixel;
    void* pixels;
};

inline void DefaultBitmapExtent(int& extent, long& bitmapExtent)
{
    extent = bitmapExtent;
}

long CopyBitmapToSurface(DirectDrawSurface* surface, void* bitmap, int x, int y, int width, int height)
{
    struct {
        void* destination;
        BitmapDescription bitmap;
        long result;
        void* source;
        SurfaceDescription surface;
    } image;
    if (!bitmap || !surface) {
        return (long)0x80004005UL;
    }
    surface->vtable->restore(surface);
    image.source = CreateCompatibleDC(0);
    if (!image.source) {
        OutputDebugStringA(bitmapDcFailedMessage);
    }
    SelectObject(image.source, bitmap);
    GetObjectA(bitmap, sizeof(image.bitmap), &image.bitmap);
    if (!width) {
        DefaultBitmapExtent(width, image.bitmap.width);
    }
    if (!height) {
        DefaultBitmapExtent(height, image.bitmap.height);
    }
    image.surface.size = sizeof(image.surface);
    image.surface.flags = 6;
    surface->vtable->getDescription(surface, &image.surface);
    image.result = surface->vtable->getDC(surface, &image.destination);
    if (!image.result) {
        StretchBlt(image.destination, 0, 0, image.surface.width, image.surface.height,
            image.source, x, y, width, height, 0x00CC0020UL);
        surface->vtable->releaseDC(surface, image.destination);
    }
    DeleteDC(image.source);
    return image.result;
}

long ReloadSurfaceBitmap(DirectDrawSurface* surface, const char* name)
{
    struct {
        void* handle;
        long result;
    } bitmap;
    bitmap.handle = LoadImageA(GetModuleHandleA(0), name, 0, 0, 0, 0x2000);
    if (!bitmap.handle) {
        bitmap.handle = LoadImageA(0, name, 0, 0, 0, 0x2010);
    }
    if (!bitmap.handle) {
        OutputDebugStringA(missingBitmapMessage);
        return (long)0x80004005UL;
    }
    bitmap.result = CopyBitmapToSurface(surface, bitmap.handle, 0, 0, 0, 0);
    if (bitmap.result) {
        OutputDebugStringA(bitmapCopyFailedMessage);
    }
    DeleteObject(bitmap.handle);
    return bitmap.result;
}

void InspectDriverCaps(DriverCaps*)
{
}

void InspectSurfaceCaps(unsigned long*)
{
}

long DDVideo::Open(void* owner, unsigned long preferredFlags, unsigned long fallbackFlags, unsigned long cooperation)
{
    struct {
        void* outer;
        long result;
        unsigned long enumFlags;
        DisplayAdapterId* identifier;
    } open;
    open.identifier = 0;
    open.outer = 0;
    window = owner;
    open.result = DirectDrawEnumerateA(CollectAdapter, this);
    if (open.result < 0) {
        return open.result;
    }
    selectedAdapter = SelectAdapter(preferredFlags, fallbackFlags);
    if (selectedAdapter < 0) {
        return (long)0x887600FFUL;
    }
    open.identifier = displayEntries[selectedAdapter].identifier;
    open.result = DirectDrawCreate(open.identifier, &rootDevice, open.outer);
    if (open.result < 0) {
        return open.result;
    }
    open.result = rootDevice->vtable->queryInterface(rootDevice, deviceInterfaceId, &displayDevice);
    if (open.result < 0) {
        return open.result;
    }
    open.enumFlags = 0;
    displayDevice->vtable->enumDisplayModes(displayDevice, open.enumFlags, 0, this, CollectDisplayMode);
    open.result = displayDevice->vtable->setCooperativeLevel(displayDevice, window, cooperation);
    if (open.result < 0) {
        return open.result;
    }
    if (cooperation & 1) {
        requireEnumeratedMode = 1;
    } else {
        requireEnumeratedMode = 0;
    }
    return 0;
}

int __stdcall DDVideo::CollectAdapter(const DisplayAdapterId* identifier, const char* description,
    const char* driver, void* context)
{
    struct {
        DriverCaps emulation;
        DirectDrawDevice* device;
        int length;
        DDVideo* video;
        DriverCaps hardware;
        DisplayEntry* entry;
    } adapter;
    adapter.video = (DDVideo*)context;
    if (DirectDrawCreate(identifier, &adapter.device, 0) < 0) {
        return 1;
    }
    memset(&adapter.hardware, 0, sizeof(adapter.hardware));
    adapter.hardware.size = sizeof(adapter.hardware);
    memset(&adapter.emulation, 0, sizeof(adapter.emulation));
    adapter.emulation.size = sizeof(adapter.emulation);
    if (adapter.device->vtable->getCaps(adapter.device, &adapter.hardware, &adapter.emulation) < 0) {
        adapter.device->vtable->release(adapter.device);
        return 1;
    }
    adapter.entry = &adapter.video->displayEntries[adapter.video->displayEntryCount];
    if (identifier) {
        adapter.entry->identifier = new DisplayAdapterId;
        *adapter.entry->identifier = *identifier;
    } else {
        adapter.entry->identifier = 0;
    }
    adapter.length = strlen(driver);
    if (adapter.length >= (int)sizeof(adapter.entry->driver)) {
        adapter.length = sizeof(adapter.entry->driver) - 1;
    }
    strncpy(adapter.entry->driver, driver, adapter.length);
    adapter.entry->driver[adapter.length] = 0;
    adapter.length = strlen(description);
    if (adapter.length >= (int)sizeof(adapter.entry->description)) {
        adapter.length = sizeof(adapter.entry->description) - 1;
    }
    strncpy(adapter.entry->description, description, adapter.length);
    adapter.entry->description[adapter.length] = 0;
    adapter.entry->hardware = adapter.hardware;
    adapter.entry->emulation = adapter.emulation;
    InspectDriverCaps(&adapter.hardware);
    adapter.device->vtable->release(adapter.device);
    ++adapter.video->displayEntryCount;
    if (adapter.video->displayEntryCount == 5) {
        return 0;
    }
    return 1;
}

int DDVideo::SelectAdapter(unsigned long preferredFlags, unsigned long fallbackFlags)
{
    struct {
        int preferredMatch;
        int preferred;
        int index;
        int fallbackMatch;
        int selected;
        int fallback;
        DisplayEntry* entry;
        int primary;
    } adapter;
    adapter.selected = -1;
    adapter.fallbackMatch = 0;
    adapter.preferred = -1;
    adapter.fallback = -1;
    adapter.primary = -1;
    for (adapter.index = 0; (displayEntryCount & -1) > adapter.index; ++adapter.index) {
        adapter.entry = &displayEntries[adapter.index];
        if (!adapter.entry->identifier) {
            adapter.primary = adapter.index;
        }
        adapter.preferredMatch = 0;
        if ((preferredFlags & 1) && adapter.preferredMatch != -1) {
            if (!adapter.entry->identifier) {
                adapter.preferredMatch = 1;
            } else {
                adapter.preferredMatch = -1;
            }
        }
        if ((preferredFlags & 0x10) && adapter.preferredMatch != -1) {
            if (adapter.entry->hardware.caps & 1) {
                adapter.preferredMatch = 1;
            } else {
                adapter.preferredMatch = -1;
            }
        }
        if ((preferredFlags & 0x100) && adapter.preferredMatch != -1) {
            if (!_stricmp(adapter.entry->driver, preferred3dfxDriver) ||
                !_stricmp(adapter.entry->driver, preferredRenditionDriver)) {
                adapter.preferredMatch = 1;
            } else {
                adapter.preferredMatch = -1;
            }
        }
        if (adapter.preferredMatch == 1) {
            adapter.preferred = adapter.index;
            break;
        }
        if (adapter.fallback == -1) {
            if ((fallbackFlags & 1) && adapter.fallbackMatch != -1) {
                if (!adapter.entry->identifier) {
                    adapter.fallbackMatch = 1;
                    adapter.fallback = adapter.index;
                } else {
                    adapter.fallbackMatch = -1;
                    adapter.fallback = -1;
                }
            }
            if ((fallbackFlags & 0x10) && adapter.fallbackMatch != -1) {
                if (adapter.entry->hardware.caps & 1) {
                    adapter.fallbackMatch = 1;
                    adapter.fallback = adapter.index;
                } else {
                    adapter.fallbackMatch = -1;
                    adapter.fallback = -1;
                }
            }
        }
    }
    if (adapter.preferred != -1) {
        adapter.selected = adapter.preferred;
    } else if (adapter.fallback != -1) {
        adapter.selected = adapter.fallback;
    } else if (!fallbackFlags) {
        adapter.selected = adapter.primary;
    } else {
        return -1;
    }
    return adapter.selected;
}

long DDVideo::CreateStandardSurface(SurfaceDescription* description, DirectDrawSurface** value, void* outer)
{
    if (!displayDevice) {
        return (long)0x800401F0UL;
    }
    long result = displayDevice->vtable->createSurface(displayDevice, description, value, outer);
    return result;
}

int Canvas::SetRasterMode(int mode, int parameter)
{
    struct RasterRequest {
        int pixelBits;
        void* generated;
        unsigned int key;
        int pixelBytes;
        int index;
        RasterFlags flags;
        int unused;
        int previous;
    } request;
    request.unused = 0;
    request.previous = rasterFlags.bits.mode;
    request.flags.value = rasterFlags.value;
    if (parameter >= 0 && (mode == 5 || mode == 13 || mode == 7 || mode == 10 || mode == 14)) {
        rasterParameter = parameter;
    }
    // Narrow the incoming mode to a word before inserting its four-bit field.
    request.flags.bits.mode = (mode % 0x10000U) & 0x0F;
    rasterKernel = 0;
    if (!request.flags.bits.generated) {
        if (rasterCache[request.flags.value]) {
            rasterKernel = rasterCache[request.flags.value];
        }
    } else {
        request.pixelBytes = (bitsPerPixel + 1) >> 3;
        if (bitsPerPixel > 16) {
            ++request.pixelBytes;
        }
        if (bitsPerPixel > 15) {
            ++request.pixelBytes;
        }
        rasterFlags.bits.pixelBytes = request.pixelBytes;
        for (request.index = 0; (rasterCacheCount & -1) > request.index; ++request.index) {
            if (rasterCacheKeys[request.index] == request.flags.value) {
                rasterKernel = rasterCacheKernels[request.index];
            }
        }
    }
    if (!rasterKernel) {
        EnterCriticalSection(rasterCacheLock);
        request.key = request.flags.value;
        request.pixelBits = bitsPerPixel;
        // The original renderer builder takes the key in EAX and the bit depth in EDX.
        __asm {
            pushad
            mov eax, request.key
            mov edx, request.pixelBits
            call BuildRasterKernel
            mov request.generated, eax
            popad
        }
        if (!request.flags.bits.generated) {
            rasterKernel = request.generated;
            rasterCache[request.flags.value] = rasterKernel;
        } else {
            rasterCacheKeys[rasterCacheCount] = request.flags.value;
            rasterKernel = request.generated;
            rasterCacheKernels[rasterCacheCount] = rasterKernel;
            ++rasterCacheCount;
        }
        LeaveCriticalSection(rasterCacheLock);
    }
    request.flags.bits.pixelBytes = 0;
    rasterFlags.value = request.flags.value;
    return request.previous;
}

long DDVideo::CreatePrimarySurface(DirectDrawSurface** value, unsigned long options)
{
    struct {
        unsigned long backCaps;
        long result;
        SurfaceDescription description;
    } request;
    if (!displayDevice) {
        return (long)0x800401F0UL;
    }
    request.description.size = sizeof(request.description);
    request.description.flags = 1;
    request.description.caps = 0x200;
    if (options & 1) {
        request.description.flags |= 0x20;
        request.description.caps |= 0x18;
        request.description.backBufferCount = 1;
    }
    if (options & 0x10) {
        request.description.caps |= 0x2000;
    }
    request.result = displayDevice->vtable->createSurface(displayDevice, &request.description, &surface, 0);
    if (request.result) {
        return request.result;
    }
    request.result = surface->vtable->lock(surface, 0, &request.description, 1, 0);
    if (!request.result) {
        primaryPixels = request.description.pixels;
        surface->vtable->unlock(surface, 0);
    }
    if (options & 1) {
        request.backCaps = 4;
        request.result = surface->vtable->getAttachedSurface(surface, &request.backCaps, &backBuffer);
        request.result = backBuffer->vtable->getDescription(backBuffer, &request.description);
        if (request.result) {
            return request.result;
        }
        if (request.description.caps & 0x4000) {
            backBufferInVideoMemory = 1;
        } else {
            backBufferInVideoMemory = 0;
        }
        request.result = backBuffer->vtable->lock(backBuffer, 0, &request.description, 1, 0);
        if (!request.result) {
            backBufferPixels = request.description.pixels;
            backBuffer->vtable->unlock(backBuffer, 0);
        }
    }
    if (value) {
        *value = surface;
    }
    request.result = ReadPixelFormat();
    return request.result;
}

long DDVideo::CreateAuxiliarySurface(unsigned long depth, unsigned long width, unsigned long height,
    unsigned long caps, DirectDrawSurface** value)
{
    struct {
        long result;
        SurfaceDescription description;
    } request;
    if (auxiliarySurface) {
        return 0;
    }
    memset(&request.description, 0, sizeof(request.description));
    request.description.size = sizeof(request.description);
    request.description.flags = 0x47;
    request.description.caps = 0x20000;
    request.description.height = height;
    request.description.width = width;
    request.description.caps |= caps;
    request.description.zBufferBitDepth = depth;
    request.result = CreateStandardSurface(&request.description, &auxiliarySurface, 0);
    if (request.result) {
        return request.result;
    }
    memset(&request.description, 0, sizeof(request.description));
    request.description.size = sizeof(request.description);
    request.result = auxiliarySurface->vtable->getDescription(auxiliarySurface, &request.description);
    if (request.result) {
        if (auxiliarySurface) {
            auxiliarySurface->vtable->release(auxiliarySurface);
            auxiliarySurface = 0;
        }
        return request.result;
    }
    if (request.description.caps & 0x4000) {
        auxiliaryInVideoMemory = 1;
    } else {
        auxiliaryInVideoMemory = 0;
    }
    if ((caps & 0x4000) && !auxiliaryInVideoMemory) {
        if (auxiliarySurface) {
            auxiliarySurface->vtable->release(auxiliarySurface);
            auxiliarySurface = 0;
        }
        return (long)0x8876017CUL;
    }
    request.result = backBuffer->vtable->addAttachedSurface(backBuffer, auxiliarySurface);
    if (request.result) {
        if (auxiliarySurface) {
            auxiliarySurface->vtable->release(auxiliarySurface);
            auxiliarySurface = 0;
        }
        return request.result;
    }
    if (value) {
        *value = auxiliarySurface;
    }
    return request.result;
}

long DDVideo::CreateMipmappedTexture(DirectDrawSurface** value, SurfaceDescription* description, unsigned long levels)
{
    if (!value || !description) {
        return (long)0x80070057UL;
    }
    if (!(displayEntries[selectedAdapter].hardware.surfaceCaps & 0x400000)) {
        return (long)0x80004001UL;
    }
    description->flags |= 0x20001;
    description->caps |= 0x401008;
    description->mipMapCount = levels;
    long result = CreateStandardSurface(description, value, 0);
    if (result) {
        return result;
    }
    return 0;
}

long DDVideo::CreateMipmappedTextureFromMemory(DirectDrawSurface** value, SurfaceDescription* description, unsigned long levels)
{
    if (!value || !description) {
        return (long)0x80070057UL;
    }
    if (!(displayEntries[selectedAdapter].hardware.surfaceCaps & 0x400000)) {
        return (long)0x80004001UL;
    }
    description->flags |= 0x20001;
    description->caps |= 0x401008;
    description->mipMapCount = levels;
    long result = CreateSurface(description, value, 0);
    if (result) {
        return result;
    }
    return 0;
}

long DDVideo::CreateSurface(SurfaceDescription* description, DirectDrawSurface** value, void* outer)
{
    struct {
        long result;
        SurfaceDescription working;
        DirectDrawSurface* created;
    } request;
    if (!displayDevice) {
        return (long)0x800401F0UL;
    }
    request.working = *description;
    request.working.width = 1;
    request.working.height = 1;
    request.result = displayDevice->vtable->createSurface(displayDevice, &request.working, &request.created, outer);
    if (request.result) {
        return request.result;
    }
    request.result = request.created->vtable->queryInterface(request.created, surfaceInterfaceId, value);
    if (request.result) {
        if (request.created) {
            request.created->vtable->release(request.created);
            request.created = 0;
        }
        return request.result;
    }
    memset(&request.working, 0, sizeof(request.working));
    request.working.size = sizeof(request.working);
    request.working.flags = 0x180E;
    request.working.width = description->width;
    request.working.height = description->height;
    request.working.pitch = description->pitch;
    request.working.pixels = description->pixels;
    request.working.format = description->format;
    request.result = (*value)->vtable->setDescription(*value, &request.working, 0);
    if (request.result) {
        if (*value) {
            (*value)->vtable->release(*value);
            *value = 0;
        }
        return request.result;
    }
    return 0;
}

int __stdcall DDVideo::CollectDisplayMode(SurfaceDescription* description, void* context)
{
    struct {
        DisplayMode* mode;
        DDVideo* video;
    } state;
    state.video = (DDVideo*)context;
    if (description->format.bitsPerPixel < 15) {
        return 1;
    }
    state.mode = &state.video->displayModes[state.video->displayModeCount];
    state.mode->width = description->width;
    state.mode->height = description->height;
    state.mode->bitsPerPixel = description->format.bitsPerPixel;
    ++state.video->displayModeCount;
    if (state.video->displayModeCount == 40) {
        return 0;
    } else {
        return 1;
    }
}

unsigned long DDVideo::RedMask()
{
    return redMask;
}

long DDVideo::ReadPixelFormat()
{
    struct {
        int bit;
        long result;
        SurfacePixelFormat format;
    } request;
    if (!surface) {
        return (long)0x800401F0UL;
    }
    request.format.size = sizeof(request.format);
    request.result = surface->vtable->getPixelFormat(surface, &request.format);
    // The retail binary retains branches for an empty status dispatch.
    switch (request.result) {
        case 0: break;
        case (long)0x80004005UL: break;
        default: break;
    }
    colorBits = request.format.bitsPerPixel;
    if (colorBits == 16) {
        redBits = 0;
        blueBits = 0;
        greenBits = 0;
        redMask = request.format.redMask;
        blueMask = request.format.blueMask;
        greenMask = request.format.greenMask;
        // A separate load preserves the retail RGB bit-count instructions.
        for (request.bit = 0; request.bit < 16; ++request.bit) {
            redBits = (redMask & 1) + reinterpret_cast<volatile long&>(redBits);
            blueBits = (blueMask & 1) + reinterpret_cast<volatile long&>(blueBits);
            greenBits = (greenMask & 1) + reinterpret_cast<volatile long&>(greenBits);
            redMask >>= 1;
            blueMask >>= 1;
            greenMask >>= 1;
        }
        colorBits = redBits + greenBits + blueBits;
        redMask = request.format.redMask;
        blueMask = request.format.blueMask;
        greenMask = request.format.greenMask;
    }
    return request.result;
}

unsigned long DDVideo::GreenMask()
{
    return greenMask;
}

unsigned long DDVideo::BlueMask()
{
    return blueMask;
}

DDVideo::DDVideo()
{
    rootDevice = 0;
    displayDevice = 0;
    surface = 0;
    backBuffer = 0;
    auxiliarySurface = 0;
    requireEnumeratedMode = 0;
    displayEntryCount = 0;
    selectedAdapter = 0;
    displayModeCount = 0;
    displayModeIndex = 0;
    colorBits = 0;
    redBits = 0;
    blueBits = 0;
    greenBits = 0;
    redMask = 0;
    blueMask = 0;
    greenMask = 0;
    unknown1A7A = 0;
    primaryPixels = 0;
    backBufferPixels = 0;
    flipProbed = 0;
}

DDVideo::~DDVideo()
{
    ReleaseDisplay();
}

long DDVideo::SetCooperativeLevel(unsigned long flags)
{
    if (!displayDevice) {
        return (long)0x800401F0UL;
    }
    long result = displayDevice->vtable->setCooperativeLevel(displayDevice, window, flags);
    if (result < 0) {
        return result;
    }
    return 0;
}

long DDVideo::SetDisplayMode(unsigned long width, unsigned long height, unsigned long bitsPerPixel,
    unsigned long refreshRate, unsigned long flags)
{
    struct {
        int index;
        DisplayMode* mode;
        int found;
        long result;
    } request;
    request.mode = displayModes;
    request.found = 0;
    if (!displayDevice) {
        return (long)0x800401F0UL;
    }
    if (requireEnumeratedMode == 1) {
        for (request.index = 0; request.index < displayModeCount; ++request.index) {
            if (request.mode->width == width && request.mode->height == height &&
                request.mode->bitsPerPixel == bitsPerPixel) {
                request.found = 1;
                break;
            }
            ++request.mode;
        }
        if (!request.found) {
            return (long)0x88760078UL;
        }
        displayModeIndex = request.index;
    }
    request.result = displayDevice->vtable->setDisplayMode(displayDevice, width, height,
        bitsPerPixel, refreshRate, flags);
    return request.result;
}

long DDVideo::GetRootDevice(DirectDrawDevice** value)
{
    if (!rootDevice) {
        return (long)0x800401F0UL;
    }
    *value = rootDevice;
    return 0;
}

long DDVideo::GetDisplayDevice(DirectDrawDevice** value)
{
    if (!value) {
        return (long)0x80070057UL;
    }
    if (!displayDevice) {
        return (long)0x800401F0UL;
    }
    *value = displayDevice;
    return 0;
}

long DDVideo::GetGdiSurface(DirectDrawSurface** value)
{
    long result = displayDevice->vtable->getGdiSurface(displayDevice, value);
    return result;
}

long DDVideo::GetAvailableVideoMemory(unsigned long* caps, unsigned long* total, unsigned long* free)
{
    struct {
        long result;
        unsigned long total;
        unsigned long free;
    } memory;
    memory.total = 0;
    memory.free = 0;
    if (!caps) {
        return (long)0x80070057UL;
    }
    memory.result = displayDevice->vtable->getAvailableVideoMemory(displayDevice, caps, &memory.total, &memory.free);
    if (total) {
        *total = memory.total;
    }
    if (free) {
        *free = memory.free;
    }
    return memory.result;
}

long DDVideo::PrimarySurfacePitch()
{
    if (!surface) {
        return 1;
    }
    SurfaceDescription description;
    description.size = sizeof(description);
    description.flags = 6;
    surface->vtable->getDescription(surface, &description);
    return description.pitch;
}

long DDVideo::FillSurface(DirectDrawSurface* target)
{
    struct {
        unsigned long pixelBytes;
        unsigned long row;
        unsigned long rowBytes;
        char* pixels;
        SurfaceDescription description;
    } fill;
    if (!target) {
        return 1;
    }
    fill.description.size = sizeof(fill.description);
    fill.description.flags = 6;
    target->vtable->getDescription(target, &fill.description);
    if (fill.description.pixels) {
        target->vtable->lock(target, 0, &fill.description, 0, 0);
        fill.pixelBytes = fill.description.format.bitsPerPixel >> 3;
        fill.rowBytes = fill.description.width * fill.pixelBytes;
        fill.pixels = (char*)fill.description.pixels;
        for (fill.row = 0; fill.row < fill.description.height; ++fill.row) {
            memset(fill.pixels, 0x7F, fill.rowBytes);
            fill.pixels += fill.description.pitch;
        }
        target->vtable->unlock(target, 0);
    }
    return 0;
}

long DDVideo::ProbeFlippedPointers()
{
    struct {
        long result;
        void* primary;
        void* back;
        SurfaceDescription description;
    } lock;
    lock.description.size = sizeof(lock.description);
    lock.result = surface->vtable->lock(surface, 0, &lock.description, 1, 0);
    if (!lock.result) {
        lock.primary = lock.description.pixels;
        surface->vtable->unlock(surface, 0);
    }
    if (backBuffer) {
        lock.result = backBuffer->vtable->lock(backBuffer, 0, &lock.description, 1, 0);
        if (!lock.result) {
            lock.back = lock.description.pixels;
            backBuffer->vtable->unlock(backBuffer, 0);
        }
    }
    if (primaryPixels == lock.primary && backBufferPixels == lock.back) {
        swapPixelPointers = 0;
    } else {
        swapPixelPointers = 1;
    }
    flipProbed = 1;
    return lock.result;
}

long DDVideo::Flip(unsigned long flags)
{
    struct {
        long result;
        void* previousBack;
    } flip;
    flip.result = surface->vtable->flip(surface, 0, flags);
    if (!flipProbed) {
        ProbeFlippedPointers();
    }
    if (!flip.result && swapPixelPointers) {
        flip.previousBack = backBufferPixels;
        backBufferPixels = primaryPixels;
        primaryPixels = flip.previousBack;
    }
    return flip.result;
}

long DDVideo::FlipToGdi(unsigned long flags)
{
    struct {
        long result;
        SurfaceDescription description;
        void* previousBack;
        DirectDrawSurface* gdi;
    } flip;
    flip.gdi = 0;
    flip.description.size = sizeof(flip.description);
    flip.result = GetGdiSurface(&flip.gdi);
    if (!flip.result && ((unsigned long)surface & ~0UL) != (unsigned long)flip.gdi) {
        flip.result = surface->vtable->flip(surface, 0, flags);
        if (!flipProbed) {
            ProbeFlippedPointers();
        }
        if (!flip.result && swapPixelPointers) {
            flip.previousBack = backBufferPixels;
            backBufferPixels = primaryPixels;
            primaryPixels = flip.previousBack;
        }
    }
    return flip.result;
}

long DDVideo::ApplyDisplayMode()
{
    if (!displayDevice) {
        return (long)0x800401F0UL;
    }
    struct {
        unsigned long flags;
        long result;
        DisplayMode* mode;
        unsigned long refreshRate;
    } request;
    request.refreshRate = 0;
    request.flags = 0;
    request.mode = &displayModes[displayModeIndex];
    request.result = displayDevice->vtable->setDisplayMode(displayDevice,
        request.mode->width, request.mode->height, request.mode->bitsPerPixel,
        request.refreshRate, request.flags);
    return request.result;
}

void DDVideo::ReleaseDisplay()
{
    if (rootDevice) {
        if (displayDevice) {
            if (surface) {
                if (surface) {
                    surface->vtable->release(surface);
                    surface = 0;
                }
            }
            if (auxiliarySurface) {
                if (auxiliarySurface) {
                    auxiliarySurface->vtable->release(auxiliarySurface);
                    auxiliarySurface = 0;
                }
            }
            if (displayDevice) {
                displayDevice->vtable->release(displayDevice);
                displayDevice = 0;
            }
        }
        if (rootDevice) {
            rootDevice->vtable->release(rootDevice);
            rootDevice = 0;
        }
    }
    for (int i = 0; i < displayEntryCount; ++i) {
        if (displayEntries[i].identifier) {
            delete displayEntries[i].identifier;
            displayEntries[i].identifier = 0;
        }
    }
    displayEntryCount = 0;
    displayModeCount = 0;
}

long DDVideo::GetBackBuffer(DirectDrawSurface** value)
{
    if (!value) {
        return (long)0x80070057UL;
    }
    struct {
        long result;
        unsigned long caps;
    } request;
    request.caps = 4;
    request.result = surface->vtable->getAttachedSurface(surface, &request.caps, &backBuffer);
    *value = backBuffer;
    return 0;
}

long DDVideo::GetAuxiliarySurface(DirectDrawSurface** value)
{
    if (!value) {
        return (long)0x80070057UL;
    }
    *value = auxiliarySurface;
    return 0;
}

long DDVideo::RefreshSurfacePointers()
{
    struct {
        long result;
        SurfaceDescription description;
    } lock;
    lock.description.size = sizeof(lock.description);
    lock.result = surface->vtable->lock(surface, 0, &lock.description, 1, 0);
    if (!lock.result) {
        primaryPixels = lock.description.pixels;
        surface->vtable->unlock(surface, 0);
    }
    if (backBuffer) {
        lock.result = backBuffer->vtable->lock(backBuffer, 0, &lock.description, 1, 0);
        if (!lock.result) {
            backBufferPixels = lock.description.pixels;
            backBuffer->vtable->unlock(backBuffer, 0);
        }
    }
    return lock.result;
}

long DDVideo::RestorePrimarySurface()
{
    enum { SurfaceLost = (long)0x887601C2UL, SurfaceAlreadyAttached = (long)0x8876019AUL };
    struct {
        DirectDrawSurface* back;
        DirectDrawSurface* auxiliary;
        SurfaceDescription description;
        long result;
    } refresh;
    if (!surface) {
        return (long)0x800401F0UL;
    }
    if (surface->vtable->isLost(surface) == SurfaceLost) {
        refresh.result = surface->vtable->restore(surface);
        if (refresh.result) {
            return refresh.result;
        }
    }
    if (auxiliarySurface && auxiliarySurface->vtable->isLost(auxiliarySurface) == SurfaceLost) {
        refresh.result = auxiliarySurface->vtable->restore(auxiliarySurface);
        if (refresh.result) {
            return refresh.result;
        }
        refresh.description.size = sizeof(refresh.description);
        GetBackBuffer(&refresh.back);
        GetAuxiliarySurface(&refresh.auxiliary);
        refresh.result = refresh.back->vtable->addAttachedSurface(refresh.back, refresh.auxiliary);
        if (refresh.result && refresh.result != SurfaceAlreadyAttached) {
            return refresh.result;
        }
    }
    RefreshSurfacePointers();
    return 0;
}

long DDVideo::GetSurface(DirectDrawSurface** value)
{
    if (!value) {
        return (long)0x80070057UL;
    }
    *value = surface;
    return 0;
}

struct MediaRect;

extern "C" {
    __declspec(dllimport) int __stdcall RedrawWindow(void* window, const MediaRect* rectangle,
        void* region, unsigned int flags);
    __declspec(dllimport) int __stdcall DestroyWindow(void* window);
    __declspec(dllimport) int __stdcall MessageBoxA(void* window, const char* message,
        const char* title, unsigned int type);
    __declspec(dllimport) int __stdcall LoadStringA(void* instance, unsigned int id, char* buffer, int length);
}

extern DDVideo* primaryDisplay;
extern void* gameInstance;
char gameWindowTitle[] = "Tex Murphy: Overseer";

long RestoreGameDisplay()
{
    long result = primaryDisplay->RestorePrimarySurface();
    return result;
}

void ReleaseGameDisplay()
{
    enum { Invalidate = 0x1, Erase = 0x4, AllChildren = 0x80 };
    primaryDisplay->ReleaseDisplay();
    RedrawWindow(0, 0, 0, Invalidate | Erase | AllChildren);
}

int ReportDisplayStartupFailure(void* window)
{
    char message[256];
    ReleaseGameDisplay();
    LoadStringA(gameInstance, 0x3E81, message, sizeof(message));
    MessageBoxA(window, message, gameWindowTitle, 0);
    DestroyWindow(window);
    return 0;
}

struct CanvasCriticalSection {
    unsigned char storage[24];
};

extern CanvasCriticalSection canvasStateLock;
extern int canvasStateDepth;
// The retail stack reserves 296 bytes per snapshot and copies the 248-byte canvas.
struct CanvasState {
    Canvas canvas;
    unsigned char reserved[0x30];
};

extern CanvasState canvasStateStack[8];

typedef char CanvasSize[(sizeof(Canvas) == 0xF8) ? 1 : -1];

void Canvas::PushState()
{
    EnterCriticalSection(&canvasStateLock);
    if (canvasStateDepth > 7) {
        LeaveCriticalSection(&canvasStateLock);
        return;
    }
    ++canvasStateDepth;
    canvasStateStack[canvasStateDepth - 1].canvas = *this;
    LeaveCriticalSection(&canvasStateLock);
}

void Canvas::PopState()
{
    EnterCriticalSection(&canvasStateLock);
    if (!canvasStateDepth) {
        LeaveCriticalSection(&canvasStateLock);
        return;
    }
    *this = canvasStateStack[canvasStateDepth - 1].canvas;
    --canvasStateDepth;
    LeaveCriticalSection(&canvasStateLock);
}

extern "C" void __cdecl RebaseCanvasPointers(void* currentPixels, void* cachedPixels);



void Canvas::UnlockSurface(SurfaceDescription* description)
{
    if (!surfaceState)
        return;
    if (!surfaceState->lockCount)
        return;
    --surfaceState->lockCount;
    if (!surfaceState->lockCount && drawingSurface)
        drawingSurface->vtable->unlock(drawingSurface, description);
}

class CursorPresentation {
public:
    void ResumeDrawing();
    void SuspendDrawing(int update);
};

void WinMan::EndPaint()
{
    FinishCanvasPaint();
    cursor->ResumeDrawing();
}

int Canvas::LockSurface(SurfaceDescription* description)
{
    int locked = 1;
    if (!drawingSurface || !surfaceState || !surfaceState->lockEnabled)
        return 1;
    if (!surfaceState->lockCount) {
        if (!drawingSurface->vtable->lock(drawingSurface, 0, description, 1, 0)) {
            if (surfacePixels != description->pixels)
                RebaseCanvasPointers(description->pixels, surfacePixels);
        } else {
            locked = 0;
        }
    }
    ++surfaceState->lockCount;
    return locked;
}

void WinMan::StopPaint()
{
    FinishCanvasPaint();
}

AAFont* WinMan::GetDlgFont()
{
    return dialogFont;
}

extern void** canvasPointerSlots[800];
extern int canvasPointerSlotsUsed;
extern int canvasPointerSlotsFree;

extern "C" void __cdecl RebaseCanvasPointers(void* replacement, void* previous)
{
    int index = 0;
    for (index = 0; index < (canvasPointerSlotsUsed & ~0); ++index) {
        if (canvasPointerSlots[index] && *canvasPointerSlots[index] == previous)
            *canvasPointerSlots[index] = replacement;
    }
}

extern "C" void __cdecl RegisterCanvasPointers(void** slot)
{
    if (canvasPointerSlotsFree) {
        for (int index = 0; index < (canvasPointerSlotsUsed & ~0); ++index) {
            if (!canvasPointerSlots[index]) {
                canvasPointerSlots[index] = slot;
                --canvasPointerSlotsFree;
                break;
            }
        }
    } else {
        if (canvasPointerSlotsUsed + 1 >= 800) {
            __asm int 3
        }
        canvasPointerSlots[canvasPointerSlotsUsed] = slot;
        ++canvasPointerSlotsUsed;
    }
}

extern "C" void __cdecl UnregisterCanvasPointers(void** slot)
{
    for (int index = 0; index < (canvasPointerSlotsUsed & ~0); ++index) {
        if (canvasPointerSlots[index] == slot) {
            canvasPointerSlots[index] = 0;
            ++canvasPointerSlotsFree;
            break;
        }
    }
}

extern DirectDrawSurface** drawingSurfaceSlots[800];
extern int drawingSurfaceSlotsUsed;
extern int drawingSurfaceSlotsFree;

extern "C" void __cdecl ReplaceDrawingSurfaces(DirectDrawSurface* replacement, DirectDrawSurface* previous)
{
    int index = 0;
    for (index = 0; index < (drawingSurfaceSlotsUsed & ~0); ++index) {
        if (drawingSurfaceSlots[index] && *drawingSurfaceSlots[index] == previous)
            *drawingSurfaceSlots[index] = replacement;
    }
}

extern "C" void __cdecl RegisterDrawingSurfaces(DirectDrawSurface** slot)
{
    if (drawingSurfaceSlotsFree) {
        for (int index = 0; index < (drawingSurfaceSlotsUsed & ~0); ++index) {
            if (!drawingSurfaceSlots[index]) {
                drawingSurfaceSlots[index] = slot;
                --drawingSurfaceSlotsFree;
                break;
            }
        }
    } else {
        if (drawingSurfaceSlotsUsed + 1 >= 800) {
            __asm int 3
        }
        drawingSurfaceSlots[drawingSurfaceSlotsUsed] = slot;
        ++drawingSurfaceSlotsUsed;
    }
}

extern "C" void __cdecl UnregisterDrawingSurfaces(DirectDrawSurface** slot)
{
    for (int index = 0; index < (drawingSurfaceSlotsUsed & ~0); ++index) {
        if (drawingSurfaceSlots[index] == slot) {
            drawingSurfaceSlots[index] = 0;
            ++drawingSurfaceSlotsFree;
            break;
        }
    }
}

Canvas* WinMan::StartPaint(Window* target)
{
    Rect area;
    LockCanvasForPaint();
    screen->PushState();
    if (target) {
        Rect rootArea = root->WindowRect();
        Rect targetArea = target->WindowRect();
        Canvas::SetClip(screen, targetArea.Intersect(rootArea), 1);
    } else {
        area.Left(0);
        area.Top(0);
        area.Right(Root()->PaintWidth());
        area.Bottom(Window::PaintHeight(Root()));
        Canvas::SetClip(screen, area, 1);
    }
    screen->SetRasterMode(0, -1);
    return screen;
}

Canvas* WinMan::BeginPaint(Window* target)
{
    Rect area;
    cursor->SuspendDrawing(1);
    LockCanvasForPaint();
    screen->PushState();
    if (target) {
        Rect rootArea = root->WindowRect();
        Rect targetArea = target->WindowRect();
        Canvas::SetClip(screen, targetArea.Intersect(rootArea), 1);
    } else {
        area.Left(0);
        area.Top(0);
        area.Right(Root()->PaintWidth());
        area.Bottom(Window::PaintHeight(Root()));
        Canvas::SetClip(screen, area, 1);
    }
    screen->SetRasterMode(0, -1);
    return screen;
}

Rect Rect::Intersect(Rect area)
{
    struct {
        int x1, y1, x2, y2;
    } overlap;
    overlap.x1 = area.Left();
    overlap.x2 = area.Right();
    overlap.y1 = area.Top();
    overlap.y2 = area.Bottom();

    if ((area.right & ~0) < Left() || (area.left & ~0) > Right() ||
        (area.top & ~0) > Bottom() || (area.bottom + 0) < Top())
        return Rect(-1, -1, -1, -1, 0);

    if (left > overlap.x1)
        overlap.x1 = left;
    if (right < overlap.x2)
        overlap.x2 = right;
    if (top > overlap.y1)
        overlap.y1 = top;
    if (bottom < overlap.y2)
        overlap.y2 = bottom;
    return Rect(overlap.x1, overlap.y1, overlap.x2, overlap.y2 & ~0, 1);
}

extern "C" {
extern int rasterProductReady, rasterUsers, rasterPeakUsers;
extern unsigned char rasterProduct[256][256];
__declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void InitializeRasterProduct() {
    struct { int row, column; } cell;
    cell.row = 0;
    cell.column = 0;
    if (rasterProductReady) return;
    for (cell.row = 0; cell.row < 256; ++cell.row)
        for (cell.column = 0; cell.column < 256; ++cell.column)
            rasterProduct[cell.row][cell.column] = (unsigned char)((cell.row * cell.column) >> 8);
    rasterProductReady = 1;
}

}

struct RasterLockOwner {
    void Retain();
    void Release();
};

void RasterLockOwner::Retain() {
    if (rasterUsers > rasterPeakUsers) rasterPeakUsers = rasterUsers;
    if (!rasterUsers) {
        InitializeCriticalSection(rasterCacheLock);
        InitializeCriticalSection(&canvasStateLock);
    }
    ++rasterUsers;
}

void RasterLockOwner::Release() {
    if (!--rasterUsers) {
        DeleteCriticalSection(rasterCacheLock);
        DeleteCriticalSection(&canvasStateLock);
    }
}
