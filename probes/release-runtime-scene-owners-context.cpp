// Compile-only context: one self-recursive caller with independent inputs.
#include "RuntimeSceneOwners.hpp"
#include "RuntimeGameLifetime.hpp"
#include "TitleMenuLifecycle.hpp"
#include "TitleMenuRecord.hpp"
#include "Front.hpp"
#include "EndingSequence.hpp"
#include "SecondaryReplayState.hpp"

void __cdecl ReleaseRuntimeSceneOwners();

extern "C" int __stdcall ReleaseRuntimeSceneOwnersProbe(int ctxDepth)
{
    ReleaseRuntimeSceneOwners();
    int s = 0;
    if (ctxDepth) s += ReleaseRuntimeSceneOwnersProbe(ctxDepth - 1) * 3;
    return s + 1;
}
