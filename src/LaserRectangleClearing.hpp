#pragma once
#include "Laser.hpp"

// View of LaserLineInf's slot 6; no additional object storage.
struct LaserLineRectangleClearView : LaserLineInf
{
    int ClearRectangle(const CameraVector *center, const CameraVector *size,
        int generateDrops, int respectProtection);
};
