#include "Item.hpp"
#include "SecondaryPlayerDrop.hpp"
#include "RuntimeGameRewards.hpp"
#include "SecondaryDialogue.hpp"
int __stdcall AdvanceStageTimer(StageTimerView *self);
extern "C" int __stdcall ItemUpdateProbe(ItemInf *items, SecondaryDamageReferencesView *player,
    StageTimerView *timer, AnimationVmView *vm, SecondaryHostSelectionState *state,
    int amount, int sound, float x, SecondaryControllerDropManager *drops,
    const CameraVector *position, int kind, unsigned int color, float angle,
    AnimationFileView *file)
{
    int result = UpdateItemManager(items);
    result += SecondaryDialogueClearValue(state);
    result += AddRuntimeGamePower(amount);
    QueueSecondaryActorSound(sound, x);
    ResetSecondaryPlayerEmitters(player);
    result += ExecuteAnimationVm(vm);
    result += AdvanceStageTimer(timer);
    result += SpawnSecondaryPlayerDrop(drops, position, kind, color, angle, x);
    BindAnimationScript(file, kind, vm);
    return result;
}
