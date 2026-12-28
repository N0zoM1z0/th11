#include "BulletUpdate.hpp"
#include "BulletViewport.hpp"
#include "AnimationDocument.hpp"
#include "AnimationExecution.hpp"
#include "SecondaryActorRuntime.hpp"

// The bullet and actor graze tables have identical values but distinct storage.
extern int g_BulletGrazeValues[5];

int __stdcall CheckSecondaryPlayerRectangle(const float *extent,
    const CameraVector *position);

namespace
{
__forceinline void ScaleBulletVector(CameraVector &output,
    const CameraVector &input, float scale)
{
    output.x = input.x * scale;
    output.y = input.y * scale;
    output.z = input.z * scale;
}

__forceinline void AddHalfBulletMovement(CameraVector &position, const CameraVector &movement)
{
    position.x += movement.x;
    const float y = movement.y;
    position.y = y + position.y;
    const float z = movement.z;
    position.z = z + position.z;
}

__forceinline void AddClearingBulletMovement(CameraVector &position, float &positionZ, const CameraVector &movement, const float &movementZ)
{
    position.x += movement.x;
    const float y = movement.y;
    position.y = y + position.y;
    const float z = movementZ;
    positionZ = z + positionZ;
}

__forceinline void MoveBullet(CameraVector &position, const CameraVector &velocity)
{
    CameraVector movement;
    ScaleBulletVector(movement, velocity, g_AnimationTimeScale);
    CameraVector *out = &position;
    out->x += movement.x;
    out->y += movement.y;
    out->z += movement.z;
}

__forceinline void MoveBulletHalfSpeed(BulletUpdateRecordView *self)
{
    CameraVector scaled, movement;
    ScaleBulletVector(scaled, self->velocity, g_AnimationTimeScale);
    ScaleBulletVector(movement, scaled, 0.5f);
    AddHalfBulletMovement(self->position, movement);
}

__forceinline void MoveClearingBullet(BulletUpdateRecordView *self)
{
    CameraVector scaled, movement;
    ScaleBulletVector(scaled, self->velocity, g_AnimationTimeScale);
    ScaleBulletVector(movement, scaled, 0.5f);
    AddClearingBulletMovement(self->position, self->position.z, movement, movement.z);
}
}

// Complete 0x408900..0x408CFA owner. Pattern owners remain separate calls.
int __stdcall UpdateBulletRecord(BulletUpdateRecordView *self)
{
    if (self->flags & 8)
    {
        ResetBulletRecord(self);
        return -1;
    }
    switch (self->state)
    {
    case 3:
        MoveClearingBullet(self);
        break;
    case 2:
        MoveBulletHalfSpeed(self);
        if (self->animation.integerVariables[0])
        {
            self->state = 1;
            goto active;
        }
        break;
    case 1:
active:
    {
        ExecuteBulletPatternCommands(self);
        if (self->patternFlags)
        {
            if (self->patternFlags & 1) UpdateBulletInitialSpeed(self);
            if (self->patternFlags & 4) UpdateBulletAcceleration(self);
            if (self->patternFlags & 8) UpdateBulletAngularAcceleration(self);
            if (self->patternFlags & 0x10) UpdateBulletRepeatedRelativeTurn(self);
            if (self->patternFlags & 0x40) UpdateBulletRepeatedAbsoluteTurn(self);
            if (self->patternFlags & 0x20) UpdateBulletRepeatedAimTurn(self);
            if (self->patternFlags & 0x100) UpdateBulletWallBounce(self);
            if (self->patternFlags & 0x800000) UpdateBulletHomingTurn(self);
            if (self->patternFlags & 0x2000000) UpdateBulletVelocityTween(self);
            if (self->patternFlags & 0x8000000) UpdateBulletPositionDrift(self);
            if (self->patternFlags & 0x1000)
            {
                if (self->patterns[5].timer.current <= 0)
                    self->patternFlags ^= 0x1000;
                else
                    OffsetSecondaryTimer(&self->patterns[5].timer, -1.0f);
            }
        }
        CameraVector &position = self->position;
        MoveBullet(position, self->velocity);
        if (self->flags & 2)
        {
            int collision;
            if (!(self->flags & 0x10))
                collision = CheckSecondaryPlayerRectangle(&self->width, &position);
            else
                collision = CheckSecondaryActorCollision(&position, self->width);
            if (collision == 1)
            {
                self->state = 3;
                self->animation.event = 1;
                if (self->clearScript >= 0)
                    g_SecondaryActorFiles->file->CreatePositionedVmId(
                        self->clearScript, &position, 0x16);
            }
            else if (collision == 2 && !(self->flags & 4))
            {
                IncrementSecondaryCollisionCount();
                self->flags |= 4;
                g_SecondaryActorFiles->file->CreatePositionedVmId(0x9c, &position, 0x16);
                AddSecondaryCollisionValue(g_BulletGrazeValues[g_SecondaryActorDifficulty]);
                QueueSecondaryActorSound(0x1c, position.x);
            }
        }
        break;
    }
    }

    if (self->animation.unknown3ac)
    {
        if (self->patternFlags & 0x20000) WrapBulletHorizontal(self);
        if (self->patternFlags & 0x40000) WrapBulletVertical(self);
        if (self->outsideGrace <= 0)
        {
            AnimationSpriteView *sprite = reinterpret_cast<AnimationSpriteView *>(self->animation.unknown3ac);
            if (reinterpret_cast<const BulletViewportPoint *>(&self->position)->IsOutsideExtendedArea(
                    sprite->width, sprite->height))
                goto erase;
        }
    }
    if (self->countdown004)
        self->countdown004 = static_cast<int>(static_cast<unsigned int>(self->countdown004) - 1u);
    if (self->outsideGrace > 0) --self->outsideGrace;
    if (ExecuteAnimationVm(&self->animation))
    {
    erase:
        ResetBulletRecord(self);
        return -1;
    }
    return 0;
}
