#include "SecondaryMotionMath.hpp"
#include <math.h>

void __stdcall QuantizeSecondaryMotionPosition(SecondaryMotionView *self)
{
    __declspec(align(64)) float value = static_cast<float>(self->position.x * 100.0);
    float rounded = floor(value);
    self->position.x = static_cast<float>(rounded / 100.0);
    value = static_cast<float>(100.0 * self->position.y);
    rounded = floor(value);
    self->position.y = static_cast<float>(rounded / 100.0);
}
