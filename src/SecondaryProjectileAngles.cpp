#include "SecondaryProjectileAngles.hpp"
#include <math.h>
#pragma intrinsic(atan2)

namespace
{
inline float RoundedPairAngle(const SecondaryVector2 *pair)
{
    __declspec(align(8)) float angle = static_cast<float>(atan2(
        static_cast<double>(pair->y), static_cast<double>(pair->x)));
    return angle;
}
}

float __stdcall SecondaryScalarPairAngle(const SecondaryVector2 *pair)
{
    return RoundedPairAngle(pair);
}

float *__stdcall StoreSecondaryScalarPairAngle(const SecondaryVector2 *pair, float *output)
{
    volatile float angle = static_cast<float>(atan2(
        static_cast<double>(pair->y), static_cast<double>(pair->x)));
    *output = angle;
    return output;
}

float __stdcall SecondaryPairDeltaAngle(const SecondaryVector2 *origin, const SecondaryVector2 *point)
{
    float dy = point->y - origin->y;
    float dx = point->x - origin->x;
    __declspec(align(8)) float angle = static_cast<float>(atan2(
        static_cast<double>(dy), static_cast<double>(dx)));
    return angle;
}
