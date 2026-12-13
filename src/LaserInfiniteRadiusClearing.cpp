#include "LaserInfiniteRadiusClearing.hpp"
#include "AngleMath.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPattern.hpp"
#include "SecondaryPlayerController.hpp"
#include <string.h>

#include "LaserInitialPolarVector.hpp"

extern SecondaryProjectileParameters g_SecondarySceneRetaliationProjectile;
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;

namespace
{
__forceinline bool InfiniteRadiusInViewport(const CameraVector &point, float margin)
{
    // Ordered rejection preserves the native handling of unordered inputs.
    return !(static_cast<double>(point.x) + margin <= -192.0 ||
        static_cast<double>(point.x) - margin >= 192.0 ||
        static_cast<double>(point.y) + margin <= 0.0 ||
        static_cast<double>(point.y) - margin >= 448.0);
}

inline CameraVector InfiniteRadiusSum(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}

inline CameraVector InfiniteRadiusScale(const CameraVector &point, float scale)
{
    CameraVector result = {scale * point.x, scale * point.y, scale * point.z};
    return result;
}
}

// 0x427C00: sample the infinite beam, clear hits, and keep retained runs.
int LaserInfiniteRadiusClearView::ClearRadius(const CameraVector *center,
    float radius, int effects, int respectProtection)
{
    if (respectProtection && (params.flags & 8)) return 0;

    CameraVector origin = position;
    float distance = 8.0f;
    const float margin = 32.0f;
    int samples = 0, hits = 0;
    unsigned char removed[256];
    memset(removed, 0, sizeof(removed));
    CameraVector step;
    step.z = 0.0f;
    reinterpret_cast<LaserInitialPolarVector *>(&step)->SetPolar(angle, 8.0f);
    CameraVector point = InfiniteRadiusSum(position, step);
    point.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    radius *= radius;
    if (16.0 < unknown058)
    {
        do
        {
            const float dx = center->x - point.x;
            const float dy = center->y - point.y;
            const float distanceSquared = dx * dx + dy * dy;
            if (!(distanceSquared > radius))
            {
                ++hits;
                removed[samples] = 1;
                if ((effects & 1) && InfiniteRadiusInViewport(point, margin))
                {
                    const float dropDy = center->y - point.y;
                    const float dropDistanceSquared = dx * dx + dropDy * dropDy;
                    if (dropDistanceSquared <= radius)
                        SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, &point,
                            8, 0xffffffff, -1.5707964f, 0.6f);
                }
                if ((effects & 2) && InfiniteRadiusInViewport(point, margin))
                {
                    float reverseAngle = static_cast<float>(angle + 3.1415927410125732421875);
                    g_SecondarySceneRetaliationProjectile.angle = NormalizeAngle(reverseAngle);
                    SpawnSecondaryProjectile(
                        reinterpret_cast<SecondaryDamageReferencesView *>(g_SecondaryPlayerControllerInstance),
                        &g_SecondarySceneRetaliationProjectile, &point, 0);
                }
                if (InfiniteRadiusInViewport(point, margin))
                    reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                        &point, params.spriteColor * 2 + 2, 0x16);
            }
            ++samples;
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            distance = static_cast<float>(distance + 16.0);
        } while (distance + 8.0 < unknown058);
    }
    if (hits)
    {
        int cursor = 0;
        while (cursor < samples && removed[cursor]) ++cursor;
        if (cursor)
            unknown058 = 0.0f;
        else
        {
            int retained = 0;
            while (cursor < samples && !removed[cursor])
            {
                ++cursor;
                ++retained;
            }
            if (cursor < samples)
                unknown058 = static_cast<float>(retained * 16.0);
        }

        while (cursor < samples)
        {
            while (cursor < samples && removed[cursor]) ++cursor;
            if (cursor >= samples) break;
            int first = cursor;
            int run = 0;
            while (cursor < samples && !removed[cursor])
            {
                ++cursor;
                ++run;
            }
            const float leading = static_cast<float>(first);
            CameraVector offset = InfiniteRadiusScale(step, leading);
            CameraVector start = InfiniteRadiusSum(origin, offset);
            if (InfiniteRadiusInViewport(start, margin))
            {
                LaserLineParams request;
                request.position = start;
                const float runLength = static_cast<float>(run * 16.0);
                request.unknown010 = runLength;
                request.value014 = runLength;
                request.spriteColor = params.spriteColor;
                request.spriteType = params.spriteType;
                request.speed = 8.0f;
                request.angle = angle;
                request.value01c = unknown05c;
                request.unknown018 = static_cast<float>(params.lengthCap - leading * 16.0);
                LaserInf *manager = g_LaserManager;
                if (manager->count < 0x100)
                {
                    ++manager->nextId;
                    if (manager->nextId < 0x10000) manager->nextId = 0x10000;
                    LaserDataInf *laser = new LaserLineInf;
                    laser->id = manager->nextId;
                    manager->Append(laser);
                    laser->Initialize(&request);
                }
            }
        }
    }
    return hits;
}
