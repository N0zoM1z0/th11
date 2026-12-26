// Compile-only context: one self-recursive caller with independent inputs.
#include "RuntimeSurfaces.hpp"

void __stdcall EnsureRuntimeSurfaces(MainRuntimeView *self);

extern "C" int __stdcall EnsureRuntimeSurfacesProbe(MainRuntimeView *self, int ctxDepth)
{
    EnsureRuntimeSurfaces(self);
    int s = 0;
    if (ctxDepth) s += EnsureRuntimeSurfacesProbe(self, ctxDepth - 1) * 3;
    return s + 1;
}
