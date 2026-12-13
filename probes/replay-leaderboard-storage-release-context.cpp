#include "ReplayLeaderboardRuntime.hpp"

ReplayLeaderboardRuntimeView *__stdcall ReleaseReplayLeaderboardStorage(ReplayLeaderboardRuntimeView *runtime);

extern "C" ReplayLeaderboardRuntimeView *__stdcall ReleaseReplayLeaderboardStorageProbe(ReplayLeaderboardRuntimeView *runtime)
{
    return ReleaseReplayLeaderboardStorage(runtime);
}

extern "C" __declspec(dllexport) ReplayLeaderboardRuntimeView *__fastcall ReleaseReplayLeaderboardStorageTail(ReplayLeaderboardRuntimeView *runtime)
{
    return ReleaseReplayLeaderboardStorage(runtime);
}
