#pragma pack(push, 1)
class RetailRichEditDocument {
    char unknown000[0x2a2];
    int objectCacheInvalid;
public:
    void invalidateObjectCache();
};
#pragma pack(pop)
void RetailRichEditDocument::invalidateObjectCache() { objectCacheInvalid = 1; }
