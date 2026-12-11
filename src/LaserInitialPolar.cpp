#include "LaserInitialPolarVector.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

// 4288B0 uses paired x87 FSINCOS. Express the calculation in C++ with
// double arguments and round each scaled component at its float store.
// VC9's separate math calls are not yet an exact codegen match.
void LaserInitialPolarVector::SetPolar(float angle, float magnitude)
{
    x = static_cast<float>(cos(static_cast<double>(angle)) * magnitude);
    y = static_cast<float>(sin(static_cast<double>(angle)) * magnitude);
}
