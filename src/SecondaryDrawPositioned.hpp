#pragma once
#include "SecondaryEmitterAnimation.hpp"

struct SecondaryDrawFileView : AnimationFileView
{
    AnimationVmId CreatePositionedSecondaryDrawAnimationVmId(const CameraVector *position, int script);
    AnimationVmId CreateOffsetSecondaryDrawAnimationVmId(const CameraVector *position, int script);
};
