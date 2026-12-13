#pragma pack(1)
#if RETAIL_ROUTINE == 0x465246
extern "C"
{
    extern char installDirectory[];
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    int sprintf(char *, const char *, ...);
    void readIni(const char *, const char *, const char *, char *, unsigned, const char *);
}
struct VideoConfig
{
    void ReadMpegSetting(int, char *, unsigned);
};
void VideoConfig::ReadMpegSetting(int n, char *out, unsigned capacity)
{
    struct
    {
        char path[272];
        char key[20];
    } local;
    strcpy(local.path, installDirectory);
    strcat(local.path, "\\");
    strcat(local.path, "default.ini");
    sprintf(local.key, "MPEG2_%02d", n);
    readIni("VIDEO", local.key, "", out, capacity, local.path);
    return;
}
#endif
