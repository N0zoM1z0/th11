#include <math.h>
#pragma intrinsic(sin, cos)

// The bullet owners share the native XY helper at 0x40B9D0.
// Keep the two final float stores; the surrounding Z field is untouched.
struct BulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float speed);
};

void BulletPolarVector::SetPolar(float angle, float speed)
{
    x = static_cast<float>(cos(static_cast<double>(angle)) * speed);
    y = static_cast<float>(sin(static_cast<double>(angle)) * speed);
}
