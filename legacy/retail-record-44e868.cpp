#pragma pack(1)
static inline void finishInlineOperation() { return; }
struct Field0044e868_20_unsigned { char prefix[20]; unsigned value; };
extern "C" unsigned char global0044e868_0055B779;
extern "C" unsigned short global0044e868_0055B825;
extern "C" unsigned char global0044e868_0055D719;
struct RetailRecord0044e868 {
    void operation0044e868Void();
};
void RetailRecord0044e868::operation0044e868Void()
{
    unsigned local4;
    unsigned local8;
    finishInlineOperation();
    if (global0044e868_0055B779 == 1) {
        local4 = ((Field0044e868_20_unsigned*)(this))->value;
        ++((Field0044e868_20_unsigned*)(this))->value;
        finishInlineOperation();
        *(unsigned short*)&local8 = (unsigned short)((signed char)(*(unsigned char*)(local4)));
        global0044e868_0055B825 = (unsigned short)(((short)(global0044e868_0055B825) + (short)(*(unsigned short*)&local8)));
        global0044e868_0055D719 = 1;
        finishInlineOperation();
    } else {
        ++((Field0044e868_20_unsigned*)(this))->value;
        finishInlineOperation();
    }
}
