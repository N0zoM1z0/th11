#include "Laser.hpp"
#include "AnimationImmediateDrawViews.hpp"
extern "C" int __stdcall LaserLineDrawProbe(LaserLineInf *self)
{
    return self->LaserLineInf::Draw();
}

extern "C" int __stdcall LaserLineGenericDrawProbe(ImmediateVmView *vm,
    RenderBatchView *renderer)
{
    return DrawAnimationVmByMode(renderer, reinterpret_cast<AnimationVmView *>(vm));
}
