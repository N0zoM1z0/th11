#include "Laser.hpp"
#include "AnimationImmediateDrawViews.hpp"
extern "C" int __stdcall LaserInfiniteDrawProbe(LaserInfiniteInf *self)
{
    return self->LaserInfiniteInf::Draw();
}

extern "C" int __stdcall LaserInfiniteGenericDrawProbe(ImmediateVmView *vm,
    RenderBatchView *renderer)
{
    return DrawAnimationVmByMode(renderer, reinterpret_cast<AnimationVmView *>(vm));
}
