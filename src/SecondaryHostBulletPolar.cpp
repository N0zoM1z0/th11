#include <math.h>
#pragma intrinsic(sin, cos)

// The dispatcher and the host bullet/circular-sampling callbacks share
// this two-float member. Native 4197B0 computes both components with one
// x87 FSINCOS; the ordinary C++ form still needs an exact codegen solution.
struct SecondaryHostBulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

void SecondaryHostBulletPolarVector::SetPolar(float angle, float magnitude)
{
    x = static_cast<float>(cos(static_cast<double>(angle)) * magnitude);
    y = static_cast<float>(sin(static_cast<double>(angle)) * magnitude);
}
