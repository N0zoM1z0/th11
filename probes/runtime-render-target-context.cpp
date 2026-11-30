#include "RenderBatch.hpp"
#include "PerspectiveCamera.hpp"
#include "MainRuntime.hpp"
#include "Chain.hpp"

int __cdecl BindRuntimeSecondarySurface();
int __cdecl BindRuntimePrimarySurface();
int __fastcall BeginRuntimeDrawing(MainRuntimeView *self);
int __cdecl BindRuntimeBackBuffer();
int __cdecl ResetRuntimeCameraOffset();

extern "C" int __stdcall RuntimeRenderTargetProbe(RenderBatchView *renderer,
    MainRuntimeView *runtime, PerspectiveCameraView *camera, ChainElement *element)
{
    element->callback = reinterpret_cast<ChainCallback>(BeginRuntimeDrawing);
    element->context = runtime;
    int result = BeginRuntimeDrawing(runtime);
    result += BindRuntimeSecondarySurface() + BindRuntimePrimarySurface();
    result += BindRuntimeBackBuffer() + ResetRuntimeCameraOffset();
    FlushRenderBatch(renderer);
    ApplyPerspectiveCamera(camera);
    return result;
}
