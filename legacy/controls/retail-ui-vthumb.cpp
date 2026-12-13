// Vertical scrollbar thumb, compiled apart from the horizontal one so the
// dead normalizing branch keeps retail's compare order.
// Scrollbar thumb graphics: both scrollbars load a TGA by resource id, copy
// it into a canvas compatible with the screen and flip it upright.
// Compiled with /GX for the TGAImage destructor's unwind entry.
#include "window-layout.h"

class ThumbCanvas {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
public:
    virtual ThumbCanvas* CreateCompatible(int width, int height);
    int unknown04;
    int width;
    int height;
    int format;
    unsigned char unknown14[0x0C];
    Rect bounds;

    int Format() { return format; }
    Rect Bounds() { return bounds; }
    int Width() { return width; }
    int Height() { return height; }
    void StretchBlit(Rect area, ThumbCanvas* source, Rect sourceArea);
};

inline Rect Upright(Rect area) { return Rect(area.left, area.bottom, area.right, area.top, 0); }

// Bits of VScroll::ownedGraphics: graphics the scrollbar loaded itself.
enum ThumbGraphicBits { OwnsThumb = 1, OwnsUpArrow = 2, OwnsTrack = 4, OwnsDownArrow = 8 };

class TGAImage {
    unsigned char unknown00[0x30];
public:
    TGAImage(int id);
    ~TGAImage();
    ThumbCanvas* GetCanvas(int mode, int value);
};


#pragma pack(push, 1)
class VScroll : public Window {
    ThumbCanvas* upGraphic;
    ThumbCanvas* trackGraphic;
    ThumbCanvas* downGraphic;
    ThumbCanvas* thumb;
    unsigned char unknown94[0x20];
    int thumbHeight;
    int thumbWidth;
    unsigned char unknownBC[0x29];
    int ownedGraphics;
    void ThumbWidth(ThumbCanvas* source) { thumbWidth = source->width; }
    void ThumbHeight(ThumbCanvas* source) { thumbHeight = source->width; }
public:
    void SetThumbTGA(int id);
};
#pragma pack(pop)

// Same as the horizontal bar; the thumb is then marked as owned so the
// destructor frees it.
void VScroll::SetThumbTGA(int id)
{
    TGAImage bitmap(id);
    ThumbCanvas* picture = bitmap.GetCanvas(1, ((ThumbCanvas*)windowManager->Screen())->Format());

    thumb = ((ThumbCanvas*)windowManager->Screen())->CreateCompatible(picture->Width(), picture->Height());
    thumb->StretchBlit(thumb->Bounds(), picture, Upright(picture->Bounds()));
    ThumbWidth(picture);
    ThumbHeight(picture);
    ownedGraphics |= OwnsThumb;
    Paint();
}
