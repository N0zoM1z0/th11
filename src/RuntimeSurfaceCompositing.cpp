#include "RuntimeSurfaces.hpp"
#include "RenderBatch.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "AnimationRendererDispatch.hpp"

typedef void (__cdecl *RuntimePostDrawCallback)();
extern RuntimePostDrawCallback g_RuntimePrimaryPostDraw, g_RuntimeSecondaryPostDraw;

// 0x4293D0: composite the primary offscreen VM and layer 27.
int __cdecl CompositeRuntimePrimarySurface()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        ImmediateVmView *vm = reinterpret_cast<ImmediateVmView *>(static_cast<volatile RuntimeSurfaceOwnerView &>(runtime).primaryVm);
        RenderBatchView *renderer = static_cast<RenderBatchView * const volatile &>(g_RenderBatch);
        DrawAnimationVmByMode(renderer, reinterpret_cast<AnimationVmView *>(vm));
        DrawAnimationRendererLayer(reinterpret_cast<AnimationRenderer *>(g_RenderBatch), 27);
        FlushRenderBatch(g_RenderBatch);
        RuntimePostDrawCallback callback = g_RuntimePrimaryPostDraw;
        if (callback) callback();
    }
    return 1;
}

// 0x429420: composite the secondary offscreen VM and layer 28.
int __cdecl CompositeRuntimeSecondarySurface()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        ImmediateVmView *vm = reinterpret_cast<ImmediateVmView *>(static_cast<volatile RuntimeSurfaceOwnerView &>(runtime).secondaryVm);
        RenderBatchView *renderer = static_cast<RenderBatchView * const volatile &>(g_RenderBatch);
        DrawAnimationVmByMode(renderer, reinterpret_cast<AnimationVmView *>(vm));
        DrawAnimationRendererLayer(reinterpret_cast<AnimationRenderer *>(g_RenderBatch), 28);
        FlushRenderBatch(g_RenderBatch);
        RuntimePostDrawCallback callback = g_RuntimeSecondaryPostDraw;
        if (callback) callback();
    }
    return 1;
}

// 0x429470: draw the overlay VM, reset its color, and flush.
int __cdecl CompositeRuntimeOverlay()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        ImmediateVmView *vm = reinterpret_cast<ImmediateVmView *>(static_cast<volatile RuntimeSurfaceOwnerView &>(runtime).overlayVm);
        RenderBatchView *renderer = static_cast<RenderBatchView * const volatile &>(g_RenderBatch);
        DrawAnimationVmByMode(renderer, reinterpret_cast<AnimationVmView *>(vm));
        reinterpret_cast<ImmediateVmView *>(runtime.overlayVm)->color.value = 0xffffffff;
        FlushRenderBatch(g_RenderBatch);
    }
    return 1;
}
