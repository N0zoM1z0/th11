// Compile-only context: one self-recursive caller with independent inputs.
#include "ReplayLeaderboardInitialization.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"

void __fastcall InitializeReplayScoreArchive(ReplayScoreArchiveView *self);

extern "C" int __stdcall InitializeReplayScoreArchiveProbe(ReplayScoreArchiveView *self, int *ctxOpen, int ctxDepth)
{
    InitializeReplayScoreArchive(self);
    int s = 0;
    if (ctxOpen)
    {

    }
    if (ctxDepth) s += InitializeReplayScoreArchiveProbe(self, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
