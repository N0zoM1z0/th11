#include "SecondaryClearing.hpp"
#include "SecondaryActorRuntime.hpp"
#include "StageMesh.hpp"

// Physical scene bounds inside the existing 2,000-projectile pool.
// This view does not alter the shared pool layout used by exact owners.
struct SceneProjectileRegion
{
    unsigned char unknown000[0x44];
    float centerX, centerY;
    unsigned char unknown04c[4];
    float width, height;
};

struct SceneProjectileSprite
{
    unsigned char unknown000[0x38];
    float width;
};

typedef char SceneProjectileRegionCenterOffset[
    (offsetof(SceneProjectileRegion, centerX) == 0x44) ? 1 : -1];
typedef char SceneProjectileRegionWidthOffset[
    (offsetof(SceneProjectileRegion, width) == 0x50) ? 1 : -1];

// Original three mutable script-dependent sprite-index tables.
extern int g_SceneProjectileSpriteIndicesSmall[];
extern int g_SceneProjectileSpriteIndicesMedium[];
extern int g_SceneProjectileSpriteIndicesLarge[];

// Complete native 0x40B3A0..0x40B5B8. A live scene projectile whose bounds
// intersect the scene rectangle is marked and gets an optional drop plus VM.
int __stdcall UpdateSceneProjectileBoundaryEffects(int effects)
{
    SecondaryActorSpellView *spell = SecondaryActorSpell();
    SceneClearPoolView *pool = g_SceneClearPool;
    SceneClearProjectileView *projectile = pool->projectiles;
    if ((spell->flags & 1u) && spell->phase >= 0x9e && spell->phase <= 0xa1)
        return 0;

    SceneProjectileRegion *region =
        reinterpret_cast<SceneProjectileRegion *>(pool);
    // The region halves are stored as floats; only XY of these vectors is used.
    CameraVector halfSize, regionMin, regionMax;
    halfSize.x = static_cast<float>(region->width * 0.5);
    halfSize.y = static_cast<float>(region->height * 0.5);
    regionMin.x = region->centerX - halfSize.x;
    regionMin.y = region->centerY - halfSize.y;
    regionMax.x = region->centerX + halfSize.x;
    regionMax.y = region->centerY + halfSize.y;

    for (int remaining = 2000; remaining; ++projectile, --remaining)
    {
        if (!projectile->state || projectile->state == 3)
            continue;
        // Unlike the region halves, the projectile products stay wide until
        // the final minimum/maximum coordinates are stored.
        const double xHalf = projectile->width * 0.5;
        CameraVector projectileMin, projectileMax;
        projectileMin.x = static_cast<float>(projectile->position.x - xHalf);
        const double yHalf = *reinterpret_cast<float *>(
            reinterpret_cast<unsigned char *>(projectile) + 0x460) * 0.5;
        projectileMin.y = static_cast<float>(projectile->position.y - yHalf);
        projectileMax.x = static_cast<float>(projectile->position.x + xHalf);
        projectileMax.y = static_cast<float>(projectile->position.y + yHalf);

        // Reject ordered separation, retaining the native unordered path.
        if (projectileMax.x < regionMin.x || projectileMin.x > regionMax.x ||
            projectileMax.y < regionMin.y || projectileMin.y > regionMax.y)
            continue;

        projectile->flags |= 8u;
        if (effects)
            SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops,
                &projectile->position, 8, 0xffffffffu,
                -1.5707963705062866f, 0.6000000238418579f);

        AnimationVmView *vm = FindAnimationVmById(g_RenderBatch,
            reinterpret_cast<SecondaryActorFilesView *>(pool)->file->CreatePositionedVmId(
                &projectile->position, 0x5d, 0x16));
        const SceneProjectileSprite *sprite =
            reinterpret_cast<const SceneProjectileSprite *>(
                projectile->animation.unknown3ac);
        if (sprite)
        {
            const short &script = *reinterpret_cast<const short *>(
                reinterpret_cast<const unsigned char *>(projectile) + 0x90e);
            int spriteIndex;
            if (sprite->width <= 16.0f)
                spriteIndex = g_SceneProjectileSpriteIndicesSmall[script];
            else if (sprite->width <= 32.0f)
                spriteIndex = g_SceneProjectileSpriteIndicesMedium[script];
            else
                spriteIndex = g_SceneProjectileSpriteIndicesLarge[script];
            vm->spriteIndex = spriteIndex;
        }
        *reinterpret_cast<unsigned int *>(
            reinterpret_cast<unsigned char *>(projectile) + 0x4bc) = 0;
    }
    return 0;
}
