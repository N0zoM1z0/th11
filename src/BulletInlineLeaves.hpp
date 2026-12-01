#pragma once
#include "AnimationVm.hpp"

void __stdcall ClearBulletVmBlendMode(AnimationVmView *vm);
void __stdcall SetBulletVmAdditiveBlend(AnimationVmView *vm);
void __stdcall SignalBulletVmEvent2(AnimationVmView *vm);
void __stdcall SubtractBulletVector(CameraVector *left, const CameraVector *right);
float __stdcall BulletPlaneDistanceSquared(const CameraVector *left, const CameraVector *right);
