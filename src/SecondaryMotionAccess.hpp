#pragma once
#include "SecondaryActorState.hpp"

// Physical motion fields shared by the actor's local and offset records.
float __stdcall GetSecondaryMotionTilt(const SecondaryMotionView *motion);
float __stdcall GetSecondaryMotionEllipseRatio(const SecondaryMotionView *motion);
void __stdcall EnableSecondaryEllipticalMotion(SecondaryMotionView *motion);
void __stdcall SetSecondaryMotionEllipseRatio(SecondaryMotionView *motion, float ratio);
void __stdcall SetSecondaryMotionTilt(SecondaryMotionView *motion, float tilt);
void __stdcall SetSecondaryMotionVelocityY(SecondaryMotionView *motion, float y);
void __stdcall SetSecondaryMotionVelocityX(SecondaryMotionView *motion, float x);
float __stdcall GetSecondaryMotionRadius(const SecondaryMotionView *motion);
float __stdcall GetSecondaryMotionRadialVelocity(const SecondaryMotionView *motion);
void __stdcall EnableSecondaryPolarMotion(SecondaryMotionView *motion);
void __stdcall SetSecondaryVectorComponents(SecondaryVector2 *vector, float x, float y);
float __stdcall GetSecondaryMotionSpeed(const SecondaryMotionView *motion);
void __stdcall DisableSecondaryEllipticalMotion(SecondaryMotionView *motion);
void __stdcall DisableSecondaryPolarMotion(SecondaryMotionView *motion);

void __stdcall SetSecondaryMotionRadialVelocity(SecondaryMotionView *motion, float value);
void __stdcall SetSecondaryMotionRadius(SecondaryMotionView *motion, float value);
void __stdcall SetSecondaryMotionSpeed(SecondaryMotionView *motion, float value);
void __stdcall SetSecondaryMotionAngle(SecondaryMotionView *motion, float angle);
unsigned int __stdcall GetSecondaryMotionPolarMode(const SecondaryMotionView *motion);
void __stdcall SetSecondaryVectorY(SecondaryVector2 *vector, float value);
float __stdcall GetSecondaryVectorY(const SecondaryVector2 *vector);
void __stdcall SetSecondaryVectorX(SecondaryVector2 *vector, float value);
float __stdcall GetSecondaryVectorX(const SecondaryVector2 *vector);
void __stdcall CopySecondaryMotionVelocity(SecondaryMotionView *motion, const CameraVector *velocity);
void __stdcall ResetSecondaryMotion(SecondaryMotionView *motion);
