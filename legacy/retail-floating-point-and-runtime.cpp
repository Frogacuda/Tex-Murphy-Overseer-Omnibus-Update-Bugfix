#pragma pack(1)
#if RETAIL_ROUTINE == 0x5174f0
extern "C" {
__declspec(dllimport) int __stdcall IsBadReadPtr(void *p,unsigned length);
int validateRead(void *p,unsigned length){
int valid=1;if(IsBadReadPtr(p,length))valid=0;return valid;
}
}
#endif

#if RETAIL_ROUTINE == 0x517510
extern "C" {
__declspec(dllimport) int __stdcall IsBadWritePtr(void *p,unsigned length);
int validateWrite(void *p,unsigned length){
int valid=1;if(IsBadWritePtr(p,length))valid=0;return valid;
}
}
#endif

#if RETAIL_ROUTINE == 0x517530
extern "C" {
__declspec(dllimport) int __stdcall IsBadCodePtr(void *p);
int validateExecute(void *p){
int valid=1;if(IsBadCodePtr(p))valid=0;return valid;
}
}
#endif

#if RETAIL_ROUTINE == 0x518030
extern "C" {
unsigned control87(unsigned,unsigned);
unsigned controlFloat(unsigned value,unsigned mask){
return control87(value,mask & ~0x80000u);
}
}
#endif

#if RETAIL_ROUTINE == 0x512fb0
extern "C" {
unsigned controlFloat(unsigned,unsigned);
void defaultPrecision(){
controlFloat(0x10000,0x30000);
}
}
#endif

#if RETAIL_ROUTINE == 0x518190
extern "C" {
void runtimeMessage(int);
void reportFloatRuntimeError(){
runtimeMessage(2);
}
}
#endif

#if RETAIL_ROUTINE == 0x5174e0
extern "C" {
extern void *previousFilter;__declspec(dllimport) void *__stdcall SetUnhandledExceptionFilter(void*);
void restoreExceptionFilter(){
SetUnhandledExceptionFilter(previousFilter);
}
}
#endif

#if RETAIL_ROUTINE == 0x518600
extern "C" {
extern char convertExtendedToDoubleFormat[];int convertExtended(void*,void*,void*);
int convertExtendedToDouble(void *input,void *output){
return convertExtended(input,output,convertExtendedToDoubleFormat);
}
}
#endif

#if RETAIL_ROUTINE == 0x518620
extern "C" {
extern char convertExtendedToFloatFormat[];int convertExtended(void*,void*,void*);
int convertExtendedToFloat(void *input,void *output){
return convertExtended(input,output,convertExtendedToFloatFormat);
}
}
#endif

#if RETAIL_ROUTINE == 0x5171b0
extern "C" {

int readX87Status(){
short status;
__asm fwait
__asm fnstsw status
return status;
}
}
#endif

#if RETAIL_ROUTINE == 0x5171d0
extern "C" {

int clearX87Status(){
short status;
__asm fnstsw status
__asm fnclex
return status;
}
}
#endif

#if RETAIL_ROUTINE == 0x517290
extern "C" {

double roundX87(double input){
double result;
__asm fld input
__asm frndint
__asm fstp result
return result;
}
}
#endif

#if RETAIL_ROUTINE == 0x50ec60
extern "C" {
void initFloatRuntime(); int testPentiumDivision();extern int faultyDivision;void defaultPrecision();
void initializeFloat(int mode){
initFloatRuntime();faultyDivision=testPentiumDivision();defaultPrecision();
__asm fnclex

}
}
#endif

#if RETAIL_ROUTINE == 0x50e1a0
extern "C" {

__declspec(naked) void callMember0(){
// Move the object to ECX and leave the caller return address on the stack.
__asm pop eax
__asm pop ecx
__asm xchg eax,[esp]
__asm jmp eax

}
}
#endif

#if RETAIL_ROUTINE == 0x50e1b0
extern "C" {

__declspec(naked) void callMember1(){
// Move the object to ECX and leave the caller return address on the stack.
__asm pop eax
__asm pop ecx
__asm xchg eax,[esp]
__asm jmp eax

}
}
#endif

#if RETAIL_ROUTINE == 0x50e1c0
extern "C" {

__declspec(naked) void callMember2(){
// Move the object to ECX and leave the caller return address on the stack.
__asm pop eax
__asm pop ecx
__asm xchg eax,[esp]
__asm jmp eax

}
}
#endif

#if RETAIL_ROUTINE == 0x517110
extern "C" {
extern int mathErrno;
int setMathErrno(int value){
switch(value){case 1: mathErrno=33;break;case 2:case 3:mathErrno=34;break;}return value;
}
}
#endif

#if RETAIL_ROUTINE == 0x517170
extern "C" {

int mathErrorCode(unsigned flags){
if(flags&32)return 5;if(flags&8)return 1;if(flags&4)return 2;if(flags&1)return 3;if(flags&2)return 4;return 0;
}
}
#endif

#if RETAIL_ROUTINE == 0x5171f0
extern "C" {

int modifyX87Control(unsigned value,unsigned mask){
short cw,old;
__asm fwait
__asm fnstcw old
cw=(old & ~mask) | (value & mask);
__asm fldcw cw
return old;
}
}
#endif

#if RETAIL_ROUTINE == 0x51062a
extern "C" {
extern char descriptor5566b0[];void dispatchX87515abe();
__declspec(naked) void sqrtIntrinsic(){
// The math dispatcher takes a descriptor in EDX and its operands on the x87 stack.
__asm mov edx,offset descriptor5566b0
__asm jmp dispatchX87515abe

}
}
#endif

#if RETAIL_ROUTINE == 0x510658
extern "C" {
extern char descriptor5566e2[];void dispatchX87515abe();
__declspec(naked) void sinIntrinsic(){
// The math dispatcher takes a descriptor in EDX and its operands on the x87 stack.
__asm mov edx,offset descriptor5566e2
__asm jmp dispatchX87515abe

}
}
#endif

#if RETAIL_ROUTINE == 0x510afa
extern "C" {
extern char descriptor5567b0[];void dispatchX87515a80();
__declspec(naked) void atan2Intrinsic(){
// The math dispatcher takes a descriptor in EDX and its operands on the x87 stack.
__asm mov edx,offset descriptor5567b0
__asm jmp dispatchX87515a80

}
}
#endif

#if RETAIL_ROUTINE == 0x510ae7
extern "C" {
void dispatchX87515abe();
void dispatchSingleIntrinsic(){
dispatchX87515abe();
}
}
#endif

#if RETAIL_ROUTINE == 0x518350
extern "C" {
struct Mantissa{unsigned v[3];};
void zeroMantissa(struct Mantissa *dst){
for(int i=0;i<3;++i)dst->v[i]=0;
}
}
#endif
