#pragma once
#include "SecondaryEmitterAnimation.hpp"

struct SecondaryEmitterFileView : AnimationFileView
{
    AnimationVmId CreatePositionedSecondaryEmitterAnimationVmId(const CameraVector *position, int script);
    AnimationVmId CreateOffsetSecondaryEmitterAnimationVmId(const CameraVector *position, int script);
};
