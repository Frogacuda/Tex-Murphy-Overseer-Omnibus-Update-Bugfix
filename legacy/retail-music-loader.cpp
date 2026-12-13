struct FontArchiveFile;
class FontArchiveReader {
public:
    FontArchiveFile* Open(char*, int);
    void Close(FontArchiveFile*);
    int Read(FontArchiveFile*,void*,int);
    int ReadMember(FontArchiveFile*,char*,unsigned char**);
};
extern "C" {
extern FontArchiveReader* fontArchiveReader;
extern char songNames[][15], musicArchive[], musicTableArchive[];
extern unsigned short audioActive, songHandle;
extern unsigned char *songBuffer, songLoaded, songTable[];
extern int songNumber;
struct SongDescriptor { unsigned char* data; unsigned long other[7]; };
extern SongDescriptor* songResetData;
char* __cdecl strcpy(char*,const char*);
char* __cdecl strcat(char*,const char*);
void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(strcpy,strcat,memset)
unsigned long __stdcall sosMIDIStopSong(unsigned short);
unsigned long __stdcall sosMIDIUnInitSong(unsigned short);
unsigned long __stdcall sosMIDIInitSong(unsigned long,unsigned long);
unsigned long __stdcall sosMIDIRegisterTriggerFunction(unsigned short,unsigned long);
unsigned short MidiBranchCallback(unsigned short,unsigned short,unsigned char);
void ShowAudioError();
int LoadSongNumber(int number) {
    struct { unsigned char* table; FontArchiveFile* archive; char member[16]; } local;
    if (audioActive) {
        sosMIDIStopSong(songHandle);
        sosMIDIUnInitSong(songHandle);
        songNumber = number;
        local.archive = fontArchiveReader->Open(musicArchive,0);
        if (!local.archive) return 1;
        strcpy(local.member,songNames[number]);
        strcat(local.member,".hmi");
        if (songBuffer) {
            delete [] songBuffer;
            songBuffer = 0;
        }
        if (fontArchiveReader->ReadMember(local.archive,local.member,&songBuffer) == -1) return 1;
        fontArchiveReader->Close(local.archive);
        memset(songResetData,0,sizeof(SongDescriptor));
        songResetData->data = songBuffer;
        if (sosMIDIInitSong((unsigned long)songResetData,(unsigned long)&songHandle)) {
            ShowAudioError();
            return 1;
        }
        local.archive = fontArchiveReader->Open(musicTableArchive,0);
        if (!local.archive) return 1;
        strcpy(local.member,songNames[number]);
        strcat(local.member,".tbl");
        local.table = songTable;
        if (fontArchiveReader->ReadMember(local.archive,local.member,&local.table) == -1) return 1;
        fontArchiveReader->Close(local.archive);
        sosMIDIRegisterTriggerFunction(songHandle,(unsigned long)MidiBranchCallback);
        songLoaded = 1;
        return 0;
    } else return 1;
}
}

extern "C" {
char songNames[][15] = {
    "PITheme1", "PITheme2", "LabSrch", "LawOrder",
    "Gideon", "Anasazi", "Alcatraz", "Baksrch"
};
char musicArchive[] = "music.ls";
char musicTableArchive[] = "musictbl.ls";
}
