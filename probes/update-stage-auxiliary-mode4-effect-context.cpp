// Compile-only context: one caller with independent inputs.
#include "StageAuxiliary.hpp"
#include "VmBindings.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"

int __stdcall UpdateStageAuxiliaryMode4Effect(StageAuxiliaryView *self);

extern "C" int __stdcall UpdateStageAuxiliaryMode4EffectProbe(StageAuxiliaryView *self)
{
    return (int)(UpdateStageAuxiliaryMode4Effect(self));
}
