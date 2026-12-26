#include "LaserInfiniteRectangleClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryViewport428850.hpp"
#include <string.h>

#include "LaserInitialPolarVector.hpp"
#include "LaserLineSpawn.hpp"
namespace
{
inline CameraVector *InfiniteRectangleSum(CameraVector *output,
    const CameraVector &left, const CameraVector &right)
{
    const CameraVector *a = &left;
    const CameraVector *b = &right;
    output->x = a->x + b->x;
    output->y = a->y + b->y;
    output->z = a->z + b->z;
    return output;
}

inline CameraVector *InfiniteRectangleScale(CameraVector *output,
    const CameraVector &value, float scale)
{
    output->x = value.x * scale;
    output->y = value.y * scale;
    output->z = value.z * scale;
    return output;
}

inline CameraVector *InfiniteRectangleDifference(CameraVector *output,
    const CameraVector &left, const CameraVector &right)
{
    output->x = left.x - right.x;
    output->y = left.y - right.y;
    output->z = left.z - right.z;
    return output;
}

inline CameraVector *InfiniteRectangleHalf(CameraVector *output, const CameraVector &value)
{
    output->x = static_cast<float>(value.x * 0.5);
    output->y = static_cast<float>(value.y * 0.5);
    output->z = static_cast<float>(value.z * 0.5);
    return output;
}

inline void InfiniteRectangleAdd(CameraVector &value, const CameraVector &offset)
{
    CameraVector *out = &value;
    out->x = out->x + offset.x;
    out->y = out->y + offset.y;
    out->z = out->z + offset.z;
}
}

int LaserInfiniteRectangleClearView::ClearRectangle(const CameraVector *center,
    const CameraVector *size, int generateDrops, int respectProtection)
{
    int samples = 0;
    if (respectProtection && (params.flags & 8)) return 0;
    int hits = 0;
    CameraVector origin = position;
    float distance = 8.0f;
    float skipped = 0.0f;
    unsigned char removed[256];
    memset(removed, 0, sizeof(removed));
    CameraVector minimum, maximum;
    CameraVector half;
    InfiniteRectangleHalf(&half, *size);
    InfiniteRectangleDifference(&minimum, *center, half);
    InfiniteRectangleSum(&maximum, *center, half);
    CameraVector step;
    step.z = 0.0f;
    reinterpret_cast<LaserInitialPolarVector *>(&step)->SetPolar(angle, 8.0f);
    CameraVector initial;
    InfiniteRectangleSum(&initial, step, position);
    CameraVector point = initial;
    point.z = 0.0f;
    InfiniteRectangleSum(&step, step, step);
    if (16.0 < unknown058)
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
                if (!reinterpret_cast<SecondaryViewportPoint428850 *>(&point)->IsOutside(32.0f, 32.0f))
                    reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                        params.spriteColor * 2 + 2, &point, 0x16);
            }
            ++samples;
            InfiniteRectangleAdd(point, step);
            distance = distance + 16.0;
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
            LaserLineParams request;
            memset(&request, 0, sizeof(request));
            request.value014 = static_cast<float>(run * 16.0);
            request.unknown010 = request.value014;
            skipped = static_cast<float>(first);
            CameraVector offset;
            InfiniteRectangleScale(&offset, step, skipped);
            CameraVector start;
            InfiniteRectangleSum(&start, origin, offset);
            request.position = start;
            request.spriteType = params.spriteType;
            request.spriteColor = params.spriteColor;
            request.speed = 8.0f;
            request.angle = angle;
            request.value01c = unknown05c;
            request.unknown018 = static_cast<float>(params.lengthCap - static_cast<float>(first) * 16.0);
            SpawnLineLaser(g_LaserManager, &request);
        }
    }
    return hits;
}
