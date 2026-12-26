// Compile-only context: one self-recursive caller with independent inputs.
#include "MeshEffects.hpp"
#include "MainRuntime.hpp"

int __stdcall InitializeColumnMeshEffect(MeshEffectControllerView *self);

extern "C" int __stdcall InitializeColumnMeshEffectProbe(MeshEffectControllerView *self, int *ctxOpen, int ctxDepth)
{
    int s = (int)(InitializeColumnMeshEffect(self));
    if (ctxOpen)
    {
        ReleaseVmBindingBlock((VmBindingBlockView *)ctxOpen[0]);
        ResetStageMesh((StageMeshView *)ctxOpen[0], *(float *)(ctxOpen + 1), *(float *)(ctxOpen + 2), *(float *)(ctxOpen + 3), *(float *)(ctxOpen + 4));
        RandomNext32((RandomStateView *)ctxOpen[0]);
    }
    if (ctxDepth) s += InitializeColumnMeshEffectProbe(self, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
