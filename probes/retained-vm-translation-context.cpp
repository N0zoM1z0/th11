#include "AnimationVm.hpp"
void __stdcall SetRetainedVmTranslation(AnimationVmView *, const CameraVector *);
extern "C" void __stdcall RetainedVmTranslationProbe(AnimationVmView *vm, const CameraVector *position)
{
    SetRetainedVmTranslation(vm, position);
}
