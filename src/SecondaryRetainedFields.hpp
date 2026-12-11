#pragma once
#include "SecondaryActorState.hpp"

// Retained physical field and vector operations. Original nominal class
// ownership and translation-unit boundaries remain unknown.
float __stdcall SecondaryAnimationScaledWidth(const AnimationVmView *vm);
float __stdcall SecondaryAnimationScaledHeight(const AnimationVmView *vm);
float __stdcall GetSecondaryVectorZ(const CameraVector *vector);
void __stdcall NormalizeAndScaleSecondaryVector(CameraVector *output, const CameraVector *input, float speed);
float __stdcall SecondaryVectorLengthSquared(const SecondaryVector2 *vector);
// Layout-compatible receiver view; no original nominal class is asserted.
struct RetainedAnimationColorView : AnimationVmView
{
    void SetColor2(unsigned int color);
};
typedef char RetainedAnimationColorViewSize[
    sizeof(RetainedAnimationColorView) == sizeof(AnimationVmView) ? 1 : -1];
float __stdcall GetSecondaryMotionAngle(const SecondaryMotionView *motion);
CameraVector *__stdcall GetSecondaryMotionVelocity(SecondaryMotionView *motion);
void __stdcall UnlinkSecondaryActorNode(SecondaryActorNode *node);
SecondaryActorNode *__stdcall GetSecondaryActorPreviousNode(SecondaryActorNode *node);
void __stdcall CopySecondaryRetainedVector(CameraVector *output, const CameraVector *input);
int __fastcall HasSecondaryActorNextNode(const SecondaryActorNode *node);
