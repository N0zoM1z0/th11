// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorInstructionControl.hpp"
#include "SecondarySpellStage.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVmFactory.hpp"
#include "AsciiLifecycle.hpp"
#include "FormattedTextureText.hpp"
#include "VmBindings.hpp"
#include "MainRuntime.hpp"
#include "MeshEffects.hpp"

void __stdcall InitializeSecondarySpellStage( const char *spellName, int spellIndex, int duration);

void __stdcall ResetAndBindStageAnimationVm(AnimationVmView *vm, AnimationFileView *file, int scriptId);

extern "C" int __stdcall SecondarySpellStageInitFrontierProbe(const char *spellName, int spellIndex, int duration, int *ctxOpen, int ctxDepth)
{
    InitializeSecondarySpellStage(spellName, spellIndex, duration);
    int s = 0;
    if (ctxOpen)
    {
        CreateAnimationVmId((AnimationFileView *)ctxOpen[0], *(int *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
        ResetAnimationVm((AnimationVmView *)ctxOpen[0]);
        BindAnimationScript((AnimationFileView *)ctxOpen[0], (AnimationVmView *)ctxOpen[1], *(int *)(ctxOpen + 2));
        ResetAndBindStageAnimationVm((AnimationVmView *)ctxOpen[0], (AnimationFileView *)ctxOpen[1], *(int *)(ctxOpen + 2));
    }
    if (ctxDepth) s += SecondarySpellStageInitFrontierProbe(spellName, spellIndex, duration, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
