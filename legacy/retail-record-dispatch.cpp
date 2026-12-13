#pragma pack(1)
static inline void finishInlineOperation() { return; }
extern "C" unsigned short global0044c496_0055B823;
extern "C" unsigned char global0044c496_0055D719;
struct RetailRecord0044c496 {
    unsigned fn0044c496_00414493();
    void operation0044c496Void();
};
void RetailRecord0044c496::operation0044c496Void()
{
    unsigned local4;
    *(unsigned short*)&local4 = (unsigned short)(fn0044c496_00414493());
    global0044c496_0055B823 = (unsigned short)((global0044c496_0055B823 + (short)(*(unsigned short*)&local4)));
    global0044c496_0055D719 = 1;
    finishInlineOperation();
}
