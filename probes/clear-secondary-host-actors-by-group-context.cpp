// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorRuntime.hpp"

void __stdcall ClearSecondaryHostActorsByGroup(int group);

extern "C" int __stdcall ClearSecondaryHostActorsByGroupProbe(int group, int *ctxOpen, int ctxDepth)
{
    ClearSecondaryHostActorsByGroup(group);
    int s = 0;
    if (ctxOpen)
    {
        AdvanceStageTimer((StageTimerView *)ctxOpen[0]);
    }
    if (ctxDepth) s += ClearSecondaryHostActorsByGroupProbe(group, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
