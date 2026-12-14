#include "AnimationTweenTypes.hpp"

void __stdcall RotateRetainedAnimationPoint(AnimationFloatPair *, float, float, float, float, float, float);
void __stdcall RotateRetainedAnimationPointCopy(AnimationFloatPair *, float, float, float, float, float, float);

extern "C" void __stdcall RetainedAnimationPointRotationProbe(AnimationFloatPair *output,
    float x, float y, float sine, float cosine, float originX, float originY)
{
    RotateRetainedAnimationPoint(output, x, y, sine, cosine, originX, originY);
}
extern "C" void __stdcall RetainedAnimationPointRotationCopyProbe(AnimationFloatPair *output,
    float x, float y, float sine, float cosine, float originX, float originY)
{
    RotateRetainedAnimationPointCopy(output, x, y, sine, cosine, originX, originY);
}
