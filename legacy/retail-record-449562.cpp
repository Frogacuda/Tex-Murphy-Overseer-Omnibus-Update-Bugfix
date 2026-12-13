#pragma pack(1)
extern "C" unsigned char data00449562_532114[];
extern "C" __declspec(dllimport) unsigned __stdcall import00449562_WritePrivateProfileStringA(unsigned, unsigned, unsigned, unsigned);
extern "C" unsigned fn00449562_0050E460(unsigned, unsigned, unsigned, unsigned);
extern "C" void operation00449562Void(unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5)
{
    unsigned char local80[80];
    fn00449562_0050E460((unsigned)&(local80), (unsigned)data00449562_532114, arg3, arg4);
    import00449562_WritePrivateProfileStringA(arg1, arg2, (unsigned)&(local80), arg5);
}
