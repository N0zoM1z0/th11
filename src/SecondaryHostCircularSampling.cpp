#include "SecondaryHostCircularSampling.hpp"
#include "SecondaryActorRuntime.hpp"
#include "AnimationVmFactory.hpp"
#include "StageMesh.hpp"
#include "AngleMath.hpp"
#include "SecondaryPlayerController.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

struct SecondaryHostBulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
inline CameraVector *CircularSum(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x + right.x;
    // Preserve the observed sample-Y then world-Y read order in the shared sum.
    const volatile float &sampleY = right.y;
    const volatile float &worldY = left.y;
    const double y = sampleY;
    output->y = static_cast<float>(y + worldY);
    output->z = left.z + right.z;
    return output;
}

inline int AddDamage(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) + right); }
}

int __fastcall SampleSecondaryHostArcDamage(SecondaryActorStateView *self)
{
    int damage = 0;
    SecondaryVector2 extent = {16.0f, 16.0f};
    AnimationVmId &id = *reinterpret_cast<AnimationVmId *>(&self->animationIds[0]);
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (!vm) id.value = 0;
    double span = self->counter.value * static_cast<double>(5.8904862f) / self->counter.unknown004;
    vm->flags.value |= 4;
    float &arcSpan = vm->rotation.x;
    arcSpan = span + static_cast<double>(0.3926991f);
    float angle = NormalizeAngle(static_cast<float>(vm->rotation.z - vm->rotation.x * 0.5 +
        vm->rotation.x * 0.015625));
    CameraVector position;
    for (int remaining = 31; remaining; --remaining)
    {
        // The native polar helper writes XY; this callback does not initialize Z.
        reinterpret_cast<SecondaryHostBulletPolarVector *>(&position)->SetPolar(angle, vm->scale.y);
        CircularSum(&position, self->world.position, position);
        damage = AddDamage(damage, SampleSecondaryActorDamage(&position, &extent.x));
        float step = static_cast<float>(vm->rotation.x * 0.03125);
        float nextAngle = angle + step;
        angle = NormalizeAngle(nextAngle);
    }
    if (damage >= 30)
    {
        int difference = static_cast<int>(static_cast<unsigned int>(damage) - 30u);
        int result = AddDamage(static_cast<int>(static_cast<unsigned int>(difference) * 3) / 5, 30);
        if (result >= 70)
        {
            difference = static_cast<int>(static_cast<unsigned int>(result) - 50u);
            result = AddDamage(difference / 5, 50);
            if (result >= 80) return 80;
        }
        return result;
    }
    return damage;
}

int __fastcall SampleSecondaryHostArcCollision(SecondaryActorStateView *self)
{
    AnimationVmId &id = *reinterpret_cast<AnimationVmId *>(&self->animationIds[0]);
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (!vm) id.value = 0;
    float angle = NormalizeAngle(static_cast<float>(vm->rotation.z - vm->rotation.x * 0.5 +
        vm->rotation.x * 0.015625));
    SecondaryVector2 extent = {
        static_cast<float>(self->counter.value * 16.0 / self->counter.unknown004 + 4.0), 12.0f
    };
    CameraVector position;
    for (int remaining = 32; remaining; --remaining)
    {
        reinterpret_cast<SecondaryHostBulletPolarVector *>(&position)->SetPolar(angle, vm->scale.y);
        CircularSum(&position, self->world.position, position);
        CheckSecondaryOrientedFieldCollision(&position, angle, extent.x, extent.y);
        float step = static_cast<float>(vm->rotation.x * 0.03125);
        float nextAngle = angle + step;
        angle = NormalizeAngle(nextAngle);
    }
    return 0;
}

namespace
{
inline float CircularSine(float angle)
{
    float result = static_cast<float>(sin(angle));
    return result;
}

inline float CircularCosine(float angle)
{
    float result = static_cast<float>(cos(angle));
    return result;
}

inline void SubtractCollision(float &output, const float &left, const float &right)
{
    output = left - right;
}

inline CameraVector *ScaleCollisionSize(CameraVector *output, const CameraVector &value, double scale)
{
    output->x = static_cast<float>(value.x * scale);
    output->y = static_cast<float>(value.y * scale);
    return output;
}

inline CameraVector *SubtractCollisionPair(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x - right.x;
    output->y = left.y - right.y;
    return output;
}

inline CameraVector *AddCollisionPair(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x + right.x;
    output->y = left.y + right.y;
    return output;
}

typedef char CircularCollisionHalfSize[(offsetof(SecondaryPlayerControllerView, halfSize) == 0x8e4) ? 1 : -1];
}

int __stdcall CheckSecondaryOrientedFieldCollision(const CameraVector *position,
    float angle, float height, float width)
{
    SecondaryPlayerControllerView *player =
        reinterpret_cast<SecondaryPlayerControllerView *>(g_SecondaryActorReferences);
    CameraVector difference;
    difference.x = player->position.x - position->x;
    SubtractCollision(difference.y, player->position.y, position->y);
    float rotation = -angle;
    float sine = CircularSine(rotation);
    float cosine = CircularCosine(rotation);
    CameraVector center;
    center.x = difference.x * cosine - sine * difference.y;
    center.y = difference.x * sine + difference.y * cosine;

    // The near test uses the player box scaled by 16, the hit test the box itself.
    CameraVector lowerReach, upperReach, nearMinimum, nearMaximum;
    ScaleCollisionSize(&lowerReach, player->halfSize, 16.0);
    SubtractCollisionPair(&nearMinimum, center, lowerReach);
    ScaleCollisionSize(&upperReach, player->halfSize, 16.0);
    AddCollisionPair(&nearMaximum, center, upperReach);
    if (nearMinimum.x > width * 0.5 || nearMinimum.y > height * 0.5 ||
        nearMaximum.x < -width * 0.5 || nearMaximum.y < -height * 0.5) return 0;
    CameraVector minimum, maximum;
    SubtractCollisionPair(&minimum, center, player->halfSize);
    AddCollisionPair(&maximum, center, player->halfSize);
    if (minimum.x > width * 0.5 || minimum.y > height * 0.5 ||
        maximum.x < -width * 0.5 || maximum.y < -height * 0.5) return 2;
    if (g_SecondaryActorHud &&
        reinterpret_cast<SecondaryControllerHudView *>(g_SecondaryActorHud)->blocked) return 0;
    if (player->mode == 2 || player->mode == 4 || player->mode == 3 ||
        (player->flags & 2) || player->statusTime.current > 0) return 0;
    BeginSecondaryCollision(reinterpret_cast<SecondaryCollisionReferencesView *>(player));
    return 1;
}
