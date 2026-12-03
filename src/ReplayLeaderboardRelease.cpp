#include "ReplayLeaderboardRuntime.hpp"
#include <stdlib.h>

void __cdecl DestroyReplayLeaderboardRuntime()
{
    ReplayLeaderboardRuntimeView *runtime = g_ReplayLeaderboardRuntime;
    if (runtime)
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
    }
    g_ReplayLeaderboardRuntime = 0;
}
