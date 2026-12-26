// Compile-only context: one self-recursive caller with independent inputs.
#include "StageScript.hpp"

void __cdecl InitializePrimaryStageScripts();

extern "C" int __stdcall PrimaryStageScriptsCycleProbe(int ctxDepth)
{
    InitializePrimaryStageScripts();
    int s = 0;
    if (ctxDepth) s += PrimaryStageScriptsCycleProbe(ctxDepth - 1) * 3;
    return s + 1;
}
