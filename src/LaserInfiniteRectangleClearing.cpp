#include "LaserInfiniteRectangleClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryViewport428850.hpp"
#include <string.h>

#include "LaserInitialPolarVector.hpp"
namespace
{
inline CameraVector *InfiniteRectangleSum(CameraVector *output,
    const CameraVector &left, const CameraVector &right)
{
    output->x = left.x + right.x;
    output->y = left.y + right.y;
    output->z = left.z + right.z;
    return output;
}
inline CameraVector *InfiniteRectangleScale(CameraVector *output,
    const CameraVector &value, float scale)
{
    output->x = scale * value.x;
    output->y = value.y * scale;
    output->z = scale * value.z;
    return output;
}
}

int LaserInfiniteRectangleClearView::ClearRectangle(const CameraVector *center,
    const CameraVector *size, int generateDrops, int respectProtection)
{
    int samples = 0;
    int result;
    if (respectProtection && (params.flags & 8))
        result = 0;
    else
    {
        int hits = 0;
        CameraVector origin = position;
        float distance = 8.0f;
        unsigned char removed[256];
        memset(removed, 0, sizeof(removed));
        float halfWidth = static_cast<float>(size->x * 0.5);
        float halfHeight = static_cast<float>(size->y * 0.5);
        CameraVector minimum, maximum;
        minimum.x = center->x - halfWidth;
        minimum.y = center->y - halfHeight;
        maximum.x = center->x + halfWidth;
        maximum.y = halfHeight + center->y;
        CameraVector step;
        step.z = 0.0f;
        reinterpret_cast<LaserInitialPolarVector *>(&step)->SetPolar(angle, 8.0f);
        CameraVector initial;
        InfiniteRectangleSum(&initial, step, position);
        CameraVector point = initial;
        point.z = 0.0f;
        step.x = step.x + step.x;
        step.y = step.y + step.y;
        step.z = step.z + step.z;
        if (16.0 < unknown058)
        {
            do
            {
                if (!(minimum.x > point.x || maximum.x < point.x ||
                    minimum.y > point.y || maximum.y < point.y))
                {
                    ++hits;
                    removed[samples] = 1;
                    if (generateDrops && !reinterpret_cast<SecondaryViewportPoint428850 *>(&point)->IsOutside(
                        32.0f, 32.0f))
                        SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, &point,
                            8, 0xffffffff, -1.5707964f, 0.6f);
                    if (!reinterpret_cast<SecondaryViewportPoint428850 *>(&point)->IsOutside(32.0f, 32.0f))
                        reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                            &point, params.spriteColor * 2 + 2, 0x16);
                }
                ++samples;
                point.x = step.x + point.x;
                point.y = step.y + point.y;
                point.z = point.z + step.z;
                distance = distance + 16.0;
            } while (distance + 8.0 < unknown058);
        }
        result = hits;
        if (result)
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
                if (cursor < samples) unknown058 = static_cast<float>(retained * 16.0);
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
                LaserLineParams request;
                float count = static_cast<float>(run);
                float runLength = static_cast<float>(count * 16.0);
                request.unknown010 = runLength;
                request.value014 = runLength;
                float leading = static_cast<float>(first);
                CameraVector offset, result;
                InfiniteRectangleScale(&offset, step, leading);
                InfiniteRectangleSum(&result, origin, offset);
                request.position = result;
                request.spriteType = params.spriteType;
                request.spriteColor = params.spriteColor;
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
    return result;
}
