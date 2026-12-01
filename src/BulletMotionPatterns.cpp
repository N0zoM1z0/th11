#include "BulletUpdate.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryAngleDifference40B830.hpp"
#include "StageTween.hpp"
#include "MeshEffects.hpp"
#include "AngleMath.hpp"
#include <math.h>
#pragma intrinsic(atan2, fabs)

int __stdcall AdvanceStageTimer(StageTimerView *self);

// The separate 0x40B9D0 owner has the ordinary ECX/two-float boundary.
// Its native FSINCOS body is not implemented by this declaration.
struct BulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float speed);
};

namespace
{
struct BulletMotionPatternView
{
    StageTimerView timer;
    float speed, angle;
    CameraVector vector;
    int duration, limit, count;
};
typedef char MotionPatternSize[(sizeof(BulletMotionPatternView) == 0x34) ? 1 : -1];

__forceinline BulletMotionPatternView &Motion(BulletUpdateRecordView *self, int index)
{
    return *reinterpret_cast<BulletMotionPatternView *>(&self->patterns[index]);
}

__forceinline void SetBulletVelocity(BulletUpdateRecordView *self, float speed)
{
    reinterpret_cast<BulletPolarVector *>(&self->velocity)->SetPolar(self->angle, speed);
}

__forceinline void QueuePatternSound(BulletUpdateRecordView *self)
{
    int sound = *reinterpret_cast<int *>(self->unknown4bc + 8);
    if (sound >= 0) QueueMeshEffectSound(sound);
}

__forceinline int IncrementPatternCount(int count)
{
    return static_cast<int>(static_cast<unsigned int>(count) + 1u);
}
}

// 0x40A280: the first seventeen frames add a decaying five-unit speed boost.
int __stdcall UpdateBulletInitialSpeed(BulletUpdateRecordView *self)
{
    if (self->patterns[0].timer.current <= 16)
    {
        float speed = static_cast<float>(5.0 - self->patterns[0].timer.fraction * 5.0 * 0.0625);
        speed += self->speed;
        SetBulletVelocity(self, speed);
        return AdvanceStageTimer(&self->patterns[0].timer);
    }
    self->patternFlags ^= 1;
    return AdvanceStageTimer(&self->patterns[0].timer);
}

// 0x40A300: accelerate speed and velocity, retaining heading at tiny XY speed.
int __stdcall UpdateBulletAcceleration(BulletUpdateRecordView *self)
{
    if (Motion(self, 1).timer.current >= Motion(self, 1).duration)
    {
        self->patternFlags &= ~4u;
        return AdvanceStageTimer(&Motion(self, 1).timer);
    }
    self->speed += Motion(self, 1).speed * g_AnimationTimeScale;
    CameraVector movement = { Motion(self, 1).vector.x * g_AnimationTimeScale,
        Motion(self, 1).vector.y * g_AnimationTimeScale, Motion(self, 1).vector.z * g_AnimationTimeScale };
    self->velocity.x += movement.x;
    self->velocity.y += movement.y;
    self->velocity.z = movement.z + self->velocity.z;
    // Heading observes the rounded velocity already written to the record.
    const volatile CameraVector &velocity = self->velocity;
    volatile float result;
    result = static_cast<float>(fabs(static_cast<double>(velocity.x)));
    if (static_cast<double>(result) > static_cast<double>(0.0001f) ||
        (result = static_cast<float>(fabs(static_cast<double>(velocity.y))),
            static_cast<double>(result) > static_cast<double>(0.0001f)))
    {
        result = static_cast<float>(atan2(static_cast<double>(velocity.y),
            static_cast<double>(velocity.x)));
        self->angle = result;
    }
    return AdvanceStageTimer(&Motion(self, 1).timer);
}

// 0x40A420: adjust heading and scalar speed, then recompute XY velocity.
int __stdcall UpdateBulletAngularAcceleration(BulletUpdateRecordView *self)
{
    if (Motion(self, 2).timer.current >= Motion(self, 2).duration)
    {
        self->patternFlags &= ~8u;
        return AdvanceStageTimer(&Motion(self, 2).timer);
    }
    self->angle = AddAngles(self->angle, Motion(self, 2).angle * g_AnimationTimeScale);
    self->speed += Motion(self, 2).speed * g_AnimationTimeScale;
    const volatile float &storedAngle = self->angle;
    reinterpret_cast<BulletPolarVector *>(&self->velocity)->SetPolar(storedAngle, self->speed);
    return AdvanceStageTimer(&Motion(self, 2).timer);
}

// 0x40A4C0 / 0x40A5D0 / 0x40A6D0 share the third pattern record.
int __stdcall UpdateBulletRepeatedRelativeTurn(BulletUpdateRecordView *self)
{
    float speed;
    if (Motion(self, 3).timer.current >= Motion(self, 3).duration)
    {
        QueuePatternSound(self);
        Motion(self, 3).count = IncrementPatternCount(Motion(self, 3).count);
        if (Motion(self, 3).count >= Motion(self, 3).limit) self->patternFlags &= ~0x10u;
        self->angle += Motion(self, 3).angle;
        speed = self->speed = Motion(self, 3).speed;
        Motion(self, 3).timer.SetFrame(-1);
    }
    else
        speed = self->speed - Motion(self, 3).timer.fraction * self->speed / Motion(self, 3).duration;
    SetBulletVelocity(self, speed);
    return AdvanceStageTimer(&Motion(self, 3).timer);
}

int __stdcall UpdateBulletRepeatedAbsoluteTurn(BulletUpdateRecordView *self)
{
    float speed;
    if (Motion(self, 3).timer.current >= Motion(self, 3).duration)
    {
        QueuePatternSound(self);
        Motion(self, 3).count = IncrementPatternCount(Motion(self, 3).count);
        if (Motion(self, 3).count >= Motion(self, 3).limit) self->patternFlags &= ~0x40u;
        self->angle = Motion(self, 3).angle;
        speed = self->speed = Motion(self, 3).speed;
        Motion(self, 3).timer.SetFrame(-1);
    }
    else
        speed = self->speed - Motion(self, 3).timer.fraction * self->speed / Motion(self, 3).duration;
    SetBulletVelocity(self, speed);
    return AdvanceStageTimer(&Motion(self, 3).timer);
}

int __stdcall UpdateBulletRepeatedAimTurn(BulletUpdateRecordView *self)
{
    float speed;
    if (Motion(self, 3).timer.current >= Motion(self, 3).duration)
    {
        QueuePatternSound(self);
        Motion(self, 3).count = IncrementPatternCount(Motion(self, 3).count);
        if (Motion(self, 3).count >= Motion(self, 3).limit) self->patternFlags &= ~0x20u;
        self->angle = AddAngles(AngleToSecondaryPlayer(&self->position), Motion(self, 3).angle);
        speed = self->speed = Motion(self, 3).speed;
        Motion(self, 3).timer.SetFrame(-1);
    }
    else
        speed = self->speed - Motion(self, 3).timer.fraction * self->speed / Motion(self, 3).duration;
    SetBulletVelocity(self, speed);
    return AdvanceStageTimer(&Motion(self, 3).timer);
}

// 0x40ABA0: turn a fraction of the signed shortest angle toward the player.
int __stdcall UpdateBulletHomingTurn(BulletUpdateRecordView *self)
{
    if (Motion(self, 8).timer.current >= Motion(self, 8).duration)
    {
        self->patternFlags &= ~0x800000u;
        return AdvanceStageTimer(&Motion(self, 8).timer);
    }
    self->angle = AddAngles(self->angle,
        SecondaryAngleDifference40B830(
            AddAngles(Motion(self, 8).angle, AngleToSecondaryPlayer(&self->position)),
            self->angle) * Motion(self, 8).speed * g_AnimationTimeScale);
    SetBulletVelocity(self, self->speed);
    return AdvanceStageTimer(&Motion(self, 8).timer);
}

// 0x40AC60 uses the tween at +0x8C0, not a player-position accessor.
int __stdcall UpdateBulletVelocityTween(BulletUpdateRecordView *self)
{
    if (Motion(self, 9).timer.current >= Motion(self, 9).duration)
    {
        self->patternFlags &= ~0x2000000u;
        self->speed = Motion(self, 9).speed;
        self->position = Motion(self, 9).vector;
        SetBulletVelocity(self, self->speed);
    }
    else
    {
        CameraVector previous = self->position;
        StageVectorTween *tween = reinterpret_cast<StageVectorTween *>(self->unknown8bc + 4);
        CameraVector position = StepStageVectorTween(tween);
        CameraVector velocity = { position.x - previous.x, position.y - previous.y,
            position.z - previous.z };
        self->velocity = velocity;
        if (static_cast<float>(fabs(self->velocity.x)) > static_cast<double>(0.0001f) ||
            static_cast<float>(fabs(self->velocity.y)) > static_cast<double>(0.0001f))
            self->angle = static_cast<float>(atan2(self->velocity.y, self->velocity.x));
    }
    self->velocity.z = 0.0f;
    return AdvanceStageTimer(&Motion(self, 9).timer);
}

// 0x40ADC0 resets its timer every call; its expired branch clears bits 0xA.
void __stdcall UpdateBulletPositionDrift(BulletUpdateRecordView *self)
{
    if (Motion(self, 10).timer.current >= Motion(self, 10).duration)
        self->patternFlags &= ~0xau;
    else
    {
        CameraVector movement = { Motion(self, 10).vector.x * g_AnimationTimeScale,
            Motion(self, 10).vector.y * g_AnimationTimeScale, Motion(self, 10).vector.z * g_AnimationTimeScale };
        self->position.x += movement.x;
        self->position.y += movement.y;
        self->position.z = movement.z + self->position.z;
    }
    Motion(self, 10).timer.SetFrame(-1);
}
