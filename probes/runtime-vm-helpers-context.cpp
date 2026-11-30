#include "RuntimeVmHelpers.hpp"
#include "StageMesh.hpp"

void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event);

extern "C" unsigned int __stdcall RuntimeVmHelpersProbe(int kind, AnimationVmView *vm,
    const AnimationVmId *id, int corner, float value, short event, RenderBatchView *renderer)
{
    SignalSecondaryAnimationEvent(*id, event);
    FindAnimationVmById(renderer, *id);
    switch (kind)
    {
    case 0: return ReadRuntimeVmColor(vm);
    case 1: return reinterpret_cast<unsigned int>(RuntimeVmPosition(vm));
    case 2: return RuntimeVmIdAssigned(*id);
    case 3: SetRuntimeVmWidth(vm, value); break;
    case 4: SetRuntimeVmCornerU(corner, vm, value); break;
    case 5: return static_cast<unsigned int>(ReadRuntimeVmFirstU(vm));
    case 6: HideRuntimeVm(vm); break;
    case 7: SetRuntimeVmLifeFragmentEvent(vm, corner); break;
    case 8: ShowRuntimeVm(vm); break;
    default: SignalRuntimeVmEvent8(*id); break;
    }
    return 0;
}
