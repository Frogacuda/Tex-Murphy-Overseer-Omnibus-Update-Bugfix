#pragma pack(1)
#if RETAIL_ROUTINE == 0x472b59
struct DrawCanvas
{
    char pad[8];
    int width;
    int Width()
    {
        return width;
    }
    void Blit(int, int, void *);
};
struct ModeControl472b59;
struct ModeGraphics
{
    char pad[28];
    DrawCanvas *current;
    DrawCanvas *Canvas()
    {
        return current;
    }
    DrawCanvas *Begin(ModeControl472b59 *);
    void End();
};
extern "C" ModeGraphics *modeGraphics;
extern "C" void ClearOverlay(DrawCanvas *);
inline void PrepareField()
{
    return;
}
struct ModeControl472b59
{
    char front[20];
    int x, y;
    char gap[0x6c];
    DrawCanvas *back;
    char p[4];
    int mode, dirty;
    int Active()
    {
        return mode != 0 ? 1 : 0;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    int Dirty()
    {
        return dirty;
    }
    char tail[0x50];
    void *image;
    void Paint();
};
void ModeControl472b59::Paint()
{
    if (Active() && Modal())
    {
        DrawCanvas *canvas = modeGraphics->Begin(this);
        ClearOverlay(canvas);
        PrepareField();
        PrepareField();
        canvas->Blit(X(), Y(), image);
        modeGraphics->End();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43d1a6
struct DrawCanvas
{
    char pad[8];
    int width;
    int Width()
    {
        return width;
    }
    void Blit(int, int, void *);
};
struct ModeControl43d1a6;
struct ModeGraphics
{
    char pad[28];
    DrawCanvas *current;
    DrawCanvas *Canvas()
    {
        return current;
    }
    DrawCanvas *Begin(ModeControl43d1a6 *);
    void End();
};
extern "C" ModeGraphics *modeGraphics;
extern "C" void ClearOverlay(DrawCanvas *);
inline void PrepareField()
{
    return;
}
struct ModeControl43d1a6
{
    char front[20];
    int x, y;
    char gap[0x6c];
    DrawCanvas *back;
    char p[4];
    int mode, dirty;
    int Active()
    {
        if (mode)
            return 1;
        return 0;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    int Dirty()
    {
        return dirty;
    }
    int Hit(int, int);
};
int ModeControl43d1a6::Hit(int x, int y)
{
    if (Modal())
    {
        int width = modeGraphics->Canvas()->Width();
        if (width == 800 && x >= 577 && x <= 799 && y >= 0 && y <= 135)
            return 1;
        if (width == 640 && x >= 462 && x <= 639 && y >= 0 && y <= 108)
            return 1;
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x438868
extern "C" int overlayX438868, overlayY438868;
struct DrawCanvas
{
    char pad[8];
    int width;
    int Width()
    {
        return width;
    }
    void Blit(int, int, void *);
};
struct ModeControl438868;
struct ModeGraphics
{
    char pad[28];
    DrawCanvas *current;
    DrawCanvas *Canvas()
    {
        return current;
    }
    DrawCanvas *Begin(ModeControl438868 *);
    void End();
};
extern "C" ModeGraphics *modeGraphics;
extern "C" void ClearOverlay(DrawCanvas *);
inline void PrepareField()
{
    return;
}
struct ModeControl438868
{
    char front[20];
    int x, y;
    char gap[0x6c];
    DrawCanvas *back;
    char p[4];
    int mode, dirty;
    int Active()
    {
        if (mode)
            return 1;
        return 0;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    int Dirty()
    {
        return dirty;
    }
    char p1[120];
    void *image;
    char p2[8];
    int dy;
    char p3[20];
    int dx1, dy1;
    void Draw(DrawCanvas *);
};
void ModeControl438868::Draw(DrawCanvas *target)
{
    if (Modal() || (Dirty() && target))
    {
        ClearOverlay(target);
        PrepareField();
        PrepareField();
        target->Blit(dx1, dy1, image);
    }
    ClearOverlay(back);
    back->Blit(overlayX438868, dy + overlayY438868, image);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43caee
extern "C" int overlayX43caee, overlayY43caee;
struct DrawCanvas
{
    char pad[8];
    int width;
    int Width()
    {
        return width;
    }
    void Blit(int, int, void *);
};
struct ModeControl43caee;
struct ModeGraphics
{
    char pad[28];
    DrawCanvas *current;
    DrawCanvas *Canvas()
    {
        return current;
    }
    DrawCanvas *Begin(ModeControl43caee *);
    void End();
};
extern "C" ModeGraphics *modeGraphics;
extern "C" void ClearOverlay(DrawCanvas *);
inline void PrepareField()
{
    return;
}
struct ModeControl43caee
{
    char front[20];
    int x, y;
    char gap[0x6c];
    DrawCanvas *back;
    char p[4];
    int mode, dirty;
    int Active()
    {
        if (mode)
            return 1;
        return 0;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int X()
    {
        return x;
    }
    int Y()
    {
        return y;
    }
    int Dirty()
    {
        return dirty;
    }
    char p1[96];
    void *image;
    char p2[8];
    int dy;
    char p3[20];
    int dx1, dy1;
    void Draw(DrawCanvas *);
};
void ModeControl43caee::Draw(DrawCanvas *target)
{
    if (target && (Modal() || Dirty()))
    {
        ClearOverlay(target);
        PrepareField();
        PrepareField();
        target->Blit(dx1, dy1, image);
    }
    ClearOverlay(back);
    back->Blit(overlayX43caee, dy + overlayY43caee, image);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x438954
struct OverlayBounds
{
    int y, x, width, height;
};
extern "C" OverlayBounds bounds438954;
struct ClipBox
{
    int left, top, right, bottom;
    ClipBox(int x1, int y1, int x2, int y2, int normalize)
    {
        if (normalize)
        {
            if (x2 * 1 > x1)
            {
                left = x1;
                right = x2;
            }
            else
            {
                left = x2;
                right = x1;
            }
            if (y1 < y2)
            {
                top = y1;
                bottom = y2;
            }
            else
            {
                top = y2;
                bottom = y1;
            }
        }
        else
        {
            left = x1;
            right = x2;
            top = y1;
            bottom = y2;
        }
    }
};
extern "C" int overlayW438954, overlayH438954;
extern "C" int overlayX438954, overlayY438954;
struct DrawCanvas
{
    char pad[8];
    int width;
    int Width()
    {
        return width;
    }
    void Blit(int, int, void *);
    void BlitRect(int, int, void *, int, int, int, int);
    void Raster(int, int);
};
struct ModeControl438954;
struct ModeGraphics
{
    char pad[28];
    DrawCanvas *current;
    DrawCanvas *Canvas()
    {
        return current;
    }
    DrawCanvas *Begin(ModeControl438954 *);
    void End();
};
extern "C" ModeGraphics *modeGraphics;
extern "C" void ClearOverlay(DrawCanvas *);
inline void PrepareField()
{
    return;
}
struct ModeControl438954
{
    char front[20];
    int x, y;
    char gap[0x68];
    void *foreground;
    DrawCanvas *back;
    char p[4];
    int mode, dirty;
    int Active()
    {
        if (mode)
            return 1;
        return 0;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int GetX()
    {
        return x;
    }
    int GetY()
    {
        return y;
    }
    int Dirty()
    {
        return dirty;
    }
    char p1[120];
    void *image;
    char p2[8];
    int dy;
    char p3[20];
    int dx1, dy1;
    void Draw(DrawCanvas *);
};
void ModeControl438954::Draw(DrawCanvas *target)
{
    ClipBox box(overlayX438954, bounds438954.y + dy, bounds438954.width + overlayX438954,
                dy + bounds438954.height + overlayY438954, 1);
    if (Modal() || (Dirty() && target))
    {
        target->Raster(0, -1);
        PrepareField();
        PrepareField();
        target->BlitRect(dx1, dy1, foreground, box.left, box.top, box.right, box.bottom);
    }
    PrepareField();
    PrepareField();
    back->BlitRect(box.left, box.top, foreground, box.left, box.top, box.right, box.bottom);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x43cbda
struct OverlayBounds
{
    int y, x, width, height;
};
extern "C" OverlayBounds bounds43cbda;
struct ClipBox
{
    int left, top, right, bottom;
    ClipBox(int x1, int y1, int x2, int y2, int normalize)
    {
        if (normalize)
        {
            if ((int)x1 * 1 < x2)
            {
                left = x1;
                right = x2;
            }
            else
            {
                left = x2;
                right = x1;
            }
            if (y1 < y2)
            {
                top = y1;
                bottom = y2;
            }
            else
            {
                top = y2;
                bottom = y1;
            }
        }
        else
        {
            left = x1;
            right = x2;
            top = y1;
            bottom = y2;
        }
    }
};
extern "C" int overlayW43cbda, overlayH43cbda;
extern "C" int overlayX43cbda, overlayY43cbda;
struct DrawCanvas
{
    char pad[8];
    int width;
    int Width()
    {
        return width;
    }
    void Blit(int, int, void *);
    void BlitRect(int, int, void *, int, int, int, int);
    void Raster(int, int);
};
struct ModeControl43cbda;
struct ModeGraphics
{
    char pad[28];
    DrawCanvas *current;
    DrawCanvas *Canvas()
    {
        return current;
    }
    DrawCanvas *Begin(ModeControl43cbda *);
    void End();
};
extern "C" ModeGraphics *modeGraphics;
extern "C" void ClearOverlay(DrawCanvas *);
inline void PrepareField()
{
    return;
}
struct ModeControl43cbda
{
    char front[20];
    int x, y;
    char gap[0x68];
    void *foreground;
    DrawCanvas *back;
    char p[4];
    int mode, dirty;
    int Active()
    {
        if (mode)
            return 1;
        return 0;
    }
    int Modal()
    {
        return (mode == 5 || mode == 6) ? 1 : 0;
    }
    int GetX()
    {
        return x;
    }
    int GetY()
    {
        return y;
    }
    int Dirty()
    {
        return dirty;
    }
    char p1[96];
    void *image;
    char p2[8];
    int dy;
    char p3[20];
    int dx1, dy1;
    void Draw(DrawCanvas *);
};
void ModeControl43cbda::Draw(DrawCanvas *target)
{
    ClipBox box(overlayX43cbda, bounds43cbda.y + dy, overlayX43cbda + overlayW43cbda,
                bounds43cbda.y + dy + overlayH43cbda, 1);
    if (target && (Modal() || Dirty()))
    {
        target->Raster(0, -1);
        PrepareField();
        PrepareField();
        target->BlitRect(dx1, dy1, foreground, box.left, box.top, box.right, box.bottom);
    }
    PrepareField();
    PrepareField();
    back->BlitRect(box.left, box.top, foreground, box.left, box.top, box.right, box.bottom);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x408f8e
struct ModeWindow408f8e
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void Refresh(int);
    char pad[8];
    int state;
    char gap[128];
    int mode;
    char gap2[116];
    int marker;
    void SetMarker(int value)
    {
        marker = value;
        return;
    }
    int State()
    {
        return state;
    }
    void SetState(const int &v)
    {
        state = v;
        return;
    }
    int Alternate()
    {
        return mode == 6;
    }
    void SetAlternate(int enable)
    {
        if (enable)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else
        {
            if (mode == 6)
            {
                mode = 5;
                return;
            }
        }
    }
    void Suspend(int);
    void Resume(int, int);
    int Message(char *, char *, int);
    void Perform();
};
struct WindowRoot
{
    char pad[4];
    ModeWindow408f8e *window;
    ModeWindow408f8e *Window()
    {
        return window;
    }
};
struct GameScene
{
    char pad[192];
    ModeWindow408f8e *window;
    void Refresh();
};
extern "C" WindowRoot *modeManager;
extern "C" GameScene *modeScene;
extern "C" unsigned char optionVisible;
extern "C" int ModalAction408f8e();
extern "C" void EnterModal();
extern "C" void LeaveModal();
extern "C" void SetInput(int);
inline void Done()
{
    return;
}
struct TextResources
{
    void Read(int, char *, int);
};
extern "C" TextResources *confirmText;
struct SessionState
{
    char pad;
    unsigned char ending;
    void End()
    {
        ending = 1;
        return;
    }
};
extern "C" SessionState *confirmSession;
extern "C" int confirmed;
extern "C" void Accept();
void ModeWindow408f8e::Perform()
{
    struct
    {
        ModeWindow408f8e *view;
        int saved, alternate;
        char message[256], title[80];
    } f;
    f.saved = State();
    f.alternate = Alternate();
    SetAlternate(0);
    Suspend(1);
    confirmText->Read(5, f.title, 80);
    confirmText->Read(81, f.message, 256);
    EnterModal();
    if (Message(f.message, f.title, 4) == 6)
    {
        Accept();
        Done();
        f.view = modeScene->window;
        f.view->marker = 0;
        Done();
        confirmSession->End();
        confirmed = 1;
    }
    else
    {
        if (f.alternate)
        {
            SetState(f.saved);
            Resume(1, 1);
            SetAlternate(1);
            LeaveModal();
        }
        else
        {
            LeaveModal();
        }
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x41e33f
inline void finishUpdate()
{
    return;
}
struct Panel
{
    char p[12];
    int state;
    char gap[128];
    int mode;
    void State(int value)
    {
        state = value;
        return;
    }
    void SetAlternate(int enable)
    {
        if (enable)
        {
            if (mode == 5)
            {
                mode = 6;
                return;
            }
        }
        else
        {
            if (mode == 6)
            {
                mode = 5;
                return;
            }
        }
    }
    void Suspend(int);
    void Enable();
    void Disable();
    void Show(int);
    void Hide(int);
    void Refresh();
};
extern "C" unsigned char singlePanel;
inline int SinglePanel()
{
    return singlePanel;
}
struct PanelGroup
{
    char pad[0xac];
    Panel *other;
    char gap[4];
    Panel *main, *left, *center, *right;
    void Refresh(int);
    void Reset();
};
void PanelGroup::Reset()
{
    main->SetAlternate(0);
    main->Suspend(1);
    Panel *active = main;
    active->state = 0;
    finishUpdate();
    main->Enable();
    left->SetAlternate(0);
    right->SetAlternate(0);
    center->SetAlternate(0);
    other->SetAlternate(0);
    other->Disable();
    if (SinglePanel())
    {
        left->Hide(0);
        right->Hide(0);
        center->Hide(0);
    }
    else
    {
        Refresh(0);
        center->Refresh();
        left->Show(0);
        right->Show(0);
        center->Show(0);
    }
}
#endif
