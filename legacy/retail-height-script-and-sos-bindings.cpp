#pragma pack(1)
#if RETAIL_ROUTINE == 0x44d2d2
inline void Field()
{
    return;
}
extern "C" short actorHeight;
struct HeightScript
{
    int pad[4];
    char *base;
    unsigned short *cursor;
    short Read();
    void Check();
};
void HeightScript::Check()
{
    Field();
    if (Read() >= (volatile short &)actorHeight - 0 - 0 - 0 - 0 - 0 - 0)
    {
        cursor++;
        Field();
    }
    else
    {
        cursor = (unsigned short *)(base + *cursor);
        Field();
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4977e5
extern "C"
{
    extern unsigned short sosUsers;
    extern int sosModule;
    extern void *sosFreeLibrary, *sosGetVersion, *sosLoadLibraryA, *sosGetProcAddress;
    extern char sosName[], sosEntries[];
}
extern "C" __declspec(naked) int ReleaseSos()
{
    __asm {
push ebp
mov ebp,esp
push ebx
push esi
push edi
xor eax,eax
mov ax,sosUsers
or eax,eax
je done
dec sosUsers
xor eax,eax
mov ax,sosUsers
or eax,eax
jne done
mov eax,sosModule
push eax
call sosFreeLibrary
done:
sub eax,eax
jmp finish
finish:
pop edi
pop esi
pop ebx
leave
ret
    }
}
#endif

#if RETAIL_ROUTINE == 0x497700
extern "C"
{
    extern unsigned short sosUsers;
    extern int sosModule;
    extern void *sosFreeLibrary, *sosGetVersion, *sosLoadLibraryA, *sosGetProcAddress;
    extern char sosName[], sosEntries[];
}
extern "C" __declspec(naked) int AcquireSos()
{
    __asm {
push ebp
mov ebp,esp
sub esp,8
push ebx
push esi
push edi
xor eax,eax
mov ax,sosUsers
or eax,eax
je first
inc sosUsers
sub eax,eax
jmp finish
first:
call sosGetVersion
mov [ebp-8],eax
cmp dword ptr [ebp-8],80000000h
jb loadDll
xor eax,eax
mov al,[ebp-8]
cmp eax,4
jl accept
loadDll:
push offset sosName
call sosLoadLibraryA
mov sosModule,eax
cmp sosModule,0
jne startList
mov eax,390000h
jmp finish
startList:
mov word ptr [ebp-4],0
nextEntry:
mov eax,[ebp-4]
and eax,0ffffh
shl eax,2
cmp dword ptr sosEntries[eax+eax*8],0
je accept
mov eax,[ebp-4]
and eax,0ffffh
shl eax,2
lea eax,[eax+eax*8]
add eax,offset sosEntries
add eax,4
push eax
mov eax,sosModule
push eax
call sosGetProcAddress
mov ecx,[ebp-4]
and ecx,0ffffh
shl ecx,2
mov ecx,dword ptr sosEntries[ecx+ecx*8]
mov [ecx],eax
inc word ptr [ebp-4]
jmp nextEntry
accept:
inc sosUsers
sub eax,eax
jmp finish
finish:
pop edi
pop esi
pop ebx
leave
ret
    }
}
#endif
