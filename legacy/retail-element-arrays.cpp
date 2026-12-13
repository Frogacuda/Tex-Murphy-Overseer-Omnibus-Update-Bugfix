#pragma pack(1)
#if RETAIL_ROUTINE == 0x4f8ee0
struct Element
{
    ~Element();
    char data[96];
};
struct ElementArray
{
    Element *items;
    ~ElementArray();
};
ElementArray::~ElementArray()
{
    if (items)
    {
        delete[] items;
    }
    return;
}
#endif

#if RETAIL_ROUTINE == 0x4fe1c0
struct Node
{
    int a, b;
    char *buffer;
    ~Node()
    {
        if (buffer)
            delete[] buffer;
    }
}; // Instantiate the VC4.2 vector deleting destructor for this element type.
void instantiateNodeArray(int n)
{
    Node *p = new Node[n];
    delete[] p;
}
#endif
