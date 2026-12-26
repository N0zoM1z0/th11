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
    reinterpret_cast<LaserInitialPolarVector *>(&step)->SetPolar(angle, 8.0f);
    CameraVector initial;
    RectangleSum(&initial, position, step);
    CameraVector point = initial;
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
                    SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, 8,
                        &point, 0xffffffff, -1.5707964f, 0.6f);
                reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                    params.spriteColor * 2 + 2, &point, 0x16);
            }
            ++samples;
            RectangleAdd(point, step);
            distance = distance + 16.0;
        } while (distance + 8.0 <= unknown058);
    }
    if (hits)
    {
        if (hits >= samples)
            clearing = 1;
        else
        {
    int cursor = 0;
    while (cursor < samples && removed[cursor]) ++cursor;
    if (cursor)
    {
        float leading = static_cast<float>(cursor); double scale = leading;
        CameraVector offset;
        RectangleScale(&offset, step, static_cast<float>(scale));
        RectangleAdd(position, offset);
        float length = static_cast<float>(unknown058 - leading * 16.0);
        unknown058 = length;
        if (length > 24.0f)
        {
            params.unknown010 = length;
            unknown064 = static_cast<float>(leading * 16.0);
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
            CameraVector offset;
            RectangleScale(&offset, step, static_cast<float>(first));
            CameraVector result;
            RectangleSum(&result, origin, offset);
            request.position = result;
            SpawnLineLaser(g_LaserManager, &request);
        }
    }
    }}}
    return hits;
}
