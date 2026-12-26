// Compile-only context: one self-recursive caller with independent inputs.
#include "HintLifetime.hpp"
#include "HintPersistence.hpp"
#include "VmBindings.hpp"
#include "MainRuntime.hpp"

void __stdcall DestroyRuntimeHintManager(HintInf *self);

extern "C" int __stdcall DestroyRuntimeHintManagerProbe(HintInf *self, int ctxDepth)
{
    DestroyRuntimeHintManager(self);
    int s = 0;
    if (ctxDepth) s += DestroyRuntimeHintManagerProbe(self, ctxDepth - 1) * 3;
    return s + 1;
}
