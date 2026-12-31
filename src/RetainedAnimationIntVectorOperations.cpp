#include "AnimationTweenTypes.hpp"

AnimationIntVector __stdcall SubtractRetainedAnimationIntVector(
    const AnimationIntVector &left, const AnimationIntVector &right)
{
    AnimationIntVector result = {
        static_cast<int>(static_cast<unsigned int>(left.x) - right.x),
        static_cast<int>(static_cast<unsigned int>(left.y) - right.y),
        static_cast<int>(static_cast<unsigned int>(left.z) - right.z)
    };
    return result;
}
