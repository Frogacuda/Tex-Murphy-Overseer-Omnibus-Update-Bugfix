#pragma pack(1)
#if RETAIL_ROUTINE == 0x48bd49
extern "C" unsigned char data0048bd49_534ea8[];
struct Target0048bd49_004D35AA { unsigned fn0048bd49_004D35AA(unsigned, unsigned, unsigned); };
struct Field0048bd49_8193_unsignedchar { char prefix[8193]; unsigned char value; };
extern "C" unsigned global0048bd49_0053321C;
struct RetailRecord0048bd49 {
    unsigned fn0048bd49_0048BDA2(unsigned, unsigned);
    void operation0048bd49Void();
};
void RetailRecord0048bd49::operation0048bd49Void()
{
    unsigned char local256[256];
    ((Target0048bd49_004D35AA*)(global0048bd49_0053321C))->fn0048bd49_004D35AA(23, (unsigned)&(local256), 256);
    ((Field0048bd49_8193_unsignedchar*)(this))->value = 0;
    fn0048bd49_0048BDA2((unsigned)data0048bd49_534ea8, (unsigned)&(local256));
}

#endif
