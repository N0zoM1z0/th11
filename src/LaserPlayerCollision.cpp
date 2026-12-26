#include "LaserPlayerCollision.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

namespace
{
inline float BeamSine(float angle)
{
    float result = static_cast<float>(sin(angle));
    return result;
}
inline float BeamCosine(float angle)
{
    float result = static_cast<float>(cos(angle));
    return result;
}
inline CameraVector *ScaledHalfSize(CameraVector *output, const CameraVector &size, double scale)
{
    output->x = size.x * scale;
    output->y = size.y * scale;
    output->z = size.z * scale;
    return output;
}
inline CameraVector *SubtractPair(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x - right.x;
    output->y = left.y - right.y;
    output->z = left.z - right.z;
    return output;
}
inline void SubtractBeam(float &output, const float &left, const float &right)
{
    output = left - right;
}
inline CameraVector *AddPair(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x + right.x;
    output->y = left.y + right.y;
    output->z = left.z + right.z;
    return output;
}
}

int __stdcall CheckLaserPlayerCollision(const CameraVector *position,
    float angle, float width, float length)
{
    SecondaryPlayerControllerView *player =
        reinterpret_cast<SecondaryPlayerControllerView *>(g_SecondaryActorReferences);
    CameraVector difference;
    difference.x = player->position.x - position->x;
    SubtractBeam(difference.y, player->position.y, position->y);
    difference.z = player->position.z - position->z;
    float rotation = -angle;
    float sine = BeamSine(rotation);
    float cosine = BeamCosine(rotation);
    CameraVector center;
    center.x = difference.x * cosine - sine * difference.y;
    center.y = difference.y * cosine + difference.x * sine;
    center.z = difference.z;
    CameraVector scaledMinimum, scaledMaximum, minimum, maximum;
    SubtractPair(&minimum, center, *ScaledHalfSize(&scaledMinimum, player->halfSize, 16.0));
    AddPair(&maximum, center, *ScaledHalfSize(&scaledMaximum, player->halfSize, 16.0));
    if (minimum.x > length || minimum.y > width * 0.5 ||
        maximum.x < 0.0f || maximum.y < -width * 0.5) return 0;

    CameraVector innerMinimum = {center.x - player->halfSize.x,
        center.y - player->halfSize.y, center.z - player->halfSize.z};
    CameraVector innerMaximum = {center.x + player->halfSize.x,
        center.y + player->halfSize.y, center.z + player->halfSize.z};
    if (innerMinimum.x > length || innerMinimum.y > width * 0.5 ||
        innerMaximum.x < 0.0f || innerMaximum.y < -width * 0.5) return 2;

    if (g_SecondaryActorHud &&
        reinterpret_cast<SecondaryControllerHudView *>(g_SecondaryActorHud)->blocked) return 0;
    if (player->mode == 2 || player->mode == 4 || player->mode == 3 ||
        (player->flags & 2) || player->statusTime.current > 0) return 0;
    BeginSecondaryCollision(reinterpret_cast<SecondaryCollisionReferencesView *>(player));
    return 1;
}
