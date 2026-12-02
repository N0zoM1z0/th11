#include "LaserAimAdjustment.hpp"

// A normal-COFF caller preserves the observed ECX callback interface.
extern "C" int __stdcall LaserAimAdjustmentProbe(const LaserAimStepView *step)
{
    return UpdateWaitingInfiniteLaserAim(step);
}
