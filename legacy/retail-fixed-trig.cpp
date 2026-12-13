#include "retail-fixed-vector.h"

extern "C" long FixedProduct(long, long);
extern "C" long FixedCosine(long);
extern "C" long FixedSine(long);

FixedVector FixedVector::setSpherical(long radius, long heading, long elevation)
{
    long headingRadians = FixedProduct(0x477, heading);
    long inclination = FixedProduct(-0x477, elevation);
    long cosElevation = FixedCosine(inclination);
    x = FixedProduct(FixedProduct(radius, FixedSine(headingRadians)), cosElevation);
    y = FixedProduct(radius, FixedSine(inclination));
    z = FixedProduct(FixedProduct(radius, FixedCosine(headingRadians)), cosElevation);
    return *this;
}

