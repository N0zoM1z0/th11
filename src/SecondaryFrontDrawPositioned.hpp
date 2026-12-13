#pragma once
#include "SecondaryEmitterAnimation.hpp"

struct SecondaryFrontDrawFileView : AnimationFileView
{
    AnimationVmId CreatePositionedFrontSecondaryDrawAnimationVmId(const CameraVector *position, int script);
    AnimationVmId CreateOffsetFrontSecondaryDrawAnimationVmId(const CameraVector *position, int script);
};
