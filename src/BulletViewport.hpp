#pragma once
#include "Camera.hpp"

// Layout-compatible position view. Width and height are full extents.
struct BulletViewportPoint : CameraVector
{
    int IsOutsideExtendedArea(float width, float height) const;
    int IsOutsidePlayfield(float width, float height) const;
};
