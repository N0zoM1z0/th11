#include "RuntimeSurfaces.hpp"
#include "RenderBatch.hpp"
#include "FrameLoop.hpp"
#include "PerspectiveCamera.hpp"
#include "AnimationImmediateDrawViews.hpp"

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

// 0x4290E0: start the draw chain with fresh device and renderer state.
int __fastcall BeginRuntimeDrawing(MainRuntimeView *self)
{
    RuntimeSurfaceOwnerView &surfaces = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (surfaces.primarySurface)
    {
        surfaces.device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xffffffff, 1.0f, 0);
        surfaces.device->SetRenderTarget(0, surfaces.primarySurface);
        ClearRuntimeRegion();
    }
    else
    {
        RuntimeClearRegion &region = *reinterpret_cast<RuntimeClearRegion *>(&g_MainRuntime);
        surfaces.device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, region.color, 1.0f, 0);
    }

    RenderBatchView *renderer = g_RenderBatch;
    renderer->cameraOffsetY = 0.0f;
    renderer->cameraOffsetX = 0.0f;
    ImmediateRendererView *state = reinterpret_cast<ImmediateRendererView *>(renderer);
    state->sprite = 0;
    state->texture = 0;
    state->tintEnabled = 0;
    state->unknown4355c1 = 0xff;
    state->blend = 7;
    state->unknown4355c3[0] = 0xff;
    state->unknown4355c3[1] = 0xff;
    state->tint.value = 0x80808080;
    state->pointFilter = 0xff;
    state->geometry = 0xff;

    FrameRuntimeView *runtime = reinterpret_cast<FrameRuntimeView *>(self);
    runtime->activeCamera = &runtime->screenCamera;
    ApplyPerspectiveCamera(reinterpret_cast<PerspectiveCameraView *>(&runtime->screenCamera));
    static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetViewport(&runtime->activeCamera->viewport);
    runtime->activeCameraIndex = 1;
    return 1;
}

// 0x429340: restore the backbuffer and clear the complete render target.
int __cdecl BindRuntimeBackBuffer()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.device->SetRenderTarget(0, runtime.backBuffer);
        RuntimeClearRegion &region = *reinterpret_cast<RuntimeClearRegion *>(&g_MainRuntime);
        runtime.device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, region.color, 1.0f, 0);
    }
    return 1;
}

// 0x4293A0: finish the camera-offset pass after flushing pending vertices.
int __cdecl ResetRuntimeCameraOffset()
{
    FlushRenderBatch(g_RenderBatch);
    PerspectiveCameraView *camera = reinterpret_cast<PerspectiveCameraView *>(
        &reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime)->cameras[0]);
    camera->offsetX = 0.0f;
    camera->offsetY = 0.0f;
    return 1;
}
