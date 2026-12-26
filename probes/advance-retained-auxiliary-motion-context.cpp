// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorRuntime.hpp"
#include "AngleMath.hpp"

void __stdcall AdvanceRetainedAuxiliaryMotion(SecondaryMotionView *self);

extern "C" int __stdcall AdvanceRetainedAuxiliaryMotionProbe(SecondaryMotionView *self, int ctxDepth)
{
    AdvanceRetainedAuxiliaryMotion(self);
    int s = 0;
    if (ctxDepth) s += AdvanceRetainedAuxiliaryMotionProbe(self, ctxDepth - 1) * 3;
    return s + 1;
}
