#include "LaserRadiusClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryPattern.hpp"
#include "AngleMath.hpp"
#include <string.h>

struct LaserClearPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

extern SecondaryProjectileParameters g_SecondarySceneRetaliationProjectile;
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;

namespace
{
inline CameraVector RadiusInitialSum(const CameraVector &left, const CameraVector &right)
{
    CameraVector out = {left.x + right.x, left.y + right.y, left.z + right.z};
    return out;
}

inline CameraVector *RadiusSum(CameraVector *out,
    const CameraVector &left, const CameraVector &right)
{
    out->x = left.x + right.x;
    out->y = left.y + right.y;
    out->z = left.z + right.z;
    return out;
}

inline CameraVector *RadiusScale(CameraVector *out, const CameraVector &value, float scale)
{
    out->x = value.x * scale;
    out->y = value.y * scale;
    out->z = value.z * scale;
    return out;
}

inline void RadiusAdd(CameraVector &value, const CameraVector &offset)
{
    value.x = value.x + offset.x;
    value.y = offset.y + value.y;
    value.z = offset.z + value.z;
}
}

int LaserLineRadiusClearView::ClearRadius(const CameraVector *center,
    float radius, int effects, int respectProtection)
{
    if (respectProtection && *reinterpret_cast<const int *>(unknown438)) return 0;
    CameraVector origin = position;
    float distance = 8.0f;
    int samples = 0;
    int hits = 0;
    unsigned char removed[256];
    memset(removed, 0, sizeof(removed));
    CameraVector step;
    step.z = 0.0f;
    reinterpret_cast<LaserClearPolarVector *>(&step)->SetPolar(angle, 8.0f);
    CameraVector initial = RadiusInitialSum(position, step);
    CameraVector point = initial;
    point.z = 0.0f;
    step.x = step.x + step.x;
    step.y = step.y + step.y;
    step.z = step.z + step.z;
    radius = radius * radius;
    if (16.0 <= unknown058)
    {
        do
        {
            float distanceSquared = (center->x - point.x) * (center->x - point.x) +
                (center->y - point.y) * (center->y - point.y);
            // Ordered rejection keeps the native unordered hit path.
            if (!(distanceSquared > radius))
            {
                ++hits;
                removed[samples] = 1;
                if ((effects & 1) && !(static_cast<double>(point.x) + 32.0 <= -192.0 ||
                    static_cast<double>(point.x) - 32.0 >= 192.0 ||
                    static_cast<double>(point.y) + 32.0 <= 0.0 ||
                    static_cast<double>(point.y) - 32.0 >= 448.0))
                    SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, &point,
                        8, 0xffffffff, -1.5707964f, 0.6f);
                if ((effects & 2) && !(static_cast<double>(point.x) + 32.0 <= -192.0 ||
                    static_cast<double>(point.x) - 32.0 >= 192.0 ||
                    static_cast<double>(point.y) + 32.0 <= 0.0 ||
                    static_cast<double>(point.y) - 32.0 >= 448.0))
                {
                    float reverseAngle = static_cast<float>(angle + 3.1415927410125732421875);
                    g_SecondarySceneRetaliationProjectile.angle = NormalizeAngle(reverseAngle);
                    SpawnSecondaryProjectile(
                        reinterpret_cast<SecondaryDamageReferencesView *>(
                            g_SecondaryPlayerControllerInstance),
                        &g_SecondarySceneRetaliationProjectile, &point, 0);
                }
                reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                    &point, params.spriteColor * 2 + 2, 0x16);
            }
            ++samples;
            RadiusAdd(point, step);
            distance = distance + 16.0;
        } while (distance + 8.0 <= unknown058);
    }
    if (!hits) return hits;
    if (hits >= samples)
    {
        clearing = 1;
        return hits;
    }
    int cursor = 0;
    while (cursor < samples && removed[cursor]) ++cursor;
    if (cursor)
    {
        float leading = static_cast<float>(cursor);
        CameraVector offset;
        RadiusScale(&offset, step, leading);
        RadiusAdd(position, offset);
        float length = static_cast<float>(unknown058 - leading * 16.0);
        unknown058 = length;
        if (!(length > 24.0f))
        {
            clearing = 1;
            return hits;
        }
        params.unknown010 = length;
        unknown064 = static_cast<float>(leading * 16.0);
    }
    int retained = 0;
    while (cursor < samples && !removed[cursor])
    {
        ++cursor;
        ++retained;
    }
    if (cursor >= samples) return hits;
    float length = static_cast<float>(retained * 16.0);
    params.unknown010 = params.unknown010 - (unknown058 - retained * 16.0);
    unknown058 = length;
    if (length < 24.0f) clearing = 1;
    LaserInf *manager = g_LaserManager;
    while (cursor < samples)
    {
        while (cursor < samples && removed[cursor]) ++cursor;
        if (cursor >= samples) break;
        int first = cursor;
        int run = 0;
        do
        {
            ++cursor;
            ++run;
        } while (cursor < samples && !removed[cursor]);
        float runLength = static_cast<float>(run * 16.0);
        LaserLineParams request = params;
        request.unknown010 = runLength;
        request.value014 = runLength;
        if (runLength > 24.0f)
        {
            CameraVector offset;
            RadiusScale(&offset, step, static_cast<float>(first));
            CameraVector result;
            RadiusSum(&result, origin, offset);
            request.position = result;
            if (manager->count < 0x100)
            {
                ++manager->nextId;
                if (manager->nextId < 0x10000) manager->nextId = 0x10000;
                LaserDataInf *laser = new LaserLineInf;
                laser->id = manager->nextId;
                manager->Append(laser);
                laser->Initialize(&request);
                manager = g_LaserManager;
            }
        }
    }
    return hits;
}
