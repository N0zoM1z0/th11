#include "AnimationTweenTypes.hpp"

// The two retained point-transform entries have the same physical
// operations. Their distinct original nominal owners are not known.
void __stdcall RotateRetainedAnimationPoint(AnimationFloatPair *output,
    float x, float y, float sine, float cosine, float originX, float originY)
{
    output->x = x * cosine - y * sine + originX;
    output->y = x * sine + y * cosine + originY;
}

void __stdcall RotateRetainedAnimationPointCopy(AnimationFloatPair *output,
    float x, float y, float sine, float cosine, float originX, float originY)
{
    output->x = x * cosine - y * sine + originX;
    output->y = x * sine + y * cosine + originY;
}
