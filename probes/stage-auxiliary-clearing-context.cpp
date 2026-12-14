#include "StageAuxiliary.hpp"
#include "SecondaryPlayerController.hpp"
int __stdcall ClearStageAuxiliaryHorizontalBand(const CameraVector *, float, int);
int __stdcall DispatchStageAuxiliaryArea(const CameraVector *, const CameraVector *, int);
extern "C" __declspec(dllexport) int __stdcall StageAuxiliaryClearingProbe(const CameraVector *origin, const CameraVector *extent, float radius, int effects, int filter)
{
    ClearSceneProjectilesInRadius(origin, radius, effects, filter);
    ClearStageAuxiliaryHorizontalBand(origin, radius, effects);
    ClearSecondaryObjectsInRadius(origin, radius, effects, filter);
    return DispatchStageAuxiliaryArea(origin, extent, effects);
}
