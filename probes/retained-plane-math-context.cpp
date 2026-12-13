#include "Camera.hpp"

float __stdcall PlaneDistanceSquared407070(const CameraVector *, const CameraVector *);
float __stdcall PlaneDistanceSquared407540(const CameraVector *, const CameraVector *);
float __stdcall PlaneDistanceSquared408200(const CameraVector *, const CameraVector *);
float __stdcall PlaneDistanceSquared4196C0(const CameraVector *, const CameraVector *);
float __stdcall PlaneDistanceSquared428810(const CameraVector *, const CameraVector *);
float __stdcall PlaneDistanceSquared433D40(const CameraVector *, const CameraVector *);
float __stdcall PlaneDistanceSquared435530(const CameraVector *, const CameraVector *);
float __stdcall PlaneLengthSquared405F20(const CameraVector *);
float __stdcall PlaneLengthSquared408250(const CameraVector *);

extern "C" float __stdcall RetainedPlaneMathProbe(const CameraVector *left, const CameraVector *right, int operation)
{
    switch (operation)
    {
    case 0: return PlaneDistanceSquared407070(left, right);
    case 1: return PlaneDistanceSquared407540(left, right);
    case 2: return PlaneDistanceSquared408200(left, right);
    case 3: return PlaneDistanceSquared4196C0(left, right);
    case 4: return PlaneDistanceSquared428810(left, right);
    case 5: return PlaneDistanceSquared433D40(left, right);
    case 6: return PlaneDistanceSquared435530(left, right);
    case 7: return PlaneLengthSquared405F20(left);
    default: return PlaneLengthSquared408250(left);
    }
}
