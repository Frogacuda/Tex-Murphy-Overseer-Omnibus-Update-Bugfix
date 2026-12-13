// Reconstructed x86 fixed-point arithmetic. Function names describe observed behavior.
struct WideParts { unsigned long low; long high; };
struct DivisionParts { int quotient; int remainder; };

extern "C" int FixedFloorToInt(int value)
{
    __asm {
        push eax
        mov eax,value
        sar eax,16
        mov value,eax
        pop eax
    }
    return value;
}

extern "C" int FixedCeilToInt(int value)
{
    __asm {
        push eax
        mov eax,value
        add eax,0FFFFh
        sar eax,16
        mov value,eax
        pop eax
    }
    return value;
}

extern "C" int FixedFloor(int value)
{
    __asm {
        push eax
        mov eax,value
        and eax,0FFFF0000h
        mov value,eax
        pop eax
    }
    return value;
}

extern "C" int FixedCeil(int value)
{
    __asm {
        push eax
        mov eax,value
        add eax,0FFFFh
        and eax,0FFFF0000h
        mov value,eax
        pop eax
    }
    return value;
}

extern "C" int FixedRoundToInt(int value)
{
    __asm {
        push eax
        push edx
        mov eax,value
        mov edx,eax
        sar edx,31
        add eax,8000h
        add eax,edx
        sar eax,16
        mov value,eax
        pop edx
        pop eax
    }
    return value;
}

extern "C" int SignedMultiplyDivide(int value, int multiplier, int divisor)
{
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        mov eax,value
        mov ebx,multiplier
        mov ecx,divisor
        imul ebx
        idiv ecx
        mov value,eax
        pop edx
        pop ecx
        pop ebx
        pop eax
    }
    return value;
}

extern "C" int IntegerSign(int value)
{
    __asm {
        push eax
        push ebx
        mov eax,value
        test eax,eax
        setne bl
        sar eax,31
        or al,bl
        mov value,eax
        pop ebx
        pop eax
    }
    return value;
}

extern "C" unsigned char RotatePatternBit(unsigned short* pattern)
{
    unsigned char bitValue;
    __asm {
        mov eax,pattern
        ror word ptr [eax],1
        setc al
        mov bitValue,al
    }
    return bitValue;
}

extern "C" int DivideWide(const WideParts* value, int divisor)
{
    __asm {
        push eax
        push ebx
        push edx
        mov eax,value
        mov ebx,divisor
        mov edx,[eax+4]
        mov eax,[eax]
        idiv ebx
        mov divisor,eax
        pop edx
        pop ebx
        pop eax
    }
    return divisor;
}

extern "C" void AddWide(WideParts* value, const WideParts* operand)
{
    __asm {
        push eax
        push ebx
        push edx
        mov eax,value
        mov edx,operand
        mov ebx,[edx]
        add [eax],ebx
        mov ebx,[edx+4]
        adc [eax+4],ebx
        pop edx
        pop ebx
        pop eax
    }
}

extern "C" void SubtractWide(WideParts* value, const WideParts* operand)
{
    __asm {
        push eax
        push ebx
        push edx
        mov eax,value
        mov edx,operand
        mov ebx,[edx]
        sub [eax],ebx
        mov ebx,[edx+4]
        sbb [eax+4],ebx
        pop edx
        pop ebx
        pop eax
    }
}

extern "C" int WideToFixed(const WideParts* value)
{
    int result;
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        mov eax,value
        mov edx,[eax]
        mov eax,[eax+4]
        mov ebx,eax
        mov ecx,eax
        sar ebx,31
        xor ecx,ebx
        sub ecx,ebx
        cmp ecx,7FFFh
        ja saturate
        shrd edx,eax,16
        mov eax,edx
        jmp done
        saturate:
        mov edx,7FFFFFFFh
        xor edx,ebx
        sub edx,ebx
        mov eax,edx
        done:
        mov result,eax
        pop edx
        pop ecx
        pop ebx
        pop eax
    }
    return result;
}

extern "C" WideParts MultiplyWide(int value, int multiplier)
{
    WideParts parts;
    WideParts* outParts = &parts;
    __asm {
        push eax
        push edx
        mov eax,value
        mov edx,multiplier
        mov esi,outParts
        imul edx
        mov [esi],eax
        mov [esi+4],edx
        pop edx
        pop eax
    }
    return parts;
}

extern "C" DivisionParts DivideWithRemainder(int value, int divisor)
{
    DivisionParts parts;
    DivisionParts* outParts = &parts;
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        mov eax,value
        mov ebx,divisor
        mov esi,outParts
        mov edx,eax
        sar edx,31
        idiv ebx
        mov [esi],eax
        mov ecx,edx
        sar ecx,31
        mov eax,ebx
        and eax,ecx
        add eax,edx
        add [esi],ecx
        mov [esi+4],eax
        pop edx
        pop ecx
        pop ebx
        pop eax
    }
    return parts;
}

extern "C" void ShiftWideRight(WideParts* value, int count)
{
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        mov eax,value
        mov ecx,count
        mov edx,[eax]
        mov ebx,[eax+4]
        shrd edx,ebx,cl
        sar ebx,cl
        mov [eax],edx
        mov [eax+4],ebx
        pop edx
        pop ecx
        pop ebx
        pop eax
    }
}

extern "C" int IntegerMagnitude(int value)
{
    __asm {
        push eax
        push edx
        mov eax,value
        mov edx,eax
        sar edx,31
        xor eax,edx
        sub eax,edx
        mov value,eax
        pop edx
        pop eax
    }
    return value;
}

class RasterInterpolation {
public:
    int Interpolate(int coordinate, int start, int end, int first, int last);
};

int RasterInterpolation::Interpolate(int coordinate, int start, int end, int first, int last)
{
    if (IntegerMagnitude(end - start) > 0x1999)
        return SignedMultiplyDivide(coordinate - start, last - first, end - start) + first;
    else
        return first;
}

extern "C" void Copy256Words(const unsigned long* source, unsigned long* destination)
{
    __asm {
        push esi
        push edi
        push ecx
        mov esi,source
        mov edi,destination
        mov ecx,256
        rep movsd
        pop ecx
        pop edi
        pop esi
    }
}

extern "C" unsigned char* fontIntensityTables[8];
extern "C" int fontTableUsers;

extern "C" void AcquireFontIntensityTables()
{
    if (!fontTableUsers) {
        for (int level = 0; level < 8; ++level) {
            fontIntensityTables[level] = new unsigned char[256];
            for (int value = 0; value < 256; ++value)
                fontIntensityTables[level][value] = (value * level) / 8;
        }
    }
    ++fontTableUsers;
}

extern "C" void ReleaseFontIntensityTables(int force)
{
    if (fontTableUsers == 1 || force) {
        for (int level = 0; level < 8; ++level) {
            if (fontIntensityTables[level])
                delete [] fontIntensityTables[level];
            fontIntensityTables[level] = 0;
        }
    }
    --fontTableUsers;
}

extern "C" long FixedProduct(long left, long right)
{
    __asm {
        push eax
        push edx
        mov eax,left
        mov edx,right
        imul edx
        shrd eax,edx,16
        mov left,eax
        pop edx
        pop eax
    }
    return left;
}

extern "C" long FixedQuotient(long numerator, long denominator)
{
    __asm {
        push eax
        push ebx
        push edx
        mov eax,numerator
        mov ebx,denominator
        mov edx,eax
        sar edx,16
        shl eax,16
        idiv ebx
        mov numerator,eax
        pop edx
        pop ebx
        pop eax
    }
    return numerator;
}

// Estimate the 16.16 square root from the leading bit, then refine it by
// averaging the estimate with the scaled magnitude divided by that estimate.
extern "C" long FixedSquareRoot(long value)
{
    long result;
    __asm {
        mov eax,value
        push ebx
        push ecx
        push edx
        test eax,eax
        jz finished
        jns magnitudeReady
        neg eax
    magnitudeReady:
        mov ebx,eax
        bsr ecx,ebx
        sub ecx,16
        jl fractional
        shr ecx,1
        adc ecx,0
        shr ebx,cl
    estimateReady:
        push ebp
        mov ebp,eax
        mov ecx,ebx
        xor ebx,ebx
    refine:
        mov eax,ebp
        cdq
        shld edx,eax,16
        shl eax,16
        div ecx
        add ecx,eax
        shr ecx,1
        setb bl
        sub eax,ecx
        mov edx,eax
        sar edx,31
        xor eax,edx
        sub eax,edx
        cmp eax,1
        ja refine
        mov eax,ecx
        add eax,ebx
        pop ebp
    finished:
        pop edx
        pop ecx
        pop ebx
        jmp storeResult
    fractional:
        neg ecx
        shr ecx,1
        shl ebx,cl
        jmp estimateReady
    storeResult:
        mov result,eax
    }
    return result;
}

// Reduce the fixed-point angle to the first quadrant before evaluating the
// polynomial. EBX retains the quadrant information for the final sign.
extern "C" long FixedCosine(long radians)
{
    long result;
    __asm {
        mov eax,radians
        push eax
        mov edx,eax
        sar edx,31
        xor eax,edx
        sub eax,edx
        cmp eax,6487eh
        pop eax
        jle withinTurn
        mov ecx,6487eh
        mov edx,eax
        sar edx,31
        idiv ecx
        mov eax,edx
    withinTurn:
        cmp eax,0
        jge positiveAngle
        add eax,6487eh
    positiveAngle:
        xor ebx,ebx
        cmp eax,3243fh
        jl withinHalf
        mov ebx,2
        sub eax,3243fh
    withinHalf:
        cmp eax,1921fh
        jl withinQuarter
        sub eax,1921fh
        inc ebx
    withinQuarter:
        test ebx,1
        je evaluate
        mov ecx,eax
        mov eax,1921fh
        sub eax,ecx
    evaluate:
        imul eax
        shrd eax,edx,16
        mov esi,eax
        mov ecx,-3670016
        mov edx,eax
        sar edx,16
        shl eax,16
        idiv ecx
        add eax,10000h
        mov ecx,-1966080
        imul esi
        idiv ecx
        add eax,10000h
        mov ecx,-786432
        imul esi
        idiv ecx
        add eax,10000h
        imul esi
        shrd eax,edx,17
        neg eax
        add eax,10000h
        inc ebx
        shl ebx,30
        sar ebx,31
        xor eax,ebx
        sub eax,ebx
        mov result,eax
    }
    return result;
}

// Reduce the fixed-point angle to the first quadrant before evaluating the
// polynomial. EBX retains the quadrant information for the final sign.
extern "C" long FixedSine(long radians)
{
    long result;
    __asm {
        mov eax,radians
        push eax
        mov edx,eax
        sar edx,31
        xor eax,edx
        sub eax,edx
        cmp eax,6487eh
        pop eax
        jle withinTurn
        mov ecx,6487eh
        mov edx,eax
        sar edx,31
        idiv ecx
        mov eax,edx
    withinTurn:
        cmp eax,0
        jge positiveAngle
        add eax,6487eh
    positiveAngle:
        xor ebx,ebx
        cmp eax,3243fh
        jl withinHalf
        mov ebx,80000000h
        sub eax,3243fh
    withinHalf:
        cmp eax,1921fh
        jl withinQuarter
        sub eax,1921fh
        inc ebx
    withinQuarter:
        test ebx,1
        je evaluate
        mov ecx,eax
        mov eax,1921fh
        sub eax,ecx
    evaluate:
        push eax
        imul eax
        shrd eax,edx,16
        mov esi,eax
        mov ecx,-2752512
        mov edx,eax
        sar edx,16
        shl eax,16
        idiv ecx
        add eax,10000h
        mov ecx,-1310720
        imul esi
        idiv ecx
        add eax,10000h
        mov ecx,-393216
        imul esi
        idiv ecx
        add eax,10000h
        pop ecx
        imul ecx
        shrd eax,edx,16
        sar ebx,31
        xor eax,ebx
        sub eax,ebx
        mov result,eax
    }
    return result;
}

// Reduce the slope before evaluating the fixed-point series, then restore its range and sign.
extern "C" long FixedAtan(long slope)
{
    long result;
    __asm {
        pushad
        mov eax,slope
        push eax
        mov edx,eax
        sar edx,1Fh
        xor eax,edx
        sub eax,edx
        je zeroInput
        cmp eax,10000h
        je unitMagnitude
        push eax
        cmp eax,26A0Ah
        jle testMiddleRange
        mov ecx,10000h
        xchg eax,ecx
        mov edx,eax
        sar edx,10h
        shl eax,10h
        idiv ecx
        jmp evaluateSeries
    testMiddleRange:
        cmp eax,6A0Ah
        jle evaluateSeries
        mov edx,10000h
        mov ecx,edx
        sub edx,eax
        add ecx,eax
        mov eax,edx
        mov edx,eax
        sar edx,10h
        shl eax,10h
        idiv ecx
    evaluateSeries:
        mov edi,eax
        imul eax
        shrd eax,edx,10h
        mov esi,eax
        mov eax,edi
        mov ecx,90000h
        imul esi
        idiv ecx
        mov ebx,eax
        mov eax,edi
        mov ecx,70000h
        mov edx,eax
        sar edx,10h
        shl eax,10h
        idiv ecx
        sub ebx,eax
        mov eax,ebx
        imul esi
        shrd eax,edx,10h
        mov eax,edi
        mov ecx,50000h
        mov edx,eax
        sar edx,10h
        shl eax,10h
        idiv ecx
        add eax,ebx
        imul esi
        shrd eax,edx,10h
        mov ebx,eax
        mov eax,edi
        mov ecx,30000h
        mov edx,eax
        sar edx,10h
        shl eax,10h
        idiv ecx
        sub ebx,eax
        mov eax,ebx
        imul esi
        shrd eax,edx,10h
        add eax,edi
        pop edx
        cmp edx,26A0Ah
        jl restoreMiddleRange
        mov ecx,1921Fh
        sub ecx,eax
        mov eax,ecx
        jmp restoreSign
    restoreMiddleRange:
        cmp edx,6A0Ah
        jl restoreSign
        mov ecx,0C90Fh
        sub ecx,eax
        mov eax,ecx
    restoreSign:
        pop edx
        sar edx,1Fh
        xor eax,edx
        sub eax,edx
        jmp saveAngle
    zeroInput:
        pop eax
        popad
        jmp saveAngle
    unitMagnitude:
        pop eax
        popad
        push edx
        mov edx,eax
        sar edx,1Fh
        mov eax,0C90Fh
        xor eax,edx
        sub eax,edx
        pop edx
    saveAngle:
        mov result,eax
    }
    return result;
}

// Handle a vertical axis separately. For other directions, adjust the slope angle by quadrant.
extern "C" long FixedAtan2(long vertical, long horizontal)
{
    long result;
    __asm {
        mov eax,vertical
        mov edx,horizontal
        push ebx
        test edx,edx
        je verticalAxis
        mov ebx,edx
        mov edx,eax
        sar edx,10h
        shl eax,10h
        idiv ebx
        push ebx
        push eax
        call FixedAtan
        pop ebx
        pop ebx
        test ebx,ebx
        jns wrapAngle
        add eax,3243Fh
    wrapAngle:
        test eax,eax
        jns quadrantDone
        add eax,6487Eh
    quadrantDone:
        pop ebx
        jmp saveHeading
    verticalAxis:
        mov edx,eax
        sar edx,1Fh
        mov eax,1921Fh
        xor eax,edx
        sub eax,edx
        pop ebx
    saveHeading:
        mov result,eax
    }
    return result;
}

// The original zero check folds the high word into the low word in EAX.
// Preserve that operand when refining the root, including for negative inputs.
extern "C" unsigned long WideSquareRoot(const WideParts* value)
{
    unsigned long result;
    __asm {
        mov eax,value
        push ebx
        push ecx
        push edx
        push esi
        push edi
        mov edx,[eax+4]
        mov eax,[eax]
        or eax,edx
        jz finished
        test edx,edx
        jns magnitudeReady
        not eax
        not edx
        add eax,1
        adc edx,0
    magnitudeReady:
        mov edi,edx
        mov esi,eax
        or edi,edi
        jz lowWordEstimate
        bsr ecx,edi
        shr ecx,1
        adc ecx,16
        shrd esi,edi,cl
        shr edi,cl
    estimateReady:
        mov ecx,edx
        mov ebx,eax
    refine:
        mov edx,ecx
        mov eax,ebx
        div esi
        add esi,eax
        shr esi,1
        rcl edi,1
        sub eax,esi
        mov edx,eax
        sar edx,31
        xor eax,edx
        sub eax,edx
        cmp eax,1
        ja refine
        mov eax,esi
        and edi,1
        add eax,edi
    finished:
        pop edi
        pop esi
        pop edx
        pop ecx
        pop ebx
        jmp saveResult
    lowWordEstimate:
        bsr ecx,esi
        neg ecx
        add ecx,32
        shr ecx,1
        shl esi,cl
        shr esi,16
        jmp estimateReady
    saveResult:
        mov result,eax
    }
    return result;
}
