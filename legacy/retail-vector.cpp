extern "C" double sqrt(double);
#pragma intrinsic(sqrt)

#include "retail-vector.h"

double RetailVector::length()
{
    return sqrt(x*x + (y*y + z*z));
}

RetailVector RetailVector::normalize()
{
    double magnitude;
    if ((magnitude = length()) == 0.0) {
        x = 0;
        y = 0;
        z = 0;
        return *this;
    } else {
        x /= magnitude;
        y /= magnitude;
        z /= magnitude;
    }
    return *this;
}

extern "C" RetailVector NormalizedVector(RetailVector value)
{
    value.normalize();
    return value;
}

RetailVector::RetailVector(double a, double b, double c)
{
    x = a;
    y = b;
    z = c;
    return;
}

int RetailVector::equal(RetailVector v)
{
    if (x != v.x || y != v.y || z != v.z) return 0;
    else return 1;
}

int RetailVector::different(RetailVector v)
{
    if (x == v.x && y == v.y && z == v.z) return 0;
    else return 1;
}

RetailVector RetailVector::accumulate(RetailVector v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
}

RetailVector RetailVector::cross(RetailVector v)
{
    return RetailVector(y*v.z - v.y*z, z*v.x - x*v.z, v.y*x - y*v.x);
}

double RetailVector::dot(RetailVector v)
{
    return y*v.y + z*v.z + x*v.x;
}

RetailVector RetailVector::plus(RetailVector v)
{
    return RetailVector(x + v.x, y + v.y, z + v.z);
}

RetailVector RetailVector::minus(RetailVector v)
{
    return RetailVector(x - v.x, y - v.y, z - v.z);
}

RetailVector RetailVector::negate()
{
    return RetailVector(-x, -y, -z);
}

RetailVector RetailVector::set(double a, double b, double c)
{
    x = a;
    y = b;
    z = c;
    return *this;
}





extern "C" double sin(double);
extern "C" double cos(double);
#pragma intrinsic(sin, cos)

RetailVector RetailVector::setSpherical(double radius, double heading, double elevation)
{
    double cosElevation;
    double yaw;
    double elevationRadians;
    yaw = heading * 0.017453292519943295;
    elevationRadians = elevation * -0.017453292519943295;
    cosElevation = cos(elevationRadians);
    x = cosElevation * (radius * sin(yaw));
    y = sin(elevationRadians) * radius;
    z = cosElevation * (radius * cos(yaw));
    return *this;
}

RetailVector VectorFromSpherical(double radius, double heading, double elevation)
{
    RetailVector result;
    result.setSpherical(radius, heading, elevation);
    return result;
}



RetailVector operator*(double scale, RetailVector v)
{
    return RetailVector(v.x * scale, v.y * scale, v.z * scale);
}

RetailVector operator*(RetailVector v, double scale)
{
    return RetailVector(v.x * scale, v.y * scale, v.z * scale);
}

RetailVector operator/(RetailVector v, double scale)
{
    return RetailVector(v.x / scale, v.y / scale, v.z / scale);
}

RetailVector operator/(double numerator, RetailVector v)
{
    return RetailVector(numerator / v.x, numerator / v.y, numerator / v.z);
}

