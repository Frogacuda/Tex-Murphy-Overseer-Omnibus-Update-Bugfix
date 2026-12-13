#include "retail-fixed-vector.h"
extern "C" int IntegerMagnitude(int);
extern "C" long FixedSquareRoot(long);
extern "C" long FixedProduct(long, long);
extern "C" long FixedQuotient(long, long);

long FixedVector::length()
{
    long absX = IntegerMagnitude(x);
    long absY = IntegerMagnitude(y);
    long absZ = IntegerMagnitude(z);
    long scale;
    __asm {
        mov eax,absY
        mov ecx,absX
        cmp eax,ecx
        jg selected
        mov eax,ecx
    selected:
        mov ecx,absZ
        cmp eax,ecx
        jg selectedZ
        mov eax,ecx
    selectedZ:
        mov scale,eax
    }
    if (scale == 0)
        return 0;
    return FixedProduct(scale, FixedSquareRoot(
        FixedProduct(FixedQuotient(x, scale), FixedQuotient(x, scale)) +
        FixedProduct(FixedQuotient(y, scale), FixedQuotient(y, scale)) +
        FixedProduct(FixedQuotient(z, scale), FixedQuotient(z, scale))));
}



