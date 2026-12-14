#include "ReplayLeaderboardRuntime.hpp"

void __stdcall ClearRetainedReplayLeaderboardBuffers(ReplayLeaderboardRuntimeView *);

extern "C" void __stdcall RetainedReplayLeaderboardBuffersProbe(ReplayLeaderboardRuntimeView *self)
{
    ClearRetainedReplayLeaderboardBuffers(self);
}
