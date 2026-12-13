#pragma pack(push, 1)
class PackedSceneLists {
    unsigned char unknown00[0x2e];
    int countWord;
    short listWord[255];
    int countFirstByte;
    unsigned char listFirstByte[110];
    int countSecondByte;
    unsigned char listSecondByte[80];
    int countThirdByte;
    unsigned char listThirdByte[80];
public:
    short* ReadWord(short* input);
    int GetWord(int index);
    unsigned char* ReadFirstByte(unsigned char* input);
    int GetFirstByte(int index);
    unsigned char* ReadSecondByte(unsigned char* input);
    int GetSecondByte(int index);
    unsigned char* ReadThirdByte(unsigned char* input);
    int GetThirdByte(int index);
};
#pragma pack(pop)

short* PackedSceneLists::ReadWord(short* input)
{
    short* out = listWord;
    countWord = 0;
    while ((*out++ = *input++) != -1) ++countWord;
    return input;
}

int PackedSceneLists::GetWord(int index)
{
    if (index >= countWord || listWord[index] == -2) return -1;
    return listWord[index];
}

unsigned char* PackedSceneLists::ReadFirstByte(unsigned char* input)
{
    unsigned char* out = listFirstByte;
    countFirstByte = 0;
    while ((*out++ = *input++) != 255) ++countFirstByte;
    return input;
}

int PackedSceneLists::GetFirstByte(int index)
{
    if (index >= countFirstByte || listFirstByte[index] == -2) return -1;
    return listFirstByte[index];
}

unsigned char* PackedSceneLists::ReadSecondByte(unsigned char* input)
{
    unsigned char* out = listSecondByte;
    countSecondByte = 0;
    while ((*out++ = *input++) != 255) ++countSecondByte;
    return input;
}

int PackedSceneLists::GetSecondByte(int index)
{
    if (index >= countSecondByte || listSecondByte[index] == -2) return -1;
    return listSecondByte[index];
}

unsigned char* PackedSceneLists::ReadThirdByte(unsigned char* input)
{
    unsigned char* out = listThirdByte;
    countThirdByte = 0;
    while ((*out++ = *input++) != 255) ++countThirdByte;
    return input;
}

int PackedSceneLists::GetThirdByte(int index)
{
    if (index >= countThirdByte || listThirdByte[index] == -2) return -1;
    return listThirdByte[index];
}
