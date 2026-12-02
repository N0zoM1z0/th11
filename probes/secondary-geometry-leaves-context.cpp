#include "SecondaryGeometryLeaves.hpp"

extern "C" void __stdcall SecondaryGeometryLeavesProbe(const SecondaryPointGeometryView *point,
    const SecondaryVector2 *other, const SecondaryMotionGeometryView *motion,
    float value, float *output)
{
    output[0] = point->DistanceTo(other);
    output[1] = point->Angle();
    output[2] = motion->VelocityAngle();
    output[3] = SecondaryFloatAbsolute(value);
}

// Independent public callers retain each helper's incoming stack boundary.
extern "C" __declspec(dllexport) float __fastcall SecondaryDistanceTail(const SecondaryPointGeometryView *point, const SecondaryVector2 *other) { return point->DistanceTo(other); }
extern "C" __declspec(dllexport) float __fastcall SecondaryPointAngleTail(const SecondaryPointGeometryView *point) { return point->Angle(); }
extern "C" __declspec(dllexport) float __fastcall SecondaryVelocityAngleTail(const SecondaryMotionGeometryView *motion) { return motion->VelocityAngle(); }
extern "C" __declspec(dllexport) float __cdecl SecondaryAbsoluteTail(float value) { return SecondaryFloatAbsolute(value); }
