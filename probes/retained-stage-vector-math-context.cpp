#include "Camera.hpp"
void __stdcall SetRetainedStageVector(CameraVector *, float, float, float);
void __stdcall SubtractRetainedStageVector(const CameraVector *, const CameraVector *, CameraVector *);
void __stdcall AddRetainedStageVectorInPlace(CameraVector *, const CameraVector *);
void __stdcall ScaleRetainedStageVector(const CameraVector *, CameraVector *, float);
void __stdcall ScaleRetainedStageVectorInPlace(CameraVector *, float);
extern "C" void __stdcall RetainedStageVectorMathProbe(CameraVector *out, const CameraVector *left,
    const CameraVector *right, float x, float y, float z, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedStageVector(out, x, y, z); break;
    case 1: SubtractRetainedStageVector(left, right, out); break;
    case 2: AddRetainedStageVectorInPlace(out, right); break;
    case 3: ScaleRetainedStageVector(left, out, x); break;
    case 4: ScaleRetainedStageVectorInPlace(out, x); break;
    }
}
