#pragma once
#include "Camera.hpp"

// 0x4322F0: geometric test only, without the damage-state gates at 0x432070.
int __stdcall ProbeLaserPlayerOverlap(const CameraVector *position,
    float angle, float width, float length);
