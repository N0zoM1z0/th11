#include "SecondaryScript.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

// The motion/VM helper copy at 0x459AA0 writes only the two components.
// Use the double overloads so the products round at the final float stores.
void SecondaryVector2::SetPolar(float angle, float magnitude)
{
    x = static_cast<float>(cos(static_cast<double>(angle)) * magnitude);
    y = static_cast<float>(sin(static_cast<double>(angle)) * magnitude);
}
