#pragma once
#include "Camera.hpp"

// The common prefix read by slot 9 of both derived laser vtables.
struct LaserBoundsQueryFields
{
    unsigned char unknown000[0x3c];
    CameraVector position;
    CameraVector velocity;
    float angle, length, width;
};

struct LaserLineBoundsQueryView : LaserBoundsQueryFields
{
    int ProbeCircle(const CameraVector *point, float radius);
};

struct LaserInfiniteBoundsQueryView : LaserBoundsQueryFields
{
    int ProbeCircle(const CameraVector *point, float radius);
};

typedef char LaserBoundsAngleOffset[(offsetof(LaserBoundsQueryFields, angle) == 0x54) ? 1 : -1];
typedef char LaserBoundsWidthOffset[(offsetof(LaserBoundsQueryFields, width) == 0x5c) ? 1 : -1];
