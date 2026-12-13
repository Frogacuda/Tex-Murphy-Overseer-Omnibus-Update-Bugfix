#include "retail-vector.h"
#include "retail-fixed-vector.h"

RetailVector FixedVector::toFloating()
{
    return RetailVector(x / 65536.0, y / 65536.0, z / 65536.0);
}

FixedVector RetailVector::toFixed()
{
    return FixedVector((long)(x * 65536.0), (long)(y * 65536.0), (long)(z * 65536.0));
}

