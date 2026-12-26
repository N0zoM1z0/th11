#pragma once
#include "SecondaryActorRuntime.hpp"

// Small predicates over the player-side reference block. The actor update treats
// both as opaque calls, which VC9 /GL does only for header definitions.
__declspec(noinline) inline int __stdcall SecondaryActorReferenceStatus()
{
    if (g_SecondaryActorReferences->status || (g_SecondaryActorReferences->flags & 2))
        return 1;
    return 0;
}

__declspec(noinline) inline void __fastcall TrackSecondaryActor(SecondaryActorManagerView *self)
{
    if (!g_SecondaryActorReferences->trackingLocked)
        g_SecondaryActorReferences->tracked = self;
}
