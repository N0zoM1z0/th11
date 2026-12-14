#include "AnimationTweenTypes.hpp"

AnimationIntVector __stdcall ScaleRetainedAnimationIntVector(
    const AnimationIntVector *value, float scale)
{
    AnimationIntVector result = {
        static_cast<int>(value->x * scale),
        static_cast<int>(value->y * scale),
        static_cast<int>(value->z * scale)
    };
    return result;
}
