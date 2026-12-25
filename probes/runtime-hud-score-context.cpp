#include "RuntimeGameRewards.hpp"
#include "AnimationVmFactory.hpp"
#include "AnimationSpriteBinding.hpp"
#include "MeshEffects.hpp"
#include "PauseContinueMenu.hpp"
#include "MenuPartnerSelection.hpp"

void __cdecl UpdateSecondaryGameplayHud();

extern "C" int __stdcall RuntimeHudScoreProbe(SecondaryActorHudView *hud,
    int kind, int value, AnimationFileView *file, AnimationVmView *vm,
    AnimationDocumentView *document, AnimationVmId id, int script, int layer,
    RenderBatchView *renderer, int sound, int lives, int fragments)
{
    CreateAnimationVmId(file, script, layer);
    ReleaseSecondaryAnimation(id);
    FindAnimationVmById(renderer, id);
    BindAnimationSprite(document, script, vm);
    HideMenuAnimationTree(id);
    ShowPauseMenuAnimationTree(id);
    BindAnimationScript(file, script, vm);
    AllocateSceneAnimationVm();
    PublishSceneAnimationVm(vm);
    g_SoundManagerQueue.QueueEffect(sound);
    UpdateSecondaryLivesDisplay(hud, lives, fragments);
    ShowRuntimeGameReward(hud, kind, value);
    UpdateSecondaryGameplayHud();
    AddRuntimeGameLife();
    AddRuntimeGameLifeFragment();
    return AddRuntimeGamePower(value);
}
