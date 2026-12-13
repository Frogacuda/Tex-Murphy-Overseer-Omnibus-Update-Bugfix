#pragma pack(1)
#if RETAIL_ROUTINE == 0x4eea24
struct Index
{
    int v;
};
struct TLVertex
{
    float x, y;
    char remain[24];
};
struct Scene
{
    char pad[0x3b4];
    TLVertex *vertices;
};
struct HitTester
{
    char pad[0x114];
    Scene *scene;
    void TriangleWeights(int, int, int, float *);
};
void HitTester::TriangleWeights(int x, int y, int first, float *weights)
{
    float sum;
    int previousX;
    float previousY;
    float index;
    int currentX;
    float currentY;
    float area;
    float next;
    previousY = 0.0f;
    sum = scene->vertices[first + 2].x - x;
    index = scene->vertices[first + 2].y - y;
    for (previousX = 0; previousX < 3; previousX++)
    {
        area = scene->vertices[((struct Index *)&first)->v + previousX].x - x;
        next = scene->vertices[((struct Index *)&first)->v + previousX].y - y;
        currentY = sum * next - area * index;
        previousY += currentY;
        currentX = previousX + 1;
        if (currentX == 3)
            currentX = 0;
        weights[currentX] = currentY;
        sum = area;
        index = next;
    }
    weights[3] = previousY;
    return;
}
#endif
