#include "LaserBoundsQuery.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

namespace
{
inline CameraVector *SubtractRadius(CameraVector *output, const CameraVector &center, double radius)
{
    float extent = static_cast<float>(radius);
    output->x = center.x - extent;
    output->y = center.y - extent;
    output->z = center.z - extent;
    return output;
}
inline CameraVector *AddRadius(CameraVector *output, const CameraVector &center, double radius)
{
    float extent = static_cast<float>(radius);
    output->x = center.x + extent;
    output->y = center.y + extent;
    output->z = center.z + extent;
    return output;
}

inline float BoundsSine(float angle)
{
    float result = static_cast<float>(sin(angle));
    return result;
}
inline float BoundsCosine(float angle)
{
    float result = static_cast<float>(cos(angle));
    return result;
}
}

int LaserLineBoundsQueryView::ProbeCircle(const CameraVector *point, float radius)
{
    CameraVector difference = {point->x - position.x,
        point->y - position.y, point->z - position.z};
    float rotation = -angle;
    float sine = BoundsSine(rotation);
    float cosine = BoundsCosine(rotation);
    CameraVector center;
    center.x = difference.x * cosine - sine * difference.y;
    double rotatedY = difference.x * sine;
    rotatedY += difference.y * cosine;
    center.y = rotatedY;
    center.z = difference.z;
    CameraVector minimum, maximum;
    SubtractRadius(&minimum, center, radius);
    AddRadius(&maximum, center, radius);
    if (minimum.x > length || minimum.y > width * 0.5 ||
        maximum.x < 0.0f || maximum.y < -width * 0.5) return 0;
    return 2;
}

int LaserInfiniteBoundsQueryView::ProbeCircle(const CameraVector *point, float radius)
{
    CameraVector difference = {point->x - position.x,
        point->y - position.y, point->z - position.z};
    float rotation = -angle;
    float sine = BoundsSine(rotation);
    float cosine = BoundsCosine(rotation);
    CameraVector center;
    center.x = difference.x * cosine - sine * difference.y;
    double rotatedY = difference.x * sine;
    rotatedY += difference.y * cosine;
    center.y = rotatedY;
    center.z = difference.z;
    CameraVector minimum, maximum;
    SubtractRadius(&minimum, center, radius);
    AddRadius(&maximum, center, radius);
    if (minimum.x > length || minimum.y > width * 0.5 ||
        maximum.x < 0.0f || maximum.y < -width * 0.5) return 0;
    return 2;
}

