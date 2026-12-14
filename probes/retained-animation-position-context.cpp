#include "AnimationVm.hpp"

CameraVector *__stdcall SumRetainedAnimationPosition(const AnimationVmView *, CameraVector *);
float __stdcall ReadRetainedAnimationScaleY(const AnimationVmView *);

extern "C" float __stdcall RetainedAnimationPositionProbe(const AnimationVmView *self,
    CameraVector *output)
{
    SumRetainedAnimationPosition(self, output);
    return ReadRetainedAnimationScaleY(self);
}
