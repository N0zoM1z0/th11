#include "Camera.hpp"

namespace
{
__forceinline float PlaneDistanceSquared(const CameraVector *left, const CameraVector *right)
{
    float squared = (left->x - right->x) * (left->x - right->x) +
        (left->y - right->y) * (left->y - right->y);
    return squared;
}

__forceinline float PlaneLengthSquared(const CameraVector *vector)
{
    float squared = vector->x * vector->x + vector->y * vector->y;
    return squared;
}
}

// Independently retained copies of the two-dimensional operations. The
// address suffixes distinguish physical entries, not inferred C++ classes.
float __stdcall PlaneDistanceSquared407070(const CameraVector *left, const CameraVector *right)
{ return PlaneDistanceSquared(left, right); }

float __stdcall PlaneDistanceSquared407540(const CameraVector *left, const CameraVector *right)
{ return PlaneDistanceSquared(left, right); }

float __stdcall PlaneDistanceSquared408200(const CameraVector *left, const CameraVector *right)
{ return PlaneDistanceSquared(left, right); }

float __stdcall PlaneDistanceSquared4196C0(const CameraVector *left, const CameraVector *right)
{ return PlaneDistanceSquared(left, right); }

float __stdcall PlaneDistanceSquared428810(const CameraVector *left, const CameraVector *right)
{ return PlaneDistanceSquared(left, right); }

float __stdcall PlaneDistanceSquared433D40(const CameraVector *left, const CameraVector *right)
{ return PlaneDistanceSquared(left, right); }

float __stdcall PlaneDistanceSquared435530(const CameraVector *left, const CameraVector *right)
{ return PlaneDistanceSquared(left, right); }

float __stdcall PlaneLengthSquared405F20(const CameraVector *vector)
{ return PlaneLengthSquared(vector); }

float __stdcall PlaneLengthSquared408250(const CameraVector *vector)
{ return PlaneLengthSquared(vector); }
