#include "LaserAimAdjustment.hpp"
#include "Laser.hpp"
#include "AnimationVm.hpp"
#include "LaserPlayerOverlap.hpp"
#include "AngleMath.hpp"
#include "SecondaryAngleDifference4287A0.hpp"
#include <math.h>
#pragma intrinsic(fabs)

struct LaserAimPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace {
inline void DecrementLaserTarget(float &angle, const float &step)
{
    angle = NormalizeAngle(angle - step);
}
}

namespace {
inline void AddLaserAimStep(float &angle, double step)
{
    angle = static_cast<float>(angle + step);
}
}

int __fastcall UpdateWaitingInfiniteLaserAim(SecondaryActorStateView *self)
{
    const LaserAimStepView *step = reinterpret_cast<const LaserAimStepView *>(self);
    LaserDataInf *current = g_LaserManager->head.next;
    g_LaserManager->cursor = current;
    while (current)
    {
        if (current->unknown010 == 1 && current->state == 3)
        {
            LaserInfiniteInf *laser = static_cast<LaserInfiniteInf *>(current);
            CameraVector origin;
            reinterpret_cast<LaserAimPolarVector *>(&origin)->SetPolar(laser->angle,
                static_cast<float>(laser->unknown058 / 10.0));
            origin.x = laser->position.x + origin.x;
            origin.y = laser->position.y + origin.y;
            origin.z = laser->position.z + origin.z;
            DecrementLaserTarget(laser->params.angle, step->angleStep);
            if (ProbeLaserPlayerOverlap(&origin, laser->angle, 5.0f, laser->unknown058) == 1 ||
                (laser->timer.current >= laser->params.delayFrames - 60 && laser->state == 3))
            {
                reinterpret_cast<AnimationVmView *>(&laser->vm)->flags.value |= 0x8000;
                reinterpret_cast<AnimationVmView *>(&laser->vm)->color2 = 0xffff4040u;
            }
            else
            {
                reinterpret_cast<AnimationVmView *>(&laser->vm)->flags.value &= ~0x8000u;
                laser->unknown644 = 0;
                float difference = SecondaryAngleDifference4287A0(laser->params.angle, laser->angle);
                double advance;
                if (!(fabs(difference) < static_cast<double>(0.049087387f)))
                    advance = difference * static_cast<double>(0.1f);
                else advance = difference;
                AddLaserAimStep(laser->angle, advance);
                laser->angle = NormalizeAngle(laser->angle);
            }
        }
        LaserDataInf *cursor = g_LaserManager->cursor;
        if (!cursor) break;
        current = cursor->next;
        g_LaserManager->cursor = current;
    }
    return 0;
}
