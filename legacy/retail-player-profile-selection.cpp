#pragma pack(1)
#if RETAIL_ROUTINE == 0x476923
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
}
struct PlayerProfile
{
    char bytes[97], active;
    int ReadFile(char *, void *, int);
    void Init(char *, char);
    int Save();
    void MarkActive()
    {
        active = 1;
        return;
    }
    int IsActive()
    {
        return active;
    }
};
extern "C" PlayerProfile selectedPlayer;
struct PlayerMenu
{
    int SelectPlayer();
    void InlineBoundary()
    {
        return;
    }
};
int PlayerMenu::SelectPlayer()
{ // The retail routine reads this stack buffer before storing a player name.
    struct
    {
        char name[32], path[36];
    } f;
    InlineBoundary();
    strcpy(f.path, f.name);
    strcat(f.path, ".plr");
    InlineBoundary();
    if (selectedPlayer.ReadFile(f.path, &selectedPlayer, 1) == 0)
    {
        if (selectedPlayer.IsActive() != 1)
        {
            selectedPlayer.MarkActive();
            selectedPlayer.Save();
        }
    }
    else
    {
        selectedPlayer.Init(f.name, 1);
        selectedPlayer.Save();
    }
    return 1;
}
#endif

#if RETAIL_ROUTINE == 0x476806
extern "C"
{
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
}
struct PlayerProfile
{
    char bytes[97], active;
    int ReadFile(char *, void *, int);
    void Init(char *, int);
    int Save();
    void MarkActive(char a)
    {
        active = a;
        return;
    }
    int IsActive()
    {
        return active;
    }
};
extern "C" PlayerProfile selectedPlayer;
struct NameEntry
{
    void GetEntry(char *, int);
};
extern "C" int FindPlayerSlot(char *);
struct PlayerMenu
{
    NameEntry *GetDlgItem(int);
    int ChooseNamedPlayer();
    void InlineBoundary()
    {
        return;
    }
};
int PlayerMenu::ChooseNamedPlayer()
{
    struct
    {
        NameEntry *entry;
        char name[32], path[36];
        int slot;
    } f;
    f.entry = GetDlgItem(2008);
    f.entry->GetEntry(f.name, 32);
    if (!f.name[0])
        return 0;
    f.slot = FindPlayerSlot(f.name);
    if (f.slot == -1)
        return 0;
    strcpy(f.path, f.name);
    strcat(f.path, ".plr");
    InlineBoundary();
    if (selectedPlayer.ReadFile(f.path, &selectedPlayer, 1) == 0)
    {
        if (selectedPlayer.IsActive() != f.slot)
        {
            selectedPlayer.active = (char)f.slot;
            InlineBoundary();
            selectedPlayer.Save();
        }
    }
    else
    {
        selectedPlayer.Init(f.name, f.slot);
        selectedPlayer.Save();
    }
    return 1;
}
#endif
