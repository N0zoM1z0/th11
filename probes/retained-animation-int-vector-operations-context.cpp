#include "AnimationTweenTypes.hpp"

AnimationIntVector __stdcall SubtractRetainedAnimationIntVector(
    const AnimationIntVector &left, const AnimationIntVector &right);

extern "C" AnimationIntVector __stdcall RetainedAnimationIntVectorSubtractProbe(
    const AnimationIntVector &left, const AnimationIntVector &right)
{
    return SubtractRetainedAnimationIntVector(left, right);
}
