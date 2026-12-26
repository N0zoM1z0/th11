#include "LaserInfiniteRadiusClearing.hpp"
#include "AngleMath.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPattern.hpp"
#include "SecondaryPlayerController.hpp"
#include <string.h>

#include "LaserInitialPolarVector.hpp"
#include "LaserLineSpawn.hpp"

extern SecondaryProjectileParameters g_SecondarySceneRetaliationProjectile;
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;

namespace
{
__forceinline bool InfiniteRadiusInViewport(const CameraVector &point)
{
    // Ordered rejection preserves the native handling of unordered inputs.
    return !(static_cast<double>(point.x) + 32.0 <= -192.0 ||
        static_cast<double>(point.x) - 32.0 >= 192.0 ||
        static_cast<double>(point.y) + 32.0 <= 0.0 ||
        static_cast<double>(point.y) - 32.0 >= 448.0);
}

__forceinline float InfiniteRadiusDistanceSquared(const CameraVector &left, const CameraVector &right)
{
    return (left.x - right.x) * (left.x - right.x) +
        (left.y - right.y) * (left.y - right.y);
}

inline void InfiniteRadiusAdd(CameraVector &value, const CameraVector &offset)
{
    CameraVector *out = &value;
    out->x = out->x + offset.x;
    out->y = out->y + offset.y;
    out->z = out->z + offset.z;
}

inline CameraVector InfiniteRadiusSum(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}

inline CameraVector *InfiniteRadiusScaleTo(CameraVector *out, const CameraVector &value, float scale)
{
    out->x = value.x * scale;
    out->y = value.y * scale;
    out->z = value.z * scale;
    return out;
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

    int hits = 0;
    int samples = 0;
    float distance = 8.0f;
    CameraVector origin = position;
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
            float distanceSquared = InfiniteRadiusDistanceSquared(*center, point);
            if (!(distanceSquared > radius))
            {
                ++hits;
                removed[samples] = 1;
                if ((effects & 1) && InfiniteRadiusInViewport(point))
                {
                    float dropDistanceSquared = InfiniteRadiusDistanceSquared(*center, point);
                    if (dropDistanceSquared <= radius)
                        SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, 8,
                            &point, 0xffffffff, -1.5707964f, 0.6f);
                }
                if ((effects & 2) && InfiniteRadiusInViewport(point))
                {
                    float reverseAngle = static_cast<float>(angle + 3.1415927410125732421875);
                    g_SecondarySceneRetaliationProjectile.angle = NormalizeAngle(reverseAngle);
                    SpawnSecondaryProjectile(
                        reinterpret_cast<SecondaryDamageReferencesView *>(g_SecondaryPlayerControllerInstance),
                        &g_SecondarySceneRetaliationProjectile, &point, 0);
                }
                if (InfiniteRadiusInViewport(point))
                    reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                        params.spriteColor * 2 + 2, &point, 0x16);
            }
            ++samples;
            InfiniteRadiusAdd(point, step);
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
            int run = 0;
            int first = cursor;
            while (cursor < samples && !removed[cursor])
            {
                ++cursor;
                ++run;
            }
            CameraVector offset;
            InfiniteRadiusScaleTo(&offset, step, static_cast<float>(first));
            CameraVector start = InfiniteRadiusSum(origin, offset);
            if (InfiniteRadiusInViewport(start))
            {
                LaserLineParams request;
                memset(&request, 0, sizeof(request));
                request.position = start;
                request.value014 = static_cast<float>(run * 16.0);
                request.unknown010 = request.value014;
                request.spriteType = params.spriteType;
                request.spriteColor = params.spriteColor;
                request.speed = 8.0f;
                request.angle = angle;
                request.value01c = unknown05c;
                request.unknown018 = static_cast<float>(params.lengthCap - static_cast<float>(first) * 16.0);
                SpawnLineLaser(g_LaserManager, &request);
            }
        }
    }
    return hits;
}
