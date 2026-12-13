#pragma pack(1)
#if RETAIL_ROUTINE == 0x50ec90
extern "C"
{
    typedef void (*FormatProc)();
    extern FormatProc formatEntry;
    void formatFloat();
    extern FormatProc assignmentEntry;
    void assignFloat();
    extern FormatProc conversionEntry;
    void convertFloat();
    extern FormatProc decimalEntry;
    void setDecimal();
    extern FormatProc generalEntry;
    void formatGeneral();
    extern FormatProc fallbackEntry;
    void formatGeneral();
    void installFloatServices()
    {
        formatEntry = formatFloat;
        assignmentEntry = assignFloat;
        conversionEntry = convertFloat;
        decimalEntry = setDecimal;
        generalEntry = formatGeneral;
        fallbackEntry = formatGeneral;
    }
}
#endif
