#include "SecondaryActorState.hpp"

// Independently retained copies of the measured motion flag operation.
// The original nominal owners of these copies remain unknown.
void __stdcall DisableRetainedPolarMotion4021F0(SecondaryMotionView *motion)
{
    motion->flags &= ~1u;
}

void __stdcall DisableRetainedPolarMotion4104C0(SecondaryMotionView *motion)
{
    motion->flags &= ~1u;
}

void __stdcall ScaleRetainedStageVector428830(const CameraVector *source,
    CameraVector *out, float scale)
{
    out->x = source->x * scale;
    out->y = source->y * scale;
    out->z = source->z * scale;
}
