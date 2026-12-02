#include "Laser.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryActorState.hpp"
#include "StageTween.hpp"
#include "AngleMath.hpp"
#include "LaserPlayerCollision.hpp"

struct LaserInfinitePolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace {
inline void AddInfinitePosition(CameraVector &point, const CameraVector &offset)
{
    point.x = point.x + offset.x;
    point.y = point.y + offset.y;
    point.z = offset.z + point.z;
}
inline void OffsetInfinitePosition(CameraVector &point, const CameraVector &origin)
{
    point.x = origin.x + point.x;
    point.y = origin.y + point.y;
    point.z = origin.z + point.z;
}
}

namespace {
inline void SetInfiniteScale(float &component, unsigned int &flags, const float &value, const float &divisor)
{
    double ratio = static_cast<double>(value) / divisor;
    flags |= 8;
    component = static_cast<float>(ratio);
}
}

int LaserInfiniteInf::Update()
{
    if (unknown058 < params.lengthCap)
    {
        unknown058 += speed * g_AnimationTimeScale;
        if (params.lengthCap < unknown058) unknown058 = params.lengthCap;
    }
    angle = AddAngles(angle, params.angularVelocity * g_AnimationTimeScale);
    if ((params.flags & 1) && g_SecondaryMaster->Slot(0))
        position = g_SecondaryMaster->Slot(0)->state.world.position;

    CameraVector step = {params.velocity.x * g_AnimationTimeScale,
        params.velocity.y * g_AnimationTimeScale, g_AnimationTimeScale * params.velocity.z};
    AddInfinitePosition(position, step);

    switch (state)
    {
    case 3:
        if (timer.current >= params.delayFrames)
        {
            SetStageTimer(&timer, 0);
            state = 4;
        }
        break;
    case 4:
        if (timer.current >= params.growFrames)
        {
            SetStageTimer(&timer, 0);
            unknown05c = params.width;
            state = 2;
        }
        else
        {
            unknown05c = params.width * timer.fraction / params.growFrames;
            break;
        }
        // Fall through when growth finishes.
    case 2:
        if (timer.current < params.activeFrames) break;
        SetStageTimer(&timer, 0);
        state = 5;
        // Fall through when the active duration finishes.
    case 5:
        if (timer.current >= params.fadeFrames) return 1;
        unknown05c = params.width - timer.fraction * params.width / params.fadeFrames;
        break;
    }

    if ((state == 4 || state == 2) && unknown058 > 16.0f)
    {
        CameraVector collisionOrigin;
        reinterpret_cast<LaserInfinitePolarVector *>(&collisionOrigin)->SetPolar(angle,
            static_cast<float>(unknown058 / 10.0));
        OffsetInfinitePosition(collisionOrigin, position);
        double width;
        if (unknown05c < 32.0f) width = unknown05c * 0.5;
        else width = unknown05c - (16.0 + unknown05c) / 3.0;
        int result = CheckLaserPlayerCollision(&collisionOrigin, angle, width,
            static_cast<float>(unknown058 * 4.0 / 5.0));
        if (result == 1)
        {
            CameraVector extent = {32.0f, 32.0f, 0.0f};
            Unknown18(&g_SecondaryActorReferences->position, &extent, 0, 1);
        }
        else if (result == 2 && timer.current % 3 == 0)
        {
            g_SecondaryActorFiles->file->CreatePositionedVmId(
                &g_SecondaryActorReferences->position, 156, 22);
            AddSecondaryCollisionValue(g_SecondaryActorCollisionValues[g_SecondaryActorDifficulty + 5]);
            QueueSecondaryActorSound(28, position.x);
            if (g_SecondaryCollisionCount < 99999999) ++g_SecondaryCollisionCount;
        }
    }

    AnimationVmView *first = reinterpret_cast<AnimationVmView *>(&vm);
    AnimationSpriteView *sprite = reinterpret_cast<AnimationSpriteView *>(reinterpret_cast<AnimationVmView *>(&vm)->unknown3ac);
    SetInfiniteScale(first->scale.x, first->flags.value, unknown05c, sprite->width);
    sprite = reinterpret_cast<AnimationSpriteView *>(reinterpret_cast<AnimationVmView *>(&vm)->unknown3ac);
    SetInfiniteScale(first->scale.y, first->flags.value, unknown058, sprite->height);
    ExecuteAnimationVm(first);
    if (unknown064 == 0.0f) ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&vm2));
    return 0;
}
