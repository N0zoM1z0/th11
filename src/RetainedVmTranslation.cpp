#include "AnimationVm.hpp"

void __stdcall SetRetainedVmTranslation(AnimationVmView *vm, const CameraVector *position)
{
    vm->translation = *position;
}
