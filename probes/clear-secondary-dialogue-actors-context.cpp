// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorRuntime.hpp"

void __cdecl ClearSecondaryDialogueActors();

extern "C" int __stdcall ClearSecondaryDialogueActorsProbe(int *ctxOpen, int ctxDepth)
{
    ClearSecondaryDialogueActors();
    int s = 0;
    if (ctxOpen)
    {
        AdvanceStageTimer((StageTimerView *)ctxOpen[0]);
    }
    if (ctxDepth) s += ClearSecondaryDialogueActorsProbe(ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
