#include "RuntimeSurfaces.hpp"
#include "RenderBatch.hpp"

namespace
{
struct RuntimeClearRegion
{
    unsigned char unknown000[0x500];
    int x, y, width, height;
    unsigned char unknown510[0x9c0 - 0x510];
    D3DCOLOR color;
};

__forceinline void ClearRuntimeRegion()
{
    RuntimeClearRegion &region = *reinterpret_cast<RuntimeClearRegion *>(&g_MainRuntime);
    D3DRECT rectangle = { region.x, region.y,
        region.x + region.width, region.y + region.height };
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Clear(
        1, &rectangle, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, region.color, 1.0f, 0);
}
}

// 0x429220: switch away from the primary surface when offscreen rendering is active.
int __cdecl BindRuntimeSecondarySurface()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.device->SetRenderTarget(0, runtime.secondarySurface);
        ClearRuntimeRegion();
    }
    return 1;
}

// 0x4292B0: the paired switch back to the primary surface.
int __cdecl BindRuntimePrimarySurface()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.device->SetRenderTarget(0, runtime.primarySurface);
        ClearRuntimeRegion();
    }
    return 1;
}
