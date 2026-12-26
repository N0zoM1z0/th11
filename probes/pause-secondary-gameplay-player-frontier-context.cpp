// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryGameplay.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorRuntime.hpp"

void __cdecl PauseSecondaryGameplayPlayer();

extern "C" int __stdcall PauseSecondaryGameplayPlayerFrontierProbe(int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        PauseSecondaryGameplayPlayer();
    }
    if (ctxOpen)
    {
        ResetSecondaryPlayerEmitters((SecondaryDamageReferencesView *)ctxOpen[0]);
    }

    return s + 1;
}
