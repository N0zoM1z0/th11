// Compile-only context: one caller with independent inputs.
#include "AnimationVmDraw.hpp"
#include "CrtRounding.hpp"
#include "AnimationImmediateDraw.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "AnimationExecution.hpp"
#include "MainRuntime.hpp"
#include "AnimationVmDraw.hpp"
#include "CrtRounding.hpp"
#include "MainRuntime.hpp"
#include "AnimationQuad.hpp"
#include "MainRuntime.hpp"
#include "AnimationVmDraw.hpp"
#include "AnimationProjectedQuad.hpp"
#include "MainRuntime.hpp"

int __stdcall BuildProjectedAnimationVmQuad(RenderBatchView *renderer, AnimationVmView *vm);

extern "C" int __stdcall BuildProjectedAnimationVmQuadProbe(RenderBatchView *renderer, AnimationVmView *vm)
{
    return (int)(BuildProjectedAnimationVmQuad(renderer, vm));
}
