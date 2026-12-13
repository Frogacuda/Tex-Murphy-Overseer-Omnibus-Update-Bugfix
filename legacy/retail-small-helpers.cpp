extern "C" {
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

void ProfileHook4497E3() {}

void FlushProfileFile(const char* file)
{
    WritePrivateProfileStringA(0, 0, 0, file);
}

unsigned OneBasedBitMask(int index)
{
    return 1u << (index - 1);
}
}
