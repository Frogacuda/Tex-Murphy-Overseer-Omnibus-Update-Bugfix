#include "retail-fixed-vector.h"

extern "C" long FixedProduct(long, long);
extern "C" long FixedSine(long);
extern "C" long FixedCosine(long);

FixedVector FixedVector::rotateX(long degrees)
{
    long angle = FixedProduct(-0x477, degrees);
    long originalZ = z;
    long cosTheta = FixedCosine(angle);
    long sine = FixedSine(angle);
    z = FixedProduct(z, cosTheta) - FixedProduct(y, sine);
    y = FixedProduct(y, cosTheta) + FixedProduct(originalZ, sine);
    return *this;
}

FixedVector FixedVector::rotateY(long degrees)
{
    long theta = FixedProduct(-0x477, degrees);
    long previous = x;
    long cosine = FixedCosine(theta);
    long sine = FixedSine(theta);
    x = FixedProduct(x, cosine) - FixedProduct(z, sine);
    z = FixedProduct(z, cosine) + FixedProduct(previous, sine);
    return *this;
}

FixedVector FixedVector::rotateZ(long degrees)
{
    long theta = FixedProduct(-0x477, degrees);
    long saved = y;
    long cosTheta = FixedCosine(theta);
    long sine = FixedSine(theta);
    y = FixedProduct(y, cosTheta) - FixedProduct(x, sine);
    x = FixedProduct(saved, sine) + FixedProduct(x, cosTheta);
    return *this;
}
