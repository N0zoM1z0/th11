#include "Laser.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryViewport428850.hpp"

int __stdcall OffsetSecondaryTimer(StageTimerView *self, float amount);
int __stdcall AdvanceStageTimer(StageTimerView *self);
int __stdcall CheckLaserPlayerCollision(const CameraVector *position,
    float angle, float width, float length);

struct LaserUpdatePolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
inline void AddLaserPosition(CameraVector &point, const CameraVector &origin)
{
    point.x = origin.x + point.x;
    point.y = origin.y + point.y;
    point.z = origin.z + point.z;
}
}

int LaserLineInf::Update()
{
    Unknown00();
    if (patternFlags)
    {
        if (patternFlags & 1) Unknown28();
        if (patternFlags & 4) Unknown2c();
        if (patternFlags & 8) Unknown30();
        if (patternFlags & 0x10) Unknown34();
        if (patternFlags & 0x40) Unknown38();
        if (patternFlags & 0x20) Unknown3c();
        if (patternFlags & 0x100) Unknown40();
        if (patternFlags & 0x20000) Unknown44();
        if (patternFlags & 0x40000) Unknown48();
        if (patternFlags & 0x800000) Unknown4c();
        if (patternFlags & 0x1000)
        {
            if (patterns[5].timer.current <= 0) patternFlags ^= 0x1000;
            else OffsetSecondaryTimer(&patterns[5].timer, -1.0f);
        }
        int &delay = *reinterpret_cast<int *>(unknown438);
        if (delay) --delay;
    }

    if (params.unknown010 > unknown058)
    {
        unknown058 += speed * g_AnimationTimeScale;
        if (params.unknown010 < unknown058) unknown058 = params.unknown010;
    }
    else
    {
        unknown064 += speed * g_AnimationTimeScale;
        float scale = g_AnimationTimeScale;
        CameraVector step = {velocity.x * scale, velocity.y * scale, velocity.z * scale};
        position.x += step.x;
        position.y = step.y + position.y;
        position.z = step.z + position.z;
        if (params.unknown018 > 0.0f && params.unknown018 < unknown058 + unknown064)
        {
            unknown058 = params.unknown018 - unknown064;
            params.unknown010 = unknown058;
            if (unknown058 <= 0.0f) return 1;
        }
    }

    if (timer424.current <= 0)
    {
        CameraVector tip;
        reinterpret_cast<LaserUpdatePolarVector *>(&tip)->SetPolar(angle, unknown058);
        AddLaserPosition(tip, position);
        if (reinterpret_cast<SecondaryViewportPoint428850 *>(&position)->IsOutside(unknown05c, unknown05c) &&
            reinterpret_cast<SecondaryViewportPoint428850 *>(&tip)->IsOutside(unknown05c, unknown05c))
            return 1;
    }
    else OffsetSecondaryTimer(&timer424, -1.0f);

    if (unknown058 > 16.0f && unknown05c > 3.0f)
    {
        CameraVector collisionOrigin;
        reinterpret_cast<LaserUpdatePolarVector *>(&collisionOrigin)->SetPolar(angle,
            static_cast<float>(unknown058 / 10.0));
        AddLaserPosition(collisionOrigin, position);
        float width;
        if (unknown05c < 32.0f) width = unknown05c * 0.5;
        else width = unknown05c - (16.0 + unknown05c) * 0.5;
        int result = CheckLaserPlayerCollision(&collisionOrigin, angle, width,
            static_cast<float>(unknown058 * 4.0 / 5.0));
        if (result == 1)
        {
            CameraVector extent = {32.0f, 32.0f, 0.0f};
            Unknown18(&g_SecondaryActorReferences->position, &extent, 0, 1);
        }
        else if (result == 2)
        {
            if (timer028.current % 3 == 0)
            {
                g_SecondaryActorFiles->file->CreatePositionedVmId(
                    &g_SecondaryActorReferences->position, 156, 22);
                QueueSecondaryActorSound(28, position.x);
                AddSecondaryCollisionValue(g_SecondaryActorCollisionValues[g_SecondaryActorDifficulty]);
                IncrementSecondaryCollisionCount();
            }
            AdvanceStageTimer(&timer028);
        }
    }

    AnimationVmView *first = reinterpret_cast<AnimationVmView *>(&vm);
    AnimationSpriteView *sprite = reinterpret_cast<AnimationSpriteView *>(first->unknown3ac);
    first->flags.value |= 8;
    first->scale.x = unknown05c / sprite->width;
    sprite = reinterpret_cast<AnimationSpriteView *>(first->unknown3ac);
    first->flags.value |= 8;
    first->scale.y = unknown058 / sprite->height;
    ExecuteAnimationVm(first);
    if (unknown064 == 0.0f) ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&vm2));
    return 0;
}
