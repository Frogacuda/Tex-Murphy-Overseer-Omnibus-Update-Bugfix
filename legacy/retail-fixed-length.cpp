extern "C" int IntegerMagnitude(int);
extern "C" long FixedSquareRoot(long);
extern "C" long FixedProduct(long, long);
extern "C" long FixedQuotient(long, long);

long FixedPlaneLength(long x, long y)
{
    long absX = IntegerMagnitude(x);
    long absY = IntegerMagnitude(y);
    long maximum;
    __asm {
        mov eax,absY
        mov ecx,absX
        cmp eax,ecx
        jg selected
        mov eax,ecx
    selected:
        mov maximum,eax
    }
    if (maximum == 0)
        return 0;
    return FixedProduct(maximum, FixedSquareRoot(
        FixedProduct(FixedQuotient(x, maximum), FixedQuotient(x, maximum)) +
        FixedProduct(FixedQuotient(y, maximum), FixedQuotient(y, maximum))));
}

