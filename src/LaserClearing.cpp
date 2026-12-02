#include "LaserClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"

struct LaserClearPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
inline void AddClearCoordinate(float &point, const float &step)
{ point = step + point; }

inline CameraVector SumClearPosition(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}

inline CameraVector *AddClearPosition(CameraVector *output,
    const CameraVector &left, const CameraVector &right)
{
    output->x = left.x + right.x;
    output->y = left.y + right.y;
    output->z = left.z + right.z;
    return output;
}
inline void DoubleClearStep(CameraVector &step)
{
    step.x = step.x + step.x;
    step.y = step.y + step.y;
    step.z = step.z + step.z;
}
}

int LaserLineClearView::ClearBeam(int generateDrops, int respectProtection)
{
    if (respectProtection && *reinterpret_cast<const int *>(unknown438)) return 0;
    float distance = 8.0f;
    int count = 0;
    CameraVector step;
    reinterpret_cast<LaserClearPolarVector *>(&step)->SetPolar(angle, 8.0f);
    step.z = 0.0f;
    CameraVector initial = SumClearPosition(position, step);
    CameraVector point = initial;
    DoubleClearStep(step);
    if (16.0 < unknown058)
    {
        do
        {
            ++count;
            reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                &point, params.spriteColor * 2 + 2, 0x16);
            if (generateDrops && !(point.x + 32.0 <= -192.0 || point.x - 32.0 >= 192.0 ||
                point.y + 32.0 <= 0.0 || point.y - 32.0 >= 448.0))
                SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, &point,
                    8, 0xffffffff, -1.5707964f, 0.6f);
            AddClearPosition(&point, point, step);
            distance = distance + 16.0;
        } while (distance + 8.0 < unknown058);
    }
    state = 1;
    return count;
}

int LaserInfiniteClearView::ClearBeam(int generateDrops, int respectProtection)
{
    if (respectProtection && (params.flags & 8)) return 0;
    float distance = 8.0f;
    int count = 0;
    CameraVector step;
    reinterpret_cast<LaserClearPolarVector *>(&step)->SetPolar(angle, 8.0f);
    step.z = 0.0f;
    CameraVector initial = SumClearPosition(position, step);
    CameraVector point = initial;
    DoubleClearStep(step);
    if (16.0 < unknown058)
    {
        do
        {
            ++count;
            if (!(point.x + 16.0 <= -192.0 || point.x - 16.0 >= 192.0 ||
                point.y + 16.0 <= 0.0 || point.y - 16.0 >= 448.0))
            {
                reinterpret_cast<AnimationFileView *>(g_LaserManager->document)->CreatePositionedVmId(
                    &point, params.spriteColor * 2 + 2, 0x16);
                if (generateDrops && !(point.x + 32.0 <= -192.0 || point.x - 32.0 >= 192.0 ||
                    point.y + 32.0 <= 0.0 || point.y - 32.0 >= 448.0))
                    SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, &point,
                        8, 0xffffffff, -1.5707964f, 0.6f);
            }
            AddClearCoordinate(point.x, step.x);
            AddClearCoordinate(point.y, step.y);
            AddClearCoordinate(point.z, step.z);
            distance = distance + 16.0;
        } while (distance + 8.0 < unknown058);
    }
    state = 1;
    return count;
}
