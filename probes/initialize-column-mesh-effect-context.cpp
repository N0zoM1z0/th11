// Compile-only context: one self-recursive caller with independent inputs.
#include "MeshEffects.hpp"
#include "MainRuntime.hpp"

int __stdcall InitializeColumnMeshEffect(MeshEffectControllerView *self);

extern "C" int __stdcall InitializeColumnMeshEffectProbe(MeshEffectControllerView *self, int ctxDepth)
{
    int s = (int)(InitializeColumnMeshEffect(self));
    if (ctxDepth) s += InitializeColumnMeshEffectProbe(self, ctxDepth - 1) * 3;
    return s + 1;
}
