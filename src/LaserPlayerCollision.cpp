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
inline CameraVector *ScaledHalfSize(CameraVector *output, const SecondaryPlayerControllerView *player, double scale)
{
    output->x = player->halfSize.x * scale;
    output->y = player->halfSize.y * scale;
    output->z = player->halfSize.z * scale;
    return output;
}
inline CameraVector *SubtractPair(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x - right.x;
    output->y = left.y - right.y;
    output->z = left.z - right.z;
    return output;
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
    CameraVector difference = {player->position.x - position->x, player->position.y - position->y, player->position.z - position->z};
    float rotation = -angle;
    float sine = BeamSine(rotation);
    float cosine = BeamCosine(rotation);
    CameraVector center = {
        difference.x * cosine - sine * difference.y,
        difference.x * sine + difference.y * cosine, difference.z
    };
    CameraVector scaled, minimum, maximum;
    SubtractPair(&minimum, center, *ScaledHalfSize(&scaled, player, 16.0));
    AddPair(&maximum, center, *ScaledHalfSize(&scaled, player, 16.0));
    if (minimum.x > length || minimum.y > width * 0.5 ||
        maximum.x < 0.0f || maximum.y < -width * 0.5) return 0;

    minimum.x = center.x - player->halfSize.x;
    minimum.y = center.y - player->halfSize.y;
    maximum.x = center.x + player->halfSize.x;
    maximum.y = center.y + player->halfSize.y;
    if (minimum.x > length || minimum.y > width * 0.5 ||
        maximum.x < 0.0f || maximum.y < -width * 0.5) return 2;

    if (g_SecondaryActorHud &&
        reinterpret_cast<SecondaryControllerHudView *>(g_SecondaryActorHud)->blocked) return 0;
    if (player->mode == 2 || player->mode == 4 || player->mode == 3 ||
        (player->flags & 2) || player->statusTime.current > 0) return 0;
    BeginSecondaryCollision(reinterpret_cast<SecondaryCollisionReferencesView *>(player));
    return 1;
}
