#include "AnimationTweenTypes.hpp"

AnimationIntVector __stdcall ScaleRetainedAnimationIntVector(const AnimationIntVector *, float);

extern "C" AnimationIntVector __stdcall RetainedAnimationIntVectorScaleProbe(
    const AnimationIntVector *value, float scale)
{
    return ScaleRetainedAnimationIntVector(value, scale);
}
