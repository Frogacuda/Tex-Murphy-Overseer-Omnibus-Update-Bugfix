#pragma pack(1)
#if RETAIL_ROUTINE == 0x448eaf
extern "C"
{
    unsigned strlen(const char *);
    char *strcpy(char *, const char *);
    void *allocateText(unsigned);
}
struct TextResource
{
    void GetString(int, char *, int);
};
extern "C" TextResource *textResources;
struct TextView
{
    char beforeText[0x191];
    char *text;
    char beforeId[0xc5];
    int id;
    void LoadText();
};
void TextView::LoadText()
{
    char buffer[1024];
    textResources->GetString(id + 9000, buffer, 1024);
    text = (char *)allocateText(strlen(buffer) + 2);
    strcpy(text, buffer);
    return;
}
#endif

#if RETAIL_ROUTINE == 0x449437
extern "C"
{
    __declspec(dllimport) unsigned __stdcall GetPrivateProfileStringA(const char *, const char *, const char *, char *,
                                                                      unsigned, const char *);
    int strcmp(const char *, const char *);
    double atof(const char *);
    unsigned char readProfileDouble(const char *section, const char *key, double fallback, double *result,
                                    const char *filename)
    {
        char value[80];
        unsigned char read;
        read = (unsigned char)GetPrivateProfileStringA(section, key, 0, value, 80, filename);
        if (strcmp(value, 0) == 0)
            *result = fallback;
        else
            *result = atof(value);
        return read;
    }
}
#endif
