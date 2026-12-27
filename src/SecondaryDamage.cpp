#include "SecondaryDamage.hpp"
#include "AnimationVmFactory.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

namespace
{
inline float PlaneDistanceSquared(const CameraVector &left, const CameraVector &right)
{
    float result = (left.x - right.x) * (left.x - right.x) + (left.y - right.y) * (left.y - right.y);
    return result;
}

inline bool DamageElapsed(const SecondaryDamageTimerView &time, int period)
{
    return time.current != time.previous && time.current % period == 0;
}

inline void BoxAround(CameraVector *lower, CameraVector *upper, const CameraVector &center, const float &width, const float &height)
{
    lower->x = static_cast<float>(center.x - width * 0.5);
    lower->y = static_cast<float>(center.y - height * 0.5);
    upper->x = static_cast<float>(center.x + width * 0.5);
    upper->y = static_cast<float>(center.y + height * 0.5);
}

inline float DamageSine(float angle)
{
    float result = static_cast<float>(sin(angle));
    return result;
}

inline float DamageCosine(float angle)
{
    float result = static_cast<float>(cos(angle));
    return result;
}

__forceinline int AddDamage(int left, int right)
{
    return static_cast<int>(static_cast<unsigned int>(left) + right);
}
}

int __stdcall SampleSecondaryActorDamage(const CameraVector *position, const float *extent)
{
    SecondaryDamageReferencesView *self = reinterpret_cast<SecondaryDamageReferencesView *>(g_SecondaryActorReferences);
    int damage = 0;
    if (self->damageTime.current == self->damageTime.previous) return 0;
    CameraVector lower, upper;
    CameraVector minimum, maximum;
    BoxAround(&minimum, &maximum, *position, extent[0], extent[1]);
    SecondaryProjectileView *projectile = &self->projectiles[0];
    for (int index = 0; index < 256; ++index, ++projectile)
    {
        if (!projectile->state || projectile->state == 2) continue;
        SecondaryProjectileParameters *parameters = projectile->parameters;
        BoxAround(&lower, &upper, projectile->motion.position, parameters->width, parameters->height);
        if (lower.y > maximum.y || lower.x > maximum.x || upper.y < minimum.y || upper.x < minimum.x) continue;
        if (parameters->kind != 4 && lower.y < -0.0f) continue;
        if (parameters->kind == 4 && maximum.y < -0.0f) continue;
        if (parameters->onHit && parameters->onHit(self, projectile, position)) continue;
        if (!projectile->hitSignalled)
        {
            SignalSecondaryProjectileHit(&projectile->animationId);
            projectile->hitSignalled = 1;
        }
        projectile->hitThisFrame = 1;
        if (projectile->parameters->kind == 4)
        {
            if (projectile->time.Elapsed(4)) damage = AddDamage(damage, projectile->damage);
        }
        else damage = AddDamage(damage, projectile->damage);
        if (projectile->parameters->kind != 4 && projectile->parameters->kind != 1)
        {
            AnimationVmView *vm = ClearMissingAnimationId(&projectile->animationId);
            float angle = reinterpret_cast<SecondaryActorAnimationView *>(vm)->angle;
            AnimationVmId &id = reinterpret_cast<AnimationVmId &>(projectile->animationId);
            ReleaseSecondaryAnimation(id);
            id.value = 0;
            if (projectile->parameters->kind != 2)
                projectile->animationId = CreateAnimationVmId(self->file, projectile->parameters->script + 5, 0x16).value;
            else if (SecondaryActorEnemy()->active)
            {
                projectile->animationId = CreateAnimationVmId(self->file, projectile->parameters->script + 6, 0x16).value;
                damage = AddDamage(damage, projectile->damage / 3);
            }
            else projectile->animationId = CreateAnimationVmId(self->file, projectile->parameters->script + 5, 0x16).value;
            vm = ClearMissingAnimationId(&projectile->animationId);
            vm->flags.value |= 4;
            reinterpret_cast<SecondaryActorAnimationView *>(vm)->angle = angle;
            projectile->motion.position.z = 0.1f;
            projectile->state = 2;
            projectile->motion.speed = static_cast<float>(projectile->motion.speed * 0.125);
            PositionSecondaryDamageAnimation(&projectile->motion.position,
                &reinterpret_cast<SecondaryActorAnimationView *>(vm)->position);
        }
        if (projectile->parameters->kind == 1)
        {
            if (projectile->damage > 1)
            {
                projectile->damage /= 10;
                if (projectile->damage <= 0) projectile->damage = 1;
            }
        }
        else if (projectile->parameters->kind == 2) QueueSecondaryActorSound(0x32, projectile->motion.position.x);
        else if (projectile->parameters->kind == 3)
            AllocateSecondaryDamageRegion(self, &projectile->motion.position, 32.0f, 1.4f, 0xd, projectile->damage / 3);
    }
    damage = AddDamage(damage, SampleSecondarySpecialDamage(position, extent));
    SecondaryDamageRegionView *region = &self->regions[0];
    for (int index = 0; index < 32; ++index, ++region)
    {
        if (!(region->flags & 1)) continue;
        if (DamageElapsed(region->time, region->period)) continue;
        if (!(region->flags & 2))
        {
            if (region->angle == 0.0f)
            {
                if (region->motion.position.x - region->width * 0.5 > maximum.x ||
                    region->motion.position.x + region->width * 0.5 < minimum.x ||
                    region->motion.position.y - region->height * 0.5 > maximum.y ||
                    region->motion.position.y + region->height * 0.5 < minimum.y) continue;
            }
            else
            {
                CameraVector &delta = lower;
                CameraVector &rotated = upper;
                delta.x = position->x - region->motion.position.x;
                delta.y = position->y - region->motion.position.y;
                float angle = -region->angle;
                float sine = DamageSine(angle);
                float cosine = DamageCosine(angle);
                rotated.x = delta.x * cosine - sine * delta.y;
                rotated.y = delta.x * sine + delta.y * cosine;
                if (-region->width * 0.5 > rotated.x + extent[0] * 0.5 ||
                    region->width * 0.5 < rotated.x - extent[0] * 0.5 ||
                    -region->height * 0.5 > rotated.y + extent[1] * 0.5 ||
                    region->height * 0.5 < rotated.y - extent[1] * 0.5) continue;
            }
        }
        else
        {
            const double reach = region->radius * region->radius;
            float distance = PlaneDistanceSquared(region->motion.position, *position);
            if (reach < distance) continue;
        }
        damage = AddDamage(damage, region->damage);
        region->accumulated = AddDamage(region->accumulated, region->damage);
        if (region->limit <= region->accumulated) region->damage = 0;
    }
    if (damage >= 30)
    {
        damage = static_cast<int>(static_cast<unsigned int>(damage) * 3 - 90) / 5 + 30;
        if (damage >= 70)
        {
            damage = (damage - 50) / 5 + 50;
            if (damage >= 80) damage = 80;
        }
    }
    if (damage)
    {
        g_SecondaryActorScore = AddDamage(g_SecondaryActorScore, (damage / 10 + 10) / 10);
        if (g_SecondaryActorScore >= 1000000000) g_SecondaryActorScore = 999999999;
    }
    return damage;
}

namespace
{
// Dialogue, the spawn/death modes and the invulnerability flag all suppress a hit.
inline bool CollisionBlocked(const SecondaryCollisionReferencesView *self)
{
    SecondaryCollisionHudView *hud = reinterpret_cast<SecondaryCollisionHudView *>(g_SecondaryActorHud);
    if (hud && hud->blocked) return true;
    return self->mode == 2 || self->mode == 4 || self->mode == 3 || (self->flags & 2);
}
}

int __stdcall CheckSecondaryActorCollision(const CameraVector *position, float radius)
{
    SecondaryCollisionReferencesView *self = reinterpret_cast<SecondaryCollisionReferencesView *>(g_SecondaryActorReferences);
    float distance = PlaneDistanceSquared(self->position, *position);
    const double reach = self->shape->radius * self->shape->radius + radius * radius;
    if (distance >= reach)
    {
        float extra = static_cast<float>(radius / 2.5);
        if (extra < 40.0f) extra = 40.0f;
        if (distance >= (self->shape->radius + extra) * (self->shape->radius + extra) + radius * radius) return 0;
        return 2;
    }
    if (CollisionBlocked(self)) return 0;
    if (self->status <= 0) BeginSecondaryCollision(self);
    return 1;
}
