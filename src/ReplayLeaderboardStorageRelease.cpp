#include "ReplayLeaderboardRuntime.hpp"
#include <stdlib.h>

// The separately emitted release helper returns the original storage address.
ReplayLeaderboardRuntimeView *__stdcall ReleaseReplayLeaderboardStorage(ReplayLeaderboardRuntimeView *runtime)
{
    if (runtime->sourceFile)
    {
        free(runtime->sourceFile);
        runtime->sourceFile = 0;
    }
    if (runtime->decodedFile)
    {
        free(runtime->decodedFile);
        runtime->decodedFile = 0;
    }
    delete runtime;
    return runtime;
}
