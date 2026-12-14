#include "AnimationVm.hpp"
#include "StageResource.hpp"
#include <new>

float __stdcall GetRetainedAnimationRotationX(const AnimationVmView *vm)
{
    return vm->rotation.x;
}

float __stdcall GetRetainedAnimationRotationZ(const AnimationVmView *vm)
{
    return vm->rotation.z;
}

// The retained deleting entry returns the saved address, not a usable VM.
StageEmbeddedVm *__stdcall DeleteRetainedEmbeddedVm(StageEmbeddedVm *vm)
{
    vm->~StageEmbeddedVm();
    ::operator delete(vm);
    return vm;
}
