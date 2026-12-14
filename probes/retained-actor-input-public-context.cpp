#include "SecondaryActorRuntime.hpp"
#include "SecondaryDebugHudLifetime.hpp"
#include "SecondaryGameplay.hpp"
#include "InputState.hpp"

int __cdecl ReadRetainedActorCount();
int __cdecl ReadRetainedSubroutineCount();
SecondaryProgramView *__cdecl ReadRetainedActorProgram();
int __fastcall RetainedActorEffectIsActive(const SecondaryActorEffectView *effect);

extern "C" unsigned int __stdcall RetainedActorInputPublicProbe(const SecondaryActorEffectView *effect, int operation)
{
    switch (operation)
    {
    case 0: return ReadRetainedActorCount();
    case 1: return ReadRetainedSubroutineCount();
    case 2: return reinterpret_cast<unsigned int>(ReadRetainedActorProgram());
    case 3: return RetainedActorEffectIsActive(effect);
    }
    return 0;
}
