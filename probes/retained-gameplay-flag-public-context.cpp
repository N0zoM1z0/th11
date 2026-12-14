#include "GameInf.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryPattern.hpp"
#include "RuntimeGameHelpers.hpp"

unsigned int __cdecl ReadRetainedGameFlag2();
unsigned int __cdecl ReadRetainedGameDrawOrUpdateGate();
unsigned int __cdecl ReadRetainedGameFreezeTime();
SecondaryCollisionShapeView *__cdecl ReadRetainedPlayerCollisionShape();
void __cdecl DecreaseRetainedPowerUnit();

extern "C" unsigned int __stdcall RetainedGameplayFlagPublicProbe(int operation)
{
    switch (operation)
    {
    case 0: return ReadRetainedGameFlag2();
    case 1: return ReadRetainedGameDrawOrUpdateGate();
    case 2: return ReadRetainedGameFreezeTime();
    case 3: return reinterpret_cast<unsigned int>(ReadRetainedPlayerCollisionShape());
    case 4: DecreaseRetainedPowerUnit(); break;
    }
    return 0;
}
