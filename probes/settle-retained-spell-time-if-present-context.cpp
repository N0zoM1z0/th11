// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondarySpellStage.hpp"
#include "SecondaryActorRuntime.hpp"

void __stdcall SettleRetainedSpellTimeIfPresent();

extern "C" int __stdcall SettleRetainedSpellTimeIfPresentProbe(int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        SettleRetainedSpellTimeIfPresent();
    }
    if (ctxOpen)
    {

    }

    return s + 1;
}
