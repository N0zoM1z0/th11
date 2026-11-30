#include "RuntimeGameLifetime.hpp"
#include "RuntimeGameSceneTiming.hpp"
#include "RuntimePrompts.hpp"
#include "SecondaryGameplay.hpp"
#include "AnimationVmFactory.hpp"
#include "ChainRegistration.hpp"
#include "StageScript.hpp"

void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event);
void __stdcall PositionSecondaryAnimationRaw(AnimationVmId id, const CameraVector *position);

extern "C" int __stdcall RuntimeGameSceneInitializationProbe(ChainElement *element,
    int priority, SecondaryDamageReferencesView *player, StageTimerView *time, int frame,
    void *object, MainRuntimeView *runtime, AnimationFileView *file, int script, int layer,
    AnimationVmId id, short event, const CameraVector *position, double timingValue)
{
    AddToUpdateChain(element, priority);
    AddToDrawChain(element, priority);
    ResetSecondaryPlayerEmitters(player);
    SetStageTimer(time, frame);
    PauseSecondaryGameplayObject(object);
    CompleteRuntimePrompt(runtime);
    DismissRuntimePrompt(runtime);
    CreateAnimationVmId(file, script, layer);
    SignalSecondaryAnimationEvent(id, event);
    PositionSecondaryAnimationRaw(id, position);
    SetRuntimeGameSceneElapsed(timingValue);
    SetRuntimeGameSceneLimit(timingValue);
    return RuntimeGameThreadEntry();
}
