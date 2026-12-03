#pragma once
#include "Laser.hpp"

// Physical view of infinite-laser slot 7; no additional object storage.
struct LaserInfiniteRadiusClearView : LaserInfiniteInf
{
    int ClearRadius(const CameraVector *center, float radius,
        int effects, int respectProtection);
};
