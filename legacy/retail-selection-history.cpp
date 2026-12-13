extern "C" void* memmove(void*, const void*, unsigned);

struct FontArchiveFile;
class FontArchiveReader {
public:
    FontArchiveFile* Open(char*, int);
    int Close(FontArchiveFile*);
    int Seek(FontArchiveFile*, int, int);
    int Read(FontArchiveFile*, void*, int);
};
extern "C" FontArchiveReader* fontArchiveReader;
extern "C" char* strcpy(char*, const char*);
#pragma intrinsic(strcpy)

#include "retail-selection-history.h"

char* RetailSelectionHistory::getLabel() { return label; }
char* RetailSelectionHistory::getValue() { return recordData; }
int RetailSelectionHistory::getSelection() { return selection; }

void RetailSelectionHistory::insert(int value)
{
    ++position;
    if (position == 50) {
        memmove(history, history + 1, 49 * sizeof(int));
        --position;
    }
    memmove(&history[position + 1], &history[position], (50 - position - 1) * sizeof(int));
    history[position] = value;
    if (count < 50)
        ++count;
    return;
}

int RetailSelectionHistory::previous()
{
    if (position < 1)
        return -1;
    --position;
    return history[position];
}

int RetailSelectionHistory::next()
{
    if (count - 1 == position)
        return -1;
    ++position;
    return history[position];
}

int RetailSelectionHistory::at(int index)
{
    if (count > index)
        return history[index];
    return -1;
}

int RetailSelectionHistory::readLabel(int index, char* output)
{
    struct { int header[2]; char text[256]; } record;
    if (offsets[index] < 0)
        return 0;
    if (fontArchiveReader->Seek(file, offsets[index], 0) == -1)
        return 0;
    if (fontArchiveReader->Read(file, &record, sizeof record) == -1)
        return 0;
    strcpy(output, record.text);
    return 1;
}

RetailSelectionHistory::RetailSelectionHistory(const char* filename)
{
    position = -1;
    count = 0;
    isOpen = 0;
    offsets = 0;
    strcpy(path, filename);
    recordData = 0;
    unknown227 = 0;
    return;
}

RetailSelectionHistory::~RetailSelectionHistory()
{
    if (isOpen)
        close();
    return;
}

int RetailSelectionHistory::open()
{
    if (isOpen)
        return 1;
    file = fontArchiveReader->Open(path, 0);
    if (!file) {
        return 0;
    } else {
        if (fontArchiveReader->Read(file, &header, sizeof header) == -1)
            return 0;
        offsets = new int[header.recordCount];
        fontArchiveReader->Read(file, offsets, header.recordCount * sizeof(int));
    }
    isOpen = 1;
    return 1;
}

void RetailSelectionHistory::close()
{
    if (isOpen) {
        if (offsets)
            delete[] offsets;
        if (recordData)
            delete[] recordData;
        recordData = 0;
        offsets = 0;
        fontArchiveReader->Close(file);
        isOpen = 0;
    }
    return;
}

extern "C" void* memset(void*, int, unsigned);
extern "C" char* strtok(char*, const char*);
#pragma intrinsic(memset)
char* RetailSelectionHistory::loadRecord(int index)
{
    if (recordData)
        delete[] recordData;
    recordData = 0;
    if (offsets[index] < 0)
        return 0;
    if (fontArchiveReader->Seek(file, offsets[index], 0) == -1)
        return 0;
    if (fontArchiveReader->Read(file, &dataOffset, 264) == -1)
        return 0;
    recordData = new char[dataSize];
    memset(recordData, 0, dataSize);
    if (fontArchiveReader->Seek(file, dataOffset, 0) == -1)
        return 0;
    if (fontArchiveReader->Read(file, recordData, dataSize) == -1)
        return 0;
    strtok(label, "|");
    return recordData;
}
