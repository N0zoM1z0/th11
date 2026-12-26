#include "LaserRectangleClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryViewport428850.hpp"
#include <string.h>

#include "LaserInitialPolarVector.hpp"
#include "LaserLineSpawn.hpp"

namespace
{
inline CameraVector *RectangleSum(CameraVector *out,
    const CameraVector &left, const CameraVector &right)
{
    out->x = left.x + right.x;
    out->y = left.y + right.y;
    out->z = left.z + right.z;
    return out;
}

inline CameraVector *RectangleScale(CameraVector *out, const CameraVector &value, float scale)
{
    out->x = value.x * scale;
    out->y = value.y * scale;
    out->z = value.z * scale;
    return out;
}

inline void RectangleAdd(CameraVector &value, const CameraVector &offset)
{
    CameraVector *out = &value;
    out->x = out->x + offset.x;
    out->y = out->y + offset.y;
    out->z = out->z + offset.z;
}

inline CameraVector *RectangleDifference(CameraVector *out,
    const CameraVector &left, const CameraVector &right)
{
    out->x = left.x - right.x;
    out->y = left.y - right.y;
    out->z = left.z - right.z;
    return out;
}

inline CameraVector *RectangleHalf(CameraVector *out, const CameraVector &value)
{
    out->x = static_cast<float>(value.x * 0.5);
    out->y = static_cast<float>(value.y * 0.5);
    out->z = static_cast<float>(value.z * 0.5);
    return out;
}
}

int LaserLineRectangleClearView::ClearRectangle(const CameraVector *center,
    const CameraVector *size, int generateDrops, int respectProtection)
{
    int samples = 0;
    if (respectProtection && *reinterpret_cast<const int *>(unknown438)) return 0;
    int hits = 0;
    CameraVector origin = position;
    float distance = 8.0f;
    float skipped = 0.0f;
    unsigned char removed[256];
    memset(removed, 0, sizeof(removed));
    CameraVector minimum, maximum;
    CameraVector half;
    RectangleHalf(&half, *size);
    RectangleDifference(&minimum, *center, half);
    RectangleSum(&maximum, *center, half);
    CameraVector step;
    step.z = 0.0f;
    reinterpret_cast<LaserInitialPolarVector *>(&step)->SetPolar(angle, 8.0f);
    CameraVector initial;
    RectangleSum(&initial, position, step);
    CameraVector point = initial;
    point.z = 0.0f;
    step.x = step.x + step.x;
    step.y = step.y + step.y;
    step.z = step.z + step.z;
    if (16.0 <= unknown058)
    {
        do
        {
            if (!(point.x < minimum.x || point.x > maximum.x ||
                point.y < minimum.y || point.y > maximum.y))
            {
                ++hits;
                removed[samples] = 1;
                if (generateDrops && !reinterpret_cast<SecondaryViewportPoint428850 *>(&point)->IsOutside(
                    32.0f, 32.0f))
                    SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, 8,
                        &point, 0xffffffff, -1.5707964f, 0.6f);
                reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                    params.spriteColor * 2 + 2, &point, 0x16);
            }
            ++samples;
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            distance = distance + 16.0;
        } while (distance + 8.0 <= unknown058);
    }
    if (hits)
    {
        if (hits >= samples)
        {
            clearing = 1;
            return hits;
        }
        {
            int cursor = 0;
            while (cursor < samples && removed[cursor]) ++cursor;
            if (cursor)
            {
                CameraVector offset;
                RectangleScale(&offset, step, static_cast<float>(cursor));
                RectangleAdd(position, offset);
                float length = static_cast<float>(unknown058 - static_cast<float>(cursor) * 16.0);
                unknown058 = length;
                if (length > 24.0f)
                {
                    params.unknown010 = length;
                    unknown064 = static_cast<float>(static_cast<float>(cursor) * 16.0);
                }
                else
                {
                    clearing = 1;
                    return hits;
                }
            }
            int retained = 0;
            while (cursor < samples && !removed[cursor])
            {
                ++cursor;
                ++retained;
            }
            if (cursor < samples)
            {
                params.unknown010 = params.unknown010 - (unknown058 - retained * 16.0);
                unknown058 = static_cast<float>(retained * 16.0);
                if (unknown058 < 24.0f) clearing = 1;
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
                    LaserLineParams request = params;
                    request.value014 = static_cast<float>(run * 16.0);
                    request.unknown010 = request.value014;
                    if (request.unknown010 > 24.0f)
                    {
                        skipped = static_cast<float>(first);
                        CameraVector offset;
                        RectangleScale(&offset, step, skipped);
                        CameraVector result;
                        RectangleSum(&result, origin, offset);
                        request.position = result;
                        SpawnLineLaser(g_LaserManager, &request);
                    }
                }
            }
        }
    }
    return hits;
}
