struct ArchiveListNode {
    ArchiveListNode* previous;
    ArchiveListNode* next;
    void* value;
};

class ArchiveList {
    ArchiveListNode* head;
    ArchiveListNode* cursor;
    int count;
    int index;
public:
    ArchiveList();
    ~ArchiveList();
    unsigned char InsertAfter(void*);
    unsigned char InsertBefore(void*);
    unsigned char Append(void*);
    void* Last();
    void* At(int position);
    void* Previous();
    int Count();
    int LastIndex();
    int Index();
    void* First();
    void* Current();
    void* Next();

    void Remove();
    void DeleteCurrent();
    void DeletePathEntry() { delete (char*)Current(); Remove(); }
    void ListPaths();
    int RemovePath(char*);
    ArchiveList* Entries() { return this; }
};

int ArchiveList::Count() { return count; }
int ArchiveList::LastIndex() { return count - 1; }
int ArchiveList::Index() { return index; }
void* ArchiveList::Current() { return cursor->value; }

void* ArchiveList::First() {
    if (!head) return 0;
    index = 0;
    cursor = head;
    return cursor->value;
}

void* ArchiveList::Next() {
    if (Count()) {
        index = (index + 1) % count;
        cursor = cursor->next;
        return cursor->value;
    }
    return 0;
}



ArchiveList::ArchiveList() {
    head = 0;
    cursor = 0;
    count = 0;
    index = 0;
}

unsigned char ArchiveList::InsertAfter(void* value) {
    ArchiveListNode* node = new ArchiveListNode;
    if (!node) return 0;
    node->value = value;
    if (count) {
        node->previous = cursor;
        node->next = cursor->next;
        cursor->next->previous = node;
        cursor->next = node;
        ++index;
    } else {
        head = node;
        node->next = node;
        node->previous = node;
    }
    cursor = node;
    ++count;
    return 1;
}

unsigned char ArchiveList::InsertBefore(void* value) {
    ArchiveListNode* node = new ArchiveListNode;
    if (!node) return 0;
    node->value = value;
    if (count) {
        node->previous = cursor->previous;
        node->next = cursor;
        cursor->previous->next = node;
        cursor->previous = node;
        if (!index) head = node;
    } else {
        head = node;
        node->next = node;
        node->previous = node;
    }
    cursor = node;
    ++count;
    return 1;
}

unsigned char ArchiveList::Append(void* value) {
    if (Count()) {
        First();
        Previous();
    }
    return InsertAfter(value);
}

void* ArchiveList::Last() {
    if (Count()) {
        First();
        return Previous();
    } else return 0;
}

void ArchiveList::Remove() {
    if (count > 1) {
        if (cursor == head) head = cursor->next;
        cursor->next->previous = cursor->previous;
        cursor->previous->next = cursor->next;
        ArchiveListNode* next = cursor->next;
        delete cursor;
        cursor = next;
        --count;
        index %= count;
    } else if (count == 1) {
        count = 0;
        head = 0;
        delete cursor;
        cursor = 0;
    }
}
ArchiveList::~ArchiveList() {
    for (index = 0; index < count; ++index) {
        ArchiveListNode* next = cursor->next;
        delete cursor;
        cursor = next;
    }
}
void* ArchiveList::At(int position) {
    if (!count) return 0;
    if (count == 1) return cursor->value;
    position %= count;
    if (position == index + 1) return Next();
    if (position == index) return cursor->value;
    if (!position) return First();
    if (position + 1 == index) return Previous();
    First();
    int step[1]; step[0] = count / 2;
    if (position > step[0]) {
        int distance[1]; distance[0] = count - position;
        for (step[0] = 0; step[0] < distance[0]; ++step[0]) Previous();
    } else {
        for (step[0] = 0; step[0] < position; ++step[0]) Next();
    }
    return cursor->value;
}
void* ArchiveList::Previous() {
    if (Count()) {
        index = (count + index - 1) % count;
        cursor = cursor->previous;
        return cursor->value;
    }
    return 0;
}

struct ArchivePathFields {
    unsigned char drive, reserved;
    char filename[13];
    char path[1];
};
extern "C" const char archiveListingFormat[];
extern "C" int printf(const char*, ...);

void ArchiveList::ListPaths() {
    Entries()->First();
    for (int i = 0; i <= LastIndex(); ++i) {
        printf(archiveListingFormat,
               ((ArchivePathFields*)Entries()->Current())->drive,
               ((ArchivePathFields*)Entries()->Current())->path,
               ((ArchivePathFields*)Entries()->Current())->filename);
        Entries()->Next();
    }
}
extern "C" const char archiveRemovalFormat[];
extern "C" int sprintf(char*, const char*, ...);
extern "C" char* strstr(const char*, const char*);

int ArchiveList::RemovePath(char* name) {
    struct { char pathname[272]; int index; } entry;
    entry.index = 0;
    Entries()->First();
    for (entry.index = 0; entry.index <= LastIndex(); ++entry.index) {
        sprintf(entry.pathname, archiveRemovalFormat,
                ((ArchivePathFields*)Entries()->Current())->drive,
                ((ArchivePathFields*)Entries()->Current())->path,
                ((ArchivePathFields*)Entries()->Current())->filename);
        if (strstr(entry.pathname, name)) {
            DeletePathEntry();
            return 0;
        } else {
            Entries()->Next();
        }
    }
    return -1;
}
void ArchiveList::DeleteCurrent() {
    delete (char*)Current();
    Remove();
}

#pragma pack(push, 1)
struct TrackedArchive {
    unsigned char drive, reserved;
    char filename[13];
    char path[0x137];
    unsigned char* directory;
    unsigned char details[12];
    int handle;
};
#pragma pack(pop)

extern "C" const char closeAllFormat[];
extern "C" __declspec(dllimport) int __stdcall _lclose(int);

class ArchiveCleanup : public ArchiveList {
public:
    int CloseAll();
};

int ArchiveCleanup::CloseAll() {
    struct { int index, last; char pathname[272]; } walk;
    walk.last = LastIndex();
    Entries()->First();
    for (walk.index = 0; walk.index <= walk.last; ++walk.index) {
        if (((TrackedArchive*)Entries()->Current())->directory)
            delete[] ((TrackedArchive*)Entries()->Current())->directory;
        if (_lclose(((TrackedArchive*)Entries()->Current())->handle) == -1)
            return -1;
        sprintf(walk.pathname, closeAllFormat,
                ((TrackedArchive*)Entries()->Current())->drive,
                ((TrackedArchive*)Entries()->Current())->path,
                ((TrackedArchive*)Entries()->Current())->filename);
        RemovePath(walk.pathname);
    }
    return 0;
}
class ArchiveListEnds : public ArchiveList {
public:
    void* PopFront();
    void* PopBack();
};

void* ArchiveListEnds::PopFront() {
    void* value = First();
    Remove();
    return value;
}

void* ArchiveListEnds::PopBack() {
    First();
    void* value = Previous();
    Remove();
    Previous();
    return value;
}
