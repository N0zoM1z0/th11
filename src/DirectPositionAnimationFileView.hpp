#pragma once
#include "AnimationVm.hpp"

struct DirectPositionAnimationFileView : AnimationFileView
{
    AnimationVmId CreateDirectPositionAnimationVmId(const CameraVector *position, int script, int layer);
};
