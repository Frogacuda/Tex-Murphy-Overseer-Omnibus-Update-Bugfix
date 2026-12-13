#pragma pack(push, 1)
struct ArchiveMemberHeader {
    unsigned char prefix[6];
    short dataOffset;
    unsigned char unknown08[16];
    unsigned char compression;
    int outputSize;
    int packedSize;
    unsigned char unknown33[21];
    unsigned char option;
};
struct FontArchiveFile {
    unsigned char preceding[0x156];
    int handle, length;
    unsigned char extendedHeader;
};
class FontArchiveReader {
    unsigned char preceding[0x1a];
    unsigned char* inputBuffer;
    unsigned char* workspace;
public:
    int FindMember(FontArchiveFile*, const char*, int*);
    int Seek(FontArchiveFile*, int, int);
    int Read(FontArchiveFile*, void*, int);
    int ReadMember(FontArchiveFile*, char*, unsigned char**);
    int UnpackMember(unsigned char*, unsigned char**);
};
#pragma pack(pop)

extern "C" int DecodeArchiveData(int, int, unsigned char*, unsigned char*, unsigned char*,
                                 unsigned char*, unsigned short, int, unsigned short);

int FontArchiveReader::UnpackMember(unsigned char* member, unsigned char** output) {
    ArchiveMemberHeader* header = 0;
    header = (ArchiveMemberHeader*)member;
    if (!*output) {
        *output = new unsigned char[header->outputSize];
        if (!*output) return -1;
    }
    if (header->compression == 1) {
        if (!DecodeArchiveData(0, header->packedSize, *output, 0, workspace,
                               member + header->dataOffset, 1, 0, header->option))
            return -1;
    }
    return 0;
}
extern "C" FontArchiveFile* decodingArchiveFile;

int FontArchiveReader::ReadMember(FontArchiveFile* file, char* name, unsigned char** output) {
    struct { ArchiveMemberHeader header; int offset, size; } member;
    member.offset = 0;
    member.size = 0;
    if (!file) return -1;
    member.offset = FindMember(file, name, &member.size);
    if (member.offset == -1) return -1;
    member.offset = Seek(file, member.offset, 0);
    if (member.offset == -1) return -1;
    if (Read(file, &member.header, sizeof(member.header)) == -1) return -1;
    if (file->extendedHeader) {
        Seek(file, 67, 1);
        member.header.option = 0;
    }
    if (!inputBuffer || !workspace) return -1;
    if (!*output) {
        *output = new unsigned char[member.header.outputSize];
        if (!*output) return -1;
    }
    if (member.header.compression == 1) {
        decodingArchiveFile = file;
        if (!DecodeArchiveData(file->handle, member.header.packedSize, *output,
                               inputBuffer, workspace, 0, 0, 0, member.header.option)) {
            decodingArchiveFile = 0;
            return -1;
        }
        decodingArchiveFile = 0;
    } else {
        if (Read(file, *output, member.header.outputSize) == -1) return -1;
    }
    return member.header.outputSize;
}