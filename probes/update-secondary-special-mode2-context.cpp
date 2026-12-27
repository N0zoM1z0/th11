// Compile-only context: one caller with independent inputs.
#include "StageAuxiliary.hpp"
#include "StageMesh.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorRuntime.hpp"

int __stdcall UpdateSecondarySpecialMode2(StageAuxiliaryView *self);

extern "C" int __stdcall UpdateSecondarySpecialMode2Probe(StageAuxiliaryView *self)
{
    return (int)(UpdateSecondarySpecialMode2(self));
}
