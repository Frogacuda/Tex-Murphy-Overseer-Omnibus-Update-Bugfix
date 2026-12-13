#pragma pack(push, 1)
struct ArchiveDirectoryEntry {
    char name[13];
    int offset;
};
struct FontArchiveFile {
    unsigned char drive, unknown01;
    char filename[13];
    char path[0x137];
    ArchiveDirectoryEntry* directory;
    int unknown14a;
    int memberCount;
    int references;
    int handle;
    int length;
};
#pragma pack(pop)

extern "C" {
__declspec(dllimport) unsigned __stdcall _lread(int, void*, unsigned);
__declspec(dllimport) unsigned __stdcall _lwrite(int, const void*, unsigned);
__declspec(dllimport) long __stdcall _llseek(int, long, int);
}

class FontArchiveReader {
    unsigned char preceding[0x22];
    unsigned char directoryLock[24];
public:
    int ReadWholeMember(FontArchiveFile*, const char*, unsigned char**);
    int Query49993F(int, int);
    int ReadLine(FontArchiveFile*, char*, int);
    int FindMember(FontArchiveFile*, const char*, int*);
    int SeekMember(FontArchiveFile*, const char*);
    int ReadMemberField(FontArchiveFile*, const char*);
    int Close(FontArchiveFile*);
    int CloseAndDelete(FontArchiveFile*);
    void RemovePath(char*);
    int Position(FontArchiveFile*);
    int Measure(FontArchiveFile*);
    int Read(FontArchiveFile*, void*, int);
    int Write(FontArchiveFile*, const void*, int);
    int Seek(FontArchiveFile*, int, int);
};

int FontArchiveReader::Position(FontArchiveFile* file) {
    if (!file) return -1;
    return _llseek(file->handle, 0, 1);
}

int FontArchiveReader::Measure(FontArchiveFile* file) {
    if (!file) return -1;
    int size = _llseek(file->handle, 0, 2);
    if (size == -1) return -1;
    _llseek(file->handle, 0, 0);
    return size;
}

int FontArchiveReader::Read(FontArchiveFile* file, void* bytes, int length) {
    int result = 0;
    if (!file) return -1;
    int position = Position(file);
    result = _lread(file->handle, bytes, length);
    return result;
}

int FontArchiveReader::Write(FontArchiveFile* file, const void* bytes, int length) {
    int result[1]; result[0] = 0;
    if (!file) return -1;
    result[0] = _lwrite(file->handle, bytes, length);
    if (result[0] == -1) return -1;
    else if (length > result[0] || length < result[0]) return -1;
    else return result[0];
}

int FontArchiveReader::Seek(FontArchiveFile* file, int offset, int origin) {
    int position = 0;
    if (!file) return -1;
    position = _llseek(file->handle, offset, origin);
    if (position == -1) return -1;
    if (Position(file) != position) return -1;
    return position;
}

int FontArchiveReader::SeekMember(FontArchiveFile* file, const char* name) {
    struct { int offset, size; } member;
    member.offset = 0;
    member.size = 0;
    if (!file) return -1;
    member.offset = FindMember(file, name, &member.size);
    if (member.offset == -1) return -1;
    member.offset = Seek(file, member.offset, 0);
    if (member.offset == -1) return -1;
    else return member.offset;
}

#pragma pack(push, 1)
struct ArchiveMemberHeader {
    unsigned char prefix[25];
    int field25;
    unsigned char remainder[26];
};
#pragma pack(pop)

int FontArchiveReader::ReadMemberField(FontArchiveFile* file, const char* name) {
    struct { ArchiveMemberHeader header; int offset, size; } member;
    member.offset = 0;
    member.size = 0;
    if (!file) return -1;
    member.offset = FindMember(file, name, &member.size);
    if (member.offset == -1) return -1;
    member.offset = Seek(file, member.offset, 0);
    if (member.offset == -1) return -1;
    if (Read(file, &member.header, sizeof(member.header)) == -1) return -1;
    return member.header.field25;
}
extern "C" int _stricmp(const char*, const char*);

int FontArchiveReader::FindMember(FontArchiveFile* file, const char* name, int* size) {
    if (!file) return -1;
    if (!file->directory) return -1;
    *size = 0;
    for (int i = 0; i < file->memberCount; ++i) {
        if (!_stricmp(name, file->directory[i].name)) {
            if (i > file->memberCount)
                return -1;
            else if (i == file->memberCount - 1)
                *size = file->length - file->directory[i].offset - sizeof(ArchiveMemberHeader);
            else if (i < file->memberCount)
                *size = file->directory[i + 1].offset - file->directory[i].offset - sizeof(ArchiveMemberHeader);
            return file->directory[i].offset;
        }
    }
    return -1;
}
extern "C" {
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
__declspec(dllimport) int __stdcall DeleteFileA(const char*);
void* memset(void*, int, unsigned);
#pragma intrinsic(memset)
int sprintf(char*, const char*, ...);
extern const char closePathFormat[], deletePathFormat[];
}

int FontArchiveReader::Close(FontArchiveFile* file) {
    if (!file) return -1;
    char pathname[81];
    memset(pathname, 0, sizeof(pathname));
    if (file->references > 1) {
        --file->references;
        return 0;
    }
    if (file->directory) delete[] file->directory;
    if (_lclose(file->handle) == -1) return -1;
    sprintf(pathname, closePathFormat, file->drive, file->path, file->filename);
    EnterCriticalSection(directoryLock);
    RemovePath(pathname);
    LeaveCriticalSection(directoryLock);
    file = 0;
    return 0;
}

int FontArchiveReader::CloseAndDelete(FontArchiveFile* file) {
    if (!file) return -1;
    char pathname[81];
    memset(pathname, 0, sizeof(pathname));
    if (file->directory) delete[] file->directory;
    if (_lclose(file->handle) == -1) return -1;
    sprintf(pathname, deletePathFormat, file->drive, file->path, file->filename);
    EnterCriticalSection(directoryLock);
    RemovePath(pathname);
    LeaveCriticalSection(directoryLock);
    if (DeleteFileA(pathname)) return -1;
    return 0;
}
int FontArchiveReader::ReadLine(FontArchiveFile* file, char* text, int limit) {
    struct { unsigned char ch; int consumed, copied, result; } line;
    line.consumed = 0;
    line.copied = 0;
    line.result = 0;
    line.ch = 0;
    if (!file) return -1;
    for (line.consumed = 0, line.copied = 0; line.consumed < limit; ++line.consumed) {
        line.result = _lread(file->handle, &line.ch, 1);
        if (line.result == -1) return -1;
        if (line.ch == 10) {
            text[line.copied] = 0;
            break;
        } else if (line.ch == 13) {
            text[line.copied] = 0;
            line.result = _lread(file->handle, &line.ch, 1);
            break;
        } else {
            text[line.copied] = line.ch;
            ++line.copied;
        }
    }
    return 0;
}
int FontArchiveReader::ReadWholeMember(FontArchiveFile* file, const char* name, unsigned char** bytes) {
    struct { int position, payloadSize; } member;
    member.position = 0;
    member.payloadSize = 0;
    if (!file) return -1;
    member.position = FindMember(file, name, &member.payloadSize);
    if (member.position == -1) return -1;
    member.position = Seek(file, member.position, 0);
    if (member.position == -1) return -1;
    if (!*bytes) {
        *bytes = new unsigned char[member.payloadSize + sizeof(ArchiveMemberHeader)];
        if (!*bytes) return -1;
    }
    if (Read(file, *bytes, member.payloadSize + sizeof(ArchiveMemberHeader)) == -1)
        return -1;
    return 0;
}
int FontArchiveReader::Query49993F(int, int) { return 0; }
extern "C" void ArchiveHook499959() {}

struct RetailStream;
extern "C" {
RetailStream* fopen(const char*, const char*);
int fputs(const char*, RetailStream*);
int fclose(RetailStream*);
extern const char videoLogName[], videoLogAppendMode[];

void AppendVideoLog(const char* message) {
    RetailStream* stream = fopen(videoLogName, videoLogAppendMode);
    if (stream) fputs(message, stream);
    fclose(stream);
}
}
class ArchiveDirectoryReport : public FontArchiveReader {
public:
    int PrintDirectory(FontArchiveFile*);
};

extern "C" {
int printf(const char*, ...);
extern const char missingDirectoryMessage[], directoryHeading[], finalMemberFormat[], memberFormat[];
}

int ArchiveDirectoryReport::PrintDirectory(FontArchiveFile* file) {
    if (!file) return -1;
    if (!file->directory) {
        printf(missingDirectoryMessage);
        return -1;
    }
    printf(directoryHeading, file->length, file->drive, file->path, file->filename);
    int i[1]; for (i[0] = 0; i[0] < file->memberCount; ++i[0]) {
        if (i[0] == file->memberCount - 1)
            printf(finalMemberFormat, file->directory[i[0]].name, file->directory[i[0]].offset,
                   file->length - file->directory[i[0]].offset - sizeof(ArchiveMemberHeader));
        else
            printf(memberFormat, file->directory[i[0]].name, file->directory[i[0]].offset,
                   file->directory[i[0] + 1].offset - file->directory[i[0]].offset - sizeof(ArchiveMemberHeader));
    }
    return 0;
}