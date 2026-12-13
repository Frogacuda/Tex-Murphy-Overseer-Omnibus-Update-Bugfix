extern "C" int decoderOffset;
extern "C" {
extern int decoderFirst, decoderLength;
extern unsigned char *decoderInput, *decoderOutput, *decoderWorkspace, *decoderWorkspaceEnd;
extern int decoderInputMode, decoderOption;
extern unsigned char* decoderAux;
void InitializeArchiveDecoder();
int NextArchiveSymbol();

int DecodeArchiveData(int first, int length, unsigned char* output, unsigned char* aux,
                      unsigned char* workspace, unsigned char* input,
                      unsigned short inputMode, int reserved, unsigned short option) {
    decoderFirst = first;
    decoderLength = length;
    decoderInput = input;
    decoderInputMode = inputMode;
    if (!decoderInputMode) decoderAux = aux;
    decoderOutput = output;
    decoderOption = option;
    decoderWorkspace = workspace;
    decoderWorkspaceEnd = workspace + 0x4000;
    InitializeArchiveDecoder();
    int symbol;
    do {
        symbol = NextArchiveSymbol();
        if (symbol >= 0) *decoderOutput++ = (unsigned char)symbol;
    } while (symbol != -1);
    return decoderOutput - output;
}
}
extern "C" {
extern int initialCodeBits, clearCode, endCode, codeWidth, widthLimit, nextCode;
extern int decoderState, decoderBitCount, decoderOffset, decoderPending, decoderStarting;
extern unsigned char decoderStack[], *decoderStackTop;
void ResetArchiveCodes();

void InitializeArchiveDecoder() {
    decoderState = 2;
    decoderBitCount = 0;
    decoderOffset = 0;
    decoderPending = 0;
    clearCode = 1 << initialCodeBits;
    endCode = clearCode + 1;
    decoderStarting = 1;
    ResetArchiveCodes();
}

void ResetArchiveCodes() {
    codeWidth = initialCodeBits + 1;
    widthLimit = clearCode * 2;
    nextCode = clearCode + 2;
    decoderStackTop = decoderStack;
}
}

extern "C" int RefillArchiveCodes();
extern "C" int ReadArchiveCode() {
    struct { int bits, result, byteIndex, added; } read;
    if ((int)(codeWidth + decoderOffset) > decoderBitCount) {
        if (!decoderInputMode) {
            decoderAux[0] = decoderAux[decoderState - 2];
            decoderAux[1] = decoderAux[decoderState - 1];
        }
        read.added = RefillArchiveCodes();
        decoderOffset += (0 - decoderBitCount) + 16;
        decoderState = read.added + 2;
        decoderBitCount = decoderState << 3;
    }
    read.byteIndex = decoderOffset >> 3;
    read.bits = decoderAux[read.byteIndex + 2];
    read.bits <<= 8;
    read.bits |= decoderAux[read.byteIndex + 1];
    read.bits <<= 8;
    read.bits |= decoderAux[read.byteIndex];
    read.bits >>= decoderOffset & 7;
    read.result = read.bits & ((1 << codeWidth) - 1);
    decoderOffset += codeWidth;
    return read.result;
}
extern "C" __declspec(dllimport) unsigned __stdcall _lread(int, void*, unsigned);
extern "C" int RefillArchiveCodes() {
    int bytes = decoderLength < 8192 ? decoderLength : 8192;
    if (decoderInputMode) {
        decoderAux = decoderInput - 2;
        decoderInput += bytes;
    } else {
        bytes = _lread(decoderFirst, decoderAux + 2, bytes);
    }
    decoderLength -= bytes;
    if (decoderOption) {
        int i[1];
        for (i[0] = 0; i[0] < bytes; ++i[0])
            decoderAux[i[0] + 2] = decoderAux[i[0] + 2] ^ 5;
    }
    return bytes;
}

extern "C" int previousArchiveCode, firstArchiveByte;
extern "C" int clearCodeSlot[1];
extern "C" int endCodeSlot[1];
extern "C" int NextArchiveSymbol() {
    struct { int code, incoming; } symbol;
    if (decoderStarting) {
        decoderStarting = 0;
        do { symbol.code = ReadArchiveCode(); } while (symbol.code == clearCodeSlot[0]);
        firstArchiveByte = previousArchiveCode = symbol.code;
        return symbol.code;
    }
    if (decoderStackTop > decoderStack) return *--decoderStackTop;
    symbol.code = ReadArchiveCode();
    if (symbol.code == clearCodeSlot[0]) {
        ResetArchiveCodes();
        do { symbol.code = ReadArchiveCode(); } while (symbol.code == clearCodeSlot[0]);
        firstArchiveByte = previousArchiveCode = symbol.code;
        return symbol.code;
    }
    if (symbol.code == endCodeSlot[0]) return -1;
    symbol.incoming = symbol.code;
    if (symbol.code >= nextCode) {
        *decoderStackTop++ = (unsigned char)firstArchiveByte;
        symbol.code = previousArchiveCode;
    }
    while (symbol.code >= clearCodeSlot[0]) {
        *decoderStackTop++ = decoderWorkspaceEnd[symbol.code];
        symbol.code = ((unsigned short*)decoderWorkspace)[symbol.code];
    }
    firstArchiveByte = symbol.code;
    symbol.code = nextCode;
    if (symbol.code < 8192) {
        ((unsigned short*)decoderWorkspace)[symbol.code] = (unsigned short)previousArchiveCode;
        decoderWorkspaceEnd[symbol.code] = (unsigned char)firstArchiveByte;
        ++nextCode;
        if (nextCode >= widthLimit && codeWidth < 13) {
            ++codeWidth;
            widthLimit <<= 1;
        }
    }
    previousArchiveCode = symbol.incoming;
    return firstArchiveByte;
}
