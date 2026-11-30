#include "RenderBatch.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "AnimationRendererDispatch.hpp"

int __cdecl CompositeRuntimePrimarySurface();
int __cdecl CompositeRuntimeSecondarySurface();
int __cdecl CompositeRuntimeOverlay();

extern "C" int __stdcall RuntimeSurfaceCompositingProbe(RenderBatchView *renderer,
    AnimationVmView *vm, int layer)
{
    int result = CompositeRuntimePrimarySurface() + CompositeRuntimeSecondarySurface();
    result += CompositeRuntimeOverlay();
    result += reinterpret_cast<ImmediateVmView *>(vm)->DrawByMode(renderer);
    result += DrawAnimationRendererLayer(reinterpret_cast<AnimationRenderer *>(renderer), layer);
    FlushRenderBatch(renderer);
    return result;
}
