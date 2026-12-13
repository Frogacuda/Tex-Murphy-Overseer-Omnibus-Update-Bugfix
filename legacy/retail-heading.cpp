extern "C" double atan2(double, double);
#pragma intrinsic(atan2)

struct HeadingPoint {
    double x, y, z;
};

double HeadingBetween(HeadingPoint from, HeadingPoint to)
{
    double dx = to.x - from.x;
    double dz = to.z - from.z;
    double heading = atan2(dx, dz);
    if (heading < 0.0)
        heading += 6.283185307179586;
    return heading *= 57.29577951308232;
}

