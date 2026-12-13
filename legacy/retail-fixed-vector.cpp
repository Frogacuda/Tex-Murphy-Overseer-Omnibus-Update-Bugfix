extern "C" long FixedProduct(long, long);

#include "retail-fixed-vector.h"

int FixedVector::equal(FixedVector operand)
{
    if (x != operand.x || y != operand.y || z != operand.z) return 0;
    else return 1;
}

FixedVector::FixedVector(long a, long b, long c)
{
    x = a;
    y = b;
    z = c;
    return;
}



int FixedVector::different(FixedVector v)
{
    if (x == v.x && y == v.y && z == v.z) return 0;
    else return 1;
}

FixedVector FixedVector::accumulate(FixedVector v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
}

FixedVector FixedVector::cross(FixedVector v)
{
    return FixedVector(FixedProduct(y, v.z) - FixedProduct(v.y, z), FixedProduct(v.x, z) - FixedProduct(x, v.z), FixedProduct(x, v.y) - FixedProduct(v.x, y));
}

long FixedVector::dot(FixedVector v)
{
    return FixedProduct(y, v.y) + FixedProduct(z, v.z) + FixedProduct(x, v.x);
}

FixedVector FixedVector::plus(FixedVector v)
{
    return FixedVector(x + v.x, y + v.y, z + v.z);
}

FixedVector FixedVector::minus(FixedVector v)
{
    return FixedVector(x - v.x, y - v.y, z - v.z);
}

FixedVector FixedVector::negate()
{
    return FixedVector(-x, -y, -z);
}

FixedVector FixedVector::set(long a, long b, long c)
{
    x = a;
    y = b;
    z = c;
    return *this;
}



extern "C" long FixedQuotient(long numerator, long denominator);
extern "C" long FixedAtan2(long dx, long dz);

FixedVector operator*(long scale, FixedVector v)
{
    return FixedVector(FixedProduct(scale, v.x), FixedProduct(scale, v.y), FixedProduct(scale, v.z));
}

FixedVector operator*(FixedVector v, long scale)
{
    return FixedVector(FixedProduct(scale, v.x), FixedProduct(scale, v.y), FixedProduct(scale, v.z));
}

FixedVector operator/(FixedVector v, long scale)
{
    return FixedVector(FixedQuotient(v.x, scale), FixedQuotient(v.y, scale), FixedQuotient(v.z, scale));
}

FixedVector operator/(long scale, FixedVector v)
{
    return FixedVector(FixedQuotient(scale, v.x), FixedQuotient(scale, v.y), FixedQuotient(scale, v.z));
}

long FixedHeading(FixedVector from, FixedVector to)
{
    long dx = to.x - from.x;
    long dz = to.z - from.z;
    return FixedProduct(0x394bb8, FixedAtan2(dx, dz));
}

extern "C" void* memset(void*, int, unsigned);
#pragma intrinsic(memset)

struct FixedMatrix {
    long values[16];
    FixedMatrix();
    void identity();
};

FixedMatrix::FixedMatrix()
{
    identity();
    return;
}

void FixedMatrix::identity()
{
    long* diagonal = values;
    memset(values, 0, sizeof(values));
    *diagonal = 0x10000;
    diagonal += 5;
    *diagonal = 0x10000;
    diagonal += 5;
    *diagonal = 0x10000;
    diagonal += 5;
    *diagonal = 0x10000;
    return;
}


FixedVector FixedVector::normalize()
{
    long magnitude = length();
    if (magnitude == 0)
        return *this;
    x = FixedQuotient(x, magnitude);
    y = FixedQuotient(y, magnitude);
    z = FixedQuotient(z, magnitude);
    return *this;
}

FixedVector NormalizedFixedVector(FixedVector value)
{
    value.normalize();
    return value;
}

FixedVector FixedVectorFromSpherical(long radius, long heading, long elevation)
{
    FixedVector value;
    value.setSpherical(radius, heading, elevation);
    return value;
}

long FixedVectorLength(FixedVector value)
{
    return value.length();
}

FixedVector FixedVectorFromComponents(long x, long y, long z)
{
    return FixedVector(x, y, z);
}


