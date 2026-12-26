// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryDebugHudLifetime.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerDeath.hpp"
#include "AsciiLifecycle.hpp"
#include "AnimationVmFactory.hpp"
#include "MainRuntime.hpp"
#include "GameInf.hpp"
#include "VmBindings.hpp"
#include "AnimationVmIdCounter.hpp"

void InitializeSecondaryDebugHudAnimations();

extern "C" int __stdcall SecondaryDebugHudAnimationInitFrontierProbe(int *ctxOpen, int ctxDepth)
{
    InitializeSecondaryDebugHudAnimations();
    int s = 0;
    if (ctxOpen)
    {
        CreateAnimationVmId((AnimationFileView *)ctxOpen[0], *(int *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
        BindAnimationScript((AnimationFileView *)ctxOpen[0], (AnimationVmView *)ctxOpen[1], *(int *)(ctxOpen + 2));
        UpdateSecondaryLivesDisplay((SecondaryActorHudView *)ctxOpen[0], *(int *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
        InitializeSceneAnimationVm((AnimationVmView *)ctxOpen[0], (AnimationFileView *)ctxOpen[1], *(int *)(ctxOpen + 2));
        PublishSceneAnimationVm((AnimationVmView *)ctxOpen[0]);
    }
    if (ctxDepth) s += SecondaryDebugHudAnimationInitFrontierProbe(ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
