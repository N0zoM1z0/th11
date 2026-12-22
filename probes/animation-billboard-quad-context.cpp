// Independent input; this diagnostic image is never executed.
#include "AnimationProjectedQuad.hpp"

extern "C" int __stdcall AnimationBillboardQuadProbe(RenderBatchView *renderer,
    AnimationVmView *vm)
{
    return DrawBillboardAnimationVm(renderer, vm);
}
