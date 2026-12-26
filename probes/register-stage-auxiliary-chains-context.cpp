// Compile-only context: one self-recursive caller with independent inputs.
#include "StageAuxiliary.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "SecondaryActorRuntime.hpp"
#include "RuntimeGameRewards.hpp"

int __stdcall RegisterStageAuxiliaryChains(StageAuxiliaryView *self);

extern "C" int __stdcall RegisterStageAuxiliaryChainsProbe(StageAuxiliaryView *self, int ctxDepth)
{
    int s = (int)(RegisterStageAuxiliaryChains(self));
    if (ctxDepth) s += RegisterStageAuxiliaryChainsProbe(self, ctxDepth - 1) * 3;
    return s + 1;
}
