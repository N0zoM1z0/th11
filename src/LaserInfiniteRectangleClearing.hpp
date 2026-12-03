#pragma once
#include "Laser.hpp"
// Physical view of infinite-laser slot 6; no additional object storage.
struct LaserInfiniteRectangleClearView : LaserInfiniteInf
{
    int ClearRectangle(const CameraVector *center, const CameraVector *size,
        int generateDrops, int respectProtection);
};
