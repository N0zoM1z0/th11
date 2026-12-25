#include "BulletUpdate.hpp"
#include "BulletBoundary.hpp"
#include "BulletViewport.hpp"
#include "AnimationDocument.hpp"
#include "SecondaryClearing.hpp"
#include "SecondaryActorRuntime.hpp"
#include "MeshEffects.hpp"

struct BulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float speed);
};

namespace
{
struct BouncePatternView
{
    StageTimerView timer;
    float speed;
    unsigned char unknown768[0x778 - 0x768];
    int count, limit;
    unsigned int sides;
};
typedef char BouncePatternSize[(sizeof(BouncePatternView) == 0x34) ? 1 : -1];
__forceinline BouncePatternView &Bounce(BulletUpdateRecordView *self)
{
    return *reinterpret_cast<BouncePatternView *>(&self->patterns[4]);
}
__forceinline void QueueBoundarySound(BulletUpdateRecordView *self)
{
    int sound = *reinterpret_cast<int *>(self->unknown4bc + 8);
    if (sound >= 0) g_SoundManagerQueue.QueueEffect(sound);
}
}

void __stdcall UpdateBulletWallBounce(BulletUpdateRecordView *self)
{
    if (!SceneClearOutside(&self->position, 0.0f, 0.0f)) return;
    int reflected = 0;
    if ((Bounce(self).sides & 1) && self->position.y < 0.0f)
    {
        reflected = 1;
        self->angle = -self->angle;
        self->position.y = -self->position.y;
    }
    if ((Bounce(self).sides & 2) &&
        reinterpret_cast<BulletBoundaryView *>(self)->ReflectBottom()) reflected = 1;
    if ((Bounce(self).sides & 8) &&
        reinterpret_cast<BulletBoundaryView *>(self)->ReflectRight()) reflected = 1;
    if ((Bounce(self).sides & 4) &&
        reinterpret_cast<BulletBoundaryView *>(self)->ReflectLeft()) reflected = 1;
    if (Bounce(self).speed > -990.0) self->speed = Bounce(self).speed;
    reinterpret_cast<BulletPolarVector *>(&self->velocity)->SetPolar(self->angle, self->speed);
    if (reflected)
    {
        Bounce(self).count = static_cast<int>(static_cast<unsigned int>(Bounce(self).count) + 1u);
        QueueBoundarySound(self);
    }
    if (Bounce(self).count >= Bounce(self).limit) self->patternFlags &= ~0x100u;
}

void __stdcall WrapBulletHorizontal(BulletUpdateRecordView *self)
{
    AnimationSpriteView *sprite = reinterpret_cast<AnimationSpriteView *>(self->animation.unknown3ac);
    BulletViewportPoint *point = reinterpret_cast<BulletViewportPoint *>(&self->position);
    if (point->IsOutsidePlayfield(sprite->width, sprite->height))
    {
        if (point->x < -192.0f)
        {
            point->x = static_cast<float>(sprite->width + 384.0 + point->x);
            OffsetSecondaryTimer(&self->patterns[6].timer, -1.0f);
            QueueBoundarySound(self);
        }
        else if (point->x > 192.0f)
        {
            point->x = static_cast<float>(point->x - (sprite->width + 384.0));
            OffsetSecondaryTimer(&self->patterns[6].timer, -1.0f);
            QueueBoundarySound(self);
        }
        if (self->patterns[6].timer.current <= 0) self->patternFlags ^= 0x20000;
    }
}

void __stdcall WrapBulletVertical(BulletUpdateRecordView *self)
{
    AnimationSpriteView *sprite = reinterpret_cast<AnimationSpriteView *>(self->animation.unknown3ac);
    BulletViewportPoint *point = reinterpret_cast<BulletViewportPoint *>(&self->position);
    if (point->IsOutsidePlayfield(sprite->width, sprite->height))
    {
        if (self->position.y < 0.0f)
        {
            self->position.y = static_cast<float>(sprite->height + 448.0 + self->position.y);
            OffsetSecondaryTimer(&self->patterns[7].timer, -1.0f);
            QueueBoundarySound(self);
        }
        else if (self->position.y > 448.0)
        {
            self->position.y = static_cast<float>(self->position.y - (sprite->height + 448.0));
            OffsetSecondaryTimer(&self->patterns[7].timer, -1.0f);
            QueueBoundarySound(self);
        }
        if (self->patterns[7].timer.current <= 0) self->patternFlags ^= 0x40000;
    }
}
