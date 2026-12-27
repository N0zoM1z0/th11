// Compile-only context: one caller with independent inputs.
#include "SecondaryPlayerController.hpp"
#include "SecondaryGameplay.hpp"
#include "SecondaryDamage.hpp"

int __stdcall CheckSecondaryPlayerRectangle(const float *extent, const CameraVector *position);

extern "C" int __stdcall CheckSecondaryPlayerRectangleProbe(const float *extent, const CameraVector *position)
{
    return (int)(CheckSecondaryPlayerRectangle(extent, position));
}
