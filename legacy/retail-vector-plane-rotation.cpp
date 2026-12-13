#pragma pack(1)
#if RETAIL_ROUTINE == 0x45ef4d

struct RotationValues
{
    unsigned cosine;
    unsigned priorY;
    unsigned angle;
    unsigned sine;
};
struct VectorYView
{
    char prefix[4];
    unsigned value;
};
struct VectorXView
{
    unsigned value;
};
struct VectorComponents
{
    unsigned char bytes[12];
};
extern "C" unsigned fixedRotateProduct(unsigned, unsigned);
extern "C" unsigned fixedRotateCosine(unsigned);
extern "C" unsigned fixedRotateSine(unsigned);
struct RetailRotationVector
{
    unsigned RotateXY(unsigned result, unsigned angle);
};
unsigned RetailRotationVector::RotateXY(unsigned result, unsigned angle)
{
    RotationValues frame;
    frame.angle = fixedRotateProduct(0xfffffb89u, angle);
    frame.priorY = ((VectorYView *)(this))->value;
    frame.cosine = fixedRotateCosine(frame.angle);
    frame.sine = fixedRotateSine(frame.angle);
    ((VectorYView *)(this))->value = (fixedRotateProduct(((VectorYView *)(this))->value, frame.cosine) -
                                      fixedRotateProduct(((VectorXView *)(this))->value, frame.sine));
    ((VectorXView *)(this))->value = (fixedRotateProduct(((VectorXView *)(this))->value, frame.cosine) +
                                      fixedRotateProduct(frame.priorY, frame.sine));
    *(VectorComponents *)(result) = *(const VectorComponents *)(this);
    return (unsigned)(result);
}

#endif
