#include "StageLayerDrawing.hpp"

// A dynamic source caller for the two game-specific owners. The resulting
// image is a non-runnable codegen diagnostic, not a complete TH11 build.
extern "C" int __stdcall StageLayerProbe(StageResourceView *stage, int layer)
{
    return DrawStageLayer(stage, layer);
}

#ifdef ANIMATION_VM_RENDERER_OWNER_MATCH
#include "AnimationRendererDispatch.hpp"

// This original caller passes its own renderer into DrawAnimationVmByMode. Keep it
// live so the linker cannot specialize that callee to g_RenderBatch alone.
extern "C" __declspec(dllexport) int __stdcall StageAnimationLayerProbe(
    AnimationRenderer *renderer, int layer)
{
    return DrawAnimationRendererLayer(renderer, layer);
}
#endif
