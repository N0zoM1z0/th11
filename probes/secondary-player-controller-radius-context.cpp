#include "SecondaryPlayerDeath.hpp"

// Independent callers keep the controller's drop, clear, respawn and death
// call interfaces from being specialized to constants under LTCG.
extern "C" int __stdcall SecondaryPlayerControllerRadiusProbe(SecondaryDamageReferencesView *player,
    SecondaryControllerDropManager *drops, const CameraVector *position,
    int kind, unsigned int color, float angle, float speed, float radius,
    int effects, int filter, int mode, int regionFrame, int regionDamage,
    SecondaryActorHudView *hud, AnimationFileView *file, AnimationVmView *vm)
{
    int result = UpdateSecondaryPlayerController(player);
    result += SpawnSecondaryPlayerDrop(drops, kind, position, color, angle, speed);
    result += ClearSceneProjectilesInRadius(position, radius, effects, filter);
    result += ClearSecondaryObjectsInRadius(position, radius, mode, filter);
    result += AllocateSecondaryDamageRegion(player, position, radius, speed, regionFrame, regionDamage) != 0;
    UpdateSecondaryLivesDisplay(hud, kind, mode);
    BindAnimationScript(file, vm, kind);
    return result;
}
