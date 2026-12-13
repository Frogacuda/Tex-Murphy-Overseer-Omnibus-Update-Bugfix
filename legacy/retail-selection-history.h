struct FontArchiveFile;
#pragma pack(push, 1)
struct RetailSelectionHistory {
    FontArchiveFile* file;
    struct { char prefix[11]; int recordCount; char rest[0x103]; } header;
    int* offsets;
    int dataOffset;
    unsigned short dataSize;
    unsigned short selection;
    char label[256];
    char* recordData;
    unsigned char isOpen;
    int unknown227;
    int history[50];
    int position, count;
    char path[256];

    RetailSelectionHistory(const char* filename);
    ~RetailSelectionHistory();
    int open();
    void close();

    char* loadRecord(int index);
    int readLabel(int index, char* output);
    char* getLabel();
    char* getValue();
    int getSelection();
    void insert(int);
    int previous();
    int next();
    int at(int);
};
#pragma pack(pop)
