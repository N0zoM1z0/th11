#include "RuntimeDeviceControl.hpp"
#include "FrameLoop.hpp"
#include "RenderBatch.hpp"

extern "C" HRESULT __stdcall RuntimeDeviceControlProbe(MainRuntimeView *first,
    MainRuntimeView *second, D3DRENDERSTATETYPE state, DWORD value,
    RuntimeThreadView *thread, RenderBatchView *batch)
{
    FlushRenderBatch(batch);
    StopRuntimeThread(thread);
    InitializeRuntimeCriticalSections(first);
    StopMainRuntimeThread(first);
    EnableRuntimeDepthWrite(first);
    DisableRuntimeDepthWrite(second);
    DeleteRuntimeCriticalSections(second);
    return SetRuntimeRenderState(first, state, value);
}
