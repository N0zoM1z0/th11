#include "SecondaryEmitterMotion.hpp"
#include "StageMesh.hpp"

void __stdcall UpdateSecondaryEmitterFocus(SecondaryEmitterObjectView *self);

extern "C" AnimationVmView *__stdcall SecondaryEmitterFocusProbe(
    SecondaryEmitterObjectView *self, RenderBatchView *renderer, unsigned int id)
{
    UpdateSecondaryEmitterFocus(self);
    return FindAnimationVmById(renderer, id);
}
