// Draw the active cursor frame while preserving the canvas color key.

class Rect {
public:
    int left;
    int top;
    int right;
    int bottom;

    Rect(int x1, int y1, int x2, int y2, int normalize)
{
    if (normalize) {
        if (x1 + 0 < x2) {
            left = x1;
            right = x2;
        } else {
            left = x2;
            right = x1;
        }
        if (y1 < y2) {
            top = y1;
            bottom = y2;
        } else {
            top = y2;
            bottom = y1;
        }
    } else {
        left = x1;
        right = x2;
        top = y1;
        bottom = y2;
    }
}

};

struct CursorKey { unsigned long value; };

class Canvas {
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
private:
    unsigned char unknown04[0x5A];
    unsigned short low : 3;
    unsigned short keyed : 1;
    unsigned short mode : 4;
    unsigned short other : 8;
    unsigned char unknown60[0x74];
    CursorKey key;
public:
    int SetRasterMode(int mode, int option);
    void RestoreKey(const CursorKey& saved) { CursorKey restore = saved; key = restore; }
    CursorKey Key() { return key; }
    void SetKey(CursorKey value) { key = value; }
    int Keyed() { return keyed; }
    int SetKeyed(int on)
    {
        int previous = keyed;
        keyed = on;
        SetRasterMode(mode, -1);
        return previous;
    }
};

class HelpSurface {
public:
    void Blit(int x, int y, Canvas* source, Rect area);
};

class MouseCursor {
    int type;
    int resource;
    int unknown08;
    Canvas* image;
    int hotX;
    int hotY;
    int width;
    int height;
    int unknown20;
    int loaded;
    unsigned char unknown28[0x110];
    int frame;
public:
    void Draw(Canvas* canvas, int x, int y);
};

// The image is a horizontal strip of frames; a negative frame offset is
// taken as its magnitude.
void MouseCursor::Draw(Canvas* canvas, int x, int y)
{
    if (loaded) {
        int frameX;
        CursorKey savedKey;
        int savedKeyed;

        savedKey = canvas->Key();
        savedKeyed = canvas->Keyed();
        frameX = frame * width;
        if (frameX < 0)
            frameX = 0 - frameX;
        canvas->SetKey(canvas->MakeKey(0xFF, 0, 0xFF));
        canvas->SetKeyed(1);
        Rect frameRect(frameX, 0, frameX + width - 1, height - 1, 1);
        ((HelpSurface*)canvas)->Blit(x - hotX, y - hotY, image, frameRect);
        canvas->SetKeyed(savedKeyed);
        canvas->RestoreKey(savedKey);
    }
}
