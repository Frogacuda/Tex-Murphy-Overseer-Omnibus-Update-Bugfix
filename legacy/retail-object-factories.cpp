#pragma pack(1)
struct Surface250 {
    char storage[246];
    Surface250(int width, int height);
    virtual Surface250* create(int width, int height);
};
Surface250* Surface250::create(int width, int height)
{
    return new Surface250(width, height);
}
struct Object16 { char storage[16]; Object16(int, int); };
extern "C" Object16* createObject16(int a, int b)
{
    Object16* object = new Object16(a, b);
    return object;
}
struct ModelessView {
    char storage[281];
    ModelessView();
    int showModeless(int);
};
extern "C" ModelessView* modelessView;
extern "C" int openModelessView()
{
    if (!modelessView) {
        modelessView = new ModelessView;
        modelessView->showModeless(0);
        return 1;
    }
    return 0;
}
struct IndexedImage {
    int field0;
    unsigned char* data;
    IndexedImage();
    ~IndexedImage();
};
struct ImageSlot { IndexedImage* image; unsigned char* data; };
struct ImageArchive { char* open(char* path, int mode); void close(char* archive); int read(char* archive, char* member, unsigned char** out); };
extern "C" ImageArchive* imageArchive;

#define IMAGE_SLOTS(Type, Offset) \
struct Type { char prefix[Offset]; ImageSlot slots[1]; void load(char*, char*, int); void loadRange(char*, char*, int, int); }; \
void Type::load(char* archive, char* member, int index) { \
    ImageSlot* slot = &slots[index]; \
    if (slot->data) { delete [] slot->data; slot->data = 0; } \
    if (slot->image) delete slot->image; \
    if (imageArchive->read(archive, member, &slot->data) != -1) { \
        slot->image = new IndexedImage; \
        slot->image->data = slot->data; \
    } \
}
IMAGE_SLOTS(Slots431328, 0x117d)
IMAGE_SLOTS(Slots43F2FB, 0x1c9)
IMAGE_SLOTS(Slots48EC72, 0x7a9)

extern "C" int __cdecl sprintf(char*, const char*, ...);

void Slots431328::loadRange(char* path, char* pattern, int count, int first)
{
    char* archive = imageArchive->open(path, 0);
    char member[20];
    for (int index = first; index < (count * 1) + first; ++index) {
        sprintf(member, pattern, index);
        load(archive, member, index);
    }
    imageArchive->close(archive);
}
