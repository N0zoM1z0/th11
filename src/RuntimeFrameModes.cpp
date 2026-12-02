#include "RuntimeFrameModes.hpp"
#include "FrameLoop.hpp"
#include "RuntimeFramePacing.hpp"
#include "WindowInitialization.hpp"
#include "FrameClock.hpp"
#include "RenderBatch.hpp"
#include "Chain.hpp"
#include "RuntimePresent.hpp"

// 0x446080: advance the optional schedule, then update/draw and present adaptively.
int __stdcall RunAdaptiveFrame(RuntimeFrameScheduleView *self)
{
    if (reinterpret_cast<WindowInitializationView *>(&g_MainRuntime)->flags.value & 0x10)
        while (self->nextFrame < self->frameStart) self->nextFrame += 1.0 / 60.0;
    FrameRuntimeView &runtime = FrameRuntime();
    FlushRenderBatch(g_RenderBatch);
    runtime.activeCamera = &runtime.screenCamera;
    ApplyCamera(&runtime.screenCamera);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex = 1;
    int result = g_ChainManager->ExecuteUpdateChain();
    if (result == 0)
    {
        StopRuntimeThread(&runtime.worker);
        return 1;
    }
    if (result == -1)
    {
        StopRuntimeThread(&runtime.worker);
        return 2;
    }
    ++self->skippedFrames;
    if (runtime.frameSkip + 1 <= self->skippedFrames)
    {
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->BeginScene();
        g_RenderBatch->quadCount = 0;
        g_RenderBatch->nextVertex = g_RenderBatch->vertices;
        g_RenderBatch->batchStart = g_RenderBatch->vertices;
        runtime.fogEnabled = 0xff;
        DisableRuntimeFog(&g_MainRuntime);
        ExecuteDrawChain();
        FlushRenderBatch(g_RenderBatch);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0, 0);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->EndScene();
        self->skippedFrames = 0;
        reinterpret_cast<RuntimeFramePacingView *>(self)->PresentAdaptive();
    }
    runtime.frameElapsed = GetFrameClockSeconds() - self->frameStart;
    return 0;
}

// 0x446420: admit updates only when the fixed-rate deadline falls behind.
int __stdcall RunFixedRateFrame(RuntimeFrameScheduleView *self)
{
    self->frameStart = GetFrameClockSeconds();
    if (self->frameStart < self->previousStart) self->nextFrame = self->frameStart;
    self->previousStart = self->frameStart;
    if ((self->nextFrame - self->frameStart) * 1000.0 >= 1.5) Sleep(1);
    if (self->nextFrame < self->frameStart)
    {
        while (self->nextFrame < self->frameStart) self->nextFrame += 1.0 / 60.0;
        FrameRuntimeView &runtime = FrameRuntime();
        FlushRenderBatch(g_RenderBatch);
        runtime.activeCamera = &runtime.screenCamera;
        ApplyCamera(&runtime.screenCamera);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
        runtime.activeCameraIndex = 1;
        int result = g_ChainManager->ExecuteUpdateChain();
        if (result == 0)
        {
            StopRuntimeThread(&runtime.worker);
            return 1;
        }
        if (result == -1)
        {
            StopRuntimeThread(&runtime.worker);
            return 2;
        }
        ++self->skippedFrames;
        if (runtime.frameSkip + 1 <= self->skippedFrames)
        {
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->BeginScene();
            g_RenderBatch->quadCount = 0;
            g_RenderBatch->nextVertex = g_RenderBatch->vertices;
            g_RenderBatch->batchStart = g_RenderBatch->vertices;
            runtime.fogEnabled = 0xff;
            DisableRuntimeFog(&g_MainRuntime);
            ExecuteDrawChain();
            FlushRenderBatch(g_RenderBatch);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0, 0);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->EndScene();
            self->skippedFrames = 0;
            PresentRuntimeDevice();
        }
        runtime.frameElapsed = GetFrameClockSeconds() - self->frameStart;
    }
    return 0;
}
