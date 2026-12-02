#include "LaserRectangleClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryViewport428850.hpp"
#include <string.h>

struct LaserClearPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
inline CameraVector RectangleSum(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}

inline CameraVector RectangleScale(const CameraVector &value, float scale)
{
    CameraVector result = {value.x * scale, value.y * scale, value.z * scale};
    return result;
}

inline void RectangleAdd(CameraVector &value, const CameraVector &offset)
{
    value.x = value.x + offset.x;
    value.y = offset.y + value.y;
    value.z = offset.z + value.z;
}
}

int LaserLineRectangleClearView::ClearRectangle(const CameraVector *center,
    const CameraVector *size, int generateDrops, int respectProtection)
{
    if (respectProtection && *reinterpret_cast<const int *>(unknown438)) return 0;
    CameraVector origin = position;
    float distance = 8.0f;
    int hits = 0;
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
    reinterpret_cast<LaserClearPolarVector *>(&step)->SetPolar(angle, 8.0f);
    CameraVector point = RectangleSum(position, step);
    point.z = 0.0f;
    step.x = step.x + step.x;
    step.y = step.y + step.y;
    step.z = step.z + step.z;
    int samples = 0;
    if (16.0 <= unknown058)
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
                reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                    &point, params.spriteColor * 2 + 2, 0x16);
            }
            ++samples;
            RectangleAdd(point, step);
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
        CameraVector offset = RectangleScale(step, leading);
        RectangleAdd(position, offset);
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
            CameraVector offset = RectangleScale(step, static_cast<float>(first));
            request.position = RectangleSum(origin, offset);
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
