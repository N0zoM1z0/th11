#include "SecondaryMotionAccess.hpp"
#include "AngleMath.hpp"

float __stdcall GetSecondaryMotionTilt(const SecondaryMotionView *motion)
{
    return motion->tilt;
}

float __stdcall GetSecondaryMotionEllipseRatio(const SecondaryMotionView *motion)
{
    return motion->ellipseRatio;
}

void __stdcall EnableSecondaryEllipticalMotion(SecondaryMotionView *motion)
{
    motion->flags |= 2u;
}

void __stdcall SetSecondaryMotionEllipseRatio(SecondaryMotionView *motion, float ratio)
{
    motion->ellipseRatio = ratio;
}

void __stdcall SetSecondaryMotionTilt(SecondaryMotionView *motion, float tilt)
{
    motion->tilt = NormalizeAngle(tilt);
}

void __stdcall SetSecondaryMotionVelocityY(SecondaryMotionView *motion, float y)
{
    motion->velocity.y = y;
}

void __stdcall SetSecondaryMotionVelocityX(SecondaryMotionView *motion, float x)
{
    motion->velocity.x = x;
}

float __stdcall GetSecondaryMotionRadius(const SecondaryMotionView *motion)
{
    return motion->radius;
}

float __stdcall GetSecondaryMotionRadialVelocity(const SecondaryMotionView *motion)
{
    return motion->radialVelocity;
}

void __stdcall EnableSecondaryPolarMotion(SecondaryMotionView *motion)
{
    motion->flags |= 1u;
}

void __stdcall SetSecondaryVectorComponents(SecondaryVector2 *vector, float x, float y)
{
    vector->x = x;
    vector->y = y;
}

float __stdcall GetSecondaryMotionSpeed(const SecondaryMotionView *motion)
{
    return motion->speed;
}

void __stdcall DisableSecondaryEllipticalMotion(SecondaryMotionView *motion)
{
    motion->flags &= ~2u;
}

void __stdcall DisableSecondaryPolarMotion(SecondaryMotionView *motion)
{
    motion->flags &= ~1u;
}

// Additional retained copies following the host animation validation leaf.
void __stdcall SetSecondaryMotionRadialVelocity(SecondaryMotionView *motion, float value)
{
    motion->radialVelocity = value;
}

void __stdcall SetSecondaryMotionRadius(SecondaryMotionView *motion, float value)
{
    motion->radius = value;
}

void __stdcall SetSecondaryMotionSpeed(SecondaryMotionView *motion, float value)
{
    motion->speed = value;
}

void __stdcall SetSecondaryMotionAngle(SecondaryMotionView *motion, float angle)
{
    motion->angle = NormalizeAngle(angle);
}

unsigned int __stdcall GetSecondaryMotionPolarMode(const SecondaryMotionView *motion)
{
    return motion->flags & 1u;
}

void __stdcall SetSecondaryVectorY(SecondaryVector2 *vector, float value)
{
    vector->y = value;
}

float __stdcall GetSecondaryVectorY(const SecondaryVector2 *vector)
{
    return vector->y;
}

void __stdcall SetSecondaryVectorX(SecondaryVector2 *vector, float value)
{
    vector->x = value;
}

float __stdcall GetSecondaryVectorX(const SecondaryVector2 *vector)
{
    return vector->x;
}

void __stdcall CopySecondaryMotionVelocity(SecondaryMotionView *motion, const CameraVector *velocity)
{
    motion->velocity = *velocity;
}

void __stdcall ResetSecondaryMotion(SecondaryMotionView *motion)
{
    memset(motion, 0, sizeof(*motion));
}
