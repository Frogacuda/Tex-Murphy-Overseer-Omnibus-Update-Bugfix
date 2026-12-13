extern "C" double sin(double), cos(double);
#pragma intrinsic(sin,cos)
struct DoubleVector { double x,y,z; DoubleVector rotateX(double); DoubleVector rotateY(double); DoubleVector rotateZ(double); };
DoubleVector DoubleVector::rotateX(double degrees)
{
    double radians, saved, cosAngle, sine;
    radians = degrees * (-0.017453292519943295);
    saved = z;
    cosAngle = cos(radians);
    sine = sin(radians);
    z = z * cosAngle - y * sine;
    y = y * cosAngle + sine * saved;
    return *this;
}
