#include "ReplayLeaderboardRuntime.hpp"

extern "C" int __stdcall ReplayLeaderboardRuntimeProbe(ReplayLeaderboardRuntimeView *self)
{
    CreateReplayLeaderboardRuntime();
    return LoadReplayLeaderboardRecords(self);
}
