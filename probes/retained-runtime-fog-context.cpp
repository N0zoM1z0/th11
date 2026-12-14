#include "FrameLoop.hpp"
#include "RenderBatch.hpp"

HRESULT __stdcall EnableRetainedRuntimeFog(MainRuntimeView *);

extern "C" HRESULT __stdcall RetainedRuntimeFogProbe(MainRuntimeView *self, RenderBatchView *renderer, int enable)
{
    if (enable) return EnableRetainedRuntimeFog(self);
    FlushRenderBatch(renderer);
    return DisableRuntimeFog(self);
}
