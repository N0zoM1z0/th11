// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryGameplay.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"

unsigned int __cdecl LoadSecondaryDebugSessionBody();

extern "C" int __stdcall LoadSecondaryDebugSessionBodyProbe(int ctxDepth)
{
    int s = (int)(LoadSecondaryDebugSessionBody());
    if (ctxDepth) s += LoadSecondaryDebugSessionBodyProbe(ctxDepth - 1) * 3;
    return s + 1;
}
