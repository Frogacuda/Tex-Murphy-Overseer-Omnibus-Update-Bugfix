// Small handlers from MsgBox, HScroll and ComboBox, and the mouse cursor
// image object. Class views name only the fields these bodies use.
#define RETAIL_WINDOW_DRAWING_WRAPPERS
#include "window-layout.h"

extern "C" void* __cdecl memset(void*, int, unsigned int);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memset, memcpy)

struct MediaRect {
    long left, top, right, bottom;
};

struct odstruct {
    Window* control;
    Canvas* canvas;
    Rect area;
    int type, id, index, state, data;
};

#pragma pack(push, 1)
class MsgBox : public Dialog {
    unsigned char unknownFA[0x10];
    int timeout;
public:
    virtual void OnKeyDown(int key);
    virtual void OnTimer(int id);
};

class HScroll : public Window {
    unsigned char unknown84[0x10];
    int minimum;
    int maximum;
    int position;
    unsigned char unknownA0[0x0C];
    int page;
    unsigned char unknownB0[4];
    int timing;
public:
    void SetRange(int low, int high, int span);
    int SetPos(int value);
    virtual void OnKeyDown(int key);
    virtual void OnLooseFocus(int value);
};

class ListBox {
public:
    void ShowForCombo();
    int GetCurSel();
    int GetItem(int index, char* text);
};

class ComboBox : public Window {
    Rect button;
    unsigned char unknown94[0x14];
    int pressed;
    Window* list;
    void DrawButton(Canvas* canvas, int up);
    void DrawSelection(Canvas* canvas);
public:
    virtual void OnLBDown(int x, int y);
    virtual void OnCommand(Window* control, int command);
    virtual void OnChar(int key);
    virtual void OnOwnerDraw(odstruct* draw);
    virtual void Show();
    virtual void ShowHidden();
};
#pragma pack(pop)

void MsgBox::OnKeyDown(int key)
{
    if (key != 0x1B || GetDlgItem(2))
        Dialog::OnKeyDown(key);
}

void MsgBox::OnTimer(int id)
{
    timeout--;
    if (timeout == 0) {
        EndDialog(2);
        windowManager->KillTimer(0, this);
        timeout = -1;
    }
}

void HScroll::OnLooseFocus(int value)
{
    if (timing) {
        windowManager->KillTimer(0, this);
        timing = 0;
    }
    Paint();
}

void ComboBox::OnChar(int key)
{
    int ch = key;

    if (key == 0x0D)
        return;
    if (key == 0x28) {
        list->Enable();
        ((ListBox*)list)->ShowForCombo();
    } else {
        Parent()->OnChar(ch);
    }
}

void ComboBox::OnOwnerDraw(odstruct* draw)
{
    draw->id = GetID();
    draw->type = 0x85;
    draw->control = this;
    Parent()->OnOwnerDraw(draw);
}

class CursorImage {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
public:
    virtual ~CursorImage();
};

struct CursorKey { unsigned long value; };

class KeyedSurface {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
public:
    virtual CursorKey MakeKey(int red, int green, int blue);
};

class MouseCursor {
    int type;
    int resource;
    int unknown08;
    CursorImage* image;
    unsigned char unknown10[0x14];
    int unknown24;
    unsigned char unknown28[8];
    int frames[0x41];
    int unknown134;
    int handle;
    void Init(int resource);
    void Build(Canvas* strip, int count, int hotX, int hotY, int width, int height, CursorKey key);
public:
    MouseCursor();
    MouseCursor(Canvas* strip, int count, int hotX, int hotY, int width, int height);
    MouseCursor(int resource);
    ~MouseCursor();
};

MouseCursor::MouseCursor()
{
    image = 0;
    resource = 0;
    type = 0;
    unknown24 = 0;
    handle = 0;
    memset(frames, 0, sizeof(frames));
}

MouseCursor::MouseCursor(int value)
{
    handle = 0;
    Init(value);
}

// An animated cursor cuts its frames from a strip keyed on magenta; a
// single-frame cursor uses the canvas as it is.
MouseCursor::MouseCursor(Canvas* strip, int count, int hotX, int hotY, int width, int height)
{
    unknown24 = 0;
    image = 0;
    handle = 0;
    if (count > 0)
        Build(strip, count, hotX, hotY, width, height, ((KeyedSurface*)strip)->MakeKey(0xFC, 0, 0xFC));
    else
        image = (CursorImage*)strip;
}

MouseCursor::~MouseCursor()
{
    if (type == 2 && image)
        delete image;
}

// Button, scrollbar and ComboBox graphics come from this holder. It owns
// either a TGA loaded from the movie resources or a canvas.
class Resource32 {
public:
    unsigned char* GetTGA(int id, int* size);
};

extern Resource32* movieResources;

struct FontArchiveFile;

class FontArchiveReader {
public:
    FontArchiveFile* Open(char* path, int mode);
    void Close(FontArchiveFile* file);
    int Read(FontArchiveFile* file, void* bytes, int length);
    int ReadMember(FontArchiveFile* archive, char* name, unsigned char** data);
};

#pragma pack(push, 1)
struct FontArchiveFileView {
    unsigned char unknown00[0x15A];
    int size;
};
#pragma pack(pop)

extern "C" FontArchiveFile* currentFontArchive;
extern "C" char* __cdecl _strupr(char*);

extern "C" FontArchiveReader* fontArchiveReader;

// Returns the last extension of a file name as four characters packed into
// a long, upper-cased, such as '.GIF' read as 0x4649472E.
unsigned long ExtensionCode(char* name)
{
    int length = 0;
    char before;
    char* scan;
    unsigned long code;

    if (!name)
        return 0;
    if (!*name)
        return 0;
    before = 0;
    scan = name;
    while (*scan) {
        if (*scan == '.' && before != '.' && scan[1] != '.')
            break;
        before = *scan;
        scan++;
    }
    code = *(unsigned long*)scan;
    while (*scan++)
        length++;
    if (length < 4)
        code &= (1 << (length << 3)) - 1;
    code &= 0xDFDFDFFF;
    return code;
}

class TGAImage {
    int width;
    int height;
    int depth;
    int paletteStart;
    int colors;
    unsigned char* palette;
    unsigned char* tga;
    CursorImage* canvas;
    int ownsTGA;
    int ownsCanvas;
    int flip;
    int type;
    void LoadText(char* text);
    void ReadTGA(char* name, char* member);
    void ReadGIF(char* name, char* member);
    CursorImage* DecodeGIF(int value, unsigned char* data);
    void BuildFromTGA(int mode, int value);
    void BuildFromText(int mode, int value);
public:
    CursorImage* GetCanvas(int mode, int value);
    TGAImage(int id);
    TGAImage(CursorImage* image);
    TGAImage(unsigned char* data, int kind);
    TGAImage(FontArchiveFile* archive, char* name, int kind);
    ~TGAImage();
    void Load(char* text);
};

TGAImage::TGAImage(int id)
{
    tga = 0;
    canvas = 0;
    ownsTGA = 0;
    ownsCanvas = 0;
    flip = 0;
    tga = movieResources->GetTGA(id, 0);
    ownsTGA = 1;
    type = 1;
}

TGAImage::TGAImage(CursorImage* image)
{
    tga = 0;
    canvas = 0;
    ownsTGA = 0;
    ownsCanvas = 0;
    flip = 0;
    canvas = image;
    type = 1;
}

TGAImage::TGAImage(unsigned char* data, int kind)
{
    tga = 0;
    canvas = 0;
    ownsTGA = 0;
    ownsCanvas = 0;
    flip = 0;
    switch (kind) {
    case 1:
        tga = data;
        break;
    }
    type = kind;
}

TGAImage::~TGAImage()
{
    if (canvas && ownsCanvas)
        delete canvas;
    if (tga && ownsTGA)
        delete tga;
}

void TGAImage::Load(char* text)
{
    switch (type) {
    case 1:
        LoadText(text);
        break;
    }
}

void ComboBox::Show()
{
    Canvas* target;

    if (style & 2)
        return;
    if (!rootWindow && !unknown10 && restore) {
        target = windowManager->BeginPaint(this);
        unknown10 = (int)target->CaptureOverlay(*(MediaRect*)&WindowRect());
        windowManager->EndPaint();
    }
    rootWindow = 1;
    Paint();
}

struct WindowStyleView {
    unsigned char unknown00[0x2C];
    unsigned long style;

    unsigned long Style() { return style; }
};

inline void SetWindowStyle(Window* window, unsigned long style)
{
    ((WindowStyleView*)window)->style = style;
}

void ComboBox::ShowHidden()
{
    Window* child;

    if (!style & 2)
        return;
    style &= ~2;
    Show();
    child = FirstChild();
    while (child) {
        SetWindowStyle(child, ((WindowStyleView*)child)->Style() & ~2);
        child = child->NextSibling();
    }
}

CursorImage* TGAImage::GetCanvas(int mode, int value)
{
    CursorImage* result;

    if (!ownsCanvas) {
        switch (type) {
        case 1:
            BuildFromTGA(mode, value);
            break;
        case 2:
            BuildFromText(mode, value);
            break;
        }
    }
    result = canvas;
    if (mode == 2) {
        canvas = 0;
        ownsCanvas = 0;
    }
    return result;
}

int HScroll::SetPos(int value)
{
    int previous = position;

    if (maximum - page < value)
        value = maximum - page;
    if (minimum > value)
        value = minimum;
    position = value;
    if (position != previous)
        Paint();
    return value;
}

void HScroll::OnKeyDown(int key)
{
    if (!IsEnabled()) {
        Parent()->OnKeyDown(key);
        return;
    }
    if (key == 0x21 || key == 0x26) {
        SetPos(position - 1);
        Parent()->OnCommand(this, 0x190);
    } else if (key == 0x22 || key == 0x28) {
        SetPos(position + 1);
        Parent()->OnCommand(this, 0x190);
    } else {
        Parent()->OnKeyDown(key);
    }
}

// A click on the arrow button drops the list down below the box.
void ComboBox::OnLBDown(int x, int y)
{
    Canvas* canvas;

    if (!IsEnabled())
        return;
    if (button.Top() > y || button.Bottom() < y)
        return;
    canvas = windowManager->BeginPaint(this);
    DrawButton(canvas, 0);
    pressed = 1;
    windowManager->EndPaint();
    list->Enable();
    ((ListBox*)list)->ShowForCombo();
    canvas = windowManager->BeginPaint(this);
    DrawButton(canvas, 1);
    pressed = 1;
    windowManager->EndPaint();
}

void ComboBox::OnCommand(Window* control, int command)
{
    char text[256];

    if (command == 0x1F4) {
        ((ListBox*)list)->GetItem(((ListBox*)list)->GetCurSel(), text);
        DrawSelection(0);
    }
    if (command == 0x1F5) {
        Parent()->OnCommand(this, 0x2BC);
        Parent()->OnCommand(this, 0x2BD);
        list->Disable();
        SetFocus();
    }
    control = 0;   // retail clears the parameter here
}

// Kind 1 is a TGA and kind 2 a GIF; kind 0 picks from the extension.
TGAImage::TGAImage(FontArchiveFile* archive, char* name, int kind)
{
    tga = 0;
    canvas = 0;
    ownsTGA = 0;
    ownsCanvas = 0;
    flip = 0;
    type = kind;
    if (type == 0) {
        switch (ExtensionCode(name)) {
        default:
            type = 1;
            break;
        case 0x4649472E:
            type = 2;
            break;
        case 0x47504A2E:
            break;
        }
    }
    switch (type) {
    case 1:
        fontArchiveReader->ReadMember(archive, name, &tga);
        ownsTGA = 1;
        break;
    case 2:
        fontArchiveReader->ReadMember(archive, name, &tga);
        ownsTGA = 1;
        break;
    default:   // emits the extra jump retail has after the cases
        break;
    }
}

// Canvas color keying: the flag sits in the canvas's raster bit field, and
// changing it reapplies the raster mode. Returns the previous setting.
struct CanvasKeying {
    unsigned char unknown00[0x5E];
    unsigned short low : 3;
    unsigned short keyed : 1;
    unsigned short mode : 4;
    unsigned short other : 8;

    int SetKeyed(int on);
};

int CanvasKeying::SetKeyed(int on)
{
    int previous = keyed;

    keyed = on;
    ((Canvas*)this)->SetRasterMode(mode, -1);
    return previous;
}

// The range runs from the smaller end to one past the larger one. The bar
// repaints only when the position, range or page size changed.
void HScroll::SetRange(int low, int high, int span)
{
    int lo = minimum;
    int peak = maximum;
    int previous = position;
    int pageBefore = page;

    if (high >= low) {
        minimum = low;
        maximum = high + 1;
    } else {
        minimum = high;
        maximum = low + 1;
    }
    if (maximum - minimum < span)
        span = maximum - minimum;
    page = span;
    if (position < minimum)
        position = minimum;
    if (maximum - page + 1 < position)
        position = maximum - page + 1;
    if (position != previous)
        Paint();
    else if (maximum != peak || minimum != lo || page != pageBefore)
        Paint();
}

// Reads a TGA from a loose file, from a member of the archive at name, or
// from the current archive. Bottom-up images (descriptor bit 5 clear) are
// marked for flipping.
void TGAImage::ReadTGA(char* name, char* member)
{
    FontArchiveFile* handle;
    FontArchiveFile* file;

    if (!member && (handle = fontArchiveReader->Open(name, 0)) != 0) {
        tga = new unsigned char[((FontArchiveFileView*)handle)->size];
        name = _strupr(name);
        fontArchiveReader->Read(handle, tga, ((FontArchiveFileView*)handle)->size);
        fontArchiveReader->Close(handle);
    } else if (member) {
        file = fontArchiveReader->Open(name, 0);
        if (!file)
            return;
        fontArchiveReader->ReadMember(file, member, &tga);
        fontArchiveReader->Close(file);
    } else {
        name = _strupr(name);
        if (currentFontArchive)
            fontArchiveReader->ReadMember(currentFontArchive, name, &tga);
    }
    ownsTGA = 1;
    if (!(tga[0x11] & 0x20))
        flip = 1;
    return;
}

struct GifScreen {
    int width;
    int height;
    int colors;
    unsigned char unknown0C[4];
    unsigned char palette[0x300];
};

extern GifScreen* gifScreen;

GifScreen* OpenGIF(unsigned char* data);
void CloseGIF();
extern void (*gifReadLine)(unsigned char* line);

// Reads a GIF the same three ways as ReadTGA, then decodes it line by line
// into an 8-bit image and takes the screen size and palette from the GIF.
void TGAImage::ReadGIF(char* name, char* member)
{
    FontArchiveFile* stream;
    FontArchiveFile* file;
    unsigned char* output;
    unsigned char* linePtr;
    int lineIndex;

    if (!member && (stream = fontArchiveReader->Open(name, 0)) != 0) {
        tga = new unsigned char[((FontArchiveFileView*)stream)->size];
        name = _strupr(name);
        fontArchiveReader->Read(stream, tga, ((FontArchiveFileView*)stream)->size);
        fontArchiveReader->Close(stream);
    } else if (member) {
        file = fontArchiveReader->Open(name, 0);
        if (!file)
            return;
        fontArchiveReader->ReadMember(file, member, &tga);
        fontArchiveReader->Close(file);
    } else {
        name = _strupr(name);
        if (currentFontArchive)
            fontArchiveReader->ReadMember(currentFontArchive, name, &tga);
    }
    if (tga) {
        gifScreen = OpenGIF(tga);
        output = new unsigned char[gifScreen->height * gifScreen->width];
        linePtr = output;
        for (lineIndex = 0; lineIndex < gifScreen->height; lineIndex++, linePtr += gifScreen->width)
            gifReadLine(linePtr);
        CloseGIF();
        delete tga;
        tga = output;
        ownsTGA = 1;
        width = gifScreen->width;
        height = gifScreen->height;
        depth = 8;
        paletteStart = 0;
        colors = gifScreen->colors;
        palette = gifScreen->palette;
    }
    return;
}

struct GifCanvasView {
    unsigned char unknown00[0x40];
    unsigned long flags;

    void ClearKeyed() { flags &= ~1; }
};

#pragma pack(push, 1)
struct TgaHeader {
    unsigned char idLength;
    unsigned char colorMapType;
    unsigned char imageType;
    unsigned short paletteStart;
    unsigned short paletteLength;
    unsigned char paletteBits;
    unsigned short originX;
    unsigned short originY;
    unsigned short width;
    unsigned short height;
    unsigned char bits;
    unsigned char descriptor;
};
#pragma pack(pop)

// Builds the canvas from the TGA in tga. Mode 2 decodes from a copy so
// the source stays intact; mode 1 makes the image own the canvas.
void TGAImage::BuildFromTGA(int mode, int value)
{
    int keyed = 0;
    unsigned char* copy;
    unsigned char* data;
    TgaHeader* fileHeader;
    int bytes;

    if (!tga)
        return;
    if (canvas)
        return;
    fileHeader = (TgaHeader*)tga;
    width = fileHeader->width;
    height = fileHeader->height;
    depth = fileHeader->bits;
    bytes = ((fileHeader->bits + 7) >> 3) * fileHeader->width * fileHeader->height;
    data = fileHeader->idLength + tga + 0x12;
    if (fileHeader->colorMapType)
        palette = data;
    else
        palette = 0;
    if (fileHeader->imageType == 0x80) {
        copy = data;
        data = new unsigned char[bytes];
        keyed = 1;
    } else {
        if (fileHeader->imageType == 1 || fileHeader->imageType == 10)
            data += (fileHeader->paletteBits * fileHeader->paletteLength + 7) >> 3;
        if (fileHeader->imageType & 8) {
            copy = data;
            data = new unsigned char[bytes];
            keyed = 1;
        }
    }
    paletteStart = fileHeader->paletteStart;
    colors = fileHeader->paletteLength;
    if (!keyed && mode == 2) {
        copy = data;
        data = new unsigned char[bytes];
        memcpy(data, copy, bytes);
        canvas = DecodeGIF(value, data);
        ((GifCanvasView*)canvas)->ClearKeyed();
    } else {
        canvas = DecodeGIF(value, data);
    }
    if (keyed)
        ((GifCanvasView*)canvas)->ClearKeyed();
    if (mode == 1)
        ownsCanvas = 1;
    return;
}

// Decodes the GIF held in tga. Mode 2 decodes from a copy so the source
// stays intact.
void TGAImage::BuildFromText(int mode, int value)
{
    int keyed = 0;
    unsigned char* copy;
    unsigned char* data;
    unsigned char* colors;
    int bytes;

    if (!tga)
        return;
    if (canvas)
        return;
    bytes = gifScreen->height * gifScreen->width;
    data = tga;
    colors = gifScreen->palette;
    if (!keyed && mode == 2) {
        copy = data;
        data = new unsigned char[bytes];
        memcpy(data, copy, bytes);
        canvas = DecodeGIF(value, data);
        ((GifCanvasView*)canvas)->ClearKeyed();
    } else {
        canvas = DecodeGIF(value, data);
    }
    if (keyed)
        ((GifCanvasView*)canvas)->ClearKeyed();
    if (mode == 1)
        ownsCanvas = 1;
    return;
}
