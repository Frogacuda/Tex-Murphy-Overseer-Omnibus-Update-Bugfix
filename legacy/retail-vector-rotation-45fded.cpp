extern "C" double sin(double), cos(double);
#pragma intrinsic(sin,cos)
struct DoubleVector { double x,y,z; DoubleVector rotateX(double); DoubleVector rotateY(double); DoubleVector rotateZ(double); };
DoubleVector DoubleVector::rotateY(double degrees)
{
    double angle, saved, cosTheta, sine;
    angle = degrees * (-0.017453292519943295);
    saved = x;
    cosTheta = cos(angle);
    sine = sin(angle);
    x = x * cosTheta - z * sine;
    z = z * cosTheta + sine * saved;
    return *this;
}
