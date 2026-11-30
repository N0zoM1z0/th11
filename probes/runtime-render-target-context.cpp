#include "RenderBatch.hpp"

int __cdecl BindRuntimeSecondarySurface();
int __cdecl BindRuntimePrimarySurface();

extern "C" int __stdcall RuntimeRenderTargetProbe(RenderBatchView *renderer)
{
    int result = BindRuntimeSecondarySurface() + BindRuntimePrimarySurface();
    FlushRenderBatch(renderer);
    return result;
}
