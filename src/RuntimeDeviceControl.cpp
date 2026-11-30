#include "RuntimeDeviceControl.hpp"
#include "FrameLoop.hpp"
#include "RenderBatch.hpp"

namespace
{
struct RuntimeDepthWriteView
{
    unsigned char unknown000[0x994];
    DWORD enabled;
};

inline DWORD &DepthWrite(MainRuntimeView *self)
{
    return reinterpret_cast<RuntimeDepthWriteView *>(self)->enabled;
}
}

// 0x42A340 / 0x42A380: flush before changing the cached Z-write state.
HRESULT __stdcall EnableRuntimeDepthWrite(MainRuntimeView *self)
{
    if (DepthWrite(self) != TRUE)
    {
        FlushRenderBatch(g_RenderBatch);
        DepthWrite(self) = TRUE;
        return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    return 0;
}

HRESULT __stdcall DisableRuntimeDepthWrite(MainRuntimeView *self)
{
    if (DepthWrite(self))
    {
        FlushRenderBatch(g_RenderBatch);
        DepthWrite(self) = FALSE;
        return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    return 0;
}

// 0x42A3C0: the generic path flushes and forwards all render-state values.
HRESULT __stdcall SetRuntimeRenderState(MainRuntimeView *self, D3DRENDERSTATETYPE state, DWORD value)
{
    FlushRenderBatch(g_RenderBatch);
    return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(state, value);
}

// 0x42A590: forward the embedded worker to its full stop implementation.
void __stdcall StopMainRuntimeThread(MainRuntimeView *self)
{
    StopRuntimeThread(&reinterpret_cast<FrameRuntimeView *>(self)->worker);
}

// 0x42A7B0 / 0x42A7E0: maintain the flag and all twelve Win32 sections.
void __stdcall InitializeRuntimeCriticalSections(MainRuntimeView *self)
{
    self->flags |= 0x8000;
    for (int i = 0; i < 12; ++i) InitializeCriticalSection(&self->criticalSections[i]);
}

void __stdcall DeleteRuntimeCriticalSections(MainRuntimeView *self)
{
    self->flags &= ~0x8000u;
    for (int i = 0; i < 12; ++i) DeleteCriticalSection(&self->criticalSections[i]);
}
