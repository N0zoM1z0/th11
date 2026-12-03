#include "AnimationFan.hpp"
#include "AnimationImmediateDraw.hpp"

extern "C" int __stdcall AnimationFanDrawProbe(RenderBatchView *renderer,
    AnimationVmView *vm, const RenderVertex *vertices, unsigned int count)
{
    if (vertices)
        return DrawAnimationVertexFan(renderer, vm, vertices, count);
    return DrawFanAnimationVm(vm);
}
