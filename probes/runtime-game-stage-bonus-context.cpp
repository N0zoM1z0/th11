#include "RuntimeGameStageBonus.hpp"
#include "SecondaryActorRuntime.hpp"
#include "AnimationVmFactory.hpp"

extern "C" int __stdcall RuntimeGameStageBonusProbe(AnimationFileView *file,
    int script, int layer, AnimationVmView *vm, unsigned int *id)
{
    CreateAnimationVmId(file, script, layer);
    BindAnimationScript(file, script, vm);
    AllocateSceneAnimationVm();
    PublishSceneAnimationVm(vm);
    SignalSecondaryAnimation(id);
    BeginRuntimeGameStageBonus();
    EndRuntimeGameStageBonus();
    SignalRuntimeGameRewardMessage();
    PauseRuntimeGamePrimaryChains();
    PauseRuntimeGameSecondaryChains();
    return RuntimeGameStageBonusPending();
}
