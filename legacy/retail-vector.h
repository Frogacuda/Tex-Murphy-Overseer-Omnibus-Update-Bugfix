#pragma once
struct FixedVector;
struct RetailVector {
    double x, y, z;
    RetailVector(double a, double b, double c);
    int equal(RetailVector v);
    int different(RetailVector v);
    RetailVector accumulate(RetailVector v);
    RetailVector cross(RetailVector v);
    double dot(RetailVector v);
    RetailVector plus(RetailVector v);
    RetailVector minus(RetailVector v);
    RetailVector negate();
    RetailVector set(double a, double b, double c);
    RetailVector() {}
    RetailVector setSpherical(double radius, double heading, double elevation);
    double length();
    RetailVector normalize();
    FixedVector toFixed();
};

