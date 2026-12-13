struct Vector3 { float x, y, z; };
struct MatrixData { float m[4][4]; };
extern "C" const MatrixData sceneIdentity = {{
    { 1, 0, 0, 0 },
    { 0, 1, 0, 0 },
    { 0, 0, 1, 0 },
    { 0, 0, 0, 1 }
}};

class SceneMatrix : public MatrixData {
public:
    SceneMatrix() { Identity(); }
    SceneMatrix& Multiply(const SceneMatrix& right);
    SceneMatrix& Identity();
    SceneMatrix& Transpose();
    SceneMatrix& Translate(const Vector3& v);
    SceneMatrix& Translate(float x, float y, float z);
    SceneMatrix& Scale(const Vector3& v);
    SceneMatrix& Scale(float x, float y, float z);
    SceneMatrix& RotateX(float sine, float cosine);
    SceneMatrix& RotateY(float sine, float cosine);
    SceneMatrix& RotateZ(float sine, float cosine);
};

class SceneCamera {
    unsigned char unknown00[0x20];
    SceneMatrix view, world, orientation;
    void UpdateView();
public:
    void SetPosition(float x, float y, float z);
    void ResetPosition(float x, float y, float z);
    void GetPosition(float* x, float* y, float* z);
    void GetWorldAxisY(float* vector);
    void GetWorldAxisZ(float* vector);
    void GetViewPosition(float* x, float* y, float* z);
};

SceneMatrix& SceneMatrix::Identity()
{
    *(MatrixData*)this = sceneIdentity;
    return *this;
}

MatrixData* SetIdentity(MatrixData* matrix)
{
    *matrix = sceneIdentity;
    return matrix;
}

SceneMatrix& SceneMatrix::Transpose()
{
    float saved;
    saved = m[0][1];
    m[0][1] = m[1][0];
    m[1][0] = saved;
    saved = m[0][2];
    m[0][2] = m[2][0];
    m[2][0] = saved;
    saved = m[1][2];
    m[1][2] = m[2][1];
    m[2][1] = saved;
    saved = m[0][3];
    m[0][3] = m[3][0];
    m[3][0] = saved;
    saved = m[1][3];
    m[1][3] = m[3][1];
    m[3][1] = saved;
    saved = m[2][3];
    m[2][3] = m[3][2];
    m[3][2] = saved;
    return *this;
}

MatrixData* TransposeMatrix(MatrixData* matrix)
{
    float saved;
    saved = matrix->m[0][1];
    matrix->m[0][1] = matrix->m[1][0];
    matrix->m[1][0] = saved;
    saved = matrix->m[0][2];
    matrix->m[0][2] = matrix->m[2][0];
    matrix->m[2][0] = saved;
    saved = matrix->m[1][2];
    matrix->m[1][2] = matrix->m[2][1];
    matrix->m[2][1] = saved;
    saved = matrix->m[0][3];
    matrix->m[0][3] = matrix->m[3][0];
    matrix->m[3][0] = saved;
    saved = matrix->m[1][3];
    matrix->m[1][3] = matrix->m[3][1];
    matrix->m[3][1] = saved;
    saved = matrix->m[2][3];
    matrix->m[2][3] = matrix->m[3][2];
    matrix->m[3][2] = saved;
    return matrix;
}

SceneMatrix& SceneMatrix::Translate(const Vector3& v)
{
    SceneMatrix transform;
    transform.m[3][0] = v.x;
    transform.m[3][1] = v.y;
    transform.m[3][2] = v.z;
    Multiply(transform);
    return *this;
}

SceneMatrix& SceneMatrix::Translate(float x, float y, float z)
{
    SceneMatrix transform;
    transform.m[3][0] = x;
    transform.m[3][1] = y;
    transform.m[3][2] = z;
    Multiply(transform);
    return *this;
}

SceneMatrix& SceneMatrix::Scale(const Vector3& v)
{
    SceneMatrix transform;
    // The DVD writes all three scale components to the first diagonal element.
    transform.m[0][0] = v.x;
    transform.m[0][0] = v.y;
    transform.m[0][0] = v.z;
    Multiply(transform);
    return *this;
}

SceneMatrix& SceneMatrix::Scale(float x, float y, float z)
{
    SceneMatrix transform;
    // The DVD writes all three scale components to the first diagonal element.
    transform.m[0][0] = x;
    transform.m[0][0] = y;
    transform.m[0][0] = z;
    Multiply(transform);
    return *this;
}

SceneMatrix& SceneMatrix::RotateX(float sine, float cosine)
{
    SceneMatrix transform;
    transform.m[1][1] = cosine;
    transform.m[1][2] = -sine;
    transform.m[2][1] = sine;
    transform.m[2][2] = cosine;
    Multiply(transform);
    return *this;
}

SceneMatrix& SceneMatrix::RotateY(float sine, float cosine)
{
    SceneMatrix transform;
    transform.m[0][0] = cosine;
    transform.m[0][2] = -sine;
    transform.m[2][0] = sine;
    transform.m[2][2] = cosine;
    Multiply(transform);
    return *this;
}

SceneMatrix& SceneMatrix::RotateZ(float sine, float cosine)
{
    SceneMatrix transform;
    transform.m[0][0] = cosine;
    transform.m[0][1] = -sine;
    transform.m[1][0] = sine;
    transform.m[1][1] = cosine;
    Multiply(transform);
    return *this;
}

void SceneCamera::SetPosition(float x, float y, float z)
{
    world.m[3][0] = x;
    world.m[3][1] = y;
    world.m[3][2] = z;
    UpdateView();
}

void SceneCamera::ResetPosition(float x, float y, float z)
{
    world.Identity();
    world.m[3][0] = x;
    world.m[3][1] = y;
    world.m[3][2] = z;
    orientation.Identity();
    UpdateView();
}

void SceneCamera::GetPosition(float* x, float* y, float* z)
{
    *x = world.m[3][0];
    *y = world.m[3][1];
    *z = world.m[3][2];
}

void SceneCamera::GetViewPosition(float* x, float* y, float* z)
{
    *x = view.m[3][0];
    *y = view.m[3][1];
    *z = view.m[3][2];
}


void SceneCamera::GetWorldAxisY(float* vector)
{
    vector[0] = world.m[1][0];
    vector[1] = world.m[1][1];
    vector[2] = world.m[1][2];
}

void SceneCamera::GetWorldAxisZ(float* vector)
{
    vector[0] = world.m[2][0];
    vector[1] = world.m[2][1];
    vector[2] = world.m[2][2];
}
