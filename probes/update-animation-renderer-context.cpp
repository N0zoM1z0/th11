// Compile-only context: one caller with independent inputs.
#include "AnimationImmediateDraw.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "AnimationRendererDispatch.hpp"
#include "MainRuntime.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryHud.hpp"
#include "AnimationVmDraw.hpp"
#include "AnimationVmRendererOwner.cpp"

int __stdcall UpdateAnimationRenderer(AnimationRenderer *self);

extern "C" int __stdcall UpdateAnimationRendererProbe(AnimationRenderer *self)
{
    return (int)(UpdateAnimationRenderer(self));
}
