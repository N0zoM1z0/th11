#include "FrameLoop.hpp"
#include "RenderBatch.hpp"

HRESULT __stdcall EnableRetainedRuntimeFog(MainRuntimeView *self)
{
    FrameRuntimeView &runtime = *reinterpret_cast<FrameRuntimeView *>(self);
    if (runtime.fogEnabled != 1)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.fogEnabled = 1;
        return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(D3DRS_FOGENABLE, TRUE);
    }
    return 0;
}
