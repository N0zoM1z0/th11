#include "SecondaryMotionMath.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

void __stdcall RotateSecondaryVector(SecondaryVector2 *output, const SecondaryVector2 *input, float angle)
{
    float sine = sin(angle);
    float cosine = cos(angle);
    output->x = input->x * cosine - sine * input->y;
    output->y = input->x * sine + cosine * input->y;
}
