#include "ReplayLeaderboardRuntime.hpp"
#include <stdlib.h>

// Release the decoded and encoded allocations without deleting the owner.
void __stdcall ClearRetainedReplayLeaderboardBuffers(ReplayLeaderboardRuntimeView *self)
{
    if (self->sourceFile)
    {
        free(self->sourceFile);
        self->sourceFile = 0;
    }
    if (self->decodedFile)
    {
        free(self->decodedFile);
        self->decodedFile = 0;
    }
}
