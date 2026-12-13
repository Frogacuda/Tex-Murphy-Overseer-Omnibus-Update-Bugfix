#pragma once
struct RetailVector;
struct FixedVector {
    long x, y, z;
    FixedVector(long a, long b, long c);
    int equal(FixedVector v);
    int different(FixedVector v);
    FixedVector accumulate(FixedVector v);
    FixedVector cross(FixedVector v);
    long dot(FixedVector v);
    FixedVector plus(FixedVector v);
    FixedVector minus(FixedVector v);
    FixedVector negate();
    FixedVector() {}
    FixedVector rotateX(long degrees);
    FixedVector rotateY(long degrees);
    FixedVector rotateZ(long degrees);
    long length();
    FixedVector normalize();
    FixedVector setSpherical(long radius, long heading, long elevation);
    RetailVector toFloating();
    FixedVector set(long a, long b, long c);
};



