#include "SecondaryActorState.hpp"
void __stdcall DisableRetainedPolarMotion4021F0(SecondaryMotionView *);
void __stdcall DisableRetainedPolarMotion4104C0(SecondaryMotionView *);
void __stdcall ScaleRetainedStageVector428830(const CameraVector *, CameraVector *, float);
extern "C" void __stdcall RetainedMotionVectorCopiesProbe(SecondaryMotionView *motion,
    const CameraVector *source, CameraVector *out, float scale, int operation)
{
    switch (operation)
    {
    case 0: DisableRetainedPolarMotion4021F0(motion); break;
    case 1: DisableRetainedPolarMotion4104C0(motion); break;
    case 2: ScaleRetainedStageVector428830(source, out, scale); break;
    }
}
