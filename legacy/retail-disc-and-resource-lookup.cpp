#pragma pack(1)
#if RETAIL_ROUTINE == 0x4583b6
extern "C" char *strcat(char *, const char *);
extern "C" int sprintf(char *, const char *, ...);
extern "C" char resourceNames[][31];
extern "C" char resourceNumberPattern[];
struct ResourcePath
{
    char path[256];
    void Append(int, int);
};
void ResourcePath::Append(int folder, int number)
{
    char suffix[8];
    strcat(path, resourceNames[folder]);
    if (number != -1)
    {
        strcat(path, "\\");
        strcat(path, resourceNames[folder]);
        sprintf(suffix, resourceNumberPattern, number);
        strcat(path, suffix);
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x491535
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
struct FindData
{
    unsigned attributes;
    long created, accessed, written;
    unsigned long size;
    char name[260];
};
extern "C" long _findfirst(const char *, FindData *);
extern "C" __declspec(dllimport) unsigned __stdcall GetDriveTypeA(const char *);
extern "C" int LocateDiscFile(char *name)
{
    struct
    {
        char drive[4];
        int i;
        FindData entry;
        char path[128];
    } f;
    if (_findfirst(name, &f.entry) != -1)
    {
        return 1;
    }
    else
    {
        f.drive[0] = 65;
        f.drive[1] = 58;
        f.drive[2] = 0;
        f.drive[3] = 0;
        for (f.i = 0; f.i < 26; f.i++)
        {
            if (GetDriveTypeA(f.drive) == 5)
            {
                strcpy(f.path, f.drive);
                strcat(f.path, name);
                if (_findfirst(f.path, &f.entry) != -1)
                {
                    strcpy(name, f.path);
                    return 1;
                }
            }
            f.drive[0]++;
        }
    }
    return 0;
}
#endif

#if RETAIL_ROUTINE == 0x48a030
extern "C" int strcmp(const char *, const char *);
extern "C" unsigned strlen(const char *);
extern "C" char *strcpy(char *, const char *);
class Resource32
{
  public:
    char *GetString(int, char *, int);
};
extern "C" Resource32 *gameResources;
extern "C" const char resourceListSentinel[];
extern "C" int CopyResourceStrings(int first, int last, char *out, int capacity, volatile int *used)
{
    int id, bytes;
    char text[256];
    *used = 0;
    for (id = first; id <= last || last == -1; id++)
    {
        gameResources->GetString(id, text, 256);
        if (!strcmp(text, resourceListSentinel))
            break;
        bytes = strlen(text);
        if (capacity <= bytes + *used)
            break;
        strcpy(out + *used, text);
        *used += bytes;
    }
    return id;
}
#endif
