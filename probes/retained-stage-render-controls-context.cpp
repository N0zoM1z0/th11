#include "AnimationVm.hpp"
void __fastcall EnableRetainedStageTint(unsigned int);
void __stdcall SetRetainedVmScale(AnimationVmView *, float, float);
void __stdcall SetRetainedVmScaleY(AnimationVmView *, float);
void __stdcall SetRetainedVmScaleX(AnimationVmView *, float);
void __stdcall SetRetainedVmRotationZ(AnimationVmView *, float);
extern "C" void __stdcall RetainedStageRenderControlsProbe(AnimationVmView *vm, float x, float y, unsigned int color, int operation)
{
    switch (operation)
    {
    case 0: EnableRetainedStageTint(color); break;
    case 1: SetRetainedVmScale(vm, x, y); break;
    case 2: SetRetainedVmScaleY(vm, y); break;
    case 3: SetRetainedVmScaleX(vm, x); break;
    case 4: SetRetainedVmRotationZ(vm, x); break;
    }
}
