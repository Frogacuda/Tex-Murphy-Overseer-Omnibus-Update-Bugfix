struct AviFrameRect { int left, top, right, bottom; };
#pragma pack(push, 1)
struct AviCaptionEntry {
    int firstFrame, lastFrame;
    unsigned char kind;
    char* text;
};
struct AviMovieEvents {
    int unknown00;
    unsigned char flags;
    int previousFrame, frame, unknown0d, count;
    AviCaptionEntry entries[100];
    AviCaptionEntry* current;
    AviCaptionEntry* end;
    int target, option, unknown539;
    AviFrameRect rect;
    void disable() { flags |= 1; }
    void enable() { flags &= 0xfe; }
    int load(const char*);
    char* currentText();
    void reload(const char*);
    void configure(const char*, AviFrameRect, int, int);
    void setFrame(int);
    void update();
};
#pragma pack(pop)
