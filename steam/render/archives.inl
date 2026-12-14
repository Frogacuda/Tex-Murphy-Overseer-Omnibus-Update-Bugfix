// Shared layout with legacy/retail-archive-io.cpp. The resource manager
// owns these allocations and must release them through its own VC4.2 CRT.
#pragma pack(push, 1)
struct ArchiveRecord
{
    char drive, flags, name[13], directory[311];
    void *index;
    int reserved, count, references;
    HFILE handle;
    int length;
};
#pragma pack(pop)
static_assert(offsetof(ArchiveRecord, index) == 0x146 && offsetof(ArchiveRecord, handle) == 0x156);

static int finishArchive(P owner, ArchiveRecord *file, bool removeFile)
{
    if (!file)
        return -1;
    if (!removeFile && file->references > 1)
    {
        --file->references;
        return 0;
    }
    // Size for both complete fields, drive prefix and terminator. Removing
    // the entry invalidates file, so keep a local copy for DeleteFileA.
    char path[2 + sizeof(file->directory) + sizeof(file->name) + 1];
    const size_t dir = strnlen(file->directory, sizeof(file->directory));
    const size_t name = strnlen(file->name, sizeof(file->name));
    if (dir == sizeof(file->directory) || name == sizeof(file->name))
        return -1;
    path[0] = file->drive;
    path[1] = ':';
    memcpy(path + 2, file->directory, dir);
    memcpy(path + 2 + dir, file->name, name + 1);
    if (file->index)
    {
        game<void(__cdecl *)(void *)>(0x424b8a)(file->index);
        file->index = nullptr;
    }
    if (_lclose(file->handle) == HFILE_ERROR)
        return -1;
    auto lock = reinterpret_cast<CRITICAL_SECTION *>(owner + 0x22);
    EnterCriticalSection(lock);
    game<int(__thiscall *)(P, char *)>(0x4a03eb)(owner, path);
    LeaveCriticalSection(lock);
    return removeFile && !DeleteFileA(path) ? -1 : 0;
}
extern "C" int __fastcall CloseArchive(P owner, void *, ArchiveRecord *file)
{
    return finishArchive(owner, file, false);
}
extern "C" int __fastcall DeleteArchive(P owner, void *, ArchiveRecord *file)
{
    return finishArchive(owner, file, true);
}
