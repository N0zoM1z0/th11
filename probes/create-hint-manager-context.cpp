// Compile-only context: one self-recursive caller with independent inputs.
#include "HintLifetime.hpp"
#include "HintPersistence.hpp"
#include "VmBindings.hpp"
#include "MainRuntime.hpp"

HintInf *__cdecl CreateHintManager();

extern "C" int __stdcall CreateHintManagerProbe(int ctxDepth)
{
    int s = (int)(CreateHintManager());
    if (ctxDepth) s += CreateHintManagerProbe(ctxDepth - 1) * 3;
    return s + 1;
}
