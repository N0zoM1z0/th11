#include "BulletCommands.hpp"
#include "AnimationExecution.hpp"
#include "AnimationVmFactory.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryClearing.hpp"
#include "MeshEffects.hpp"
#include "AngleMath.hpp"
#include <string.h>

struct BulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float speed);
};

namespace
{
struct MotionPatternView
{
    StageTimerView timer;
    float speed, angle;
    CameraVector vector;
    int duration, limit, count;
};
__forceinline MotionPatternView &Pattern(BulletUpdateRecordView *self, int index)
{ return *reinterpret_cast<MotionPatternView *>(&self->patterns[index]); }
__forceinline StageVectorTween &Tween(BulletUpdateRecordView *self)
{ return *reinterpret_cast<StageVectorTween *>(self->unknown8bc + 4); }
__forceinline SecondaryHostPatterns &CommandArray(BulletUpdateRecordView *self)
{ return *reinterpret_cast<SecondaryHostPatterns *>(self->unknown4d0); }
__forceinline int &Index(BulletUpdateRecordView *self)
{ return *reinterpret_cast<int *>(self->unknown4bc + 12); }
__forceinline int Sound(BulletUpdateRecordView *self)
{ return *reinterpret_cast<int *>(self->unknown4bc + 8); }
__forceinline short &Type(BulletUpdateRecordView *self)
{ return *reinterpret_cast<short *>(self->unknown8bc + 0x50); }
__forceinline short &Subtype(BulletUpdateRecordView *self)
{ return *reinterpret_cast<short *>(self->unknown8bc + 0x52); }
__forceinline void IncrementIndex(BulletUpdateRecordView *self)
{ Index(self) = static_cast<int>(static_cast<unsigned int>(Index(self)) + 1u); }
__forceinline float CommandAngle(BulletUpdateRecordView *self, const float &encoded)
{
    if (encoded <= -990.0) return self->angle;
    if (encoded >= 990.0) return AngleToSecondaryPlayer(&self->position);
    return encoded;
}
__forceinline float AimBulletAngle(CameraVector *position, double offset)
{
    return AddAngles(AngleToSecondaryPlayer(position), offset);
}
__forceinline void AddBulletVector(CameraVector &to, const CameraVector &by)
{
    to.x += by.x;
    to.y += by.y;
    to.z += by.z;
}
__forceinline void ChangeAppearance(BulletUpdateRecordView *self, const SecondaryHostPattern *command, bool signal)
{
    Type(self) = static_cast<short>(command->value2);
    Subtype(self) = static_cast<short>(command->value3);
    float size = g_BulletTypes[command->value2].collisionSize;
    self->width = self->height = size;
    ResetAnimationVm(&self->animation);
    self->animation.spriteTransform = TransformBulletSprite;
    self->animation.unknown430 = reinterpret_cast<unsigned int>(self);
    BindAnimationFileScript(reinterpret_cast<AnimationFileView *>(g_BulletManager->document),
        g_BulletTypes[command->value2].script, &self->animation);
    self->flags &= ~0x10u;
    switch (g_BulletTypes[Type(self)].clearKind)
    {
    case 0: self->clearScript = Subtype(self) * 2 + 2; break;
    case 1: self->clearScript = g_BulletClearScripts[Subtype(self)]; break;
    case 2: self->clearScript = -1; self->flags |= 0x10; break;
    case 3: self->clearScript = 14; break;
    case 4: self->clearScript = 4; break;
    }
    if (signal) self->animation.event = 2;
}
}

void __fastcall ExecuteBulletPatternCommands(BulletUpdateRecordView *self)
{
    while (Index(self) < 18)
    {
        const int index = Index(self);
        SecondaryHostPattern *command = &CommandArray(self).values[index];
        const unsigned int &opcode = reinterpret_cast<const unsigned int &>(command->value4);
        if (!opcode || (!command->value5 && self->patternFlags)) return;
        if (opcode == 0x80000000u)
        {
            Index(self) = index + 1;
            continue;
        }
        switch (opcode)
        {
        case 1:
            self->patternFlags |= 1;
            SetStageTimer(&self->patterns[0].timer, 0);
            Pattern(self, 0).vector.z = 0.0f;
            break;
        case 4:
            self->patternFlags |= 4;
            Pattern(self, 1).speed = command->real0;
            Pattern(self, 1).angle = CommandAngle(self, command->real1);
            SetStageTimer(&self->patterns[1].timer, 0);
            Pattern(self, 1).duration = command->value2;
            reinterpret_cast<BulletPolarVector *>(&Pattern(self, 1).vector)->SetPolar(
                Pattern(self, 1).angle, Pattern(self, 1).speed);
            if (Index(self) && Sound(self) >= 0) g_SoundManagerQueue.QueueEffect(Sound(self));
            break;
        case 8:
            self->patternFlags |= 8;
            Pattern(self, 2).speed = command->real0;
            Pattern(self, 2).angle = command->real1;
            SetStageTimer(&self->patterns[2].timer, 0);
            Pattern(self, 2).duration = command->value2;
            if (Index(self) && Sound(self) >= 0) g_SoundManagerQueue.QueueEffect(Sound(self));
            break;
        case 0x10: case 0x20: case 0x40:
            self->patternFlags |= opcode;
            Pattern(self, 3).angle = CommandAngle(self, command->real0);
            Pattern(self, 3).speed = command->real1 > -999.0 ? command->real1 : self->speed;
            SetStageTimer(&self->patterns[3].timer, 0);
            Pattern(self, 3).duration = command->value2;
            Pattern(self, 3).limit = command->value3;
            Pattern(self, 3).count = 0;
            break;
        case 0x100:
            self->patternFlags |= opcode;
            Pattern(self, 4).speed = command->real0;
            Pattern(self, 4).limit = command->value2;
            Pattern(self, 4).duration = 0;
            Pattern(self, 4).count = command->value3;
            break;
        case 0x200:
            self->countdown004 = command->value2;
            break;
        case 0x400:
            self->outsideGrace = command->value2;
            IncrementIndex(self);
            continue;
        case 0x800:
            ChangeAppearance(self, command, false);
            break;
        case 0x1000:
            self->patternFlags |= opcode;
            SetStageTimer(&self->patterns[5].timer, command->value2);
            break;
        case 0x2000:
            ClearSceneProjectile(reinterpret_cast<SceneClearProjectileView *>(self));
            break;
        case 0x4000:
            QueueSecondaryActorSound(command->value2, self->position.x);
            break;
        case 0x20000:
            self->patternFlags |= opcode;
            SetStageTimer(&self->patterns[6].timer, command->value2);
            break;
        case 0x40000:
            self->patternFlags |= opcode;
            SetStageTimer(&self->patterns[7].timer, command->value2);
            break;
        case 0x80000:
        {
            SecondaryActorRecord record;
            record.parameters.speed = command->real0;
            record.parameters.speed2 = command->real1;
            record.parameters.position = self->position;
            unsigned int packed = command->value2;
            record.parameters.kind = static_cast<short>((packed >> 24) & 0x7f);
            record.parameters.type = reinterpret_cast<const unsigned char *>(&command->value2)[2];
            record.parameters.subtype = reinterpret_cast<const signed char *>(&command->value2)[1];
            const int detach = command->value2 & 0x80000000;
            *reinterpret_cast<int *>(&record.parameters.unknown20c) = static_cast<int>(packed) & 0xff;
            record.parameters.count0 = static_cast<short>(command->value3);
            Index(self) = index + 1;
            ++command;
            record.parameters.count1 = static_cast<short>(command->value2);
            record.parameters.angle = command->real0;
            record.parameters.angle2 = command->real1;
            record.parameters.flags = command->value3;
            record.parameters.patterns = CommandArray(self);
            EmitSecondaryHostRecord(&record.parameters);
            IncrementIndex(self);
            if (detach == 0) continue;
            ClearSceneProjectile(reinterpret_cast<SceneClearProjectileView *>(self));
            break;
        }
        case 0x200000:
            *reinterpret_cast<int *>(self->unknown48c) = command->value2;
            IncrementIndex(self);
            continue;
        case 0x400000:
            Index(self) = command->value2;
            continue;
        case 0x800000:
            self->patternFlags |= 0x800000u;
            Pattern(self, 8).speed = command->real0;
            Pattern(self, 8).angle = command->real1;
            self->patterns[8].timer.SetFrame(-1);
            Pattern(self, 8).duration = command->value2;
            break;
        case 0x1000000:
            ChangeAppearance(self, command, true);
            break;
        case 0x2000000:
        {
            self->patternFlags |= 0x2000000u;
            Pattern(self, 9).vector.x = command->real0;
            Pattern(self, 9).vector.y = command->real1;
            if (command->value3 & 0x100)
            {
                AddBulletVector(Pattern(self, 9).vector, self->position);
            }
            Pattern(self, 9).speed = self->speed;
            Pattern(self, 9).vector.z = 0.0f;
            Pattern(self, 9).duration = command->value2;
            Pattern(self, 9).limit = command->value3 & 0xff;
            SetStageTimer(&self->patterns[9].timer, 0);
            Tween(self).initial = self->position;
            Tween(self).target = reinterpret_cast<MotionPatternView *>(&self->patterns[9])->vector;
            memcpy(&Tween(self).control1, &g_AnimationExecutionZero, sizeof(CameraVector));
            memcpy(&Tween(self).control2, &g_AnimationExecutionZero, sizeof(CameraVector));
            Tween(self).duration = command->value2;
            Tween(self).mode = command->value3 & 0xff;
            ResetAnimationVectorTweenTime(&Tween(self));
            break;
        }
        case 0x4000000:
            if (command->real0 >= 990.0)
                self->angle = AimBulletAngle(&self->position, command->real0 - 999.0);
            else if (command->real0 >= -990.0)
                self->angle = command->real0;
            if (command->real1 >= -990.0) self->speed = command->real1;
            reinterpret_cast<BulletPolarVector *>(&self->velocity)->SetPolar(self->angle, self->speed);
            break;
        case 0x8000000:
            self->patternFlags |= 0x8000000u;
            reinterpret_cast<BulletPolarVector *>(&Pattern(self, 10).vector)->SetPolar(
                command->real0, command->real1);
            Pattern(self, 10).vector.z = 0.0f;
            Pattern(self, 10).angle = command->real0;
            Pattern(self, 10).speed = command->real1;
            Pattern(self, 10).duration = command->value2;
            self->patterns[10].timer.SetFrame(-1);
            break;
        case 0x10000000:
            if (command->value2)
                self->animation.flags.value = (self->animation.flags.value & ~0x60u) | 0x10;
            else
                self->animation.flags.value &= ~0x70u;
            break;
        }
        IncrementIndex(self);
    }
}
