// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryPlayerStorageLifecycle.hpp"

SecondaryPlayerControllerView *__cdecl CreateSecondaryPlayerController();

extern "C" int __stdcall CreateSecondaryPlayerControllerProbe(int ctxDepth)
{
    int s = (int)(CreateSecondaryPlayerController());
    if (ctxDepth) s += CreateSecondaryPlayerControllerProbe(ctxDepth - 1) * 3;
    return s + 1;
}
