#include "SecondaryPlayerController.hpp"

// Compile-only context: keep caller-supplied inputs live alongside the
// controller's fixed drop, radius-clear, and respawn region arguments under LTCG.
extern "C" int __stdcall SecondaryPlayerControllerRadiusProbe(SecondaryDamageReferencesView *player,
    SecondaryControllerDropManager *drops, const CameraVector *position,
    int kind, unsigned int color, float angle, float speed, float radius,
    int effects, int filter, int mode, int regionFrame, int regionDamage)
{
    int result = UpdateSecondaryPlayerController(player);
    result += SpawnSecondaryPlayerDrop(drops, kind, position, color, angle, speed);
    result += ClearSceneProjectilesInRadius(position, radius, effects, filter);
    result += ClearSecondaryObjectsInRadius(position, radius, mode, filter);
    result += AllocateSecondaryDamageRegion(player, position, radius, speed, regionFrame, regionDamage) != 0;
    return result;
}
