#include "AnimationVm.hpp"
#include "StageResource.hpp"
float __stdcall GetRetainedAnimationRotationX(const AnimationVmView *);
float __stdcall GetRetainedAnimationRotationZ(const AnimationVmView *);
StageEmbeddedVm *__stdcall DeleteRetainedEmbeddedVm(StageEmbeddedVm *);
extern "C" float __stdcall RetainedVmAccessorsProbe(AnimationVmView *vm,
    StageEmbeddedVm *embedded, int operation)
{
    if (operation == 0) return GetRetainedAnimationRotationX(vm);
    if (operation == 1) return GetRetainedAnimationRotationZ(vm);
    return DeleteRetainedEmbeddedVm(embedded) != 0 ? 1.0f : 0.0f;
}
