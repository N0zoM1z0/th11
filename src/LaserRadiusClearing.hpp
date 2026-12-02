#pragma once
#include "Laser.hpp"

// View of LaserLineInf's slot 7; no additional object storage.
struct LaserLineRadiusClearView : LaserLineInf
{
    int ClearRadius(const CameraVector *center, float radius,
        int effects, int respectProtection);
};
